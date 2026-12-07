#ifndef SPEAKER_H
#define SPEAKER_H

#include <stdint.h>

static void delay_loops(uint32_t count) {
    for (volatile uint32_t i = 0; i < count; i++) {
    }
}

static void speaker_on(uint32_t frequency) {
    if (frequency == 0) return;
    uint32_t divisor = 1193180 / frequency;

    outb(0x43, 0xB6);
    outb(0x42, (uint8_t)(divisor & 0xFF));
    outb(0x42, (uint8_t)((divisor >> 8) & 0xFF));

    uint8_t tmp = inb(0x61);
    if (tmp != (tmp | 3)) {
        outb(0x61, tmp | 3);
    }
} 

static void speaker_off(void) {
    uint8_t tmp = inb(0x61) & 0xFC;
    outb(0x61, tmp);
}

static void beep(void) {
    speaker_on(1000);
    delay_loops(15000000);
    speaker_off();
}

static void play_note(uint32_t freq, uint32_t duration) {
    speaker_on(freq);
    delay_loops(duration);
    speaker_off();
    delay_loops(duration / 8);
}

static void anix_startup_sound(void) {
    uint32_t short_beat  = 12000000;
    uint32_t medium_beat = 18000000;
    uint32_t long_finale = 48000000;

    play_note(250, short_beat);
    play_note(295, short_beat);
    play_note(330, medium_beat);
    play_note(392, medium_beat);
    play_note(500, long_finale);
}
static void anix_error_sound(void) {
    uint32_t fast = 8000000;
    play_note(659, fast);
    play_note(523, fast * 1.4);
}


#endif
