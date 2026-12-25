#include <globaldefs.h>

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void* func_0205ec34(void);
extern "C" int GetFieldIndex_02012f68(int zoneId);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" int func_0201b588(int arg0);
extern "C" int FindZoneFieldIndex_02012f24(int zoneId);
extern "C" int _s32_div_f(int arg0, int arg1);

#if defined(jpn)
enum { Enum_0201ba68_10272 = 0x2860 };
#else
enum { Enum_0201ba68_10272 = 0x2820 };
#endif

// USA: MarkZoneVisited_0201ba68
extern "C" ARM void MarkZoneVisited_0201ba68(void* zone) {
    unsigned char* zoneBytes = (unsigned char*)zone;
    if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0 || zoneBytes[Enum_0201ba68_10272] != 0) return;

    void* flagManager = func_0205ec34();
    if (*(unsigned short*)zoneBytes >= 20000 && *(unsigned short*)zoneBytes <= 0x752f) {
        int fieldIndex = GetFieldIndex_02012f68(*(unsigned short*)zoneBytes);
        if (fieldIndex < 0) return;
        SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, fieldIndex + 0x5a + 0xa00, 1);
        return;
    }
    if (*(unsigned short*)zoneBytes >= 100 && *(unsigned short*)zoneBytes <= 0x270f) {
        int areaIndex = _s32_div_f(*(unsigned short*)zoneBytes, 100);
        if (areaIndex >= 100) return;
        SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, areaIndex + 0x96 + 0xa00, 1);
        return;
    }
    if (func_0201b588(*(unsigned short*)zoneBytes)) {
        SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, 0x79d, 1);
        return;
    }
    int currentFieldIndex = FindZoneFieldIndex_02012f24(*(unsigned short*)zoneBytes);
    if (currentFieldIndex < 0) return;
    SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, currentFieldIndex + 0x5a + 0xa00, 1);
}
