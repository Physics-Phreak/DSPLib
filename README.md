# DSPLib

This is a playground for me to try and implement various DSP algorithms and techniques. It also includes helper functions for various tasks, such as importing audio files, generating example signals etc. So far this project includes implementations of
- Classical Convolution 
- Radix-2 FFT
- Additive Synthesis of real signals (not real part of a signal) from a spectrum

Ideally I intend on packaging this as a library after I have a sufficient number of cool things implemented. I personally wanted to make this so that it becomes easier to for me to do any DSP projects in the future.

A (shortened) list of helper functions/scripts includes
- Some structs around which all other functions are designed
- Functions to import and export WAV files
- Functions to import and export an FFT spectrum as CSV
- Functions to generate a sine wave and an echo impulse response
- A python script to plot the spectrum CSVs using matplotlib

As much as I wanted to not have any additional libraries (atleast on the C side) for this to run, I included the hdf5 library just to save and load the spectrogram data