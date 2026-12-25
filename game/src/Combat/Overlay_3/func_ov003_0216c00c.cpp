extern unsigned char g_fileScratchSpace[0x30000];
#include <globaldefs.h>
#include "Combat/Main/BattleList.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Grotto/Main/TreasureMapMetadata.h"
#include "Filesystem/FileIO.h"
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Graphics/TextureArena.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif
struct Struct_01ff91ac_31;
struct Struct_0203d028_2 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_0203d028_3* unknown_8_[0xe9];
};
struct Struct_0203d028_3 {
    unsigned short unknown_0_;
    char unknown_2_[0x132];
    struct BaseCombatStats* unknown_134_;
    struct ModifiableCombatStats* unknown_138_;
};

extern "C" int GetMessageWindow_020421a0();
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae18();
extern "C" void* func_020d6c00(void);
#if defined(jpn)
extern "C" void func_ov003_0216d8d4(char* arg0, int arg1);
#else
extern "C" void func_ov003_0216d8d4(char* arg0, int arg1, int arg2, int arg3, int arg4);
#endif
extern "C" int GetMessageChoice_020457e0(char* window);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" void StopCanvassingWireless_ov003_02170d38(char*);
class Struct_ov003_0216c00c;
extern "C" int func_ov003_021714a0(Struct_ov003_0216c00c* arg0);
extern "C" void func_ov003_02173c40(char* arg0);
extern "C" void func_ov003_021726f8(char* arg0, SafeAllocator* arg1);
extern "C" void VectorizedMemset(void*, int, int);
extern "C" void VectorizedInvertedMemcpy(void* arg0, void* arg1, int arg2);
extern "C" int UpdateSaveProgress_020aad1c(int progress, int scratchBuffer, int saveOptions, int isQuickSave);

extern "C" void StartTagMode_ov003_02170d88(void* tagMode);
extern "C" int func_ov003_021727c8(char* arg0);
extern "C" void CloseCanvassingScreen_ov003_02173d40(char* canvassingScreen);

extern "C" void GetCanvassMapAndChoosingFlag_020119f8(char*, void*);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void ClearCanvassMap_02011a40(char*);
extern "C" void* func_02053c6c(unsigned char*);
struct GameState;
extern "C" int GetTreasureMapCount_02011804(GameState*);
extern "C" void SetCanvassChoosingFlag_020119d8(void*);
extern "C" void func_ov017_021a9ff0(int arg0);
extern "C" void QueueProfileSettingsTask_ov017_021c1798(GameResources* gameResources, unsigned char isOpenedFromField);
int IsBrightnessTransitionActive(void* word);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
void SetMainBrightness(void* obj, int a, int b);
void SetSubBrightness(void* obj, int a, int b);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
struct SaveProgress_020a9ea4;
extern "C" void ResetSaveProgress_020a9ea4(SaveProgress_020a9ea4*);
extern "C" void SetMusicVolume_0209c2e0(void* manager, int volume, int fadeDuration);
struct Struct_0209c3b4_2;
extern "C" void PlayMusic_0209c3b4(struct Struct_0209c3b4_2* manager, int musicIndex);
struct Struct_02059cfc_2;
struct Struct_02059cfc_3;
extern "C" void SetObject3DPositionFromVector_02059f38(Struct_02059cfc_2*, Struct_02059cfc_3*);
struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
struct TextureVRAMArea_0203d028;
extern "C" int func_ov017_021b1fa8(void* arg0);
extern "C" int func_ov017_021b1fb0(void* arg0);
extern "C" void* func_ov017_021b1fb8(void* arg0);
extern "C" int GetBattleRecords_020ac4c0(void* records);
struct Struct_020a03f8;
extern "C" void AddCanvassedGuestCount_020a03f8(Struct_020a03f8*, unsigned int);
extern "C" void SetBattleRecords_020ac494(void* records);
extern "C" void GetTreasureMaps_020ac760(void* treasureMaps);
extern "C" void SetTreasureMaps_020ac734(void* treasureMaps);
struct Struct_02011818;
extern "C" void SetTreasureMapRequest_02011818(void*, Struct_02011818*);
extern "C" void func_02011ab8(char*);
extern "C" void SetTreasureMapRequestName_02011a74(char*, unsigned int, char const*);

extern int gMusicManager_02109bf4;
extern AllocatorUnion gMainHeap_02114e20;
extern char gLegacyBossGiftModelPath_ov003_021801e0[];
extern char gLegacyBossGiftAnimationName_ov003_021801f8[];
extern char gLevelTextFormat_ov003_021801fc[];
extern char gLegacyBossMapNameFormat_ov003_02180201[];

struct Struct_ov003_0216c00c_2 { char unknown_0_[0x414]; unsigned char gender_414_0_:1; };
struct Struct_01ff91ac_32 { char unknown_0_[0x44]; };
struct Struct_ov003_0216c00c_3 { char unknown_0_[0x950]; int vocation_950_; };
struct Struct_ov003_0216c00c_4 { char unknown_0_[0x150]; struct Struct_ov003_0216c00c_3* pPartyMemberData_150_; };
struct Struct_ov003_0215d4fc { char unknown_0_[0x44]; struct Struct_01ff91ac_32 unknown_44_[2]; };
static inline struct Struct_ov003_0216c00c_2* inline_ov003_0216c00c(struct Struct_ov003_0215d4fc* arg0, int arg1) {
    return (struct Struct_ov003_0216c00c_2*)&arg0->unknown_44_[arg1];
}
struct Struct_ov003_0216c00c_5 { unsigned int unknown_0_0_:21, speechStyle_2_5_:4, gender_3_1_:1, isProfileSet_3_2_:1; int unknown_4_0_:19, titleId_6_3_:11; };
struct Struct_ov003_0216c00c_6 { char unknown_0_[0x5400]; struct Struct_ov003_0216c00c_5 profile_5400_; };
struct Struct_ov003_0216c00c_7 { char unknown_0_[0x29c]; struct Struct_ov003_0216c00c_6 unknown_29c_; };
static inline struct Struct_ov003_0216c00c_6* inline_ov003_0216c00c_2(void* arg0) { return &((struct Struct_ov003_0216c00c_7*)arg0)->unknown_29c_; }
struct Struct_ov003_0216c00c_8 { char unknown_0_[0xd]; unsigned char baseMusicIndex_d_0_:7; };
struct Struct_ov003_0216c00c_9 { char unknown_0_[10]; };
struct Struct_ov009_0218aa28 { int unknown_0_, unknown_4_, unknown_8_; ~Struct_ov009_0218aa28() {} };
struct Struct_ov003_0216c00c_10 { char unknown_0_[0xa64]; struct TreasureMapMetadata canvassMap_a64_; };
#define META(o) (&((struct Struct_ov003_0216c00c_10*)(o))->canvassMap_a64_)
static inline int inline_ov003_0216c00c_3(char* arg0) {
    return *(unsigned char*)(arg0 + 0x1000 + 8) == 5;
}

