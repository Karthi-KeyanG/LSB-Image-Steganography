#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decode.h"
#include "types.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    char *res = strrchr(argv[2], '.');

    /* Check whether stego image is .bmp */
    if (res != NULL && strcmp(res, ".bmp") == 0)
    {
        decInfo->stego_image_fname = malloc(strlen(argv[2]) + 1);

        if (decInfo->stego_image_fname == NULL)
        {
            return e_failure;
        }

        strcpy(decInfo->stego_image_fname, argv[2]);

        printf("Stego image filename stored successfully\n");
    }
    else
    {
        printf("Error: Stego image must be a .bmp file\n");
        return e_failure;
    }

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image =
        fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        printf("Error: Unable to open stego image\n");
        return e_failure;
    }

    return e_success;
}

Status skip_bmp_header(FILE *fptr_stego_image)
{
    // move 54 bytes forward
    if(fseek(fptr_stego_image,54,SEEK_CUR) != 0)
    {
        return e_failure;
    }
    return e_success;

}

Status decode_int_from_image(long *data, DecodeInfo *decInfo)
{
    char image_buffer[sizeof(long) * 8];

    if (fread(image_buffer, 1, sizeof(long) * 8,
              decInfo->fptr_stego_image) != sizeof(long) * 8)
    {
        return e_failure;
    }

    *data = 0;

    for (int i = 0; i < sizeof(long) * 8; i++)
    {
        *data = (*data << 1) | (image_buffer[i] & 1);
    }

    return e_success;
}

Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    *data = 0;

    for (int i = 0; i < 8; i++)
    {
        *data = (*data << 1) | (image_buffer[i] & 1);
    }

    return e_success;
}

Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
    char image_buffer[8];

    for (int i = 0; i < size; i++)
    {
        if (fread(image_buffer, 1, 8, fptr_stego_image) != 8)
        {
            return e_failure;
        }

        if (decode_byte_from_lsb(&data[i], image_buffer) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo)
{
    if (decode_data_from_image(magic_string, decInfo->size_magic_string, decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    magic_string[decInfo->size_magic_string] = '\0';

    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    long extn_size;

    if (decode_int_from_image(&extn_size, decInfo) == e_failure)
    {
        return e_failure;
    }

    if (decode_data_from_image(decInfo->extn_secret_file, extn_size, decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    decInfo->extn_secret_file[extn_size] = '\0';

    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    if (decode_int_from_image(&decInfo->size_secret_file, decInfo) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char data;

    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        if (decode_data_from_image(&data, 1,decInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }

        decInfo->secret_string[i] = data;

        if (fputc(data, decInfo->fptr_secret) == EOF)
        {
            return e_failure;
        }
    }

    decInfo->secret_string[decInfo->size_secret_file] = '\0';

    return e_success;
}

Status open_output_file(DecodeInfo *decInfo)
{
    char filename[100];

    strcpy(filename, "decoded");
    strcat(filename, decInfo->extn_secret_file);

    decInfo->secret_fname = malloc(strlen(filename) + 1);

    if (decInfo->secret_fname == NULL)
    {
        return e_failure;
    }

    strcpy(decInfo->secret_fname, filename);

    decInfo->fptr_secret = fopen(decInfo->secret_fname, "wb");

    if (decInfo->fptr_secret == NULL)
    {
        printf("Error: Unable to create output file\n");
        return e_failure;
    }

    return e_success;
}

Status close_decode_files(DecodeInfo *decInfo)
{
    if (decInfo->fptr_stego_image != NULL)
    {
        fclose(decInfo->fptr_stego_image);
    }

    if (decInfo->fptr_secret != NULL)
    {
        fclose(decInfo->fptr_secret);
    }

    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    long magic_string_size;
    char user_magic_string[100];

    printf("\n========================================\n");
    printf("          STEGANOGRAPHY - DECODE\n");
    printf("========================================\n\n");

    printf("Stego Image        : %s\n",
           decInfo->stego_image_fname);

    /* Open stego image */
    if (open_decode_files(decInfo) == e_failure)
        return e_failure;

    /* Skip BMP header */
    if (skip_bmp_header(decInfo->fptr_stego_image) == e_failure)
        return e_failure;

    /* Decode magic string size */
    if (decode_int_from_image(&magic_string_size, decInfo) == e_failure)
        return e_failure;

    decInfo->size_magic_string = magic_string_size;

    /* Decode magic string */
    if (decode_magic_string(decInfo->magic_string, decInfo) == e_failure)
        return e_failure;

                // printf("Decoded Magic S ing : %s\n", decInfo->magic_string);

    /* Get magic string from user */
    printf("Enter Magic String   : ");

    if (fgets(user_magic_string,
              sizeof(user_magic_string), stdin) == NULL)
        return e_failure;

    user_magic_string[strcspn(user_magic_string, "\n")] = '\0';

    /* Compare magic strings */
    if (strcmp(decInfo->magic_string, user_magic_string) != 0)
    {
        printf("\nError: Invalid Magic String!\n");
        printf("Decoding failed.\n");
        return e_failure;
    }

    printf("Magic String         : Verified\n");

    /* Decode secret file extension */
    if (decode_secret_file_extn(decInfo) == e_failure)
        return e_failure;

    /* Open output file */
    if (open_output_file(decInfo) == e_failure)
        return e_failure;

    /* Decode secret file size */
    if (decode_secret_file_size(decInfo) == e_failure)
        return e_failure;

    printf("Secret File Type     : %s\n",
           decInfo->extn_secret_file);

    printf("Secret File Size     : %ld bytes\n",
           decInfo->size_secret_file);

    printf("Output File          : %s\n",
           decInfo->secret_fname);

    /* Allocate memory for secret string */
    decInfo->secret_string =
        malloc(decInfo->size_secret_file + 1);

    if (decInfo->secret_string == NULL)
        return e_failure;

    /* Decode secret file data */
    if (decode_secret_file_data(decInfo) == e_failure)
    {
        free(decInfo->secret_string);
        decInfo->secret_string = NULL;
        return e_failure;
    }

    /* Display secret string */
    printf("\nThis is the secret string:\n");
    printf("%s\n", decInfo->secret_string);

    /* Close files */
    if (close_decode_files(decInfo) == e_failure)
    {
        free(decInfo->secret_string);
        decInfo->secret_string = NULL;
        return e_failure;
    }

    printf("\n----------------------------------------\n");
    printf("        Decoding Successful!\n");
    printf("----------------------------------------\n");

    free(decInfo->secret_string);
    decInfo->secret_string = NULL;

    return e_success;
}