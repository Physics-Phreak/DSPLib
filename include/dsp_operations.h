#ifndef DSP_OPERATIONS_H
#define DSP_OPERATIONS_H

#include <stdio.h>
#include <stdlib.h>

#include "dsp_types.h"

// Function declarations for DSP operations
void dsp_add(Signal* a, Signal* b, Signal* output);
void dsp_multiply(Signal* a, Signal* b, Signal* output);
void dsp_convolve_classical(Signal* input, Signal* kernel, Signal* output);

#endif // DSP_OPERATIONS_H