// Written with ChatGPT's assistance

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "dsp_types.h"
#include "io.h"

int export_spectrum(const char* filename, Spectrum* spectrum) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
        return -1;

    fprintf(fp, "real,img\n");

    for (int i = 0; i < spectrum->length; i++)
    {
        fprintf(fp, "%f,%f\n",
                spectrum->realCoeff[i],
                spectrum->imgCoeff[i]);
    }

    fclose(fp);
    return 0;
}