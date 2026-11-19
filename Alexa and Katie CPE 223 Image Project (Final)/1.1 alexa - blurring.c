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

// Create a temp Array
unsigned char Temp[MAX_HEIGHT][MAX_WIDTH];
// Set up the outer image loop
for (int row= 0; row < height; ++row){
    for (int column= 0;  column < width; ++column)
}


}



// Set up the inner 3x3 Kernel Loops
//handle border & multiply-Add
//save to temp and copy back to image

*/


