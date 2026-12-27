cat << 'EOF' > plot.py
from collections import defaultdict
import matplotlib.pyplot as plt

timings = defaultdict(dict)
with open("results/timings.txt") as f:
    for line in f:
        parts = line.strip().split()
        if not parts:
            continue
        kind = parts[0]
        kv = dict(p.split("=") for p in parts[1:] if "=" in p)
        if "N" not in kv or "time" not in kv:
            continue
        n = int(kv["N"])
        t = float(kv["time"])
        timings[n][kind] = t

Ns = sorted(timings.keys())
labels = {
    "serial": "Serial",
    "omp": "OpenMP (2 threads)",
    "mpi": "MPI (2 procs)",
    "hybrid": "Hybrid (2p x 1t)",
}
colors = {"serial": "black", "omp": "#1f77b4", "mpi": "#ff7f0e", "hybrid": "#2ca02c"}

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

# Left Panel: Speedup vs N
ax1.axhline(1.0, color="gray", linestyle="--", linewidth=1.2, label="Serial Baseline (1.0x)")
for kind in ["mpi", "omp", "hybrid"]:
    xs, ys = [], []
    for n in Ns:
        if "serial" in timings[n] and kind in timings[n] and timings[n][kind] > 0:
            xs.append(n)
            ys.append(timings[n]["serial"] / timings[n][kind])
    if xs:
        ax1.plot(xs, ys, marker="o", color=colors[kind], label=labels[kind])
        for x, y in zip(xs, ys):
            ax1.annotate(f"{y:.2f}x", (x, y), textcoords="offset points", xytext=(0, 7), ha="center", fontsize=8)

ax1.set_title("Speedup vs Grid Size (N)")
ax1.set_xlabel("Grid Size (N)")
ax1.set_ylabel("Speedup (Serial / Parallel)")
ax1.set_xticks(Ns)
ax1.grid(True, alpha=0.3)
ax1.legend()

# Right Panel: Execution Time (log scale)
for kind in ["serial", "omp", "mpi", "hybrid"]:
    xs = [n for n in Ns if kind in timings[n]]
    ys = [timings[n][kind] for n in xs]
    if xs:
        ls = "--" if kind == "serial" else "-"
        ax2.plot(xs, ys, marker="o", linestyle=ls, color=colors[kind], label=labels[kind])

ax2.set_yscale("log")
ax2.set_title("Execution Time (s)")
ax2.set_xlabel("Grid Size (N)")
ax2.set_ylabel("Time (seconds)")
ax2.set_xticks(Ns)
ax2.grid(True, which="both", alpha=0.3)
ax2.legend()

plt.tight_layout()
plt.savefig("results/speedup.png", dpi=150)
print("Saved results/speedup.png")
EOF

python3 plot.py