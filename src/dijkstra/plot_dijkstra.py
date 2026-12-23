import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

df = pd.read_csv("ket_qua_dijkstra.csv")
plt.rcParams.update({'font.size': 10, 'figure.dpi': 150})

for sc, title_vn in [("Sparse", "Do thi thua (m = 3n)"), ("Dense", "Do thi day (m = n(n-1)/2)")]:
    sub = df[df["Scenario"] == sc]
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))

    for algo, label, style, color in [
        ("Dijkstra_Array", "Dijkstra Mang O(n^2)", "o-", "tab:blue"),
        ("Dijkstra_Heap", "Dijkstra Binary Heap O((n+m)log n)", "s-", "tab:green"),
    ]:
        d = sub[sub["Algorithm"] == algo].sort_values("n")
        ax1.errorbar(d["n"], d["Mean_Time_ms"], yerr=d["Std_Time_ms"], fmt=style, color=color, capsize=3, label=label)
        ax2.plot(d["n"], d["Mean_Ops"], style, color=color, label=label)

    d_arr = sub[sub["Algorithm"] == "Dijkstra_Array"].sort_values("n")
    d_heap = sub[sub["Algorithm"] == "Dijkstra_Heap"].sort_values("n")
    n_vals = d_arr["n"].values.astype(float)
    m_vals = d_arr["m"].values.astype(float)

    c_n2 = d_arr["Mean_Time_ms"].iloc[-1] / (n_vals[-1] ** 2)
    ax1.plot(n_vals, c_n2 * (n_vals ** 2), "--", color="navy", alpha=0.6, label="Ly thuyet c*n^2")

    theo_heap = (n_vals + m_vals) * np.log2(n_vals)
    c_heap = d_heap["Mean_Time_ms"].iloc[-1] / theo_heap[-1]
    ax1.plot(n_vals, c_heap * theo_heap, ":", color="darkgreen", alpha=0.7, label="Ly thuyet c*(n+m)log n")

    ax1.set_title(f"Thoi gian thuc thi - {title_vn}")
    ax1.set_xlabel("So dinh (n)")
    ax1.set_ylabel("Thoi gian trung binh (ms)")
    ax1.grid(True, linestyle="--", alpha=0.5)
    ax1.legend()

    ax2.set_title(f"So phep toan co ban - {title_vn}")
    ax2.set_xlabel("So dinh (n)")
    ax2.set_ylabel("So phep toan (so sanh + gan)")
    ax2.grid(True, linestyle="--", alpha=0.5)
    ax2.legend()

    plt.tight_layout()
    plt.savefig(f"dijkstra_{sc.lower()}.png")
    plt.close()

dens = df[df["Scenario"].str.startswith("Density_Sweep_")].copy()
dens["Density_Pct"] = dens["Scenario"].str.extract(r"(\d+)").astype(int)

fig, ax = plt.subplots(figsize=(8, 5))
for algo, label, style, color in [
    ("N_Times_Dijkstra_Array", "n lan Dijkstra Mang O(n^3)", "o-", "tab:blue"),
    ("N_Times_Dijkstra_Heap", "n lan Dijkstra Binary Heap O(n(n+m)log n)", "s-", "tab:green"),
]:
    d = dens[dens["Algorithm"] == algo].sort_values("Density_Pct")
    ax.errorbar(d["Density_Pct"], d["Mean_Time_ms"], yerr=d["Std_Time_ms"], fmt=style, color=color, capsize=3, label=label)

ax.set_title("Hieu nang n lan Dijkstra theo mat do canh (n = 300)")
ax.set_xlabel("Mat do canh m / n(n-1) (%)")
ax.set_ylabel("Thoi gian thuc thi trung binh (ms)")
ax.grid(True, linestyle="--", alpha=0.5)
ax.legend()

plt.tight_layout()
plt.savefig("n_times_dijkstra_density.png")
plt.close()
print("[HOAN TAT] Da xuat 3 bieu do PNG cho phan Dijkstra!")
