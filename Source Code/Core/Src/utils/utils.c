#include "utils\utils.h"

#include <string.h>

uint8_t str2len(char *str, uint8_t n)
{
	uint8_t i = 0;

	while (i < n && str[i] > 0)
	{
		i++;
	}

	return i;
}

char byte2char(uint8_t byte)
{
	if (byte < 10)
		return byte + '0';
	else if (byte <= 0xF)
		return byte - 10 + 'A';
	else
		return '~';
}

char byte2char10(uint8_t byte)
{
	if (byte < 10)
		return byte + '0';
	else
		return '~';
}

uint8_t int2str(int8_t value, char * str)
{
	uint8_t data;
	int8_t data_i = value;
	uint8_t length = 0;

	if (data_i < 0)
	{
		str[length++] = '-';
		data_i = -data_i;
	}

	data = (uint8_t) data_i / 100;
	if (data != 0)
		str[length++] = byte2char10(data);

	data_i = data_i % 100;
	data = data_i / 10;
	if (data != 0)
		str[length++] = byte2char10(data);

	data = data_i % 10;

	str[length++] = byte2char10(data);
//	str[length++] = '\0';

	return length;
}

uint8_t uint2str(uint8_t value, char * str)
{
	uint8_t data;
	uint8_t data_i = value;
	uint8_t length = 0;

	data = data_i / 100;
	if (data != 0)
		str[length++] = byte2char10(data);

	data_i = data_i % 100;
	data = data_i / 10;
	if (data != 0)
		str[length++] = byte2char10(data);

	data = data_i % 10;

	str[length++] = byte2char10(data);
//	str[length++] = '\0';

	return length;
}

uint8_t uint32str(uint32_t value, char * str)
{
	uint8_t i = 3;
	uint8_t a, b;
	uint8_t length = 0;

	for (i = 3; i >= 0; i--)
	{
		a = ((value >> i*8) & 0xFF) >> 4;
		b = ((value >> i*8) & 0xFF) - (a << 4);

		a = byte2char(a);
		b = byte2char(b);

		str[length++] = a;
		str[length++] = b;

		if (i == 0)
			break;
	}

	return length;
}

uint8_t float2str(float value, char * str)
{
	uint8_t data = (uint8_t) value;
	uint8_t length = 0;

	length = uint2str(data, str);
	str[length++] = '.';

	data = (uint8_t) ((value - data) * 100);

	str[length++] = byte2char10(data / 10);
	str[length++] = byte2char10(data % 10);
//	str[4] = '\0';

	return length;
}

float pressure_bar(uint8_t pres)
{
	return (float) pres * 0.0344738;
}


float pressure_psi(uint8_t pres)
{
	return (float) pres * 0.5;
}

uint8_t byte2str(uint8_t value, char * str)
{
	uint8_t a, b;
	uint8_t length = 0;

	a = value >> 4;
	b = value - (a << 4);

	a = byte2char(a);
	b = byte2char(b);

	str[length++] = a;
	str[length++] = b;

	return length;
}

uint8_t crc_sum8(uint8_t * values, uint8_t length)
{
	uint8_t i;
	uint8_t crc = 0;
	for (i = 0; i < length; i++)
		crc = (crc + values[i]) & 0xFF;
	return crc;
}

uint8_t crc_xor8(uint8_t * values, uint8_t length)
{
	uint8_t i;
	uint8_t crc = 0;
	for (i = 0; i < length; i++)
		crc = (crc ^ values[i]);
	return crc;
}
