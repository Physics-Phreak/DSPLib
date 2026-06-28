#ifndef DSP_TRANSFORMS_H
#define DSP_TRANSFORMS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#include <math.h>

#include "dsp_types.h"

#define M_PI 3.14159265358979323846

// Function declarations for DSP operations
void dsp_fft_real(Signal* input, Spectrum* output, unsigned int N); 
// Implementation of radix-2 FFT for real valued input siganls
// N is number of samples as a power of 2 [i.e. 2^N samples exist]

void dsp_stft_real(Signal* input, Spectrogram* output, unsigned int window_length, 
                                unsigned int window_jump, unsigned int windowing);
// Performs STFT on a signal, with the given window length and window jump
// Currently windowing is not yet implemented, the flag is meant to enable it


// Windowing Functions
void dsp_window_hanning(Signal* input);

// Synthesis functions
void dsp_additive_synthesis_real(Spectrum* spectrum, Signal* output, float threshold);
// Additive synthesis for real valued signals, takes in a spectrum and outputs a signal

#endif // DSP_TRANSFORMS_H