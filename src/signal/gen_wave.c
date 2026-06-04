// File to generate waves of some stndard types

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "dsp_types.h"
#include "signal_gen.h"

void generate_sine_wave(Signal* signal, float frequency, float duration_seconds, int sample_rate) {
    signal->length = (int)(duration_seconds * sample_rate);
    signal->data = (float*)calloc(signal->length, sizeof(float));
    signal->sample_rate = sample_rate;

    // Frequency is in Hz

    for (int i = 0; i < signal->length; i++) {
        signal->data[i] = sinf(2.0f * M_PI * frequency * i / sample_rate);
    }
}