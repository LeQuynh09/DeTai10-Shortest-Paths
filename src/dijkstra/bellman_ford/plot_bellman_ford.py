import numpy as np
import pandas as pd
import matplotlib.pyplot as plt


plt.rcParams["font.family"] = "DejaVu Sans"
plt.rcParams["axes.unicode_minus"] = False

# Doi -> False: muon xem bieu do SSSP theo thang tuyen tinh
USE_LOG_SCALE_SSSP = True


def fit_scale_factor(y_vals, f_vals, use_log=False):
    """Tinh he so c khop duong cong ly thuyet c * f(n, m) voi du lieu thuc nghiem."""
    y = np.asarray(y_vals, dtype=float)
    f = np.asarray(f_vals, dtype=float)
    mask = (y > 0) & (f > 0)
    if not np.any(mask):
        return 1.0
    if use_log:
        return float(np.exp(np.mean(np.log(y[mask] / f[mask]))))
    return float(np.sum(y[mask] * f[mask]) / np.sum(f[mask] ** 2))


def safe_yerr(mean_vals, std_vals, use_log=False):
    """Gioi han thanh sai so duoi de khong bi am khi ve tren truc logarit."""
    mean = np.asarray(mean_vals, dtype=float)
    std = np.asarray(std_vals, dtype=float)
    if not use_log:
        return std
    lower = np.minimum(std, np.maximum(mean, 1e-6) * 0.85)
    return np.vstack([lower, std])


def plot_sssp_pair(df, scenario, title_prefix, output_file, use_log=True):
    sub = df[df["Scenario"] == scenario]
    df_std = sub[sub["Algorithm"] == "BF_Standard"].sort_values("n")
    df_early = sub[sub["Algorithm"] == "BF_EarlyExit"].sort_values("n")

    n_std = df_std["n"].to_numpy(dtype=float)
    m_std = df_std["m"].to_numpy(dtype=float)
    t_std = df_std["Mean_Time_ms"].to_numpy(dtype=float)
    t_std_err = df_std["Std_Time_ms"].to_numpy(dtype=float)
    o_std = df_std["Mean_Ops"].to_numpy(dtype=float)

    n_early = df_early["n"].to_numpy(dtype=float)
    m_early = df_early["m"].to_numpy(dtype=float)
    t_early = df_early["Mean_Time_ms"].to_numpy(dtype=float)
    t_early_err = df_early["Std_Time_ms"].to_numpy(dtype=float)
    o_early = df_early["Mean_Ops"].to_numpy(dtype=float)

    # Ham ly thuyet doi chieu
    f_std = n_std * m_std                               # O(n * m)
    f_early = (n_early + m_early) * np.log2(n_early)    # Thuc te xap xi O((n + m) log2(n))

    c_t_std = fit_scale_factor(t_std, f_std, use_log=use_log)
    c_t_early = fit_scale_factor(t_early, f_early, use_log=use_log)
    c_o_std = fit_scale_factor(o_std, f_std, use_log=use_log)
    c_o_early = fit_scale_factor(o_early, f_early, use_log=use_log)

    fig, axes = plt.subplots(1, 2, figsize=(13.5, 5.5))

    #Bieu do trai: Thoi gian thuc thi
    ax = axes[0]
    ax.errorbar(
        n_std, t_std, yerr=safe_yerr(t_std, t_std_err, use_log=use_log),
        fmt="-o", capsize=4, linewidth=2, markersize=6, color="#d62728",
        label="BF_Standard (thực nghiệm)"
    )
    ax.plot(
        n_std, c_t_std * f_std, "--", linewidth=1.6, color="#ff7f0e",
        label=r"Lý thuyết $c_1 \cdot n \cdot m$"
    )
    ax.errorbar(
        n_early, t_early, yerr=safe_yerr(t_early, t_early_err, use_log=use_log),
        fmt="-s", capsize=4, linewidth=2, markersize=6, color="#1f77b4",
        label="BF_EarlyExit (thực nghiệm)"
    )
    ax.plot(
        n_early, c_t_early * f_early, "--", linewidth=1.6, color="#2ca02c",
        label=r"Đường khớp $c_2 \cdot (n+m)\log_2 n$"
    )

    if use_log:
        ax.set_yscale("log")
    ax.set_title(f"{title_prefix} — Thời gian thực thi", fontsize=12, fontweight="bold")
    ax.set_xlabel("Số đỉnh (n)", fontsize=11)
    ax.set_ylabel("Thời gian trung bình (ms)" + (" [thang log]" if use_log else ""), fontsize=11)
    ax.grid(True, which="both" if use_log else "major", linestyle=":", alpha=0.7)
    ax.legend(fontsize=9.5, loc="best")

    # --- Bieu do phai: So phep toan co ban ---
    ax = axes[1]
    ax.plot(
        n_std, o_std, "-o", linewidth=2, markersize=6, color="#d62728",
        label="BF_Standard (thực nghiệm)"
    )
    ax.plot(
        n_std, c_o_std * f_std, "--", linewidth=1.6, color="#ff7f0e",
        label=r"Lý thuyết $c_1 \cdot n \cdot m$"
    )
    ax.plot(
        n_early, o_early, "-s", linewidth=2, markersize=6, color="#1f77b4",
        label="BF_EarlyExit (thực nghiệm)"
    )
    ax.plot(
        n_early, c_o_early * f_early, "--", linewidth=1.6, color="#2ca02c",
        label=r"Đường khớp $c_2 \cdot (n+m)\log_2 n$"
    )

    if use_log:
        ax.set_yscale("log")
    ax.set_title(f"{title_prefix} — Số phép toán cơ bản", fontsize=12, fontweight="bold")
    ax.set_xlabel("Số đỉnh (n)", fontsize=11)
    ax.set_ylabel("Số phép toán trung bình" + (" [thang log]" if use_log else ""), fontsize=11)
    ax.grid(True, which="both" if use_log else "major", linestyle=":", alpha=0.7)
    ax.legend(fontsize=9.5, loc="best")

    plt.tight_layout()
    plt.savefig(output_file, dpi=180, bbox_inches="tight")
    plt.close()
    print(f"Da luu: {output_file}")


