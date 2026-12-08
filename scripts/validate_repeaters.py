#!/usr/bin/env python3
"""Validate Code/repeaters.csv against EVBoard_AirRadar firmware constraints.

Checks:
  - Strict UTF-8 decoding and rptFold() compatibility (no mojibake or unmapped symbols)
  - Exact 21-column CSV header schema and per-row column counts
  - Valid band enum and numeric rx (and tx when required), matching band ranges
  - Valid lat/lon pairs within Turkey firmware bounds (30..45 N, 20..50 E) when present
  - No exact duplicate (city, rx, tx, mode, lat, lon) rows
  - Valid status, loc, and tone_dir enums, and numeric optional fields (tone, alt, cc, dmr_id)
  - Total row count within firmware RPT_MAX (1200)
  - Warnings when folded field lengths exceed Rpt struct buffers
    (city[16], district[16], place[30], call[10], mode[12], op[10], ts[6], note[72])
"""

from __future__ import annotations

import argparse
import csv
import sys
from collections import defaultdict
from pathlib import Path

EXPECTED_HEADER = [
    "city",
    "district",
    "place",
    "callsign",
    "mode",
    "band",
    "rx",
    "tx",
    "tone",
    "tone_dir",
    "lat",
    "lon",
    "loc",
    "alt",
    "cc",
    "ts",
    "dmr_id",
    "status",
    "operator",
    "sources",
    "note",
]

# Non-ASCII characters explicitly mapped by rptFold() in EVBoard_AirRadar.ino
RPTFOLD_MAP = {
    "Ç": "C",
    "ç": "c",
    "Ö": "O",
    "ö": "o",
    "Ü": "U",
    "ü": "u",
    "Â": "A",
    "â": "a",
    "Î": "I",
    "î": "i",
    "Û": "U",
    "û": "u",
    "Ğ": "G",
    "ğ": "g",
    "İ": "I",
    "ı": "i",
    "Ş": "S",
    "ş": "s",
}

FORBIDDEN_MOJIBAKE = set("ðþýÐÞÝ°")

VALID_BANDS = {
    "HF": (1.8, 30.0),
    "VHF": (30.0, 300.0),
    "UHF": (300.0, 3000.0),
    "SHF": (3000.0, 30000.0),
}
VALID_STATUSES = {"active", "passive", "disputed", "maintenance"}
VALID_LOCS = {"", "A", "B", "C"}
VALID_TONE_DIRS = {"", "TX", "RX", "TX+RX", "RX+TX"}

# Firmware limits from EVBoard_AirRadar.ino: struct Rpt { ... } and RPT_MAX
RPT_MAX = 1200
STRUCT_LIMITS = {
    "city": 16,
    "district": 16,
    "place": 30,
    "callsign": 10,
    "mode": 12,
    "operator": 10,
    "ts": 6,
    "note": 72,
}


def rpt_fold(text: str) -> str:
    """Mirror firmware rptFold() character mapping."""
    out = []
    for ch in text:
        if ord(ch) < 0x80:
            out.append(ch)
        else:
            out.append(RPTFOLD_MAP.get(ch, "?"))
    return "".join(out)


def check_text_cleanliness(line_no: int, col: str, value: str, errors: list[str]) -> None:
    for ch in value:
        cp = ord(ch)
        if cp < 0x20 or cp == 0x7F:
            errors.append(f"L{line_no} [{col}]: control character U+{cp:04X}")
        elif ch in FORBIDDEN_MOJIBAKE:
            errors.append(
                f"L{line_no} [{col}]: mojibake/unmapped symbol {ch!r} (U+{cp:04X}) in {value!r}"
            )
        elif cp >= 0x80 and ch not in RPTFOLD_MAP:
            errors.append(
                f"L{line_no} [{col}]: non-ASCII char {ch!r} (U+{cp:04X}) not mapped by rptFold()"
            )


def parse_float(value: str) -> float | None:
    try:
        return float(value)
    except ValueError:
        return None


