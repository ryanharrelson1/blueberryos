#ifndef LIB_H
#define LIB_H
#include <stdint.h>
#include <stddef.h>



void memsets(void* ptr, int value, size_t num);
void* memcpys(void* dest, const void* src, size_t num);

#endif /* LIB_H */