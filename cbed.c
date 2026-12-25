#include "cbed.h"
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
    stbi_image_free(img);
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

// struct to group errors
typedef struct {
    short *err_r;
    short *err_b;
    short *err_g;
} ResidualError;

// process and compare RGB values
unsigned char *processImage(
    unsigned char *img,
    int *width,
    int *height,
    ResidualError *out_err
) {

    int w = *width;
    int h = *height;
    int total_pixels = w * h;

    int *groups = malloc(total_pixels * sizeof(int));

    // set every pixel to -1 to signify that they aren't assigned to any color group yet
    for (int i = 0; i < total_pixels; i++) {
        groups[i] = -1; // marks each pixel in the image unassigned
    }

    // allocate memory/create arrays inside of memory
    unsigned char *rep_r = malloc(total_pixels * sizeof(unsigned char));
    unsigned char *rep_g = malloc(total_pixels * sizeof(unsigned char));
    unsigned char *rep_b = malloc(total_pixels * sizeof(unsigned char));
    
    int *pixel_group = calloc(total_pixels, sizeof(int));
    unsigned long *sum_r = calloc(total_pixels, sizeof(unsigned long));
    unsigned long *sum_g = calloc(total_pixels, sizeof(unsigned long));
    unsigned long *sum_b = calloc(total_pixels, sizeof(unsigned long));

    int *pixel_count = calloc(total_pixels, sizeof(int));
    int num_groups = 0;

    // assign each pixel to a color group and find color averages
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

                    int dr = (int)red1 - (int)rep_r[g];
                    int dg = (int)green1 - (int)rep_g[g];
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

            // add sums to each value
            sum_r[no_group] += red1;
            sum_g[no_group] += green1;
            sum_b[no_group] += blue1;
            // count for how many pixels
            pixel_count[no_group]++;

            // find averages of each color to update
            rep_r[no_group] = (unsigned char)(sum_r[no_group] / pixel_count[no_group]);
            rep_g[no_group] = (unsigned char)(sum_g[no_group] / pixel_count[no_group]);
            rep_b[no_group] = (unsigned char)(sum_b[no_group] / pixel_count[no_group]);

        }

    }

    // find the residual error for the final averages
    short *err_r = malloc(total_pixels * sizeof(short));
    short *err_g = malloc(total_pixels * sizeof(short));
    short *err_b = malloc(total_pixels * sizeof(short));

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int pixel_index = y * w + x;
            int g = groups[pixel_index];

            unsigned char red1, green1, blue1;
            getPixelRGB(img, w, h, x, y, &red1, &green1, &blue1);

            err_r[pixel_index] = (short)red1 - (short)rep_r[g];
            err_g[pixel_index] = (short)green1 - (short)rep_g[g];
            err_b[pixel_index] = (short)blue1 - (short)rep_b[g];

            
        }
    }

    // map each pixel and their new RGB values to newImg
    unsigned char *newImg = malloc(total_pixels * 3 * sizeof(unsigned char));

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int pixel_index = y * w + x;
            int g = groups[pixel_index];
            
            if (g >= 0) {
                int rgb_index = pixel_index * 3;
                newImg[rgb_index] = rep_r[g];
                newImg[rgb_index + 1] = rep_g[g];
                newImg[rgb_index + 2] = rep_b[g];
            }
        }
    }

    // free all temporary memory
    free(groups);
    free(rep_r);
    free(rep_g);
    free(rep_b);
    free(sum_r);
    free(sum_g);
    free(sum_b);
    free(pixel_count);

    out_err -> err_r = err_r;
    out_err -> err_g = err_g;
    out_err -> err_b = err_b;

    return newImg;

}

// retrieve original image by adding errors  
unsigned char *decompressImage(
    unsigned char *newImg,
    int *width,
    int *height,
    ResidualError *out_err
) {
    int w = *width;
    int h = *height;
    int total_pixels = w * h;

    unsigned char *recovered = malloc(total_pixels * 3 * sizeof(unsigned char));

    for (int y = 0; y < h; y++) {

        for (int x = 0; x < w; x++) {
            int pixel_index = y * w + x;
            int rgb_index = pixel_index * 3;

            recovered[rgb_index] = (unsigned char)((short)newImg[rgb_index] + out_err -> err_r[pixel_index]);
            recovered[rgb_index + 1] = (unsigned char)((short)newImg[rgb_index + 1] + out_err -> err_g[pixel_index]);
            recovered[rgb_index + 2] = (unsigned char)((short)newImg[rgb_index + 2] + out_err -> err_b[pixel_index]);

        }
    }

    return recovered;

}