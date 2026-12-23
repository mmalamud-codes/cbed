#ifndef IMAGE_H
#define IMAGE_H

unsigned char *loadImage (
    const char *filename,
    int *width,
    int *height,
    int *channels
);

void freeMemory(unsigned char *img);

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

unsigned char *processImage(
    unsigned char *img,
    unsigned char *newImg,
    int *width,
    int *height
)

#endif