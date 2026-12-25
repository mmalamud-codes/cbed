#ifndef CBED_H
#define CBED_H

unsigned char *loadImage (
    const char *filename,
    int *width,
    int *height,
    int *channels
);

void freeMemory(void *ptr);

int getPixelRGB(
    unsigned char *img,
    int width,
    int height,
    int x,
    int y,
    unsigned char *red,
    unsigned char *blue,
    unsigned char *green
);

typedef struct {
    short *err_r;
    short *err_b;
    short *err_g;
} ResidualError;

unsigned char *processImage(
    unsigned char *img,
    int *width,
    int *height,
    ResidualError *out_err
);

unsigned char *decompressImage(
    unsigned char *newImg,
    int *width,
    int *height,
    ResidualError *out_err
);

#endif