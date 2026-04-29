# WordleBot

WordleBot is a high-performance, information-theory-based Wordle solver and analysis tool written in C++. It helps users find the most mathematically optimal guesses by calculating expected entropy and filtering candidate answers in real-time.

## Features

- **Optimal Guessing**: Uses entropy-based calculations to suggest the best words.
- **High Performance**:
  - Bit-packed word representations (5 bits per letter).
  - Pre-computed lookup tables for combinations and logarithms.
  - Multi-threaded score calculations using **OpenMP**.
- **Interactive Console UI**: Simple, color-coded terminal interface for gameplay.
- **Extensible Architecture**: Modular design with separate projects for word processing, data generation, and the core bot engine.

## Project Structure

- **Application/**: The main entry point and console user interface.
- **WordleBot/**: Core logic for filtering answers and scoring guesses.
- **Common/**: Shared data structures and utility classes (e.g., bit-packed `Word`).
- **GenWords/**: Utility to process raw CSV word lists into optimized C++ headers.
- **GenCombos/**: Pre-computes results for every guess/answer pair into a binary table.
- **GenLogs/**: Generates lookup tables for log-based entropy calculations.

## Technical Architecture

### Language & Performance

- **Language**: C++ (Visual Studio 2022+)
- **Parallelism**: OpenMP for multi-threaded score evaluation. The `WordleBot::calc_scores` method is parallelized to handle thousands of word combinations efficiently.
- **Optimization**: Heavily uses pre-computation to minimize runtime calculations. The bot loads a large binary combination table into memory (approx. 210MB for ~13,000 words).

### Data Packing

- **Word Packing**: Words are packed into `uint32_t` using 5 bits per letter (25 bits total). This allows for extremely fast comparisons and reduced memory footprint.
- **Memory Management**: The word combination table is loaded as a flat `uint8_t` array for O(1) access.
- **Bitwise Operations**: Letter extraction and encoding are handled via bitwise shifts and masks for maximum throughput.

### Logic & Scoring

- **Entropy Calculation**: The bot calculates the expected information gain (entropy) for each potential guess.
- **Pre-computed Logs**: Uses a pre-generated `x * log(x)` table (`lookup_logs.h`) to accelerate the entropy formula, avoiding expensive runtime math calls.
- **Combination Table**: A pre-computed matrix (`combo_codes.bin`) stores the feedback (Green/Yellow/Grey) for every possible guess/answer pair, turning a complex word comparison into a single memory lookup.

## Getting Started

### Prerequisites

- **Windows OS** (uses Win32 Console API)
- **Visual Studio 2022** with "Desktop development with C++"
- **OpenMP** support enabled in compiler settings (`/openmp`).

### Installation & Setup

1. **Clone the repository.**
2. **Open `WordleBot.slnx`** in Visual Studio.
3. **Build the Solution** (Release mode recommended for performance).
4. **Prepare Data**:
   The bot requires pre-computed data files to run. You can run the provided `setup.bat` or execute the generators manually:
   - Run `GenWords.exe` to generate `Common/src/lookup_words.h`.
   - Run `GenLogs.exe` to generate `WordleBot/src/lookup_logs.h`.
   - Run `GenCombos.exe` to generate `WordleBot/res/combo_codes.bin` (requires `lookup_words.h` first).

### Running the Bot

Once the data is generated, run the **Application** project.

1. The bot will display the top recommended guesses based on calculated entropy.
2. Enter your **GUESS** (e.g., `crate`).
3. Enter the **COMBO** result you received from Wordle using the following codes:
   - `2`: Green (Correct position)
   - `1`: Yellow (Wrong position)
   - `0`: Grey (Not in word)
   - _Example_: `20110`
4. The bot will filter the remaining possibilities and recalculate the next best moves.
