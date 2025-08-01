# Laser Thermal Coding Exercise – Tool Assignment

## Overview

This program reads an input file containing definitions of **tools** and **samples**, then assigns each sample to a tool based on a **dot product fit score** computed from the sample's needs and the tool's metrics. The goal is to distribute samples across tools as optimally as possible, respecting capacity constraints and sample preferences.

## File Structure

- `main.cpp` – Entry point
- `parser.h` / `parser.cpp` – Input file parser
- `matcher.h` / `matcher.cpp` – Matching logic
- `file_writer.h` / `file_writer.cpp` – Output writer
- `structs.h` – Data structures (Tool, Sample)
- `Makefile` – Build automation
- `input.txt` - Input file
- `output.txt` - Output file

## Input Format (input.txt)

Each line represents either a tool or a sample.

- Tool line: T T0 S:7 A:7 C:10

- Sample line: M M0 S:3 A:9 C:2 T2>T0>T1

## Output Format (output.txt)

Each line contains a tool and its assigned samples with their fit score.

- T0: M5(161) M11(154) M2(128) M4(122)

## Algorithm

The program uses a **Gale-Shapley–inspired** matching process:

1. Each sample proposes to tools in order of preference.
2. A tool accepts the sample if it hasn't reached capacity.
3. If full, the tool compares the new sample's **fit score** with the **worst** assigned sample:
   - If better, it replaces the worst one.
   - If worse, the sample remains unassigned and tries the next tool.
4. This continues until all samples are matched.

### Fit Score

Fit score is the **dot product** between Sample's needs and Tool's metrics.
  
- Sample: S:1 A:2 C:3
- Tool:   S:2 A:1 C:4
- Fit score = 1*2 + 2*1 + 3*4 = 2 + 2 + 12 = 16

### Assumptions
- The number of samples is divisible by the number of tools.
- Tool and sample IDs are unique.
- Input is well-formed.

## Time Complexity
The matching algorithm runs in `O(S × T × log(S/T))` time in the worst case, where:
- `S` is the number of samples
- `T` is the number of tools
- `log(S/T)` comes from operations of the std::set

Each sample may propose to multiple tools, and insertion/removal in the std::set takes O(log k) time where k = S / T (the tool capacity). Hence, in the worst case, the nested matching process leads to the above complexity.

## How to Build & Run
1. run `make` - Use the Makefile to compile
2. run `./main` - Run the program
3. run `make clean` - Clean up compiled files