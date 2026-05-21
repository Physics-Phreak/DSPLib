#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "dsp_types.h"
#include "io.h"

int main() {
    Signal signal;
    WavHeader header;

    if (import_wav("data/audio_carnatic.wav", &signal, &header) != 0) {
        fprintf(stderr, "Error importing WAV file.\n");
        return 1;
    }

    export_wav("data/audio_carnatic_copy.wav", &signal, &header);

    free(signal.data);
    return 0;
}