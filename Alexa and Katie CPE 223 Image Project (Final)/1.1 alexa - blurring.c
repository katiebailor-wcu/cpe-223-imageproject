#include <stdio.h>
#include <ctype.h>
#include "image_io.h"

#include "low_pass.h" // Our headers
#include "high_pass.h"
#include "histogram.h"
#include "segmentation.h"

/*
//Make the function name
void BlurImage(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height){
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

