#include "device.h"

uint32_t device_read(device_t* dev, uint64_t addr) {
    if (addr == REG_CONTROL) {
        return dev->control;
    } else if (addr == REG_STATUS) {
        return dev->status;
    }
    // For memory access, could add more logic here
    return 0;
}

void device_write(device_t* dev, uint64_t addr, uint32_t val) {
    if (addr == REG_CONTROL) {
        dev->control = val;
    } else if (addr == REG_STATUS) {
        dev->status = val;
    }
    // For memory access, could add more logic here
}