#include "data\graph.h"

#include "utils\counters.h"

static graph_t graph[GRAPH_ARRAYS][GRAPH_SIZE] = {0};
static uint8_t start[GRAPH_ARRAYS] = {0};
static uint8_t end[GRAPH_ARRAYS] = {0};
static uint8_t length[GRAPH_ARRAYS] = {0};
static uint8_t max_pres[GRAPH_ARRAYS] = {0};
static uint8_t min_pres[GRAPH_ARRAYS] = {0};
static uint8_t max_temp[GRAPH_ARRAYS] = {0};
static uint8_t min_temp[GRAPH_ARRAYS] = {0};

static void graph_find_min_max(uint8_t id);

void graph_reset(void)
{
	uint8_t i;

	for (i = 0; i < GRAPH_ARRAYS; i ++)
	{
		start[i] = 0;
		end[i] = 0;
		length[i] = 0;
		max_pres[i] = 0;
		min_pres[i] = GRAPH_WRONG_VALUE-1;
		max_temp[i] = 0;
		min_temp[i] = GRAPH_WRONG_VALUE-1;
	}
}

void graph_add_point(uint8_t id, uint8_t pres, uint8_t temp)
{
	if (id >= GRAPH_ARRAYS)
		return;

	if (length[id] > 0)
	{
		end[id]++;
		if (end[id] >= GRAPH_SIZE)
			end[id] = 0;
	}

	if (length[id] < GRAPH_SIZE)
		length[id]++;
	else
	{
		start[id]++;
		if (start[id] >= GRAPH_SIZE)
			start[id] = 0;
	}

	graph[id][end[id]].pressure = pres;
	graph[id][end[id]].temperature = temp;

	graph_find_min_max(id);
}

uint8_t graph_get_point_pres(uint8_t id, uint8_t point)
{
	uint8_t index = graph_get_index(id, point);

	if (index == GRAPH_WRONG_VALUE)
		return GRAPH_WRONG_VALUE;

	return graph[id][index].pressure;
}

uint8_t graph_get_point_temp(uint8_t id, uint8_t point)
{
	uint8_t index = graph_get_index(id, point);

	if (index == GRAPH_WRONG_VALUE)
		return GRAPH_WRONG_VALUE;

	return graph[id][index].temperature;
}

uint8_t graph_get_index(uint8_t id, uint8_t point)
{
	if (id >= GRAPH_ARRAYS)
		return GRAPH_WRONG_VALUE;
	if (point >= GRAPH_SIZE)
		return GRAPH_WRONG_VALUE;
	if (point >= length[id])
		return GRAPH_WRONG_VALUE;

	if (start[id] < GRAPH_SIZE - point)
		return start[id] + point;
	else
		return point - (GRAPH_SIZE - start[id]);
}

uint8_t graph_get_length(uint8_t id)
{
	if (id >= GRAPH_ARRAYS)
		return 0;
	return length[id];
}

uint8_t graph_get_max_pres(uint8_t id)
{
	if (id >= GRAPH_ARRAYS)
		return GRAPH_WRONG_VALUE;

	return max_pres[id];
}

uint8_t graph_get_min_pres(uint8_t id)
{
	if (id >= GRAPH_ARRAYS)
		return GRAPH_WRONG_VALUE;

	return min_pres[id];
}

uint8_t graph_get_max_temp(uint8_t id)
{
	if (id >= GRAPH_ARRAYS)
		return GRAPH_WRONG_VALUE;

	return max_temp[id];
}

uint8_t graph_get_min_temp(uint8_t id)
{
	if (id >= GRAPH_ARRAYS)
		return GRAPH_WRONG_VALUE;

	return min_temp[id];
}


static void graph_find_min_max(uint8_t id)
{
	uint8_t i;
	uint8_t max_pres_last;
	uint8_t min_pres_last;
	uint8_t max_temp_last;
	uint8_t min_temp_last;

	if (id >= GRAPH_ARRAYS)
		return;

	max_pres_last = max_pres[id];
	min_pres_last = min_pres[id];
	max_temp_last = max_temp[id];
	min_temp_last = min_temp[id];

	max_pres[id] = 0;
	min_pres[id] = 0xFF;
	max_temp[id] = 0;
	min_temp[id] = 0xFF;

	for (i = 0; i < length[id]; i++)
	{
		uint8_t pres = graph[id][i].pressure;
		uint8_t temp = graph[id][i].temperature;

		if (pres != GRAPH_WRONG_VALUE)
		{
			if (pres > max_pres[id])
				max_pres[id] = pres;

			if (pres < min_pres[id])
				min_pres[id] = pres;
		}
		if (temp != GRAPH_WRONG_VALUE)
		{
			if (temp > max_temp[id])
				max_temp[id] = temp;

			if (temp < min_temp[id])
				min_temp[id] = temp;
		}
	}

	if (max_pres[id] == 0)
		max_pres[id] = max_pres_last;
	if (min_pres[id] == 0xFF)
		min_pres[id] = min_pres_last;
	if (max_temp[id] == 0)
		max_temp[id] = max_temp_last;
	if (min_temp[id] == 0xFF)
		min_temp[id] = min_temp_last;
}
