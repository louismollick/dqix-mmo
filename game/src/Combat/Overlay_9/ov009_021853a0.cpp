#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Graphics/TextureArena.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

#if defined(jpn)
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include <globaldefs.h>
#include <std_library_functions.h>
#include "Memory/SafeAllocator.h"
#include "Resource/CharacterCreationUI.h"
#include "Combat/MapDisplay.h"
#include "World/Object3D.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "NitroSDK/Graphics.h"
#include "Filesystem/FileIO.h"
#include "Filesystem/GPC.h"
#include "Resource/Brightness.h"
#include "Input/Input.h"
#include "NitroSDK/ColorEffects.h"
#include "Util/Random.h"

struct CompanionCreationMenu_ov009_021842a0;
struct GlobalFlags_02038598_4;
struct MessageWindow_02045cac;
struct BGLayer_0204b010;
struct BGLayer_02020cb8_3;
struct TextWindowManager_0205d048;
struct TextWindowManager_0205d81c;
struct Struct_ov009_02184a18;
struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274;
struct TextWindowManager_0205d2bc;
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct PacEntry_02020aec;
struct PacEntry_02020cb8_4;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;
struct BGLayer_02020cb8_6;
struct BGLayer_0204af14;
struct Struct_02000c9c_8;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
struct Struct_0201099c_3;
struct TextureVRAMArea_0203d028;
struct GameResources;
struct Camera_0202e5c0;
struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;
struct SoundEffectManager_02108760;
struct Struct_0205c570;
struct TextWindowManager_0205da38;
struct TextWindowManager_0205d6a0;
struct ItemTable_0201099c_10;
struct SpellTable_0201099c_18;
struct MusicManager_02109bf4_4;
struct Struct_ov009_02188454;
struct KeyMenuCursor_0205bef8;
struct MenuCursor_0205ba68;
struct MenuCursor_0205bacc;
struct MenuCursor_0205bb04;
struct MenuCursor_0205bb84;

struct StringTable_0201099c_14 {
    char unknown_0_[0x18];
};

struct TextWindowManager_0205cfd4 {
    char unknown_0_[0xbc];
};

struct Struct_ov006_02158478 {
    char unknown_0_[0xe0];
};

struct KeyMenuCursor_0205bef8 {
    int unknown_0_[0x10];
};

struct Struct_ov009_021847c4 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
};

struct Struct_ov009_021842a0_2 {
    SafeAllocator unknown_0_[8];
    SafeAllocator* unknown_b4_;
    SafeAllocator* pArchiveAllocators_b8_;
    char unknown_c8_[0x18];
    StringTable_0201099c_14 stringList_e0_;
    void* unknown_f8_;
    char bannedWordChecker_fc_[0x20];
    BGLayer_02020cb8 unknown_138_[6];
    TextWindowManager_0205cfd4 unknown_1f8_[2];
    Struct_ov006_02158478 unknown_370_[1];
    Struct_ov006_02158478 unknown_450_[4];
    void* unknown_7d0_;
    void* unknown_7d4_;
    void* unknown_7d8_;
    void* unknown_7dc_;
    void* unknown_7e0_;
    void* unknown_7e4_;
    void* unknown_7e8_;
    void* unknown_7ec_;
    void* unknown_7f0_[2];
    void* pShownModel_7f8_;
    void* unknown_7fc_;
    int unknown_800_;
    int targetFacing_804_;
    char unknown_808_[0x70];
    Object3D wingsModel_878_;
    char camera_924_[0x2c8];
    KeyMenuCursor_0205bef8 unknown_bec_;
    Struct_ov009_021847c4 unknown_c2c_;
    short cursorX_c4c_;
    short cursorY_c4e_;
    short cursorWidth_c50_;
    short cursorHeight_c52_;
    short unknown_c54_;
    short unknown_c56_;
    signed char step_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[2];
    int loadTaskIds_c5c_[3];
    char textureArena_c68_[0x70];
    Object3D effectModel_cd8_;
    unsigned char unknown_d84_;
    unsigned char unknown_d85_;
    char unknown_d86_[2];
    void* pMemberData_d88_;
    int unknown_d8c_;
    int unknown_d90_;
    unsigned char loadState_d94_;
    unsigned char isCompanion_d95_;
    short unknown_d96_;
    short fadeTicks_d98_;
    char unknown_d9a_[2];
    unsigned int flags_d9c_;
    signed char unknown_da0_[2];
    unsigned char unknown_da2_;
    unsigned char gender_da3_;
    unsigned char unknown_da4_[2];
    unsigned char unknown_da6_[2];
    unsigned char unknown_da8_[2];
    unsigned char unknown_daa_[2];
    unsigned char unknown_dac_[2];
    unsigned char unknown_dae_[2];
    char unknown_d74_[2][11];
    unsigned char unknown_d8a_[2];
    unsigned char unknown1_d8c_;
    unsigned char unknown_d8d_;
    unsigned char unknown_db6_;
    char unknown_d8f_;
};

struct Struct_ov009_021847c4_2 { int unknown_0_, unknown_4_, unknown_8_, unknown_c_, unknown_10_, unknown_14_, unknown_18_, unknown_1c_; };

struct Struct_ov009_0218aafc { char unknown_0_[5]; };

struct Struct_ov009_021847ec {
    char unknown_18_[0xc];
    int unknown_24_;
    short unknown_28_;
    unsigned short unknown_12_;
    int unknown_14_[2];
    int unknown_1c_;
};

struct Struct_ov009_02185888 {
    char unknown_0_[0x12];
    short unknown_12_;
    int unknown_14_[2];
    int unknown_1c_;
};

struct Struct_ov006_02158478_2 {
    char unknown_0_[0xc5];
    unsigned char unknown_c5_;
};

struct Struct_ov009_02184a18_2 {
    char unknown_0_[4];
    int unknown_4_[0x14];
    int unknown_54_[0x10];
    unsigned char unknown_94_[4];
};

struct Struct_02081870_2 {
    Struct_ov009_02184a18_2 unknown_0_;
    char unknown_98_[0xbc - 0x98];
};

struct Struct_ov009_021842a0_3 {
    char unknown_0_[(0x1bc)];
    Struct_02081870_2 unknown_1f8_[2];
    char unknown_370_[0x7f8 - 0x370];
    void* unknown_7f8_;
    void* unknown_7fc_;
    char unknown_800_[0x878 - 0x800];
    Object3D unknown_878_;
    char unknown_924_[0x2c8];
    char unknown_bec_[0xc58 - 0xbec];
    signed char unknown_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[0xcd8 - 0xc5a];
    Object3D unknown_cd8_;
    unsigned char unknown_d84_;
    unsigned char unknown_d85_;
    char unknown_d86_[0xd9c - 0xd86];
    unsigned int unknown_d9c_;

    void inline_ov009_021842a0();
};

typedef void (Struct_ov009_021842a0_3::*Type_02000c9c_2)();

struct Struct_ov008_0218b340 {
    Type_02000c9c_2 unknown_0_[13];
};

struct Struct_ov009_02185c58 {
    unsigned int unknown_0_0_ : 12;
    unsigned int unknown_1_4_ : 19;
    unsigned int unknown_3_7_ : 1;
    void* unknown_4_;
    void* unknown_8_;
    void* unknown_c_;
    unsigned short unknown_10_;
    short unknown_12_;
    int unknown_14_[2];
    SafeAllocator* unknown_1c_;
};

struct Struct_ov003_021594c4 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char screenBlockCount_1d_;
    char unknown_1e_[2];
};

struct Struct_ov009_02184e58 {
    char unknown_0_[0xc];
    void* pIndexBuffer_c_;
};

struct Struct_ov009_021842a0_4 {
    SafeAllocator unknown_0_[9];
    char unknown_b4_[0x138 - 0xb4];
    Struct_ov003_021594c4 unknown_138_[6];
    char unknown_1f8_[0xc58 - 0x1f8];
    signed char unknown_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[0xd90 - 0xc5a];
    int unknown_d90_;
    unsigned char unknown_d94_;
    unsigned char unknown_d95_;
    char unknown_d96_[0xd9c - 0xd96];
    unsigned int unknown_d9c_;
    char unknown_da0_[0xdb6 - 0xda0];
    unsigned char unknown_db6_;
};

struct Struct_ov009_02184e58_2 {
    SafeAllocator allocators_0_[2];
    char unknown_28_[0xfc - 0x28];
    Struct_ov003_021594c4 bgLayers_fc_[5];
    char unknown_19c_[0xc1c - 0x19c];
    signed char step_c1c_;
    unsigned char unknown_c1d_;
    char unknown_c1e_[0xd54 - 0xc1e];
    int loadTaskId_d54_;
    unsigned char loadState_d58_;
    unsigned char isCompanion_d59_;
    char unknown_d5a_[0xd60 - 0xd5a];
    unsigned int flags_d60_;
    char unknown_d64_[0xd8f - 0xd64];
    unsigned char isMetadataPass_d8f_;
};

struct Struct_ov009_021842a0_5 {
    char unknown1_0_[0xc1c];
    signed char unknown_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[0xd9c - 0xc5a];
    unsigned int unknown_d9c_;
    signed char unknown_da0_[2];
    unsigned char unknown_da2_;
    unsigned char unknown_da3_;
};

struct Struct_ov006_02158478_3 {
    char unknown_0_[4];
    Struct_ov003_021594c4* unknown_4_;
    char unknown_8_[0xe0 - 8];
};

struct Struct_ov009_02185634_3 {
    char unknown_0_[0x98];
    Struct_ov003_021594c4* pBGLayers_98_;
    char unknown_9c_[0xb2 - 0x9c];
    unsigned char bgLayerCount_b2_;
    char unknown_b3_[0xbc - 0xb3];
};

struct Struct_ov008_02184a4c_8 { char unknown_0_[0x28]; };

struct Struct_ov009_02185634_4 { signed char unknown_0_[10]; };

struct Struct_ov009_02185634_5 {
    char unknown_0_[0x3c];
    void* pSpriteList_3c_;
    Struct_ov008_02184a4c_8* pMetatiles_40_;
    char unknown_44_[0x4c - 0x44];
    short metatileCount_4c_;
    char unknown_4e_[2];
    unsigned char isSubScreen_50_;
    void inline_ov009_02185634(unsigned char arg0) { isSubScreen_50_ = arg0; }
    void inline_ov009_02185634_2(Struct_ov008_02184a4c_8* arg0, short arg1)
    {
        pMetatiles_40_ = arg0;
        metatileCount_4c_ = arg1;
    }
};

struct Struct_ov009_02185634 {
    short unknown_0_;
    short unknown_2_;
    short unknown_4_;
    short unknown_6_;
    short unknown_8_;
    short unknown_a_;
    short unknown_c_;
    short weaponItemId_e_;
    short unknown_10_;
    short unknown_12_;
    unsigned char gender_14_0_ : 1;
    unsigned char skinColor_14_1_ : 3;
    unsigned char eyeColor_14_4_ : 4;
    unsigned char hairColor_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
    short unknown_16_;
    short widthScale_18_;
    short heightScale_1a_;
};

struct Struct_ov008_02187f6c_3 {
    char unknown_0_[0x488];
    Struct_ov009_02185634 appearance_488_;
    char unknown_4a4_[0x568 - 0x4a4];
    short objectIndex_568_;
};

struct Struct_ov009_0218aa40 { short itemIds_0_[10]; };

struct Struct_ov003_02154af4_3 {
    char unknown_0_[0x800];
    char unknown_800_[0xc58 - 0x924];
};

struct Struct_ov009_02185634_2 {
    char unknown_0_[4];
    void* pKeyList_4_;
};

struct Struct_ov009_021842a0_6 {
    SafeAllocator unknown_0_[8];
    SafeAllocator* unknown_b4_;
    char unknown_a4_[0xa8 - 0xa4];
    char unknown_c8_[0xc0 - 0xa8];
    char unknown_e0_[0xd8 - 0xc0];
    int unknown_d8_;
    char unknown_dc_[0xee - 0xdc];
    short unknown_ee_;
    char unknown_f0_[0xf8 - 0xf0];
    SafeAllocator* unknown_f8_;
    Struct_ov003_021594c4 unknown_138_[6];
    Struct_ov009_02185634_3 unknown_1f8_;
    Struct_ov009_02185634_3 unknown_2b4_;
    Struct_ov006_02158478_3 unknown_370_[1];
    Struct_ov006_02158478_3 unknown_450_[4];
    void* unknown_7d0_;
    void* unknown_7d4_;
    Struct_ov009_02185634_5* unknown_7d8_;
    Struct_ov008_02184a4c_8* unknown_7dc_;
    void* unknown_7e0_;
    Struct_ov009_02185634_5* unknown_7e4_;
    Struct_ov008_02184a4c_8* unknown_7e8_;
    void* unknown_7ec_;
    void* unknown_7f0_[2];
    void* unknown_7f8_;
    void* unknown_7fc_;
    char unknown1_800_[0x808 - 0x800];
    char unknown_808_[0x878 - 0x808];
    char unknown_878_[0x924 - 0x878];
    char unknown_800_[0xc58 - 0x924];
    signed char unknown_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[0xc68 - 0xc5a];
    char unknown_c68_[0xd88 - 0xc68];
    Struct_ov008_02187f6c_3* unknown_d88_;
    char unknown_d8c_[0xd90 - 0xd8c];
    int unknown_d90_;
    unsigned char unknown_d94_;
    unsigned char unknown_d95_;
    char unknown_d96_[0xd9c - 0xd96];
    unsigned int unknown_d9c_;
    char unknown_da0_[0xda2 - 0xda0];
    unsigned char unknown_da2_;
    unsigned char unknown_da3_;
    unsigned char unknown_da4_[2];
    unsigned char unknown_da6_[2];
    unsigned char unknown_da8_[2];
    unsigned char unknown_daa_[2];
    unsigned char unknown_dac_[2];
    unsigned char unknown_dae_[2];
    char unknown_d74_[0xb];
    char unknown_d7f_[0xb];
    char unknown_d8a_;
    char unknown_d8b_;
};

enum Enum_ov009_02185634 { Enum_ov009_02185634_3072 = 0xc00 };

enum Enum_ov009_02185634_B { Enum_ov009_02185634_B_48 = 0x30 };

struct Struct_ov009_021863d0 {
    char unknown_0_[0xc12];
    unsigned char isLoading_c12_;
};

struct Struct_ov005_0215840c_2 { char unknown_0_[0x3c]; char name_3c_[1]; };

struct Struct_ov009_0218742c_7 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
    void inline_ov009_0218742c_3(int arg0) { unknown_0_0_ = arg0; }
};

struct Struct_01ff8b48_28 { char unknown_0_[32]; };

struct Struct_ov009_0218742c_9 {
    Struct_ov009_0218742c_7 stats_0_[4];
    char unknown_10_[0x5c];
    unsigned short maxHP_6c_;
    unsigned short maxMP_6e_;
    unsigned short attack_70_;
    unsigned short defense_72_;
    char unknown_74_[0xc4];
    int experience_138_[13];
    unsigned short levels_16c_[20];
    Struct_01ff8b48_28 equipment_194_[7];
    char unknown_274_[0x214];
    short equippedItems_488_[0x71];
    unsigned char color_56a_;
    char unknown_56b_[0x34d];
    int vocation_950_;
};

struct Struct_ov009_0218742c { char unknown_0_[0x14c]; Struct_ov009_0218742c_7 unknown_14c_[5]; char unknown_160_[0xdc]; };

struct Struct_ov009_0218742c_2 { char unknown_0_[0x3c]; char unknown_3c_[0x18]; };

struct Struct_ov009_0218742c_3 { unsigned short spellId_0_; unsigned short level_2_; };

struct Struct_ov009_0218742c_4 { char unknown_0_[0x10c]; Struct_ov009_0218742c_3 spellsByVocation_10c_[13][20]; char unknown_51c_[0x34]; };

struct Struct_ov009_0218742c_5 {
    void* pSelectedKey_0_;
    char unknown_4_[0x1a];
    unsigned char unknown_1e_;
    char unknown_1f_;
    unsigned char unknown_20_;
    void inline_ov009_0218742c(unsigned char arg0) { unknown_1e_ = arg0; }
    void inline_ov009_0218742c_2(unsigned char arg0) { unknown_20_ = arg0; }
};

struct Struct_ov009_0218742c_6 {
    char unknown_0_[0xa0]; Struct_ov009_0218742c_5* unknown_a0_;
    char unknown_a4_[4]; char unknown_a8_[0xd4];
    char subScreenBGLayer_1b8_[0xfc]; char subWindowManager_2b4_[0x9a5];
    unsigned char subStep_c59_;
    char unknown_c1e_[0x12a];
    signed char choiceIndex_d84_;
    char unknown_d85_[3]; Struct_ov009_0218742c_9* pMemberData_d88_;
    char unknown_d8c_[9]; unsigned char isCompanion_d95_;
    char unknown_d96_[6]; unsigned int flags_d9c_;
    char unknown_da0_[2]; unsigned char vocation_da2_; unsigned char gender_da3_;
    char unknown_da4_[4]; unsigned char eyeColors_da8_[1];
};

struct Struct_ov009_0218742c_8 { char unknown_0_[0x6174]; unsigned char isHeroCreated_63d4_; };

struct Struct_ov009_0218aac8 { unsigned char itemSlot_0_; unsigned char equipmentSlot_1_; unsigned char unknown_2_[5]; };

struct Struct_ov009_02187b34 {
    short equippedItems_0_[10];
    unsigned char unknown_14_[4];
    short widthScale_18_;
    short heightScale_1a_;
};

struct Struct_ov005_0215840c_3 {
    char unknown_0_[0x488];
    Struct_ov009_02187b34 unknown_488_;
};

struct Struct_ov009_02187b34_2 {
    SafeAllocator* pAllocator_0_;
    const char* pFileName_4_;
    unsigned char taskIndex_8_;
};

struct Struct_ov009_0218aa98 {
    Struct_ov009_02187b34_2 entries_0_[4];
};

struct Struct_ov009_0218aa28 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

struct Struct_ov009_021842a0_7 {
    char unknown_0_[(0xa0)];
    SafeAllocator* unknown_b4_;
    SafeAllocator* unknown_b8_;
    char unknown_bc_[(0xc0-0xa8)];
    char unknown_e0_[0x18];
    char unknown_f8_[(0x7bc-0xd8)];
    void* unknown_7f8_;
    void* unknown_7fc_;
    int unknown_800_;
    int unknown_804_;
    char unknown_808_[0x70];
    Object3D unknown_878_;
    char unknown_924_[0x2c8];
    char unknown_bec_[0xc58 - 0xbec];
    signed char unknown_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[2];
    int unknown_c5c_[3];
    char unknown_c68_[0x70];
    Object3D unknown_cd8_;
    unsigned char unknown_d84_;
    unsigned char unknown_d85_;
    char unknown_d86_[2];
    Struct_ov005_0215840c_3* unknown_d88_;
    char unknown_d8c_[0xd96 - 0xd8c];
    short unknown_d96_;
    short unknown_d98_;
    char unknown_d9a_[2];
    unsigned int unknown_d9c_;
    signed char unknown_da0_[2];
    unsigned char unknown_da2_;
    unsigned char unknown_da3_;
};

struct Struct_ov009_021842a0_8 {
    char unknown_0_[0x7bc];
    Struct_ov009_021863d0* unknown_7f8_;
    Struct_ov009_021863d0* unknown_7fc_;
    char unknown_800_[0xd88 - 0x800];
    Struct_ov005_0215840c_3* unknown_d88_;
    char unknown_d8c_[0xd9c - 0xd8c];
    unsigned int unknown_d9c_;
    signed char unknown_da0_[2];
    unsigned char unknown_da2_;
    unsigned char unknown_da3_;
    unsigned char unknown_da4_[2];
};

struct Struct_ov009_021885b8 {
    unsigned char unknown_0_[0x568];
    short unknown_568_;
};

struct Struct_ov009_021842a0_9 {
    char unknown_0_[0x7bc];
    void* unknown_7f8_;
    void* unknown_7fc_;
    int unknown_800_;
    int unknown_804_;
    char unknown_808_[0xd9c - 0x808];
    unsigned int unknown_d9c_;
};

struct Struct_ov009_02187b34_3 {
    short equippedItems_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char skinColor_14_1_ : 3;
    unsigned char eyeColor_14_4_ : 4;
    unsigned char hairColor_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
    short unknown_16_;
    short widthScale_18_;
    short heightScale_1a_;
};

struct Struct_ov005_0215840c_4 {
    char unknown_0_[0x488];
    Struct_ov009_02187b34_3 appearance_488_;
};

struct Struct_ov009_0218a9bc {
    signed char unknown_0_[10];
};

