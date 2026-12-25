#include <globaldefs.h>

extern "C" void GetWardrobeCursorCategory_ov004_02153978(void* menu, short* categoryGroup, short* category, short* subcategory);
extern "C" void SetMenuTextLabelStringId_ov023_021f645c(void* menu, int id, unsigned short stringId, int colorIndex);
extern "C" void SetMenuNumberLabelValue_ov023_021f64a8(void* menu, int id, int value, int colorIndex);
extern "C" void MoveMenuObjectToEmptyTextLabel_ov004_021536e0(void* menu, int objectId, int labelId);

struct Struct_ov004_021546c0 { short category_0_; short subcategory_2_; unsigned char totalCount_4_; unsigned char collectedCount_5_; };
extern Struct_ov004_021546c0* gWardrobeCompletion_ov004_021707c0;
extern "C" void GetWardrobeCompletionCounts_ov004_021546c0(Struct_ov004_021546c0* categoryEntries, int category, int subcategory, unsigned char* totalCount, unsigned char* collectedCount);

// USA: func_ov004_02154748
extern "C" ARM int func_ov004_02154748(void* arg0) {
    short var0, var1, var2;
    GetWardrobeCursorCategory_ov004_02153978(arg0, &var0, &var1, &var2);
    unsigned short var3 = (unsigned short)(var1 - 1);
    unsigned short var4 = (unsigned short)(var3 + 0x25);
    SetMenuTextLabelStringId_ov023_021f645c(arg0, 0x27, 5, 0xf);
    SetMenuTextLabelStringId_ov023_021f645c(arg0, 0x28, var4, 0xf);

    unsigned char var5, var6;
    GetWardrobeCompletionCounts_ov004_021546c0(gWardrobeCompletion_ov004_021707c0, var1, -1, &var5, &var6);
    SetMenuNumberLabelValue_ov023_021f64a8(arg0, 0x38, var6, 0xf);
#if !defined(jpn)
    MoveMenuObjectToEmptyTextLabel_ov004_021536e0(arg0, 0x38, 0x19);
#endif
    return 0;
}
