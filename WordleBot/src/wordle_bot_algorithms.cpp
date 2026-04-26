#include <omp.h>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <vector>
#include "wordle_bot.h"
#include "word_data_struct.h"
#include "controls.h"
#include "lookup_logs.h"
#include "counter.h"
#include "word.h"

static constexpr long long INIT_TIME = 5664; // microseconds

WordleBot::WordleBot(std::vector<WordData>& legal_words, const uint8_t* combo_table)
	:
	legal_word_count_(legal_words.size()),
	combo_table_(combo_table),
	compute_time_(INIT_TIME),
	prev_guesses_()
{
	prev_guesses_.reserve(6);
	answers_.reserve(legal_words.size());
	guesses_.reserve(legal_words.size());
	init(legal_words);
	// warm up
	uint8_t temp[5]{};
	update(0, temp);
	init(legal_words);
}

void WordleBot::init(std::vector<WordData>& legal_words)
{
	compute_time_ = INIT_TIME;
	prev_guesses_.clear();
	answers_.clear();
	guesses_.clear();
	for (WordData& w : legal_words)
	{
		guesses_.push_back(&w);
		if (w.is_answer) answers_.push_back(&w);
	}
}

__forceinline static bool word_match(const Word guess, const WordData* answer, const uint8_t combo[5])
{
	Counter guess_letter_occ;

	for (int i = 0; i < 5; ++i)
	{
		const int g = guess[i];
		const int a = answer->word[i];
		const int c = combo[i];
		if (c == CTRL_GREEN)
		{
			if (g != a) return false;
			guess_letter_occ += g;
			continue;
		}
		if (c == CTRL_YELLOW)
		{
			if (g == a) return false;
			if (answer->counter[g] == 0) return false;
			guess_letter_occ += g;
			continue;
		}
	}
	for (int i = 0; i < 5; ++i)
	{
		const int g = guess[i];
		const char c = combo[i];
		const uint8_t count_in_guess = guess_letter_occ[g];
		const uint8_t count_in_ans = answer->counter[g];
		if (c == CTRL_GREY && count_in_guess < count_in_ans) return false;
		if (c == CTRL_YELLOW && count_in_guess > count_in_ans) return false;
	}
	return true;
}

void WordleBot::update(const size_t guess_i, const uint8_t combo[5])
{
	Word guess = guesses_[guess_i]->word;

	guesses_[guess_i] = guesses_.back();
	guesses_.pop_back();

	size_t new_size = 0;
	for (WordData*& answer : answers_)
	{
		if (word_match(guess, answer, combo))
			answers_[new_size++] = answer;
		else answer->is_answer = false;
	}

	prev_guesses_.emplace_back(
		guess,
		log2f(static_cast<float>(answers_.size()) / new_size),
		combo);

	answers_.resize(new_size);
	calc_scores(new_size);
}


static constexpr uint16_t MAX_COMBO_VARIATIONS = 243; // 3^5
static constexpr float FUNC_SCALE = 1.114f;
static constexpr float LN4 = CLNC_TABLE[2]; // ln(4) = 2ln(2)

void WordleBot::calc_scores(const size_t N)
{
	const auto start = std::chrono::high_resolution_clock::now();

	const float inv_prob = 1.f - 1.f / N;
	const float Nln4 = N * LN4;
	const float s_ln_Nln4_minus_1 = FUNC_SCALE * logf(Nln4) - 1.f;

	const int G = static_cast<int>(guesses_.size());

	// thread-local buffers
	std::vector<std::vector<WordData*>> buckets(omp_get_max_threads());
#pragma warning(suppress: 6993)
#pragma omp parallel
	{
		std::vector<WordData*>& bucket = buckets[omp_get_thread_num()];
		bucket.reserve(G / omp_get_num_threads() + 64);
		alignas(64) uint16_t combo_counter[MAX_COMBO_VARIATIONS]{};

#pragma omp for schedule(dynamic, 128)
		for (int g = 0; g < G; ++g)
		{
			WordData* guess = guesses_[g];
			const bool is_answer = guess->is_answer;
			memset(combo_counter, 0, sizeof(combo_counter));

			const uint8_t* combo_codes_row = combo_table_ + guess->i * legal_word_count_;
			for (int a = 0; a < N; ++a)
			{
				const int combo = combo_codes_row[answers_[a]->i];
				++combo_counter[combo];
			}

			if (!is_answer)
			{
				bool useless = false;
				for (int i = 0; i < MAX_COMBO_VARIATIONS && !useless; ++i)
					useless = combo_counter[i] == N;
				if (useless) continue;
			}

			float sum_clnc = 0.f;
			for (int i = 0; i < MAX_COMBO_VARIATIONS; ++i)
				sum_clnc += CLNC_TABLE[combo_counter[i]];

			// func(TE-E) = s       * ln(sum(c*ln(c)) + Nln(4)) - (s*ln(Nln(4)) - 1)
			float func = FUNC_SCALE * logf(sum_clnc + Nln4) - s_ln_Nln4_minus_1;
			// p is 1 - 1/N if answer, else 1
			if (is_answer) func *= inv_prob;
			// score = func(TE-E) * (1 - 1/N) + 1
			guess->score = func + 1.f;

			bucket.push_back(guess);
		}
	}

	// rebuild GUESSES from thread-local chunks
	size_t total = 0;
	for (auto& b : buckets) total += b.size();
	guesses_.clear(); guesses_.reserve(total);
	for (auto& b : buckets)
		guesses_.insert(guesses_.end(), b.begin(), b.end());

	const auto end = std::chrono::high_resolution_clock::now();
	compute_time_ = duration_cast<std::chrono::microseconds>(end - start).count();
}