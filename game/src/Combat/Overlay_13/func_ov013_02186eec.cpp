#include <globaldefs.h>
#include "Graphics/BGLayer.h"

struct Struct_0208df10;
extern "C" void ClearSkillEntryList_0208df10(struct Struct_0208df10* skillEntries);
struct StringList_020727d8;
extern "C" void ResetStringList_020727d8(struct StringList_020727d8* stringList);
struct BGLayer_02020cb8;
struct BGControlSave_02074af4;
extern "C" void SaveMainBGControl_02074af4(struct BGControlSave_02074af4* save);
struct BGControlSave_02074b64;
extern "C" void SaveSubBGControl_02074b64(struct BGControlSave_02074b64* save);

// USA: InitSkillEntriesPanel_ov013_02186eec
extern "C" ARM void InitSkillEntriesPanel_ov013_02186eec(void* panel, unsigned char isSubScreen) {
    unsigned char* panelBytes = (unsigned char*)panel;
    unsigned int displayControl;
#if defined(jpn)
    enum { Enum_ov013_02186eec_92 = 0x48, Enum_ov013_02186eec_96 = 0x4c, Enum_ov013_02186eec_100 = 0x50 };
#else
    enum { Enum_ov013_02186eec_92 = 0x5c, Enum_ov013_02186eec_96 = 0x60, Enum_ov013_02186eec_100 = 0x64 };
#endif

    *(int*)(panelBytes + 0x0) = 0;
    ClearSkillEntryList_0208df10((struct Struct_0208df10*)(panelBytes + 0xc));
    ResetStringList_020727d8((struct StringList_020727d8*)(panelBytes + 0x4));
    panelBytes[0x24] = 0;
    panelBytes[0x25] = 0;
    ((BGLayer*)((struct BGLayer_02020cb8*)(panelBytes + 0x28)))->Reset();
    *(int*)(panelBytes + Enum_ov013_02186eec_92) = -1;
    panelBytes[Enum_ov013_02186eec_100] = isSubScreen;
    panelBytes[Enum_ov013_02186eec_100 + 1] = 0;
    panelBytes[Enum_ov013_02186eec_100 + 2] = 0;
    *(signed char*)(panelBytes + Enum_ov013_02186eec_100 + 3) = -1;
    panelBytes[Enum_ov013_02186eec_100 + 4] = 0;
    panelBytes[Enum_ov013_02186eec_100 + 5] = 0;
#if !defined(jpn)
    *(int*)(panelBytes + 0x48) = 0;
    *(int*)(panelBytes + 0x4c) = 0;
    *(int*)(panelBytes + 0x50) = 0;
    *(int*)(panelBytes + 0x54) = 0;
    *(int*)(panelBytes + 0x58) = 0;
    *(signed char*)(panelBytes + 0x6a) = -1;
#endif

    if (panelBytes[Enum_ov013_02186eec_100] == 0) {
        SaveMainBGControl_02074af4((struct BGControlSave_02074af4*)(panelBytes + 0x14));
        displayControl = *(volatile unsigned int*)0x4000000;
    } else {
        SaveSubBGControl_02074b64((struct BGControlSave_02074b64*)(panelBytes + 0x14));
        displayControl = *(volatile unsigned int*)0x4001000;
    }
    *(int*)(panelBytes + Enum_ov013_02186eec_96) = (displayControl & 0x1f00) >> 8;
}