struct Struct_ov003_0216c00c_11 { char unknown_0_[0x1b34]; int unknown_1b34_; char unknown_1b38_[0x1b60 - 0x1b38]; unsigned char canCanvass_1b60_; };
struct Struct_01ff91ac_33 { char unknown_0_[0x840]; struct Struct_ov003_0216c00c_11 unknown_840_; };
static inline struct Struct_ov003_0216c00c_11* inline_ov003_0216c00c_4(void* arg0) { return &((struct Struct_01ff91ac_33*)arg0)->unknown_840_; }
static inline int inline_ov003_0216c00c_5(struct Struct_ov003_0216c00c_11* arg0) { return arg0->unknown_1b34_; }
static inline void inline_ov003_0216c00c_6(struct Struct_ov003_0216c00c_11* arg0, int arg1) { arg0->unknown_1b34_ = arg1; }
static inline unsigned char inline_ov003_0216c00c_7(struct Struct_ov003_0216c00c_11* arg0) { return arg0->canCanvass_1b60_; }
static inline void inline_ov003_0216c00c_8(struct Struct_ov003_0216c00c_11* arg0, unsigned char arg1) { arg0->canCanvass_1b60_ = arg1; }
#if defined(jpn)
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
struct Struct_0201099c_3;
extern char gLegacyBossGiftModelPath_ov003_jpn_0217e99c[];
extern char gLegacyBossGiftAnimationName_ov003_jpn_0217e9b4[];
extern char data_ov003_0217e9b8[];
struct Struct_ov003_0216c00c_12 { char unknown_0_[0x8b8]; int unknown_8b8_; };
struct Struct_ov003_0216c00c_13 { char unknown_0_[0x144]; struct Struct_ov003_0216c00c_12* unknown_144_; };
struct Struct_ov003_0216c00c_14 { char unknown_0_[0x5400]; struct Struct_ov003_0216c00c_5 unknown_5400_; };
struct Struct_ov003_0216c00c_15 { char unknown_0_[0x3c]; struct Struct_ov003_0216c00c_14 unknown_3c_; };
static inline struct Struct_ov003_0216c00c_14* inline_ov003_0216c00c_9(void* arg0) { return &((struct Struct_ov003_0216c00c_15*)arg0)->unknown_3c_; }
struct Struct_ov003_0216c00c_16 { char unknown_0_[0x9c8]; struct TreasureMapMetadata unknown_9c8_; };
#define METAJ(o) (&((struct Struct_ov003_0216c00c_16*)(o))->unknown_9c8_)
static inline int inline_ov003_0216c00c_10(char* arg0) {
    return *(unsigned char*)(arg0 + 0xe88) == 5;
}
static inline struct Struct_ov003_0216c00c_5* inline_ov003_0216c00c_11(void* arg0) { return &inline_ov003_0216c00c_9(arg0)->unknown_5400_; }
struct Struct_ov003_0216c00c_17 { char unknown_0_[0x860]; struct Struct_ov003_0216c00c_11 unknown_860_; };
// JPN: UpdateInnReceptionCanvassing_ov003_0216c00c
extern "C" ARM void UpdateInnReceptionCanvassing_ov003_0216c00c(char* reception) {
    struct Struct_0203d028_2* var0 = (Struct_0203d028_2*)GameState::GetInstance();
    GameResources* var1 = GetGameResources();
    char* var2 = (char*)GetMessageWindow_020421a0();
    struct Struct_ov003_0216c00c_17* var3 = (struct Struct_ov003_0216c00c_17*)GetZone3D_02012fe4();
    struct Struct_ov003_0216c00c_11* var4 = &var3->unknown_860_;
    void* var5 = func_0202ae18();
    void* var6 = func_020d6c00();

    short var7 = *(short*)(reception + 0xa);
    if (var7 == 1) {
        func_ov003_0216d8d4(reception, 0x41);
        *(unsigned char*)(var2 + 0x1000 + 0x7e2) = 1;
        *(int*)(var2 + 0x86c) = 2;
        *(int*)(var2 + 0x868) = 1;
        *(short*)(reception + 6) = 3;
        *(short*)(reception + 0xa) = 0;
    } else if (var7 == 2) {
        struct TreasureMapMetadata var8;
        GetCanvassMapAndChoosingFlag_020119f8((char*)var0, &var8);
        if (var8.GetMapType() != 0) {
            func_ov003_0216d8d4(reception, 0x4a);
        } else {
            func_ov003_0216d8d4(reception, 0x43);
        }
        *(short*)(reception + 6) = 0x12c;
        *(unsigned char*)(var2 + 0x1000 + 0x7e2) = 1;
        *(int*)(var2 + 0x86c) = 2;
        *(int*)(var2 + 0x868) = 1;
        *(short*)(reception + 0xa) = 0;
    }

    short var9 = *(short*)(reception + 6);
    if (var9 == 0) {
        SetMessageString_02046574((Struct_02046574_2*)var2, 0, *(char**)((char*)((GameState*)var0)->GetUnknownGameObject() + 0x134));
        if (inline_ov003_0216c00c_7(var4) == 0) {
            func_ov003_0216d8d4(reception, 0x47);
            *(short*)(reception + 6) = 0x63;
        } else if (IsLocalWirelessOn_0202b7d8((int*)var5) != 0) {
            func_ov003_0216d8d4(reception, 0x3f);
            *(short*)(reception + 6) = 0x63;
        } else {
            func_ov003_0216d8d4(reception, 0x2b);
            *(short*)(reception + 6) = 1;
            ClearCanvassMap_02011a40((char*)var0);
        }
    } else if (var9 == 1) {
        if (*(int*)(var2 + 0x870) != 3) return;
        if ((&((struct Struct_ov003_0216c00c_15*)var0)->unknown_3c_.unknown_5400_)->isProfileSet_3_2_ != 0) {
            func_ov003_0216d8d4(reception, 0x2d);
            *(short*)(reception + 6) = 3;
        } else {
            func_ov003_0216d8d4(reception, 0x2c);
            *(short*)(reception + 6) = 2;
        }
    } else if (var9 == 2) {
        if (*(int*)(var2 + 0x870) != 0) return;
        if (GetMessageChoice_020457e0(var2) == 1) {
            *(int*)(var2 + 0x868) = 1;
            func_ov003_0216d8d4(reception, 0x40);
            *(short*)(reception + 6) = 3;
            struct Struct_0203d028_3* var10 = (Struct_0203d028_3*)((GameState*)var0)->GetProtagonist();
            if (var10 != 0) {
                struct Struct_ov003_0216c00c_2* var11 = inline_ov003_0216c00c((struct Struct_ov003_0215d4fc*)func_02053c6c((unsigned char*)var10), 1);
                struct Struct_ov003_0216c00c_5* var12 = &((struct Struct_ov003_0216c00c_15*)var0)->unknown_3c_.unknown_5400_;
                var12->gender_3_1_ = var11->gender_414_0_;
                var12->speechStyle_2_5_ = var11->gender_414_0_;
                struct Struct_ov003_0216c00c_5* var13 = inline_ov003_0216c00c_11(var0);
                var13->titleId_6_3_ = ((struct Struct_ov003_0216c00c_13*)var10)->unknown_144_->unknown_8b8_ + 700;
            }
        } else {
            ResetMessageWindow_02043204(var2);
            *(short*)(reception + 4) = 7;
            *(short*)(reception + 6) = 0;
            QueueProfileSettingsTask_ov017_021c1798(var1, 0);
        }
    } else if (var9 == 3) {
        if (*(int*)(var2 + 0x870) != 0) return;
        *(int*)(var2 + 0x868) = 1;
        if (GetMessageChoice_020457e0(var2) == 1) {
            if (GetTreasureMapCount_02011804((GameState*)var0) != 0) {
                func_ov003_0216d8d4(reception, 0x4c);
                *(short*)(reception + 6) = 0x64;
            } else {
                func_ov003_0216d8d4(reception, 0x5e);
                *(short*)(reception + 6) = 0x12c;
            }
        } else {
            func_ov003_0216d8d4(reception, 0x2f);
            *(short*)(reception + 6) = 0x67;
        }
    } else if (var9 == 0x67) {
        if (*(int*)(var2 + 0x870) != 3) return;
        *(int*)(var2 + 0x868) = 1;
        if (GetTreasureMapCount_02011804((GameState*)var0) != 0) {
            func_ov003_0216d8d4(reception, 0x4d);
            *(short*)(reception + 6) = 0x64;
        } else {
            func_ov003_0216d8d4(reception, 0x5e);
            *(short*)(reception + 6) = 0x12c;
        }
    } else if (var9 == 0x64) {
        if (*(int*)(var2 + 0x870) != 0) return;
        *(int*)(var2 + 0x868) = 1;
        if (GetMessageChoice_020457e0(var2) == 1) {
            func_ov003_0216d8d4(reception, 0x48);
            *(short*)(reception + 6) = 0x12c;
        } else {
            func_ov003_0216d8d4(reception, 0x49);
            *(short*)(reception + 6) = 0x65;
        }
    } else if (var9 == 4) {
        if (*(int*)(var2 + 0x870) != 0) return;
        *(int*)(var2 + 0x868) = 1;
        if (GetMessageChoice_020457e0(var2) == 1) {
            func_ov003_0216d8d4(reception, 0x32);
            *(short*)(reception + 6) = 0x63;
        } else if (GetTreasureMapCount_02011804((GameState*)var0) != 0) {
            func_ov003_0216d8d4(reception, 0x39);
            *(short*)(reception + 6) = 0x65;
        } else {
            func_ov003_0216d8d4(reception, 0x30);
            *(short*)(reception + 6) = 5;
        }
    } else if (var9 == 0x65) {
        *(unsigned char*)(var2 + 0x1000 + 0x7de) = 0;
        if (*(int*)(var2 + 0x870) != 0) return;
        ResetMessageWindow_02043204(var2);
        *(short*)(reception + 4) = 7;
        *(short*)(reception + 6) = 0;
        SetCanvassChoosingFlag_020119d8(var0);
        func_ov017_021a9ff0(0);
    } else if (var9 == 0x66) {
        if (*(int*)(var2 + 0x870) != 0) return;
        *(int*)(var2 + 0x868) = 1;
        if (GetMessageChoice_020457e0(var2) == 1) {
            func_ov003_0216d8d4(reception, 0x32);
            *(short*)(reception + 6) = 0x63;
        } else {
            func_ov003_0216d8d4(reception, 0x30);
            *(short*)(reception + 6) = 5;
        }
    } else if (var9 == 5) {
        *(unsigned char*)(var2 + 0x1000 + 0x7de) = 0;
        *(int*)(reception + 0x1000 + 0x298) += (int)((GameState*)var0)->GetTickCount();
        if (*(int*)(var2 + 0x870) != 0) {
            if (*(int*)(reception + 0x1000 + 0x298) < 0x12c) return;
        }
        *(int*)(reception + 0x1000 + 0x298) = 0;
        ResetMessageWindow_02043204(var2);
        SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 0, 0x12);
        StartTagMode_ov003_02170d88(reception + 0x368 + 0x400);
        struct TreasureMapMetadata var14;
        GetCanvassMapAndChoosingFlag_020119f8((char*)var0, &var14);
        int var15 = var14.GetMapType();
        if (var15 != 0) {
            *(unsigned char*)(reception + 0x911) = 1;
            METAJ(reception)->DiscoveryStateAndMapTypeAndUnknown = var14.DiscoveryStateAndMapTypeAndUnknown;
            *(struct Struct_ov003_0216c00c_9*)METAJ(reception)->DiscoveredBy = *(struct Struct_ov003_0216c00c_9*)var14.DiscoveredBy;
            *(struct Struct_ov003_0216c00c_9*)METAJ(reception)->ClearedBy = *(struct Struct_ov003_0216c00c_9*)var14.ClearedBy;
            METAJ(reception)->Location = var14.Location;
            METAJ(reception)->TreasureDiscoveryFlags = var14.TreasureDiscoveryFlags;
            METAJ(reception)->QualityOrLegacyBossID = var14.QualityOrLegacyBossID;
            METAJ(reception)->LegacyBossLevel = var14.LegacyBossLevel;
            METAJ(reception)->SeedOrMinTurns = var14.SeedOrMinTurns;
        } else {
            *(unsigned char*)(reception + 0x911) = 0;
        }
        void* var16 = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x13800);
        ((SafeAllocator*)(reception + 0x164 + 0x1000))->CreateTypeA(var16, 0x13800);
        func_ov003_02173c40(reception + 0xda0);
        func_ov003_021726f8(reception + 0xda0, (SafeAllocator*)(reception + 0x164 + 0x1000));
        Struct_ov003_0216c00c* var17 = (Struct_ov003_0216c00c*)(reception + 0x368 + 0x400);
        if (var17 != 0) {
            *(Struct_ov003_0216c00c**)(reception + 0xe6c) = var17;
        }
        SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0x10080);
        SetMainBrightness(var1, -16, 0x24);
        SetSubBrightness(var1, -16, 0x24);
        *(short*)(reception + 6) = 6;
    } else if (var9 == 6) {
        int var18;
        struct Struct_0203d028_3* var19 = (Struct_0203d028_3*)((GameState*)var0)->GetUnknownGameObject();
        DisablePlayerControl_020397cc((Struct_02018300_3*)var19, 1);
        if (IsBrightnessTransitionActive(var1) != 0) {
            if (inline_ov003_0216c00c_10(reception) == 0) return;
        }
        if (*(int*)(reception + 0x1000 + 0x280) > 0) {
            *(int*)(reception + 0x1000 + 0x280) -= 1;
        }
        if (inline_ov003_0216c00c_10(reception) == 0 && *(int*)(reception + 0x1000 + 0x280) == 0) {
            var18 = func_ov003_021714a0((Struct_ov003_0216c00c*)(reception + 0x368 + 0x400));
            *(unsigned char*)(reception + 0x1000 + 0x27b) = (unsigned char)var18;
            if ((var18 & 0xff) == 0) {
                *(int*)(reception + 0x1000 + 0x280) = 0xb4;
            }
        }
        if (func_ov003_021727c8(reception + 0xda0) == 0) {
        *(unsigned char*)(reception + 0x1000 + 0x27b) = 1;
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x10080);
        *(unsigned char*)(reception + 0x1000 + 0x27e) = 0;
        *(unsigned char*)(reception + 0x1000 + 0x27e) = *(unsigned char*)(reception + 0xe70);
        int var20 = *(unsigned char*)(reception + 0xd97);
        *(unsigned char*)(reception + 0x1000 + 0x27d) = *(unsigned char*)(reception + 0xe62);
        StopCanvassingWireless_ov003_02170d38(reception + 0x368 + 0x400);
        CloseCanvassingScreen_ov003_02173d40(reception + 0xda0);
        void* var21 = ((SafeAllocator*)(reception + 0x164 + 0x1000))->GetSignedAllocator();
        if (var21 != 0) {
            ((SafeAllocator*)(reception + 0x164 + 0x1000))->Destroy();
            func_02012da4(&gMainHeap_02114e20, var21);
        }
        int var22[0x2c];
        GetBattleRecords_020ac4c0(var22);
        AddCanvassedGuestCount_020a03f8((Struct_020a03f8*)var22, *(unsigned char*)(reception + 0x1000 + 0x27e));
        SetBattleRecords_020ac494(var22);
        { int var23 = inline_ov003_0216c00c_5(var4); inline_ov003_0216c00c_6(var4, *(unsigned char*)(reception + 0x1000 + 0x27d) + var23); }
        if (var20 != 0) {
            struct Struct_0203d028_3* var24 = (Struct_0203d028_3*)((GameState*)var0)->GetUnknownGameObject();
            int var25;
            for (var25 = 0; var25 < 4; var25++) {
                if (var25 == *(short*)((char*)var24 + 4)) {
                    Struct_ov009_0218aa28 var26 = *(Struct_ov009_0218aa28*)((char*)var24 + 0x44);
                    Struct_ov009_0218aa28 var27 = *(Struct_ov009_0218aa28*)((char*)var24 + 0x50);
                    var26.unknown_8_ += 0x1800;
                    SetObject3DPositionFromVector_02059f38((Struct_02059cfc_2*)var24, (Struct_02059cfc_3*)&var26);
                    SetFacingInstantly_02033874((Struct_02033834*)var24, 0);
                } else {
                    void* var28 = ((GameState*)var0)->GetPartyMemberByIndex(var25);
                    if (var28 != 0) {
                        ((Object3D*)var28)->MakeHidden();
                    }
                }
            }
            *(short*)(reception + 6) = 0xd;
        } else {
            *(short*)(reception + 6) = 0xc;
        }
        }
    } else if (var9 == 7) {
        if (*(int*)(var2 + 0x870) != 3) return;
        func_ov003_0216d8d4(reception, 0x35);
        *(short*)(reception + 6) = 0x62;
    } else if (var9 == 8) {
        if (*(int*)(var2 + 0x870) != 3) return;
        if (*(unsigned char*)(reception + 0x1000 + 0x27d) != 0) {
            *(unsigned char*)(reception + 0x1000 + 0x27d) = 0;
            func_ov003_0216d8d4(reception, 0x42);
        } else {
            func_ov003_0216d8d4(reception, 0x35);
        }
        *(short*)(reception + 6) = 0x62;
    } else if (var9 == 9) {
        if (*(int*)(var2 + 0x870) != 3) return;
        func_ov003_0216d8d4(reception, 0x36);
        *(short*)(reception + 6) = 0x62;
    } else if (var9 == 0xa) {
        if (*(int*)(var2 + 0x870) != 3) return;
        func_ov003_0216d8d4(reception, 0x37);
        *(short*)(reception + 6) = 8;
    } else if (var9 == 0xb) {
        if (*(int*)(var2 + 0x870) != 3) return;
        func_ov003_0216d8d4(reception, 0x38);
        *(short*)(reception + 6) = 8;
    } else if (var9 == 0xc) {
        FontLoader_0208cb08* var29 = GetFontLoader_02094a00();
        struct Struct_0203d028_3* var30 = (Struct_0203d028_3*)((GameState*)var0)->GetUnknownGameObject();
        if (var30 != 0) {
            DisablePlayerControl_020397cc((Struct_02018300_3*)var30, 1);
        }
        RequestFontLoad_02094b34(var29, 0x1f5, 0x66, 0, 0);
        if (UpdateFontLoad_02094b4c(var29) == 0) return;
        if (IsBrightnessTransitionActive(var1) != 0) return;
        void* var31 = *(void**)((char*)var3 + 8);
        int var32 = ((struct Struct_ov003_0216c00c_8*)var31)->baseMusicIndex_d_0_;
        PlayMusic_0209c3b4((struct Struct_0209c3b4_2*)&gMusicManager_02109bf4, var32);
        SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 0x7f, 0);
        if (*(unsigned char*)(reception + 0x1000 + 0x279) != 0) {
            *(int*)(var2 + 0x868) = 1;
            func_ov003_0216d8d4(reception, 0x4b);
            *(short*)(reception + 6) = 0x62;
            return;
        }
        *(int*)(var2 + 0x868) = 1;
        func_ov003_0216d8d4(reception, 0x33);
        unsigned char var33 = *(unsigned char*)(reception + 0x1000 + 0x27e);
        if (var33 == 0) {
            *(short*)(reception + 6) = 9;
            goto phase2;
        }
        if (var33 < 3) {
            inline_ov003_0216c00c_8(var4, 0);
            *(short*)(reception + 6) = 0xa;
        } else {
            inline_ov003_0216c00c_8(var4, 0);
            *(short*)(reception + 6) = 0xb;
        }
    }

