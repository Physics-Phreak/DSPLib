#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#include <math.h>

#include "dsp_types.h"
#include "dsp_operations.h"
#include "dsp_transforms.h"


void dsp_fft_real(Signal* input, Spectrum* output, unsigned int N) {
    // Implementation of radix-2 FFT for a real valued input signal.
    // N is the number of samples as a power of 2 [i.e. 2^N samples exist].    
    // Floating point arithmetic is used.

    // References used:
    // - https://graphics.stanford.edu/~seander/bithacks.html [for bit reversal]
    // - https://vanhunteradams.com/FFT/FFT.html [for overview of implementation]
    // - Signals, Systems and Signal Processing - P. P. Vaidhyanathan [for overview of FFT]
    
    // The implementation differs in a few ways from the the above code reference. 
    //    The intuition for the implementation comes from the above textbook.
    //    A factor of 1/2 is applied to every pass to normalise the transform

    // Also for my own future reference, I have included the following relations
    //      dw = w_s/N where dw is the angular frequency resolution,
    //              w_s is the sampling frequency (in rad/s),
    //              N is the number of samples in the signal (not the same N as the input parameter)
    //
    //      frequency (in Hz) corresponding to the kth FFT bin = k*f_s/N
    //              where f_s is the sampling frequency in Hz, 
    //              N is the number of samples in the signal (not the same N as the input parameter)
    //      Hence in cases where f_s = N (in value), f = k (again in value)

    // output must be uninitialised

    unsigned int num_samples = 1 << N; // 2^N samples
    if ((unsigned int)input->length != num_samples) {
        fprintf(stderr, "Error: Input signal length must be 2^N for FFT.\n");
        return;
    }

    // Each index of the sinTable corresponds to sin(2*pi*i/num_samples) => W_N^i
    float* sinTable = (float*)calloc((num_samples), sizeof(float));
    for (unsigned int i = 0; i < num_samples / 4; i++) sinTable[i] = sinf(2.0f * M_PI * i / num_samples);
    for (unsigned int i = 0; i < num_samples / 4; i++) {
        sinTable[i + num_samples/4] = sinTable[num_samples/4 - (i + 1)];
        sinTable[i + num_samples/2] = -sinTable[i];
        sinTable[i + 3*num_samples/4] = -sinTable[i + num_samples/4];
    }
    
    // Temporary spectrum arrays
    float* tempReal = (float*)calloc(num_samples, sizeof(float));
    float* tempImg = (float*)calloc(num_samples, sizeof(float));

    unsigned int twiddleIndex;
    float twiddleReal = 0.0f;
    float twiddleImg = 0.0f;

    float evenReal = 0.0f;
    float evenImg = 0.0f;
    float oddReal = 0.0f;
    float oddImg = 0.0f;

    // Fourier transform loop variables
    unsigned int batch_size = 1;
    unsigned int num_batches = num_samples;

    // For bit reversal
    float* reordered_signal = (float*)calloc(num_samples, sizeof(float));
    unsigned int s = sizeof(float) * CHAR_BIT; // bit size; must be power of 2 
    unsigned int mask = ~0;         
    
    for (unsigned int m=0; m < num_samples; m++) {
        s = sizeof(float) * CHAR_BIT; // bit size; must be power of 2 
        mask = ~0;
        unsigned int m_new = m;
        while ((s >>= 1) > 0) {
            mask ^= (mask << s);
            m_new = ((m_new >> s) & mask) | ((m_new << s) & ~mask);
        }
        m_new >>= sizeof(m) * CHAR_BIT - N; // shift to get the N most significant bits
        reordered_signal[m_new] = input->data[m];
    }
    memcpy(tempReal, reordered_signal, num_samples * sizeof(float));
    
    // FFT operations start from here
    for (unsigned int k = 1; k <=N; k++) { 
        // k is the pass number, from 1 to N
        batch_size <<= 1; // batch size is 2^k [number of values in odd and even transform together]
        num_batches >>= 1; // number of batches is 2^(N-k)

        // Between all the batches, we iterate through values with the same twiddle factor
        // There are batch_size/2 of these values (number of terms in the even transform)
        // This loop iterates through all twiddle values for the current pass
        for (unsigned int i = 0; i < batch_size/2; i++) {
            // The twiddle factors are ith power of (W_N to the power of num_samples/batch_size) 
            twiddleIndex = i * num_batches;
            twiddleReal = sinTable[twiddleIndex + num_samples/4];
            twiddleImg = -sinTable[twiddleIndex];
            
            // Now we iterate through all the batches, 
            //  and operate on the terms with the above twiddle value
            for (unsigned int j = 0; j < num_samples; j += batch_size) {
                // The loop jumps to the start of each batch
                //    and the even and odd terms corresponding
                //    to the current twiddle factor are operated on
                evenReal = tempReal[j + i];
                evenImg = tempImg[j + i];
                oddReal = tempReal[j + i + batch_size/2]*twiddleReal - tempImg[j + i + batch_size/2]*twiddleImg;
                oddImg = tempReal[j + i + batch_size/2]*twiddleImg + tempImg[j + i + batch_size/2]*twiddleReal;

                tempReal[j + i] = (evenReal + oddReal)/2.0;
                tempImg[j + i] = (evenImg + oddImg)/2.0;
                tempReal[j + i + batch_size/2] = (evenReal - oddReal)/2.0;
                tempImg[j + i + batch_size/2] = (evenImg - oddImg)/2.0;
            }
        }
    }

    output->realCoeff = (float*)calloc(num_samples, sizeof(float));
    output->imgCoeff = (float*)calloc(num_samples, sizeof(float));

    memcpy(output->realCoeff, tempReal, num_samples * sizeof(float));
    memcpy(output->imgCoeff, tempImg, num_samples * sizeof(float));
    output->length = num_samples;
    output->signal_sample_rate = input->sample_rate;

    free(sinTable);
    free(tempReal);
    free(tempImg);
    free(reordered_signal);
}



void dsp_stft_real(Signal* input, Spectrogram* output, unsigned int segment_length_pow, 
                                unsigned int segment_jump, unsigned int windowing) {

    // Implementation of STFT using the previous FFT function.
    // Segment length must be provided as a power of 2 (2^N), the jump need not be any fixed number
    // The last few samples will be ignored if it is not included in the windows.
    // Ideally, a windowing function should be passed as a pointer so that 
    //      it is appliled on each window.
    // Input spectrogram must be uninitialised/with an empty spectrum array.


    Signal segment;

    int segment_length = 1u << segment_length_pow;

    unsigned int num_segments = ((input->length - segment_length) / segment_jump) + 1;

    output->signal_sample_rate = input->sample_rate;
    output->total_length = input->length;
    output->segment_length = segment_length;
    output->segment_jump = segment_jump;
    output->num_segments = num_segments;

    output->spectrumArray = (Spectrum*)malloc(num_segments*sizeof(Spectrum));

    segment.length = segment_length;
    segment.sample_rate = input->sample_rate;

    segment.data = (float*)malloc(segment_length*sizeof(float));

    for (int i = 0; i < num_segments; i++) {
        memcpy(segment.data, &(input->data[i*segment_jump]), segment_length*sizeof(float));

        if (windowing == 1) dsp_window_hanning(&segment);

        dsp_fft_real(&segment, &(output->spectrumArray[i]), segment_length_pow);
    }

    free(segment.data);
}