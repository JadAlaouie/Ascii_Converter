# ASCII Art Converter

A simple C program that converts images into ASCII art using the STB image library.

## Overview

This program reads an image file and converts it to ASCII art by:
1. Loading the image pixel data
2. Converting each pixel to grayscale
3. Mapping brightness values to ASCII characters
4. Outputting the result to the console

## How It Works

### Character Mapping
The program uses a predefined string of ASCII characters arranged from darkest to lightest:
```
`^",:;Il~i~+_-?][}{1)(|)}]\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$
```

### Algorithm Steps

1. **Image Loading**: Uses the STB image library to load the image file and extract pixel data
   ```c
   unsigned char *ImageData = stbi_load(argv[1], &Width, &Height, &PixelSize, 0);
   ```

2. **Pixel Processing**: For each pixel in the image:
   - Extract RGB values
   - Calculate grayscale average: `(R + G + B) / 3.0`
   - Handle alpha channel if present (RGBA images)

3. **Character Mapping**: Convert brightness to character index:
   ```c
   int CharIndex = (int)(CharsLen * (Avg / 255.0f));
   ```
   - Brightness 0 (black) → darkest character (`)
   - Brightness 255 (white) → lightest character ($)

4. **Output**: Print each character, adding newlines at the end of each row

### Memory Management
The program properly frees the allocated image memory:
```c
stbi_image_free(ImageData);
```

## Code Structure

```c
#include <stdio.h>
#include <string.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

int main(int argc, char *argv[]){
    // Character array for ASCII mapping
    char Chars[] = "`^\",:;Il~i~+_-?][}{1)(|)}]\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
    
    // Load image
    int Width, Height, PixelSize;
    unsigned char *ImageData = stbi_load(argv[1], &Width, &Height, &PixelSize, 0);
    
    if(ImageData){
        // Process each pixel
        for(int row = 0; row < Height; row++){
            for(int col = 0; col < Width; col++){
                // Extract RGB values
                unsigned char R = *Pixels++;
                unsigned char G = *Pixels++;
                unsigned char B = *Pixels++;
                
                // Calculate grayscale and map to character
                float Avg = (R + G + B) / 3.0f;
                int CharIndex = (int)(CharsLen * (Avg / 255.0f));
                putchar(Chars[CharIndex]);
            }
            putchar('\n'); // New line for each row
        }
        stbi_image_free(ImageData); // Free memory
    }
    
    return 0;
}
```

## Dependencies

- **STB Image Library**: A single-header image loading library
  - Download `stb_image.h` from [STB GitHub](https://github.com/nothings/stb)
  - Place in a `stb/` directory relative to your source file

## Compilation

```bash
gcc -fdiagnostics-color=always -g Ascii_Converter.c -o Ascii_Converter.exe
```

## Demo


![Output Example](https://github.com/user-attachments/assets/ae4896f9-a3b9-46d2-a0eb-cedce68b6bfb)


## Usage

```bash
./Ascii_Converter.exe <image_file>
```

### Example:
```bash
./Ascii_Converter.exe linus.png
```

### Save output to file:
```bash
./Ascii_Converter.exe linus.png > ascii_art.txt
```

## Supported Image Formats

The STB library supports:
- JPEG
- PNG
- TGA
- BMP
- PSD
- GIF
- HDR
- PIC

## File Structure

```
root/
│   Ascii_Converter.c
│   linus.png
│   README.md
│       
└───stb/
        stb_image.h
```

## Technical Notes

- **Grayscale Conversion**: Uses simple averaging method `(R+G+B)/3`
- **Character Selection**: Linear mapping from brightness to character index
- **Memory Safety**: Includes bounds checking and proper memory deallocation
- **Error Handling**: Checks for successful image loading and proper arguments

## Possible Enhancements

- Add image resizing for better terminal output
- Implement weighted grayscale conversion (0.299*R + 0.587*G + 0.114*B)
- Add color-to-ASCII mapping
- Support for different aspect ratios
- Command-line options for character sets and output size
