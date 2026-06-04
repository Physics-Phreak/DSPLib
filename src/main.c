#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "dsp_types.h"
#include "dsp_operations.h"
#include "dsp_transforms.h"
#include "signal_gen.h"
#include "io.h"
#include "utils.h"

void echoTest(char *input_filename, char *output_filename) {
    Signal input_signal;
    WavHeader input_header;

    Signal echo_ir;
    Signal output_signal;

    if (import_wav(input_filename, &input_signal, &input_header) != 0) {
        fprintf(stderr, "Error importing WAV file.\n");
        return;
    }
    printf("Input WAV: %d samples, Sample Rate: %d Hz\n", input_signal.length, input_header.sample_rate);

    generate_echo_ir(&echo_ir, 1.0f, 0.01f, 0.7f, input_header.sample_rate);
    printf("Generated Echo IR: %d samples\n", echo_ir.length);

    dsp_convolve_classical(&input_signal, &echo_ir, &output_signal);

    if (export_wav(output_filename, &output_signal, &input_header) != 0) {
        fprintf(stderr, "Error exporting WAV file.\n");
        return;
    }

    free(input_signal.data);
    free(echo_ir.data);
    free(output_signal.data);
}

int main(int argc, char *argv[]) {

    // First argument is sin wave frequency in Hz 
    // Second argument is the number of samples as a power of 2 (same is used as sin wave sample rate in Hz)

    // Currently doesnt perform an error handling

    float signal_freq = atof(argv[1]); //Frequency in Hz
    unsigned int sample_rate = 1 << atoi(argv[2]);

    Signal testSin;
    Spectrum testSinSpectrum;

    // Test sin wave is generated
    generate_sine_wave(&testSin, signal_freq, 1.0f, sample_rate);
    
    testSinSpectrum.realCoeff = (float*)calloc(testSin.length, sizeof(float));
    testSinSpectrum.imgCoeff = (float*)calloc(testSin.length, sizeof(float));

    // FFT is performed
    dsp_fft_real(&testSin, &testSinSpectrum, (unsigned int)atoi(argv[2]));

    // Spectrum saved to csv file
    export_spectrum("sine_wave_spectrum.csv", &testSinSpectrum);
    
    // Free allocated memory
    free(testSin.data);
    free(testSinSpectrum.realCoeff);
    free(testSinSpectrum.imgCoeff);

    return 0;
}