struct Struct_ov009_02187b34_4 {
    short unknown_0_[10];
    unsigned char unknown_14_0_ : 1;
    unsigned char unknown_14_1_ : 3;
    unsigned char unknown_14_4_ : 4;
    unsigned char unknown_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
    short unknown_16_, unknown_18_, unknown_1a_;
};

struct Struct_ov005_0215840c_5 { char unknown_0_[0x488]; Struct_ov009_02187b34_4 unknown_488_; };

struct Struct_ov009_02189854 {
    int unknown_0_, unknown_4_, unknown_8_, unknown_c_, unknown_10_, unknown_14_, unknown_18_, unknown_1c_;
};

struct Struct_ov009_02189854_2 {
    unsigned char unknown_0_[0xbb0];
    unsigned char unknown_bec_[12];
    int unknown_bf8_;
    unsigned char unknown_bfc_[0xc2c - 0xbfc];
    Struct_ov009_02189854 unknown_c2c_;
    short unknown_c4c_, unknown_c4e_, unknown_c50_, unknown_c52_;
    unsigned char unknown_c54_[4];
    signed char unknown_c58_;
    unsigned char unknown_c59_[0xd9c - 0xc59];
    unsigned int unknown_d9c_;
};

struct Struct_ov009_0218ad0c_2 {
    unsigned short unknown_0_0_ : 1;
    unsigned short unknown_0_1_ : 4;
    unsigned short unknown_0_5_ : 11;
};

struct Struct_ov009_0218ad0c_1 {
    unsigned int unknown_0_0_ : 12;
    unsigned int unknown_1_4_ : 20;
    Struct_ov009_0218ad0c_2* unknown_4_;
    char* unknown_8_;
    char* unknown_c_;
    short unknown_10_;
};

struct Struct_ov009_0218ad0c {
    unsigned char unknown_0_[0xdc];
    Struct_ov009_0218ad0c_1 unknown_dc_;
    unsigned char unknown_f0_[0xd60 - 0xf0];
    unsigned int unknown_d60_;
    unsigned char unknown_d64_[3];
    unsigned char unknown_d67_;
    unsigned char unknown_d68_[0xc];
    char unknown_d74_[2][11];
};

extern "C" unsigned int* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void func_020de848(void* arg0);
extern "C" void func_ov009_02185850(struct Struct_ov009_021847ec* arg0);
extern "C" void InitTextWindowManager_0205cfd4(TextWindowManager_0205cfd4* windowManager);
extern "C" void InitTextWindow_0204c684(Struct_ov006_02158478* textWindow);
extern "C" void InitKeyMenuCursor_0205bef8(KeyMenuCursor_0205bef8*);
extern "C" void func_ov009_021847c4(struct Struct_ov009_021847c4_2 *arg0);
extern "C" int FindFontGlyphIndex_020424e4(int text, int font);
extern "C" int func_ov009_02185888(Struct_ov009_02185888* arg0);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" void DestroyCharacterModel_ov023_021e4f18(void* characterModel);
extern "C" int GetMessageWindow_020421a0();
extern "C" void ClearMessageGlyphs_02045cac(struct MessageWindow_02045cac* window);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void* GetSpriteTextManager_0203bd14();
extern "C" void func_0203c4c4(char* arg0);
extern "C" void ResetTextWindowManager_0205d048(struct TextWindowManager_0205d048* windowManager);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" int func_ov009_02185c58(Struct_ov009_02185c58* arg0);
extern "C" void UpdateFollowCamera_020a20d8(void* camera);
extern "C" Struct_ov006_02158478_2* GetCursorTextWindow_0205d8c4(TextWindowManager_0205d81c* windowManager);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char* textWindow);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void* cursor, int index);
extern "C" int UpdateTextWindowManager_0205d0e0(Struct_02081870_2* windowManager, unsigned int ticks);
extern "C" void UpdateCharacterModelLoad_ov023_021e5020(void* characterModel);
extern "C" void func_ov009_021893c4(Struct_ov009_021842a0_9* arg0, unsigned int arg1);
extern "C" void ShowNextCompanionModel_ov009_02188454(Struct_ov009_021842a0_8* arg0);
extern "C" void func_ov009_021885b8(Struct_ov009_02184a18* arg0);
extern "C" void func_ov009_02184d70(void* arg0);
extern "C" int func_ov009_02185ed8(unsigned int* arg0);
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0*);
extern "C" void DrawTextWindows_0205d228(TextWindowManager_0205d228*);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274*);
extern "C" void func_ov023_021da274(void*);
extern "C" void func_ov023_021da770(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void func_ov023_021da9b4(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void DrawCharacterModel_ov023_021e5628(void*, void*);
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc*);
extern "C" void BuildCompanionCreationStepBG_ov009_02184e58(Struct_ov009_02184e58_2* menu);
extern "C" void func_ov023_021d9a6c(char*);
extern "C" void func_ov023_021d9d34(char*);
extern "C" void func_ov023_021d9e60(char*);
extern "C" void func_ov023_021da1dc(unsigned char*);
extern "C" int func_0200fb08(Struct_02000c9c_8* arg0);
extern "C" GameResources* GetResources_0200fb8c(int*);
extern "C" void LoadItemTableByIds_020de9a4(void* itemTable, SafeAllocator* allocator, void* fileData, unsigned int fileSize, const void* itemIds, int itemIdCount);
extern "C" void InitCharacterModel_ov023_021e4e8c(void* characterModel);
extern "C" void CreateCharacterModelAllocators_ov023_021e4f64(void* characterModel, SafeAllocator* allocator);
extern "C" void InitCharacterModelTextureArenas_ov023_021e4fd8(void* model);
extern "C" void SetCharacterModelItemTable_ov023_021e6198(void* model, int itemTable);
extern "C" void InitFollowCamera_020a2010(void* storage);
extern "C" void SetCameraEye_0202e5c0(Camera_0202e5c0* camera, int x, int y, int z);
extern "C" void SetCameraTarget_0202e5c8(unsigned char* camera, int x, int y, int z);
extern "C" void UpdateCamera_0202e0a4(void* camera);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" void func_ov009_02188bf8(unsigned char* arg0, int arg1, short* arg2, short* arg3);
extern "C" int func_ov009_02188b14(void* arg0, int arg1, int arg2);
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void func_ov023_021e5e68(void*, int, int);
extern "C" void func_ov023_021e6150(void* arg0, unsigned char arg1);
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78* windowManager, TextWindow_0205cf78_2* textWindows, unsigned char textWindowCapacity);
extern "C" void LoadKeyList_ov003_0215e6f8(void* keyList, SafeAllocator* allocator, void* scriptData, unsigned int scriptSize);
extern "C" void func_ov003_0215f41c(Struct_ov009_02185634_2* arg0, const char* arg1);
extern "C" unsigned char* func_ov003_0215f4fc(void*, const char*);
extern "C" void SetCharacterModelFacing_ov023_021e60e0(void*, unsigned int);
extern "C" void StartCharacterModelLoad_ov023_021e5974(void*, void*, int, int, int);
extern "C" void func_ov023_021d99a4(void* arg0);
extern "C" void func_ov023_021d9c7c(void* arg0);
extern "C" void func_ov023_021d9da4(void* arg0);
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
extern "C" void func_020e0484(void* arg0, SafeAllocator* arg1, const char* arg2, const void* arg3, int arg4, int arg5);
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetStepCursorLayout_ov009_02188d9c(void *menu);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void ClearCharacterModelPartItemId_ov023_021e6158(void*, int);
extern "C" int EaseCameraEyeTo_0202ee38(char*, int, int);
extern "C" void EaseCameraTargetTo_0202ee58(char* camera, int destination, int stepDivisor);
extern "C" void func_ov009_0218ad0c(Struct_ov009_0218ad0c* arg0);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void func_ov023_021d9f88(Struct_ov009_0218742c_6*);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" int IsEntryTouchedAgain_0205da38(TextWindowManager_0205da38*, int);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void InitPattyMember_02086404(Struct_ov009_0218742c*);
extern "C" void SetVocation_02083ca0(unsigned char*, int);
extern "C" int sprintf(char*, const char*, ...);
extern "C" void ClearLevelEntries_0208247c(void*);
void* LoadFileIntoMemory(const char*, void*, unsigned int*);
extern "C" void ReadLevelEntries_02082490(void*, void*, unsigned int, int, int);
extern "C" void SetLevelStats_02083cbc(void*, void*, void*);
extern "C" void* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
extern "C" void CalculatePartyMemberStats_02083e28(void*, int);
extern "C" void ClearPartyMemberFlagsAndRefillHPAndMP_020863c4(unsigned char*);
extern "C" void ClearSpellTable_0209a804(int*);
extern "C" void LoadSpellTable_0209a810(SpellTable_0201099c_18*, void*);
extern "C" void LearnSpell_02083b60(unsigned char*, int);
extern "C" void BuildPattyMember_020830cc(void*, Struct_ov009_0218742c*);
extern "C" void AddPattyMember_02086778(void*, Struct_ov009_0218742c*, unsigned char, unsigned char);
extern "C" Object3D* GetCharacterModelObject_ov023_021e6194(void*);
extern "C" void UpdateFade_ov023_021dac40(void* arg0, unsigned int arg1);
extern "C" int CountDownWaitTime_ov009_0218a930(char* arg0, int arg1);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4* manager, int fadeDuration);
extern "C" int IsAnyCameraMotionActive_0202eeb4(char* camera);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
extern "C" void WriteBrightnessRegister_020c39a0(short* arg0, int arg1);
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);
extern "C" Vector3i GetCharacterModelRotation_ov023_021e613c(void* rotation);
extern "C" void SetCharacterModelRotation_ov023_021e6088(void*, Struct_ov009_02188454*);
extern "C" int func_020d2ff0(const char*);
int fix32ReduceAngle0To2Pi(int angle);
extern "C" void StageCharacterModelPalettes_ov023_021e540c(void* characterModel);
extern "C" void SetMenuCursorGrid_0205ba68(MenuCursor_0205ba68*, int, int, int);
extern "C" void SetMenuCursorItemCount_0205bacc(MenuCursor_0205bacc*, int);
extern "C" void SetMenuCursorIndex_0205bb04(void*, int);
extern "C" int GetMenuCursorItemCount_0205bafc(void*);
extern "C" int GetMenuCursorIndex_0205bb84(void*);
extern "C" int func_ov009_0218a8b4(Struct_ov009_02189854_2* arg0, int arg1, int arg2);
extern "C" int func_ov009_0218aab0(CompanionCreationMenu_ov009_021842a0* arg0, unsigned char arg1);
extern "C" void func_ov009_0218b200(CompanionCreationMenu_ov009_021842a0* arg0, int arg1);
extern "C" void func_ov009_0218b850(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" int UpdateKeyMenuCursor_0205bf58(KeyMenuCursor_ov009_02188c2c*, unsigned int);
extern "C" void func_ov009_0218b2e8(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void func_ov009_0218b680(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" int func_ov009_0218b150(int arg0);
extern "C" int func_ov009_0218b1e8(unsigned char* arg0, int arg1);

extern char data_ov009_0218aca4[];
extern const Type_02000c9c_2 gNullMemberFunctionPointer_020e6d5c;
extern const char* data_020f2a54;
extern const char* data_020f2a50;
extern char data_ov009_0218aca6[];
extern char data_ov009_0218acab[];
extern char data_ov009_0218bc20[];
extern const char data_ov009_0218bc25[];
extern const char data_ov009_0218acc9[];
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern const char data_ov009_0218bc3e[];
extern const char data_ov009_0218acf4[];
extern const char data_ov009_0218ad0d[];
extern const char data_ov009_0218ad26[];
extern const char data_ov009_0218ad28[];
extern char data_ov009_0218bc59[];
extern const char gStringFormat_020ef078[];
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern char data_ov009_0218ad2c[];
extern char data_ov009_0218bc71[];
extern char gMusicManager_02109bf4[];
extern const char data_ov009_0218bc73[];
extern const char data_ov009_0218bc76[];
extern const char data_ov009_0218bc79[];
extern const char data_ov009_0218bc7c[];
extern const char data_ov009_0218bc7f[];
extern const char data_ov009_0218bc82[];
extern const char data_ov009_0218bc85[];
extern const char data_ov009_0218bc88[];

extern "C" void LoadCompanionCreation_ov009_02185634(Struct_ov009_021842a0_6* menu);
extern "C" void func_ov009_021863d0(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void func_ov009_021865dc(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void func_ov009_021868c4(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void func_ov009_021869d8(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void func_ov009_021866f0(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void func_ov009_02186aec(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void func_ov009_02186c00(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void UpdateCompanionCreationNameEntry_ov009_02186e00(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void UpdateCompanionCreationConfirmation_ov009_0218742c(Struct_ov009_0218742c_6* menu);
extern "C" void UpdateHeroCreationReveal_ov009_02187b34(Struct_ov009_021842a0_7* menu);
extern "C" void func_ov009_021883cc(unsigned char* arg0);
static const Vector3fix data_ov009_0218b9e0 = {0x9000, 0x12800, 0x0};
static const unsigned char data_ov009_0218b93b[2] = {0, 1};
static const unsigned char data_ov009_0218b93d[3] = {1, 2, 3};
static const signed char data_ov009_0218b943[3] = {2, 1, 0};
static const signed char data_ov009_0218ba30[27] = {1, 2, 2, 2, 1, 5, 3, 1, 1, 4, 1, 0, 5, 1, 1, 6, 1, 0, 7, 1, 0, 8, 2, 4, -1, -1, -1};
static const signed char data_ov009_0218b939[2] = {2, 1};
static const signed char data_ov009_0218b946[3] = {3, 1, 0};
static const unsigned short data_ov009_0218b990[4] = {0x200, 0x80, 0x80, 0x80};
static const unsigned char data_ov009_0218b978[4] = {0, 0, 0, 1};
static const signed char data_ov009_0218b968[4] = {3, 1, 0, 0};
static const short data_ov009_0218bab0[41] __attribute__((aligned(4))) = {994, 1000, 8001, 8010, 9000, 9001, 9002, 9003, 9004, 9005, 9006, 9007, 9008, 9009, 9020, 9021, 9022, 9023, 9024, 9025, 9026, 9027, 9028, 9029, 20004, 20403, 20600, 20100, 13005, 16213, 14005, 13007, 13008, 16215, 17120, 14007, 14008, 17406, 20500, 20700, 19050};
static void (*const data_ov009_0218bb04[26])() = {(void (*)())LoadCompanionCreation_ov009_02185634, 0, (void (*)())func_ov009_021863d0, 0, (void (*)())func_ov009_021865dc, 0, (void (*)())func_ov009_021868c4, 0, (void (*)())func_ov009_021869d8, 0, (void (*)())func_ov009_021866f0, 0, (void (*)())func_ov009_02186aec, 0, (void (*)())func_ov009_02186c00, 0, (void (*)())UpdateCompanionCreationNameEntry_ov009_02186e00, 0, (void (*)())UpdateCompanionCreationConfirmation_ov009_0218742c, 0, (void (*)())UpdateHeroCreationReveal_ov009_02187b34, 0, (void (*)())func_ov009_021883cc, 0, 0, 0};
static const Struct_ov009_0218aa40 data_ov009_0218ba1c = {{-1, -1, 0, 0, -1, -1, -1, -1, -1, -1}};
static const signed char data_ov009_0218b998[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
static const unsigned char data_ov009_0218b95c[4] = {1, 2, 3, 2};
static const signed char data_ov009_0218b952[4] = {2, 1, 0, 0};
static const Vector3fix data_ov009_0218b9a4 = {0x9000, 0x12800, 0x2f000};
static const Vector3fix data_ov009_0218b9b0 = {0x9000, 0x12800, 0x0};
static const Vector3fix data_ov009_0218b9bc = {0xd000, 0xf800, 0x42ccc};
static const unsigned char data_ov009_0218a9b4[8] = {12, 13, 4, 1, 6, 7, 9, 14};
static const Struct_ov009_0218aac8 data_ov009_0218aac8[7] = {{0, 0, {0, 0, 0, 0, 0}}, {1, 1, {0, 0, 0, 0, 0}}, {4, 5, {0, 0, 0, 0, 0}}, {5, 6, {0, 0, 0, 0, 0}}, {6, 7, {0, 0, 0, 0, 0}}, {7, 8, {0, 0, 0, 0, 0}}, {8, 9, {0, 0, 0, 0, 0}}};
static const Vector3fix data_ov009_0218b9c8 = {0xd000, 0xf800, 0x0};
static const Vector3fix data_ov009_0218b9d4 = {0x9000, 0x12800, 0x2f000};
static const Vector3fix data_ov009_0218b9ec = {0xd000, 0xf800, 0x42ccc};
static const Vector3fix data_ov009_0218b9f8 = {0xd000, 0xf800, 0x0};
static const Struct_ov009_0218aa28 data_ov009_0218ba04 = {0x0, 0xf800, 0x42ccc};
static const Struct_ov009_0218aa28 data_ov009_0218ba10 = {0x0, 0xf800, 0x0};
static const Struct_ov009_0218aa98 data_ov009_0218ba4c = {{{NULL, NULL, 0}, {NULL, NULL, 1}, {NULL, NULL, 2}, {NULL, NULL, 0}}};
static const short data_ov009_0218bb6c[73] = {1, 64, 48, 128, 32, 0, 48, 1, 2, 2, 32, 40, 32, 72, 40, 0, 5, 1, 3, 32, 40, 32, 32, 40, 40, 5, 2, 4, 32, 40, 32, 32, 40, 40, 5, 2, 5, 32, 40, 32, 32, 40, 40, 5, 2, 7, 40, 40, 32, 32, 48, 40, 4, 2, 6, 40, 40, 32, 32, 48, 40, 4, 2, 8, 24, 56, 16, 16, 16, 16, 11, 6, -1};

extern "C" ARM void func_ov009_021842a0(void* arg0, SafeAllocator* arg1) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    const int var2 = 0x3800;
    const int var3 = 0x2800;
    const int var4 = 0x1000;
    const int var5 = 0x2b240;
    const int var6 = 0xc00;
    const int var7 = 0x400;
    const int var8 = 0x2000;
    const int var9 = 0x800;
    if (arg1 == NULL) return;
    var0->unknown_0_[0].CreateTypeA(arg1->Allocate(var2), var2);
    var0->unknown_0_[1].CreateTypeA(arg1->Allocate(var3), var3);
    var0->unknown_0_[2].CreateTypeA(arg1->Allocate(var4), var4);
    var0->unknown_0_[3].CreateTypeA(arg1->Allocate(var5), var5);
    var0->unknown_0_[4].CreateTypeA(arg1->Allocate(var6), var6);
    var0->unknown_0_[5].CreateTypeA(arg1->Allocate(var8), var8);
    var0->unknown_0_[6].CreateTypeA(arg1->Allocate(var7), var7);
    var0->unknown_0_[7].CreateTypeA(arg1->Allocate(var9), var9);
    var0->unknown_7d8_ = (SpriteSet_0205ac40*)arg1->Allocate(0x54);
    var0->unknown_7dc_ = (Sprite_0205ac40_2*)arg1->Allocate(0xf0);
    var0->unknown_7e0_ = (SpriteAnimationList_0205a254*)arg1->Allocate(8);
    var0->unknown_7e4_ = (SpriteSet_0205ac40*)arg1->Allocate(0x54);
    var0->unknown_7e8_ = (Sprite_0205ac40_2*)arg1->Allocate(0x3e8);
    var0->unknown_7ec_ = (SpriteAnimationList_0205a254*)arg1->Allocate(8);
    if (var0->unknown_d95_ != 0) return;
    var0->unknown_b4_ = (SafeAllocator*)arg1->Allocate(0x14);
    var0->unknown_b8_ = (SafeAllocator*)arg1->Allocate(0x28);
    var0->unknown_b4_->ResetAllocatorPointer();
    for (int var1 = 0; var1 < 2; ++var1) var0->unknown_b8_[var1].ResetAllocatorPointer();
    var0->unknown_b4_->CreateTypeA(arg1->Allocate(0xc000), 0xc000);
    var0->unknown_b8_[0].CreateTypeA(arg1->Allocate(0x3000), 0x3000);
    var0->unknown_b8_[1].CreateTypeA(arg1->Allocate(0x1800), 0x1800);
}

extern "C" ARM void func_ov009_0218454c(Struct_ov009_021842a0_2* arg0, int arg1, int arg2)
{
    arg0->isCompanion_d95_ = arg2;
    if (arg0->isCompanion_d95_ == 1)
        SetGlobalFlags_020466e4(func_020d6c00(), 0xf);
    arg0->unknown_0_[0].ResetAllocatorPointer();
    arg0->unknown_0_[1].ResetAllocatorPointer();
    arg0->unknown_0_[2].ResetAllocatorPointer();
    arg0->unknown_0_[3].ResetAllocatorPointer();
    arg0->unknown_0_[4].ResetAllocatorPointer();
    arg0->unknown_0_[5].ResetAllocatorPointer();
    arg0->unknown_0_[6].ResetAllocatorPointer();
    arg0->unknown_0_[7].ResetAllocatorPointer();
    arg0->unknown_b4_ = NULL;
    arg0->pArchiveAllocators_b8_ = NULL;
    func_020de848(&arg0->unknown_c8_);
    ((StringList*)(&arg0->stringList_e0_))->Reset();
    arg0->unknown_f8_ = NULL;
    func_ov009_02185850((Struct_ov009_021847ec*)(&arg0->bannedWordChecker_fc_));
    ((BGLayer*)(&arg0->unknown_138_[0]))->Reset();
    ((BGLayer*)(&arg0->unknown_138_[1]))->Reset();
    ((BGLayer*)(&arg0->unknown_138_[2]))->Reset();
    ((BGLayer*)(&arg0->unknown_138_[3]))->Reset();
    ((BGLayer*)(&arg0->unknown_138_[4]))->Reset();
    ((BGLayer*)(&arg0->unknown_138_[5]))->Reset();
    InitTextWindowManager_0205cfd4(&arg0->unknown_1f8_[0]);
    InitTextWindowManager_0205cfd4(&arg0->unknown_1f8_[1]);
    for (int var0 = 0; var0 < 1; var0++)
        InitTextWindow_0204c684(&arg0->unknown_370_[var0]);
    for (int var1 = 0; var1 < 4; var1++)
        InitTextWindow_0204c684(&arg0->unknown_450_[var1]);
    arg0->unknown_7d0_ = NULL;
    arg0->unknown_7d4_ = NULL;
    arg0->unknown_7d8_ = NULL;
    arg0->unknown_7dc_ = NULL;
    arg0->unknown_7e0_ = NULL;
    arg0->unknown_7e4_ = NULL;
    arg0->unknown_7e8_ = NULL;
    arg0->unknown_7ec_ = NULL;
    arg0->unknown_7f0_[0] = NULL;
    arg0->unknown_7f0_[1] = NULL;
    arg0->pShownModel_7f8_ = NULL;
    arg0->unknown_7fc_ = NULL;
    arg0->unknown_800_ = 0;
    arg0->targetFacing_804_ = 0;
    arg0->wingsModel_878_.Initialize();
    arg0->effectModel_cd8_.Initialize();
    InitKeyMenuCursor_0205bef8(&arg0->unknown_bec_);
    func_ov009_021847c4((Struct_ov009_021847c4_2*)(&arg0->unknown_c2c_));
    arg0->cursorX_c4c_ = -1;
    arg0->cursorY_c4e_ = -1;
    arg0->cursorWidth_c50_ = -1;
    arg0->cursorHeight_c52_ = -1;
    arg0->unknown_c54_ = -1;
    arg0->unknown_c56_ = -1;
    arg0->step_c58_ = 0;
    arg0->unknown_c59_ = 0;
    arg0->unknown_d84_ = 0;
    arg0->unknown_d85_ = 0;
    arg0->pMemberData_d88_ = NULL;
    arg0->unknown_d8c_ = -1;
    arg0->unknown_d90_ = 0;
    arg0->loadState_d94_ = 0;
    arg0->unknown_d96_ = 0;
    arg0->fadeTicks_d98_ = 0;
    memset(&arg0->flags_d9c_, 0, sizeof(arg0->flags_d9c_));
    for (int var2 = 0; var2 < 2; var2++)
        arg0->unknown_da0_[var2] = 1;
    arg0->unknown_da2_ = arg1;
    arg0->gender_da3_ = 0;
    for (int var3 = 0; var3 < 2; var3++)
    {
        arg0->unknown_da4_[var3] = 0;
        arg0->unknown_da6_[var3] = 0;
        arg0->unknown_da8_[var3] = 0;
        arg0->unknown_daa_[var3] = 0;
        arg0->unknown_dac_[var3] = 0;
        arg0->unknown_dae_[var3] = 0;
        memset(arg0->unknown_d74_[var3], 0, sizeof(arg0->unknown_d74_[var3]));
        arg0->unknown_d8a_[var3] = 0;
    }
    arg0->unknown1_d8c_ = 0;
    arg0->unknown_d8d_ = 0;
    arg0->unknown_db6_ = 0;
    arg0->unknown_d8f_ = 0;
}

extern "C" ARM void func_ov009_021847c4(struct Struct_ov009_021847c4_2 *arg0) {
	arg0->unknown_4_ = -1;
	arg0->unknown_0_ = -1;
	arg0->unknown_c_ = -1;
	arg0->unknown_8_ = -1;
	arg0->unknown_10_ = -1;
	arg0->unknown_14_ = -1;
	arg0->unknown_18_ = -1;
	arg0->unknown_1c_ = -1;
}

extern "C" ARM void func_ov009_02185850(struct Struct_ov009_021847ec* arg0) {
    memset(arg0->unknown_18_, 0, 0xc);
    arg0->unknown_24_ = 0;
    arg0->unknown_28_ = 0;
    arg0->unknown_14_[0] = -1;
    arg0->unknown_14_[1] = -1;
    func_ov009_02185888((Struct_ov009_02185888*)arg0);
}

extern "C" ARM int func_ov009_02185888(Struct_ov009_02185888* arg0) {
    BackgroundLoader* var0 = BackgroundLoader::GetInstance();
    int* var1 = arg0->unknown_14_;
    for (int var2 = 0; var2 < 2; var2++, var1++) {
        if (*var1 >= 0) {
            var0->RemoveTask(*var1);
            *var1 = -1;
        }
    }
    arg0->unknown_12_ = 0;
    arg0->unknown_1c_ = 0;
    return 1;
}

extern "C" ARM void DestroyCompanionCreation_ov009_02184848(CompanionCreationMenu_ov009_021842a0* menu) {
    char* menuBytes = (char*)menu;
    if (*(unsigned char*)(menuBytes + (0xd59)) == 1) {
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0xf);
    }

    DestroyCharacterModel_ov023_021e4f18(*(void**)(menuBytes + (0x7b4)));
    DestroyCharacterModel_ov023_021e4f18(*(void**)(menuBytes + (0x7b8)));

    void* messageWindow = (void*)GetMessageWindow_020421a0();
    ClearMessageGlyphs_02045cac((struct MessageWindow_02045cac*)messageWindow);
    ResetMessageWindow_02043204((char*)messageWindow);
    CloseMessageWindow_02043124((char*)messageWindow);

    if (*(void**)(menuBytes + (0x79c)) != 0) {
        ((OBJSpriteSet*)(*(void**)(menuBytes + (0x79c))))->Destroy();
    }
    if (*(void**)(menuBytes + (0x7a8)) != 0) {
        ((OBJSpriteSet*)(*(void**)(menuBytes + (0x7a8))))->Destroy();
    }
    func_0203c4c4((char*)GetSpriteTextManager_0203bd14());

    {
        void* bgLayers[6];
        bgLayers[0] = menuBytes + (0xfc);
        bgLayers[1] = menuBytes + (0x11c);
        bgLayers[2] = menuBytes + (0x13c);
        bgLayers[3] = menuBytes + (0x15c);
        bgLayers[4] = menuBytes + (0x17c);
        bgLayers[5] = menuBytes + (0x19c);
        for (int i = 0; i < 6; i++) {
            void* bgLayer = bgLayers[i];
            ((BGLayer*)((BGLayer_0204b010*)bgLayer))->PrepareIndexBuffer((void*)(0));
            ((BGLayer*)(bgLayer))->CleanIndexBufferCache((const void*)(0));
            ((BGLayer*)(bgLayer))->UploadIndexBuffer((const void*)(0));
            ((BGLayer*)((struct BGLayer_02020cb8_3*)bgLayer))->MaybeDestroy();
        }
    }

    ResetTextWindowManager_0205d048((struct TextWindowManager_0205d048*)(menuBytes + (0x1bc)));
    ResetTextWindowManager_0205d048((struct TextWindowManager_0205d048*)(menuBytes + (0x278)));
    *(int*)(menuBytes + (0xd8)) = 0;
    *(int*)(menuBytes + (0x794)) = 0;
    *(int*)(menuBytes + (0x798)) = 0;

    if (*(void**)(menuBytes + (0xa4)) != 0) {
        ((SafeAllocator*)(*(void**)(menuBytes + (0xa4))))->Destroy();
        ((SafeAllocator*)((char*)(*(void**)(menuBytes + (0xa4))) + 0x14))->Destroy();
    }
    if (*(void**)(menuBytes + (0xa0)) != 0) {
        ((SafeAllocator*)(*(void**)(menuBytes + (0xa0))))->Destroy();
    }

    SafeAllocator* allocators[(9)];
    __clear(allocators, (0x24));
    allocators[0] = (SafeAllocator*)(menuBytes + 0x8c);
    allocators[1] = (SafeAllocator*)(menuBytes + 0x78);
    allocators[2] = (SafeAllocator*)(menuBytes + 0x64);
    allocators[3] = (SafeAllocator*)(menuBytes + 0x50);
    allocators[4] = (SafeAllocator*)(menuBytes + 0x3c);
    allocators[5] = (SafeAllocator*)(menuBytes + 0x28);
    allocators[6] = (SafeAllocator*)(menuBytes + 0x14);
    allocators[7] = (SafeAllocator*)menuBytes;

    int allocatorIndex = 0;
    while (allocators[allocatorIndex] != 0) {
        if (allocators[allocatorIndex]->GetSignedAllocator() != 0) {
            allocators[allocatorIndex]->Destroy();
        }
        allocatorIndex++;
    }
}

extern "C" ARM int func_ov009_02184a18(Struct_ov009_021842a0_3* arg0)
{
    unsigned int var0 = GameState::GetInstance()->GetTickCount();
    if (var0 == 0)
        var0 = 1;
    if (arg0->unknown_c58_ != 0)
        UpdateFollowCamera_020a20d8(arg0->unknown_924_);
    if (arg0->unknown_c58_ == 9 && arg0->unknown_c59_ == 2)
    {
        Struct_ov006_02158478_2* var1 = GetCursorTextWindow_0205d8c4((TextWindowManager_0205d81c*)&arg0->unknown_1f8_[1]);
        if (var1 != NULL && IsTextWindowReady_0204c7cc((unsigned char*)var1) != 0 && !(var1->unknown_c5_ & 2))
            SetMenuCursorTouchedIndex_0205bc24(&arg0->unknown_1f8_[1].unknown_0_.unknown_4_, -1);
    }
    UpdateTextWindowManager_0205d0e0(&arg0->unknown_1f8_[0], var0);
    arg0->unknown_d85_ = UpdateTextWindowManager_0205d0e0(&arg0->unknown_1f8_[1], var0);
    if (arg0->unknown_d9c_ & 0x200)
    {
        arg0->unknown_878_.AdvanceEffects();
        arg0->unknown_cd8_.AdvanceEffects();
    }
    if (arg0->unknown_7f8_ != NULL)
        UpdateCharacterModelLoad_ov023_021e5020(arg0->unknown_7f8_);
    if (arg0->unknown_7fc_ != NULL)
        UpdateCharacterModelLoad_ov023_021e5020(arg0->unknown_7fc_);
    func_ov009_021893c4((Struct_ov009_021842a0_9*)arg0, var0);
    ShowNextCompanionModel_ov009_02188454((Struct_ov009_021842a0_8*)arg0);
    func_ov009_021885b8((Struct_ov009_02184a18*)arg0);

    Struct_ov008_0218b340 var2 = *(const Struct_ov008_0218b340*)data_ov009_0218bb04;
    var2.unknown_0_[12] = gNullMemberFunctionPointer_020e6d5c;
    if (var2.unknown_0_[arg0->unknown_c58_] == 0)
        return 0;
    (arg0->*var2.unknown_0_[arg0->unknown_c58_])();
    func_ov009_02184d70(arg0);
    func_ov009_02185c58((Struct_ov009_02185c58*)((char*)arg0 + 0xdc));
    return arg0->unknown_c58_ == 12;
}

extern "C" ARM int func_ov009_02185c58(Struct_ov009_02185c58* arg0) {
    BackgroundLoader* var0 = BackgroundLoader::GetInstance();
    switch (arg0->unknown_12_) {
    case 1:
        arg0->unknown_14_[0] = var0->QueueLoadFile(data_020f2a54, NULL);
        arg0->unknown_14_[1] = var0->QueueLoadFile(data_020f2a50, NULL);
        arg0->unknown_12_ = 2;
        return func_ov009_02185c58(arg0);
    case 2:
        for (int var1 = 0; var1 < 2; var1++) {
            if (arg0->unknown_14_[var1] >= 0 && var0->GetTaskStatus(arg0->unknown_14_[var1]) == 0) {
                return 0;
            }
        }
        arg0->unknown_12_ = 3;
        return func_ov009_02185c58(arg0);
    case 3: {
        void* var2[2];
        unsigned int var3[2];
        __clear(var2, 8);
        __clear(var3, 8);
        int* var11 = arg0->unknown_14_;
        void** var12 = var2;
        unsigned int* var13 = var3;
        for (int var4 = 0; var4 < 2; var4++, var11++, var12++, var13++) {
            if (*var11 >= 0) {
                var0->GetLoadedFileByID(*var11, var12, var13);
            }
        }
        SafeAllocator* var5 = arg0->unknown_1c_;
        void* var7;
        unsigned int var6 = var3[1];
        var7 = var2[1];
        if (var5 != NULL && ((var2[0] != NULL && var3[0] != 0) || (var7 != NULL && var6 != 0))) {
            if (var2[0] != NULL && var3[0] != 0) {
                if (var5 != NULL && var2[0] != NULL) {
                    memcpy(arg0, var2[0], 4);
                    int var8 = func_ov009_02185ed8((unsigned int*)arg0);
                    unsigned int var9 = arg0->unknown_1_4_;
                    arg0->unknown_4_ = var8 != 0 ? var5->Allocate(var8) : NULL;
                    arg0->unknown_8_ = var9 != 0 ? var5->Allocate(var9) : NULL;
                    if (arg0->unknown_4_ != NULL) {
                        memcpy(arg0->unknown_4_, (char*)var2[0] + 4, var8);
                    }
                    if (arg0->unknown_8_ != NULL) {
                        int var14 = func_ov009_02185ed8((unsigned int*)arg0) + 4;
                        memcpy(arg0->unknown_8_, (char*)var2[0] + var14, var9);
                    }
                    arg0->unknown_3_7_ = 1;
                }
            }
            arg0->unknown_c_ = NULL;
            arg0->unknown_10_ = 0;
            if (var7 != NULL && var6 != 0) {
                void* var10 = var5->Allocate(var6);
                if (var10 != NULL) {
                    memcpy(var10, var7, var6);
                    arg0->unknown_c_ = var10;
                    arg0->unknown_10_ = var6;
                }
            }
        }
        func_ov009_02185888((Struct_ov009_02185888*)arg0);
        return 1;
    }
    }
    return 1;
}

extern "C" ARM int func_ov009_02185ed8(unsigned int* arg0) {
    if (*arg0 & 0x80000000) {
        return (*arg0 & 0xFFF) << 1;
    }
    return (*arg0 & 0xFFF) << 1;
}

extern "C" ARM void DrawCompanionCreationMenu2D_ov009_02184bbc(void* arg0) {
    char* var0 = (char*)arg0;
    signed char var1 = *(signed char*)(var0 + (0xc1c));
    if (var1 == 0 || var1 == 0xc) {
        return;
    }

    func_ov023_021da274((CompanionCreationMenu_ov009_021842a0*)arg0);
    func_ov023_021da770((CompanionCreationMenu_ov009_021842a0*)arg0);
    func_ov023_021da9b4((CompanionCreationMenu_ov009_021842a0*)arg0);

    if (*(signed char*)(var0 + (0xc1c)) != 0xa) {
        ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)(var0 + (0x1bc)));
        DrawTextWindows_0205d228((TextWindowManager_0205d228*)(var0 + (0x1bc)));
        FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)(var0 + (0x1bc)));
    }

    ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)(var0 + (0x278)));
    DrawTextWindows_0205d228((TextWindowManager_0205d228*)(var0 + (0x278)));
    FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)(var0 + (0x278)));
}

extern "C" ARM void func_ov009_02184c30(void* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    if (var0->step_c58_ == 0 || var0->step_c58_ == 12)
        return;
    *(volatile unsigned int*)0x04000444 = 0;
    DrawCharacterModel_ov023_021e5628(var0->pShownModel_7f8_, 0);
    if (var0->flags_d9c_ & 0x200) {
        var0->unknown_878_.Draw(true);
        var0->unknown_cd8_.Draw(true);
    }
    *(volatile unsigned int*)0x04000448 = 1;
}

extern "C" ARM void func_ov009_02184ca4(unsigned char* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    BuildCompanionCreationStepBG_ov009_02184e58((Struct_ov009_02184e58_2*)arg0);
    signed char var1 = var0->step_c58_;
    if (var1 == 0 || var1 == 12)
        return;
    if (var0->flags_d9c_ & 0x80)
        return;
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)&var0->windowManagers_1f8_[0]);
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)&var0->windowManagers_1f8_[1]);
    if (var0->flags_d9c_ & 0x1000) {
        ((BGLayer*)(&var0->bgLayers_158_[0]))->UploadIndexBuffer((const void*)((int)0));
        var0->flags_d9c_ &= ~0x1000;
    }
    if (var0->flags_d9c_ & 0x2000) {
        ((BGLayer*)(&var0->bgLayers_158_[3]))->UploadIndexBuffer((const void*)((int)0));
        if (var0->step_c58_ == 8 || var0->step_c58_ == 9)
            ((BGLayer*)(&var0->bgLayers_158_[2]))->UploadIndexBuffer((const void*)((int)0));
        var0->flags_d9c_ &= ~0x2000;
    }
    func_ov023_021d9a6c((char*)arg0);
    func_ov023_021d9d34((char*)arg0);
    func_ov023_021d9e60((char*)arg0);
    func_ov023_021da1dc(arg0);
}

