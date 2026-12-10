
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"
#include "common.h"

typedef struct _DecodeInfo
{
    /* Stego image information */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    uint size_extn;
    char extn_secret_file[10];

    uint size_secret_file;

    char output_fname[256];
    FILE *fptr_output;

} DecodeInfo;

/* Validate command-line arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Open the stego image */
Status open_decode_files(DecodeInfo *decInfo);

/* Open output file */
Status open_output_file(DecodeInfo *decInfo);

/* Decode one byte from 8 image bytes */
Status decode_byte_from_lsb(FILE *fptr_stego_image,unsigned char *data);

/* Decode the magic string */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode extension length */
Status decode_size_of_extn(DecodeInfo *decInfo);

/* Decode secret-file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret-file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret-file contents */
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif
