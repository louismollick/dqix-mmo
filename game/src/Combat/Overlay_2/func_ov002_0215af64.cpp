#include <globaldefs.h>
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"

extern "C" void* GetPartyMemberColorPalettes_020a6084(void);
extern "C" void LoadToMainObjStandardPalette(int arg0, int arg1, unsigned int arg2);

// USA: LoadColorPreviewPalette_ov002_0215af64
extern "C" ARM void LoadColorPreviewPalette_ov002_0215af64(char* menu) {
    enum { Enum_ov002_0215af64_7168 = 0x1c00, Enum_ov002_0215af64_6 = 0x6, Enum_ov002_0215af64_3032 = 0xbd8 };
    short colorIndex = *(short*)(menu + Enum_ov002_0215af64_7168 + Enum_ov002_0215af64_6);
    void* paletteBuffer = *(void**)(menu + 0x1000 + Enum_ov002_0215af64_3032);
    unsigned char paletteIndex = (unsigned char)colorIndex;
    int palettes = (int)GetPartyMemberColorPalettes_020a6084();
    memcpy(paletteBuffer, (void*)(palettes + (paletteIndex << 5) + 0x1e), 2);
    CleanInvalidateCacheRange((const void*)(paletteBuffer), 2);
    LoadToMainObjStandardPalette((int)paletteBuffer, 0x11e, 2);
}
