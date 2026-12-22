#!/usr/bin/env python3
"""Compile, execute, time, and verify per-day Advent of Code C++ solutions."""
""" All inputs are for user #5993971"""

import argparse
import json
import re
import subprocess
import sys
import time
from pathlib import Path
from typing import Literal, TypedDict, cast

ROOT = Path(__file__).resolve().parent
BUILD_DIR = ROOT / "build"
ANSWERS_PATH = ROOT / "answers.json"
DAY_RE = re.compile(r"^day(\d+)$")
PART_RE = re.compile(r"^part(\d+)\.cpp$")

AnswersMap = dict[str, dict[str, str | int | None]]


class PartResult(TypedDict):
    day: str
    part: str
    status: Literal["PASS", "OK", "FAIL", "SKIP"]
    time_ns: int
    actual: str
    expected: str | None
    note: str


def format_duration(ns: int) -> str:
    if ns < 1_000_000:
        return f"{ns / 1_000:.1f} µs"
    return f"{ns / 1_000_000:.2f} ms"


def load_answers() -> AnswersMap:
    if not ANSWERS_PATH.exists():
        return {}
    with ANSWERS_PATH.open("r", encoding="utf-8") as f:
        return cast(AnswersMap, json.load(f))


def ensure_binary(src: Path, binary: Path, force_build: bool = False) -> tuple[bool, str]:
    needs_build = force_build or not binary.exists() or src.stat().st_mtime > binary.stat().st_mtime
    if not needs_build:
        return True, ""
    binary.parent.mkdir(parents=True, exist_ok=True)
    uses_ortools = "ortools/" in src.read_text(encoding="utf-8", errors="ignore")
    if uses_ortools:
        cmd = [
            "clang++",
            "-std=c++20",
            "-O2",
            "-I/opt/homebrew/include",
            "-L/opt/homebrew/lib",
            "-Wl,-rpath,/opt/homebrew/lib",
            str(src),
            "-lortools",
            "-labsl_log_internal_message",
            "-labsl_log_internal_check_op",
            "-o",
            str(binary),
        ]
    else:
        cmd = ["g++", "-std=c++17", "-O2", str(src), "-o", str(binary)]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.returncode != 0:
        return False, proc.stderr.strip()
    return True, ""


