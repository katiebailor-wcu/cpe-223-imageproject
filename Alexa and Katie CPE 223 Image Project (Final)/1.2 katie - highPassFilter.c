#include <stdio.h>
#include "image_io.h"
#include "high_pass.h"

int highPassFilter(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height, int kernelSize) {

    static unsigned char result[MAX_HEIGHT][MAX_WIDTH];

    if (kernelSize < 3 || kernelSize % 2 == 0) {
        printf("\n\n[ERROR] >>>>>>> The kernel size [%d] must be odd and at least 3 <<<<<<<\n\n", kernelSize);
        return 1;
    }

    int radius = kernelSize / 2; // Radius as in how much it goes up down left and right

    printf("Calculating Image Weight...\n");

    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {

            int weight = (4 * radius) * image[r][c];

            for (int d = 1; d <= radius; d++) { // Logic to calculate each pixel for the filter
                /* up */    weight -= (r - d < 0)       ? 0 : image[r - d][c];
                /* down */  weight -= (r + d >= height) ? 0 : image[r + d][c];
                /* left */  weight -= (c - d < 0)       ? 0 : image[r][c - d];
                /* right */ weight -= (c + d >= width)  ? 0 : image[r][c + d];
            }

            // Makes the image brighter so its easier to see (+128)
            int displayValue = weight + 128;

            if (displayValue < 0) {
                displayValue = 0;
            } else if (displayValue > 255) {
                displayValue = 255;
            }

            result[r][c] = (unsigned char)displayValue;
        }
    }

    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            image[r][c] = result[r][c];
        }
    }

    printf("Result Made, Sending\n");

    return 0;
}
