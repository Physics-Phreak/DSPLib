#ifndef DSP_TYPES_H
#define DSP_TYPES_H

#include "dsp_types.h"

// Purely real signal, another strcut will have to be made for complex signals
typedef struct {
    float* data;
    int length;
    int sample_rate; // in Hz
} Signal;

typedef struct {
    float* realCoeff;
    float* imgCoeff;
    int length;
    int signal_sample_rate; // Sample rate of the original signal in Hz, for reference
} Spectrum; // Specifically for FFT, cause resolution and things can be found from length

typedef struct {
    Spectrum* spectrumArray;
    int segment_length;
    int num_segments;
    int segment_jump;
    int total_length;
    int signal_sample_rate;
} Spectrogram;

// WAV file header
#pragma pack(push, 1) // Ensure no padding
typedef struct {
    char riff[4];
    int overall_size;

    char wave[4];

    char fmt_chunk_marker[4];
    int length_of_fmt;

    short format_type;
    short channels;
    int sample_rate;
    int byterate;
    short block_align;
    short bits_per_sample;

    char data_chunk_header[4];
    int data_size;
} WavHeader;
#pragma pack(pop)

#endif