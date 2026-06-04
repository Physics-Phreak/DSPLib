// File to generate impulse responses of some stndard types

#include <stdio.h>
#include <stdlib.h>

#include "dsp_types.h"
#include "signal_gen.h"

void generate_echo_ir(Signal* ir, float duration_seconds, float delay_seconds, float decay_factor, int sample_rate) {
    ir->length = (int)(duration_seconds * sample_rate);
    ir->data = (float*)calloc(ir->length, sizeof(float));
    ir->sample_rate = sample_rate;

    int delay_samples = (int)(delay_seconds * sample_rate);
    ir->data[0] = 1.0f;
    for (int i = 1; i < ir->length; i++) {
        if (i < delay_samples) {
            ir->data[i] = 0.0f; // No echo at the beginning
        } else {
            ir->data[i] = decay_factor * ir->data[i - delay_samples]; // Echo with decay
        }
    }
}