import numpy as np
import matplotlib.pyplot as plt

# Load CSV, skipping header
data_og = np.loadtxt("../sine_wave_spectrum.csv", delimiter=",", skiprows=1)

real_og = data_og[:, 0]
imag_og = data_og[:, 1]

# Magnitude and phase
magnitude_og = np.sqrt(real_og**2 + imag_og**2)
phase_og = np.arctan2(imag_og, real_og)

#reconstructed data
data_r = np.loadtxt("../sine_wave_spectrum_reconstructed.csv", delimiter=",", skiprows=1)

real_r = data_r[:, 0]
imag_r = data_r[:, 1]

# Magnitude and phase
magnitude_r = np.sqrt(real_r**2 + imag_r**2)
phase_r = np.arctan2(imag_r, real_r)


# Frequency bin numbers
Fs = 44100
N = len(magnitude_og)

freqs = np.arange(N // 2) * Fs / N


# Magnitude plot
plt.figure(figsize=(10, 4))
plt.plot(freqs, magnitude_og[:N // 2])
plt.title("Magnitude Spectrum OG")
plt.xlabel("Frequency (Hz)")
plt.ylabel("Magnitude")
plt.grid(True)

# # Phase plot
plt.figure(figsize=(10, 4))
plt.plot(freqs, magnitude_r[:N // 2])
plt.title("Magnitude Spectrum Reconstructed")
plt.xlabel("Frequency (Hz)")
plt.ylabel("Magnitude")
plt.grid(True)

plt.show()