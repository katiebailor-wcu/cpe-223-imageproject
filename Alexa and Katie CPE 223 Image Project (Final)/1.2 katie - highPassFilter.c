#include <stdio.h>
#include <ctype.h>
#include "image_io.h"

#include "low_pass.h" // Our headers
#include "high_pass.h"
#include "histogram.h"
#include "segmentation.h"

void highPassFilter(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height) {

    static unsigned char result[MAX_HEIGHT][MAX_WIDTH];

    printf("Calculating Image Weight...\n");

    for (int r = 0; r < height - 1; r++) { // =>
        for (int c = 0; c < width - 1; c++) { // Loops for each pixel in the image

            int weight = 4 * image[r][c];

            /* up */    weight -= (r - 1 < 0)       ? 0 : image[r - 1][c];
            /* down */  weight -= (r + 1 >= height) ? 0 : image[r + 1][c];
            /* left */  weight -= (c - 1 < 0)       ? 0 : image[r][c - 1];
            /* right */ weight -= (c + 1 >= width)  ? 0 : image[r][c + 1];

            if (weight < 0) {
                weight = 0;
            } else if (weight > 255) {
                weight = 255;
            }

                for (int r = 0; r < height; r++) {
                    for (int c = 0; c < width; c++) {
                        image[r][c] = result[r][c];
                    }
                }

            result[r][c] = (unsigned char)weight; // cast
        }
    }

    printf("Result Made, Sending");

    return;

}
