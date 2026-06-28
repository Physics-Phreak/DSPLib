// Written with ChatGPT's assistance

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include <hdf5/serial/hdf5.h>

#include "dsp_types.h"
#include "io.h"

int export_spectrum_as_csv(const char* filename, Spectrum* spectrum) {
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


int export_spectrogram_as_hdf5(const char* filename, Spectrogram* spec) {
    if (!spec ||
        !spec->spectrumArray ||
        spec->num_segments <= 0)
    {
        return -1;
    }

    const int num_segments = spec->num_segments;
    const int fft_length =
        spec->spectrumArray[0].length;

    hid_t file_id = -1;
    hid_t dataspace_id = -1;
    hid_t dataset_id = -1;

    float *real_buffer = NULL;
    float *img_buffer = NULL;

    file_id = H5Fcreate(
        filename,
        H5F_ACC_TRUNC,
        H5P_DEFAULT,
        H5P_DEFAULT);

    if (file_id < 0)
        goto error;

    /*
     * Flatten spectra into contiguous buffers
     */

    real_buffer =
        malloc(sizeof(float) *
               num_segments *
               fft_length);

    img_buffer =
        malloc(sizeof(float) *
               num_segments *
               fft_length);

    if (!real_buffer || !img_buffer)
        goto error;

    for (int seg = 0; seg < num_segments; seg++)
    {
        Spectrum *s =
            &spec->spectrumArray[seg];

        if (s->length != fft_length)
            goto error;

        memcpy(
            &real_buffer[seg * fft_length],
            s->realCoeff,
            fft_length * sizeof(float));

        memcpy(
            &img_buffer[seg * fft_length],
            s->imgCoeff,
            fft_length * sizeof(float));
    }

    hsize_t dims[2] =
    {
        (hsize_t)num_segments,
        (hsize_t)fft_length
    };

    dataspace_id =
        H5Screate_simple(2, dims, NULL);

    /*
     * Save real coefficients
     */

    dataset_id =
        H5Dcreate2(
            file_id,
            "/real",
            H5T_NATIVE_FLOAT,
            dataspace_id,
            H5P_DEFAULT,
            H5P_DEFAULT,
            H5P_DEFAULT);

    H5Dwrite(
        dataset_id,
        H5T_NATIVE_FLOAT,
        H5S_ALL,
        H5S_ALL,
        H5P_DEFAULT,
        real_buffer);

    H5Dclose(dataset_id);

    /*
     * Save imaginary coefficients
     */

    dataset_id =
        H5Dcreate2(
            file_id,
            "/img",
            H5T_NATIVE_FLOAT,
            dataspace_id,
            H5P_DEFAULT,
            H5P_DEFAULT,
            H5P_DEFAULT);

    H5Dwrite(
        dataset_id,
        H5T_NATIVE_FLOAT,
        H5S_ALL,
        H5S_ALL,
        H5P_DEFAULT,
        img_buffer);

    H5Dclose(dataset_id);
    H5Sclose(dataspace_id);

    /*
     * Save metadata attributes
     */

    #define WRITE_INT_ATTR(NAME, VALUE)                      \
    do {                                                     \
        hid_t attr_space = H5Screate(H5S_SCALAR);            \
        hid_t attr = H5Acreate2(                             \
            file_id,                                         \
            NAME,                                            \
            H5T_NATIVE_INT,                                  \
            attr_space,                                      \
            H5P_DEFAULT,                                     \
            H5P_DEFAULT);                                    \
                                                           \
        H5Awrite(attr, H5T_NATIVE_INT, &(VALUE));            \
                                                           \
        H5Aclose(attr);                                      \
        H5Sclose(attr_space);                                \
    } while(0)

    WRITE_INT_ATTR(
        "segment_length",
        spec->segment_length);

    WRITE_INT_ATTR(
        "num_segments",
        spec->num_segments);

    WRITE_INT_ATTR(
        "segment_jump",
        spec->segment_jump);

    WRITE_INT_ATTR(
        "total_length",
        spec->total_length);

    WRITE_INT_ATTR(
        "signal_sample_rate",
        spec->signal_sample_rate);

    H5Fclose(file_id);

    free(real_buffer);
    free(img_buffer);

    return 0;

    error:
    if (dataset_id >= 0)
        H5Dclose(dataset_id);

    if (dataspace_id >= 0)
        H5Sclose(dataspace_id);

    if (file_id >= 0)
        H5Fclose(file_id);

    free(real_buffer);
    free(img_buffer);

    return -1;
}