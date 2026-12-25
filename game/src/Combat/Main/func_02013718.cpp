#include <globaldefs.h>

extern "C" void ResetZone_020134e0(void* zone);

// USA: InitZone_02013718
extern "C" ARM void InitZone_02013718(char* zone, int allocator, int textureArena) {
    ResetZone_020134e0(zone);
    *(int*)(zone + 0x4c) = allocator;
    *(int*)(zone + 0x50) = textureArena;
    *(int*)(zone + 0x838) = 0;
    *(int*)(zone + 0x83c) = 0;
    *(short*)(zone + 0x474) = 0;
    *(int*)(zone + 0x82c) = 0;
}
