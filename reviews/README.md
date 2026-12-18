# Independent reviews

- `grok_precession_cycle_100yr.csv`: the full cycle every 100 years, computed independently by Grok with the JPL DE440s ephemeris (Skyfield and Astropy), integrating over complete orbits. Columns give the percentage under several conventions (Keplerian time at mid-year, uniform longitude, Keplerian time from 1 January, fixed ecliptic) and per sign.
- Agreement with the main model: peaks (11 BCE 82.875% vs 4 BCE 82.879%; 25,446 80.151% vs 25,446 80.150%), last coincidence 2853 vs 2852, first return 22,605 vs 22,607, Cetus 5364.45 vs 5365, Orion 6420.53 vs 6421.
- An earlier version of the main model counted calendar years (1 January to 31 December). That made leap years gain a whole day whenever a passage crossed 1 January, which pulled the peaks onto leap years. It was found during review and corrected by counting tropical years; the data in `data/` are the corrected version.
