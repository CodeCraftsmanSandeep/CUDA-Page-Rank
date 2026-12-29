#!/usr/bin/env python3
"""Validate the serial PageRank baseline on the sample graph."""

from __future__ import annotations

import math
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BINARY = ROOT / "bin" / "pagerank_serial"
GRAPH = ROOT / "examples" / "sample_graph.txt"
RANK_RE = re.compile(r"pageRank\[(\d+)\] = ([0-9.]+)")


def main() -> int:
    if not BINARY.exists():
        print(f"missing binary: {BINARY}", file=sys.stderr)
        return 1

    result = subprocess.run(
        [str(BINARY)],
        input=GRAPH.read_text(),
        text=True,
        capture_output=True,
        check=False,
    )
    if result.returncode != 0:
        print(result.stdout)
        print(result.stderr, file=sys.stderr)
        return result.returncode

    ranks = {int(node): float(value) for node, value in RANK_RE.findall(result.stdout)}
    if len(ranks) != 4:
        print(result.stdout)
        print(f"expected 4 rank values, found {len(ranks)}", file=sys.stderr)
        return 1

    values = [ranks[i] for i in range(4)]
    if any(not math.isfinite(v) or v <= 0.0 for v in values):
        print(f"invalid ranks: {values}", file=sys.stderr)
        return 1

    total = sum(values)
    if abs(total - 1.0) > 1e-3:
        print(f"ranks should sum to 1, got {total:.6f}: {values}", file=sys.stderr)
        return 1

    # Vertex 2 has the most incoming edges in the sample graph.
    if ranks[2] != max(values):
        print(f"expected vertex 2 to rank highest, got {ranks}", file=sys.stderr)
        return 1

    print(result.stdout.strip())
    print(f"PASS: ranks sum to {total:.6f} and vertex 2 is highest")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
