# Velmoxia Drift Index

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25399172.svg)](https://doi.org/10.5281/zenodo.25399172)

*Your sign says so. The sky says no.*

**How often does your zodiac sign actually match the constellation the Sun is in?**

In 2026, only **11.1%** of the year. About 2,000 years ago it was about 83%. After 2852 it will be **0%** for 19,754 years in a row.

The 12 signs of Western astrology are 12 equal slices of 30° measured from the March equinox. The constellations with the same names are real regions of the sky, with official boundaries set by the International Astronomical Union (IAU) in 1930. Because the Earth's axis slowly wobbles (precession), the signs drift across the constellations. The **Velmoxia Drift Index** measures that drift: the share of each year in which the Sun is in a sign **and**, at the same time, in the constellation that has the same name.

![The Velmoxia Drift Index over one full precession cycle](figures/fig1-drift-index-full-cycle.png)

## Main results

| Result | Value |
|---|---|
| Drift Index, 2026 (March 2026 to March 2027) | **11.10%** (40.52 days) |
| First peak | about **82.9%**, around the start of the Common Era (4 BCE in the main model; the maximum is very flat) |
| Last day on which any sign matches its constellation | **21 August 2852** (Leo, about 12 minutes) |
| Years in a row with no match at all | **19,754** (2853 to 22,606) |
| First return | year **22,607** (Virgo) |
| Second peak | year **25,446**, about **80.1%** |
| Constellations on the Sun's path today | **13** (the 12 plus Ophiuchus) |
| Constellations on the Sun's path later | **15**: Cetus joins in **5365** and Orion in **6421** |

![The last day each sign meets its own constellation](figures/fig2-last-day-of-each-sign.png)

![Ophiuchus, Cetus and Orion: the constellations with no sign](figures/fig3-constellations-without-a-sign.png)

## Try it

The interactive page lets you drag through 33,000 years and see every constellation change live: [`web/index.html`](web/index.html) (English by default; add `?lang=pt`, `?lang=pt-br` or `?lang=es`). It is also live, in four languages, at [velmoxia.com/signos](https://velmoxia.com/signos/).

![Interactive page](figures/fig4-interactive-page.jpg)

## Data

| File | What it holds |
|---|---|
| `data/annual_tropical_year.csv.zip` | Every year from 3001 BCE (astronomical year −3000) to 30,000 CE: the Drift Index and the seconds of coincidence for each of the 12 signs |
| `data/annual_tropical_year_every_100_years.csv` | The same, every 100 years, easy to open |
| `data/last_and_return.csv` | For each sign: last year and day of coincidence, its duration, and the first return |
| `data/ophiuchus_cetus_orion_every_100_years.csv` | Days per year the Sun spends in Ophiuchus, Cetus and Orion |
| `data/key_events.csv` | The headline numbers above, with their exact values |

Years are astronomical (year 0 = 1 BCE, year −1 = 2 BCE). Each "year" is a **tropical year**, from one March equinox to the next. Calendar days are in the Gregorian calendar (also before 1582).

## Method

- **Sun:** apparent geocentric direction of the centre of the Sun, with annual aberration. VSOP87D from 1000 BCE to 3000 CE; outside that range, a secular Keplerian orbit with Berger's parameters.
- **Signs:** 30° sectors of ecliptic longitude measured from the true equinox of date.
- **Constellations:** the official IAU boundaries (Delporte 1930, as tabulated by Roman 1987, equinox B1875).
- **Precession:** Vondrák, Capitaine and Wallace (2011, with the 2012 correction), valid for ±200,000 years.
- **Counting:** the time in each sign and constellation is integrated over each tropical year, with adaptive steps and bisection at every boundary. Repeating 497 years with a finer step changed durations by less than 0.00021 seconds.

## How sure are we?

The numbers were computed three times, independently:

1. **Main model** (ChatGPT, "Noé"): the files in `data/`.
2. **Independent check** (Grok): JPL DE440s ephemeris with Skyfield and Astropy, over complete orbits. See `reviews/`.
3. **Independent check** (Claude): astronomy-engine and the Vondrák precession through ERFA. See `code/claude-checks/`.

They agree on 2026 to within 0.01 percentage points, on the last and return years of every sign to within 1 or 2 years, and on the entries of Cetus and Orion.

Known limits, stated openly:

- **Peak year.** The peak is so flat that its exact year depends on the method (4 BCE or 11 BCE). Its value does not: 82.88% against 82.875%.
- **Entry years of Cetus and Orion.** These depend on the model. The ecliptic grazes the corners of the boundaries at a very shallow angle, so tiny differences matter:
  - rounding the boundary coordinates moves Cetus to 5368 and Orion to 6420;
  - two standard ways of converting to the 1875 equinox differ by about 10″, which moves Cetus by about 7 years and Orion by about 20 years.
- **Durations of a few minutes.** These move by a few minutes between models, for example with or without aberration.
- **The far future.** Thousands of years ahead, the orbit of the Earth and the length of the day are less certain.

If you think a number is wrong, please open an issue. We would like to know.

## Code

- `code/tropical-year/` is the full code of the main model: a C++17 solver (`tropical.cpp`), its six input tables and `reproduce.py`. Run `python3 reproduce.py --check`, then `python3 reproduce.py`. It rebuilds the three published CSV files and checks them against `OUTPUTS.sha256`. See `HOW-TO-REPRODUCE.md`.
- `code/tropical-year/REPRODUCTION-CHECK.md` records an independent rebuild on Linux with GCC.
- `code/claude-checks/` holds the independent check scripts.

## Licence

- Code: MIT (see `LICENSE`).
- Data, figures and text: Creative Commons Attribution 4.0 (CC BY 4.0, see `LICENSE-DATA.md`).

## Author

**Bernardo Ramos Coelho** · [Velmoxia](https://velmoxia.com), Lisbon.

A father who learned science with AI. The computations were done with the help of three AI models (ChatGPT, Grok and Claude), each one checking the others. The main results were reproduced by at least two of them.

## How to cite

Ramos Coelho, B. (2026). *Velmoxia Drift Index: how often the zodiac signs match their constellations, 3001 BCE to 30,000 CE* (v1.0) [Data set]. Zenodo. https://doi.org/10.5281/zenodo.25399172

- DOI of this version (v1.0): [10.5281/zenodo.25399172](https://doi.org/10.5281/zenodo.25399172)
- DOI of all versions (always the latest): [10.5281/zenodo.25399171](https://doi.org/10.5281/zenodo.25399171)

See also `CITATION.cff`.
