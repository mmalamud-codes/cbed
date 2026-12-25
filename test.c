#include <stdio.h>
#include <stdlib.h>
#include "cbed.h"
#include "stb/stb_image_write.h"

typedef struct {
    short *err_r;
    short *err_b;
    short *err_g;
} ResidualError;

int main() {
    int width = 0;
    int height = 0;
    int channels = 0;

    unsigned char *img = loadImage("image.png", &width, &height, &channels);

    if (img == NULL) {
        fprintf(stderr, "Error: Could not load image\n");
        return 1;
    }

    ResidualError out_err = {0};

    unsigned char *newImg = processImage(img, &width, &height, &out_err);

    if (newImg == NULL) {
        fprintf(stderr, "Error: Failed to process image\n");
        freeMemory(img);
        return 1;
    }

    if (!stbi_image_write("compressed.png", width, height, 3, newImg, width * 3)) {
        fprintf(stderr, "Error: Could not write compressed.png\n");

        freeMemory(img);
        freeMemory(newImg);
        freeMemory(out_err.err_r);
        freeMemory(out_err.err_g);
        freeMemory(out_err.err_b);

        return 1;
    }
    else {
        fprintf("Saved compressed image to compressed.png\n");
    }

    unsigned char *recovered = decompressImage(newImg, &width, &height, &out_err);

    if (recovered != NULL) {
        stbi_write_png("recovered.png", width, height, 3, recovered, width * 3);
        free(recovered);
    }

    freeMemory(img);
    freeMemory(newImg);
    freeMemory(out_err.err_r);
    freeMemory(out_err.err_g);
    freeMemory(out_err.err_b);

    return 0;
    
}
