#include <stdio.h>
#include <stdlib.h>

#include "dsp_types.h"
#include "utils.h"

void pad_zeros_post_signal(Signal* signal, int new_length) {
    if (new_length <= signal->length) {
        fprintf(stderr, "Error: New length must be greater than current signal length.\n");
        return;
    }

    float* new_data = (float*)calloc(new_length, sizeof(float));
    if (new_data == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for zero padding.\n");
        return;
    }

    // Copy existing signal data to new array
    for (int i = 0; i < signal->length; i++) {
        new_data[i] = signal->data[i];
    }

    free(signal->data);
    signal->data = new_data;
    signal->length = new_length;
}


void crop_to_length(Signal* signal, int new_length) {
    if (new_length >= signal->length) {
        fprintf(stderr, "Error: New length must be less than current signal length.\n");
        return;
    }

    float* new_data = (float*)calloc(new_length, sizeof(float));
    if (new_data == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for shortening.\n");
        return;
    }

    // Copy existing signal data to new array
    for (int i = 0; i < new_length; i++) {
        new_data[i] = signal->data[i];
    }

    free(signal->data);
    signal->data = new_data;
    signal->length = new_length;
}