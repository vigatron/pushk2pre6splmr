#!/usr/bin/env python3
"""Shared helpers for pushk2pre6splmr tests."""

import hashlib
import subprocess
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
PARTS = ["2048", "2048", "2048", "768"]
EXPECTED_SIZES = [2048, 2048, 2048, 768]


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def run(utility, args):
    return subprocess.run(
        [utility] + args, capture_output=True, text=True
    )


def check(cond, msg, failures):
    if cond:
        print(f"  ok   - {msg}")
    else:
        print(f"  FAIL - {msg}")
        failures.append(msg)


def part_path(folder, base, index):
    return Path(folder) / f"{base}.vhpart{index}"