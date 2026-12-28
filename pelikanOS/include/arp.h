#ifndef ARP_H
#define ARP_H
#include <stdint.h>
#include "vga.h"
#include "itoa.h"

void arp_handle(uint8_t *payload , uint16_t len);
void arp_reply(const uint8_t *target_ip, const uint8_t *target_mac);
void arp_request(uint8_t *ip);
void arp_print_cache();

#endif