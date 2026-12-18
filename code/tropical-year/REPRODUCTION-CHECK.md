# Independent reproduction (18 December 2026)

Rebuilt by Claude on a different system: Linux, GCC (C++17, -O3), Python 3. Total time about 40 seconds.

- `Ophiuchus-Cetus-Orion.csv` and `limites.csv`: identical byte for byte to the reference outputs.
- `anual.csv`: 2 of 33,001 rows differ, by at most 0.0003 seconds (year 27,147) and 0.000000001 percentage points.

This is expected: `HOW-TO-REPRODUCE.md` notes that different compilers and math libraries can change the last digits. None of the published numbers change.
