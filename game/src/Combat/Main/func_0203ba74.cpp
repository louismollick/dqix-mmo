#include <globaldefs.h>

extern "C" void LoadToSubBG0ScreenData(int data, int offset, unsigned int length);
extern "C" void LoadToSubBG1ScreenData(int data, int offset, unsigned int length);

extern char gSubBG1ScreenBuffer_02105fd8[] __attribute__((aligned(4)));
extern char gSubBG0ScreenBuffer_021065d8[];

// USA: UploadBGScreenBuffers_0203ba74
extern "C" ARM void UploadBGScreenBuffers_0203ba74(void* bgVRAMManager) {
    char* bgVRAMManagerBytes = (char*)bgVRAMManager;
    for (int screen = 0; screen < 2; screen++) {
        for (int bg = 0; bg < 4; bg++) {
            unsigned char offset = 0;
            offset = offset + 0;
            int* isUploadPending = (int*)(bgVRAMManagerBytes + (bg + screen * 4) * 4 + 0x40);
            if (*isUploadPending != 0) {
                *isUploadPending = offset;
                if (screen == 1) {
                    switch (bg) {
                    case 0: LoadToSubBG0ScreenData((int)gSubBG0ScreenBuffer_021065d8, offset, 0x1000); break;
                    case 1: LoadToSubBG1ScreenData((int)gSubBG1ScreenBuffer_02105fd8, offset, 0x600); break;
                    }
                }
            }
        }
    }
}
