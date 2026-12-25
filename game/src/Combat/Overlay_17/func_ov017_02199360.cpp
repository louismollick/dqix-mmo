#if defined(jpn)
enum { Enum_ov017_02199360_14008 = 0x34a8, Enum_ov017_02199360_14012 = 0x34ac, Enum_ov017_02199360_10100 = 0x27b4, Enum_ov017_02199360_10112 = 0x27c0, Enum_ov017_02199360_10120 = 0x27c8 };
#else
enum { Enum_ov017_02199360_14008 = 0x36b8, Enum_ov017_02199360_14012 = 0x36bc, Enum_ov017_02199360_10100 = 0x2774, Enum_ov017_02199360_10112 = 0x2780, Enum_ov017_02199360_10120 = 0x2788 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
struct Struct_0200ffc0;
extern "C" void* GetShip_0200ffc0(struct Struct_0200ffc0* gameState);
struct Vector3i;
extern "C" void InitZoneEntry_02070378(char* zoneEntry);
extern "C" void QueueShipPositionPacket_ov017_021d1a18(int shipZoneId, int shipFeatureId, int isShipAtSea, int arg3);

// USA: func_ov017_02199360
extern "C" ARM void func_ov017_02199360(void* arg0) {
    if (!*(unsigned char*)((char*)arg0 + Enum_ov017_02199360_14008)) return;

    GameState* var0 = GameState::GetInstance();
    void* var1 = func_0202ae18();
    void* var2 = GetZone3D_02012fe4();
    void* var3 = *(void**)((char*)arg0 + Enum_ov017_02199360_14012);
    void* var4 = GetZoneEntry_0200fd0c(var0);
    void* var5 = GetShip_0200ffc0((struct Struct_0200ffc0*)var0);

    if (IsNotLocalWirelessGuest_0202c508(var1)) {
        *(Vector3i*)((int*)((char*)var2 + Enum_ov017_02199360_10100)) = *(Vector3i const*)((int*)((char*)var3 + 0x40));
        *(int*)((char*)var2 + Enum_ov017_02199360_10112) = *(short*)((char*)var3 + 0x4c);
        InitZoneEntry_02070378((char*)var4);
        *(short*)((char*)var4 + 0x0) = 0x2710;
        ((char*)var4)[0x2] = 1;
        ((char*)var4)[0x7] = 1;
        *(Vector3i*)((int*)((char*)var4 + 0x10)) = *(Vector3i const*)((int*)((char*)var5 + 0x44));
        *(short*)((char*)var4 + 0x1c) = *(int*)((char*)var5 + 0x54);
        ((char*)var2)[Enum_ov017_02199360_10120] = 1;
        QueueShipPositionPacket_ov017_021d1a18(1, -1, 1, 0);
    } else {
        InitZoneEntry_02070378((char*)var4);
        *(short*)((char*)var4 + 0x0) = 0x170c;
        ((char*)var4)[0x2] = 1;
        ((char*)var4)[0x7] = 1;
        *(int*)((char*)var4 + 0x10) = -0x7000;
        *(int*)((char*)var4 + 0x14) = 0x2e1;
        *(int*)((char*)var4 + 0x18) = 0x5e66;
        *(short*)((char*)var4 + 0x1c) = 0x3244;
    }
}
