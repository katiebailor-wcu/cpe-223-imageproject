#include <stdio.h>
#include <ctype.h>
#include "image_io.h"
#include "low_pass.h" // Our headers
#include "high_pass.h"
#include "histogram.h"
#include "segmentation.h"

/*
//Make the function name
void lowPassFilter(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height){
double kernel [3][3]={
    {1.0/9.0,1.0/9.0,1.0/9.0},
    {1.0/9.0,1.0/9.0,1.0/9.0},
    {1.0/9.0,1.0/9.0,1.0/9.0}
    };

// Create a temporary array (unsigned= can not store negative numbers)
unsigned char Temp[MAX_HEIGHT][MAX_WIDTH];
// This goes through all the rows of the image
for (int row= 0; row < height; ++row){
// This goes through all the columns of the image
    for (int column= 0;  column < width; ++column){
        double sum=0.0;
}
// Set up the inner 3x3 Kernel Loops
for(int k_row

}

//handle border & multiply-Add
//save to temp and copy back to image

*/
#define KERNEL_size 3 // 3x3 kernel just like the example
void lowPassFilter(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height){
    static unsigned char result[MAX_HEIGHT][MAX_WIDTH];

    int radius = KERNEL_size /2;   //how far the kernel reaches from the center pixel
    int cellCount= KERNEL_size * KERNEL_size; // 9 for a 3x3 kernel
    // going through all the rows and columns
    for (int row = 0; row < height; row++){
        for (int column = 0; column < width; column++){

            int sum = 0;
            // picks each neighbor in the 3x3 box around the current pixel
            // too change rows you would have to move up or down (vertically)
            for (int countRow = -radius; countRow <= radius; countRow++ ){
                    for( int countColumn= -radius; countColumn <= radius; countColumn++){
                int neighborRow= row +countRow;  //neighbor row
                int neighborColumn= column + countColumn; //neighbor column

                //Zero padding: only inculdes neighbor if it lies inside the image box, if there is nothing it will be skipped
                if( neighborRow >= 0 && neighborRow < height && neighborColumn >=0 && neighborColumn <width){
                    sum += image[neighborRow][neighborColumn];

                }
            }
        }
        // average the summed neighbors and round to the nearest whole number
        result[row][column]= (unsigned char)((sum +cellCount/2)/cellCount);
    }
}
     // copy filtered results back into original image array
    for(int row=0; row < height; row++){
        for(int column = 0; column < width; column++){
            image[row][column]= result[row][column];
        }
    }
}



