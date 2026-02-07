import pandas as pd
import matplotlib.pyplot as plt

# Load CSV
df = pd.read_csv("MT24097_Part_C_Results.csv")

def plot_and_save(metric, msg_size=None, threads=None, title="", filename="plot.png"):
    plt.figure()

    data = df.copy()

    if msg_size is not None:
        data = data[data["msg_size"] == msg_size]

    if threads is not None:
        data = data[data["threads"] == threads]

    for version in ["A1", "A2", "A3"]:
        subset = data[data["version"] == version]
        if subset.empty:
            continue

        if msg_size is not None:
            x = subset["threads"].values
            xlabel = "Threads"
        else:
            x = subset["msg_size"].values
            xlabel = "Message Size (bytes)"

        y = subset[metric].values
        plt.plot(x, y, marker="o", label=version)

    plt.xlabel(xlabel)
    plt.ylabel(metric.replace("_", " ").title())
    plt.title(title)
    plt.legend()
    plt.grid(True)
    plt.tight_layout()

    plt.savefig(filename)
    plt.close()


# ---------- Plot 1 ----------
plot_and_save(
    metric="cycles",
    msg_size=1024,
    title="CPU Cycles vs Threads (Message Size = 1024)",
    filename="cycles_vs_threads_1024.png"
)

# ---------- Plot 2 ----------
plot_and_save(
    metric="cache_misses",
    msg_size=1024,
    title="Cache Misses vs Threads (Message Size = 1024)",
    filename="cache_misses_vs_threads_1024.png"
)

# ---------- Plot 3 ----------
plot_and_save(
    metric="context_switches",
    msg_size=1024,
    title="Context Switches vs Threads (Message Size = 1024)",
    filename="context_switches_vs_threads_1024.png"
)

# ---------- Plot 4 ----------
plot_and_save(
    metric="cycles",
    threads=4,
    title="CPU Cycles vs Message Size (Threads = 4)",
    filename="cycles_vs_msgsize_threads4.png"
)

print("Plots generated successfully.")


# python3 plot_part_d.py