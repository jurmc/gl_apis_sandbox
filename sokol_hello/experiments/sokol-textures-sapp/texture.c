#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <stdio.h>

int main() {
    int w, h, n;

    unsigned char *data = stbi_load("~/karol.jpg\n", &w, &h, &n, 0);
    printf("w: %d, h: %d, n: %d", w, h, n);
    stbi_image_free(data);

    return 0;
}
