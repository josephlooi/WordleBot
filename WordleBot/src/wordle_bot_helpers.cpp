#include <algorithm>
#include <vector>
#include <iomanip>
#include <iostream>
#include <cmath>
#include "word.h"
#include "word_data_struct.h"
#include "guess_struct.h"
#include "ansi_codes.h"
#include "controls.h"
#include "wordle_bot.h"

size_t WordleBot::guess_index(const Word guess)
{
	for (size_t i = 0; i < guesses_.size(); ++i)
		if (guesses_[i]->word == guess)
			return i;
	return static_cast<size_t>(-1);
}

void WordleBot::print(const int max_display_count)
{
	std::cout << BOLD << " #  GUESS  ENTROPY\n " << W;
	for (size_t i = 0; i < prev_guesses_.size(); ++i)
	{
		const Guess& prev_guess = prev_guesses_[i];
		std::cout << (i + 1) << "  ";
		for (int i = 0; i < 5; ++i)
		{
			const char c = prev_guess.combo[i];
			const char* colour = (
				c == CTRL_GREEN ? G :
				c == CTRL_YELLOW ? Y : R);
			std::cout << colour << prev_guess.word(i);
		}
		std::cout << W << "  " << prev_guess.entropy << "\n ";
	}
	for (size_t i = prev_guesses_.size(); i < 6; ++i)
		std::cout << "\n ";

	int display_count = static_cast<int>(guesses_.size());
	if (display_count > max_display_count) display_count = max_display_count;
	if (display_count)
	{
		std::cout << BOLD << "GUESS  E(SCORE)\n ";
		std::partial_sort(guesses_.begin(), guesses_.begin() + display_count, guesses_.end(),
			[](const WordData* a, const WordData* b) { return a->score < b->score; });

		// PRINT POSSIBLE GUESSES
		std::cout << std::setprecision(6);
		for (int i = 0; i < display_count; ++i)
		{
			const WordData* wd = guesses_[i];
			const char* colour = wd->is_answer ? G : W;
			std::cout << colour; wd->word.print();
			std::cout << W << "  " << wd->score + prev_guesses_.size() << "\n ";
		}
	}

	std::cout << std::setprecision(3) << "\n "
		<< BOLD << "Number of useful guesses: " << W << guesses_.size() << "\n "
		<< BOLD << "Number of possible answers: " << W << answers_.size() << "\n "
		<< BOLD << "Total bits of uncertainty: " << W << log2f(static_cast<float>(answers_.size())) << "\n ";
	print_time();
}

void WordleBot::print_time() const
{
	std::cout << BOLD << "Score computation time: " << W << compute_time_ << " µs\n ";
}