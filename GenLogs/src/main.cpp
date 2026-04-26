#include <fstream>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <ios>
#include <stdexcept>
#include <string>

inline static void pregen_log_lookup_file(const std::string& out_file, const int max_c)
{
	std::ofstream out(out_file);
	if (!out.is_open()) throw std::runtime_error("Cannot create " + out_file);

	out << std::fixed << std::setprecision(7);
	out << "#pragma once\n\n";

	out << "static constexpr float CLNC_TABLE[] = {\n";
	out << "\t" << 0.f << "f,\n";
	out << "\t" << 0.f << "f,\n";

	for (int c = 2; c <= max_c; ++c)
		out << "\t" << c * logf(static_cast<float>(c)) << "f,\n";

	out << "};\n";
	out << "constexpr const int MAX_C = " << max_c << ";\n";
}

int main()
{
	pregen_log_lookup_file("WordleBot/src/lookup_logs.h", 6000);
	std::cout << "Press Enter to continue...\n";
	std::cin.get();
	return 0;
}