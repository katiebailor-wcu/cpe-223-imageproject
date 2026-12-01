#ifndef SEGMENTATION_H_INCLUDED
#define SEGMENTATION_H_INCLUDED

#include "image_io.h"  // Defines MAX_WIDTH and MAX_HEIGHT

void segmentation(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height); // k is automatic!

long long kMeansLogic(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height, int k, int modifyImage);
void elbowMethod(long long wCSSResults[], int *kFound);

#endif // SEGMENTATION_H_INCLUDED
