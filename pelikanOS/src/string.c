#include "string.h"

void memset(void *buf, uint8_t val, uint32_t size){
    uint8_t *p = (uint8_t *)buf;
    for(uint32_t i = 0; i < size; i++){
        p[i] = val;
    }
}

void memcpy(void *dest, const void *src, uint32_t size){
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;
    for(uint32_t i = 0; i < size; i++){
        d[i] = s[i];
    }
}

int strcmp(const char *a, const char *b){
    while(*a && (*a == *b)){
        a++;
        b++;
    }
    return (unsigned char)*a - (unsigned char)*b; 
}

int memcmp(const void *a, const void *b, uint32_t n){
    const uint8_t *x = (const uint8_t *)a;
    const uint8_t *y = (const uint8_t *)b;
    for(uint32_t i = 0; i < n; i++){
        if(x[i] != y[i]){
            return x[i] - y[i];
        }
    }
    return 0;
}