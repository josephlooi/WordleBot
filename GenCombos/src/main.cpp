#include <vector>
#include <iostream>
#include <utility>
#include "word.h"
#include "counter.h"
#include "pregen_combos.h"
#include "lookup_words.h"

int main()
{
	std::vector<std::pair<Word, Counter>> data;
	data.reserve(WORDS_COUNT);
	for (const auto& d : WORDS)
		data.emplace_back(Word(d.word), Counter(d.counter));
	write_combo_file("WordleBot/res/combo_codes.bin", data, WORDS_COUNT);

	std::cout << "Press Enter to continue...\n";
	std::cin.get();
	return 0;
}