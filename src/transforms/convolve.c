#include <stdio.h>
#include <stdlib.h>

#include "dsp_types.h"
#include "dsp_operations.h"

void dsp_convolve_classical(Signal* input, Signal* kernel, Signal* output){
    output->length = input->length + kernel->length - 1;
    output->data = (float*)malloc(output->length * sizeof(float));
    output->sample_rate = input->sample_rate;

    for (int i = 0; i < input->length; i++) {
        for (int j = 0; j < kernel->length; j++) {
            output->data[i + j] += input->data[i] * kernel->data[j];
        }
    }
}