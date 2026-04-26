#pragma once
#include <cstdint>
#include "word.h"

#pragma pack(push, 4)
struct Guess
{
	// 4 bytes
	Word word;
	// 4 bytes
	float entropy;
	// 5 bytes
	uint8_t combo[5];

	Guess(const Word w, const float e, const uint8_t c[5])
		: word(w), entropy(e)
	{
		memcpy(combo, c, 5);
	}
};
#pragma pack(pop)