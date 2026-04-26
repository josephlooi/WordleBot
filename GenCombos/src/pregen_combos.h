#pragma once
#include <string>
#include <utility>
#include <vector>
#include "word.h"
#include "counter.h"

void write_combo_file(
	const std::string& out_file,
	const std::vector<std::pair<Word, Counter>>& data,
	const size_t N);