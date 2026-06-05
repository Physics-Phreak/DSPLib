#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#include <math.h>

#include "dsp_types.h"
#include "dsp_operations.h"

#define M_PI 3.14159265358979323846


void dsp_additive_synthesis_real(Spectrum* spectrum, Signal* output, float threshold) {
    // Additive synthesis performed on a spectrum assumed to be of a real signal.
    // The function deals with only the first half of the spectrum.
    // Fucntion will only use bins with a magnitude/energy above a certain fraction of the maximum (threshold factor)
    
    int num_bins = spectrum->length / 2 + 1; 

    // w = w_s * (k/N), t = n * Ts = n * (2pi/w_s) => wt = 2pi*n*k/N

    output->data = (float*)calloc(spectrum->length, sizeof(float));
    output->length = spectrum->length;
    output->sample_rate = spectrum->signal_sample_rate;

    float* magnitude_array = (float*)calloc(num_bins, sizeof(float));

    float phase = 0.0f;
    double angle_by_2pi = 0.0f;

    int max_mag_bin = 0;

    for (int k = 0; k < num_bins; k++) {
        magnitude_array[k] = sqrtf((spectrum->realCoeff[k]*spectrum->realCoeff[k]) + (spectrum->imgCoeff[k]*spectrum->imgCoeff[k]));
        if (magnitude_array[k] > magnitude_array[max_mag_bin]) max_mag_bin = k;
    }

    float threshold_mag = magnitude_array[max_mag_bin] * threshold;

    for (int k = 0; k < num_bins; k++) {
        if (magnitude_array[k] >= threshold_mag) {
            // Using only bins above a certain threshold

            phase = atan2f(spectrum->imgCoeff[k], spectrum->realCoeff[k]);
            angle_by_2pi = 0.0f;

            float increment = (float)k / (float)output->length; 

            for (int n = 0; n < output->length; n++) { 
                if (angle_by_2pi > 1.0f) angle_by_2pi -= 1.0f; // always maintains the decimal precision
                output->data[n] += 2.0 * magnitude_array[k] * cosf((2.0f * M_PI * angle_by_2pi) + phase);
                angle_by_2pi += increment;
            }
        }
    }

}