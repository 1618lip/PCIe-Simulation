#ifndef TLP_H
#define TLP_H

#include <stdint.h>

typedef enum {
    TLP_MEM_READ,
    TLP_MEM_WRITE,
    TLP_COMPLETION
} tlp_type_t;

typedef struct {
    tlp_type_t type;
    uint64_t addr;
    uint32_t length;
    uint8_t payload[256];
} TLP;

void print_tlp(const TLP* pkt);

#endif