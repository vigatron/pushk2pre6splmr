#!/usr/bin/env python3
"""Split tests: split data/exolon_zone_004.scr into results/parts and verify."""

import argparse
import sys
from pathlib import Path

from common import (
    REPO,
    PARTS,
    EXPECTED_SIZES,
    run,
    check,
    part_path,
)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--utility", default=str(REPO / "build" / "pushk2pre6splmr"))
    ap.add_argument("--data-dir", default=str(REPO / "data"))
    ap.add_argument("--results-dir", default=str(REPO / "results"))
    args = ap.parse_args()

    data = Path(args.data_dir) / "exolon_zone_004.scr"
    parts = Path(args.results_dir) / "parts"
    failures = []

    print("== CLI checks ==")
    r = run(args.utility, ["-v"])
    check(r.returncode == 0 and "0.1.0" in r.stdout, "-v prints version 0.1.0", failures)

    r = run(args.utility, ["--version"])
    check(r.returncode == 0 and "0.1.0" in r.stdout, "--version prints version 0.1.0", failures)

    r = run(args.utility, [])
    check(r.returncode == 0, "no arguments returns 0", failures)

    r = run(args.utility, ["-splitfile", str(data)])
    check(r.returncode == 1, "missing mode returns 1", failures)

    r = run(args.utility, ["-split", "-splitfolder", str(parts), "-splitarr", "1.2.3"])
    check(r.returncode == 1, "missing -splitfile returns 1", failures)

    r = run(args.utility, ["-split", "-splitfile", str(data),
                           "-splitfolder", str(parts), "-splitarr", "100.200"])
    check(r.returncode == 1, "size sum mismatch returns 1", failures)

    r = run(args.utility, ["-split", "-splitfile", str(data),
                           "-splitfolder", str(parts), "-splitarr", "1.2.x"])
    check(r.returncode == 1, "non-numeric segment returns 1", failures)

    r = run(args.utility, ["-split", "-bogus"])
    check(r.returncode == 1, "unknown option returns 1", failures)

    print("== split run ==")
    r = run(args.utility, ["-split", "-splitfile", str(data),
                           "-splitfolder", str(parts),
                           "-splitarr", ".".join(PARTS)])
    check(r.returncode == 0, "split exit code 0", failures)

    for i, size in enumerate(EXPECTED_SIZES):
        p = part_path(parts, data.name, i)
        check(p.exists(), f"part {i} exists", failures)
        if p.exists():
            check(p.stat().st_size == size,
                  f"part {i} size == {size} (got {p.stat().st_size})", failures)

    # Independent reassembly in Python must match the original byte-for-byte.
    original = data.read_bytes()
    rebuilt = b"".join(part_path(parts, data.name, i).read_bytes()
                       for i in range(len(EXPECTED_SIZES)))
    check(rebuilt == original, "concatenated parts match original", failures)

    print()
    if failures:
        print(f"FAILED: {len(failures)} check(s)")
        return 1
    print("ALL SPLIT TESTS PASSED")
    return 0


if __name__ == "__main__":
    sys.exit(main())