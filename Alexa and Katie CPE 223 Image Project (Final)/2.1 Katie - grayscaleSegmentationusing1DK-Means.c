#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "image_io.h"
#include <math.h>

#include "low_pass.h" // Our headers
#include "high_pass.h"
#include "histogram.h"
#include "segmentation.h"


long long kMeansLogic(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height, int k, int modifyImage);
void elbowMethod(long long wCSSResults[], int *kFound);

void segmentation(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height) {

    // ----------- Automatic K logic -----------

    int k;
    int kFound = 1;

    // This automatic K logic uses the WCSS formula to get a WCSS value for each K between 1-12
    // Then it uses y = mx + b to find the slope
    // Then uses the vertical distance formula d = |y - y_1|
    // Then uses elbowMethod() to find K_i with the farthest distance from the slope

    long long wCSSResults[12];
    for(k = 1; k <= 12; k++) {
        wCSSResults[k - 1] = kMeansLogic(image, width, height, k, 0);
        printf("K = %d and WCSS = %lld\n", k, wCSSResults[k - 1]);
    }

    elbowMethod(wCSSResults, &kFound);
    printf("K found: %d\n", kFound);

    kMeansLogic(image, width, height, kFound, 1); // Runs the k value found by the elbow method (WCSS)
}

// Finished Revision

long long kMeansLogic(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height, int k, int modifyImage) {

    int centroid[k];
    // Randomize centroids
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

        if (iterations % 10 == 0)
            printf("On iteration %d/100\n", iterations + 1);

    }

    // ---------- WCSS (to find Elbow Method) Logic -----------

    long long wCSS = 0;
    for(int r = 0; r < height; r++) {
        for(int c = 0; c < width; c++) {
            // Formula WCSS = \sum{N}{p = 1}(P - C)^2
            wCSS += ( (pixelAssignment[r][c][0] - centroid[pixelAssignment[r][c][1]]) * (pixelAssignment[r][c][0] - centroid[pixelAssignment[r][c][1]]) );
        }
    }

    if (modifyImage) {

        // ---------- Modifying each pixel to original image -----------

        printf("Modifying original image... \n");

        for (int r = 0; r < height; r++) {
            for (int c = 0; c < width; c++) {
                image[r][c] = centroid[pixelAssignment[r][c][1]];
            }
        }

        printf("Result Made, Sending\n");

    }

    return wCSS;
}

void elbowMethod(long long wCSSResults[], int *kFound) {

    double maxDistance = 0;

    // Finding y = m*x + b

    for(int k = 2; k < 12; k++) {

        double m = (wCSSResults[11] - wCSSResults[0]) / (12.0 - 1.0);
        double y = wCSSResults[0] + ( m * (k - 1));
        double d = fabs(y - wCSSResults[k - 1]);

        *kFound = d > maxDistance ? k : *kFound;
        maxDistance = d > maxDistance ? d : maxDistance;
    }
}

