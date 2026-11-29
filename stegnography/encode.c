#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include <stdlib.h>

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    /* Validate source image */
    char *res = strrchr(argv[2],'.');
    if(res != NULL && strcmp(res,".bmp") == 0)
    {
        encInfo->src_image_fname = malloc ( (strlen(argv[2]) + 1) * sizeof(char));
        
        if (encInfo->src_image_fname == NULL) 
        {
            return e_failure;
        }

        strcpy( encInfo->src_image_fname, argv[2] );

        // printf("Source image filename stored successfully\n"); 
    }
    else
    {
        printf("Source image should be a .bmp file\n");
        return e_failure;
    }
    
    /* Validate secret file */
    res = strrchr(argv[3],'.');
    if(res != NULL && strcmp(res,".txt") == 0)
    {
        encInfo->secret_fname = malloc ( (strlen(argv[3]) + 1 ) * sizeof(char));
        
        if (encInfo->secret_fname == NULL) 
        {
            return e_failure;
        }

        strcpy( encInfo->secret_fname, argv[3]);

        /* Store the extension .txt */
        strcpy(encInfo->extn_secret_file, res);

        // printf("Secret filename stored successfully\n");
    }
    else
    {
        printf("Secret file should be a .txt file\n");
        return e_failure;
    }
    
    /* Output stego image */
    if(argv[4] == NULL)
    {
        encInfo->stego_image_fname = malloc((strlen("stego.bmp") + 1) * sizeof(char));

        if (encInfo->stego_image_fname == NULL) 
        {
            return e_failure;
        }
        strcpy( encInfo->stego_image_fname , "stego.bmp");
    }
    else
    {
        res = strrchr(argv[4],'.');
        if(res != NULL && strcmp(res,".bmp") == 0)
        {
            encInfo->stego_image_fname = malloc ( (strlen(argv[4]) + 1 ) * sizeof(char));
            
            if (encInfo->stego_image_fname == NULL) 
            {
                return e_failure;
            }

            strcpy( encInfo->stego_image_fname, argv[4]);

        }
        else
        {
            printf("Output file should be a .bmp file\n\n");
            return e_failure;
        }
    }    
    
    return e_success;

}


uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);

    uint size = ftell(fptr);

    rewind(fptr);

    return size;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    // Move to BMP width location
    fseek(fptr_image, 18, SEEK_SET);

    // Read width
    if (fread(&width, sizeof(int), 1, fptr_image) != 1)
    {
        return 0;
    }

    // Read height
    if (fread(&height, sizeof(int), 1, fptr_image) != 1)
    {
        return 0;
    }

    printf("Width = %u\n", width);
    printf("Height = %u\n", height);

    // Move the file pointer back to the beginning
    rewind(fptr_image);

    return width * height * 3;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return success
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        // Clear the LSB
        image_buffer[i] = image_buffer[i] & 0xFE;

        // Extract one bit from data and store it in the LSB
        image_buffer[i] = image_buffer[i] | ((data >> (7 - i)) & 1);
    }

    return e_success;
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[MAX_IMAGE_BUF_SIZE];
    for(int i = 0 ; i< size; i++)
    {
        if(fread(image_buffer , 1 , MAX_IMAGE_BUF_SIZE , fptr_src_image) != MAX_IMAGE_BUF_SIZE)
        {
            return e_failure;
        }
        if (encode_byte_to_lsb( data[i],image_buffer ) == e_failure)
        {
            return e_failure;
        }
        if (fwrite(image_buffer, 1, MAX_IMAGE_BUF_SIZE, fptr_stego_image) != MAX_IMAGE_BUF_SIZE)
        {
            return e_failure;
        }

    }
    return e_success;
}
Status encode_int_to_image(long data, EncodeInfo *encInfo)
{
    char image_buffer[sizeof(long) * 8];

    /* Read image bytes required to encode the long integer */
    if (fread(image_buffer, 1, sizeof(long) * 8, encInfo->fptr_src_image) != sizeof(long) * 8)
    {
        return e_failure;
    }

    /* Encode the bits into the image buffer */
    for (int i = 0; i < sizeof(long) * 8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> ((sizeof(long) * 8 - 1) - i)) & 1);
    }

    /* Write modified image bytes into stego image */
    if (fwrite(image_buffer, 1, sizeof(long) * 8, encInfo->fptr_stego_image) != sizeof(long) * 8)
    {
        return e_failure;
    }

    return e_success;
}



