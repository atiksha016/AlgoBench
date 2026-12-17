import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("results/runtimes.csv")
df["ms"] = df["ms"].clip(lower=1e-6)  # avoid log(0) for very fast runs

input_types = ["random", "sorted", "reversed"]
algos = ["insertion", "merge", "quick", "std::sort"]

# 1) Runtime vs n, one chart per input type (linear axes)
fig, axes = plt.subplots(1, 3, figsize=(15, 4))
for ax, t in zip(axes, input_types):
    sub = df[df.input_type == t]
    for a in algos:
        s = sub[sub.algorithm == a]
        ax.plot(s["n"], s["ms"], marker="o", label=a)
    ax.set_title(f"{t} input")
    ax.set_xlabel("n (elements)")
    ax.set_ylabel("runtime (ms)")
    ax.legend()
plt.tight_layout()
plt.savefig("plots/runtime_vs_n.png", dpi=150)
plt.close()

# 2) Log-log plot: the slope shows the growth rate
fig, axes = plt.subplots(1, 3, figsize=(15, 4))
for ax, t in zip(axes, input_types):
    sub = df[df.input_type == t]
    for a in algos:
        s = sub[sub.algorithm == a]
        ax.loglog(s["n"], s["ms"], marker="o", label=a)
    ax.set_title(f"{t} input (log-log)")
    ax.set_xlabel("n (elements)")
    ax.set_ylabel("runtime (ms)")
    ax.legend()
plt.tight_layout()
plt.savefig("plots/loglog.png", dpi=150)
plt.close()

# 3) Estimated growth exponent: slope of log(time) vs log(n)
rows = []
for t in input_types:
    for a in algos:
        s = df[(df.input_type == t) & (df.algorithm == a)]
        slope = np.polyfit(np.log(s["n"]), np.log(s["ms"]), 1)[0]
        rows.append({"input_type": t, "algorithm": a, "growth_exponent": round(slope, 2)})
slopes = pd.DataFrame(rows)
slopes.to_csv("results/slopes.csv", index=False)
print(slopes.pivot(index="algorithm", columns="input_type", values="growth_exponent"))