extern "C" ARM void func_ov009_02184d70(void* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    if (!(var0->flags_d9c_ & 0x80) || var0->loadState_d94_ == 2)
        return;
    BackgroundLoader* var1 = BackgroundLoader::GetInstance();
    unsigned char var2 = var0->loadState_d94_;
    if (var2 == 0) {
        int var3 = var0->step_c58_;
        short var4 = var3;
        if ((var3 == 3) | ((var3 == 2) | (var3 == 5)))
            var4 = var0->gender_da3_ * 100 + var4;
        const char* var5 = (const char*)((StringList*)(&var0->stringList_e0_))->GetString(var4);
        var0->loadTaskId_d90_ = var1->QueueLoadFile(var5, 0);
        var0->loadState_d94_ = 1;
    } else if (var2 == 1) {
        if (var1->GetTaskStatus(var0->loadTaskId_d90_) != 0)
            var0->loadState_d94_ = 2;
    }
}

extern "C" ARM void BuildCompanionCreationStepBG_ov009_02184e58(Struct_ov009_02184e58_2* menu)
{
    int firstLayerScreenBlockCount;
    int secondLayerFirstFile;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (menu->loadState_d58_ != 2)
        return;

    if (menu->step_c1c_ == 10)
    {
        menu->allocators_0_[0].Reset();
        Struct_ov003_021594c4* mainLayers[] = {&menu->bgLayers_fc_[0], &menu->bgLayers_fc_[1], &menu->bgLayers_fc_[2]};
        for (int i = 0; i < 3; i++)
        {
            Struct_ov003_021594c4* mainLayer = mainLayers[i];
            ((BGLayer*)((BGLayer_02020cb8*)mainLayer))->Reset();
            ((BGLayer*)((unsigned char*)mainLayer))->ConfigureTextMode(0);
            mainLayer->isSubScreen_1c_0_ = 0;
            mainLayer->bgIndex_1c_4_ = data_ov009_0218b93d[i];
            ((BGLayer*)(mainLayer))->SetPriority(data_ov009_0218b946[i]);
            ((BGLayer*)((BGLayer_02020cb8_5*)mainLayer))->SetOffset(0, 0);
            ((BGLayer*)((BGLayer_0204b12c*)mainLayer))->AllocateIndexBuffer((SafeAllocator*)(&menu->allocators_0_[0]));
            if (data_ov009_0218b943[i] > 0)
                ((BGLayer*)((BGLayer_0204af38*)mainLayer))->AllocateSprites((unsigned char)data_ov009_0218b943[i], (SafeAllocator*)(&menu->allocators_0_[0]));
        }
        char mainFileName[4];
        void* mainPac;
        unsigned int mainPacSize;
        backgroundLoader->GetLoadedFileByID(menu->loadTaskId_d54_, &mainPac, &mainPacSize);
        int mainFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)mainPac));
        if (menu->isCompanion_d59_ == 1)
            mainFileCount--;
        for (int i = 0; i < mainFileCount; i++)
        {
            unsigned int mainFileSize;
            void* mainFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)mainPac), i, (const char**)((void**)mainFileName), (unsigned int*)((int*)&mainFileSize));
            if (mainFile != NULL)
            {
                if (i == 2)
                {
                    ((BGLayer*)(&menu->bgLayers_fc_[1]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->allocators_0_[0]), mainFileSize);
                    ((BGLayer*)(&menu->bgLayers_fc_[2]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->allocators_0_[0]), mainFileSize);
                }
                else
                {
                    ((BGLayer*)(&menu->bgLayers_fc_[0]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->allocators_0_[0]), mainFileSize);
                }
            }
        }
        backgroundLoader->RemoveTask(menu->loadTaskId_d54_);
        menu->loadTaskId_d54_ = -1;
        ((BGLayer*)((BGLayer_0204b8d0*)&menu->bgLayers_fc_[0]))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&menu->bgLayers_fc_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&menu->bgLayers_fc_[2]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[2]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        menu->flags_d60_ &= ~0x80;
        menu->loadState_d58_ = 0;
        return;
    }

    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1500;
    menu->allocators_0_[1].Reset();
    firstLayerScreenBlockCount = 0;
    Struct_ov003_021594c4* subLayers[] = {&menu->bgLayers_fc_[3], &menu->bgLayers_fc_[4]};
    for (int i = 0; i < 2; i++)
    {
        Struct_ov003_021594c4* subLayer = subLayers[i];
        ((BGLayer*)((BGLayer_02020cb8*)subLayer))->Reset();
        ((BGLayer*)((unsigned char*)subLayer))->ConfigureTextMode(0);
        subLayer->isSubScreen_1c_0_ = 1;
        subLayer->bgIndex_1c_4_ = data_ov009_0218b93b[i];
        ((BGLayer*)(subLayer))->SetPriority(data_ov009_0218b939[i]);
        ((BGLayer*)((BGLayer_02020cb8_5*)subLayer))->SetOffset(0, 0);
        ((BGLayer*)((BGLayer_0204b12c*)subLayer))->AllocateIndexBuffer((SafeAllocator*)(&menu->allocators_0_[1]));
        unsigned char screenBlockCount = 0;
        for (int j = 0; data_ov009_0218ba30[j] >= 0; j += 3)
        {
            if (menu->step_c1c_ == data_ov009_0218ba30[j])
            {
                screenBlockCount = data_ov009_0218ba30[j + i + 1];
                if (i == 0)
                    firstLayerScreenBlockCount = screenBlockCount;
                break;
            }
        }
        if (screenBlockCount != 0)
            ((BGLayer*)((BGLayer_0204af38*)subLayer))->AllocateSprites(screenBlockCount, (SafeAllocator*)(&menu->allocators_0_[1]));
    }

    char subFileName[4];
    void* subPac;
    unsigned int subPacSize;
    unsigned int subFileSize;
    backgroundLoader->GetLoadedFileByID(menu->loadTaskId_d54_, &subPac, &subPacSize);
    void* subFile;
    int subFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)subPac));
    if (menu->step_c1c_ == 8)
    {
        if (menu->isMetadataPass_d8f_ != 0)
            menu->isMetadataPass_d8f_ = 0;
        else
            menu->isMetadataPass_d8f_ = 1;
    }
    if (menu->isCompanion_d59_ == 1)
        subFileCount--;
    int nameLayerFileEnd = firstLayerScreenBlockCount * 2 + 1;
    secondLayerFirstFile = firstLayerScreenBlockCount + 1;
    for (int i = 0; i < subFileCount; i++)
    {
        subFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)subPac), i, (const char**)((void**)subFileName), (unsigned int*)((int*)&subFileSize));
        if (subFile == NULL)
            continue;
        if (menu->step_c1c_ == 8)
        {
            Struct_ov003_021594c4* targetLayer = &menu->bgLayers_fc_[4];
            if (i < nameLayerFileEnd)
            {
                if (menu->isCompanion_d59_ == 1)
                {
                    if (i >= secondLayerFirstFile)
                        continue;
                }
                else if (i < secondLayerFirstFile && i != 0)
                {
                    continue;
                }
                targetLayer = &menu->bgLayers_fc_[3];
            }
            if (menu->isMetadataPass_d8f_ != 0)
            {
                ((BGLayer*)(targetLayer))->ProcessGraphicsFileMetadata((const void*)((char*)subFile));
            }
            else
            {
                char fileTag[5] = {};
                memcpy(fileTag, subFile, 4);
                ((BGLayer*)((BGLayer_02020cb8_6*)targetLayer))->StageGraphicsFileBuffer((const void*)((char*)subFile));
                if (memcmp(fileTag, data_ov009_0218bc20, 4) == 0)
                    ((BGLayer*)targetLayer)->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->allocators_0_[1]), subFileSize);
            }
        }
        else if (i < secondLayerFirstFile)
        {
            ((BGLayer*)(&menu->bgLayers_fc_[3]))->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->allocators_0_[1]), subFileSize);
        }
        else
        {
            ((BGLayer*)(&menu->bgLayers_fc_[4]))->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->allocators_0_[1]), subFileSize);
        }
    }

    if (menu->isMetadataPass_d8f_ != 0)
        return;
    backgroundLoader->RemoveTask(menu->loadTaskId_d54_);
    menu->loadTaskId_d54_ = -1;
    int isHeroFirstStep = 0;
    if (menu->isCompanion_d59_ == 0 && menu->step_c1c_ == 1)
        isHeroFirstStep = 1;
    ((BGLayer*)((BGLayer_0204b8d0*)&menu->bgLayers_fc_[3]))->BlitSpriteByIndex(isHeroFirstStep, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
    ((BGLayer*)(&menu->bgLayers_fc_[4]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
    menu->flags_d60_ |= 0x2000;
    if (menu->bgLayers_fc_[4].screenBlockCount_1d_ != 0)
        func_ov023_021da274(menu);
    menu->flags_d60_ &= ~0x2000;
    ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[3]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
    ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[4]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
    menu->flags_d60_ |= 0x4000;
    func_ov023_021d9d34((char*)menu);
    menu->flags_d60_ &= ~0x4000;
    menu->flags_d60_ |= 0x8000;
    func_ov023_021d9e60((char*)menu);
    menu->flags_d60_ &= ~0x8000;
    menu->flags_d60_ &= ~0x80;
    menu->loadState_d58_ = 0;
    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1700;
}

extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step) {
    Struct_ov009_021842a0_5* companionCreationMenu = (Struct_ov009_021842a0_5*)menu;
    signed char stepByte = (signed char)step;
    companionCreationMenu->unknown_c58_ = stepByte;
    companionCreationMenu->unknown_c59_ = 0;
    int gender = companionCreationMenu->unknown_da3_;
    if (companionCreationMenu->unknown_da0_[gender] < step)
        companionCreationMenu->unknown_da0_[gender] = stepByte;
    companionCreationMenu->unknown_d9c_ |= 0x1100;
    if (step != 9 && step != 11 && step != 12)
        companionCreationMenu->unknown_d9c_ |= 0x80;
}

extern "C" ARM void LoadCompanionCreation_ov009_02185634(Struct_ov009_021842a0_6* menu)
{
    unsigned int headerLength;
    GameState* gameState = GameState::GetInstance();
    GetResources_0200fb8c((int*)gameState);
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    unsigned char subStep = menu->unknown_c59_;
    if (subStep == 0)
    {
        menu->unknown_0_[1].Reset();
        void* var4 = menu->unknown_0_[1].Allocate(0x1800);
        unsigned int var5;
        LoadFileIntoMemory(data_ov009_0218bc25, var4, &var5);
        menu->unknown_0_[5].Reset();
        ((StringList*)(menu->unknown_e0_))->LoadFromMemory((SafeAllocator*)(&menu->unknown_0_[5]), (const void*)(var4), var5);
        menu->unknown_d8_ = *(int*)(GetMessageWindow_020421a0() + 0x28);
        func_020de848(menu->unknown_c8_);
        const int var99 = 0x29;
        func_020e0484(menu->unknown_c8_, &menu->unknown_0_[4], gItemDataPath_020f2a38, data_ov009_0218bab0, var99, 1);

        menu->unknown_7f0_[0] = menu->unknown_0_[3].Allocate(0xc20);
        InitCharacterModel_ov023_021e4e8c(menu->unknown_7f0_[0]);
        CreateCharacterModelAllocators_ov023_021e4f64(menu->unknown_7f0_[0], &menu->unknown_0_[3]);
        InitCharacterModelTextureArenas_ov023_021e4fd8(menu->unknown_7f0_[0]);
        SetCharacterModelItemTable_ov023_021e6198(menu->unknown_7f0_[0], (int)menu->unknown_c8_);
        menu->unknown_7f0_[1] = menu->unknown_0_[3].Allocate(0xc20);
        InitCharacterModel_ov023_021e4e8c(menu->unknown_7f0_[1]);
        CreateCharacterModelAllocators_ov023_021e4f64(menu->unknown_7f0_[1], &menu->unknown_0_[3]);
        InitCharacterModelTextureArenas_ov023_021e4fd8(menu->unknown_7f0_[1]);
        SetCharacterModelItemTable_ov023_021e6198(menu->unknown_7f0_[1], (int)menu->unknown_c8_);

        if (menu->unknown_d95_ == 0)
        {
            Enum_ov009_02185634 imageSpace = Enum_ov009_02185634_3072;
            Enum_ov009_02185634_B paletteSpace = Enum_ov009_02185634_B_48;
            BackgroundLoader::AddLockGlobal();
            BackgroundLoader::FreeAllocationsGlobal();
            GPCReadPair gpcReadPair;
            GPCReadPair* pair = &gpcReadPair;
            unsigned int decompressedLength = 0;
            unsigned char* outputBuffer = g_fileScratchSpace;
            int outputCapacity = 0x30000;
            ZeroInitGPCPointer(&pair->pGPCFile);
            pair->ZeroInitializeMachine();
            if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReadPair.pGPCFile, &gpcReadPair.machine, data_ov009_0218bc3e, outputBuffer, &decompressedLength, outputCapacity, false, 0))
            {
                headerLength = decompressedLength;
                outputCapacity -= headerLength;
                if (DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer + headerLength, &decompressedLength, outputCapacity, ((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(0x7d0)))
                {
                    ((TextureArena*)(menu->unknown_808_))->Initialize(imageSpace, paletteSpace);
                    ((TextureArena*)((TextureVRAMArea_0203d028*)menu->unknown_808_))->Reset();
                    ((TextureArena*)(menu->unknown_808_))->Restore();
                    ((Object3D*)menu->unknown_878_)->SetModelFromFileCopy(menu->unknown_b4_, outputBuffer + headerLength, decompressedLength,
                                                       Model3D::TextureStagingMode_Normal);
                    ((TextureArena*)(menu->unknown_808_))->Save();
                }
            }
            BackgroundLoader::RemoveLockGlobal();
            ((TextureArena*)(menu->unknown_c68_))->Initialize(0x1a00, 0x20);
            gpcReadPair.Reset();
            ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
        }

        Struct_ov009_021842a0_6* menuForCamera = menu;
        InitFollowCamera_020a2010(menuForCamera->unknown_800_);
        SetCameraEye_0202e5c0((Camera_0202e5c0*)menuForCamera->unknown_800_, 0xd000, 0xf800, 0x42ccc);
        SetCameraTarget_0202e5c8((unsigned char*)menuForCamera->unknown_800_, 0xd000, 0xf800, 0);
        UpdateCamera_0202e0a4(menuForCamera->unknown_800_);
        DisableCameraFollow_020a27a0(menuForCamera->unknown_800_);
        SetCamera_020100c4(gameState, (int)menuForCamera->unknown_800_);

        menu->unknown_da3_ = 0;
        menu->unknown_da4_[0] = 2;
        menu->unknown_da4_[1] = 2;
        menu->unknown_da6_[0] = 0;
        menu->unknown_da6_[1] = 0;
        menu->unknown_da8_[0] = 0;
        menu->unknown_da8_[1] = 5;
        menu->unknown_daa_[0] = 3;
        menu->unknown_daa_[1] = 3;
        menu->unknown_dac_[0] = 0;
        menu->unknown_dac_[1] = 0;
        menu->unknown_dae_[0] = 0;
        menu->unknown_dae_[1] = 3;
        if (menu->unknown_d95_ == 1)
        {
            menu->unknown_da6_[0] = 1;
            menu->unknown_da6_[1] = 1;
            menu->unknown_dac_[1] = 1;
            menu->unknown_da8_[1] = 0;
            menu->unknown_dae_[1] = 0;
        }
        memcpy(menu->unknown_d74_, ((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(0x4272), 0xb);
        menu->unknown_d8a_ = 0;
        memcpy(menu->unknown_d7f_, ((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(0x4272), 0xb);
        menu->unknown_d8b_ = 0;

        Struct_ov009_0218aa40 equippedItems;
        Struct_ov003_021594c4* layers[4];
        Struct_ov009_02185634* appearance = &menu->unknown_d88_->appearance_488_;
        appearance->gender_14_0_ = menu->unknown_da3_;
        appearance->skinColor_14_1_ = menu->unknown_daa_[menu->unknown_da3_];
        int eyeColor = menu->unknown_da8_[menu->unknown_da3_];
        {
            Struct_ov009_02185634_4 var24 = *(Struct_ov009_02185634_4*)data_ov009_0218b998;
        }
        appearance->eyeColor_14_4_ = eyeColor;
        {
            signed char var30[10];
            int i;
            unsigned char* destination;
            unsigned char* source;
            int hairColor = menu->unknown_dae_[menu->unknown_da3_];
            source = (unsigned char*)data_ov009_0218b998;
            destination = (unsigned char*)var30;
            i = 10;
            do {
                unsigned char value = *source;
                source++;
                *destination = value;
                destination++;
            } while (--i);
            appearance->hairColor_15_0_ = hairColor;
        }
        func_ov009_02188bf8((unsigned char*)menu, menu->unknown_da4_[menu->unknown_da3_], &appearance->widthScale_18_, &appearance->heightScale_1a_);
        short faceItemId = func_ov009_02188b14(menu, 5, menu->unknown_da6_[menu->unknown_da3_]) + 0x233c;
        short hairstyleItemId = func_ov009_02188b14(menu, 3, menu->unknown_dac_[menu->unknown_da3_]) + 0x2328;
        equippedItems = data_ov009_0218ba1c;
        equippedItems.itemIds_0_[2] = faceItemId;
        equippedItems.itemIds_0_[3] = hairstyleItemId;
        memcpy(appearance, &equippedItems, 0x14);
        appearance->unknown_16_ = -1;
        func_ov023_021e5e68(menu->unknown_7f0_[0], (short)appearance->widthScale_18_, (short)appearance->heightScale_1a_);
        func_ov023_021e5e68(menu->unknown_7f0_[1], (short)appearance->widthScale_18_, (short)appearance->heightScale_1a_);

        if (menu->unknown_da2_ != 0)
        {
            func_ov023_021e6150(menu->unknown_7f0_[0], 1);
            func_ov023_021e6150(menu->unknown_7f0_[1], 1);
            switch (menu->unknown_da2_)
            {
            case 1:
            case 7:
            case 8:
                appearance->weaponItemId_e_ = 0x4e24;
                break;
            case 2:
            case 9:
                appearance->weaponItemId_e_ = 0x5014;
                break;
            case 3:
            case 10:
                appearance->weaponItemId_e_ = 0x4fb3;
                break;
            case 4:
                appearance->weaponItemId_e_ = 0x5078;
                break;
            case 6:
            case 11:
                appearance->weaponItemId_e_ = 0x4e84;
                break;
            case 5:
                appearance->weaponItemId_e_ = 0x4a6a;
                break;
            case 12:
                appearance->weaponItemId_e_ = 0x50dc;
                break;
            }
            appearance->unknown_0_ = 0x32cd;
            appearance->unknown_16_ = 0x36b5;
            appearance->unknown_2_ = 0x3f55;
            appearance->unknown_a_ = 0x43fe;
        }
        if (menu->unknown_d95_ == 0)
        {
            appearance->unknown_0_ = 0x32cf;
            appearance->unknown_16_ = 0x36b7;
            appearance->unknown_2_ = 0x3f57;
            appearance->unknown_a_ = 0x42e0;
        }

        layers[0] = &menu->unknown_138_[0];
        layers[1] = &menu->unknown_138_[1];
        layers[2] = &menu->unknown_138_[2];
        layers[3] = &menu->unknown_138_[5];
        for (int i = 0; i < 4; i++)
        {
            Struct_ov003_021594c4* layer = layers[i];
            SafeAllocator* allocator = &menu->unknown_0_[0];
            if (i == 3)
                allocator = &menu->unknown_0_[2];
            ((BGLayer*)((BGLayer_02020cb8*)layer))->Reset();
            ((BGLayer*)((unsigned char*)layer))->ConfigureTextMode(0);
            unsigned char isSubScreen = data_ov009_0218b978[i];
            layer->isSubScreen_1c_0_ = isSubScreen;
            layer->bgIndex_1c_4_ = data_ov009_0218b95c[i];
            ((BGLayer*)(layer))->SetPriority(data_ov009_0218b968[i]);
            ((BGLayer*)((BGLayer_02020cb8_5*)layer))->SetOffset(0, 0);
            ((BGLayer*)((BGLayer_0204b12c*)layer))->AllocateIndexBuffer((SafeAllocator*)(allocator));
            if (data_ov009_0218b952[i] > 0)
                ((BGLayer*)((BGLayer_0204af38*)layer))->AllocateSprites((unsigned char)data_ov009_0218b952[i], (SafeAllocator*)(allocator));
        }

        menu->unknown_d90_ = loader->QueueLoadFile(((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(menu->unknown_c58_), NULL);
        menu->unknown_c59_++;
    }
    else if (subStep == 1)
    {
        if (loader->GetTaskStatus(menu->unknown_d90_) != 0)
        {
            char bgFileName[4];
            void* bgPac;
            unsigned int bgPacLength;
            int bgFileLength;
            loader->GetLoadedFileByID(menu->unknown_d90_, &bgPac, &bgPacLength);
            int bgFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)bgPac));
            if (menu->unknown_d95_ == 1)
                bgFileCount--;
            for (int i = 0; i < bgFileCount; i++)
            {
                void* bgFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)bgPac), i, (const char**)((void**)bgFileName), (unsigned int*)(&bgFileLength));
                if (bgFile != NULL)
                {
                    if (i == 0)
                    {
                        ((BGLayer*)(&menu->unknown_138_[2]))->ProcessGraphicsFile((const void*)bgFile, (SafeAllocator*)(&menu->unknown_0_[0]), bgFileLength);
                        ((BGLayer*)(&menu->unknown_138_[5]))->ProcessGraphicsFile((const void*)bgFile, (SafeAllocator*)(&menu->unknown_0_[2]), bgFileLength);
                    }
                    else if (i <= 3)
                    {
                        ((BGLayer*)(&menu->unknown_138_[0]))->ProcessGraphicsFile((const void*)bgFile, (SafeAllocator*)(&menu->unknown_0_[0]), bgFileLength);
                    }
                    else
                    {
                        ((BGLayer*)(&menu->unknown_138_[1]))->ProcessGraphicsFile((const void*)bgFile, (SafeAllocator*)(&menu->unknown_0_[0]), bgFileLength);
                    }
                }
            }
            loader->RemoveTask(menu->unknown_d90_);
            menu->unknown_d90_ = -1;
            int isHero = 1;
            if (menu->unknown_d95_ == 1)
                isHero = 0;
            ((BGLayer*)((BGLayer_0204b8d0*)&menu->unknown_138_[0]))->BlitSpriteByIndex(isHero, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&menu->unknown_138_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&menu->unknown_138_[2]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[2]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&menu->unknown_138_[5]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[5]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            menu->unknown_d9c_ |= 0x1000;
            func_ov023_021da274(menu);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            menu->unknown_d9c_ &= ~0x1000;

            menu->unknown_7d0_ = menu->unknown_0_[0].Allocate(0x1000);
            Struct_ov006_02158478_3* window;
            unsigned int screenDataSize = 0x200;
            for (int i = 0; i < 1; i++)
            {
                window = &menu->unknown_370_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)window, &menu->unknown_0_[0], (int)menu->unknown_7d0_, screenDataSize);
                window->unknown_4_ = &menu->unknown_138_[2];
            }
            menu->unknown_1f8_.pBGLayers_98_ = &menu->unknown_138_[2];
            menu->unknown_1f8_.bgLayerCount_b2_ = 1;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)&menu->unknown_1f8_, (TextWindow_0205cf78_2*)menu->unknown_370_, 1);

            menu->unknown_7d4_ = menu->unknown_0_[2].Allocate(0x400);
            for (int i = 0; i < 4; i++)
            {
                window = &menu->unknown_450_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)window, &menu->unknown_0_[2], (int)menu->unknown_7d4_,
                                       data_ov009_0218b990[i]);
                window->unknown_4_ = &menu->unknown_138_[5];
            }
            menu->unknown_2b4_.pBGLayers_98_ = &menu->unknown_138_[5];
            menu->unknown_2b4_.bgLayerCount_b2_ = 1;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)&menu->unknown_2b4_, (TextWindow_0205cf78_2*)menu->unknown_450_, 4);

            int i;
            ((OBJSpriteSet*)((char*)menu->unknown_7d8_))->Reset();
            menu->unknown_7d8_->isSubScreen_50_ = 0;
            menu->unknown_7d8_->inline_ov009_02185634_2(menu->unknown_7dc_, 6);
            menu->unknown_7d8_->pSpriteList_3c_ = menu->unknown_7e0_;
            for (i = 0; i < 6; i++)
                ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)&menu->unknown_7dc_[i]))->Reset();
            ((OBJSpriteSet::List*)((SpriteAnimationList_02043368*)menu->unknown_7e0_))->Reset();

            ((OBJSpriteSet*)((char*)menu->unknown_7e4_))->Reset();
            menu->unknown_7e4_->inline_ov009_02185634(1);
            menu->unknown_7e4_->inline_ov009_02185634_2(menu->unknown_7e8_, 0x19);
            menu->unknown_7e4_->pSpriteList_3c_ = menu->unknown_7ec_;
            for (int i = 0; i < 0x19; i++)
                ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)&menu->unknown_7e8_[i]))->Reset();
            ((OBJSpriteSet::List*)((SpriteAnimationList_02043368*)menu->unknown_7ec_))->Reset();

            menu->unknown_d90_ = loader->QueueLoadFile(((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(1000), NULL);
            menu->unknown_c59_++;
        }
    }
    else if (subStep == 2)
    {
        if (loader->GetTaskStatus(menu->unknown_d90_) != 0)
        {
            char spriteFileName[4];
            void* spritePac;
            unsigned int spritePacLength;
            int spriteFileLength;
            loader->GetLoadedFileByID(menu->unknown_d90_, &spritePac, &spritePacLength);
            int spriteFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)spritePac));
            menu->unknown_0_[6].Reset();
            for (int i = 0; i < spriteFileCount; i++)
            {
                void* spriteFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)spritePac), i, (const char**)((void**)spriteFileName), (unsigned int*)(&spriteFileLength));
                if (spriteFile != NULL)
                {
                    if (i < 4)
                        ((OBJSpriteSet*)(menu->unknown_7d8_))->LoadFromNitroFile((void*)(spriteFile), spriteFileLength, (SafeAllocator*)(&menu->unknown_0_[6]));
                    else
                        ((OBJSpriteSet*)(menu->unknown_7e4_))->LoadFromNitroFile((void*)(spriteFile), spriteFileLength, (SafeAllocator*)(&menu->unknown_0_[6]));
                }
            }
            loader->RemoveTask(menu->unknown_d90_);
            menu->unknown_d90_ = -1;
            menu->unknown_c59_++;
        }
    }
    else
    {
        SetCharacterModelFacing_ov023_021e60e0(menu->unknown_7f0_[0], 0x1eb);
        SetCharacterModelFacing_ov023_021e60e0(menu->unknown_7f0_[1], 0x1eb);
        StartCharacterModelLoad_ov023_021e5974(menu->unknown_7f0_[0], menu->unknown_d88_, (short)menu->unknown_d88_->objectIndex_568_, 0, 0);
        StartCharacterModelLoad_ov023_021e5974(menu->unknown_7f0_[1], menu->unknown_d88_, (short)menu->unknown_d88_->objectIndex_568_, 0, 0);
        menu->unknown_7f8_ = menu->unknown_7f0_[0];
        menu->unknown_7fc_ = menu->unknown_7f0_[1];
        func_ov023_021d99a4(menu);
        func_ov023_021d9c7c(menu);
        func_ov023_021d9da4(menu);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)&menu->unknown_2b4_, 2, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)&menu->unknown_2b4_, 3, 0);
        func_ov009_02185888((Struct_ov009_02185888*)menu->unknown_dc_);
        func_ov009_02185850((Struct_ov009_021847ec*)menu->unknown_dc_);
        menu->unknown_f8_ = &menu->unknown_0_[7];
        menu->unknown_ee_ = 1;
        func_ov009_02185c58((Struct_ov009_02185c58*)menu->unknown_dc_);
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 1);
    }
}

