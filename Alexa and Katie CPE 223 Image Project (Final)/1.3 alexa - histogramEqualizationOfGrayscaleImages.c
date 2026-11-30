#include <stdio.h>
#include <ctype.h>
#include "image_io.h"

#include "low_pass.h" // Our headers
#include "high_pass.h"
#include "histogram.h"
#include "segmentation.h"

#define MAX_LEVEL 255
// Count total number of pixel associated with each pixel intensity
void histogram(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height) {
    int pixelCount[256] ={0}; //tracks how many pixels have each shade of gray
    int newShade [256]= {0}; //stores the new shade of gray

    int totalPixels= width *height; //total number of pixels in image
    int totalCount =0; //count of pixels from dark to brightest

    for(int row=0; row <height; row++){ //loop through every row top to bottom
        for(int column =0; column < width; column++){ // loops through every column from left to right
            int currentShade = image[row][column]; //read the gray value of the current pixel
            pixelCount[currentShade]++; //add 1 to the counter for this gray shade
        }
    }

    for (int shade=0; shade <256; shade++){ //loop through all 256 gray shades from darkest to brightest
        totalCount += pixelCount[shade];
        newShade[shade] = (totalCount * MAX_LEVEL)/ totalPixels;
    }
    for (int row =0; row < height; row++){ //loops through every row of the image
        for(int column =0; column <width; column++){ // loops through every column of the image
            int oldShade= image[row][column]; //gets the pixels orginal gray shade
            image[row][column]= (unsigned char)newShade[oldShade]; // updates the pixel with its new shade
        }
    }
}
