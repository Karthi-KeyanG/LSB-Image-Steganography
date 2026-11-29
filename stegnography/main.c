/*
Name                : Karthikeyan .G
Class               : 26015C
Start Date          : 01/09/2026
End Date            : 07/09/2026
Project Name        : Steganography

Project Description :
 The Steganography is a simple application designed to help
 .   users hide secret information inside a BMP image.
  .      It uses the Least Significant Bit (LSB) technique to
   .         store the secret data within the image without
    .            significantly changing its appearance.
     
    .         The application allows users to encode a secret
     .        file into a BMP image and decode the hidden
      .       information from the stego image later.

FEATURES

1. Encode Secret Data
   Allows users to hide a secret text file inside a BMP image
   using the LSB steganography technique.

2. Decode Secret Data
   Allows users to extract the hidden secret file from a
   stego BMP image.

3. Magic String
   Uses a magic string to identify and verify whether the
   hidden data belongs to the expected steganography format.

4. Secret File Extension
   Stores the extension of the secret file so that the
   decoded file can be created with the correct file type.

5. Secret File Size
   Stores the size of the secret file to determine how much
   data needs to be decoded from the stego image.

6. BMP Header Protection
   Preserves the BMP header and starts encoding the secret
   information after the header.

7. Capacity Check
   Checks whether the BMP image has enough capacity to store
   the secret information before encoding.

8. Help
   Provides usage instructions and examples when the user
   runs the application with -h or without arguments.

*/


#include <stdio.h>

#include "types.h"
#include "encode.h"
#include "decode.h"

#include <string.h>
#include <stdlib.h>




void print_help(void)
{
    printf("\n========================================\n");
    printf("       STEGANOGRAPHY - HELP\n");
    printf("========================================\n");

    printf("\nUsage:\n");
    printf("  ./a.out -e <source.bmp> <secret.txt>\n");
    printf("  ./a.out -d <stego.bmp>\n");
    printf("  ./a.out -h\n");

    printf("\nOptions:\n");
    printf("  -e    Encode secret file into BMP image\n");
    printf("  -d    Decode secret file from BMP image\n");
    printf("  -h    Display help message\n");

    printf("\nExamples:\n");
    printf("  ./a.out -e beautiful.bmp secret.txt\n");
    printf("  ./a.out -d stego.bmp\n");
    printf("  ./a.out -h\n");

    printf("\n========================================\n");
}



OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
        return e_encode;
    else if (strcmp(argv[1],"-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    if (argc < 2)
    {
        print_help();
        return 0;
    }

    if (strcmp(argv[1], "-h") == 0)
    {
        print_help();
        return 0;
    }

    OperationType res =  check_operation_type(argv);

    if (res == e_encode)
    {
        EncodeInfo encInfo;
        if( read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            do_encoding(&encInfo);
        }
        else
        {
            printf("Invalid operation \n");
             exit(0);
        }
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            if (do_decoding(&decInfo) == e_success)
            {
                printf("\n");
            }
            else
            {
                printf("Decoding failed\n");
            }
        }
    }
    else
    {
        printf("Invalid opreration\n");
        exit(0);
    }
}