//==============================================================================================================================================
//==============================================================================================================================================





Status  check_capacity(EncodeInfo *encInfo)
{
    /* Get secret file size */
    encInfo->size_secret_file = 
        get_file_size(encInfo->fptr_secret);

    /* Get BMP image capacity */
    encInfo->image_capacity = 
        get_image_size_for_bmp(encInfo->fptr_src_image);

    // Calculate the total size of data to be hidden in the image
    long size_of_info = sizeof(long) + strlen(encInfo->magic_string) +
                        sizeof(long) + strlen(encInfo->extn_secret_file) +
                        sizeof(long) + encInfo->size_secret_file;

    // Check whether the image has enough space for the encoded data
    // printf("%d",encInfo->image_capacity);
    if (size_of_info * 8 <= encInfo->image_capacity)
    {
        return e_success;
    }

    return e_failure;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];

    // Read 54 bytes from source BMP
    if (fread(buffer, 1, 54, fptr_src_image) != 54)
    {
        return e_failure;
    }

    // Write 54 bytes to stego BMP
    if (fwrite(buffer, 1, 54, fptr_dest_image) != 54)
    {
        return e_failure;
    }

    return e_success;  
}

Status encode_size_ms(int size, EncodeInfo *encInfo)
{
    if (encode_int_to_image(size, encInfo) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if(encode_data_to_image((char *)magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int extn_size = strlen(file_extn);

    /* Encode extension size */
    if (encode_int_to_image(extn_size, encInfo) == e_failure)
    {
        return e_failure;
    }

    /* Encode the actual extension */
    if (encode_data_to_image( (char *)file_extn, extn_size, encInfo->fptr_src_image, encInfo->fptr_stego_image ) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    if (encode_int_to_image(file_size, encInfo) == e_failure)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    int ch;

    while ((ch = fgetc(encInfo->fptr_secret)) != EOF)
    {
        char data = (char)ch;

        if (encode_data_to_image(&data, 1,
                                 encInfo->fptr_src_image,
                                 encInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;

    while ((ch = fgetc(fptr_src)) != EOF)
    {
        if (fputc(ch, fptr_dest) == EOF)
        {
            return e_failure;
        }
    }

    return e_success;
}








Status do_encoding(EncodeInfo *encInfo)
{
    printf("\n========================================\n");
    printf("          STEGANOGRAPHY - ENCODE\n");
    printf("========================================\n\n");

    /* Open all files */
    if (open_files(encInfo) == e_failure)
    {
        printf("Failed to open files\n");
        return e_failure;
    }

    printf("Source Image       : %s\n", encInfo->src_image_fname);
    printf("Secret File        : %s\n", encInfo->secret_fname);
    printf("Stego Image        : %s\n", encInfo->stego_image_fname);

    /* Get magic string from user */
    printf("\nEnter Magic String : ");

    if (fgets(encInfo->magic_string, sizeof(encInfo->magic_string), stdin) == NULL)
    {
        return e_failure;
    }

    encInfo->magic_string[strcspn(encInfo->magic_string, "\n")] = '\0';

    /* Check capacity */
    if (check_capacity(encInfo) == e_failure)
    {
        printf("Error: Not enough space in the image\n");
        return e_failure;
    }

    printf("Image Capacity     : Sufficient\n");

    /* Copy BMP header */
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Failed to copy BMP header\n");
        return e_failure;
    }

    /* Encode magic string size */
    if (encode_size_ms(strlen(encInfo->magic_string), encInfo) == e_failure)
    {
        printf("Failed to encode magic string size\n");
        return e_failure;
    }

    /* Encode magic string */
    if (encode_magic_string(encInfo->magic_string, encInfo) == e_failure)
    {
        printf("Failed to encode magic string\n");
        return e_failure;
    }

    printf("Magic String       : Stored\n");

    /* Encode secret file extension */
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("Failed to encode secret file extension\n");
        return e_failure;
    }

    /* Encode secret file size */
    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Failed to encode secret file size\n");
        return e_failure;
    }

    /* Encode secret file data */
    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Failed to encode secret file data\n");
        return e_failure;
    }

    printf("Secret File        : Stored\n");

    /* Copy remaining image data */
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Failed to copy remaining image data\n");
        return e_failure;
    }

    printf("\n----------------------------------------\n");
    printf("        Encoding Successful!\n");
    printf("----------------------------------------\n\n");

    return e_success;
}