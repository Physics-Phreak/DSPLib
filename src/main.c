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

    int signal_length = 1 << atoi(argv[1]);

    Signal testSig;
    Signal reconstructedSig;
    Spectrum testSpectrum;

    WavHeader signalHeader;

    // Test sin wave is generated
    // generate_sine_wave(&testSig, 440, 1.0f, 44100);
    // pad_zeros_post_signal(&testSig, signal_length);
    
    import_wav("data/test_shortened_44100.wav", &testSig, &signalHeader);
    if (testSig.length > signal_length) {
        fprintf(stderr, "Error: Signal length exceeds specified length for FFT.\n");
        return 1;
    }
    int old_length = testSig.length;
    if (testSig.length < signal_length) pad_zeros_post_signal(&testSig, signal_length);
    

    testSpectrum.realCoeff = (float*)calloc(testSig.length, sizeof(float));
    testSpectrum.imgCoeff = (float*)calloc(testSig.length, sizeof(float));

    // FFT is performed
    dsp_fft_real(&testSig, &testSpectrum, (unsigned int)atoi(argv[1]));
    export_spectrum("sine_wave_spectrum.csv", &testSpectrum);
    
    // Reconstruct the signal
    dsp_additive_synthesis_real(&testSpectrum, &reconstructedSig, atof(argv[2]));
    
    // FFT on recontructed signal
    dsp_fft_real(&reconstructedSig, &testSpectrum, (unsigned int)atoi(argv[1]));
    export_spectrum("sine_wave_spectrum_reconstructed.csv", &testSpectrum);
    
    // export new audio
    crop_to_length(&reconstructedSig, old_length);
    export_wav("data/reconstructed_test.wav", &reconstructedSig, &signalHeader);

    // Free allocated memory
    free(testSig.data);
    free(reconstructedSig.data);
    free(testSpectrum.realCoeff);
    free(testSpectrum.imgCoeff);

    return 0;
}