#include <stdio.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

int main(int argc, char *argv[]){
    if(argc != 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    char Chars[] = "^\",:;Il!i~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@S";
    int CharsLen = strlen(Chars);

    int Width, Height, PixelSize;
    unsigned char *ImageData = stbi_load(argv[1], &Width, &Height, &PixelSize, 0);

    if(ImageData){
        unsigned char *Pixels = ImageData;
        for(int RowIndex = 0; RowIndex < Height; RowIndex++){
            for(int ColumnIndex = 0; ColumnIndex < Width; ColumnIndex++){
                unsigned char R = *Pixels++;
                unsigned char G = *Pixels++;
                unsigned char B = *Pixels++;
                if(PixelSize >= 4){
                    unsigned char A = *Pixels++;
                }
                float Avg = (R + G + B) / 3.0f;
                int CharIndex = (int)(CharsLen * (Avg / 255.0f));
                // Clamp to prevent out-of-bounds access
                if(CharIndex >= CharsLen) CharIndex = CharsLen - 1;
                putchar(Chars[CharIndex]);
            }
            putchar('\n');
        }
        stbi_image_free(ImageData);
    }
    else{
        printf("Failed to load image %s\n", argv[1]);
        return 1;
    }

    return 0;
}