phase2:;
    var9 = *(short*)(reception + 6);
    if (var9 == 0x12c) {
        if (*(int*)(var2 + 0x870) != 0) return;
        *(int*)(var2 + 0x868) = 1;
        if (GetMessageChoice_020457e0(var2) == 1) {
            func_ov003_0216d8d4(reception, 0x32);
            *(short*)(reception + 6) = 0x63;
        } else {
            ResetSaveProgress_020a9ea4((SaveProgress_020a9ea4*)(reception + 0x29c + 0x1000));
            func_ov003_0216d8d4(reception, 0xc8);
            *(short*)(reception + 6) = 0x12e;
            SetGlobalFlags_020466e4((unsigned int*)var6, 0x80);
        }
        return;
    } else if (var9 == 0x12e) {
        *(unsigned char*)(var2 + 0x1000 + 0x7de) = 0;
        *(unsigned char*)(reception + 0x1000 + 0x27c) |= 4;
        BackgroundLoader::AddLockGlobal();
        if (UpdateSaveProgress_020aad1c((int)(reception + 0x29c + 0x1000), (int)g_fileScratchSpace, 8, 0) == 1) {
            *(unsigned char*)(reception + 0x1000 + 0x27c) &= ~4;
            func_ov003_0216d8d4(reception, 0xc9);
            *(short*)(reception + 6) = 0x12f;
            BackgroundLoader::RemoveLockGlobal();
        }
        return;
    } else if (var9 == 0x12f) {
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)var6, 0x80);
        if (*(int*)(var2 + 0x870) != 3) return;
        func_ov003_0216d8d4(reception, 0x30);
        *(short*)(reception + 6) = 5;
        return;
    } else if (var9 == 0x130) {
        func_ov003_0216d8d4(reception, 0x30);
        *(short*)(reception + 6) = 5;
        return;
    } else if (var9 == 0xd) {
        *(short*)(reception + 8) = 0;
        *(unsigned char*)(reception + 0x1000 + 0x27c) |= 1;
        struct Struct_0203d028_3* var34 = (Struct_0203d028_3*)((GameState*)var0)->GetUnknownGameObject();
        if (var34 != 0) {
            DisablePlayerControl_020397cc((Struct_02018300_3*)var34, 1);
        }
        *(unsigned char*)(reception + 0x1000 + 0x279) = 1;
        *(short*)(reception + 6) = 0xe;
        return;
    } else if (var9 == 0xe) {
        ((SafeAllocator*)(reception + 0x178 + 0x1000))->ResetAllocatorPointer();
        void* var35 = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0xc800);
        ((SafeAllocator*)(reception + 0x178 + 0x1000))->CreateTypeA(var35, 0xc800);
        ((SafeAllocator*)(reception + 0x178 + 0x1000))->Reset();
        unsigned int var36;
        void* var37 = LoadFileIntoNewAllocation(gLegacyBossGiftModelPath_ov003_jpn_0217e99c, &(*(SafeAllocator*)(reception + 0x178 + 0x1000)), &var36);
        if (var37 == 0) {
            *(short*)(reception + 6) = 0xf;
            return;
        }
        struct TextureVRAMArea_0203d028* var38 = (struct TextureVRAMArea_0203d028*)((char (*)[0x70])var1->unknown_2cc_)[0x1c];
        ((TextureArena*)(var38))->Reset();
        ((TextureArena*)((char*)var38))->Restore();
        struct ObjectArchiveLoadInfo var39;
        var39.unk_0 = 0;
        var39.unk_14 = 0;
        var39.unk_18 = 0;
        var39.packageID = 0;
        var39.unk_10 = 0;
        var39.allocator = (SafeAllocator*)(reception + 0x178 + 0x1000);
        var39.fileData = var37;
        var39.unk_8 = var36;
        ((Object3D*)(reception + 0x1cc + 0x1000))->LoadFromCHRArchive(&var39);
        ((TextureArena*)((char*)var38))->Save();
        *(unsigned char*)(reception + 0x1000 + 0x278) = 1;
        ((Object3D*)(reception + 0x1cc + 0x1000))->MaybeSetRegularAnimation(gLegacyBossGiftAnimationName_ov003_jpn_0217e9b4, 1);
        struct Struct_0203d028_3* var40 = (Struct_0203d028_3*)((GameState*)var0)->GetUnknownGameObject();
        SetObject3DPositionFromVector_02059f38((Struct_02059cfc_2*)(reception + 0x1cc + 0x1000), (Struct_02059cfc_3*)((char*)var40 + 0x44));
        ((Object3D*)(reception + 0x1cc + 0x1000))->SetScale(&((Object3D*)var40)->GetScale());
        SetBrightness(var1, 0, 0xa);
        *(short*)(reception + 6) = 0xf;
        return;
    } else if (var9 == 0xf) {
        if (IsBrightnessTransitionActive(var1) != 0) return;
        ((Object3D*)(reception + 0x1cc + 0x1000))->AdvanceEffects();
        if (((Object3D*)(reception + 0x1cc + 0x1000))->HasAnimationStopped() == 0) return;
        void* var41 = ((SafeAllocator*)(reception + 0x178 + 0x1000))->GetSignedAllocator();
        if (var41 != 0) {
            ((SafeAllocator*)(reception + 0x178 + 0x1000))->Destroy();
            func_02012da4(&gMainHeap_02114e20, var41);
        }
        *(unsigned char*)(reception + 0x1000 + 0x278) = 0;
        void* var42 = *(void**)((char*)var1 + 0x3928);
        SetMessageNumber_020465c0((MessageWindow_020465c0*)var2, 1, func_ov017_021b1fb0(var42));
        short var43 = func_ov017_021b1fa8(var42) + 0x64;
        SetMessageString_02046574((Struct_02046574_2*)var2, 5, ((char*)((StringList*)((Struct_0201099c_3*)(reception + 0x1b4 + 0x1000)))->GetString(var43)));
        *(int*)(var2 + 0x868) = 1;
        func_ov003_0216d8d4(reception, 0x4f);
        *(short*)(reception + 6) = 0x10;
        return;
    } else if (var9 == 0x10) {
        if (*(int*)(var2 + 0x868) != 0) return;
        SetBrightness(var1, -16, 0x1e);
        *(short*)(reception + 6) = 0x11;
        return;
    } else if (var9 == 0x11) {
        if (IsBrightnessTransitionActive(var1) != 0) return;
        struct Struct_0203d028_3* var44 = (Struct_0203d028_3*)((GameState*)var0)->GetUnknownGameObject();
        int var45;
        for (var45 = 0; var45 < 4; var45++) {
            if (var45 == *(short*)((char*)var44 + 4)) {
                Struct_ov009_0218aa28 var46 = *(Struct_ov009_0218aa28*)((char*)var44 + 0x44);
                Struct_ov009_0218aa28 var47 = *(Struct_ov009_0218aa28*)((char*)var44 + 0x50);
                var46.unknown_8_ -= 0x1800;
                SetObject3DPositionFromVector_02059f38((Struct_02059cfc_2*)var44, (Struct_02059cfc_3*)&var46);
                SetFacingInstantly_02033874((Struct_02033834*)var44, 0x323d);
            } else {
                void* var48 = ((GameState*)var0)->GetPartyMemberByIndex(var45);
                if (var48 != 0) {
                    ((Object3D*)var48)->MakeVisible();
                }
            }
        }
        SetBrightness(var1, 0, 0x1e);
        *(short*)(reception + 6) = 0x12;
        return;
    } else if (var9 == 0x12) {
        void* var49 = GetZone3D_02012fe4();
        int var50 = (*(struct Struct_ov003_0216c00c_8**)((char*)var49 + 8))->baseMusicIndex_d_0_;
        PlayMusic_0209c3b4((struct Struct_0209c3b4_2*)&gMusicManager_02109bf4, var50);
        SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 0x7f, 0);
        if ((unsigned int)GetTreasureMapCount_02011804((GameState*)var0) >= 0x63) {
            *(short*)(reception + 6) = 0x13;
            char* var51 = (char*)GetMessageWindow_020421a0();
            *(int*)(var51 + 0x868) = 1;
            func_ov003_0216d8d4(reception, 0x72);
            *(int*)(var2 + 0x218) = 1;
        } else {
            void* var52 = GetGameResources();
            struct Struct_0203d028_3* var53 = *(struct Struct_0203d028_3**)((char*)var52 + 0x3000 + 0x928);
            struct {
                unsigned char unknown_0_;
                char unknown_1_;
                struct TreasureMapMetadata unknown_2_[99];
            } var54;
            GetTreasureMaps_020ac760(&var54);
            VectorizedMemset(&var54.unknown_2_[var54.unknown_0_], 0, sizeof(struct TreasureMapMetadata));
            int var55 = func_ov017_021b1fa8(var53);
            int var56 = func_ov017_021b1fb0(var53);
            var54.unknown_2_[var54.unknown_0_].InitialiseAsLegacyBossMap(var55, var56);
            void* var57 = func_ov017_021b1fb8(var53);
            VectorizedInvertedMemcpy(var57, var54.unknown_2_[var54.unknown_0_].DiscoveredBy, 8);
            var54.unknown_0_ += 1;
            SetTreasureMaps_020ac734(&var54);
            *(short*)(reception + 6) = 0xc;
        }
        return;
    } else if (var9 == 0x13) {
        char* var58 = (char*)GetMessageWindow_020421a0();
        if (*(int*)(var58 + 0x868) != 0) return;
        int var59 = GetMessageChoice_020457e0(var58);
        if (var59 == 0) {
            *(short*)(reception + 6) = 0xc;
            return;
        }
        if (var59 != 1) return;
        void* var60 = GetGameResources();
        struct Struct_0203d028_3* var61 = *(struct Struct_0203d028_3**)((char*)var60 + 0x3000 + 0x928);
        char var62[0x28];
        VectorizedMemset(var62, 0, 0x28);
        var62[7] = 0;
        var62[0x13] = 0;
        var62[6] = 0;
        *(int*)(var62 + 0x20) = -1;
        var62[0] = 2;
        var62[1] = (char)func_ov017_021b1fa8(var61);
        var62[2] = (char)func_ov017_021b1fb0(var61);
        *(short*)(var62 + 4) = 0;
        var62[6] = 1;
        void* var63 = func_ov017_021b1fb8(var61);
        strcpy(var62 + 7, (char*)var63);
        SetTreasureMapRequest_02011818(var0, (Struct_02011818*)var62);
        int var64 = func_ov017_021b1fb0(var61);
        char var65[0x20];
        sprintf(var65, data_ov003_0217e9b8, var64);
        func_02011ab8((char*)var0);
        SetTreasureMapRequestName_02011a74((char*)var0, 0, ((char*)((StringList*)((Struct_0201099c_3*)(reception + 0x1b4 + 0x1000)))->GetString((short)(func_ov017_021b1fa8(var61) + 0x64))));
        SetTreasureMapRequestName_02011a74((char*)var0, 1, ((char*)((StringList*)((Struct_0201099c_3*)(reception + 0x1b4 + 0x1000)))->GetString(0x64)));
        SetTreasureMapRequestName_02011a74((char*)var0, 3, var65);
        func_ov017_021a9ff0(1);
        *(short*)(reception + 6) = 0x14;
        return;
    } else if (var9 == 0x14) {
        void* var66 = GetGameResources();
        void* var67 = *(void**)((char*)var66 + 0x3000 + 0x92c);
        if (*((unsigned char*)var67 + 2) == 0) {
            *(short*)(reception + 6) = 0xc;
        }
        return;
    } else if (var9 == 0x63) {
        if (*(int*)(var2 + 0x870) != 3) return;
        *(int*)(var2 + 0x868) = 1;
        func_ov003_0216d8d4(reception, 0x29);
        *(short*)(reception + 6) = 0;
        *(short*)(reception + 4) = 2;
        *(short*)(reception + 6) = 0;
        return;
    } else if (var9 == 0x62) {
        if (*(int*)(var2 + 0x870) != 0 || *(int*)(var2 + 0x868) != 0) return;
        ResetMessageWindow_02043204(var2);
        *(short*)(reception + 4) = 7;
        *(short*)(reception + 6) = 0;
    }
}
#else
// USA: UpdateInnReceptionCanvassing_ov003_0216c00c
extern "C" ARM void UpdateInnReceptionCanvassing_ov003_0216c00c(char* reception) {
    struct Struct_0203d028_2* gameState = (Struct_0203d028_2*)GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    char* messageWindow = (char*)GetMessageWindow_020421a0();
    void* zone = GetZone3D_02012fe4();
    void* wireless = func_0202ae18();
    void* globalFlags = func_020d6c00();

    short entryMode = *(short*)(reception + 0xa);
    if (entryMode == 1) {
        func_ov003_0216d8d4(reception, 0x41, -1, -1, -1);
        *(unsigned char*)(messageWindow + 0x1000 + 0x9b2) = 1;
        *(int*)(messageWindow + 0x99c) = 2;
        *(int*)(messageWindow + 0x998) = 1;
        *(short*)(reception + 6) = 3;
        *(short*)(reception + 0xa) = 0;
    } else if (entryMode == 2) {
        struct TreasureMapMetadata canvassMap;
        GetCanvassMapAndChoosingFlag_020119f8((char*)gameState, &canvassMap);
        if (canvassMap.GetMapType() != 0) {
            func_ov003_0216d8d4(reception, 0x4a, -1, -1, -1);
        } else {
            func_ov003_0216d8d4(reception, 0x43, -1, -1, -1);
        }
        *(short*)(reception + 6) = 0x12c;
        *(unsigned char*)(messageWindow + 0x1000 + 0x9b2) = 1;
        *(int*)(messageWindow + 0x99c) = 2;
        *(int*)(messageWindow + 0x998) = 1;
        *(short*)(reception + 0xa) = 0;
    }

    short step = *(short*)(reception + 6);
    if (step == 0) {
        if (inline_ov003_0216c00c_7(inline_ov003_0216c00c_4(zone)) == 0) {
            func_ov003_0216d8d4(reception, 0x47, -1, -1, -1);
            *(short*)(reception + 6) = 0x63;
        } else if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0) {
            func_ov003_0216d8d4(reception, 0x3f, -1, -1, -1);
            *(short*)(reception + 6) = 0x63;
        } else {
            func_ov003_0216d8d4(reception, 0x2b, -1, -1, -1);
            *(short*)(reception + 6) = 1;
            ClearCanvassMap_02011a40((char*)gameState);
        }
    } else if (step == 1) {
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        if ((&((struct Struct_ov003_0216c00c_7*)gameState)->unknown_29c_.profile_5400_)->isProfileSet_3_2_ != 0) {
            func_ov003_0216d8d4(reception, 0x2d, -1, -1, -1);
            *(short*)(reception + 6) = 3;
        } else {
            func_ov003_0216d8d4(reception, 0x2c, -1, -1, -1);
            *(short*)(reception + 6) = 2;
        }
    } else if (step == 2) {
        if (*(int*)(messageWindow + 0x9a0) != 0) return;
        if (GetMessageChoice_020457e0(messageWindow) == 1) {
            *(int*)(messageWindow + 0x998) = 1;
            func_ov003_0216d8d4(reception, 0x40, -1, -1, -1);
            *(short*)(reception + 6) = 3;
            struct Struct_0203d028_3* protagonist = (Struct_0203d028_3*)((GameState*)gameState)->GetProtagonist();
            if (protagonist != 0) {
                struct Struct_ov003_0216c00c_2* memberData = inline_ov003_0216c00c((struct Struct_ov003_0215d4fc*)func_02053c6c((unsigned char*)protagonist), 1);
                struct Struct_ov003_0216c00c_5* profile = &((struct Struct_ov003_0216c00c_7*)gameState)->unknown_29c_.profile_5400_;
                profile->gender_3_1_ = memberData->gender_414_0_;
                profile->speechStyle_2_5_ = memberData->gender_414_0_;
                struct Struct_ov003_0216c00c_5* profileForTitle = &inline_ov003_0216c00c_2(gameState)->profile_5400_;
                int titleStringBase = 20700;
                if (memberData->gender_414_0_ == 1) titleStringBase += 50;
                profileForTitle->titleId_6_3_ = titleStringBase - 20000 + ((struct Struct_ov003_0216c00c_4*)protagonist)->pPartyMemberData_150_->vocation_950_;
            }
        } else {
            ResetMessageWindow_02043204(messageWindow);
            *(short*)(reception + 4) = 7;
            *(short*)(reception + 6) = 0;
            QueueProfileSettingsTask_ov017_021c1798(gameResources, 0);
        }
    } else if (step == 3) {
        if (*(int*)(messageWindow + 0x9a0) != 0) return;
        *(int*)(messageWindow + 0x998) = 1;
        if (GetMessageChoice_020457e0(messageWindow) == 1) {
            if (GetTreasureMapCount_02011804((GameState*)gameState) != 0) {
                func_ov003_0216d8d4(reception, 0x4c, -1, -1, -1);
                *(short*)(reception + 6) = 0x64;
            } else {
                func_ov003_0216d8d4(reception, 0x5e, -1, -1, -1);
                *(short*)(reception + 6) = 0x12c;
            }
        } else {
            func_ov003_0216d8d4(reception, 0x2f, -1, -1, -1);
            *(short*)(reception + 6) = 0x67;
        }
    } else if (step == 0x67) {
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        *(int*)(messageWindow + 0x998) = 1;
        if (GetTreasureMapCount_02011804((GameState*)gameState) != 0) {
            func_ov003_0216d8d4(reception, 0x4d, -1, -1, -1);
            *(short*)(reception + 6) = 0x64;
        } else {
            func_ov003_0216d8d4(reception, 0x5e, -1, -1, -1);
            *(short*)(reception + 6) = 0x12c;
        }
    } else if (step == 0x64) {
        if (*(int*)(messageWindow + 0x9a0) != 0) return;
        *(int*)(messageWindow + 0x998) = 1;
        if (GetMessageChoice_020457e0(messageWindow) == 1) {
            func_ov003_0216d8d4(reception, 0x48, -1, -1, -1);
            *(short*)(reception + 6) = 0x12c;
        } else {
            func_ov003_0216d8d4(reception, 0x49, -1, -1, -1);
            *(short*)(reception + 6) = 0x65;
        }
    } else if (step == 4) {
        if (*(int*)(messageWindow + 0x9a0) != 0) return;
        *(int*)(messageWindow + 0x998) = 1;
        if (GetMessageChoice_020457e0(messageWindow) == 1) {
            func_ov003_0216d8d4(reception, 0x32, -1, -1, -1);
            *(short*)(reception + 6) = 0x63;
        } else if (GetTreasureMapCount_02011804((GameState*)gameState) != 0) {
            func_ov003_0216d8d4(reception, 0x39, -1, -1, -1);
            *(short*)(reception + 6) = 0x65;
        } else {
            func_ov003_0216d8d4(reception, 0x30, -1, -1, -1);
            *(short*)(reception + 6) = 5;
        }
    } else if (step == 0x65) {
        *(unsigned char*)(messageWindow + 0x1000 + 0x9ae) = 0;
        if (*(int*)(messageWindow + 0x9a0) != 0) return;
        ResetMessageWindow_02043204(messageWindow);
        *(short*)(reception + 4) = 7;
        *(short*)(reception + 6) = 0;
        SetCanvassChoosingFlag_020119d8(gameState);
        func_ov017_021a9ff0(0);
    } else if (step == 0x66) {
        if (*(int*)(messageWindow + 0x9a0) != 0) return;
        *(int*)(messageWindow + 0x998) = 1;
        if (GetMessageChoice_020457e0(messageWindow) == 1) {
            func_ov003_0216d8d4(reception, 0x32, -1, -1, -1);
            *(short*)(reception + 6) = 0x63;
        } else {
            func_ov003_0216d8d4(reception, 0x30, -1, -1, -1);
            *(short*)(reception + 6) = 5;
        }
    } else if (step == 5) {
        *(unsigned char*)(messageWindow + 0x1000 + 0x9ae) = 0;
        *(int*)(reception + 0x1000 + 0x408) += (int)((GameState*)gameState)->GetTickCount();
        if (*(int*)(messageWindow + 0x9a0) != 0) {
            if (*(int*)(reception + 0x1000 + 0x408) < 0x12c) return;
        }
        *(int*)(reception + 0x1000 + 0x408) = 0;
        ResetMessageWindow_02043204(messageWindow);
        SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 0, 0x12);
        StartTagMode_ov003_02170d88(reception + 0x7e0);
        struct TreasureMapMetadata canvassMap;
        GetCanvassMapAndChoosingFlag_020119f8((char*)gameState, &canvassMap);
        int mapType = canvassMap.GetMapType();
        if (mapType != 0) {
            *(unsigned char*)(reception + 0x9ad) = 1;
            META(reception)->DiscoveryStateAndMapTypeAndUnknown = canvassMap.DiscoveryStateAndMapTypeAndUnknown;
            *(struct Struct_ov003_0216c00c_9*)META(reception)->DiscoveredBy = *(struct Struct_ov003_0216c00c_9*)canvassMap.DiscoveredBy;
            *(struct Struct_ov003_0216c00c_9*)META(reception)->ClearedBy = *(struct Struct_ov003_0216c00c_9*)canvassMap.ClearedBy;
            META(reception)->Location = canvassMap.Location;
            META(reception)->TreasureDiscoveryFlags = canvassMap.TreasureDiscoveryFlags;
            META(reception)->QualityOrLegacyBossID = canvassMap.QualityOrLegacyBossID;
            META(reception)->LegacyBossLevel = canvassMap.LegacyBossLevel;
            META(reception)->SeedOrMinTurns = canvassMap.SeedOrMinTurns;
        } else {
            *(unsigned char*)(reception + 0x9ad) = 0;
        }
        void* block = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x13800);
        ((SafeAllocator*)(reception + 0x2d4 + 0x1000))->CreateTypeA(block, 0x13800);
        func_ov003_02173c40(reception + 0x31c + 0xc00);
        func_ov003_021726f8(reception + 0x31c + 0xc00, (SafeAllocator*)(reception + 0x2d4 + 0x1000));
        Struct_ov003_0216c00c* tagMode = (Struct_ov003_0216c00c*)(reception + 0x7e0);
        if (tagMode != 0) {
            *(Struct_ov003_0216c00c**)(reception + 0xfec) = tagMode;
        }
        SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0x10080);
        SetMainBrightness(gameResources, -16, 0x24);
        SetSubBrightness(gameResources, -16, 0x24);
        *(short*)(reception + 6) = 6;
    } else if (step == 6) {
        int isTagModeRunning;
        struct Struct_0203d028_3* currentLeader = (Struct_0203d028_3*)((GameState*)gameState)->GetUnknownGameObject();
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        if (IsBrightnessTransitionActive(gameResources) != 0) {
            if (inline_ov003_0216c00c_3(reception) == 0) return;
        }
        if (*(int*)(reception + 0x1000 + 0x3f0) > 0) {
            *(int*)(reception + 0x1000 + 0x3f0) -= 1;
        }
        if (inline_ov003_0216c00c_3(reception) == 0 && *(int*)(reception + 0x1000 + 0x3f0) == 0) {
            isTagModeRunning = func_ov003_021714a0((Struct_ov003_0216c00c*)(reception + 0x7e0));
            *(unsigned char*)(reception + 0x1000 + 0x3eb) = (unsigned char)isTagModeRunning;
            if ((isTagModeRunning & 0xff) == 0) {
                *(int*)(reception + 0x1000 + 0x3f0) = 0xb4;
            }
        }
        if (func_ov003_021727c8(reception + 0x31c + 0xc00) == 0) {
        *(unsigned char*)(reception + 0x1000 + 0x3eb) = 1;
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x10080);
        *(unsigned char*)(reception + 0x1000 + 0x3ee) = 0;
        *(unsigned char*)(reception + 0x1000 + 0x3ee) = *(unsigned char*)(reception + 0xff0);
        int hasLegacyBossMap = *(unsigned char*)(reception + 0xf13);
        *(unsigned char*)(reception + 0x1000 + 0x3ed) = *(unsigned char*)(reception + 0xfe0);
        StopCanvassingWireless_ov003_02170d38(reception + 0x7e0);
        CloseCanvassingScreen_ov003_02173d40(reception + 0x31c + 0xc00);
        void* block = ((SafeAllocator*)(reception + 0x2d4 + 0x1000))->GetSignedAllocator();
        if (block != 0) {
            ((SafeAllocator*)(reception + 0x2d4 + 0x1000))->Destroy();
            func_02012da4(&gMainHeap_02114e20, block);
        }
        int records[0x2c];
        GetBattleRecords_020ac4c0(records);
        AddCanvassedGuestCount_020a03f8((Struct_020a03f8*)records, *(unsigned char*)(reception + 0x1000 + 0x3ee));
        SetBattleRecords_020ac494(records);
        inline_ov003_0216c00c_6(inline_ov003_0216c00c_4(zone), *(unsigned char*)(reception + 0x1000 + 0x3ed) + inline_ov003_0216c00c_5(inline_ov003_0216c00c_4(zone)));
        if (hasLegacyBossMap != 0) {
            struct Struct_0203d028_3* currentLeader = (Struct_0203d028_3*)((GameState*)gameState)->GetUnknownGameObject();
            int i;
            for (i = 0; i < 4; i++) {
                if (i == *(short*)((char*)currentLeader + 4)) {
                    Struct_ov009_0218aa28 position = *(Struct_ov009_0218aa28*)((char*)currentLeader + 0x44);
                    Struct_ov009_0218aa28 rotation = *(Struct_ov009_0218aa28*)((char*)currentLeader + 0x50);
                    position.unknown_8_ += 0x1800;
                    SetObject3DPositionFromVector_02059f38((Struct_02059cfc_2*)currentLeader, (Struct_02059cfc_3*)&position);
                    SetFacingInstantly_02033874((Struct_02033834*)currentLeader, 0);
                } else {
                    void* partyMember = ((GameState*)gameState)->GetPartyMemberByIndex(i);
                    if (partyMember != 0) {
                        ((Object3D*)partyMember)->MakeHidden();
                    }
                }
            }
            *(short*)(reception + 6) = 0xd;
        } else {
            *(short*)(reception + 6) = 0xc;
        }
        }
    } else if (step == 7) {
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        unsigned char canvassedCount = *(unsigned char*)(reception + 0x1000 + 0x3ee);
        func_ov003_0216d8d4(reception, 0x35, -1, -1, canvassedCount);
        *(short*)(reception + 6) = 0x62;
    } else if (step == 8) {
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        if (*(unsigned char*)(reception + 0x1000 + 0x3ed) != 0) {
            *(unsigned char*)(reception + 0x1000 + 0x3ed) = 0;
            func_ov003_0216d8d4(reception, 0x42, -1, -1, -1);
        } else {
            unsigned char canvassedCount = *(unsigned char*)(reception + 0x1000 + 0x3ee);
            func_ov003_0216d8d4(reception, 0x35, -1, -1, canvassedCount);
        }
        *(short*)(reception + 6) = 0x62;
    } else if (step == 9) {
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        func_ov003_0216d8d4(reception, 0x36, -1, -1, -1);
        *(short*)(reception + 6) = 0x62;
    } else if (step == 0xa) {
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        func_ov003_0216d8d4(reception, 0x37, -1, -1, -1);
        *(short*)(reception + 6) = 8;
    } else if (step == 0xb) {
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        func_ov003_0216d8d4(reception, 0x38, -1, -1, -1);
        *(short*)(reception + 6) = 8;
    } else if (step == 0xc) {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        struct Struct_0203d028_3* currentLeader = (Struct_0203d028_3*)((GameState*)gameState)->GetUnknownGameObject();
        if (currentLeader != 0) {
            DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        }
        RequestFontLoad_02094b34(fontLoader, 0x1f5, 0x66, 0, 0);
        if (UpdateFontLoad_02094b4c(fontLoader) == 0) return;
        if (IsBrightnessTransitionActive(gameResources) != 0) return;
        void* currentMap = *(void**)((char*)zone + 8);
        int musicIndex = ((struct Struct_ov003_0216c00c_8*)currentMap)->baseMusicIndex_d_0_;
        PlayMusic_0209c3b4((struct Struct_0209c3b4_2*)&gMusicManager_02109bf4, musicIndex);
        SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 0x7f, 0);
        if (*(unsigned char*)(reception + 0x1000 + 0x3e9) != 0) {
            *(int*)(messageWindow + 0x998) = 1;
            func_ov003_0216d8d4(reception, 0x4b, -1, -1, -1);
            *(short*)(reception + 6) = 0x62;
            return;
        }
        *(int*)(messageWindow + 0x998) = 1;
        func_ov003_0216d8d4(reception, 0x33, -1, -1, -1);
        unsigned char canvassedCount = *(unsigned char*)(reception + 0x1000 + 0x3ee);
        if (canvassedCount == 0) {
            *(short*)(reception + 6) = 9;
            goto phase2;
        }
        if (canvassedCount < 3) {
            inline_ov003_0216c00c_8(inline_ov003_0216c00c_4(zone), 0);
            *(short*)(reception + 6) = 0xa;
        } else {
            inline_ov003_0216c00c_8(inline_ov003_0216c00c_4(zone), 0);
            *(short*)(reception + 6) = 0xb;
        }
    }

