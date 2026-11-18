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

/* static: image arrays are too large for local (stack) variables */
static unsigned char image[MAX_HEIGHT][MAX_WIDTH];

int readImageFile(char filename[], int width, int height) {
        /* Input: read the image file */
    printf("Image file (e.g. images/cat.jpg): ");
    scanf("%99s", filename);
    if (!readImage(filename, image, &width, &height)) {
        return 1;
    }

           /* Process: the image is now a 2D array of pixels, 0 (black) to 255 (white) */
            printf("Loaded %s: %d x %d pixels\n", filename, width, height);
            printf("Top-left pixel:  %d\n", image[0][0]);
            printf("Center pixel:    %d\n", image[height / 2][width / 2]);


            /* Output: save the image (the extension picks the format) */
            if (!writeImage("output/result2.png", image, width, height)) {
                return 1;
            }
            printf("Saved output/result2.png\n");
}

int main(void) {
    /* Declare */
    char filename[100];
    int width, height;


    // ---------- Menu ----------

    while (1) {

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
            printf("\n !!! Enter only one option at a time.\n\n");
            continue;
        }

        switch (input) { // Switch case for menu if single input
            case '1':
                readImageFile(filename, width, height);
                break;
            case '2':
                break;
            case '3':
                break;
            case '4':
                break;
            case 'e':
            case 'E':
                printf("Exiting...\n");

                return 0;

            default:
                printf("\n !!! INVALID OPTION [%c] (Enter 1-4 or E to exit)\n", input);
                break;
        }
        printf("\n");
    }

    // ---------- End Menu ----------
}\
