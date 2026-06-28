import numpy as np
import matplotlib.pyplot as plt

import h5py


def plot_spectrum_from_csv(filename, plotname):
    # plt.show must be called externally
    # plot is halved for purely real signal

    # Load CSV, skipping header
    data = np.loadtxt(filename, delimiter=",", skiprows=1)

    real = data[:, 0]
    img = data[:, 1]

    # Magnitude and phase
    magnitude = np.sqrt(real**2 + img**2)
    phase = np.arctan2(img, real)
    
    # Frequency bin numbers
    Fs = 44100
    N = len(magnitude)

    freqs = np.arange(N // 2) * Fs / N

    # Magnitude plot
    plt.figure(figsize=(10, 4))
    plt.plot(freqs, magnitude[:N // 2])
    plt.title(plotname)
    plt.xlabel("Frequency (Hz)")
    plt.ylabel("Magnitude")
    plt.grid(True)

def plot_spectrogram(filename, plotname):
    #ChatGPTed the entire function
    with h5py.File(filename, "r") as f:
        real = f["real"][:]
        img = f["img"][:]
        
        segment_jump = f.attrs["segment_jump"]  # segment jump
        fs = f.attrs["signal_sample_rate"]

    half_len = real.shape[1] // 2  # half of frequency bins
    real_half = real[:, :half_len]
    img_half = img[:, :half_len]

    magnitude = np.abs(real_half + 1j * img_half)

    magnitude_db = 20*np.log10(
        magnitude + 1e-12)
    
    
    num_segments = magnitude_db.shape[0]

    # Compute time axis in seconds for each segment start
    segment_times = np.arange(num_segments) * (segment_jump / fs)

    plt.figure(figsize=(10,6))
    plt.imshow(
        magnitude_db.T,
        origin="lower",
        aspect="auto",
        extent=[segment_times[0], segment_times[-1], 0, fs/2]
    )

    plt.xlabel("Time (s)")
    plt.ylabel("Frequency (Hz)")
    plt.colorbar(label="Magnitude (dB)")
    plt.tight_layout()
    plt.show()