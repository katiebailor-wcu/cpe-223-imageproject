#ifndef LOW_PASS_H_INCLUDED
#define LOW_PASS_H_INCLUDED

#include "image_io.h"  // Defines MAX_WIDTH and MAX_HEIGHT

void lowPassFilter(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height, int KERNEL_size);

#endif // LOW_PASS_H_INCLUDED
