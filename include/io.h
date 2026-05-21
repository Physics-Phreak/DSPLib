#ifndef IO_H
#define IO_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "dsp_types.h"
#include "io.h"

int import_wav(const char* filename, Signal* signal, WavHeader* header);
int export_wav(const char* filename, Signal* signal, WavHeader* header);

int import_spectrum(const char* filename, Spectrum* spectrum);
int export_spectrum(const char* filename, Spectrum* spectrum);

#endif