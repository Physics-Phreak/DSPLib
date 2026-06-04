import numpy as np
import matplotlib.pyplot as plt

# Load CSV, skipping header
data = np.loadtxt("../sine_wave_spectrum.csv", delimiter=",", skiprows=1)

real = data[:, 0]
imag = data[:, 1]

# Magnitude and phase
magnitude = np.sqrt(real**2 + imag**2)
phase = np.arctan2(imag, real)

# Frequency bin numbers
bins = np.arange(len(magnitude))

# Magnitude plot
plt.figure(figsize=(10, 4))
plt.plot(bins, magnitude)
plt.title("Magnitude Spectrum")
plt.xlabel("FFT Bin")
plt.ylabel("Magnitude")
plt.grid(True)

# Phase plot
plt.figure(figsize=(10, 4))
plt.plot(bins, phase)
plt.title("Phase Spectrum")
plt.xlabel("FFT Bin")
plt.ylabel("Phase (radians)")
plt.grid(True)


plt.show()