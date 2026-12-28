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

int parse_ip(const char *s, uint8_t *out){
    int part = 0;          // which of the 4 numbers we're on
    int value = 0;         // the number being built
    int digits = 0;        // digits seen in the current number

    for(int i = 0; ; i++){
        char c = s[i];
        if(c >= '0' && c <= '9'){
            value = value * 10 + (c - '0');
            digits++;
            if(value > 255 || digits > 3) return 0;   // too big for a byte
        }else if(c == '.' || c == '\0'){
            if(digits == 0 || part > 3) return 0;     // empty part ("10..2") or too many parts
            out[part] = (uint8_t)value;
            part++;
            value = 0;
            digits = 0;
            if(c == '\0') break;
        }else{
            return 0;                                 // anything else is invalid
        }
    }
    return part == 4;                                 // exactly 4 parts
}