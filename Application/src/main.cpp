#define NOMINMAX
#include <Windows.h>
#include <iostream>
#include <limits>
#include <ios>
#include <string.h>
#include <cstdint>
#include <vector>
#include "lookup_words.h"
#include "ansi_codes.h"
#include "controls.h"
#include "wordle_bot.h"
#include "counter.h"
#include "word.h"
#include "word_data_struct.h"
#include "read_combos.h"

inline static void clear_console() { std::cout << "\033[2J\033[1;1H\033[00m"; }

inline static bool is_valid_input(
	std::vector<WordData>& legal_words,
	WordleBot& bot, const char* input)
{
	if (strcmp(input, CTRL_RESET) == 0)
	{
		for (size_t i = 0; i < WORDS_COUNT; ++i)
		{
			const auto& packed = WORDS[i];
			WordData& word = legal_words[i];
			word.is_answer = packed.is_answer;
			word.score = packed.score;
		}
		bot.init(legal_words);
		return false;
	}
	if (strlen(input) == 5) return true;
	std::cin.clear();
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return false;
}

int main()
{
	// enable ANSI escape codes
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode = 0;
	GetConsoleMode(hOut, &mode);
	mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hOut, mode);

	std::vector<WordData> legal_words;
	legal_words.reserve(WORDS_COUNT);
	for (uint16_t i = 0; i < WORDS_COUNT; ++i)
	{
		const auto& packed = WORDS[i];
		legal_words.emplace_back(
			Word(packed.word),
			packed.score,
			Counter(packed.counter),
			i, packed.is_answer);
	}

	const uint8_t* combos_file = read_combos_file();
	if (!combos_file) throw "Run GenCombos first";
	WordleBot bot(legal_words, combos_file);

	char input[8]{};
	std::cout << std::fixed;
	while (true)
	{
		// ---------------- PRINT UI ---------------- 
		clear_console();
		bot.print(20);

		// ---------------- INPUT GUESS ---------------- 
		std::cout << BOLD << "\n GUESS: " << W << std::flush;
		std::cin >> input;
		if (!is_valid_input(legal_words, bot, input)) continue;

		size_t guess_i = bot.guess_index(input);
		if (guess_i == -1) continue;


		// ---------------- INPUT COMBO ---------------- 
		std::cout << BOLD << " COMBO: " << W << std::flush;
		std::cin >> input;
		if (!is_valid_input(legal_words, bot, input)) continue;

		uint8_t combo[5]{};
		bool valid_input = true;
		for (int i = 0; i < 5; ++i)
		{
			char c = input[i];
			if (c != CTRL_GREEN && c != CTRL_YELLOW && c != CTRL_GREY)
			{
				valid_input = false;
				break;
			}
			combo[i] = static_cast<uint8_t>(c);
		}
		if (!valid_input) continue;


		// ---------------- CALCULATE ---------------- 
		//clear_console();
		//cout << "LOADING...\n";
		bot.update(guess_i, combo);
	}
	return 0;
}
