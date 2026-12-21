# Đề tài 10: Đường Đi Ngắn Nhất Trên Đồ Thị (Shortest Paths)

**Môn học:** Phân tích và Thiết kế Thuật toán — Khoa Công nghệ Thông tin, Trường Đại học Mở TP. Hồ Chí Minh  
**Giảng viên hướng dẫn:** Dương Thái Bảo  
**Nhóm thực hiện:**
- **Nguyễn Thị Kim Hằng** — Thuật toán **Dijkstra** (Mảng tuyến tính & Binary Heap)
- **Phan Nguyễn Minh Ân** — Thuật toán **Bellman-Ford** (Standard & EarlyExit)
- **Lê Thị Ngọc Quỳnh** — Thuật toán **Floyd-Warshall** & Tổng hợp thực nghiệm CSV

---

## 1. Tổng quan & So sánh 3 thuật toán

| Tiêu chí | Dijkstra (Hằng) | Bellman-Ford (Ân) | Floyd-Warshall (Quỳnh) |
|---|---|---|---|
| **Phạm vi bài toán** | SSSP (một nguồn → mọi đỉnh) | SSSP (một nguồn → mọi đỉnh) | APSP (mọi cặp đỉnh) |
| **Chiến lược thiết kế** | Tham lam (Greedy) | Nới lỏng cạnh (Relaxation) | Quy hoạch động (Dynamic Programming) |
| **Biến thể cài đặt** | Mảng tuyến tính & Binary Heap (Min-Heap) | `BF_Standard` & `BF_EarlyExit` (dừng sớm) | Ma trận kề + ma trận truy vết `nextHop` |
| **Độ phức tạp thời gian (SSSP)** | $O(V^2)$ (Mảng) / $O((V+E)\log V)$ (Heap) | $O(V \cdot E)$ | — |
| **Độ phức tạp thời gian (APSP)** | $O(V \cdot (V+E)\log V)$ (chạy $V$ lần) | $O(V^2 \cdot E)$ (chạy $V$ lần) | $\Theta(V^3)$ |
| **Độ phức tạp bộ nhớ** | $O(V + E)$ | $O(V + E)$ | $\Theta(V^2)$ |
| **Hỗ trợ cạnh trọng số âm** | Không | Có | Có |
| **Phát hiện chu trình âm** | Không | Có (vòng lặp nới lỏng thứ $V$) | Có (`dist[k][k] < 0` & kiểm tra cặp $-\infty$) |
| **Bài tập luyện tập** | LeetCode 743, CSES Shortest Routes I (1671) | CSES High Score (1673) | LeetCode 1334 |

---

## 2. Cấu trúc thư mục chuẩn của nhóm

```text
DeTai10_ShortestPaths/
├── src/
│   ├── README.md                        # Tài liệu hướng dẫn chung cho cả 3 thuật toán
│   ├── dijkstra/                        # (Hằng) Mã nguồn C++17 Dijkstra (Array & Binary Heap) + LeetCode 743 / CSES 1671
│   ├── bellman_ford/                    # (Ân) Mã nguồn C++ Bellman-Ford (Standard & EarlyExit) + CSES 1673
│   ├── floyd_warshall.hpp               # (Quỳnh) Thư viện lõi Floyd-Warshall (ma trận kề, truy vết, chu trình âm)
│   ├── floyd_warshall_cli.cpp           # (Quỳnh) Chạy CLI đọc đồ thị & truy vết đường đi u -> v
│   ├── test_floyd_warshall.cpp          # (Quỳnh) 5 bộ unit test tự động cho 7 trường hợp biên
│   ├── benchmark_floyd_warshall.cpp     # (Quỳnh) Benchmark 40 bộ dữ liệu (5 lần/bộ) & xuất CSV
│   └── leetcode_1334.cpp                # (Quỳnh) Lời giải C++17 bài LeetCode 1334
├── tests/
│   ├── edge_cases/                      # Các bộ kiểm thử chức năng & trường hợp biên (thưa, dày, âm, chu trình âm, INF, đa cạnh)
│   └── benchmark/                       # 40 bộ dữ liệu thực nghiệm chuẩn hóa (V = 50..500 × 5 loại đồ thị)
├── results/
│   ├── ket_qua_dijkstra.csv             # (Hằng) Kết quả thực nghiệm Dijkstra (SSSP & n×Dijkstra APSP)
│   ├── ket_qua_bellman_ford.csv         # (Ân) Kết quả thực nghiệm Bellman-Ford (SSSP & n×BF APSP)
│   ├── floyd_warshall_summary.csv       # (Quỳnh) Kết quả thực nghiệm Floyd-Warshall (C++17, g++ -O2)
│   ├── schema_template.csv              # Mẫu chuẩn CSV 12 cột để gộp dữ liệu chung
│   └── charts/                          # Biểu đồ thời gian thực thi (ms) & số phép toán trung bình
└── scripts/
    ├── generate_tests.py                # Sinh bộ dữ liệu benchmark (seed cố định)
    ├── validate_csv.py                  # Kiểm tra tính thống nhất định dạng CSV
    ├── merge_and_plot.py                # Gộp CSV của 3 thuật toán & vẽ biểu đồ so sánh
    └── run_benchmark.ps1                # Script biên dịch, chạy test & đo benchmark tự động
```

