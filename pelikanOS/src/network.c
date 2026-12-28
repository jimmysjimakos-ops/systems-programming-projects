#include "network.h"
#include "e1000.h"
#include "string.h"

void network_receive_thread(){
    asm volatile("sti");
    static uint8_t frame_buf[2048];
    static uint16_t len;
    memset(frame_buf , 0 , 2048);
    while(1){
        len = e1000_receive(frame_buf);
        if(len && len >= 14){
            ethernet_handle(frame_buf , len);
            len = 0;
        }
    }
}



void ethernet_handle(uint8_t *buf , uint16_t len){
    uint16_t type = (buf[12] << 8) | buf[13];   // big-endian: byte 12 is the high byte
    if(type == 0x0806){
        arp_handle(buf + 14, len - 14);
    }else if(type == 0x0800){
        //ipv4_handle(buf + 14, len - 14);
    }

}