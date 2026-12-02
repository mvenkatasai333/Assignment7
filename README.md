# Assignment 7: Multi-Paradigm Statistics

Run from the repository directory:

- C: `gcc -std=c11 -Wall -Wextra statistics.c -o stats_c` then `./stats_c 10 20 20 30 40 40 50`
- OCaml: `ocaml statistics.ml 10 20 20 30 40 40 50`
- Python: `python statistics_calculator.py 10 20 20 30 40 40 50`

All values tied for maximum frequency are returned as modes, including when every value occurs once. Empty or invalid input is rejected. Use ordinary decimal integers in the common C int range for cross-language comparisons.
