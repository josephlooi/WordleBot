#include <iostream>
#include <Windows.h>
#include "pregen_word_data.h"

int main()
{
	// enable ANSI escape codes
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode = 0;
	GetConsoleMode(hOut, &mode);
	mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hOut, mode);

	pregen_word_data_file(
		"GenWords/res/legal_words.csv",
		"Common/src/lookup_words.h");

	std::cout << "Press Enter to continue...\n";
	std::cin.get();
	return 0;
}