phase2:;
    step = *(short*)(reception + 6);
    if (step == 0x12c) {
        if (*(int*)(messageWindow + 0x9a0) != 0) return;
        *(int*)(messageWindow + 0x998) = 1;
        if (GetMessageChoice_020457e0(messageWindow) == 1) {
            func_ov003_0216d8d4(reception, 0x32, -1, -1, -1);
            *(short*)(reception + 6) = 0x63;
        } else {
            ResetSaveProgress_020a9ea4((SaveProgress_020a9ea4*)(reception + 0xc + 0x1400));
            func_ov003_0216d8d4(reception, 0xc8, -1, -1, -1);
            *(short*)(reception + 6) = 0x12e;
            SetGlobalFlags_020466e4((unsigned int*)globalFlags, 0x80);
        }
        return;
    } else if (step == 0x12e) {
        *(unsigned char*)(messageWindow + 0x1000 + 0x9ae) = 0;
        *(unsigned char*)(reception + 0x1000 + 0x3ec) |= 4;
        BackgroundLoader::AddLockGlobal();
        if (UpdateSaveProgress_020aad1c((int)(reception + 0xc + 0x1400), (int)g_fileScratchSpace, 8, 0) == 1) {
            *(unsigned char*)(reception + 0x1000 + 0x3ec) &= ~4;
            func_ov003_0216d8d4(reception, 0xc9, -1, -1, -1);
            *(short*)(reception + 6) = 0x12f;
            BackgroundLoader::RemoveLockGlobal();
        }
        return;
    } else if (step == 0x12f) {
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x80);
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        func_ov003_0216d8d4(reception, 0x30, -1, -1, -1);
        *(short*)(reception + 6) = 5;
        return;
    } else if (step == 0x130) {
        func_ov003_0216d8d4(reception, 0x30, -1, -1, -1);
        *(short*)(reception + 6) = 5;
        return;
    } else if (step == 0xd) {
        *(short*)(reception + 8) = 0;
        *(unsigned char*)(reception + 0x1000 + 0x3ec) |= 1;
        struct Struct_0203d028_3* currentLeader = (Struct_0203d028_3*)((GameState*)gameState)->GetUnknownGameObject();
        if (currentLeader != 0) {
            DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        }
        *(unsigned char*)(reception + 0x1000 + 0x3e9) = 1;
        *(short*)(reception + 6) = 0xe;
        return;
    } else if (step == 0xe) {
        ((SafeAllocator*)(reception + 0x2e8 + 0x1000))->ResetAllocatorPointer();
        void* chrBlock = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0xc800);
        ((SafeAllocator*)(reception + 0x2e8 + 0x1000))->CreateTypeA(chrBlock, 0xc800);
        ((SafeAllocator*)(reception + 0x2e8 + 0x1000))->Reset();
        unsigned int chrFileSize;
        void* chrFileData = LoadFileIntoNewAllocation(gLegacyBossGiftModelPath_ov003_021801e0, &(*(SafeAllocator*)(reception + 0x2e8 + 0x1000)), &chrFileSize);
        if (chrFileData == 0) {
            *(short*)(reception + 6) = 0xf;
            return;
        }
        struct TextureVRAMArea_0203d028* textureArena = (struct TextureVRAMArea_0203d028*)((char (*)[0x70])gameResources->unknown_2cc_)[0x1c];
        ((TextureArena*)(textureArena))->Reset();
        ((TextureArena*)((char*)textureArena))->Restore();
        struct ObjectArchiveLoadInfo loadInfo;
        loadInfo.unk_0 = 0;
        loadInfo.unk_14 = 0;
        loadInfo.unk_18 = 0;
        loadInfo.packageID = 0;
        loadInfo.unk_10 = 0;
        loadInfo.allocator = (SafeAllocator*)(reception + 0x2e8 + 0x1000);
        loadInfo.fileData = chrFileData;
        loadInfo.unk_8 = chrFileSize;
        ((Object3D*)(reception + 0x33c + 0x1000))->LoadFromCHRArchive(&loadInfo);
        ((TextureArena*)((char*)textureArena))->Save();
        *(unsigned char*)(reception + 0x1000 + 0x3e8) = 1;
        ((Object3D*)(reception + 0x33c + 0x1000))->MaybeSetRegularAnimation(gLegacyBossGiftAnimationName_ov003_021801f8, 1);
        struct Struct_0203d028_3* currentLeader = (Struct_0203d028_3*)((GameState*)gameState)->GetUnknownGameObject();
        SetObject3DPositionFromVector_02059f38((Struct_02059cfc_2*)(reception + 0x33c + 0x1000), (Struct_02059cfc_3*)((char*)currentLeader + 0x44));
        ((Object3D*)(reception + 0x33c + 0x1000))->SetScale(&((Object3D*)currentLeader)->GetScale());
        SetBrightness(gameResources, 0, 0xa);
        *(short*)(reception + 6) = 0xf;
        return;
    } else if (step == 0xf) {
        if (IsBrightnessTransitionActive(gameResources) != 0) return;
        ((Object3D*)(reception + 0x33c + 0x1000))->AdvanceEffects();
        if (((Object3D*)(reception + 0x33c + 0x1000))->HasAnimationStopped() == 0) return;
        void* chrBlock = ((SafeAllocator*)(reception + 0x2e8 + 0x1000))->GetSignedAllocator();
        if (chrBlock != 0) {
            ((SafeAllocator*)(reception + 0x2e8 + 0x1000))->Destroy();
            func_02012da4(&gMainHeap_02114e20, chrBlock);
        }
        *(unsigned char*)(reception + 0x1000 + 0x3e8) = 0;
        void* legacyBossGift = *(void**)((char*)gameResources + 0x3b48);
        *(int*)(messageWindow + 0x998) = 1;
        int bossID = func_ov017_021b1fa8(legacyBossGift);
        int level = func_ov017_021b1fb0(legacyBossGift);
        func_ov003_0216d8d4(reception, 0x4f, bossID + 0x64, level, -1);
        *(short*)(reception + 6) = 0x10;
        return;
    } else if (step == 0x10) {
        if (*(int*)(messageWindow + 0x998) != 0) return;
        SetBrightness(gameResources, -16, 0x1e);
        *(short*)(reception + 6) = 0x11;
        return;
    } else if (step == 0x11) {
        if (IsBrightnessTransitionActive(gameResources) != 0) return;
        struct Struct_0203d028_3* currentLeader = (Struct_0203d028_3*)((GameState*)gameState)->GetUnknownGameObject();
        int i;
        for (i = 0; i < 4; i++) {
            if (i == *(short*)((char*)currentLeader + 4)) {
                Struct_ov009_0218aa28 position = *(Struct_ov009_0218aa28*)((char*)currentLeader + 0x44);
                Struct_ov009_0218aa28 rotation = *(Struct_ov009_0218aa28*)((char*)currentLeader + 0x50);
                position.unknown_8_ -= 0x1800;
                SetObject3DPositionFromVector_02059f38((Struct_02059cfc_2*)currentLeader, (Struct_02059cfc_3*)&position);
                SetFacingInstantly_02033874((Struct_02033834*)currentLeader, 0x323d);
            } else {
                void* partyMember = ((GameState*)gameState)->GetPartyMemberByIndex(i);
                if (partyMember != 0) {
                    ((Object3D*)partyMember)->MakeVisible();
                }
            }
        }
        SetBrightness(gameResources, 0, 0x1e);
        *(short*)(reception + 6) = 0x12;
        return;
    } else if (step == 0x12) {
        void* zone = GetZone3D_02012fe4();
        int musicIndex = (*(struct Struct_ov003_0216c00c_8**)((char*)zone + 8))->baseMusicIndex_d_0_;
        PlayMusic_0209c3b4((struct Struct_0209c3b4_2*)&gMusicManager_02109bf4, musicIndex);
        SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 0x7f, 0);
        if ((unsigned int)GetTreasureMapCount_02011804((GameState*)gameState) >= 0x63) {
            *(short*)(reception + 6) = 0x13;
            char* messageWindowForMapLimit = (char*)GetMessageWindow_020421a0();
            *(int*)(messageWindowForMapLimit + 0x998) = 1;
            func_ov003_0216d8d4(reception, 0x72, -1, -1, -1);
            *(int*)(messageWindow + 0x2c8) = 1;
        } else {
            void* gameResources = GetGameResources();
            struct Struct_0203d028_3* legacyBossGift = *(struct Struct_0203d028_3**)((char*)gameResources + 0x3000 + 0xb48);
            struct {
                unsigned char unknown_0_;
                char unknown_1_;
                struct TreasureMapMetadata unknown_2_[99];
            } treasureMaps;
            GetTreasureMaps_020ac760(&treasureMaps);
            unsigned char mapCount = treasureMaps.unknown_0_;
            struct TreasureMapMetadata* newMap = &treasureMaps.unknown_2_[mapCount];
            VectorizedMemset(newMap, 0, sizeof(struct TreasureMapMetadata));
            int bossID = func_ov017_021b1fa8(legacyBossGift);
            int level = func_ov017_021b1fb0(legacyBossGift);
            newMap->InitialiseAsLegacyBossMap(bossID, level);
            void* discoveredBy = func_ov017_021b1fb8(legacyBossGift);
            VectorizedInvertedMemcpy(discoveredBy, (char*)newMap + 1, 8);
            treasureMaps.unknown_0_ += 1;
            SetTreasureMaps_020ac734(&treasureMaps);
            *(short*)(reception + 6) = 0xc;
        }
        return;
    } else if (step == 0x13) {
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        if (*(int*)(messageWindow + 0x998) != 0) return;
        int choice = GetMessageChoice_020457e0(messageWindow);
        if (choice == 0) {
            *(short*)(reception + 6) = 0xc;
            return;
        }
        if (choice != 1) return;
        void* gameResources = GetGameResources();
        struct Struct_0203d028_3* legacyBossGift = *(struct Struct_0203d028_3**)((char*)gameResources + 0x3000 + 0xb48);
        char mapView[0x28];
        VectorizedMemset(mapView, 0, 0x28);
        mapView[7] = 0;
        mapView[0x13] = 0;
        mapView[6] = 0;
        *(int*)(mapView + 0x20) = -1;
        mapView[0] = 2;
        mapView[1] = (char)func_ov017_021b1fa8(legacyBossGift);
        mapView[2] = (char)func_ov017_021b1fb0(legacyBossGift);
        *(short*)(mapView + 4) = 0;
        mapView[6] = 1;
        void* discoveredBy = func_ov017_021b1fb8(legacyBossGift);
        strcpy(mapView + 7, (char*)discoveredBy);
        SetTreasureMapRequest_02011818(gameState, (Struct_02011818*)mapView);
        const char* lvText = GetGameString((eGameString)(1011));
        int level = func_ov017_021b1fb0(legacyBossGift);
        char levelText[0x20];
        sprintf(levelText, gLevelTextFormat_ov003_021801fc, lvText, level);
        func_02011ab8((char*)gameState);
        short id = (short)(func_ov017_021b1fa8(legacyBossGift) + 0x45);
        const char* var140 = GetGameString((eGameString)(id));
        char buffer[0x40];
        sprintf(buffer, gLegacyBossMapNameFormat_ov003_02180201, var140, levelText);
        SetTreasureMapRequestName_02011a74((char*)gameState, 0, buffer);
        func_ov017_021a9ff0(1);
        *(short*)(reception + 6) = 0x14;
        return;
    } else if (step == 0x14) {
        void* gameResources = GetGameResources();
        void* menuTask = *(void**)((char*)gameResources + 0x3000 + 0xb4c);
        if (*((unsigned char*)menuTask + 2) == 0) {
            *(short*)(reception + 6) = 0xc;
        }
        return;
    } else if (step == 0x63) {
        if (*(int*)(messageWindow + 0x9a0) != 3) return;
        *(int*)(messageWindow + 0x998) = 1;
        func_ov003_0216d8d4(reception, 0x29, -1, -1, -1);
        *(short*)(reception + 6) = 0;
        *(short*)(reception + 4) = 2;
        *(short*)(reception + 6) = 0;
        return;
    } else if (step == 0x62) {
        if (*(int*)(messageWindow + 0x9a0) != 0 || *(int*)(messageWindow + 0x998) != 0) return;
        ResetMessageWindow_02043204(messageWindow);
        *(short*)(reception + 4) = 7;
        *(short*)(reception + 6) = 0;
    }
}
#endif