def validate_csv(csv_path: Path) -> tuple[int, list[str], list[str], dict[str, int]]:
    errors: list[str] = []
    warnings: list[str] = []
    trunc_counts: dict[str, int] = defaultdict(int)

    if not csv_path.is_file():
        return 0, [f"File not found: {csv_path}"], warnings, trunc_counts

    raw_bytes = csv_path.read_bytes()
    try:
        raw_bytes.decode("utf-8")
    except UnicodeDecodeError as exc:
        return 0, [f"Invalid UTF-8 encoding: {exc}"], warnings, trunc_counts

    row_count = 0
    seen_exact: dict[tuple[str, str, str, str, str, str], int] = {}

    with csv_path.open("r", encoding="utf-8", newline="") as handle:
        reader = csv.reader(handle)
        try:
            header = next(reader)
        except StopIteration:
            return 0, ["CSV file is empty"], warnings, trunc_counts

        # Strip optional UTF-8 BOM from first header cell if present
        if header and header[0].startswith("\ufeff"):
            header[0] = header[0].lstrip("\ufeff")

        if header != EXPECTED_HEADER:
            errors.append(
                f"Header mismatch:\n  expected: {EXPECTED_HEADER}\n  actual:   {header}"
            )
            return 0, errors, warnings, trunc_counts

        for line_no, raw_row in enumerate(reader, start=2):
            if not raw_row or all(cell == "" for cell in raw_row):
                errors.append(f"L{line_no}: empty row")
                continue

            if len(raw_row) != len(EXPECTED_HEADER):
                errors.append(
                    f"L{line_no}: expected {len(EXPECTED_HEADER)} columns, got {len(raw_row)}"
                )
                continue

            row_count += 1
            row = dict(zip(EXPECTED_HEADER, raw_row))

            # Cleanliness / encoding checks on all columns
            for col, val in row.items():
                check_text_cleanliness(line_no, col, val, errors)
                if val != val.strip():
                    warnings.append(f"L{line_no} [{col}]: leading/trailing whitespace in {val!r}")

            city = row["city"]
            mode = row["mode"]
            band = row["band"]
            rx_s = row["rx"]
            tx_s = row["tx"]
            lat_s = row["lat"]
            lon_s = row["lon"]
            loc = row["loc"]
            tone_s = row["tone"]
            tone_dir = row["tone_dir"]
            alt_s = row["alt"]
            cc_s = row["cc"]
            dmr_s = row["dmr_id"]
            status = row["status"]

            if not city:
                errors.append(f"L{line_no}: empty city")
            if not mode:
                errors.append(f"L{line_no}: empty mode")

            # Band & frequencies
            if band not in VALID_BANDS:
                errors.append(f"L{line_no}: invalid band {band!r}")

            rx_val = parse_float(rx_s) if rx_s else None
            if rx_val is None or rx_val < 1.0:
                errors.append(f"L{line_no}: missing or invalid rx frequency {rx_s!r}")
            elif band in VALID_BANDS:
                lo_mhz, hi_mhz = VALID_BANDS[band]
                if not (lo_mhz <= rx_val <= hi_mhz):
                    errors.append(
                        f"L{line_no}: rx {rx_val} MHz outside {band} range ({lo_mhz}-{hi_mhz} MHz)"
                    )

            is_cross = mode.upper() == "CROSS"
            if tx_s:
                tx_val = parse_float(tx_s)
                if tx_val is None or tx_val < 1.0:
                    errors.append(f"L{line_no}: invalid tx frequency {tx_s!r}")
            elif not is_cross:
                errors.append(f"L{line_no}: missing tx frequency for non-CROSS mode {mode!r}")
            else:
                warnings.append(
                    f"L{line_no}: CROSS repeater ({city} {row['place']}) has empty tx"
                )

            # Coordinates
            if bool(lat_s) != bool(lon_s):
                errors.append(f"L{line_no}: partial coordinates lat={lat_s!r}, lon={lon_s!r}")
            elif lat_s and lon_s:
                lat_val = parse_float(lat_s)
                lon_val = parse_float(lon_s)
                if lat_val is None or lon_val is None:
                    errors.append(
                        f"L{line_no}: non-numeric coordinates lat={lat_s!r}, lon={lon_s!r}"
                    )
                elif not (30.0 <= lat_val <= 45.0 and 20.0 <= lon_val <= 50.0):
                    errors.append(
                        f"L{line_no}: coordinates ({lat_val}, {lon_val}) outside firmware bounds (30..45N, 20..50E)"
                    )

            # Enums & optional numerics
            if status not in VALID_STATUSES:
                errors.append(f"L{line_no}: invalid status {status!r}")
            if loc not in VALID_LOCS:
                errors.append(f"L{line_no}: invalid loc {loc!r}")
            if tone_dir not in VALID_TONE_DIRS:
                errors.append(f"L{line_no}: invalid tone_dir {tone_dir!r}")
            if tone_s and parse_float(tone_s) is None:
                errors.append(f"L{line_no}: non-numeric tone {tone_s!r}")
            if alt_s and parse_float(alt_s) is None:
                errors.append(f"L{line_no}: non-numeric alt {alt_s!r}")
            if cc_s and (not cc_s.isdigit() or not (0 <= int(cc_s) <= 15)):
                errors.append(f"L{line_no}: invalid DMR color code cc={cc_s!r}")
            if dmr_s and not dmr_s.isdigit():
                errors.append(f"L{line_no}: non-integer dmr_id {dmr_s!r}")

            # Exact duplicate check on (city, rx, tx, mode, lat, lon)
            dup_key = (city, rx_s, tx_s, mode, lat_s, lon_s)
            if dup_key in seen_exact:
                errors.append(
                    f"L{line_no}: exact duplicate of L{seen_exact[dup_key]} on "
                    f"(city={city!r}, rx={rx_s!r}, tx={tx_s!r}, mode={mode!r}, lat={lat_s!r}, lon={lon_s!r})"
                )
            else:
                seen_exact[dup_key] = line_no

            # Struct truncation warnings against Rpt buffer sizes (N - 1 chars + NUL)
            for col, buf_size in STRUCT_LIMITS.items():
                folded = rpt_fold(row[col])
                max_chars = buf_size - 1
                if len(folded) > max_chars:
                    trunc_counts[col] += 1
                    warnings.append(
                        f"L{line_no} [{col}]: folded length {len(folded)} > {max_chars} "
                        f"(struct Rpt {col}[{buf_size}]): {row[col]!r}"
                    )

    if row_count > RPT_MAX:
        errors.append(f"Total rows ({row_count}) exceed firmware RPT_MAX ({RPT_MAX})")

    return row_count, errors, warnings, trunc_counts


