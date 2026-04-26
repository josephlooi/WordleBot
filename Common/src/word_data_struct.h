#pragma once
#include <cstdint>
#include "word.h"
#include "counter.h"

#pragma pack(push, 4)
struct WordData
{
	// 4 bytes
	Word word;
	// 4 bytes
	float score;
	// 8 bytes
	Counter counter;
	// 2 byte, 1 bytes
	uint16_t i; bool is_answer;

	inline bool operator==(const Word& other) const noexcept
	{
		return word == other;
	}
	inline bool operator!=(const Word& other) const noexcept
	{
		return word != other;
	}
};
#pragma pack(pop)