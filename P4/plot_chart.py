"""Draws P4/chart.svg from the measurements taken with the shell's time command.

Run from the workspace root:

    uv run --with matplotlib python P4/plot_chart.py
"""

import pathlib

import matplotlib

matplotlib.use("Agg")
# Text is stored as outlines so typst renders the SVG without needing the font.
matplotlib.rcParams["svg.fonttype"] = "path"

import matplotlib.pyplot as plt

SIZES = [1000, 2000, 4000, 8000, 16000]

# Wall clock seconds reported by `time ./bin/complex_complexities <<< n`.
SECONDS = [0.051, 0.186, 0.718, 2.857, 11.463]

# predicted_operations(n, n, n) as printed by the program.
OPERATIONS = [4539500, 18087000, 72190000, 288412000, 1152888000]

BIG_O = [float(n) ** 2 for n in SIZES]


def normalise(series):
    """Scales a series so its largest value is 1, so the three units compare."""
    largest = series[-1]
    return [value / largest for value in series]


def main():
    figure, axes = plt.subplots(figsize=(7.2, 4.2))

    axes.plot(
        SIZES,
        normalise(SECONDS),
        color="#1a4f8a",
        linewidth=2.0,
        marker="o",
        markersize=6,
        label="Measured execution time",
    )
    axes.plot(
        SIZES,
        normalise(OPERATIONS),
        color="#c2571a",
        linewidth=2.0,
        linestyle="--",
        marker="s",
        markersize=6,
        label="Predicted number of operations",
    )
    axes.plot(
        SIZES,
        normalise(BIG_O),
        color="#2e7d4f",
        linewidth=2.0,
        linestyle=":",
        marker="^",
        markersize=7,
        label=r"Big-O growth, $n^2$",
    )

    axes.set_xlabel("Input size $n$  (likes = comments = shares = $n$)")
    axes.set_ylabel("Value relative to the $n = 16000$ run")
    axes.set_title("Execution time vs operation count vs $O(n^2)$")

    axes.set_xticks(SIZES)
    axes.set_xticklabels([str(n) for n in SIZES], fontsize=8.5)
    axes.set_xlim(0, 17200)
    axes.set_ylim(0, 1.08)
    axes.grid(True, linewidth=0.6, alpha=0.35)
    axes.legend(loc="upper left", frameon=False)

    for spine in ("top", "right"):
        axes.spines[spine].set_visible(False)

    figure.tight_layout()

    output = pathlib.Path(__file__).resolve().parent / "chart.svg"
    figure.savefig(output, format="svg", bbox_inches="tight")
    print("wrote", output)


if __name__ == "__main__":
    main()
