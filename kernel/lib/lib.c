#include "lib.h"



void memsets(void* ptr, int value, size_t num)
{
   unsigned char* p = (unsigned char*)ptr;
    for (size_t i = 0; i < num; i++) {
        p[i] = (unsigned char)value;
    }

    return ptr;
}

void* memcpys(void* dest, const void* src, size_t num)
{
    unsigned char* d = (unsigned char*)dest;
    const unsigned char* s = (const unsigned char*)src;

    for (size_t i = 0; i < num; i++) {
        d[i] = s[i];
    }

    return dest;
}