def run_part(
    day_dir: Path,
    src: Path,
    binary: Path,
    expected: str | int | None,
    timeout: float | None,
) -> PartResult:
    day_name = day_dir.name
    part_name = src.stem
    input_path = day_dir / "input.txt"

    stdin_data = b""
    if input_path.exists():
        stdin_data = input_path.read_bytes()

    if not stdin_data.strip():
        # Empty input.txt: still skip if it's a stub or produces nothing,
        # but don't crash on solutions expecting input.
        pass

    start = time.perf_counter_ns()
    try:
        proc = subprocess.run(
            [str(binary)],
            cwd=str(day_dir),
            input=stdin_data,
            capture_output=True,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired:
        elapsed = time.perf_counter_ns() - start
        return {
            "day": day_name,
            "part": part_name,
            "status": "FAIL",
            "time_ns": elapsed,
            "actual": "<timeout>",
            "expected": None if expected is None else str(expected),
            "note": f"exceeded {timeout}s timeout",
        }
    elapsed = time.perf_counter_ns() - start

    actual = proc.stdout.decode("utf-8", errors="replace").rstrip()
    if proc.returncode != 0:
        return {
            "day": day_name,
            "part": part_name,
            "status": "FAIL",
            "time_ns": elapsed,
            "actual": actual or f"<exit {proc.returncode}>",
            "expected": None if expected is None else str(expected),
            "note": proc.stderr.decode("utf-8", errors="replace").strip(),
        }

    if actual == "":
        return {
            "day": day_name,
            "part": part_name,
            "status": "SKIP",
            "time_ns": elapsed,
            "actual": "",
            "expected": None if expected is None else str(expected),
            "note": "empty output (unsolved)",
        }

    if expected is None or str(expected).strip() == "":
        return {
            "day": day_name,
            "part": part_name,
            "status": "OK",
            "time_ns": elapsed,
            "actual": actual,
            "expected": None,
            "note": "no expected answer",
        }

    exp_str = str(expected).rstrip()
    if actual == exp_str:
        return {
            "day": day_name,
            "part": part_name,
            "status": "PASS",
            "time_ns": elapsed,
            "actual": actual,
            "expected": exp_str,
            "note": "",
        }
    return {
        "day": day_name,
        "part": part_name,
        "status": "FAIL",
        "time_ns": elapsed,
        "actual": actual,
        "expected": exp_str,
        "note": f"actual={actual!r} expected={exp_str!r}",
    }


def main() -> int:
    parser = argparse.ArgumentParser(description="Run Advent of Code C++ solutions.")
    parser.add_argument("--day", type=int, help="Filter to a single day number (e.g. 9)")
    parser.add_argument("--part", type=int, choices=[1, 2], help="Filter to part 1 or 2")
    parser.add_argument("--build", action="store_true", help="Force recompile selected parts")
    parser.add_argument("--timeout", type=float, default=10.0, help="Per-part timeout in seconds (default: 10)")
    args = parser.parse_args()

    answers = load_answers()

    day_dirs: list[tuple[int, Path]] = []
    for entry in ROOT.iterdir():
        if entry.is_dir():
            m = DAY_RE.match(entry.name)
            if m:
                day_num = int(m.group(1))
                if args.day is None or day_num == args.day:
                    day_dirs.append((day_num, entry))
    day_dirs.sort(key=lambda x: x[0])

    results: list[PartResult] = []
    for _, day_dir in day_dirs:
        part_files: list[tuple[int, Path]] = []
        for entry in day_dir.iterdir():
            m = PART_RE.match(entry.name)
            if m:
                part_num = int(m.group(1))
                if args.part is None or part_num == args.part:
                    part_files.append((part_num, entry))
        part_files.sort(key=lambda x: x[0])

        for _, src in part_files:
            part_name = src.stem
            binary = BUILD_DIR / day_dir.name / part_name
            ok, err = ensure_binary(src, binary, force_build=args.build)
            if not ok:
                results.append({
                    "day": day_dir.name,
                    "part": part_name,
                    "status": "FAIL",
                    "time_ns": 0,
                    "actual": "<compile error>",
                    "expected": None,
                    "note": err.splitlines()[0] if err else "compile failed",
                })
                continue

            expected = answers.get(day_dir.name, {}).get(part_name)
            results.append(run_part(day_dir, src, binary, expected, args.timeout))

    # Print table
    print(f"{'Day':<8} {'Part':<8} {'Status':<8} {'Time':>12}   {'Output / Details'}")
    print("-" * 76)
    total_ns = 0
    solved = passed = failed = skipped = 0

    for r in results:
        total_ns += r["time_ns"]
        status = r["status"]
        if status == "PASS":
            passed += 1
            solved += 1
            detail = r["actual"]
        elif status == "OK":
            solved += 1
            detail = f"{r['actual']} ({r['note']})"
        elif status == "FAIL":
            failed += 1
            solved += 1
            detail = r["note"] or r["actual"]
        else:
            skipped += 1
            detail = r["note"]

        # Truncate very long output lines for clean table display
        if len(detail) > 60:
            detail = detail[:57] + "..."
        print(f"{r['day']:<8} {r['part']:<8} {status:<8} {format_duration(r['time_ns']):>12}   {detail}")

    print("-" * 76)
    print(
        f"Total time: {format_duration(total_ns)} | "
        f"Solved: {solved} | Passed: {passed} | Failed: {failed} | Skipped: {skipped}"
    )
    return 1 if failed > 0 else 0


if __name__ == "__main__":
    sys.exit(main())
