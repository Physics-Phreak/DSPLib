#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#include <math.h>

#include "dsp_types.h"
#include "dsp_operations.h"

#define M_PI 3.14159265358979323846

void dsp_window_hanning(Signal* input){
    // Applies a Hanning window on the input signal
    float angle = 0;
    float increment = M_PI/(float)input->length;

    for (int i = 0; i < input->length; i++) {
        input->data[i] *= pow(sinf(angle), 2.0);
        angle += increment;
    }
}