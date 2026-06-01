#include "uart\uart_protocol.h"
#include "uart\uart_cmd.h"

#include "data\ringbuffer.h"
#include "data\tpms_data.h"
#include "utils\counters.h"
#include "utils\preferences.h"
#include "utils\status.h"

#include "stm32f1xx_hal.h"

extern UART_HandleTypeDef huart1;

static uint8_t rx_buffer[1] = {0};

static uint8_t rx_status;
static uint8_t tx_status;

static uint8_t pswin;
static uint8_t protocol;

static void uart_parse_cmd(packet_t packet);
static void uart_send_packet(packet_t packet);

void uart_init(void)
{
	static uint8_t buffer[5] = {0x55, 0xAA, 0x06, 0x00, 0x19};
	rx_status = PKT_FREE;
	tx_status = PKT_FREE;

	HAL_UART_Receive_IT(&huart1, rx_buffer, 1);
	HAL_UART_Transmit_DMA(&huart1, buffer, 5);
}

static void uart_send_packet(packet_t packet)
{
	static uint8_t buffer[MAX_PACKET_DATA_SIZE + 4];
	uint8_t i;
	uint8_t crc;

	buffer[0] = HEADER_1;
	buffer[1] = HEADER_2;
	buffer[2] = packet.length;

	for (i = 3; i < packet.length-1; i++)
		buffer[i] = packet.data[i-3];

	crc = uart_calculate_crc(packet);

	buffer[packet.length-1] = crc;

	tx_status = PKT_USED;

	HAL_UART_Transmit_DMA(&huart1, buffer, packet.length);
}

static void uart_parse_cmd(packet_t packet)
{
	uint8_t data1, data2;
	uint8_t crc;

	packet_t new_packet;

	crc = uart_calculate_crc(packet);

	if (crc != packet.crc)
		return;

	counter_reset(COUNTER_UART_DISCONNECT);

	switch (packet.data[0])
	{
		case RX_CMD_ACK:
			break;
		case RX_CMD_PAIR:
			break;
		case RX_CMD_CHANGE:
			data1 = packet.data[1];
			data2 = packet.data[2];

			data1 = tire2tpms(data1);
			data2 = tire2tpms(data2);

			tpms_exchange(data1, data2);
			new_packet = uart_send_tire_exchange(data1, data2);
			buffer_write(new_packet, BUFFER_TX);

			break;
		case RX_CMD_STOP:
			//stop pairing
			break;
		case RX_CMD_ID:
			uint8_t i;
			for (i = 0; i < 5; i++)
			{
				new_packet = uart_send_id(TPMS_TIRE_FL);
				buffer_write(new_packet, BUFFER_TX);

				new_packet = uart_send_id(TPMS_TIRE_FR);
				buffer_write(new_packet, BUFFER_TX);

				new_packet = uart_send_id(TPMS_TIRE_RL);
				buffer_write(new_packet, BUFFER_TX);

				new_packet = uart_send_id(TPMS_TIRE_RR);
				buffer_write(new_packet, BUFFER_TX);

				new_packet = uart_send_id(TPMS_TIRE_SP);
				buffer_write(new_packet, BUFFER_TX);
			}
			break;
		case RX_CMD_PING:
			break;
		case RX_CMD_RESET:
			data1 = packet.data[1];
			if (data1 == CMD_DATA_RESET)
				HAL_NVIC_SystemReset();
			break;
		case RX_CMD_OLD:
		case RX_CMD_NEW:
			protocol = packet.data[0];
			pswin = packet.data[1];

			new_packet = uart_send_protocol(protocol, pswin);
			buffer_write(new_packet, BUFFER_TX);

			if (!status_get_uart_connected())
			{
				for (uint8_t i = 1; i < 10; i++)
				{
					new_packet = uart_send_protocol(protocol, pswin);
					buffer_write(new_packet, BUFFER_TX);
				}
				status_set_uart_connect();
			}
			break;
		default:
			break;
	}
}

