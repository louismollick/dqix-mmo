#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
enum { Enum_ov004_02169144_2948 = 0x964, Enum_ov004_02169144_384 = 0, Enum_ov004_02169144_388 = 4, Enum_ov004_02169144_392 = 8, Enum_ov004_02169144_108 = 0x8c, Enum_ov004_02169144_2402 = 0x790, Enum_ov004_02169144_256 = 0 };
#else
enum { Enum_ov004_02169144_2948 = 0xb84, Enum_ov004_02169144_384 = 0x180, Enum_ov004_02169144_388 = 0x184, Enum_ov004_02169144_392 = 0x188, Enum_ov004_02169144_108 = 0x6c, Enum_ov004_02169144_2402 = 0x962, Enum_ov004_02169144_256 = 0x100 };
#endif

extern "C" void* GetZone3D_02012fe4(void);
struct Struct_0201e828;
extern "C" void SetZoneClearColor_0201e828(Struct_0201e828*, unsigned short);
extern "C" void ResetBattleRecordsTask_ov017_021a967c(unsigned char* node, int protagonistObjectIndex);
extern "C" int GetMessageWindow_020421a0(void);
extern void* gPalsMenu_ov004_02171030;
struct Struct_ov004_02169144 {
#if defined(jpn)
 char unknown_0_[0xc];
#else
 char unknown1_0_[0x8c];
#endif
 unsigned short savedClearColor_8c_; };

// USA: ClosePalsMenu_ov004_02169144
extern "C" ARM int ClosePalsMenu_ov004_02169144(void) {
    GameState::GetInstance();
    void* gameResources = GetGameResources();
    unsigned char* battleRecordsTask = *(unsigned char**)((char*)gameResources + 0x3000 + Enum_ov004_02169144_2948);
    ClearFlags00((GameResources*)gameResources, -1);
    ClearFlags04((GameResources*)gameResources, -1);
    ClearFlags08((GameResources*)gameResources, -1);
    SetFlags00((GameResources*)gameResources, *(unsigned int*)((char*)gPalsMenu_ov004_02171030 + Enum_ov004_02169144_384));
    SetFlags04((GameResources*)gameResources, *(unsigned int*)((char*)gPalsMenu_ov004_02171030 + Enum_ov004_02169144_388));
    SetFlags08((GameResources*)gameResources, *(unsigned int*)((char*)gPalsMenu_ov004_02171030 + Enum_ov004_02169144_392));
    void* zone3D = GetZone3D_02012fe4();
    if (!zone3D) return 0;
    struct Struct_0201e828* zoneFeatures = (struct Struct_0201e828*)((char*)zone3D + Enum_ov004_02169144_108);
    if (!zoneFeatures) return 0;
    struct Struct_ov004_02169144* palsMenuFields = (struct Struct_ov004_02169144*)((char*)gPalsMenu_ov004_02171030 + Enum_ov004_02169144_256);
    SetZoneClearColor_0201e828(zoneFeatures, palsMenuFields->savedClearColor_8c_);
    ResetBattleRecordsTask_ov017_021a967c(battleRecordsTask, -1);
    int messageWindow = GetMessageWindow_020421a0();
    messageWindow += 0x1000;
    *(unsigned char*)(messageWindow + Enum_ov004_02169144_2402) = 0;
    return 0;
}
