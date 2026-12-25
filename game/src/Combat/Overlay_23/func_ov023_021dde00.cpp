#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" int func_ov023_021ddc34(void* arg0, short arg1, short arg2, short arg3, short arg4);
extern "C" int LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(void* textWindow, int characterDataOffset, unsigned short paletteIndex, int isMainBG1);
extern int data_ov023_021ff9e0[];
extern "C" void __clear(void* arg0, int arg1);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" int func_02046608(int arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" int func_020420e8(void* arg0, int arg1);
extern "C" int func_0204f41c(void* arg0, int arg1, int arg2, void* arg3, int arg4, int arg5, void* arg6, void* arg7, int arg8);
extern "C" void DrawItemInfoPanelIngredients_ov023_021dd344(void* panel);

#if defined(jpn)
extern "C" void func_02041f50(const char*, char*);
extern "C" int func_020d2ff0(const char*);
extern "C" int func_02050678(void*, int, int, const char*, int, int, void*, void*);
#define LOG_OFFSET 0x6d8
#define FLAGS_OFFSET 0x6f0
#define DATA_FLAG 5
#else
#define LOG_OFFSET 0x75c
#define FLAGS_OFFSET 0x774
#define DATA_FLAG 1
#endif

// USA: DrawItemInfoPanelItemName_ov023_021dde00
extern "C" ARM void DrawItemInfoPanelItemName_ov023_021dde00(void* panel) {
    char* panelBytes = (char*)panel;
    void* itemData = *(void**)(panelBytes + 0x50);
    if (itemData) {
        char textWindow[0xe0];
        InitTextWindow_0204c684(textWindow);
        #if defined(jpn)
        if (func_ov023_021ddc34(textWindow, 5, 1, 0xe, 2)) {
#else
        if (func_ov023_021ddc34(textWindow, 4, 1, 0xf, 2)) {
#endif
            itemData = *(void**)(panelBytes + 0x50);
            if (data_ov023_021ff9e0[DATA_FLAG] && itemData) {
#if defined(jpn)
                char plainName[0x40];
                __clear(plainName, 0x40);
                func_02041f50(*(const char**)((char*)itemData + 4), plainName);
                short nameLength = func_020d2ff0(plainName);
                short characterCount = nameLength >> 1;
                short nameWidth = characterCount * 10;
                int textX = ((0x70 - nameWidth) << 15) >> 16;
                short textHeight, textWidth;
                func_02050678(textWindow, textX, 3, *(const char**)((char*)itemData + 4), 0xa, 0xf, &textWidth, &textHeight);
#else
                int messageWindow = GetMessageWindow_020421a0();
                char formattedName[0x80];
                char capitalizedName[0x80];
                __clear(capitalizedName, 0x80);
                __clear(formattedName, 0x80);
                CopyCapitalizedText_0206819c(*(const char**)((char*)itemData + 4), capitalizedName, 0);
                func_02046608(messageWindow, 0xa, capitalizedName, formattedName, 0x100, 0, 0);
                int nameWidth = func_020420e8(formattedName, 0);
                int textX = ((0x70 - (short)nameWidth) << 15) >> 16;
                short textHeight, textWidth;
                func_0204f41c(textWindow, textX, 3, formattedName, 0xa, 0xf, &textWidth, &textHeight, 0);
#endif
            }
            *(int*)(panelBytes + LOG_OFFSET) = *(int*)(panelBytes + LOG_OFFSET) + LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(textWindow, *(int*)(panelBytes + LOG_OFFSET), (unsigned short)data_ov023_021ff9e0[3], 0);
        }
    }
    if (*(unsigned short*)(panelBytes + FLAGS_OFFSET) & 0x800) {
        DrawItemInfoPanelIngredients_ov023_021dd344(panelBytes);
    }
}
