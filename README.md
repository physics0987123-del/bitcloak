# BitCloak

BitCloak is a C++ steganography project that hides a secret image inside a cover image, 
and recovers it again.The hidden data is not visible to the human eye.

## What is steganography?

Steganography is the practice of hiding information 
inside another file so that nobody suspects it is there.Unlike encryption,
which scrambles a message, steganography hides the fact that a message exists at all.

## How it works

BitCloak uses the **Least Significant Bit (LSB)** technique on BMP images.
Each pixel color value is made of 8 bits, 
and changing the last bit changes the color so slightly that the eye cannot notice.
BitCloak replaces those last bits with the bits of the secret image,
and reads them back out to extract it.

## Features

- Hide a secret image inside a BMP cover image
- Extract the hidden image from the encoded file
- Written in C++ with no external libraries

## Project structure

- `src/main.cpp`: main program
- `src/Image.h`: image loading and saving
- `image/image.bmp`: sample cover image

## Build and run

    g++ src/main.cpp -o bitcloak
    ./bitcloak

On Windows PowerShell, run it with `.\bitcloak.exe`.

## Author

Areeba syed
