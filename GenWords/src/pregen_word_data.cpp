#define SORT_METHOD 0
#include <fstream>
#include <chrono>
#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <ios>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "pregen_word_data.h"
#include "counter.h"
#include "word.h"
#include "wordle_bot.h"
#include "word_data_struct.h"
#include "read_combos.h"

const float IS_ANSWER_PC = 0.5f;  // % of words above 0

inline static void write_hpp(const std::string& out_file, const std::vector<WordData>& data)
{
	std::ofstream out(out_file);
	if (!out.is_open()) throw std::runtime_error("Cannot create " + out_file);

	out << std::fixed << std::setprecision(7);
	out << "#pragma once\n";
	out << "#include <cstdint>\n\n";
	out << "#pragma pack(push, 4)\n";
	out << "struct PackedWordData { uint64_t counter; uint32_t word; float score; bool is_answer; };\n";
	out << "#pragma pack(pop)\n\n";

	out << "constexpr PackedWordData WORDS[] = {\n";
	for (const auto& w : data)
	{
		out << "\t{"
			<< w.counter.value() << "ULL,"
			<< w.word.value() << "UL,"
			<< w.score << "f,"
			<< (w.is_answer ? 1 : 0) << "},\n";
	}
	out << "};\n";
	out << "constexpr size_t WORDS_COUNT = " << data.size() << ";\n";
}

inline static void sort_by_freq(std::vector<WordData>& legal_words, const size_t answer_count)
{
	std::ifstream word_freq_file("GenWords/res/words_freq.csv");
	if (!word_freq_file.is_open())
		throw std::runtime_error("Cannot open GenWords/res/words_freq.csv");

	std::vector<std::pair<WordData*, int>> words_freq;
	words_freq.reserve(legal_words.size());

	std::string line;
	while (std::getline(word_freq_file, line))
	{
		const char* c = line.data();
		const char* end = c + line.size();

		// COL 0
		while (c < end && *c != ',') ++c;
		if (c == end) continue;   // malformed row
		++c; // skip ','

		//  COL 1
		const char* start = c;
		while (c < end&&* c != ',') ++c;
		size_t len = c - start;
		if (len != 5) continue; // skip if not 5-letter word
		if (c == end) continue; // malformed row
		++c; // skip ','
		auto iter = find(legal_words.begin(), legal_words.end(), start);
		if (iter == legal_words.end()) continue; // skip line if word not in Wordle list
		WordData* ptr = &*iter;

		// COL 2
		int frequency = std::stoi(std::string(c, end)); // convert to int

		// SAVE
		words_freq.emplace_back(ptr, frequency);
	}
	partial_sort(words_freq.begin(), words_freq.begin() + answer_count + 1, words_freq.end(),
		[](const auto& a, const auto& b) { return a.second > b.second; });

	for (int i = 0; i < answer_count; ++i)
		words_freq[i].first->is_answer = true;
}

inline static void sort_by_wordle(std::vector<WordData>& legal_words, size_t& answer_count)
{
	std::ifstream wordle_ans_file("GenWords/res/words_wordle_ans.csv");
	if (!wordle_ans_file.is_open())
		throw std::runtime_error("Cannot open GenWords/res/words_wordle_ans.csv");

	std::string line;
	answer_count = 0;
	while (std::getline(wordle_ans_file, line))
	{
		auto iter = find(legal_words.begin(), legal_words.end(), line.data());
		if (iter == legal_words.end()) continue; // skip line if word not in Wordle list
		WordData* ptr = &*iter;
		ptr->is_answer = true;
		answer_count++;
	}
}


void pregen_word_data_file(
	const std::string& legal_words_filepath,
	const std::string& out_file)
{
	auto start = std::chrono::high_resolution_clock::now();

	// ---------------- READ LEGAL WORDS ----------------
	std::ifstream legal_words_file(legal_words_filepath);
	if (!legal_words_file.is_open())
		throw std::runtime_error("Cannot open " + legal_words_filepath);

	std::vector<WordData> legal_words;
	legal_words.reserve(15000);
	std::string line;
	// assume no whitespace in dataset
	uint16_t i = 0;
	while (std::getline(legal_words_file, line))
	{
		legal_words.emplace_back(
			Word(line.data()),
			0.f,
			Counter(line.data()),
			i++, false);
	}

	// ---------------- SORT ANSWERS ----------------
#if (SORT_METHOD == 0)
	size_t answer_count = legal_words.size() / 2;
	sort_by_wordle(legal_words, answer_count);
#elif (SORT_METHOD == 1)
	size_t answer_count = 0;
	sort_by_freq(legal_words, answer_count);
#endif

	// ---------------- CALCULATE SCORE ----------------
	const uint8_t* combos_file = read_combos_file();
	if (combos_file)
	{
		WordleBot bot(legal_words, combos_file);
		bot.calc_scores(answer_count);
		std::cout << " ";
		bot.print_time();
	}
	else std::cout << " no combo resource file linked";

	// ---------------- WRITE TO FILE ----------------
	write_hpp(out_file, legal_words);

	auto end = std::chrono::high_resolution_clock::now();
	auto duration = duration_cast<std::chrono::microseconds>(end - start).count();
	std::cout << "\033[00mWord Gen time: " << duration << " microseconds" << std::endl;
}