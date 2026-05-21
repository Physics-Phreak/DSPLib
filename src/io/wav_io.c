// Written with ChatGPT's assistance

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "dsp_types.h"
#include "io.h"

int import_wav(const char* filename, Signal* signal, WavHeader* header){
    
    FILE* file = fopen(filename, "rb");

    // Header handling
    fread(
        header,
        sizeof(WavHeader),
        1,
        file
    );
    
    if (header->channels != 1) return 1;

    int sample_count = header->data_size / sizeof(short);
    short* temp = malloc(sample_count * sizeof(short));

    // Data handling
    fread(
        temp,
        sizeof(short),
        sample_count,
        file
    );

    signal->length = sample_count;
    signal->sample_rate = header->sample_rate;

    signal->data = malloc(sample_count * sizeof(float));

    for (int i = 0; i < sample_count; i++) signal->data[i] = temp[i] / 32768.0f;

    // Cleaning malloc memory
    free(temp);
    fclose(file);

    return 0;
}

int export_wav(const char* filename, Signal* signal, WavHeader* header){
    FILE* file = fopen(filename, "wb");

    if (file == NULL) return 1;

    // Update header values, skipped for now
    /*
    header->channels = 1;
    header->bits_per_sample = 16;
    header->data_size = signal->length * sizeof(int16_t);
    header->overall_size = header->data_size + sizeof(WavHeader) - 8;
    header->sample_rate = signal->sample_rate;
    header->byterate = header->sample_rate * header->channels * header->bits_per_sample / 8;
    header->block_align = header->channels * header->bits_per_sample / 8;
    */

    // Write header
    fwrite(
        header,
        sizeof(WavHeader),
        1,
        file
    );

    // Convert float samples -> int16 PCM
    int16_t* temp = malloc(signal->length * sizeof(int16_t));

    if (temp == NULL) {
        fclose(file);
        return 1;
    }

    for (int i = 0; i < signal->length; i++) {

        float sample = signal->data[i];

        // Clamp to [-1, 1]
        if (sample > 1.0f) sample = 1.0f;
        if (sample < -1.0f) sample = -1.0f;

        temp[i] = (int16_t)(sample * 32767.0f);
    }

    // Write PCM data
    fwrite(
        temp,
        sizeof(int16_t),
        signal->length,
        file
    );

    free(temp);
    fclose(file);

    return 0;
}

