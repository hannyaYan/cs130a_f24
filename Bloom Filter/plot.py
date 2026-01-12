import matplotlib.pyplot as plt

# Define the file path
#file_path = "primeHash.txt"
file_path = "seedHash.txt"

# Initialize lists to store the parsed data
indices = []
frequencies = []

# Read data from the file
with open(file_path, "r") as file:
    for line in file:
        # Strip whitespace and split index, frequency by the comma
        line = line.strip()
        if line:  # Ignore empty lines
            index, freq = map(int, line.replace("Index ", "").split(":") if "Index" in line else line.split(","))
            indices.append(index)
            frequencies.append(freq)

# Plot the data
plt.figure(figsize=(10, 6))
plt.bar(indices, frequencies, color='skyblue')
plt.xlabel("Index")
plt.ylabel("Frequency")
plt.title("Frequency Distribution of Seed Hash Function")
plt.grid(axis='y', linestyle='--', alpha=0.7)
plt.xticks(rotation=45)  # Rotate x-axis labels for better visibility
plt.tight_layout()

# Save the plot to a file
plt.savefig("seedHash.png")

# Show the plot
plt.show()
