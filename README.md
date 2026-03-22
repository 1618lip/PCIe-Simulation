# PCIe Simulation: CPU–Device Communication System in C

## Motivation

Modern systems rely on high-speed interconnects such as PCIe to communicate with devices like GPUs, NICs, and SSDs. These systems are built around:

* packet-based communication (Transaction Layer Packets)
* memory-mapped device interfaces (MMIO)
* asynchronous data movement (DMA)

Most C programming focuses on isolated concepts (arrays, pointers), but not how real systems use C to control hardware.

This project models a PCIe-like system to bridge that gap.

You will build a system where a CPU interacts with a device through:

* structured packets
* memory-mapped registers
* queue-based DMA

---

## System Overview

The system consists of three components:

### CPU (Host)

* Issues read/write requests
* Submits DMA operations

### PCIe Bus

* Routes packets
* Simulates transport

### Device

* Exposes registers (MMIO)
* Executes commands
* Performs DMA

---

## Project Structure

```
pcie_sim/
├── src/
│   ├── main.c
│   ├── tlp.c
│   ├── device.c
│   ├── bus.c
│   ├── host.c
│   ├── dma.c
├── include/
│   ├── tlp.h
│   ├── device.h
│   ├── bus.h
│   ├── dma.h
├── Makefile
├── README.md
```

---

## Build Instructions

```
make
./pcie_sim
```

---

# Core Abstractions

## Transaction Layer Packet (TLP)

```c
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
```

---

## Device MMIO Model

```c
#define REG_CONTROL 0x00
#define REG_STATUS  0x04

typedef struct {
    uint32_t control;
    uint32_t status;
    uint8_t memory[1024];
} device_t;
```

---

# Where to Begin (Concrete Starting Code)

## main.c

```c
#include <stdio.h>
#include "device.h"

void cpu_write(device_t* dev, uint64_t addr, uint32_t val);

int main() {
    device_t dev = {0};

    cpu_write(&dev, REG_CONTROL, 42);

    printf("Device control register: %u\n", dev.control);

    return 0;
}
```

---

## tlp.h

```c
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
```

---

## tlp.c

```c
#include <stdio.h>
#include "tlp.h"

void print_tlp(const TLP* pkt) {
    printf("TLP type=%d addr=0x%lx len=%u\n",
           pkt->type, pkt->addr, pkt->length);
}
```

---

## device.h

```c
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
```

---

## device.c

```c
#include "device.h"

uint32_t device_read(device_t* dev, uint64_t addr) {
    if (addr == REG_CONTROL) return dev->control;
    if (addr == REG_STATUS) return dev->status;
    return 0;
}

void device_write(device_t* dev, uint64_t addr, uint32_t val) {
    if (addr == REG_CONTROL) dev->control = val;
    if (addr == REG_STATUS) dev->status = val;
}
```

---

## bus.h

```c
#ifndef BUS_H
#define BUS_H

#include "tlp.h"
#include "device.h"

void bus_send(device_t* dev, TLP* pkt);

#endif
```

---

## bus.c

```c
#include <string.h>
#include "bus.h"

void bus_send(device_t* dev, TLP* pkt) {
    if (pkt->type == TLP_MEM_WRITE) {
        uint32_t val;
        memcpy(&val, pkt->payload, sizeof(uint32_t));
        device_write(dev, pkt->addr, val);
    }
}
```

---

## host.c

```c
#include <string.h>
#include "bus.h"

void cpu_write(device_t* dev, uint64_t addr, uint32_t val) {
    TLP pkt = {0};
    pkt.type = TLP_MEM_WRITE;
    pkt.addr = addr;
    pkt.length = sizeof(uint32_t);
    memcpy(pkt.payload, &val, sizeof(uint32_t));

    bus_send(dev, &pkt);
}
```

---

## Makefile

```
CC=gcc
CFLAGS=-std=c17 -Wall -Wextra -g

SRC=src/main.c src/tlp.c src/device.c src/bus.c src/host.c

all:
	$(CC) $(CFLAGS) $(SRC) -o pcie_sim

clean:
	rm -f pcie_sim
```

---

# Implementation Plan (Milestones)

---

## Milestone 1 — TLP + Structure

### What to Do

* Set up project
* Implement `TLP`
* Add `print_tlp`

### Why

PCIe is packet-based. Everything depends on TLP.

### Outcome

You can construct and inspect packets.

---

## Milestone 2 — Device + MMIO

### What to Do

* Implement device registers
* Implement `device_read` / `device_write`

### Why

Devices are controlled through memory, not function calls.

### Outcome

Writing to an address changes device state.

---

## Milestone 3 — Bus Routing

### What to Do

* Implement `bus_send`
* Route TLPs to device

### Why

CPU does not directly call device functions.

### Outcome

Packet flow works:

```
CPU → BUS → DEVICE
```

---

## Milestone 4 — Host Abstraction

### What to Do

* Implement `cpu_write`

### Why

Separates CPU logic from system internals.

### Outcome

Clean interface for issuing commands.

---

## Milestone 5 — Read + Completion

### What to Do

* Add read requests
* Add completion packets

### Why

PCIe is bidirectional.

### Outcome

Round-trip communication works.

---

## Milestone 6 — DMA Engine

### What to Do

```c
typedef struct {
    void* src;
    void* dst;
    size_t len;
} dma_desc;
```

* Implement queue
* Process memory copies

### Why

DMA enables high-performance systems.

### Outcome

Device copies memory correctly.

---

## Milestone 7 — Async Processing

### What to Do

* Delay DMA execution
* Add processing loop

### Why

Real systems are asynchronous.

### Outcome

Simulation behaves like real hardware.

---

# Simulation Loop

```c
while (running) {
    process_cpu_requests();
    route_bus();
    process_device();
    handle_completions();
}
```

---

# Testing

* Verify MMIO behavior
* Trace TLP flow
* Validate DMA memory correctness

---

# Common Mistakes

* bypassing TLP and calling device directly
* incorrect pointer usage
* forgetting payload alignment
* mixing responsibilities across modules

---

# Final Outcome

You will have built a system that models:

* packet-based hardware communication
* memory-mapped control
* asynchronous data transfer

This directly maps to real systems used in:

* OS kernels
* embedded systems
* hardware drivers
* high-performance computing