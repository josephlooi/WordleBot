#include <string>
#include <vector>
#include <fstream>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <utility>
#include "word.h"
#include "counter.h"


void write_combo_file(
	const std::string& out_file,
	const std::vector<std::pair<Word, Counter>>& data,
	const size_t N)
{
	auto start = std::chrono::high_resolution_clock::now();

	std::ofstream out(out_file, std::ios::binary);
	if (!out.is_open()) throw std::runtime_error("Cannot create " + out_file);

	std::vector<char> guess_row(N);
	for (size_t g = 0; g < N; ++g)
	{
		const Word& guess = data[g].first;

		for (size_t a = 0; a < N; ++a)
		{
			const Word& answer = data[a].first;
			const Counter& answer_counter = data[a].second;

			uint8_t combo[5]{ 0 };
			Counter guess_counter{};

			// Pass 1: GREEN
			for (int i = 0; i < 5; ++i)
			{
				int g = guess[i];
				if (g == answer[i])
				{
					combo[i] = 2;
					guess_counter += g;
				}
			}
			// Pass 2: YELLOW
			for (int i = 0; i < 5; ++i)
			{
				if (combo[i] == 2) continue;
				int g = guess[i];
				if (guess_counter[g] < answer_counter[g])
				{
					combo[i] = 1;
					guess_counter += g;
				}
			}
			// Base-3 encode
			uint8_t code = 0;
			for (int i = 0; i < 5; ++i) code = code * 3 + combo[i];
			guess_row[a] = static_cast<char>(code);
		}
		out.write(guess_row.data(), N);
	}
	auto end = std::chrono::high_resolution_clock::now();
	auto duration = duration_cast<std::chrono::milliseconds>(end - start).count();
	std::cout << "combo code computation time: " << duration << " milliseconds" << std::endl;
}