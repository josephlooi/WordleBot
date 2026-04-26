#pragma once
#include <cstdint>
#include <ostream>
#include "word.h"

class Counter
{
private:
	uint64_t code = 0;

public:
	inline Counter() noexcept = default;
	inline Counter(const uint64_t counter) : code(counter) {}
	inline uint64_t value() const noexcept { return code; }

	inline Counter(const char* word) noexcept
	{
		for (int i = 0; i < 5; ++i) *this += word[i];
	}

	inline Counter(const Word& word) noexcept
	{
		for (int i = 0; i < 5; ++i) *this += word[i];
	}

	inline Counter& operator+=(char c) noexcept
	{
		int shift = (c - 'a') * 2;                // bit position (2 bits per letter)
		uint64_t mask = uint64_t(0b11) << shift;  // expose letter position in 'bits'
		uint64_t count = (code & mask) >> shift;  // extract letter count from 'bits'
		count++;                                  // increment letter count (ASSUME MAX 3)
		code = (code & ~mask) | (count << shift); // replace letter count in 'bits'
		return *this;
	}

	inline Counter& operator+=(int i) noexcept
	{
		int shift = i * 2;                        // bit position (2 bits per letter)
		uint64_t mask = uint64_t(0b11) << shift;  // expose letter position in 'bits'
		uint64_t count = (code & mask) >> shift;  // extract letter count from 'bits'
		count++;                                  // increment letter count (ASSUME MAX 3)
		code = (code & ~mask) | (count << shift); // replace letter count in 'bits'
		return *this;
	}

	inline uint8_t operator[](char c) const noexcept
	{
		int shift = (c - 'a') * 2;      // bit position (2 bits per letter)
		return (code >> shift) & 0b11;  // extract and isolate letter count
	}

	inline uint8_t operator[](int i) const noexcept
	{
		int shift = i * 2;              // bit position (2 bits per letter)
		return (code >> shift) & 0b11;  // extract and isolate letter count
	}

	inline friend std::ostream& operator<<(std::ostream& os, const Counter& c)
	{
		os << c.code;
		return os;
	}
};



