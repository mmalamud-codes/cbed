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

// free memory to prevent memory leak
void freeMemory(unsigned char *img) {}

// get RGBs and compare them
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

    // comparison thersholds
    double threshold1 = 10.0;
    double threshold2 = 30.0;
    double threshold3 = 60.0;

    for (int y = 0; y < height; y++) {

        for (int x = 0; x < width; x++) {

            int i = (y * width + x) * 3;

            unsigned char red1 = img[i];
            unsigned char green1 = img[i + 1];
            unsigned char blue1 = img[1 + 2];

            unsigned char red2 = img[i + 3];
            unsigned char green2 = img[i + 4];
            unsigned char blue2 = img[i + 5];

            // find how similar one pixel is to another
            double distance = 
                sqrt(pow(red1 - red2, 2) + 
                pow(green1 - green2, 2) + 
                pow(blue1 - blue2, 2)
            );

            double avgRed, avgGreen, avgBlue;

            

            /*if (distance <= threshold1) {
                
                // find average
                avgRed = (red1 + red2)/2;
                avgGreen = (green1 + green2)/2;
                avgBlue = (blue1 + blue2)/2;

                // update RBG values after finding average for each
                img[i] = avgRed;
                img[i + 3] = avgRed;

                img[i + 1] = avgGreen;
                img[i + 4] = avgGreen;

                img[i + 2] = avgBlue;
                img[i + 5] = avgBlue;
            } */
        }
    }

}