extern "C" ARM void func_ov009_021863d0(CompanionCreationMenu_ov009_021842a0* arg0)
{
    GameState* var0 = GameState::GetInstance();
    GameResources* var1 = (GameResources*)GetResources_0200fb8c((int*)var0);
    if (arg0->subStep_c59_ == 0)
    {
        if (GetBrightness((GameResources*)var1, false) == -16 &&
            GetBrightness((GameResources*)var1, true) == -16)
        {
            if (arg0->flags_d9c_ & 0x80)
                return;
            SetBrightness(var1, 0, 15);
        }
        ConfigureStepCursor_ov009_02188c2c(arg0);
        SetStepCursorLayout_ov009_02188d9c(arg0);
        SetCursorRectToItem_ov009_02188e70(arg0, arg0->gender_da3_);
        arg0->subStep_c59_++;
    }
    if (arg0->subStep_c59_ == 1)
    {
        if (IsBrightnessTransitionActive(var1))
            return;
        arg0->flags_d9c_ |= 1;
        arg0->subStep_c59_++;
    }
    else if (arg0->subStep_c59_ == 2)
    {
        if (arg0->flags_d9c_ & 0x80)
            return;
        ApplyCompanionCreationPick_ov009_02188944(arg0, arg0->gender_da3_);
        arg0->subStep_c59_++;
    }
    else if (arg0->subStep_c59_ == 3)
    {
        int var2 = func_ov009_02188ee8(arg0);
        if (var2 != arg0->step_c58_)
        {
            Struct_ov009_021863d0* var3 = (Struct_ov009_021863d0*)arg0->pNextModel_7fc_;
            if (var3->isLoading_c12_ == 0)
            {
                ClearCharacterModelPartItemId_ov023_021e6158((Struct_ov009_021863d0*)arg0->pNextModel_7fc_, 0);
                ClearCharacterModelPartItemId_ov023_021e6158((Struct_ov009_021863d0*)arg0->pNextModel_7fc_, 2);
                ClearCharacterModelPartItemId_ov023_021e6158((Struct_ov009_021863d0*)arg0->pNextModel_7fc_, 3);
                ClearCharacterModelPartItemId_ov023_021e6158((Struct_ov009_021863d0*)arg0->pNextModel_7fc_, 4);
            }
        }
        if (var2 == -2)
        {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 2);
            return;
        }
        if (var2 == -3)
        {
            if (arg0->unknown_d95_ == 1)
                arg0->flags_d9c_ &= ~0x400;
            else if (arg0->unknown_d95_ == 0)
                *((unsigned char*)var0 + 0x6174) = 0;
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 11);
            return;
        }
        if (var2 >= 101 && var2 <= 108)
        {
            int var4 = var2 - 100;
            if (var4 <= arg0->furthestSteps_da0_[arg0->gender_da3_] && var4 != arg0->step_c58_)
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, (unsigned char)var4);
        }
    }
}

