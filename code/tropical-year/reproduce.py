"""Recompute the Velmoxia March-to-March series without reading any reference CSV."""
import csv
import hashlib
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor

ROOT = Path(__file__).resolve().parent
OUTPUT = ROOT / "output"
FIRST, LAST = -3000, 30000
# The last tropical year ends in the next civil block.
BLOCKS = [(-3000, -1001), (-1000, -1), (0, 999), (1000, 1999),
          (2000, 2999), (3000, 30001)]
SIGNS = "Ari Tau Gem Cnc Leo Vir Lib Sco Sgr Cap Aqr Psc".split()
# Preserve the original output contract, including Portuguese data labels.
LABELS = ("Total Carneiro Touro Gémeos Caranguejo Leão Virgem Balança "
          "Escorpião Sagitário Capricórnio Aquário Peixes").split()


def verify(manifest, directory):
    failed = []
    for line in (ROOT / manifest).read_text(encoding="utf-8").splitlines():
        expected, name = line.split(maxsplit=1)
        actual = hashlib.sha256((directory / name).read_bytes()).hexdigest()
        if actual != expected:
            failed.append(name)
        print(actual, name, "OK" if actual == expected else "MISMATCH", flush=True)
    if failed:
        raise SystemExit("SHA-256 mismatch: " + ", ".join(failed))


def compute_blocks(work):
    binary = work / "tropical"
    subprocess.run([os.environ.get("CXX", "c++"), "-std=c++17", "-O3",
                    "tropical.cpp", "-o", binary], cwd=ROOT, check=True)

    def integrate(bounds):
        first, last = bounds
        path = work / f"part-{first}.csv"
        with path.open("wb") as stream:
            subprocess.run([binary, str(first), str(last)], cwd=ROOT,
                           stdout=stream, check=True)
        return path

    blocks = {}
    with ThreadPoolExecutor(max_workers=4) as pool:
        for path in pool.map(integrate, BLOCKS):
            with path.open(encoding="ascii") as stream:
                for year, *values in csv.reader(stream):
                    if len(values) != 33 or int(year) in blocks:
                        raise ValueError(f"Invalid civil block {year}")
                    blocks[int(year)] = list(map(float, values))
    if sorted(blocks) != list(range(FIRST, LAST + 2)):
        raise ValueError("Incomplete civil coverage")
    return blocks


def tropical_year(blocks, year):
    # Combine the post-equinox part of Y with the pre-equinox part of Y+1.
    current, following = blocks[year], blocks[year + 1]
    days = [a + b for a, b in zip(current[17:], following[1:17])]
    length = days[-1]
    if not (364 < length < 367 and
            abs(length - (following[0] - current[0])) < 1e-7):
        raise ValueError(f"Invalid equinox interval for {year}")
    return [sum(days[:12]) * 100 / length] + days


def model(year):
    if -1000 <= year < 3000:
        return "TROP_VSOP_TT"
    if year in (-1001, 3000):
        return "TROP_MISTO_TT"
    return "TROP_SEC_N_TT"


def limits(series):
    # Split inside the common zero interval, far from either transition.
    for index, name in enumerate(LABELS):
        end = max(y for y, row in series.items() if y < 10000 and row[index] > 0)
        back = min(y for y, row in series.items() if y > 10000 and row[index] > 0)

        def seconds(year):
            row = series[year]
            days = row[index] if index else sum(row[1:13])
            return round(days * 86400, 5)

        yield [name, end, back, seconds(end), seconds(back)]


def write(name, header, rows):
    with (OUTPUT / name).open("w", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream, lineterminator="\n")
        writer.writerow(header)
        writer.writerows(rows)


def main():
    start = time.monotonic()
    verify("SHA256SUMS", ROOT)
    if sys.argv[1:] == ["--check"]:
        return
    if len(sys.argv) != 1:
        raise SystemExit("Usage: python3 reproduce.py [--check]")
    with tempfile.TemporaryDirectory(dir=ROOT) as folder:
        blocks = compute_blocks(Path(folder))
    series = {y: tropical_year(blocks, y) for y in range(FIRST, LAST + 1)}
    OUTPUT.mkdir(exist_ok=True)
    write("anual.csv", ["ano_astro", "modelo", "percentagem"] +
          [code + "_seg" for code in SIGNS],
          ([year, model(year), f"{row[0]:.10f}",
            *[f"{v * 86400:.5f}" for v in row[1:13]]]
           for year, row in series.items()))
    write("limites.csv", ["nome", "ultimo", "primeiro_regresso", "seg_ultimo",
                          "seg_regresso"], limits(series))
    write("Ophiuchus-Cetus-Orion.csv",
          ["ano", "Ophiuchus_dias", "Cetus_dias", "Orion_dias"],
          ([year, *[f"{v:.10f}" for v in series[year][13:16]]]
           for year in range(FIRST, LAST + 1, 100)))
    print(f"Elapsed: {time.monotonic() - start:.1f} seconds")
    verify("OUTPUTS.sha256", OUTPUT)


if __name__ == "__main__":
    main()
