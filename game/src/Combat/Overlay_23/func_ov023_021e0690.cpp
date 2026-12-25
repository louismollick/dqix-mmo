#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Resource/StringList.h"

struct Struct_020534ac;
struct Struct_0201099c_3;
extern "C" void func_020df83c(void* arg0);
struct StringTable_0201099c_14;

extern "C" {
    void DrawItemInfoPanelStats_ov023_021ddf5c(void* panel);
    void DrawItemInfoPanelVocations_ov023_021df218(void* panel);
    void DrawItemInfoPanelDescriptionAndPrices_ov023_021df558(void* panel);
}

struct Struct_ov023_021ff9e0_14 {
    unsigned char unknown_0_[0x14];
    struct Struct_0201099c_3* pStringList_14_;
};
extern struct Struct_ov023_021ff9e0_14 data_ov023_021ff9e0;

struct Struct_ov023_021e0690 {
    unsigned int category_0_0_ : 4;
};

#if defined(jpn)
extern char data_ov023_021fcf09[];
#endif
// USA: LoadItemInfoPanelDescription_ov023_021e0690
extern "C" ARM int LoadItemInfoPanelDescription_ov023_021e0690(void* panel) {
#if defined(jpn)
 enum {Enum_ov023_021e0690_1908=0x6f0, Enum_ov023_021e0690_1584=0x62c, Enum_ov023_021e0690_256=0x80, Enum_ov023_021e0690_1856=0x6bc, Enum_ov023_021e0690_1904=0x6ec};
#else
 enum {Enum_ov023_021e0690_1908=0x774, Enum_ov023_021e0690_1584=0x630, Enum_ov023_021e0690_256=0x100, Enum_ov023_021e0690_1856=0x740, Enum_ov023_021e0690_1904=0x770};
#endif
#if defined(jpn)
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    char* panelBytes = (char*)panel;
#else
    char* panelBytes = (char*)panel;
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
#endif

    unsigned short flags = *(unsigned short*)(panelBytes + Enum_ov023_021e0690_1908);
    if ((flags & 0x1000) || ((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(*(int*)(panelBytes + Enum_ov023_021e0690_1856)))) {
        memset(panelBytes + Enum_ov023_021e0690_1584, 0, Enum_ov023_021e0690_256);
        flags = *(unsigned short*)(panelBytes + Enum_ov023_021e0690_1908);
        if (flags & 0x1000) {
#if defined(jpn)
            strcpy(panelBytes + Enum_ov023_021e0690_1584, data_ov023_021fcf09);
#else
            char* notMadeYetText = (char*)((int)((StringList*)(data_ov023_021ff9e0.pStringList_14_))->GetString(0x29));
            strcpy(panelBytes + Enum_ov023_021e0690_1584, notMadeYetText);
#endif

        } else {
            int descriptionFile, descriptionFileSize;
            ((BackgroundLoader*)((struct Struct_020534ac*)backgroundLoader))->GetLoadedFileByID((int)(*(int*)(panelBytes + Enum_ov023_021e0690_1856)), (void**)(&descriptionFile), (unsigned int*)(&descriptionFileSize));
#if defined(jpn)
            {
#else
            if (descriptionFile != 0 && descriptionFileSize != 0) {
#endif

                int itemId = *(short*)(panelBytes + Enum_ov023_021e0690_1904);
                GetStringFromNAT((char*)(panelBytes + Enum_ov023_021e0690_1584), (void*)((void*)descriptionFile), (unsigned int)descriptionFileSize, itemId);
            }
            ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)(panelBytes + Enum_ov023_021e0690_1856)));
            *(int*)(panelBytes + Enum_ov023_021e0690_1856) = -1;
        }

        func_020df83c(panelBytes + 0x6c);
        ((StringList*)((struct StringTable_0201099c_14*)(panelBytes + 0x8c)))->Destroy();
        func_020df83c(panelBytes + 0x7c);
        ((StringList*)((struct StringTable_0201099c_14*)(panelBytes + 0xa4)))->Destroy();

        void* itemData = *(void**)(panelBytes + 0x4c);
        if (itemData == NULL) {
            return -1;
        }

        struct Struct_ov023_021e0690* categoryBits = (struct Struct_ov023_021e0690*)((char*)itemData + 8);
        int isEquipment = (categoryBits->category_0_0_ <= 7) ? 1 : 0;
        if (isEquipment) {
            DrawItemInfoPanelStats_ov023_021ddf5c(panelBytes);
            DrawItemInfoPanelVocations_ov023_021df218(panelBytes);
            DrawItemInfoPanelDescriptionAndPrices_ov023_021df558(panelBytes);
            return -1;
        }

        DrawItemInfoPanelDescriptionAndPrices_ov023_021df558(panelBytes);
        flags = *(unsigned short*)(panelBytes + Enum_ov023_021e0690_1908);
        return (flags & 0x400) ? -1 : 9;
    }

    return (*(int*)(panelBytes + Enum_ov023_021e0690_1856) != -1) ? 7 : -1;
}
