#!/usr/bin/env python3
"""
Gộp các tệp CSV thực nghiệm đã kiểm chuẩn thành results/merged_summary.csv
và vẽ biểu đồ so sánh thời gian thực thi (ms) theo từng loại đồ thị.
"""

import csv
import sys
from collections import defaultdict
from pathlib import Path

from validate_csv import EXPECTED_COLUMNS, validate_csv


def main():
    if len(sys.argv) < 2:
        print("Cach dung: python scripts/merge_and_plot.py <csv_quynh> [csv_hang csv_an ...]")
        sys.exit(1)

    input_paths = [Path(p) for p in sys.argv[1:]]
    merged_rows = []

    for p in input_paths:
        errs = validate_csv(p)
        if errs:
            print(f"[LOI] {p} khong hop le:")
            for e in errs:
                print("  -", e)
            sys.exit(1)
        with p.open("r", encoding="utf-8", newline="") as f:
            reader = csv.DictReader(f)
            merged_rows.extend(list(reader))

    out_csv = Path("results/merged_summary.csv")
    out_csv.parent.mkdir(parents=True, exist_ok=True)
    with out_csv.open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=EXPECTED_COLUMNS)
        writer.writeheader()
        writer.writerows(merged_rows)
    print(f"Da gop {len(merged_rows)} dong du lieu vao {out_csv}")

    try:
        import matplotlib.pyplot as plt
    except ImportError:
        print("Canh bao: Chua cai matplotlib, bo qua buoc ve bieu do (pip install matplotlib).")
        return

    grouped = defaultdict(lambda: defaultdict(list))
    for r in merged_rows:
        label = f"{r['algorithm']} ({r['problem_scope']})"
        grouped[r["graph_type"]][label].append((int(r["V"]), float(r["mean_time_ms"])))

    charts_dir = Path("results/charts")
    charts_dir.mkdir(parents=True, exist_ok=True)

    for gtype, alg_map in grouped.items():
        plt.figure(figsize=(8, 5))
        for label, pts in sorted(alg_map.items()):
            pts.sort(key=lambda x: x[0])
            xs = [p[0] for p in pts]
            ys = [p[1] for p in pts]
            plt.plot(xs, ys, marker="o", linewidth=2, label=label)

        plt.title(f"So sanh thoi gian thuc thi - Do thi {gtype}")
        plt.xlabel("So dinh (V)")
        plt.ylabel("Thoi gian trung binh (ms)")
        plt.grid(True, linestyle="--", alpha=0.5)
        plt.legend()
        plt.tight_layout()
        out_png = charts_dir / f"compare_{gtype}.png"
        plt.savefig(out_png, dpi=150)
        plt.close()
        print(f"Da xuat bieu do: {out_png}")


if __name__ == "__main__":
    main()
