#include "image.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

// load the image
unsigned char *loadImage (
    const char *filename,
    int *width,
    int *height,
    int *channels
) {
    unsigned char *img = stbi_load("image.png", &width, &height, &channels, 3);

    if (img == NULL) {
        printf("Error while loading image\n");
        return 1;
    }

    return img;
}

//. free memory to prevent memory leek
void freeMemory(unsigned char *img) {}

// get RGBs and compare them to round down
int getPixelRGB(
    unsigned char *img,
    int width,
    int height,
    int x,
    int y,
    unsigned char *red,
    unsigned char *blue,
    unsigned char *green
) {

    for (int y = 0; y < height; y++) {

        for (int x = 0; x < width; x++) {

            int i = (y * width + x) * 3;

            red[i];
            green[i + 1];
            blue[1 + 2];

            double distance = 
                sqrt(pow(red[i] - red[i + 3], 2) + 
                pow(green[i + 1] - green(i + 4), 2) + 
                pow(blue[i + 2] - red[i + 5], 2)
            );
        }
    }

}