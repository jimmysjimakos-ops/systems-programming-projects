#ifndef STRING_H
#define STRING_H

#include <stdint.h>

void memset(void *buf, uint8_t val, uint32_t size);
void memcpy(void *dest, const void *src, uint32_t size);
int memcmp(const void *a, const void *b, uint32_t n);
int strcmp(const char *a , const char *b);
int parse_ip(const char *s, uint8_t *out);

#endif