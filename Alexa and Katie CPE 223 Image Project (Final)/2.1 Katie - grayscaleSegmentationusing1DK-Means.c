#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "image_io.h"

#include "low_pass.h" // Our headers
#include "high_pass.h"
#include "histogram.h"
#include "segmentation.h"

/*

void segmentation(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height) {

    // Automatic k logic:

    int k = (int)(width * height) / 255;

    int cluster[k];

    for (int i = 0; i < k; i++) {

        cluster[i] = rand() % 256;

    }

    // -------------------- Pixel Assignment to Nearest Centroid --------------------

    int colorSegment[256]; // Array that holds all brightness values ( -1 = unassigned)

    for (int i = 0; i < 256; i++) { // Makes all segments -1
        colorSegment[i] = -1;
    }

    for (int r = 0; r < height; r++) { // Centroid Logic

        for (int c = 0; c < width; c++) {

            int pixelValue = image[r][c];

            if (colorSegment[pixelValue] == -1) {

                int nearestCluster = 0;
                int minDistance = abs(pixelValue - cluster[0]);

                for (int i = 1; i < k; i++) {

                    int distance = abs(pixelValue - cluster[i]);

                    if (distance < minDistance) {

                        minDistance = distance;
                        nearestCluster = i;

                    }

                }

                colorSegment[pixelValue] = nearestCluster;

            }

        }

    }



    // -------------------- [END] Pixel Assignment to Nearest Centroid --------------------

}
*/
