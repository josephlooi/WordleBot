#pragma once
#include <array>
#include <iostream>
#include <cstdint>

class Word
{
private:
	uint32_t code_ = 0;

public:
	inline Word() noexcept = default;
	inline Word(const char* word) { code_ = encode(word); }
	inline Word(const uint32_t word) : code_(word) {}

	inline uint32_t value() const noexcept { return code_; }

	inline int operator[](int i) const noexcept
	{
		return (code_ >> (i * 5)) & 0b11111; // extract 5 bits
	}
	inline char operator()(int i) const noexcept
	{
		return static_cast<char>((*this)[i] + 'a'); // extract 5 bits
	}

	// 26 possibilities per letter, 5 bits per letter
	// 5 letters = 5*5 = 25 bits total, fits in uint32_t
	static inline uint32_t encode(const char* word) noexcept
	{
		uint32_t code = 0;
		for (int i = 0; i < 5; ++i) code |= (word[i] - 'a') << (i * 5);
		return code;
	}

	inline std::array<char, 5> decode() const noexcept
	{
		std::array<char, 5> word{};
		for (int i = 0; i < 5; ++i) word[i] = 'a' + (*this)[i];
		return word;
	}

	static inline std::array<char, 5> decode(uint32_t code) noexcept
	{
		std::array<char, 5> word{};
		for (int i = 0; i < 5; ++i) word[i] = 'a' + ((code >> (i * 5)) & 0b11111);
		return word;
	}

	inline void print() const noexcept
	{
		for (int i = 0; i < 5; ++i)
			std::cout << static_cast<char>('a' + (*this)[i]);
	}

	inline bool operator==(const Word& other) const noexcept
	{
		return code_ == other.code_;
	}
	inline bool operator==(const uint32_t other) const noexcept
	{
		return code_ == other;
	}
	inline bool operator!=(const Word& other) const noexcept
	{
		return code_ != other.code_;
	}
	inline bool operator!=(const uint32_t other) const noexcept
	{
		return code_ != other;
	}

	inline friend std::ostream& operator<<(std::ostream& os, const Word& w)
	{
		os << w.code_;
		return os;
	}
};