def plot_apsp_density(df, output_file):
    sub = df[df["Scenario"] == "APSP_Density"].copy()
    sub["Density_pct"] = (sub["m"] / (sub["n"] * (sub["n"] - 1))) * 100.0

    df_std = sub[sub["Algorithm"] == "BF_Standard"].sort_values("Density_pct")
    df_early = sub[sub["Algorithm"] == "BF_EarlyExit"].sort_values("Density_pct")
    n_val = int(df_std["n"].iloc[0])

    d_std = df_std["Density_pct"].to_numpy(dtype=float)
    t_std = df_std["Mean_Time_ms"].to_numpy(dtype=float)
    e_std = df_std["Std_Time_ms"].to_numpy(dtype=float)

    d_early = df_early["Density_pct"].to_numpy(dtype=float)
    t_early = df_early["Mean_Time_ms"].to_numpy(dtype=float)
    e_early = df_early["Std_Time_ms"].to_numpy(dtype=float)

    fig, axes = plt.subplots(1, 2, figsize=(13.5, 5.5))

    # --- Trai: Thang tuyen tinh (thay ro tinh tuyen tinh theo mat do cua BF_Standard) ---
    ax = axes[0]
    ax.errorbar(
        d_std, t_std, yerr=e_std, fmt="-o", capsize=4, linewidth=2, markersize=6,
        color="#d62728", label="BF_Standard"
    )
    ax.errorbar(
        d_early, t_early, yerr=e_early, fmt="-s", capsize=4, linewidth=2, markersize=6,
        color="#1f77b4", label="BF_EarlyExit"
    )
    ax.set_title(f"APSP ({n_val} lần Bellman–Ford) — Thang tuyến tính", fontsize=12, fontweight="bold")
    ax.set_xlabel("Mật độ cạnh m / [n(n-1)] (%)", fontsize=11)
    ax.set_ylabel("Thời gian trung bình (ms)", fontsize=11)
    ax.set_xticks(range(5, 100, 10))
    ax.grid(True, linestyle=":", alpha=0.7)
    ax.legend(fontsize=10, loc="best")

    #Phai: Thang logarit (su khac nhau cua ca 2 phien ban)
    ax = axes[1]
    ax.errorbar(
        d_std, t_std, yerr=safe_yerr(t_std, e_std, use_log=True),
        fmt="-o", capsize=4, linewidth=2, markersize=6,
        color="#d62728", label="BF_Standard"
    )
    ax.errorbar(
        d_early, t_early, yerr=safe_yerr(t_early, e_early, use_log=True),
        fmt="-s", capsize=4, linewidth=2, markersize=6,
        color="#1f77b4", label="BF_EarlyExit"
    )
    ax.set_yscale("log")
    ax.set_title(f"APSP ({n_val} lần Bellman–Ford) — Thang logarit", fontsize=12, fontweight="bold")
    ax.set_xlabel("Mật độ cạnh m / [n(n-1)] (%)", fontsize=11)
    ax.set_ylabel("Thời gian trung bình (ms) [thang log]", fontsize=11)
    ax.set_xticks(range(5, 100, 10))
    ax.grid(True, which="both", linestyle=":", alpha=0.7)
    ax.legend(fontsize=10, loc="best")

    plt.tight_layout()
    plt.savefig(output_file, dpi=180, bbox_inches="tight")
    plt.close()
    print(f"Da luu: {output_file}")


def print_speedup_summary(df):
    print("\n=== TOM TAT HE SO TANG TOC (BF_Standard / BF_EarlyExit) ===")
    for scenario in ["SSSP_Sparse", "SSSP_Dense", "APSP_Density"]:
        sub = df[df["Scenario"] == scenario]
        std_df = sub[sub["Algorithm"] == "BF_Standard"].sort_values(["n", "m"]).reset_index(drop=True)
        early_df = sub[sub["Algorithm"] == "BF_EarlyExit"].sort_values(["n", "m"]).reset_index(drop=True)
        if len(std_df) == 0 or len(early_df) == 0:
            continue
        ratio = std_df["Mean_Time_ms"] / early_df["Mean_Time_ms"].replace(0, np.nan)
        print(
            f"- {scenario:13s}: thoi gian nhanh hon tu {ratio.min():.1f}x den {ratio.max():.1f}x "
            f"(trung binh {ratio.mean():.1f}x)"
        )


def main():
    df = pd.read_csv("ket_qua_bellman_ford.csv", encoding="utf-8")

    plot_sssp_pair(
        df,
        scenario="SSSP_Sparse",
        title_prefix="SSSP Đồ thị thưa (m = 3n)",
        output_file="bellman_ford_sparse.png",
        use_log=USE_LOG_SCALE_SSSP,
    )
    plot_sssp_pair(
        df,
        scenario="SSSP_Dense",
        title_prefix="SSSP Đồ thị dày (m = n(n-1)/2)",
        output_file="bellman_ford_dense.png",
        use_log=USE_LOG_SCALE_SSSP,
    )
    plot_apsp_density(df, output_file="n_times_bellman_ford_density.png")
    print_speedup_summary(df)


if __name__ == "__main__":
    main()