extern "C" ARM void func_ov009_021865dc(CompanionCreationMenu_ov009_021842a0* arg0) {
	unsigned char var0 = arg0->subStep_c59_;
	if (var0 == 0) {
		ConfigureStepCursor_ov009_02188c2c(arg0);
		SetStepCursorLayout_ov009_02188d9c(arg0);
		int var1 = arg0->gender_da3_;
		unsigned char var2 = arg0->bodyTypes_da4_[var1];
		SetCursorRectToItem_ov009_02188e70(arg0, var2);
		arg0->flags_d9c_ |= 1;
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 == 1) {
		if (arg0->flags_d9c_ & 0x80) {
			return;
		}
		int var3 = arg0->gender_da3_;
		unsigned char var4 = arg0->bodyTypes_da4_[var3];
		ApplyCompanionCreationPick_ov009_02188944(arg0, var4);
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 != 2) {
		return;
	}
	int var5 = func_ov009_02188ee8(arg0);
	if (var5 == -2) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 3);
		return;
	}
	if (var5 == -3) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 1);
		return;
	}
	if (var5 < 0x65 || var5 > 0x6c) {
		return;
	}
	int var6 = arg0->gender_da3_;
	int var7 = var5 - 0x64;
	signed char *var8 = arg0->furthestSteps_da0_;
	if (var7 > var8[var6]) {
		return;
	}
	if (var7 == arg0->step_c58_) {
		return;
	}
	SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var7 & 0xff);
}

extern "C" ARM void func_ov009_021866f0(CompanionCreationMenu_ov009_021842a0* arg0) {
    unsigned char var0 = arg0->subStep_c59_;
    if (var0 == 0) {
        ConfigureStepCursor_ov009_02188c2c(arg0);
        SetStepCursorLayout_ov009_02188d9c(arg0);
        int var1 = arg0->gender_da3_;
        unsigned char var2 = arg0->faces_da6_[var1];
        SetCursorRectToItem_ov009_02188e70(arg0, var2);

        Vector3fix var3 = data_ov009_0218b9a4;
        Vector3fix var4 = data_ov009_0218b9b0;
        EaseCameraEyeTo_0202ee38((char*)arg0->camera_924_, (int)&var3, 0x1e000);
        EaseCameraTargetTo_0202ee58((char*)arg0->camera_924_, (int)&var4, 0x1e000);

        arg0->flags_d9c_ |= 1;
        arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
        return;
    }
    if (var0 == 1) {
        if (arg0->flags_d9c_ & 0x80) {
            return;
        }
        int var5 = arg0->gender_da3_;
        unsigned char var6 = arg0->faces_da6_[var5];
        ApplyCompanionCreationPick_ov009_02188944(arg0, var6);
        arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
        return;
    }
    if (var0 != 2) {
        return;
    }

    int var7 = func_ov009_02188ee8(arg0);
    int var8 = 0;
    if (var7 == -2) {
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 6);
        var8 = 1;
    } else if (var7 == -3) {
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 4);
        var8 = 1;
    } else if (var7 >= 0x65 && var7 <= 0x6c) {
        int var9 = arg0->gender_da3_;
        int var10 = var7 - 0x64;
        signed char var11 = arg0->furthestSteps_da0_[var9];
        if (var10 <= var11) {
            signed char var12 = arg0->step_c58_;
            if (var10 != var12) {
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var10 & 0xff);
                var8 = 1;
            }
        }
    }

    if (var8 != 0) {
        Vector3fix var13 = data_ov009_0218b9bc;
        Vector3fix var14 = data_ov009_0218b9c8;
        EaseCameraEyeTo_0202ee38((char*)arg0->camera_924_, (int)&var13, 0x1e000);
        EaseCameraTargetTo_0202ee58((char*)arg0->camera_924_, (int)&var14, 0x1e000);
    }
}

extern "C" ARM void func_ov009_021868c4(CompanionCreationMenu_ov009_021842a0* arg0) {
	unsigned char var0 = arg0->subStep_c59_;
	if (var0 == 0) {
		ConfigureStepCursor_ov009_02188c2c(arg0);
		SetStepCursorLayout_ov009_02188d9c(arg0);
		int var1 = arg0->gender_da3_;
		unsigned char var2 = arg0->hairstyles_dac_[var1];
		SetCursorRectToItem_ov009_02188e70(arg0, var2);
		arg0->flags_d9c_ |= 1;
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 == 1) {
		if (arg0->flags_d9c_ & 0x80) {
			return;
		}
		int var3 = arg0->gender_da3_;
		unsigned char var4 = arg0->hairstyles_dac_[var3];
		ApplyCompanionCreationPick_ov009_02188944(arg0, var4);
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 != 2) {
		return;
	}
	int var5 = func_ov009_02188ee8(arg0);
	if (var5 == -2) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 4);
		return;
	}
	if (var5 == -3) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 2);
		return;
	}
	if (var5 < 0x65 || var5 > 0x6c) {
		return;
	}
	int var6 = arg0->gender_da3_;
	int var7 = var5 - 0x64;
	signed char *var8 = arg0->furthestSteps_da0_;
	if (var7 > var8[var6]) {
		return;
	}
	if (var7 == arg0->step_c58_) {
		return;
	}
	SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var7 & 0xff);
}

extern "C" ARM void func_ov009_021869d8(CompanionCreationMenu_ov009_021842a0* arg0) {
	unsigned char var0 = arg0->subStep_c59_;
	if (var0 == 0) {
		ConfigureStepCursor_ov009_02188c2c(arg0);
		SetStepCursorLayout_ov009_02188d9c(arg0);
		int var1 = arg0->gender_da3_;
		unsigned char var2 = arg0->hairColors_dae_[var1];
		SetCursorRectToItem_ov009_02188e70(arg0, var2);
		arg0->flags_d9c_ |= 1;
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 == 1) {
		if (arg0->flags_d9c_ & 0x80) {
			return;
		}
		int var3 = arg0->gender_da3_;
		unsigned char var4 = arg0->hairColors_dae_[var3];
		ApplyCompanionCreationPick_ov009_02188944(arg0, var4);
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 != 2) {
		return;
	}
	int var5 = func_ov009_02188ee8(arg0);
	if (var5 == -2) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 5);
		return;
	}
	if (var5 == -3) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 3);
		return;
	}
	if (var5 < 0x65 || var5 > 0x6c) {
		return;
	}
	int var6 = arg0->gender_da3_;
	int var7 = var5 - 0x64;
	signed char *var8 = arg0->furthestSteps_da0_;
	if (var7 > var8[var6]) {
		return;
	}
	if (var7 == arg0->step_c58_) {
		return;
	}
	SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var7 & 0xff);
}

extern "C" ARM void func_ov009_02186aec(CompanionCreationMenu_ov009_021842a0* arg0) {
	unsigned char var0 = arg0->subStep_c59_;
	if (var0 == 0) {
		ConfigureStepCursor_ov009_02188c2c(arg0);
		SetStepCursorLayout_ov009_02188d9c(arg0);
		int var1 = arg0->gender_da3_;
		unsigned char var2 = arg0->skinColors_daa_[var1];
		SetCursorRectToItem_ov009_02188e70(arg0, var2);
		arg0->flags_d9c_ |= 1;
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 == 1) {
		if (arg0->flags_d9c_ & 0x80) {
			return;
		}
		int var3 = arg0->gender_da3_;
		unsigned char var4 = arg0->skinColors_daa_[var3];
		ApplyCompanionCreationPick_ov009_02188944(arg0, var4);
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 != 2) {
		return;
	}
	int var5 = func_ov009_02188ee8(arg0);
	if (var5 == -2) {
		const unsigned char var98 = 7;
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var98);
		return;
	}
	if (var5 == -3) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 5);
		return;
	}
	if (var5 < 0x65 || var5 > 0x6c) {
		return;
	}
	int var6 = arg0->gender_da3_;
	int var7 = var5 - 0x64;
	signed char *var8 = arg0->furthestSteps_da0_;
	if (var7 > var8[var6]) {
		return;
	}
	if (var7 == arg0->step_c58_) {
		return;
	}
	SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var7 & 0xff);
}

extern "C" ARM void func_ov009_02186c00(CompanionCreationMenu_ov009_021842a0* arg0)
{
    if (arg0->subStep_c59_ == 0)
    {
        ConfigureStepCursor_ov009_02188c2c(arg0);
        SetStepCursorLayout_ov009_02188d9c(arg0);
        SetCursorRectToItem_ov009_02188e70(arg0, arg0->eyeColors_da8_[arg0->gender_da3_]);
        Vector3fix var0 = data_ov009_0218b9d4;
        Vector3fix var1 = data_ov009_0218b9e0;
        EaseCameraEyeTo_0202ee38((char*)arg0->camera_924_, (int)&var0, 0x1e000);
        EaseCameraTargetTo_0202ee58((char*)arg0->camera_924_, (int)&var1, 0x1e000);
        arg0->targetFacing_804_ = 0x1eb;
        arg0->flags_d9c_ = (arg0->flags_d9c_ | 8) & ~1;
        arg0->subStep_c59_++;
    }
    else if (arg0->subStep_c59_ == 1)
    {
        if (arg0->flags_d9c_ & 0x80)
            return;
        ApplyCompanionCreationPick_ov009_02188944(arg0, arg0->eyeColors_da8_[arg0->gender_da3_]);
        arg0->subStep_c59_++;
    }
    else if (arg0->subStep_c59_ == 2)
    {
        if (!(arg0->flags_d9c_ & 1) && !(arg0->flags_d9c_ & 8))
            arg0->flags_d9c_ |= 1;
        int var2 = func_ov009_02188ee8(arg0);
        int var3 = 0;
        if (var2 == -2)
        {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 8);
            var3 = 1;
        }
        else if (var2 == -3)
        {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 6);
            var3 = 1;
        }
        else if (var2 >= 101 && var2 <= 108)
        {
            int var4 = var2 - 100;
            if (var4 <= arg0->furthestSteps_da0_[arg0->gender_da3_] && var4 != arg0->step_c58_)
            {
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, (unsigned char)var4);
                var3 = 1;
            }
        }
        if (var3)
        {
            Vector3fix var5 = data_ov009_0218b9ec;
            Vector3fix var6 = data_ov009_0218b9f8;
            EaseCameraEyeTo_0202ee38((char*)arg0->camera_924_, (int)&var5, 0x1e000);
            EaseCameraTargetTo_0202ee58((char*)arg0->camera_924_, (int)&var6, 0x1e000);
        }
    }
}

extern "C" ARM void UpdateCompanionCreationNameEntry_ov009_02186e00(CompanionCreationMenu_ov009_021842a0* menu)
{
    if (menu->subStep_c59_ == 0) {
        menu->nameKeyIndex_d8c_ = 0;
        ConfigureStepCursor_ov009_02188c2c(menu);
        SetStepCursorLayout_ov009_02188d9c(menu);
        SetCursorRectToItem_ov009_02188e70(menu, menu->nameKeyIndex_d8c_);
        menu->flags_d9c_ |= 1;
        menu->keyboardPage_d8d_ = menu->drawnKeyboardPage_d8e_ = 0;
        menu->flags_d9c_ &= ~0x800;
        if (menu->nameLengths_d8a_[menu->gender_da3_] != 0 && menu->names_d74_[menu->gender_da3_][8] == 0) {
            for (int i = 1; i < 5; i++) {
                if (menu->names_d74_[menu->gender_da3_][i * 2] == 0) {
                    for (int j = i; j < 5; j++)
                        memcpy(&menu->names_d74_[menu->gender_da3_][j * 2], data_ov009_0218bc59, 2);
                }
            }
            menu->flags_d9c_ |= 0x8000;
        }
        menu->subStep_c59_++;
    } else if (menu->subStep_c59_ == 1) {
        if (menu->flags_d9c_ & 0x80)
            return;
        if (!func_ov009_02185c58((Struct_ov009_02185c58*)menu->bannedWordChecker_dc_))
            return;
        int choice = func_ov009_02188ee8(menu);
        if (choice == -2) {
            func_ov009_0218ad0c((Struct_ov009_0218ad0c*)menu);
        } else if (choice == -3) {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 7);
        } else if (choice >= 101 && choice <= 108) {
            choice -= 100;
            if (choice <= menu->furthestSteps_da0_[menu->gender_da3_] && choice != menu->step_c58_)
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, (unsigned char)choice);
        }
        if (menu->flags_d9c_ & 0x400000) {
            menu->flags_d9c_ |= 0x2000;
            menu->subStep_c59_++;
        }
        if (menu->flags_d9c_ & 0x800) {
            if (choice == -2)
                menu->flags_d9c_ |= 0x1000000;
            Struct_ov005_0215840c_2* memberData = (Struct_ov005_0215840c_2*)menu->pMemberData_d88_;
            sprintf(memberData->name_3c_, gStringFormat_020ef078, menu->names_d74_[menu->gender_da3_]);
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 9);
        }
    } else if (menu->subStep_c59_ == 2) {
        if (g_keyManager.TestKeysPressed(0x401) || g_touchInput.pressed_ != 0) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            menu->flags_d9c_ = (menu->flags_d9c_ & ~0x400000) | 0x2000;
            menu->subStep_c59_ = 1;
        } else if (g_keyManager.TestKeysPressed(2)) {
            menu->flags_d9c_ = (menu->flags_d9c_ & ~0x400000) | 0x2000;
            menu->subStep_c59_ = 1;
        }
    }
}

inline Struct_ov009_0218742c_7* inline_ov009_0218742c_4(Struct_ov009_0218742c* arg0) { return arg0->unknown_14c_; }

