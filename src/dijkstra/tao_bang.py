import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv('ket_qua_dijkstra.csv')

# Bang 1: Sparse & Dense
sub1 = df[df['Scenario'].isin(['Sparse', 'Dense'])].copy()
piv1 = sub1.pivot(index=['Scenario', 'n', 'm'], columns='Algorithm', values=['Mean_Time_ms', 'Std_Time_ms', 'Mean_Ops']).reset_index()
rows1 = []
for _, r in piv1.iterrows():
    sc_vn = 'Thưa (m=3n)' if r[('Scenario', '')] == 'Sparse' else 'Dày (m=n(n-1)/2)'
    rows1.append([
        sc_vn, int(r[('n', '')]), f"{int(r[('m', '')]):,}",
        f"{r[('Mean_Time_ms', 'Dijkstra_Array')]:.4f} ± {r[('Std_Time_ms', 'Dijkstra_Array')]:.4f}",
        f"{r[('Mean_Time_ms', 'Dijkstra_Heap')]:.4f} ± {r[('Std_Time_ms', 'Dijkstra_Heap')]:.4f}",
        f"{int(r[('Mean_Ops', 'Dijkstra_Array')]):,}",
        f"{int(r[('Mean_Ops', 'Dijkstra_Heap')]):,}"
    ])
rows1.sort(key=lambda x: (0 if 'Thưa' in x[0] else 1, x[1]))
cols1 = ['Kịch bản', 'Số đỉnh\n(n)', 'Số cạnh\n(m)', 'Dijkstra Mảng\nThời gian (ms)', 'Dijkstra Heap\nThời gian (ms)', 'Dijkstra Mảng\nSố phép toán', 'Dijkstra Heap\nSố phép toán']
fig, ax = plt.subplots(figsize=(11, 6.2), dpi=220)
ax.axis('off')
t1 = ax.table(cellText=rows1, colLabels=cols1, loc='center', cellLoc='center')
t1.auto_set_font_size(False); t1.set_fontsize(9.5); t1.scale(1, 1.45)
for (row, col), cell in t1.get_celld().items():
    cell.set_edgecolor('#CBD5E1'); cell.set_linewidth(0.8)
    if row == 0:
        cell.set_facecolor('#1E3A8A'); cell.get_text().set_color('white'); cell.get_text().set_weight('bold')
    elif row % 2 == 1:
        cell.set_facecolor('#F8FAFC')
    if row > 0 and col == 0:
        cell.get_text().set_weight('bold')
plt.title('Bảng 2.3. Kết quả thực nghiệm Dijkstra Mảng O(n²) và Binary Heap O((n+m)log n)', fontsize=11.5, fontweight='bold', pad=12)
plt.tight_layout(); plt.savefig('bang_so_sanh_dijkstra.png', bbox_inches='tight', dpi=220); plt.close()

# Bang 2: Density Sweep
sub2 = df[df['Scenario'].str.startswith('Density_Sweep_')].copy()
sub2['Pct'] = sub2['Scenario'].str.extract(r'(\d+)').astype(int)
piv2 = sub2.pivot(index=['Pct', 'n', 'm'], columns='Algorithm', values=['Mean_Time_ms', 'Std_Time_ms', 'Mean_Ops']).reset_index().sort_values('Pct')
rows2 = []
for _, r in piv2.iterrows():
    rows2.append([
        f"{int(r[('Pct', '')])}%", 300, f"{int(r[('m', '')]):,}",
        f"{r[('Mean_Time_ms', 'N_Times_Dijkstra_Array')]:.3f} ± {r[('Std_Time_ms', 'N_Times_Dijkstra_Array')]:.3f}",
        f"{r[('Mean_Time_ms', 'N_Times_Dijkstra_Heap')]:.3f} ± {r[('Std_Time_ms', 'N_Times_Dijkstra_Heap')]:.3f}",
        f"{int(r[('Mean_Ops', 'N_Times_Dijkstra_Array')]):,}",
        f"{int(r[('Mean_Ops', 'N_Times_Dijkstra_Heap')]):,}"
    ])
cols2 = ['Mật độ\ncạnh', 'Số đỉnh\n(n)', 'Số cạnh\n(m)', 'n lần Dijkstra Mảng\nThời gian (ms)', 'n lần Dijkstra Heap\nThời gian (ms)', 'n lần Dijkstra Mảng\nSố phép toán', 'n lần Dijkstra Heap\nSố phép toán']
fig, ax = plt.subplots(figsize=(11, 4.3), dpi=220)
ax.axis('off')
t2 = ax.table(cellText=rows2, colLabels=cols2, loc='center', cellLoc='center')
t2.auto_set_font_size(False); t2.set_fontsize(9.5); t2.scale(1, 1.45)
for (row, col), cell in t2.get_celld().items():
    cell.set_edgecolor('#CBD5E1'); cell.set_linewidth(0.8)
    if row == 0:
        cell.set_facecolor('#1E3A8A'); cell.get_text().set_color('white'); cell.get_text().set_weight('bold')
    elif row % 2 == 1:
        cell.set_facecolor('#F8FAFC')
    if row > 0 and col == 0:
        cell.get_text().set_weight('bold')
plt.title('Bảng 2.4. Kết quả thực nghiệm chạy n lần Dijkstra theo mật độ cạnh (n = 300 cố định)', fontsize=11.5, fontweight='bold', pad=12)
plt.tight_layout(); plt.savefig('bang_mat_do_n_dijkstra.png', bbox_inches='tight', dpi=220); plt.close()

print('[OK] Da tao xong 2 anh bang so lieu!')