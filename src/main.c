#include <stdio.h>
#include "device.h"

void cpu_write(device_t* dev, uint64_t addr, uint32_t val) {
    device_write(dev, addr, val);
}

int main() {
    device_t dev = {0};

    cpu_write(&dev, REG_CONTROL, 42);

    printf("Device control register: %u\n", dev.control);

    return 0;
}