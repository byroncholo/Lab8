

import pandas as pd
import matplotlib.pyplot as plt

# Read the CSV file
df = pd.read_csv("sorting_comparison.csv")

# Plot both algorithms on the same graph
plt.figure(figsize=(10, 6))
plt.plot(df["InputSize"], df["ComparisonCounting_us"],
         marker="o", label="Comparison Counting Sort")
plt.plot(df["InputSize"], df["DistributionCounting_us"],
         marker="s", label="Distribution Counting Sort")

# Labels and title
plt.xlabel("# Input")
plt.ylabel("Time Taken (microseconds)")
plt.title("Time Taken vs # Input")

# Extras
plt.legend()
plt.grid(True)
plt.tight_layout()

# Show the plot
plt.show()