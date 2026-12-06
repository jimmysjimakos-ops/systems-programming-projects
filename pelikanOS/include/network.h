#ifndef NETWORK_H
#define NETWORK_H
#include <stdint.h>

void network_receive_thread();
void ethernet_handle(uint8_t *buf , uint16_t len);

#endif
