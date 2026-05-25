#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "dsp_types.h"
#include "dsp_operations.h"
#include "signal_gen.h"
#include "io.h"

int main() {
    Signal input_signal;
    WavHeader input_header;

    Signal echo_ir;
    Signal output_signal;

    if (import_wav("data/test_shortened_44100.wav", &input_signal, &input_header) != 0) {
        fprintf(stderr, "Error importing WAV file.\n");
        return 1;
    }

    generate_echo_ir(&echo_ir, 5.0f, 0.3f, 0.9f, input_header.sample_rate);
    dsp_convolve(&input_signal, &echo_ir, &output_signal);

    if (export_wav("data/output.wav", &output_signal, &input_header) != 0) {
        fprintf(stderr, "Error exporting WAV file.\n");
        return 1;
    }

    free(input_signal.data);
    free(echo_ir.data);
    free(output_signal.data);
    return 0;
}