void uart_routine(void)
{
	uint32_t timeout = preferences_get_value(PREFERENCES_TIMEOUT) * 1000 * 60;

	//---- RX Always ----
	if (buffer_data_avaliable(BUFFER_RX))
	{
		packet_t packet = buffer_read(BUFFER_RX);
		uart_parse_cmd(packet);
		buffer_free_packet(BUFFER_RX, BUFFER_INCREASE);
	}

	//---- TX Every 10 ms----
	if (buffer_data_avaliable(BUFFER_TX) && tx_status == PKT_FREE)
	{
		if (counter_BGE(COUNTER_UART_TX, UART_TIMER_TX))
		{
			if (protocol == RX_CMD_OLD ||
				protocol == RX_CMD_NEW)
			{
				packet_t packet = buffer_read(BUFFER_TX);

				uart_send_packet(packet);

				buffer_free_packet(BUFFER_TX, BUFFER_INCREASE);
			}
			else
				buffer_free_packet(BUFFER_TX, BUFFER_DONT_CHANGE);

			counter_reset(COUNTER_UART_TX);
		}
	}


	//---- TX Status Every 3s ----
	if (counter_BGE(COUNTER_UART_TPMS, UART_TIMER_TPMS))
	{
		if (protocol == RX_CMD_OLD ||
			protocol == RX_CMD_NEW)
		{
			packet_t new_packet;

			new_packet = uart_send_tire_status(TPMS_TIRE_FL, protocol);
			buffer_write(new_packet, BUFFER_TX);

			new_packet = uart_send_tire_status(TPMS_TIRE_FR, protocol);
			buffer_write(new_packet, BUFFER_TX);

			new_packet = uart_send_tire_status(TPMS_TIRE_RL, protocol);
			buffer_write(new_packet, BUFFER_TX);

			new_packet = uart_send_tire_status(TPMS_TIRE_RR, protocol);
			buffer_write(new_packet, BUFFER_TX);

			new_packet = uart_send_tire_status(TPMS_TIRE_SP, protocol);
			buffer_write(new_packet, BUFFER_TX);
		}

		counter_reset(COUNTER_UART_TPMS);
	}

	//---- Disconnect Counter ----
	if (timeout > 0)
	{
		if (counter_BGE(COUNTER_UART_DISCONNECT, timeout))
			status_set_uart_disconnect();
	}

	uart_timer_irq();
}

void uart_irq_tx_routine(void)
{
	tx_status = PKT_FREE;
}

void uart_irq_rx_routine(void)
{
	static uint8_t rx_pos;
	static packet_t packet;

	uint8_t rx_symbol = rx_buffer[0];

	counter_reset(COUNTER_UART_RX_TIMEOUT);

	if (rx_status == PKT_ERROR || rx_status == PKT_TIMEOUT)
	{
		rx_status = PKT_FREE;
		packet.status = PKT_FREE;
	}

	if (rx_status == PKT_FREE && rx_symbol == HEADER_1)
	{
		rx_status = PKT_HEADER;
		packet.crc = rx_symbol;
	}
	else if (rx_status == PKT_HEADER && rx_symbol == HEADER_2)
	{
		rx_status = PKT_START;
		packet.crc = packet.crc ^ rx_symbol;
		rx_pos = 0;
	}
	else if (rx_status == PKT_START)
	{
		if (rx_pos == 0)		// 00 01  02  03   04  05
		{						// -- --  00  01   02  03
			if (rx_symbol > 5)	// 55 AA LEN CMD DATA CRC
			{
				packet.status = PKT_START;
				packet.length = rx_symbol;
			}
			else
				rx_status = PKT_ERROR;
		}
		else if (rx_pos > 0 &&
				 rx_pos + 2 < packet.length - 1)
			packet.data[rx_pos-1] = rx_symbol;
		else if (rx_pos + 2 == packet.length - 1)
		{
			packet.crc = rx_symbol;
			packet.status = PKT_END;

			buffer_write(packet, BUFFER_RX);

			rx_status = PKT_FREE;
		}

		rx_pos++;
	}
	else
		rx_status = PKT_ERROR;

	HAL_UART_Receive_IT(&huart1, rx_buffer, 1);
}

void uart_timer_irq(void)
{
//	counter_inc(COUNTER_UART_RX_TIMEOUT);		//0xFF lock inside
	if (counter_BGE(COUNTER_UART_RX_TIMEOUT, UART_TIMEOUT))
	{
		if (rx_status == PKT_HEADER || rx_status == PKT_START)
			rx_status = PKT_TIMEOUT;
	}
}

uint8_t tire2tpms(uint8_t tire)
{
	if (tire == 0)
		return TPMS_TIRE_FL;
	else if (tire == 1)
		return TPMS_TIRE_FR;
	else if (tire == 16)
		return TPMS_TIRE_RL;
	else if (tire == 17)
		return TPMS_TIRE_RR;
	else if (tire == 5)
		return TPMS_TIRE_SP;
	return 0;
}

uint8_t tpms2tire(uint8_t tire)
{
	if (tire == 0)
		return TPMS_TIRE_FL;
	else if (tire == TPMS_TIRE_FR)
		return 1;
	else if (tire == TPMS_TIRE_RL)
		return 16;
	else if (tire == TPMS_TIRE_RR)
		return 17;
	else if (tire == TPMS_TIRE_SP)
		return 5;
	return 0;
}
