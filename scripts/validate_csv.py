#!/usr/bin/env python3
"""
Kiểm tra tính hợp lệ và thống nhất cấu trúc CSV thực nghiệm của các thành viên.
"""

import csv
import sys
from pathlib import Path

EXPECTED_COLUMNS = [
    "algorithm",
    "problem_scope",
    "dataset",
    "graph_type",
    "V",
    "E",
    "runs",
    "mean_time_ms",
    "std_time_ms",
    "mean_basic_ops",
    "mean_relax_updates",
    "has_negative_cycle",
]

VALID_SCOPES = {"SSSP", "APSP"}
VALID_GRAPH_TYPES = {"sparse", "dense", "random", "negative", "mixed_neg_cycle"}
VALID_BOOLS = {"true", "false"}


def validate_csv(path: Path) -> list[str]:
    errors = []
    if not path.exists():
        return [f"Khong tim thay tep: {path}"]

    with path.open("r", encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        if reader.fieldnames != EXPECTED_COLUMNS:
            return [
                f"Sai cau truc cot trong {path}.\n"
                f"  Mong doi : {EXPECTED_COLUMNS}\n"
                f"  Thuc te  : {reader.fieldnames}"
            ]

        row_count = 0
        for idx, row in enumerate(reader, start=2):
            row_count += 1
            if not row["algorithm"].strip():
                errors.append(f"Dong {idx}: algorithm rong.")
            if row["problem_scope"] not in VALID_SCOPES:
                errors.append(f"Dong {idx}: problem_scope khong hop le ({row['problem_scope']}).")
            if row["graph_type"] not in VALID_GRAPH_TYPES:
                errors.append(f"Dong {idx}: graph_type khong hop le ({row['graph_type']}).")
            if row["has_negative_cycle"].lower() not in VALID_BOOLS:
                errors.append(f"Dong {idx}: has_negative_cycle phai la true/false.")

            for int_col in ("V", "E", "runs"):
                try:
                    val = int(row[int_col])
                    if val <= 0:
                        errors.append(f"Dong {idx}: {int_col} phai > 0.")
                except ValueError:
                    errors.append(f"Dong {idx}: {int_col} khong phai so nguyen ({row[int_col]}).")

            for float_col in ("mean_time_ms", "std_time_ms", "mean_basic_ops", "mean_relax_updates"):
                try:
                    val = float(row[float_col])
                    if val < 0:
                        errors.append(f"Dong {idx}: {float_col} khong duoc am.")
                except ValueError:
                    errors.append(f"Dong {idx}: {float_col} khong phai so thuc ({row[float_col]}).")

        if row_count == 0:
            errors.append(f"Tep {path} khong co dong du lieu nao.")
    return errors


def main():
    if len(sys.argv) < 2:
        print("Cach dung: python scripts/validate_csv.py <tep1.csv> [tep2.csv ...]")
        sys.exit(1)

    has_error = False
    for arg in sys.argv[1:]:
        p = Path(arg)
        errs = validate_csv(p)
        if errs:
            has_error = True
            print(f"[FAIL] {p}:")
            for e in errs:
                print(f"  - {e}")
        else:
            print(f"[PASS] {p}: Hop le chuan 12 cot.")

    sys.exit(1 if has_error else 0)


if __name__ == "__main__":
    main()
