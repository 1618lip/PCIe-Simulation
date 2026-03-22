#include <stdio.h>
#include "tlp.h"

void print_tlp(const TLP* pkt) {
    printf("TLP type=%d addr=0x%lx len=%u\n",
           pkt->type, pkt->addr, pkt->length);
}