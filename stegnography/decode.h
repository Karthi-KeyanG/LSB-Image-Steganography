#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decode.h"
#include "types.h"

/* Structure to store information required for decoding */

typedef struct _DecodeInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image;

    char *secret_fname;
    FILE *fptr_secret;

    char extn_secret_file[5];

    long size_magic_string;   
    long size_secret_file;

    char magic_string[100];

    char *secret_string;

} DecodeInfo;


/* Function prototypes */

/* Read and validate decode arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Open files */
Status open_decode_files(DecodeInfo *decInfo);

/* Skip BMP header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode integer from image */
Status decode_int_from_image(long *data, DecodeInfo *decInfo);

/* Decode magic string */
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Open output secret file */
Status open_output_file(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode one byte from image */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode data from image */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image);

/* Close files */
Status close_decode_files(DecodeInfo *decInfo);

#endif