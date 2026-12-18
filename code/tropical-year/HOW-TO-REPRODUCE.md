# Velmoxia Zodiac Drift Index — March equinox years

## Requirements

Use a writable copy of this directory on macOS or Linux with Python 3.9+ and a C++17 compiler available as `c++` (or set `CXX` to the compiler path). No Python packages, network access or reference CSV files are required. Preserve LF line endings.

## Run

From the directory containing `ano-tropico/`, run

```sh
cd ano-tropico/codigo
python3 reproduce.py --check
python3 reproduce.py
```

If you downloaded only this directory, start inside it and omit the first command. The first Python command verifies `SHA256SUMS`. The second repeats that check, compiles the solver, runs up to four workers and checks all output hashes against `OUTPUTS.sha256`. Runtime was 25.4 seconds on the reference system, including compilation.

## Results

The script creates or replaces three files under `output/`. The parent directory stays untouched.

| File | Data rows | Contents |
|---|---:|---|
| anual.csv | 33,001 | Astronomical year, model, percentage and matching seconds per sign |
| limites.csv | 13 | Last positive year and first return, with durations in seconds, overall and by sign |
| Ophiuchus-Cetus-Orion.csv | 331 | Days in each constellation every 100 years |

Year Y runs from apparent solar longitude 0° in Y up to the same crossing in Y+1, in Terrestrial Time. Year 0 is 1 BCE. The published Portuguese filenames, headers and labels are preserved. The six input tables supply Roman B1875 boundaries, two Vondrák pole series, VSOP87D terms, nutation terms and Berger orbital coefficients. Civil blocks from −1000 through 3000 use VSOP87D. Other blocks use a secular approximation. Mixed intervals are marked TROP_MISTO_TT.

Reference build: macOS 26.7.3 arm64, Apple Clang 21.0.0 (`-std=c++17 -O3`), Python 3.9.6. A mismatch returns a nonzero exit code and leaves generated CSVs available for inspection. Different math libraries or compilers may change low-order digits. Hash agreement tests reproducibility, not astronomical accuracy.