extern "C" ARM void UpdateCompanionCreationConfirmation_ov009_0218742c(Struct_ov009_0218742c_6* menu) {
    GameState* gameState = GameState::GetInstance();
    func_020d6c00();
    unsigned int subStep = menu->subStep_c59_;
    if (subStep == 0) {
        func_ov023_021d9f88(menu);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 3, 2);
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 5, 0);
        ++menu->subStep_c59_;
    } else if (subStep == 1) {
        menu->flags_d9c_ |= 0x2000;
        ColorEffect_ConfigureBrightnessAdjust(0x04001050, 1, -8);
        menu->flags_d9c_ &= ~0x1000000;
        ++menu->subStep_c59_;
    } else if (subStep == 2) {
        menu->choiceIndex_d84_ = GetCursorIndex_0205d794((Struct_0205c570*)menu->subWindowManager_2b4_);
        int isCancelled = 0;
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((TextWindowManager_0205da38*)menu->subWindowManager_2b4_, 0x14);
        int isAPressed = g_keyManager.TestKeysPressed(1);
        int isXPressed = g_keyManager.TestKeysPressed(0x400);
        if (isEntryTouchedAgain | (isAPressed | isXPressed)) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            switch (menu->choiceIndex_d84_) {
            case 0: ++menu->subStep_c59_; break;
            case 1: isCancelled = 1; break;
            }
        } else if (g_keyManager.TestKeysPressed(2)) isCancelled = 1;
        if (menu->subStep_c59_ == 3) {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)menu->subWindowManager_2b4_, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 3, 2);
            menu->flags_d9c_ &= ~0x20;
            menu->flags_d9c_ &= ~0x40;
        } else if (isCancelled) {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)menu->subWindowManager_2b4_, 0);
            menu->flags_d9c_ &= ~0x20;
            menu->flags_d9c_ &= ~0x40;
            menu->subStep_c59_ = 255;
        }
    } else if (subStep == 3) {
        ((BGLayer*)((BGLayer_0204b010*)menu->subScreenBGLayer_1b8_))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->SetTileInRectangle(0, 0, 0, 32, 25, 0);
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->CleanIndexBufferCache((const void*)(0));
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->UploadIndexBuffer((const void*)(0));
        if (menu->isCompanion_d95_ == 0) {
            Struct_ov009_0218742c_9* heroData = menu->pMemberData_d88_;
            heroData->color_56a_ = data_ov009_0218a9b4[menu->eyeColors_da8_[menu->gender_da3_]];
            ((Struct_ov009_0218742c_8*)gameState)->isHeroCreated_63d4_ = 1;
            ColorEffect_ConfigureBrightnessAdjust(0x04001050, 1, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 3, 0);
            ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)menu->subWindowManager_2b4_);
            DrawTextWindows_0205d228((TextWindowManager_0205d228*)menu->subWindowManager_2b4_);
            FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)menu->subWindowManager_2b4_);
            CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)menu->subWindowManager_2b4_);
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 10);
        } else if (menu->isCompanion_d95_ == 1) {
            void* var7 = GetParty_02010828(gameState);
            Struct_ov009_0218742c var8;
            InitPattyMember_02086404(&var8);
            SetVocation_02083ca0((unsigned char*)menu->pMemberData_d88_, menu->vocation_da2_);
            menu->pMemberData_d88_->experience_138_[menu->vocation_da2_] = 0;
            menu->pMemberData_d88_->levels_16c_[menu->vocation_da2_] = 1;
            menu->pMemberData_d88_->color_56a_ = NextRandomMax(GetBTRandom(), 16);
            char var9[32];
            int var10 = menu->pMemberData_d88_->vocation_950_;
            sprintf(var9, data_ov009_0218ad2c, var10);
            Struct_ov009_0218742c_2 var11;
            ClearLevelEntries_0208247c(&var11);
            BackgroundLoader::AddLockGlobal();
            unsigned int var12;
            void* var13 = LoadFileIntoMemory(var9, g_fileScratchSpace, &var12);
            if (var13) ReadLevelEntries_02082490(&var11, var13, var12, menu->pMemberData_d88_->levels_16c_[menu->vocation_da2_], 0);
            SetLevelStats_02083cbc(menu->pMemberData_d88_, &var11, var11.unknown_3c_);
            BackgroundLoader::RemoveLockGlobal();
            short* var14 = menu->pMemberData_d88_->equippedItems_488_;
            for (int var15 = 0; var15 < 7; ++var15) {
                void* var16 = FindItemData_020dedd0((ItemTable_0201099c_10*)menu->unknown_a8_, var14[data_ov009_0218aac8[var15].itemSlot_0_]);
                if (var16) memcpy(&menu->pMemberData_d88_->equipment_194_[data_ov009_0218aac8[var15].equipmentSlot_1_], var16, 32);
            }
            CalculatePartyMemberStats_02083e28(menu->pMemberData_d88_, 0);
            ClearPartyMemberFlagsAndRefillHPAndMP_020863c4((unsigned char*)menu->pMemberData_d88_);
            Struct_ov009_0218742c_7* var17 = inline_ov009_0218742c_4(&var8);
            Struct_ov009_0218742c_9* var18 = menu->pMemberData_d88_;
            var17[0].unknown_0_0_ = var18->stats_0_[0].unknown_0_0_;
            var17[0].unknown_1_2_ = var18->stats_0_[0].unknown_1_2_;
            var17[0].unknown_2_4_ = var18->stats_0_[0].unknown_2_4_;
            var17[1].unknown_0_0_ = var18->stats_0_[1].unknown_0_0_;
            var17[1].unknown_1_2_ = var18->stats_0_[1].unknown_1_2_;
            var17[1].unknown_2_4_ = var18->stats_0_[1].unknown_2_4_;
            var17[2].unknown_0_0_ = var18->stats_0_[2].unknown_0_0_;
            var17[2].unknown_1_2_ = var18->maxHP_6c_;
            var17[2].unknown_2_4_ = var18->maxMP_6e_;
            var17[3].inline_ov009_0218742c_3(var18->maxHP_6c_);
            var17[3].unknown_1_2_ = var18->maxMP_6e_;
            var17[3].unknown_2_4_ = var18->attack_70_;
            var17[4].unknown_0_0_ = var18->defense_72_;
            var17[4].unknown_1_2_ = var18->stats_0_[3].unknown_0_0_;
            int var19;
            ClearSpellTable_0209a804(&var19);
            Struct_ov009_0218742c_4 var20;
            LoadSpellTable_0209a810((SpellTable_0201099c_18*)&var19, &var20);
            unsigned char var21 = menu->pMemberData_d88_->vocation_950_;
            unsigned char var22 = menu->pMemberData_d88_->levels_16c_[menu->pMemberData_d88_->vocation_950_];
            Struct_ov009_0218742c_3* var23 = var20.spellsByVocation_10c_[var21];
            for (int var24 = 0; var24 < 20; ++var24) {
                if (var22 >= var23[var24].level_2_ && var23[var24].level_2_ != 0)
                    LearnSpell_02083b60((unsigned char*)menu->pMemberData_d88_, var23[var24].spellId_0_);
            }
            BuildPattyMember_020830cc(menu->pMemberData_d88_, &var8);
            AddPattyMember_02086778(var7, &var8, 0, 0);
            menu->flags_d9c_ |= 0x400;
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 11);
        }
    } else if (subStep == 255) {
        ((BGLayer*)((BGLayer_0204b010*)menu->subScreenBGLayer_1b8_))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->SetTileInRectangle(0, 0, 0, 32, 25, 0);
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->CleanIndexBufferCache((const void*)(0));
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->UploadIndexBuffer((const void*)(0));
        ColorEffect_ConfigureBrightnessAdjust(0x04001050, 1, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 3, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 2, 0);
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 8);
    }
}

extern "C" ARM void UpdateHeroCreationReveal_ov009_02187b34(Struct_ov009_021842a0_7* menu)
{
    GameState* gameState = GameState::GetInstance();
    GameResources* resources = GetResources_0200fb8c((int*)gameState);
    Object3D* shownObject = GetCharacterModelObject_ov023_021e6194(menu->unknown_7f8_);
    unsigned int* globalFlags = func_020d6c00();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (loader == NULL)
        return;
    unsigned int tickCount = gameState->GetTickCount();
    if (tickCount == 0)
        tickCount = 1;
    UpdateFade_ov023_021dac40(menu, tickCount);
    if (CountDownWaitTime_ov009_0218a930((char*)menu, (unsigned int)tickCount) > 0)
        return;

    switch (menu->unknown_c59_)
    {
    case 0:
    {
        menu->unknown_d9c_ &= ~1;
        menu->unknown_804_ = 0x7a;
        menu->unknown_d9c_ |= 8;
        Struct_ov009_0218aa28 eyeDestination = data_ov009_0218ba04;
        Struct_ov009_0218aa28 targetDestination = data_ov009_0218ba10;
        EaseCameraEyeTo_0202ee38(menu->unknown_924_, (int)&eyeDestination, 0x1e000);
        EaseCameraTargetTo_0202ee58(menu->unknown_924_, (int)&targetDestination, 0x1e000);
        menu->unknown_d98_ = 90;
        menu->unknown_d9c_ |= 0x10000;
        StopMusic_0209c678((MusicManager_02109bf4_4*)gMusicManager_02109bf4, 120);
        menu->unknown_c59_ = 1;
        int* taskId = menu->unknown_c5c_;
        for (unsigned char i = 0; i < 3; i++)
            *taskId++ = -1;
        SafeAllocator* allocator = menu->unknown_b8_;
        for (unsigned char i = 0; i < 2; i++, allocator++)
            allocator->Reset();
        break;
    }
    case 1:
        if (menu->unknown_d9c_ & 8)
            break;
        if (IsAnyCameraMotionActive_0202eeb4(menu->unknown_924_) != 0)
            break;
        menu->unknown_d9c_ |= 0x800000;
        if (GetCharacterModelObject_ov023_021e6194(menu->unknown_7f8_)->normalizedAnimationTime_ >= 0xccc)
        {
            LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, 0x6f, 0x6f);
            menu->unknown_c59_ = 2;
        }
        break;
    case 2:
    {
        short wingsFileStringId = menu->unknown_da3_ * 100 + 2001;
        short shownFileStringId = menu->unknown_da3_ * 100 + 2002;
        Struct_ov009_0218aa98 loadList = data_ov009_0218ba4c;
        loadList.entries_0_[0].pAllocator_0_ = menu->unknown_b8_;
        loadList.entries_0_[0].pFileName_4_ = ((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(shownFileStringId);
        loadList.entries_0_[1].pAllocator_0_ = &menu->unknown_b8_[1];
        loadList.entries_0_[1].pFileName_4_ = ((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(wingsFileStringId);
        loadList.entries_0_[2].pAllocator_0_ = menu->unknown_b4_;
        loadList.entries_0_[2].pFileName_4_ = ((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(0x898);
        Struct_ov009_02187b34_2* entry = loadList.entries_0_;
        const char* gp2 = data_ov009_0218bc3e;
        for (; entry->pAllocator_0_ != NULL; entry++)
        {
            int taskId;
            if (entry->taskIndex_8_ == 2)
                taskId = loader->QueueLoadFile(entry->pFileName_4_, entry->pAllocator_0_);
            else
                taskId = loader->QueueLoadFileInGP2(gp2, entry->pFileName_4_, entry->pAllocator_0_);
            menu->unknown_c5c_[entry->taskIndex_8_] = taskId;
        }
        menu->unknown_c59_ = 3;
        break;
    }
    case 3:
    {
        int isLoadDone = 1;
        int* taskId = menu->unknown_c5c_;
        for (unsigned char i = 0; i < 3; i++, taskId++)
        {
            if (*taskId != -1 && loader->GetTaskStatus(*taskId) == 0)
                isLoadDone = 0;
        }
        if (isLoadDone)
            menu->unknown_c59_ = 4;
        break;
    }
    case 4:
    {
        int* taskId = menu->unknown_c5c_;
        for (unsigned char i = 0; i < 3; i++, taskId++)
        {
            if (*taskId == -1)
                continue;
            if (loader->GetTaskStatus(*taskId) == 1)
            {
                unsigned int fileSize = 0;
                void* fileData = NULL;
                loader->GetLoadedFileByID(*taskId, &fileData, &fileSize);
                ObjectArchiveLoadInfo loadInfo;
                loadInfo.unk_0 = 0;
                loadInfo.allocator = NULL;
                loadInfo.unk_14 = 0;
                loadInfo.unk_18 = 0;
                loadInfo.unk_10 = 0;
                loadInfo.packageID = 0;
                loadInfo.fileData = fileData;
                loadInfo.unk_8 = fileSize;
                switch (i)
                {
                case 0:
                    loadInfo.allocator = menu->unknown_b8_;
                    loadInfo.packageID = 1;
                    shownObject->LoadFromCHRArchive(&loadInfo);
                    break;
                case 1:
                    loadInfo.allocator = &menu->unknown_b8_[1];
                    menu->unknown_878_.LoadFromCHRArchive(&loadInfo);
                    break;
                case 2:
                    loadInfo.allocator = menu->unknown_b4_;
                    ((TextureArena*)((TextureVRAMArea_0203d028*)menu->unknown_c68_))->Reset();
                    ((TextureArena*)(menu->unknown_c68_))->Restore();
                    menu->unknown_cd8_.LoadFromCHRArchive(&loadInfo);
                    ((TextureArena*)(menu->unknown_c68_))->Save();
                    break;
                }
            }
            loader->RemoveTask(*taskId);
            *taskId = -1;
        }
        menu->unknown_c59_ = 5;
        shownObject->StopCurrentAnimation();
        shownObject->MaybeSetRegularAnimation(((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(2500), 0);
        Vector3fix rotation;
        memset(&rotation, 0, sizeof(rotation));
        rotation = shownObject->rotation_;
        Struct_ov009_02187b34* appearance = &menu->unknown_d88_->unknown_488_;
        int x;
        int y;
        short widthScale = appearance->widthScale_18_;
        x = ((int)((widthScale / 4096.0f) > 0.0f ? 0.5f + 4096.0f * (widthScale / 4096.0f) : 4096.0f * (widthScale / 4096.0f) - 0.5f));
        y = ((int)((appearance->heightScale_1a_ / 4096.0f) > 0.0f ? 0.5f + 4096.0f * (appearance->heightScale_1a_ / 4096.0f) : 4096.0f * (appearance->heightScale_1a_ / 4096.0f) - 0.5f));
        int z = ((int)((widthScale / 4096.0f) > 0.0f ? 0.5f + 4096.0f * (widthScale / 4096.0f) : 4096.0f * (widthScale / 4096.0f) - 0.5f));
        menu->unknown_878_.SetScale(x, y, z);
        menu->unknown_878_.rotation_ = rotation;
        menu->unknown_878_.StopCurrentAnimation();
        menu->unknown_878_.MaybeSetRegularAnimation(((StringList*)((Struct_0201099c_3*)menu->unknown_e0_))->GetString(2500), 0);
        Vector3fix position;
        position = ((Object3D*)((char*)shownObject + 0x408))->position_;
        menu->unknown_cd8_.rotation_ = rotation;
        menu->unknown_cd8_.position_ = position;
        menu->unknown_cd8_.StopCurrentAnimation();
        menu->unknown_cd8_.MaybeSetRegularAnimation(data_ov009_0218bc71, 0);
        menu->unknown_d9c_ |= 0x200;
        menu->unknown_d96_ = 30;
        menu->unknown_c59_ = 6;
        break;
    }
    case 6:
        PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 0, 0);
        menu->unknown_d96_ = 150;
        menu->unknown_c59_ = 7;
        break;
    case 7:
        SetGlobalFlags_020466e4(globalFlags, 0x100);
        SetBrightness(resources, 16, 40);
        PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 1, 0);
        menu->unknown_c59_ = 8;
        break;
    case 8:
        if (IsBrightnessTransitionActive(resources))
            break;
        ColorEffect_ConfigureBrightnessAdjust(0x04000050, 0x1f, -16);
        ColorEffect_ConfigureBrightnessAdjust(0x04001050, 0x1f, -16);
        menu->unknown_d96_ = 120;
        menu->unknown_c59_ = 9;
        break;
    case 9:
        if (menu->unknown_d96_ > 0)
        {
            unsigned int tickCount = gameState->GetTickCount();
            if (tickCount == 0)
                tickCount = 1;
            menu->unknown_d96_ -= tickCount;
            break;
        }
        SetBrightness(resources, -16, 120);
        menu->unknown_c59_ = 10;
        break;
    case 10:
        if (IsBrightnessTransitionActive(resources))
            break;
        WriteBrightnessRegister_020c39a0(((short*)0x0400006c), -16);
        WriteBrightnessRegister_020c39a0(((short*)0x0400106c), -16);
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x100);
        ColorEffect_ConfigureBrightnessAdjust(0x04000050, 0x1f, 0);
        ColorEffect_ConfigureBrightnessAdjust(0x04001050, 0x1f, 0);
        UnloadExtraSoundSet_0205ebec(&gSoundEffectManager_02108760);
        menu->unknown_c59_ = 11;
        break;
    case 11:
        menu->unknown_c59_ = 0xff;
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 11);
        break;
    }
}

extern "C" ARM void func_ov009_021883cc(unsigned char* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    GameResources* var1 = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
    unsigned char var2 = var0->subStep_c59_;
    if (var2 == 0) {
        SetBrightness(var1, -16, 15);
        ++var0->subStep_c59_;
        return;
    }
    if (var2 != 1 || IsBrightnessTransitionActive(var1))
        return;
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)&var0->windowManagers_1f8_[0], 1);
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)&var0->windowManagers_1f8_[1], 1);
    ColorEffect_ConfigureBrightnessAdjust(0x04001050, 1, 0);
    SetCompanionCreationStep_ov009_021855dc(arg0, 12);
}

extern "C" ARM void ShowNextCompanionModel_ov009_02188454(Struct_ov009_021842a0_8* arg0) {
    if (arg0->unknown_d9c_ & 4) {
        Struct_ov009_021863d0* var0 = arg0->unknown_7fc_;
        if (var0 != NULL && var0->isLoading_c12_ != 0)
            return;

        if (arg0->unknown_d9c_ & 0x40000) {
            SetCharacterModelFacing_ov023_021e60e0(arg0->unknown_7f8_, 0x1eb);
            arg0->unknown_d9c_ &= ~0x40000;
        }
        const Vector3i& var1 = GetCharacterModelRotation_ov023_021e613c(arg0->unknown_7f8_);
        SetCharacterModelRotation_ov023_021e6088(arg0->unknown_7fc_, (Struct_ov009_02188454*)&var1);

        Object3D* var2 = GetCharacterModelObject_ov023_021e6194(arg0->unknown_7f8_);
        Object3D* var3 = GetCharacterModelObject_ov023_021e6194(arg0->unknown_7fc_);
        const BCFG::AnimationRecord* var4 = var3->activeAnimationRecord_;
        int var5 = 0;
        int var6 = 0;
        const BCFG::AnimationRecord* var7 = var2->activeAnimationRecord_;
        if (var4 != NULL)
            var5 = func_020d2ff0(var4->name);
        if (var7 != NULL)
            var6 = func_020d2ff0(var7->name);
        if (var5 == var6 && var7 != NULL) {
            var3->MaybeSetRegularAnimation(var7->name, 0);
            var3->SetCurrentAnimationTime(var2->animationTime_);
        }

        Struct_ov009_021863d0* var8 = arg0->unknown_7f8_;
        arg0->unknown_7f8_ = arg0->unknown_7fc_;
        arg0->unknown_7fc_ = var8;

        if (arg0->unknown_d9c_ & 0x20000) {
            unsigned char var9 = arg0->unknown_da3_;
            Struct_ov009_02187b34* var10 = &arg0->unknown_d88_->unknown_488_;
            unsigned char var11 = arg0->unknown_da4_[var9];
            func_ov009_02188bf8((unsigned char*)arg0, var11, &var10->widthScale_18_, &var10->heightScale_1a_);
            func_ov023_021e5e68(arg0->unknown_7f8_, var10->widthScale_18_, var10->heightScale_1a_);
            func_ov023_021e5e68(arg0->unknown_7fc_, var10->widthScale_18_, var10->heightScale_1a_);
            arg0->unknown_d9c_ &= ~0x20000;
        }
        arg0->unknown_d9c_ &= ~4;
    }
}

extern "C" ARM void func_ov009_021885b8(Struct_ov009_02184a18* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    if (var0->flags_d9c_ & 2) {
        void* var1 = var0->pNextModel_7fc_;
        Struct_ov009_021885b8* var2 = (Struct_ov009_021885b8*)var0->pMemberData_d88_;
        StartCharacterModelLoad_ov023_021e5974(var1, var2, var2->unknown_568_, 0, 0);
        var0->flags_d9c_ = (var0->flags_d9c_ | 4) & ~2;
    }
}

