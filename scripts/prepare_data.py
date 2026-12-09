"""Create nested subsets of raw log without loading the entire file."""
from pathlib import Path
import argparse
p = argparse.ArgumentParser()
p.add_argument("source", type=Path)
p.add_argument("--sizes", nargs="+", type=int, default=[100000,1000000,5000000])
p.add_argument("--out", type=Path, default=Path("data/generated"))
a = p.parse_args()
a.out.mkdir(parents=True, exist_ok=True)
for n in sorted(set(a.sizes)):
    if n <= 0: p.error("sizes must be positive")
    dest = a.out / f"hdfs_{n}.log"
    if dest.resolve() == a.source.resolve(): p.error("output equals source")
    count = 0
    with a.source.open("rb") as src, dest.open("wb") as dst:
        for line in src:
            dst.write(line); count += 1
            if count == n: break
    if count != n:
        dest.unlink(); raise SystemExit(f"Not enough lines: {count} < {n}")
    print(dest, count)
