#ifndef DEVICE_H
#define DEVICE_H

#include <stdint.h>

#define REG_CONTROL 0x00
#define REG_STATUS  0x04

typedef struct {
    uint32_t control;
    uint32_t status;
    uint8_t memory[1024];
} device_t;

uint32_t device_read(device_t* dev, uint64_t addr);
void device_write(device_t* dev, uint64_t addr, uint32_t val);

#endif