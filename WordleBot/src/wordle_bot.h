#pragma once
#include <vector>
#include <cstdint>
#include "word.h"
#include "word_data_struct.h"
#include "guess_struct.h"

class WordleBot
{
private:
	const size_t legal_word_count_;
	const uint8_t* combo_table_;
	long long compute_time_;
	std::vector<Guess> prev_guesses_;
	std::vector<WordData*> guesses_;
	std::vector<WordData*> answers_;

public:
	// algorithms
	explicit WordleBot(std::vector<WordData>& legal_words, const uint8_t* combo_table);
	void init(std::vector<WordData>& legal_words);
	void update(const size_t guess_i, const uint8_t combo[5]);
	void calc_scores(const size_t N);

	// helpers
	size_t guess_index(const Word guess);
	void print(const int max_display_count);
	void print_time() const;
};
