#!/usr/bin/env python3
"""
Sinh bộ 40 tệp dữ liệu thực nghiệm (8 mức V x 5 loại đồ thị) với seed cố định.
Định dạng mỗi tệp:
  Dòng 1: n m
  m dòng tiếp theo: u v w
"""

from pathlib import Path
import random

SIZES = [50, 100, 150, 200, 250, 300, 400, 500]
SEED = 20260410


def gen_unique_edges(n: int, target_m: int, rng: random.Random):
    max_m = n * (n - 1)
    target_m = min(target_m, max_m)
    edges = set()
    # Tạo khung liên thông vòng để đồ thị không quá rời rạc
    for u in range(n):
        edges.add((u, (u + 1) % n))
    while len(edges) < target_m:
        u = rng.randrange(n)
        v = rng.randrange(n)
        if u != v:
            edges.add((u, v))
    return sorted(edges)


def write_graph(path: Path, n: int, weighted_edges):
    with path.open("w", encoding="utf-8") as f:
        f.write(f"{n} {len(weighted_edges)}\n")
        for u, v, w in weighted_edges:
            f.write(f"{u} {v} {w}\n")


def main():
    out_dir = Path("tests/benchmark")
    out_dir.mkdir(parents=True, exist_ok=True)
    rng = random.Random(SEED)

    count = 0
    for n in SIZES:
        prefix = f"V{n:03d}"

        # 1. Đồ thị thưa: E ~ 2.5 * V, trọng số [1, 100]
        e1 = [(u, v, rng.randint(1, 100)) for u, v in gen_unique_edges(n, int(2.5 * n), rng)]
        write_graph(out_dir / f"{prefix}_01_sparse.txt", n, e1)

        # 2. Đồ thị dày: E ~ 0.45 * V * (V - 1), trọng số [1, 100]
        e2 = [(u, v, rng.randint(1, 100)) for u, v in gen_unique_edges(n, int(0.45 * n * (n - 1)), rng)]
        write_graph(out_dir / f"{prefix}_02_dense.txt", n, e2)

        # 3. Ngẫu nhiên: E ~ 0.15 * V * (V - 1), trọng số [1, 500]
        e3 = [(u, v, rng.randint(1, 500)) for u, v in gen_unique_edges(n, int(0.15 * n * (n - 1)), rng)]
        write_graph(out_dir / f"{prefix}_03_random.txt", n, e3)

        # 4. Cạnh âm không chu trình âm (Johnson potential: w' = w + p[u] - p[v] >= 0 khi bỏ potential)
        potentials = [rng.randint(-40, 40) for _ in range(n)]
        e4 = []
        for u, v in gen_unique_edges(n, int(0.20 * n * (n - 1)), rng):
            base_w = rng.randint(1, 50)
            w = base_w + potentials[u] - potentials[v]
            e4.append((u, v, w))
        write_graph(out_dir / f"{prefix}_04_negative.txt", n, e4)

        # 5. Hỗn hợp có chu trình âm: E ~ 4 * V + chu trình 3 đỉnh (-2, -2, -2)
        base_pairs = set(gen_unique_edges(n, 4 * n, rng))
        cycle_pairs = {(0, 1), (1, 2), (2, 0)}
        base_pairs.difference_update(cycle_pairs)
        e5 = [(u, v, rng.randint(1, 100)) for u, v in sorted(base_pairs)]
        e5.extend([(0, 1, -2), (1, 2, -2), (2, 0, -2)])
        write_graph(out_dir / f"{prefix}_05_mixed_neg_cycle.txt", n, e5)

        count += 5

    print(f"Da sinh xong {count} tep benchmark tai: {out_dir}")


if __name__ == "__main__":
    main()
