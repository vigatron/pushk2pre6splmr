#!/usr/bin/env python3
"""Runner: execute split tests, then merge tests only if split succeeded."""

import argparse
import subprocess
import sys
from pathlib import Path

from common import REPO

TESTS = Path(__file__).resolve().parent


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--utility", default=str(REPO / "build" / "pushk2pre6splmr"))
    ap.add_argument("--data-dir", default=str(REPO / "data"))
    ap.add_argument("--results-dir", default=str(REPO / "results"))
    args = ap.parse_args()

    common = ["--utility", args.utility,
              "--data-dir", args.data_dir,
              "--results-dir", args.results_dir]

    r = subprocess.run([sys.executable, str(TESTS / "test_split.py")] + common)
    if r.returncode != 0:
        print("\nSplit tests failed, skipping merge tests.")
        return r.returncode

    r = subprocess.run([sys.executable, str(TESTS / "test_merge.py")] + common)
    return r.returncode


if __name__ == "__main__":
    sys.exit(main())