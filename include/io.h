#ifndef IO_H
#define IO_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include <hdf5/serial/hdf5.h>

#include "dsp_types.h"
#include "io.h"

int import_wav(const char* filename, Signal* signal, WavHeader* header);
int export_wav(const char* filename, Signal* signal, WavHeader* header);

int import_spectrum_as_csv(const char* filename, Spectrum* spectrum);
int export_spectrum_as_csv(const char* filename, Spectrum* spectrum);

int import_spectrogram_as_hdf5(const char* filename, Spectrogram* spectrogram);
int export_spectrogram_as_hdf5(const char* filename, Spectrogram* spectrogram);

#endif