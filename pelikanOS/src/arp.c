#include "arp.h"
#include "string.h"
#define REQUEST 1
#define REPLY 2

typedef struct{
    uint8_t ip[4];
    uint8_t mac[6];
    uint8_t valid;
}arp_entries;

static arp_entries arp_cache[12];
uint8_t free_pos = 0; 
static const uint8_t my_ip[4] = {10, 0, 2, 15};
static const uint8_t arp_hdr_eth_ipv4[6] = {0x00, 0x01, 0x08, 0x00, 6, 4};


static int cache_lookup(uint8_t *ip){
    for(int i = 0; i < 12; i++){
        if(memcmp(ip, arp_cache[i].ip, 4) == 0){
            return i;
        }
    }
    return -1;
}

static void cache_update(uint8_t *ip , uint8_t *mac){
    int index = cache_lookup(ip);
    if(index != -1 && arp_cache[index].valid){
        memcmp(ip, arp_cache[index].ip, 4);
        memcmp(mac, arp_cache[index].mac, 6);
        return;
    }else{
        while(1){
            if(free_pos <=11){
                memcpy(arp_cache[free_pos].ip, ip, 4);
                memcpy(arp_cache[free_pos].mac, mac, 6);
                arp_cache[free_pos].valid = 1;
                free_pos++;
                return;
            }else{
                free_pos = free_pos % 12;
            }
        }
    }
}

void arp_handle(uint8_t *p , uint16_t len){
    if(len < 28 || memcmp(p, arp_hdr_eth_ipv4, 6) != 0){
        return;   // not Ethernet/IPv4 ARP, drop
    }
    uint8_t *sender_ip = p + 14;
    uint8_t *sender_mac = p + 8;
    uint8_t *target_ip = p + 24;

    cache_update(sender_ip , sender_mac);
    
    uint8_t type = (p[6] << 8) | p[7];
    if(type == REQUEST){
        if(memcmp(target_ip, my_ip, 4) == 0){
            arp_reply(sender_ip , sender_mac);
        }
    }
}
