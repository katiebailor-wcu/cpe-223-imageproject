#include <stdio.h>
#include "image_io.h"
#include "high_pass.h"

void highPassFilter(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height, int kernelSize) {

    static unsigned char result[MAX_HEIGHT][MAX_WIDTH];

    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {

            int weight = 2 * (kernelSize - 1) * image[r][c];        // Weight of the middle pixel like 'M' in:
            // Generalized formula for kernel sizes                 //      [ 0 ][-1 ][ 0 ]
            // M = 2(k - 1)                                         //      [-1 ][ M ][-1 ]
                                                                    //      [ 0 ][-1 ][ 0 ]

                                                                    // The (/2) exists because for a kernel of size 3 (or kernel size 3*3) it goes up 1 in each direction
                                                                    // or for 5 (5*5) it goes 2 in each direction



            for (int i = 1; i <= (kernelSize - 1) / 2; i++) // Each for loop goes in its direction for the size of the kernel
            /* up */ weight -= (r - i < 0) ? 0 : image[r - i][c];

            for (int i = 1; i <= kernelSize / 2; i++)
            /* down */ weight -= (r + i >= height) ? 0 : image[r + i][c];

            for (int i = 1; i <= (kernelSize - 1) / 2; i++)
            /* left */ weight -= (c - i < 0) ? 0 : image[r][c - i];

            for (int i = 1; i <= kernelSize / 2; i++)
            /* right */ weight -= (c + i >= width) ? 0 : image[r][c + i];

            // Makes the image brighter so its easier to see (+128) [This is to match the prompt image Professor gave us]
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

    return;
}
