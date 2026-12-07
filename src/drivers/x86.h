#ifndef X86_H
#define X86_H
#include "types.h"
#include <stdint.h>
static inline uchar inb(ushort port) {
    uchar data;
    __asm__ volatile("inb %1, %0" : "=a"(data) : "d"(port));
    return data;
}
static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
}
#endif
