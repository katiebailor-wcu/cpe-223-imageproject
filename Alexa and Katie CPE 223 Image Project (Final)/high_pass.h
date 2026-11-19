#ifndef HIGH_PASS_H_INCLUDED
#define HIGH_PASS_H_INCLUDED

#include "image_io.h"  // Defines MAX_WIDTH and MAX_HEIGHT

void highPassFilter(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height, int kernelSize);

#endif // HIGH_PASS_H_INCLUDED
