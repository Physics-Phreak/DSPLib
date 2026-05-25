#ifndef SIGNAL_GEN_H
#define SIGNAL_GEN_H

#include <stdio.h>
#include <stdlib.h>

#include "dsp_types.h"

void generate_echo_ir(Signal* ir, float duration_seconds, float delay_seconds, float decay_factor, int sample_rate);

#endif