---

## 3. Quy chuẩn dữ liệu đầu vào & Định dạng CSV

### 3.1 Định dạng tệp đồ thị đầu vào (`.txt`)
- **Dòng 1:** `n m` (số đỉnh $n$, số cạnh $m$; đỉnh đánh số từ `0` đến `n - 1`).
- **`m` dòng tiếp theo:** `u v w` (cạnh có hướng từ `u` đến `v` với trọng số nguyên `w`).

### 3.2 Định dạng CSV kết quả thực nghiệm
- **Dijkstra (`ket_qua_dijkstra.csv`) & Bellman-Ford (`ket_qua_bellman_ford.csv`):**
  ```csv
  Scenario,Algorithm,n,m,Mean_Time_ms,Std_Time_ms,Mean_Ops
  ```
- **Floyd-Warshall (`floyd_warshall_summary.csv`) & Chuẩn gộp chung (`schema_template.csv` — 12 cột):**
  ```csv
  algorithm,problem_scope,dataset,graph_type,V,E,runs,mean_time_ms,std_time_ms,mean_basic_ops,mean_relax_updates,has_negative_cycle
  ```

---

## 4. Hướng dẫn biên dịch & chạy cho từng thuật toán (C++17)

**Yêu cầu môi trường:** Trình biên dịch C++17 (`g++` / MinGW-w64, `clang++` hoặc MSVC `cl.exe`).

### 4.1 Thuật toán Dijkstra (Hằng)
- **Nội dung cài đặt:** Hai phương án **Mảng tuyến tính** $O(n^2)$ và **Binary Heap (Min-Heap)** $O((n+m)\log n)$, kèm kiểm thử 5 bộ đặc biệt (bao gồm phản ví dụ cạnh âm và 20 bộ stress test ngẫu nhiên).
- **Kịch bản đo thực nghiệm (5 lần/cấu hình):**
  - SSSP 8 mức kích thước $n \in \{100, 200, 400, 600, 800, 1000, 1500, 2000\}$ trên đồ thị thưa ($m = 3n$) và đồ thị dày ($m = n(n-1)/2$).
  - APSP chạy $n$ lần Dijkstra với $n = 300$, mật độ cạnh từ $5\%$ đến $95\%$ (bước $10\%$).
- **Biên dịch & chạy:**
  ```powershell
  g++ -std=c++17 -O2 -Wall -Wextra src/dijkstra/dijkstra.cpp -o build/dijkstra.exe
  .\build\dijkstra.exe
  ```

