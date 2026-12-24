import re
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

plt.imshow(np.loadtxt("results/heat.csv", delimiter=","), cmap="hot")
plt.colorbar(label="Temperature"); plt.title("Heat diffusion")
plt.savefig("results/heatmap.png"); plt.close()

serial, data = None, {"omp": [], "mpi": []}
for line in open("results/timings.txt"):
    t = float(re.search(r"time=([\d.]+)", line).group(1))
    kind = line.split()[0]
    if kind == "serial":
        serial = t
    elif kind in data:
        n = int(re.search(r"(?:threads|procs)=(\d+)", line).group(1))
        data[kind].append((n, serial / t))
for kind, pts in data.items():
    plt.plot(*zip(*pts), marker="o", label=kind)
plt.xlabel("Threads / processes"); plt.ylabel("Speedup"); plt.legend(); plt.grid()
plt.savefig("results/speedup.png")
