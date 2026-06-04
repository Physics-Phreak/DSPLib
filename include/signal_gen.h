#ifndef SIGNAL_GEN_H
#define SIGNAL_GEN_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "dsp_types.h"

#define M_PI 3.14159265358979323846

// Impulse response generator functions
void generate_echo_ir(Signal* ir, float duration_seconds, float delay_seconds, float decay_factor, int sample_rate);

// Wave generator functions
void generate_sine_wave(Signal* signal, float frequency, float duration_seconds, int sample_rate);

#endif