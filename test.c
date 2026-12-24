#include <stdio.h>
#include <stdlib.h>
#include "image.h"
#include "stb/stb_image_write.h"

int main() {
    int width = 0;
    int height = 0;
    int channels = 0;

    unsigned char *img = loadImage("image.png", &width, &height, &channels);
    if (img == NULL) {
        fprintf(stderr, "Error: Could not load image.png\n");
        return 1;
    }

    unsigned char *newImg = processImage(img, &width, &height);
    if (newImg == NULL) {
        fprintf(stderr, "Error: Image processing failed\n");
        freeMemory(img);
        return 1;
    }

    if (!stbi_write_png("output.png", width, height, 3, newImg, width * 3)) {
        fprintf(stderr, "Error: Could not write output.png\n");
    } else {
        printf("Saved processed image (%dx%d) to output.png\n", width, height);
    }

    freeMemory(img);
    free(newImg);

    return 0;
}
