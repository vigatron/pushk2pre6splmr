#!/usr/bin/env python3
"""Merge tests: glue results/parts into results/restored.scr and verify."""

import argparse
import sys
from pathlib import Path

from common import (
    REPO,
    PARTS,
    run,
    check,
    sha256,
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
    restored = Path(args.results_dir) / "restored.scr"
    failures = []

    if not all(part_path(parts, data.name, i).exists() for i in range(len(PARTS))):
        print("ERROR: parts missing, run test_split.py first")
        return 1

    print("== CLI checks ==")
    r = run(args.utility, ["-merge", "-mergefolder", str(parts), "-mergecount", "4"])
    check(r.returncode == 1, "missing -mergefile returns 1", failures)

    r = run(args.utility, ["-merge", "-mergefile", str(restored), "-mergefolder", str(parts)])
    check(r.returncode == 1, "missing -mergecount returns 1", failures)

    r = run(args.utility, ["-merge", "-mergefile", str(restored),
                           "-mergefolder", str(parts), "-mergecount", "99"])
    check(r.returncode == 1, "mergecount too large returns 1", failures)

    print("== merge run ==")
    r = run(args.utility, ["-merge", "-mergefile", str(restored),
                           "-mergefolder", str(parts), "-mergecount", str(len(PARTS))])
    check(r.returncode == 0, "merge exit code 0", failures)

    check(restored.exists(), "restored file exists", failures)
    if restored.exists():
        check(restored.stat().st_size == data.stat().st_size,
              "restored size matches original", failures)
        check(sha256(restored) == sha256(data),
              "restored SHA-256 matches original", failures)
        check(restored.read_bytes() == data.read_bytes(),
              "restored bytes match original", failures)

    print()
    if failures:
        print(f"FAILED: {len(failures)} check(s)")
        return 1
    print("ALL MERGE TESTS PASSED")
    return 0


if __name__ == "__main__":
    sys.exit(main())