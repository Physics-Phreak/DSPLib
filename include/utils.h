#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>

#include "dsp_types.h"

#define M_PI 3.14159265358979323846

void pad_zeros_post_signal(Signal* signal, int new_length);
void crop_to_length(Signal* signal, int new_length);

#endif