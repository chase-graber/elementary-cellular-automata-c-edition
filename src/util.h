#ifndef UTIL_H
#define UTIL_H

#include "raylib.h"

#include <stdint.h>

#include <stdlib.h>
#include <time.h>

inline uint64_t randomU64(void)
{
	uint64_t num = 0;
	for (int i = 0; i < 4; i++) num |= (uint64_t)(rand() & 0xFFFF) << (16 * i);
	return num;
}

inline uint8_t randomU8(void)
{
	return (uint8_t)(rand() & 0xFF);
}

inline uint64_t getBitU64(uint64_t num, unsigned int idx)
{
	return idx < 64 ? (uint8_t)(num >> idx) & 1 : 0;
}

inline uint64_t getBitU8(uint8_t num, unsigned int idx)
{
	return idx < 8 ? (uint8_t)(num >> idx) & 1 : 0;
}

#endif