/*
 * main.c - Example: read an image and save it
 * CPE 223 - Engineering Programming II, Fall 2026
 *
 * Shows how to use image_io:
 *   readImage()  loads a JPG, PNG, BMP or PGM file into a 2D array (grayscale)
 *   writeImage() saves a 2D array as a PNG, JPG or BMP file
 */

#include <stdio.h>
#include <ctype.h>
#include "image_io.h"
#include <string.h>
#include <stdlib.h>

#include "low_pass.h" // Our headers
#include "high_pass.h"
#include "histogram.h"
#include "segmentation.h"

/* static: image arrays are too large for local (stack) variables */
static unsigned char image[MAX_HEIGHT][MAX_WIDTH];

int readImageFile(char filename[], int *width, int *height) {

    printf("Image file (e.g. images/cat.jpg): ");
    if (scanf("%99s", filename) != 1) {
        return 0;
    }

    return readImage(filename, image, width, height);
}

void sendImageToOutputFolder(const char *filename, int width, int height) {

    /* Process: the image is now a 2D array of pixels, 0 (black) to 255 (white) */

            printf("Loaded %s: %d x %d pixels\n", filename, width, height);
            printf("Top-left pixel:  %d\n", image[0][0]);
            printf("Center pixel:    %d\n", image[height / 2][width / 2]);

    /* Output: save the image (the extension picks the format) */

        if (!writeImage("output/result2.png", image, width, height)) {
            printf(" >>>>>>> COULD NOT SAVE IMAGE (wrong file name?) <<<<<<<");
            return;
        }
        printf("Saved output/result2.png\n");

        return;
}

int main(void) {
    // Variables for image
    char filename[100];
    int width, height;


    /* -------------------- Menu -------------------- */

    while (1) { // Menu loop

        printf("Menu Options - Type 'E' to exit \n\n"
               "Option [1] Blurring / Low Pass Filter: \n"
               "Option [2] High Pass Filter: \n"
               "Option [3] Histogram: \n"
               "Option [4] Grayscale Segmentation: \n\n"
               "Select >> "
               );

        char input; // Input for menu

        if (scanf(" %c", &input) != 1) { // Gets rid of the \n
            break;
        }


        int next; // Variables for extra inputs
        int extraInput = 0;
        while ((next = getchar()) != '\n' && next != EOF) { // Checks for extra inputs
            if (!isspace(next)) {
                extraInput = 1;
            }
        }

        if (extraInput) {
            printf("\n>>>>>>> Enter only one option at a time <<<<<<<\n\n");
            continue;
        }

        switch (input) { // Switch case for menu if single input

            case '1':
                if (!readImageFile(filename, &width, &height)) {
                    printf("\n\n>>>>>>> Could not load image <<<<<<<\n\n\n");
                    break;
                }

                int KERNEL_size;

                while(1) {
                    printf("Enter Kernel Size: ");
                    int result = scanf("%d", &KERNEL_size);
                    if (result == EOF) return 0; // Exit if a valid number is inputted

                    if (result == 0) {
                        scanf("%*s"); // If the input is not a number it will discard it >
                        printf("\n\n[ERROR] >>>>>>> Input a number <<<<<<<\n\n");
                        continue;
                    }

                    if (KERNEL_size < 3 || KERNEL_size % 2 == 0) {
                        printf("\n\n[ERROR] >>>>>>> The kernel size [%d] must be at least 3 and odd <<<<<<<\n\n", KERNEL_size); // Checks for correct number and if its odd
                    } else break;
                }

                lowPassFilter(image, width, height, KERNEL_size);
                sendImageToOutputFolder(filename, width, height);

                break;

            case '2':
                if (!readImageFile(filename, &width, &height)) {
                    printf("\n\n>>>>>>> Could not load image <<<<<<<\n\n\n");
                    break;
                }

                int kernelSize;

                while(1) {
                    printf("Enter Kernel Size: ");
                    int result = scanf("%d", &kernelSize);
                    if (result == EOF) return 0; // Exit if a valid number is inputted

                    if (result == 0) {
                        scanf("%*s"); // If the input is not a number it will discard it >
                        printf("\n\n[ERROR] >>>>>>> Input a number <<<<<<<\n\n");
                        continue;
                    }

                    if (kernelSize < 2) {
                        printf("\n\n[ERROR] >>>>>>> The kernel size [%d] must be at least 2 <<<<<<<\n\n", kernelSize); // Checks for correct number
                    } else break;
                }

                highPassFilter(image, width, height, kernelSize);
                sendImageToOutputFolder(filename, width, height);
                break;

            case '3':
                if (!readImageFile(filename, &width, &height)) {
                    printf("\n\n>>>>>>> Could not load image <<<<<<<\n\n\n");
                    break;
                }

                histogram(image, width, height);
                sendImageToOutputFolder(filename, width, height);

                break;

            case '4':
                if (!readImageFile(filename, &width, &height)) {
                    printf("\n\n>>>>>>> Could not load image <<<<<<<\n\n\n");
                    break;
                }

                segmentation(image, width, height); // k is automatic!
                sendImageToOutputFolder(filename, width, height);

                break;

            case 'e':
            case 'E':
                printf("Exiting...\n");
                return 0;

            default:
                printf("\n\n>>>>>>> INVALID OPTION [%c] (Enter 1-4 or E to exit) <<<<<<<\n\n\n", input);
                break;
        }
        printf("\n");
    }

    /* -------------------- End Menu -------------------- */
}
