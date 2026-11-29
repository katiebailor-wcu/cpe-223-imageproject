#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "image_io.h"

#include "low_pass.h" // Our headers
#include "high_pass.h"
#include "histogram.h"
#include "segmentation.h"



void segmentation(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height) {

    // Automatic k logic:
    int k = 3; // TEMP manual

    int centroid[k];

    for (int i = 0; i < k; i++) { // Assigned
        centroid[i] = rand() % 256;
    }

    // ----------- Setting all pixels to -1 (the default value in this loop) -----------

    int pixelAssignment[height][width][2]; // Array for pixel for centroids

    for (int r = 0; r < height; r++) { // Loop to go through every pixel
        for(int c = 0; c < width; c++) { // to assign it to -1
            pixelAssignment[r][c][0] = image[r][c];
            pixelAssignment[r][c][1] = -1;
        }
    }

    printf("Initializing Pixel Assignment\n");

    int iterations = 0;
    while(iterations < 100 /* Max Iterations */) {
        int exit = 0; // Exit variable if centroids stop changing



        // ---------- Assigning each pixel to the nearest centroid -----------

        for (int r = 0; r < height; r++) { // Loop to go through every pixel
            for (int c = 0; c < width; c++) { // to assign it to the nearest centroid

                int centroidDistance = 256;
                int currentAssignment = -1;
                for (int i = 0; i < k; i++) { // Assigned pixel to nearest centroid
                    int distance = abs(pixelAssignment[r][c][0] - centroid[i]);
                    pixelAssignment[r][c][1] = centroidDistance > distance ? i : currentAssignment;
                    currentAssignment = pixelAssignment[r][c][1];
                    centroidDistance = centroidDistance > distance ? distance : centroidDistance;
                }
            }
        }

        // ---------- Recomputing each centroid as the means of all pixels assigned to it -----------

        for (int i = 0; i < k; i++) {

        int totalPixels = 0;
        int kSum = 0;

            for (int r = 0; r < height; r++) {
                for (int c = 0; c < width; c++) {
                    if (pixelAssignment[r][c][1] == i) {
                        kSum += pixelAssignment[r][c][0];
                        totalPixels++;
                    }
                }
            }

            int newCentroid = totalPixels > 0 ? ( kSum / totalPixels ) : centroid[i];
            exit = centroid[i] == newCentroid ? exit + 1 : exit; // Edits 'exit' variable to leave loop if all centroids stop changing
            centroid[i] = newCentroid;

        }

        // Loop break checks:
        if (exit == k) {
            printf("Ending on [%d] iterations\n", iterations);
            break;
        }
        iterations++;

        if (iterations % 10 == 0) printf("On iteration %d/100", iterations + 1);

    }

    // ---------- Modifying each pixel to original image -----------

    printf("Modifying original image... \n");

    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            image[r][c] = centroid[pixelAssignment[r][c][1]];
        }
    }

    printf("Result Made, Sending\n");



}