def main() -> int:
    default_csv = Path(__file__).resolve().parent.parent / "Code" / "repeaters.csv"
    parser = argparse.ArgumentParser(description="Validate Code/repeaters.csv")
    parser.add_argument(
        "csv_path",
        nargs="?",
        type=Path,
        default=default_csv,
        help=f"Path to repeaters.csv (default: {default_csv})",
    )
    parser.add_argument(
        "--strict-warnings",
        action="store_true",
        help="Exit non-zero if any warnings are emitted",
    )
    parser.add_argument(
        "-v",
        "--verbose",
        action="store_true",
        help="Print every individual warning line",
    )
    args = parser.parse_args()

    row_count, errors, warnings, trunc_counts = validate_csv(args.csv_path)

    print(f"Validated {args.csv_path}: {row_count} data rows")
    if trunc_counts:
        summary = ", ".join(
            f"{col}[{STRUCT_LIMITS[col]}]={cnt}"
            for col, cnt in sorted(trunc_counts.items())
        )
        print(f"Truncation warnings ({sum(trunc_counts.values())} fields): {summary}")
    else:
        print("Truncation warnings: 0")

    other_warnings = [w for w in warnings if "(struct Rpt " not in w]
    for w in other_warnings:
        print(f"WARN: {w}")

    if args.verbose:
        for w in warnings:
            if "(struct Rpt " in w:
                print(f"WARN: {w}")

    if errors:
        print(f"FAILED with {len(errors)} error(s):", file=sys.stderr)
        for err in errors:
            print(f"  ERROR: {err}", file=sys.stderr)
        return 1

    if args.strict_warnings and warnings:
        print(f"FAILED (--strict-warnings) with {len(warnings)} warning(s)", file=sys.stderr)
        return 1

    print(f"OK: 0 errors, {len(warnings)} warning(s)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
