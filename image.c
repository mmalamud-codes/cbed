#include "image.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"

// load the image
unsigned char *loadImage (
    const char *filename,
    int *width,
    int *height,
    int *channels
) {
    unsigned char *img = stbi_load(
        filename, 
        width, 
        height, 
        channels, 
        3
    );

    return img;
}

// free memory to prevent memory leak
void freeMemory(unsigned char *img) {
    stb_image_free(img);
}

// get RGB values
int getPixelRGB(
    unsigned char *img,
    int width,
    int height,
    int x,
    int y,
    unsigned char *red,
    unsigned char *green,
    unsigned char *blue
) {

    int i = (y * width + x) * 3;

    *red = img[i];
    *green = img[i + 1];
    *blue = img[i + 2];

    return 0;
}

// process and compare RGB values
unsigned char *processImage(
    unsigned char *img,
    unsigned char *newImg,
    int *width,
    int *height
) {

    int w = *width;
    int h = *height;
    int total_pixels = w * h;

    int *groups = malloc(total_pixels * sizeof(int));

    for (int i = 0; i < total_pixels; i++) {
        groups[i] = -1; // marks each pixel in the image unassigned
    }

    unsigned char *rep_r = malloc(total_pixels * sizeof(unsigned char));
    unsigned char *rep_g = malloc(total_pixels * sizeof(unsigned char));
    unsigned char *rep_b = malloc(total_pixels * sizeof(unsigned char));
    int *pixel_group = calloc(total_pixels, sizeof(int));
    int num_groups = 0;

    // first two loops find pixels using coordinated (x and y)
    for (int y = 0; y < h; y++) {

        for (int x = 0; x < w; x++) {
            int pixel_index = y * w + x;

            unsigned char red1, green1, blue1;
            getPixelRGB(img, w, h, x, y, &red1, &green1, &blue1);

            int no_group = -1;
            double thresholds[] = {25.0, 50.0, 85.0, 120.0};
            int num_thresholds = 4;

            for (int t = 0; t < num_thresholds; t++) {
                for (int g = 0; g < num_groups; g++) {

                    int dr = (int)red1 - (int)rep_r[g];;
                    int dg = (int)green1 - (int)rep_g[g];;
                    int db = (int)blue1 - (int)rep_b[g];

                    double dist = sqrt((dr * dr) + (dg * dg) + (db * db));

                    if (dist <= thresholds[t]) {
                        no_group = g;
                        break;
                    }

                }

                if (no_group != -1) {
                    break;
                }

            }

            // makes new group if not within given threshold
            if (no_group == -1) {
                no_group = num_groups;
                rep_r[no_group] = red1;
                rep_g[no_group] = green1;
                rep_b[no_group] = blue1;
                num_groups++;

            }
            
            groups[pixel_index] = no_group;

            for (int g = 0; g < num_groups; g++) {
                // find averages of each color to update
            }

        }

    }

    return newImg;

}