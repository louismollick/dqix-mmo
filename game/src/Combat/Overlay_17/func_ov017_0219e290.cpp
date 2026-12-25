#include <globaldefs.h>

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



extern "C" int func_0205ec34(int arg0);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void SendFlagManagerChange_ov017_021d0924(int, int, unsigned short, int);
extern unsigned short data_ov017_021d6638[18];

// USA: SetDQLocationVisitedFlag_ov017_0219e290
extern "C" ARM void SetDQLocationVisitedFlag_ov017_0219e290(void* gameResources, unsigned short zoneId) {
    int flagManager = func_0205ec34((int)gameResources);
    int index = -1;
    for (unsigned int i = 0; i < 0x12; i++) {
        if (zoneId == data_ov017_021d6638[i]) index = i;
    }
    if (index < 0) return;
    SetFlag_0206df6c((void*)flagManager, (unsigned char*)flagManager + 0x8c, index + 0x200, 1);
    if (IsNotLocalWirelessGuest_0202c508(func_0202ae18()) == 0) return;
    SendFlagManagerChange_ov017_021d0924(1, 0, (unsigned short)index, 1);
}
