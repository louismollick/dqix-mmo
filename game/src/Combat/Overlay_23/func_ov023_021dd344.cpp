#include <globaldefs.h>

extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" int func_ov023_021ddc34(void* arg0, short arg1, short arg2, short arg3, short arg4);
#if defined(jpn)
#define func_ov023_021dcedc func_ov023_021dd7e0
#endif
extern "C" void func_ov023_021dcedc(void* arg0, void* arg1);
extern "C" int LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(void* textWindow, int characterDataOffset, unsigned short paletteIndex, int isMainBG1);
extern int data_ov023_021ff9e0[];

struct Struct_ov023_021dd344 {
    #if defined(jpn)
    char unknown_0_[0x717];
#else
    char unknown1_0_[0x79b];
#endif
    unsigned char unknown_79b_0_ : 1;
    unsigned char isShown_79b_1_ : 1;
};

#if defined(jpn)
#define TEXT_POSITION 0x6d8
#define TEXT_SAVED_POSITION 0x6dc
#define TEXT_LAST_LENGTH 0x6e0
#else
#define TEXT_POSITION 0x75c
#define TEXT_SAVED_POSITION 0x760
#define TEXT_LAST_LENGTH 0x764
#endif

// USA: DrawItemInfoPanelIngredients_ov023_021dd344
extern "C" ARM void DrawItemInfoPanelIngredients_ov023_021dd344(struct Struct_ov023_021dd344* panel) {
    if (!panel->isShown_79b_1_) return;

    char textWindow[0xe0];
    InitTextWindow_0204c684(textWindow);

    if (!func_ov023_021ddc34(textWindow, 3, 0x10, 0x1a, 6)) return;

    func_ov023_021dcedc(panel, textWindow);

    if (*(int*)((char*)panel + TEXT_SAVED_POSITION) != 0) {
        LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(textWindow, *(int*)((char*)panel + TEXT_SAVED_POSITION), (unsigned short)data_ov023_021ff9e0[3], 1);
    } else {
        int characterDataSize = LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(textWindow, *(int*)((char*)panel + TEXT_POSITION), (unsigned short)data_ov023_021ff9e0[3], 1);
        *(int*)((char*)panel + TEXT_SAVED_POSITION) = *(int*)((char*)panel + TEXT_POSITION);
        *(int*)((char*)panel + TEXT_LAST_LENGTH) = characterDataSize;
        *(int*)((char*)panel + TEXT_POSITION) = *(int*)((char*)panel + TEXT_POSITION) + characterDataSize;
    }
}