extern "C" ARM void func_ov009_021893c4(Struct_ov009_021842a0_9* arg0, unsigned int arg1)
{
    if (arg0->unknown_d9c_ & 8)
    {
        int var0 = 0;
        Vector3i var1 = GetCharacterModelRotation_ov023_021e613c(arg0->unknown_7f8_);
        int var2;
        int var3 = var1.y;
        int var4 = fix32ReduceAngle0To2Pi(arg0->unknown_804_ - var3);
        if (var4 >= 0 && var4 < 0x3244)
        {
            var2 = var3 + var4 / 12;
            for (unsigned int var5 = 0; var5 < arg1 - 1; var5++)
                var2 += fix32ReduceAngle0To2Pi(arg0->unknown_804_ - var2) / 12;
        }
        else if (var4 >= 0x3244 && var4 < 0x6488)
        {
            var2 = var3 - (0x6488 - var4) / 12;
            for (unsigned int var6 = 0; var6 < arg1 - 1; var6++)
                var2 -= (0x6488 - fix32ReduceAngle0To2Pi(arg0->unknown_804_ - var2)) / 12;
        }
        SetCharacterModelFacing_ov023_021e60e0(arg0->unknown_7f8_, fix32ReduceAngle0To2Pi(var2));
        int var7 = fix32ReduceAngle0To2Pi(arg0->unknown_804_ - var2);
        if ((var7 < 0 ? -var7 : var7) < 40)
            var0 = 1;
        else if (((0x6488 - var7) < 0 ? -(0x6488 - var7) : (0x6488 - var7)) < 40)
            var0 = 1;
        if (var0)
        {
            SetCharacterModelFacing_ov023_021e60e0(arg0->unknown_7f8_, fix32ReduceAngle0To2Pi(arg0->unknown_804_));
            arg0->unknown_804_ = 0;
            arg0->unknown_d9c_ &= ~8;
        }
    }
    else if (arg0->unknown_d9c_ & 1)
    {
        int var8 = 0;
        int var9 = 0;
        int var10 = 0;
        int var11;
        int var12;
        g_touchInput.GetTouchPoint(&var11, &var12);
        if (g_touchInput.pressed_ != 0 || (g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0) ||
            g_touchInput.released_ != 0)
        {
            var10 = 1;
            if (var12 >= 0xa9 && var12 <= 0xb1)
            {
                if (var11 >= 0xe && var11 <= 0x17)
                    var8 = 1;
                if (var11 >= 0x3b && var11 <= 0x44)
                    var9 = 1;
            }
        }
        if (var10 == 0)
        {
            if (g_keyManager.TestKeysHeld(0x200))
                var8 = 1;
            if (g_keyManager.TestKeysHeld(0x100))
                var9 = 1;
        }
        if (var8 != 0 && var9 != 0)
        {
            arg0->unknown_804_ = 0x1eb;
            arg0->unknown_d9c_ |= 8;
        }
        else if (var8 != 0 || var9 != 0)
        {
            Vector3i var13 = GetCharacterModelRotation_ov023_021e613c(arg0->unknown_7f8_);
            if (var8 != 0)
                var13.y += (int)(4096.0f * (0.08f * arg1));
            if (var9 != 0)
                var13.y -= (int)(4096.0f * (0.08f * arg1));
            var13.y = fix32ReduceAngle0To2Pi(var13.y);
            SetCharacterModelRotation_ov023_021e6088(arg0->unknown_7f8_, (Struct_ov009_02188454*)&var13);
        }
    }
}

extern "C" ARM void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex)
{
    Struct_ov009_02187b34_3* appearance = &((Struct_ov005_0215840c_4*)menu->pMemberData_d88_)->appearance_488_;
    int step = menu->step_c58_;
    if (step == 1)
    {
        appearance->gender_14_0_ = pickIndex;
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 0);
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 2);
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 3);
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 2)
    {
        func_ov009_02188bf8((unsigned char*)menu, pickIndex, &appearance->widthScale_18_, &appearance->heightScale_1a_);
        func_ov023_021e5e68(menu->pShownModel_7f8_, appearance->widthScale_18_, appearance->heightScale_1a_);
        func_ov023_021e5e68(menu->pNextModel_7fc_, appearance->widthScale_18_, appearance->heightScale_1a_);
    }
    else if (step == 5)
    {
        appearance->equippedItems_0_[2] = func_ov009_02188b14(menu, 5, pickIndex) + 0x233c;
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 2);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 3)
    {
        appearance->equippedItems_0_[3] = func_ov009_02188b14(menu, 3, pickIndex) + 0x2328;
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 3);
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 4)
    {
        appearance->hairColor_15_0_ = pickIndex;
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 6)
    {
        appearance->skinColor_14_1_ = pickIndex;
        StageCharacterModelPalettes_ov023_021e540c(menu->pShownModel_7f8_);
    }
    else if (step == 7)
    {
        appearance->eyeColor_14_4_ = pickIndex;
        StageCharacterModelPalettes_ov023_021e540c(menu->pShownModel_7f8_);
    }
}

extern "C" ARM int func_ov009_02188b14(void* arg0, int arg1, int arg2) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    Struct_ov009_0218a9bc var1 = *(Struct_ov009_0218a9bc*)data_ov009_0218b998;
    if (arg1 == 5) {
        if (var0->gender_da3_) {
            var1.unknown_0_[0] = 1;
            var1.unknown_0_[1] = 0;
        } else {
            var1.unknown_0_[0] = 4;
            var1.unknown_0_[1] = 0;
            var1.unknown_0_[2] = 1;
            var1.unknown_0_[3] = 2;
            var1.unknown_0_[4] = 3;
        }
        return var1.unknown_0_[arg2];
    }
    if (arg1 == 3) {
        if (var0->gender_da3_) {
            var1.unknown_0_[0] = 6;
            var1.unknown_0_[1] = 0;
            var1.unknown_0_[2] = 1;
            var1.unknown_0_[3] = 2;
            var1.unknown_0_[4] = 3;
            var1.unknown_0_[5] = 4;
            var1.unknown_0_[6] = 5;
        }
        return var1.unknown_0_[arg2];
    }
    return arg2;
}

extern "C" ARM void func_ov009_02188bf8(unsigned char* arg0, int arg1, short* arg2, short* arg3) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    if (var0->gender_da3_ == 0) {
        switch (arg1) {
        case 0: *arg2 = 0xeb8; *arg3 = 0x109f; break;
        case 1: *arg2 = 0xe35; *arg3 = 0x1028; break;
        case 2: *arg2 = 0xf0a; *arg3 = 0xfae; break;
        case 3: *arg2 = 0x1024; *arg3 = 0xf33; break;
        case 4: *arg2 = 0xf1e; *arg3 = 0xeb4; break;
        }
    } else {
        switch (arg1) {
        case 0: *arg2 = 0xeb8; *arg3 = 0x1051; break;
        case 1: *arg2 = 0xe39; *arg3 = 0xffb; break;
        case 2: *arg2 = 0xee1; *arg3 = 0xf85; break;
        case 3: *arg2 = 0x1024; *arg3 = 0xf33; break;
        case 4: *arg2 = 0xeb8; *arg3 = 0xeb4; break;
        }
    }
}

extern "C" ARM void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu) {
    int columnCount, rowCount, itemCount, pageCount, index;
    signed char step = menu->step_c58_;

    switch (step) {
    case 1:
        columnCount = 1;
        rowCount = 2;
        itemCount = rowCount;
        pageCount = columnCount;
        index = menu->gender_da3_;
        break;
    case 2: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 5;
        rowCount = 1;
        itemCount = columnCount;
        pageCount = rowCount;
        index = menu->bodyTypes_da4_[gender];
        break;
    }
    case 3: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 5;
        rowCount = 2;
        index = menu->hairstyles_dac_[gender];
        itemCount = 0xa;
        pageCount = 1;
        break;
    }
    case 4: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 5;
        rowCount = 2;
        index = menu->hairColors_dae_[gender];
        itemCount = 0xa;
        pageCount = 1;
        break;
    }
    case 5: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 5;
        rowCount = 2;
        index = menu->faces_da6_[gender];
        itemCount = 0xa;
        pageCount = 1;
        break;
    }
    case 6: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 4;
        rowCount = 2;
        index = menu->skinColors_daa_[gender];
        itemCount = 8;
        pageCount = 1;
        break;
    }
    case 7: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 4;
        rowCount = 2;
        index = menu->eyeColors_da8_[gender];
        itemCount = 8;
        pageCount = 1;
        break;
    }
    case 8:
        columnCount = 0xb;
        rowCount = 6;
        itemCount = 0x42;
        pageCount = 1;
        index = menu->nameKeyIndex_d8c_;
        break;
    default:
        break;
    }

    KeyMenuCursor_ov009_02188c2c* cursor = &menu->keyCursor_bec_;
    InitKeyMenuCursor_0205bef8((struct KeyMenuCursor_0205bef8*)cursor);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)cursor, columnCount, rowCount, 1);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)cursor, itemCount);
    cursor->pageCount_4_ = pageCount;
    SetMenuCursorIndex_0205bb04((struct MenuCursor_0205bb04*)cursor, index);
    cursor->hasRowWrap_3d_ = 0;
}


extern "C" ARM void SetStepCursorLayout_ov009_02188d9c(void *menu) {
	int *layout = (int*)((char*)menu + (0xbf0));
	int rowStart;

	func_ov009_021847c4((struct Struct_ov009_021847c4_2*)layout);

	rowStart = 0;
	while (data_ov009_0218bb6c[rowStart] >= 0) {
		if (*(signed char*)((char*)menu + (0xc1c)) == data_ov009_0218bb6c[rowStart]) {
			int leftIndex = rowStart + 1;
			int topIndex = rowStart + 2;
			int widthIndex = rowStart + 3;
			int heightIndex = rowStart + 4;
			int columnSpacingIndex = rowStart + 5;
			int rowSpacingIndex = rowStart + 6;
			int columnCountIndex = rowStart + 7;
			int rowCountIndex = rowStart + 8;
			layout[0] = data_ov009_0218bb6c[leftIndex];
			layout[1] = data_ov009_0218bb6c[topIndex];
			layout[2] = data_ov009_0218bb6c[widthIndex];
			layout[3] = data_ov009_0218bb6c[heightIndex];
			layout[4] = data_ov009_0218bb6c[columnSpacingIndex];
			layout[5] = data_ov009_0218bb6c[rowSpacingIndex];
			layout[6] = data_ov009_0218bb6c[columnCountIndex];
			layout[7] = data_ov009_0218bb6c[rowCountIndex];
			return;
		}
		rowStart += 9;
	}
}

extern "C" ARM void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index) {
    CursorLayout_ov009_02188e70* layout = &menu->cursorLayout_c2c_;
    int top;
    int width;
    int height;
    int rowSpacing;
    int columnCount = layout->columnCount_18_;
    top = layout->top_4_;
    width = layout->width_8_;
    height = layout->height_c_;
    rowSpacing = layout->rowSpacing_14_;
    int column = index % columnCount;
    int row = index / columnCount;
    menu->cursorX_c4c_ = layout->columnSpacing_10_ * column + layout->left_0_;
    menu->cursorY_c4e_ = rowSpacing * row + top;
    menu->cursorWidth_c50_ = width;
    menu->cursorHeight_c52_ = height;
    if (menu->step_c58_ == 8) {
        if (column >= 5)
            menu->cursorX_c4c_ += 8;
        if (column == columnCount - 1) {
            menu->cursorX_c4c_ += 16;
            menu->cursorWidth_c50_ += 8;
            if (row == 5)
                menu->cursorWidth_c50_ += 8;
        }
    }
    menu->pickX_c54_ = menu->cursorX_c4c_;
    menu->pickY_c56_ = menu->cursorY_c4e_;
}

static inline unsigned char inline_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0) { return arg0->skinColors_daa_[arg0->gender_da3_]; }

static inline unsigned char inline_ov009_02188ee8_2(CompanionCreationMenu_ov009_021842a0* arg0) { return arg0->eyeColors_da8_[arg0->gender_da3_]; }

static inline unsigned char inline_ov009_02188ee8_3(CompanionCreationMenu_ov009_021842a0* arg0) { return arg0->hairColors_dae_[arg0->gender_da3_]; }

#define RESET_NAVIGATION(columns, rows, total, selected) \
    KeyMenuCursor_ov009_02188c2c* navigation = &arg0->keyCursor_bec_; \
    InitKeyMenuCursor_0205bef8((KeyMenuCursor_0205bef8*)navigation); \
    SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)navigation, columns, rows, 1); \
    SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)navigation, total); \
    navigation->pageCount_4_ = 1; \
    SetMenuCursorIndex_0205bb04(navigation, selected); \
    navigation->hasRowWrap_3d_ = 0

#define TAB_CURSOR(selected) \
    arg0->cursorX_c4c_ = ((selected) << 4) + 0x78; \
    arg0->cursorY_c4e_ = 8; \
    arg0->cursorWidth_c50_ = 16; \
    arg0->cursorHeight_c52_ = 16

extern "C" ARM int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0)
{
    arg0->flags_d9c_ &= ~0x20;
    arg0->flags_d9c_ &= ~0x40;
    int var0 = -1;
    int var1 = -1;
    int var2, var3;
    g_touchInput.GetTouchPoint(&var2, &var3);
    int var4 = 0;
    if (g_touchInput.pressed_) {
        var4 = 1;
        var1 = func_ov009_0218a8b4((Struct_ov009_02189854_2*)arg0, var2, var3);
        arg0->unknown_d8c_ = var1;
        if ((unsigned int)(var1 + 3) <= 1) {
            if (var1 == -2) arg0->flags_d9c_ |= 0x20;
            else if (var1 == -3) arg0->flags_d9c_ |= 0x40;
            var0 = var1;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        } else if (var1 >= 101 && var1 <= 108) {
            var0 = var1;
            if (var1 - 100 <= arg0->furthestSteps_da0_[arg0->gender_da3_] && var1 - 100 != arg0->step_c58_)
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        } else if (var1 >= 0) {
            SetMenuCursorIndex_0205bb04(&arg0->keyCursor_bec_, var1);
            if (arg0->step_c58_ == 8) {
                func_ov009_0218aab0(arg0, (unsigned char)var1);
                if (arg0->flags_d9c_ & 0x200000) {
                    arg0->flags_d9c_ &= ~0x200000;
                    var0 = -2;
                }
                arg0->flags_d9c_ |= 0x100;
            }
            arg0->pickX_c54_ = arg0->cursorX_c4c_;
            arg0->pickY_c56_ = arg0->cursorY_c4e_;
        }
    } else if (g_touchInput.isRepeatValid_ && g_touchInput.currentReading_.isHeld) var4 = 1;
    else if (g_touchInput.released_) var4 = 1;
    if (!var4) {
        unsigned int var5 = GameState::GetInstance()->GetTickCount();
        if (!var5) var5 = 1;
        int var6 = arg0->keyCursor_bec_.unknown_1c_;
        if (UpdateKeyMenuCursor_0205bf58(&arg0->keyCursor_bec_, var5))
            var1 = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->keyCursor_bec_);
        if (arg0->step_c58_ == 8) {
            int var7 = arg0->keyCursor_bec_.unknown_c_;
            int var8 = GetMenuCursorItemCount_0205bafc(&arg0->keyCursor_bec_);
            if (var7 == 1 && var8 == 8) {
                if (var1 >= arg0->furthestSteps_da0_[arg0->gender_da3_]) {
                    SetMenuCursorIndex_0205bb04(&arg0->keyCursor_bec_, arg0->furthestSteps_da0_[arg0->gender_da3_] - 1);
                    var1 = arg0->furthestSteps_da0_[arg0->gender_da3_] - 1;
                }
                if (g_keyManager.TestKeysPressed(0x80)) {
                    RESET_NAVIGATION(11, 6, 66, arg0->nameKeyIndex_d8c_);
                    SetMenuCursorIndex_0205bb04(&arg0->keyCursor_bec_, arg0->keyCursor_bec_.unknown_18_);
                    arg0->nameKeyIndex_d8c_ = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->keyCursor_bec_);
                    arg0->flags_d9c_ |= 0x2000;
                    SetCursorRectToItem_ov009_02188e70(arg0, GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->keyCursor_bec_));
                    return -1;
                }
                if (var1 >= 0) { TAB_CURSOR(var1); }
                if (g_keyManager.TestKeysPressed(1)) {
                    var0 = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->keyCursor_bec_) + 101;
                    if (var0 - 100 <= arg0->furthestSteps_da0_[arg0->gender_da3_] && var0 - 100 != arg0->step_c58_)
                        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
                } else if (g_keyManager.TestKeysPressed(2)) {
                    if (memcmp(arg0->names_d74_[arg0->gender_da3_], (const void*)((StringList*)(&arg0->stringList_e0_))->GetString(0x4272), 10) == 0)
                        var0 = -3;
                    else {
                        func_ov009_0218b200(arg0, 0);
                        arg0->flags_d9c_ |= 0x8100;
                    }
                }
                return var0;
            } else if (var7 == 6) {
                if (g_keyManager.TestKeysPressed(0x40) && var6 == 0) {
                    RESET_NAVIGATION(8, 1, 8, arg0->step_c58_ - 1);
                    navigation->unknown_3c_ = 0;
                    TAB_CURSOR(arg0->step_c58_ - 1);
                    arg0->flags_d9c_ |= 0x2000;
                    return -1;
                }
                if (g_keyManager.TestKeysPressed(8)) {
                    func_ov009_0218ad0c((Struct_ov009_0218ad0c*)arg0);
                } else if (g_keyManager.TestKeysPressed(4)) {
                    func_ov009_0218b850(arg0);
                    arg0->flags_d9c_ |= 0x8100;
                } else if (g_keyManager.TestKeysPressed(1)) {
                    if (func_ov009_0218aab0(arg0, arg0->nameKeyIndex_d8c_) && arg0->nameLengths_d8a_[arg0->gender_da3_] == 5) {
                        var1 = 65;
                        SetMenuCursorIndex_0205bb04(&arg0->keyCursor_bec_, var1);
                    }
                    if (!(arg0->flags_d9c_ & 0x200000)) arg0->flags_d9c_ |= 0xa100;
                    else {
                        func_ov009_0218ad0c((Struct_ov009_0218ad0c*)arg0);
                        arg0->flags_d9c_ &= ~0x200000;
                    }
                } else if (g_keyManager.TestKeysPressed(2)) {
                    if (memcmp(arg0->names_d74_[arg0->gender_da3_], (const void*)((StringList*)(&arg0->stringList_e0_))->GetString(0x4272), 10) == 0)
                        var0 = -3;
                    else {
                        func_ov009_0218b200(arg0, 0);
                        arg0->flags_d9c_ |= 0x8100;
                    }
                }
            }
        } else if (arg0->step_c58_ != 8) {
            int var9 = arg0->keyCursor_bec_.unknown_c_;
            int var10 = GetMenuCursorItemCount_0205bafc(&arg0->keyCursor_bec_);
            if (var9 == 1 && var10 == 8) {
                if (var1 >= arg0->furthestSteps_da0_[arg0->gender_da3_]) {
                    SetMenuCursorIndex_0205bb04(&arg0->keyCursor_bec_, arg0->furthestSteps_da0_[arg0->gender_da3_] - 1);
                    var1 = arg0->furthestSteps_da0_[arg0->gender_da3_] - 1;
                }
                if (g_keyManager.TestKeysPressed(0x80)) {
                    ConfigureStepCursor_ov009_02188c2c(arg0);
                    arg0->flags_d9c_ |= 0x2000;
                    SetCursorRectToItem_ov009_02188e70(arg0, GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->keyCursor_bec_));
                    return -1;
                }
                if (var1 >= 0) { TAB_CURSOR(var1); }
                if (g_keyManager.TestKeysPressed(1)) {
                    var0 = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&arg0->keyCursor_bec_) + 101;
                    if (var0 - 100 <= arg0->furthestSteps_da0_[arg0->gender_da3_] && var0 - 100 != arg0->step_c58_)
                        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
                } else if (g_keyManager.TestKeysPressed(2)) var0 = -3;
                return var0;
            }
            if (g_keyManager.TestKeysPressed(0x40) && var6 == 0) {
                RESET_NAVIGATION(8, 1, 8, arg0->step_c58_ - 1);
                navigation->unknown_3c_ = 0;
                TAB_CURSOR(arg0->step_c58_ - 1);
                arg0->flags_d9c_ |= 0x2000;
                return -1;
            }
            if (g_keyManager.TestKeysPressed(1)) {
                var0 = -2;
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            } else if (g_keyManager.TestKeysPressed(2)) var0 = -3;
        }
    }
    arg0->flags_d9c_ &= ~0x10;
    if (var1 >= 0 && !(var1 >= 101 && var1 <= 108)) {
        switch (arg0->step_c58_) {
        case 1: if (arg0->gender_da3_ != var1) arg0->flags_d9c_ |= 0x10; arg0->gender_da3_ = var1; break;
        case 2: if (arg0->bodyTypes_da4_[arg0->gender_da3_] != var1) arg0->flags_d9c_ |= 0x10; arg0->bodyTypes_da4_[arg0->gender_da3_] = var1; break;
        case 3: if (arg0->hairstyles_dac_[arg0->gender_da3_] != var1) arg0->flags_d9c_ |= 0x10; arg0->hairstyles_dac_[arg0->gender_da3_] = var1; break;
        case 4: if (arg0->hairColors_dae_[arg0->gender_da3_] != var1) arg0->flags_d9c_ |= 0x10; arg0->hairColors_dae_[arg0->gender_da3_] = var1; break;
        case 5: if (arg0->faces_da6_[arg0->gender_da3_] != var1) arg0->flags_d9c_ |= 0x10; arg0->faces_da6_[arg0->gender_da3_] = var1; break;
        case 6: if (arg0->skinColors_daa_[arg0->gender_da3_] != var1) arg0->flags_d9c_ |= 0x10; arg0->skinColors_daa_[arg0->gender_da3_] = var1; break;
        case 7: if (arg0->eyeColors_da8_[arg0->gender_da3_] != var1) arg0->flags_d9c_ |= 0x10; arg0->eyeColors_da8_[arg0->gender_da3_] = var1; break;
        case 8: if (arg0->nameKeyIndex_d8c_ != var1) arg0->flags_d9c_ |= 0x10; arg0->nameKeyIndex_d8c_ = var1; break;
        }
    }
    if (arg0->flags_d9c_ & 0x10) {
        if (arg0->step_c58_ != 8 || !var4) PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 2, 0);
        ApplyCompanionCreationPick_ov009_02188944(arg0, var1);
        if (arg0->step_c58_ == 1) {
            Struct_ov009_02187b34_4* var11 = &((Struct_ov005_0215840c_5*)arg0->pMemberData_d88_)->unknown_488_;
            arg0->flags_d9c_ |= 0x60000;
            unsigned char var12 = inline_ov009_02188ee8(arg0);
            var11->unknown_14_1_ = var12;
            unsigned char var13 = inline_ov009_02188ee8_2(arg0);
            var11->unknown_14_4_ = var13;
            unsigned char var14 = inline_ov009_02188ee8_3(arg0);
            var11->unknown_15_0_ = var14;
            var11->unknown_0_[2] = func_ov009_02188b14(arg0, 5, arg0->faces_da6_[arg0->gender_da3_]) + 0x233c;
            var11->unknown_0_[3] = func_ov009_02188b14(arg0, 3, arg0->hairstyles_dac_[arg0->gender_da3_]) + 0x2328;
        }
        if (!var4) SetCursorRectToItem_ov009_02188e70(arg0, var1);
        arg0->flags_d9c_ |= 0x6100;
    }
    return var0;
}

