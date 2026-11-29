# Image Steganography using C

## Overview
Image Steganography is a C-based project that hides secret messages inside BMP image files using the Least Significant Bit (LSB) technique.

The project allows users to encode secret information into an image and decode the hidden message from the encoded image without significantly affecting its visual appearance.

## Features
- Encode secret text messages into BMP images.
- Decode hidden messages from encoded BMP images.
- Uses the Least Significant Bit (LSB) algorithm.
- Validates input files and supported file formats.
- Maintains the original image dimensions.
- Supports custom magic strings for message identification.

## Technologies Used
- Programming Language: C
- Concepts: File Handling, Pointers, Bitwise Operations, Structures
- File Format: BMP Images
- Platform: Linux (GCC Compiler)

## Project Structure
- `main.c` – Main program execution.
- `encode.c` – Encoding implementation.
- `decode.c` – Decoding implementation.
- `common.h` – Common definitions and function declarations.
- `types.h` – Enumerations and data types.
- `beautiful.bmp` – Sample input image.

## How to Compile
```bash
gcc *.c -o steganography
```

## How to Run
```bash
./steganography
```

## Working Principle
1. Read the input BMP image.
2. Extract the secret message from the user.
3. Convert message data into binary.
4. Embed message bits into the least significant bits of image bytes.
5. Generate a new stego image containing the hidden message.
6. Decode the message by extracting the embedded bits.

## Learning Outcomes
- Understanding file handling in C.
- Practical implementation of bitwise operations.
- Working with BMP image file structures.
- Understanding data encoding and decoding techniques.
- Improved problem-solving and modular programming skills.

## Author
Karthi-KeyanG
