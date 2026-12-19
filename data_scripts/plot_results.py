import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

rows = list(csv.DictReader(open("benchmarks/results.csv")))
structs = ["Array", "LinkedList", "AVL"]
colors = {"Array": "tab:blue", "LinkedList": "tab:red", "AVL": "tab:green"}

def series(name, col):
    pts = [(int(r["n"]), float(r[col])) for r in rows if r["structure"] == name]
    pts.sort()
    return [p[0] for p in pts], [p[1] for p in pts]

charts = [
    ("insert_ms", "Insert time", "Time (ms)"),
    ("search_ms", "Search time (1000 queries)", "Time (ms)"),
    ("update_ms", "Update time (1000 queries)", "Time (ms)"),
    ("delete_ms", "Delete time (1000 queries)", "Time (ms)"),
    ("memory_mb", "Estimated memory", "Memory (MB)"),
]

fig, axes = plt.subplots(2, 3, figsize=(15, 8))
axes = axes.flatten()
for ax, (col, title, ylabel) in zip(axes, charts):
    for s in structs:
        x, y = series(s, col)
        ax.plot(x, y, marker="o", label=s, color=colors[s])
    ax.set_title(title)
    ax.set_xlabel("Number of records (N)")
    ax.set_ylabel(ylabel)
    ax.grid(True, alpha=0.3)
    if col in ("search_ms", "update_ms", "delete_ms"):
        ax.set_yscale("log")
    ax.legend()
axes[5].axis("off")
plt.tight_layout()
plt.savefig("report/benchmark_plots.png", dpi=150)
print("Saved report/benchmark_plots.png")