extern "C" int func_ov009_0218a8b4(Struct_ov009_02189854_2* arg0, int arg1, int arg2) {
        if (arg2 >= 0xa9 && arg2 <= 0xb8) {
            if (arg1 >= 0x98 && arg1 <= 0xc7)
                return -2;
            if (arg1 >= 0xd2 && arg1 <= 0xf9)
                return -3;
        }
        if (arg2 >= 8 && arg2 <= 24) {
            for (int var0 = 0; var0 < 8; ++var0) {
                int var1 = (var0 << 4) + 0x78;
                int var2 = var1 + 16;
                if (arg1 >= var1 && arg1 <= var2)
                    return var0 + 0x65;
            }
        }

        int var13;
        Struct_ov009_02189854* var3 = &arg0->unknown_c2c_;
        int var4 = var3->unknown_8_;
        int var5 = var3->unknown_c_;
        int var6 = var3->unknown_10_;
        int var7 = var3->unknown_14_;
        int var8 = var3->unknown_18_;
        int var9 = var3->unknown_1c_;
        int var10 = -4;
        for (int var11 = 0; var11 < var9; ++var11) {
            for (int var12 = 0; var12 < var8; ++var12) {
                var13 = var3->unknown_0_ + var6 * var12;
                if (arg0->unknown_c58_ == 8) {
                    if (var12 >= 5)
                        var13 += 8;
                    if (var12 == var8 - 1) {
                        var4 = 0x18;
                        var13 += 0x10;
                        if (var11 == 5)
                            var4 += 8;
                    }
                }
                int var14 = var13 + var4;
                if (arg1 >= var13 && arg1 <= var14) {
                    int var15 = var3->unknown_4_ + var7 * var11;
                    int var16 = var15 + var5;
                    if (arg2 >= var15 && arg2 <= var16) {
                        var10 = var12 + var11 * var8;
                        arg0->unknown_c4c_ = var13;
                        arg0->unknown_c4e_ = var15;
                        arg0->unknown_c50_ = var4;
                        arg0->unknown_c52_ = var5;
                        break;
                    }
                }
            }
            if (var10 >= 0)
                break;
            if (arg0->unknown_c58_ == 8)
                var4 = var3->unknown_8_;
        }

        int var17 = arg0->unknown_bf8_;
        int var18 = GetMenuCursorItemCount_0205bafc(arg0->unknown_bec_);
        if (var17 == 1 && var18 == 8 && var10 >= 0 && var10 != 0x65 && var10 != 0x6c) {
            ConfigureStepCursor_ov009_02188c2c((CompanionCreationMenu_ov009_021842a0*)arg0);
            SetMenuCursorIndex_0205bb04(arg0->unknown_bec_, var10);
            arg0->unknown_d9c_ |= 0x2000;
            int var19 = GetMenuCursorIndex_0205bb84(arg0->unknown_bec_);
            SetCursorRectToItem_ov009_02188e70((CompanionCreationMenu_ov009_021842a0*)arg0, var19);
        }
        return var10;
    }

extern "C" ARM int func_ov009_0218aab0(CompanionCreationMenu_ov009_021842a0* arg0, unsigned char arg1)
{
    GetMessageWindow_020421a0();
    char var0[3] = {};
    int var1 = -1;
    int var2 = 0;
    const char* var3 = (const char*)((StringList*)(&arg0->stringList_e0_))->GetString((short)(arg0->keyboardPage_d8d_ + 0x4268));
    memcpy(var0, var3 + arg1 * 2, 2);
    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    if (memcmp(var0, data_ov009_0218bc73, 2) == 0) {
        arg0->flags_d9c_ |= 0x200000;
    } else if (memcmp(var0, data_ov009_0218bc76, 2) == 0) {
        func_ov009_0218b200(arg0, 0);
        var1 = arg0->nameLengths_d8a_[arg0->gender_da3_];
    } else if (memcmp(var0, data_ov009_0218bc79, 2) == 0) {
        arg0->keyboardPage_d8d_ = 0;
        arg0->flags_d9c_ |= 0x2000;
    } else if (memcmp(var0, data_ov009_0218bc7c, 2) == 0) {
        arg0->keyboardPage_d8d_ = 1;
        arg0->flags_d9c_ |= 0x2000;
    } else if (memcmp(var0, data_ov009_0218bc7f, 2) == 0) {
        func_ov009_0218b2e8(arg0);
        var1 = arg0->nameLengths_d8a_[arg0->gender_da3_] - 1;
    } else if (memcmp(var0, data_ov009_0218bc82, 2) == 0) {
        func_ov009_0218b680(arg0);
        var1 = arg0->nameLengths_d8a_[arg0->gender_da3_] - 1;
    } else if (memcmp(var0, data_ov009_0218bc85, 2) == 0) {
    } else if (memcmp(var0, data_ov009_0218bc88, 2) == 0) {
        if (arg0->unknown_d95_ == 1) {
            func_ov009_0218b850(arg0);
            arg0->flags_d9c_ |= 0x8000;
        }
    } else {
        var1 = arg0->nameLengths_d8a_[arg0->gender_da3_];
        if (var1 >= 5) --var1;
        memcpy(&arg0->names_d74_[arg0->gender_da3_][var1 * 2], var0, 2);
        arg0->nameLengths_d8a_[arg0->gender_da3_] = var1 + 1;
        var2 = 1;
    }
    if (var1 >= 0) arg0->flags_d9c_ |= 0x8000;
    return var2;
}

extern "C" ARM void func_ov009_0218ad0c(Struct_ov009_0218ad0c* arg0) {
    char var0[11];
    int var1;
    int var5;
    int var6;
    int var8;
    char* var7;
    int var10;
    Struct_ov009_0218ad0c_2* var13;
    int var12;
    Struct_ov009_0218ad0c_2* var24;
    unsigned int var15;
    Struct_ov009_0218ad0c_2* var11;
    int var16;
    int var17;
    int var18;
    char* var19;
    unsigned int var20;
    Struct_ov009_0218ad0c_2* var21;
    char* var23;
    int var26;
    int var27;
    char* var28;
    char* var14;
    char* var25;
    int var29;
    int var30;
    int var4;
    char* var3;
    __clear(var0, 11);
    memcpy(var0, arg0->unknown_d74_[arg0->unknown_d67_], 11);
    for (var1 = 1; var1 < 5; var1++) {
        char var2[3];
        __clear(var2, 3);
        memcpy(var2, var0 + var1 * 2, 2);
        if (memcmp(var2, data_ov009_0218bc59, 2) == 0) {
            memset(var0 + var1 * 2, 0, 11 - var1 * 2);
            break;
        }
    }
    var3 = var0;
    var4 = strlen(var3);
    var7 = arg0->unknown_dc_.unknown_c_;
    if (var7 == NULL || (var8 = arg0->unknown_dc_.unknown_10_) == 0) {
        var6 = 0;
    } else {
        while (*var7 != 0 && var8 > 0) {
            var10 = strlen(var7);
            if (var4 == var10 && strcmp(var0, var7) == 0) {
                var6 = 1;
                goto found1;
            }
            var8 -= var10 + 1;
            var7 += var10 + 1;
        }
        var6 = 0;
    }
found1:
    if (var6 != 0) {
        var5 = 1;
        goto done;
    }
    while (*var3 != 0 || var4 > 2) {
        var12 = arg0->unknown_dc_.unknown_0_0_;
        if (var12 <= 0 || (var13 = arg0->unknown_dc_.unknown_4_) == NULL) {
            var13 = NULL;
        }
        var14 = arg0->unknown_dc_.unknown_8_;
        var15 = func_ov009_0218b150(((unsigned char)var3[0] << 8) | (unsigned char)var3[1]);
        var16 = 0;
        var17 = var12 - 1;
        while (var16 <= var17) {
            var18 = var16 + (var17 - var16 + 1) / 2;
            var19 = var14 + var13[var18].unknown_0_5_;
            var20 = ((unsigned char)var19[0] << 8) | (unsigned char)var19[1];
            var21 = &var13[var18];
            if (var15 == var20) {
                var11 = var21 - 1;
                while (var11 >= var13) {
                    var23 = var14 + var11->unknown_0_5_;
                    if (var15 != (((unsigned char)var23[0] << 8) | (unsigned char)var23[1])) {
                        break;
                    }
                    var21 = var11;
                    var11--;
                }
                var24 = var13 + var12;
                for (var11 = var21; var11 < var24; var11++) {
                    var25 = var14 + var11->unknown_0_5_;
                    if (var15 != (((unsigned char)var25[0] << 8) | (unsigned char)var25[1])) {
                        break;
                    }
                    var26 = var11->unknown_0_0_ ? var11->unknown_0_1_ * 2 : var11->unknown_0_1_;
                    if (var26 <= var4) {
                        var28 = var3;
                        while (*var28 != 0 && var26 > 0) {
                            var29 = (*var28 & 0x80) ? 2 : 1;
                            if (func_ov009_0218b150(func_ov009_0218b1e8((unsigned char*)var28, var29)) != func_ov009_0218b1e8((unsigned char*)var25, var29)) {
                                var27 = 0;
                                goto cmp;
                            }
                            var25 += var29;
                            var28 += var29;
                            var26 -= var29;
                        }
                        var27 = 1;
                    cmp:
                        if (var27 != 0) {
                            goto found2;
                        }
                    }
                }
                var11 = NULL;
                goto found2;
            }
            if (var15 < var20) {
                var17 = var18 - 1;
            } else {
                var16 = var18 + 1;
            }
        }
        var11 = NULL;
    found2:
        if (var11 != NULL) {
            var5 = 1;
            goto done;
        }
        var30 = (*var3 & 0x80) ? 2 : 1;
        var3 += var30;
        var4 -= var30;
    }
    var5 = 0;
done:
    if (var5 != 0) {
        arg0->unknown_d60_ |= 0x400000;
        return;
    }
    char var31[3];
    __clear(var31, 3);
    memcpy(var31, arg0->unknown_d74_[arg0->unknown_d67_], 2);
    if (memcmp(var31, data_ov009_0218bc59, 2) == 0) {
        arg0->unknown_d60_ &= ~0x800;
    } else {
        arg0->unknown_d60_ |= 0x800;
    }
    if (arg0->unknown_d60_ & 0x800) {
        for (int var32 = 1; var32 < 5; var32++) {
            memcpy(var31, arg0->unknown_d74_[arg0->unknown_d67_] + var32 * 2, 2);
            if (memcmp(var31, data_ov009_0218bc59, 2) == 0) {
                memset(arg0->unknown_d74_[arg0->unknown_d67_] + var32 * 2, 0, 11 - var32 * 2);
                break;
            }
        }
    }
}

extern "C" ARM int func_ov009_0218b150(int arg0) {
    if (arg0 >= 0x8340 && arg0 <= 0x837e) {
        arg0 -= 0xa1;
    } else if (arg0 >= 0x8380 && arg0 <= 0x8393) {
        arg0 -= 0xa2;
    }
    if (((arg0 >= 0x829f && arg0 <= 0x82a7) || (arg0 >= 0x82e1 && arg0 <= 0x82e5)) && (arg0 & 1) == 1 || arg0 == 0x82c1) {
        arg0 += 1;
    }
    return arg0;
}

extern "C" ARM int func_ov009_0218b1e8(unsigned char* arg0, int arg1) {
    if (arg1 == 2) {
        return (arg0[0] << 8) | arg0[1];
    }
    return *(signed char*)arg0;
}

extern "C" ARM void func_ov009_0218b200(CompanionCreationMenu_ov009_021842a0* arg0, int arg1) {
    char var0[3];
    __clear(var0, 3);
    for (int var1 = 4; var1 >= 0; var1--) {
        memcpy(var0, &arg0->names_d74_[arg0->gender_da3_][var1 * 2], 2);
        if (memcmp(var0, data_ov009_0218bc59, 2) != 0) {
            char var2[3];
            __clear(var2, 3);
            memcpy(var2, &arg0->names_d74_[arg0->gender_da3_][var1 * 2], 2);
            memcpy(&arg0->names_d74_[arg0->gender_da3_][var1 * 2], data_ov009_0218bc59, 2);
            arg0->nameLengths_d8a_[arg0->gender_da3_] = var1;
            return;
        }
    }
}

extern "C" ARM void func_ov009_0218b2e8(CompanionCreationMenu_ov009_021842a0* arg0) {
    char var0[3];
    for (int var1 = 4; var1 >= 0; var1--) {
        int var9 = var1 * 2;
        __clear(var0, 3);
        memcpy(var0, &arg0->names_d74_[arg0->gender_da3_][var9], 2);
        if (memcmp(var0, data_ov009_0218bc59, 2) != 0) {
            unsigned char var2[3];
            __clear(var2, 3);
            memcpy(var2, &arg0->names_d74_[arg0->gender_da3_][var9], 2);
            if (var2[0] == 0x83 && var2[1] == 0x45) {
                arg0->names_d74_[arg0->gender_da3_][var9] = 0x83;
                arg0->names_d74_[arg0->gender_da3_][var9 + 1] = 0x94;
                arg0->nameLengths_d8a_[arg0->gender_da3_] = var1 + 1;
            } else if (var2[0] == 0x82 && var2[1] >= 0x9f && var2[1] <= 0xf1) {
                unsigned char var3[3] = {0xa9, 0xc2, 0xcd};
                unsigned char var4[3] = {0xbf, 0xc7, 0xdb};
                for (int var5 = 0; var5 < 3; var5++) {
                    if (var3[var5] <= var2[1] && var2[1] <= var4[var5]) {
                        switch (var5) {
                        case 0:
                            var2[1] -= 1;
                            var2[1] /= 2;
                            var2[1] *= 2;
                            var2[1] += 2;
                            break;
                        case 1:
                            var2[1] /= 2;
                            var2[1] *= 2;
                            var2[1] += 1;
                            break;
                        case 2:
                            var2[1]--;
                            var2[1] -= var2[1] % 3;
                            var2[1] += 2;
                            break;
                        }
                        arg0->names_d74_[arg0->gender_da3_][var9 + 1] = var2[1];
                        arg0->nameLengths_d8a_[arg0->gender_da3_] = var1 + 1;
                        break;
                    }
                }
            } else if (var2[0] == 0x83 && var2[1] >= 0x40 && var2[1] <= 0x96) {
                unsigned char var6[3] = {0x4a, 0x63, 0x6e};
                unsigned char var7[3] = {0x61, 0x68, 0x7c};
                for (int var8 = 0; var8 < 3; var8++) {
                    if (var6[var8] <= var2[1] && var2[1] <= var7[var8]) {
                        switch (var8) {
                        case 0:
                            var2[1] /= 2;
                            var2[1] *= 2;
                            var2[1] += 1;
                            break;
                        case 1:
                            var2[1] -= 1;
                            var2[1] /= 2;
                            var2[1] *= 2;
                            var2[1] += 2;
                            break;
                        case 2:
                            var2[1] -= 2;
                            var2[1] -= var2[1] % 3;
                            var2[1] += 3;
                            break;
                        }
                        arg0->names_d74_[arg0->gender_da3_][var9 + 1] = var2[1];
                        arg0->nameLengths_d8a_[arg0->gender_da3_] = var1 + 1;
                        break;
                    }
                }
            }
            return;
        }
    }
}

extern "C" ARM void func_ov009_0218b680(CompanionCreationMenu_ov009_021842a0* arg0) {
    char var0[3];
    for (int var1 = 4; var1 >= 0; var1--) {
        int var9 = var1 * 2;
        __clear(var0, 3);
        memcpy(var0, &arg0->names_d74_[arg0->gender_da3_][var9], 2);
        if (memcmp(var0, data_ov009_0218bc59, 2) != 0) {
            unsigned char var2[3];
            __clear(var2, 3);
            memcpy(var2, &arg0->names_d74_[arg0->gender_da3_][var9], 2);
            unsigned char var3[2] = {0xcd, 0x6e};
            unsigned char var4[2] = {0xdb, 0x7c};
            if (var2[0] == 0x82 && var3[0] <= var2[1] && var2[1] <= var4[0]) {
                var2[1]--;
                var2[1] -= var2[1] % 3;
                var2[1] += 3;
                arg0->names_d74_[arg0->gender_da3_][var9 + 1] = var2[1];
                arg0->nameLengths_d8a_[arg0->gender_da3_] = var1 + 1;
            } else if (var2[0] == 0x83 && var3[1] <= var2[1] && var2[1] <= var4[1]) {
                var2[1] -= 2;
                var2[1] -= var2[1] % 3;
                var2[1] += 4;
                arg0->names_d74_[arg0->gender_da3_][var9 + 1] = var2[1];
                arg0->nameLengths_d8a_[arg0->gender_da3_] = var1 + 1;
            }
            return;
        }
    }
}

extern "C" ARM void func_ov009_0218b850(CompanionCreationMenu_ov009_021842a0* arg0)
{
    const char* var0 = (const char*)((StringList*)(&arg0->stringList_e0_))->GetString(0x4272);
    memcpy(arg0->names_d74_[arg0->gender_da3_], var0, 11);
    int var1 = rand() % 101;
    short var2 = (arg0->gender_da3_ * 1000 + 0x4e20) + var1;
    int var3 = func_020d2ff0((const char*)((StringList*)(&arg0->stringList_e0_))->GetString(var2));
    const char* var4 = (const char*)((StringList*)(&arg0->stringList_e0_))->GetString(var2);
    memcpy(arg0->names_d74_[arg0->gender_da3_], var4, var3);
    arg0->nameLengths_d8a_[arg0->gender_da3_] = var3 / 2;
}

extern "C" ARM int CountDownWaitTime_ov009_0218a930(char* arg0, int arg1) {
    short var0 = *(short*)(arg0 + 0xd5a);
    if (var0 > arg1) {
        *(short*)(arg0 + 0xd5a) = var0 - arg1;
        goto ret1;
    }
    *(short*)(arg0 + 0xd5a) = 0;
    return 0;
ret1:
    return 1;
}
#endif
