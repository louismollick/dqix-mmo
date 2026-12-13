#include "talk.h"
#include "dqix_ram.h"

int talking(void) {
    uint32_t win = mem_read32(MSG_WINDOW);
    return (win >> 22) == (0x02000000u >> 22) && mem_read32(win + 0x9a0u) != 0;
}