### 4.2 Thuật toán Bellman-Ford (Ân)
- **Nội dung cài đặt:** Hai phiên bản **`BF_Standard`** (đủ $V-1$ vòng lặp) và **`BF_EarlyExit`** (dừng sớm bằng cờ `updated`), phát hiện chu trình âm ở vòng lặp thứ $V$, kèm bộ kiểm thử chức năng (`test_normal.txt`, `test_neg_cycle.txt`, Stress Test 1–20) và bài `CSES_HighScore.cpp`.
- **Kịch bản đo thực nghiệm (5 lần/cấu hình):**
  - SSSP 8 mức kích thước trên đồ thị thưa ($m = 3n$, tới $n = 2000$) và đồ thị dày ($m = n(n-1)/2$, tới $n = 700$).
  - APSP chạy $n$ lần Bellman-Ford với $n = 150$, mật độ cạnh $5\%\text{–}95\%$ (bước $10\%$).
- **Biên dịch & chạy:**
  ```powershell
  g++ -std=c++17 -O2 -Wall -Wextra src/bellman_ford/bellman_ford.cpp -o build/bellman_ford.exe
  .\build\bellman_ford.exe
  ```

### 4.3 Thuật toán Floyd-Warshall (Quỳnh)
- **Nội dung cài đặt:** Ma trận kề `dist[n][n]` + ma trận truy vết `nextHop[n][n]`, xử lý đa cạnh/khuyên tự thân, phát hiện chu trình âm (`dist[k][k] < 0`) và các cặp đỉnh bị ảnh hưởng $-\infty$ (`isAffectedByNegativeCycle()`), kèm 5 bộ unit test (7 tệp `tests/edge_cases/`) và `leetcode_1334.cpp`.
- **Kịch bản đo thực nghiệm (5 lần/cấu hình):**
  - 8 mức kích thước $V \in \{50, 100, 150, 200, 250, 300, 400, 500\} \times 5$ loại đồ thị (thưa, dày, ngẫu nhiên, cạnh âm không chu trình, hỗn hợp có chu trình âm) = 40 tệp dữ liệu.
- **Biên dịch & chạy:**
  ```powershell
  # Chạy tự động toàn bộ (biên dịch + unit test + benchmark 40 bộ -> xuất CSV)
  powershell -ExecutionPolicy Bypass -File scripts/run_benchmark.ps1

  # Hoặc chạy thủ công từng chương trình:
  g++ -std=c++17 -O2 -Wall -Wextra src/test_floyd_warshall.cpp -o build/test_floyd_warshall.exe
  .\build\test_floyd_warshall.exe

  g++ -std=c++17 -O2 -Wall -Wextra src/floyd_warshall_cli.cpp -o build/floyd_warshall_cli.exe
  .\build\floyd_warshall_cli.exe tests/edge_cases/01_example_4nodes.txt 1 0

  g++ -std=c++17 -O2 -Wall -Wextra src/benchmark_floyd_warshall.cpp -o build/benchmark_floyd_warshall.exe
  .\build\benchmark_floyd_warshall.exe --runs 5 --out results/floyd_warshall_summary.csv
  ```

---

## 5. Tổng hợp CSV & Vẽ biểu đồ so sánh chung

Sau khi thu thập đủ CSV của cả 3 thành viên, chạy bộ script kiểm chuẩn và vẽ biểu đồ:
```powershell
python scripts/validate_csv.py results/floyd_warshall_summary.csv
python scripts/merge_and_plot.py results/floyd_warshall_summary.csv results/ket_qua_dijkstra.csv results/ket_qua_bellman_ford.csv
```

---

## 6. Kết luận lựa chọn thuật toán trong thực tế

- **Chọn Dijkstra (Binary Heap):** Khi cần tìm đường đi ngắn nhất từ 1 nguồn (hoặc chạy $V$ lần cho APSP) trên **đồ thị thưa, trọng số không âm** — hiệu năng nhanh nhất.
- **Chọn Bellman-Ford (`BF_EarlyExit`):** Khi cần tìm đường đi ngắn nhất từ 1 nguồn trên **đồ thị có cạnh âm** hoặc cần **phát hiện chu trình âm**.
- **Chọn Floyd-Warshall:** Khi cần tính **đường đi ngắn nhất giữa mọi cặp đỉnh (APSP)** trên đồ thị cỡ nhỏ/vừa ($V \le 500\text{–}1000$), đặc biệt là **đồ thị dày** hoặc **đồ thị có trọng số âm**.
