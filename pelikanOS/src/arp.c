#include "arp.h"
#include "string.h"
#include "e1000.h"
#define REQUEST 1
#define REPLY 2

typedef struct{
    uint8_t ip[4];
    uint8_t mac[6];
    uint8_t valid;
}arp_entries;

static arp_entries arp_cache[12];
uint8_t static free_pos = 0; 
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
        memcpy(ip, arp_cache[index].ip, 4);
        memcpy(mac, arp_cache[index].mac, 6);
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

void arp_reply(const uint8_t *target_ip, const uint8_t *target_mac){
    uint8_t frame[42];          // 14 Ethernet + 28 ARP
    uint8_t my_mac[6];
    e1000_get_mac(my_mac);

    // ---- Ethernet header (bytes 0-13) ----
    memcpy(frame + 0, target_mac, 6);   // 0-5:   destination = the asker (unicast, not broadcast)
    memcpy(frame + 6, my_mac, 6);       // 6-11:  source = us
    frame[12] = 0x08;                   // 12-13: ethertype 0x0806 = ARP
    frame[13] = 0x06;

    // ---- ARP message (bytes 14-41) ----
    frame[14] = 0x00;                   // 14-15: hardware type 1 = Ethernet
    frame[15] = 0x01;
    frame[16] = 0x08;                   // 16-17: protocol type 0x0800 = IPv4
    frame[17] = 0x00;
    frame[18] = 6;                      // 18: MAC length
    frame[19] = 4;                      // 19: IP length
    frame[20] = 0x00;                   // 20-21: operation 2 = reply
    frame[21] = 0x02;

    memcpy(frame + 22, my_mac, 6);      // 22-27: sender MAC = us  (the answer)
    memcpy(frame + 28, my_ip, 4);       // 28-31: sender IP  = us
    memcpy(frame + 32, target_mac, 6);  // 32-37: target MAC = the asker
    memcpy(frame + 38, target_ip, 4);   // 38-41: target IP  = the asker

    e1000_send(frame, 42);              // card pads it to the 60-byte Ethernet minimum (TCTL.PSP)
}

void arp_request(uint8_t *ip){
    uint8_t frame[42];          // 14 Ethernet + 28 ARP
    uint8_t mac[6];
    e1000_get_mac(mac);

    // ---- Ethernet header (bytes 0-13) ----
    for(int i = 0; i < 6; i++){         // 0-5:   destination = broadcast FF:FF:FF:FF:FF:FF
        frame[i] = 0xFF;
    }
    memcpy(frame + 6, mac, 6);          // 6-11:  source = us
    frame[12] = 0x08;                   // 12-13: ethertype 0x0806 = ARP
    frame[13] = 0x06;

    // ---- ARP message (bytes 14-41) ----
    frame[14] = 0x00;                   // 14-15: hardware type 1 = Ethernet
    frame[15] = 0x01;
    frame[16] = 0x08;                   // 16-17: protocol type 0x0800 = IPv4
    frame[17] = 0x00;
    frame[18] = 6;                      // 18: MAC length
    frame[19] = 4;                      // 19: IP length
    frame[20] = 0x00;                   // 20-21: operation 1 = request
    frame[21] = 0x01;

    memcpy(frame + 22, mac, 6);         // 22-27: sender MAC = us
    memcpy(frame + 28, my_ip, 4);       // 28-31: sender IP  = us

    for(int i = 32; i < 38; i++){       // 32-37: target MAC = 00:00:00:00:00:00 (unknown, that's what we're asking)
        frame[i] = 0x00;
    }
    memcpy(frame + 38, ip, 4);          // 38-41: target IP  = the address we want resolved

    e1000_send(frame, 42);              // card pads it to the 60-byte Ethernet minimum (TCTL.PSP)
}

void arp_print_cache(){
    char buf[16];
    int i = 0;

    while(i < 12 && arp_cache[i].valid){  
        // IP: 4 bytes in decimal, separated by dots
        for(int b = 0; b < 4; b++){
            itoa(arp_cache[i].ip[b], buf);
            print(buf);
            if(b < 3) print(".");
        }

        print("  ");

        // MAC: 6 bytes in hex, separated by colons
        for(int b = 0; b < 6; b++){
            itoa_hex(buf, arp_cache[i].mac[b]);
            print(buf + 6);                    // last 2 hex digits = this byte
            if(b < 5) print(":");
        }

        print("\n");
        i++;
    }

    if(i == 0){
        print("arp cache empty\n");
    }
}