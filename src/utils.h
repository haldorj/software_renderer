#ifndef UTILS_H
#define UTILS_H

#include <assert.h>

static void swap_u8(uint8_t* first, uint8_t* second)
{
    assert(first);
    assert(second);
    
    const uint8_t temp = *first;
    *first = *second;
    *second = temp;
}

static void swap_int(int* first, int* second)
{
    assert(first);
    assert(second);
    
    const int temp = *first;
    *first = *second;
    *second = temp;
}

#endif