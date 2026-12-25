#pragma once

#include <globaldefs.h>
#include <std_library_functions.h>
#include "Resource/MessageGlyphSlot.h"

#if defined(jpn)

struct DisplayWindow_020439b0 {
    unsigned char unknown_0_;
    unsigned char isSubScreen_1_;
    unsigned char windowIndex_2_;
};
struct Struct_0204500c {
    DisplayWindow_020439b0 unknown_0_;
    unsigned char unknown_3_[0x21];
};
struct Struct_020439b0_2 {
    unsigned char unknown_0_0_ : 1;
    unsigned char unknown_0_1_ : 1;
    unsigned char unknown_0_2_ : 1;
    unsigned char unknown_0_3_ : 1;
    unsigned char unknown_0_4_ : 1;
    unsigned char unknown_0_5_ : 1;
    unsigned char unknown_0_6_ : 2;
};
struct TextureVRAMArea_0203d028;
struct Struct_0204394c;
struct Struct_0204500c_5;

struct MessageWindow_02021b84 {
    unsigned char unknown_0_[4];
    void* unknown_4_;
    unsigned char unknown_8_[4];
    int unknown_40_;
    int unknown_44_;
    void* unknown_14_;
    unsigned short* pGlyphCodes_4c_;
    void* unknown_1c_;
    unsigned short* unknown_20_;
    unsigned short* unknown_24_;
    unsigned char unknown_28_[4];
    char* unknown_2c_;
    char* unknown_30_;
    unsigned int unknown_34_;
    unsigned int glyphCodeCount_6c_;
    unsigned char unknown_3c_[4];
    int unknown1_40_;
    unsigned int typingPosition_78_;
    unsigned char unknown_48_[4];
    unsigned char* pQuestDisplay_8c_;
    unsigned char unknown_50_[0x21c - 0x50];
    unsigned char unknown_2cc_[4];
    unsigned char unknown_220_[0x7e2 - 0x220];
    unsigned char unknown_912_;
    unsigned char unknown_7e3_[0x81c - 0x7e3];
    int scrollAndChoiceState_94c_[4];
    unsigned char unknown_82c_[0x20];
    unsigned char unknown_84c_[0x10];
    unsigned char unknown_85c_[4];
    int unknown_860_;
    int unknown_994_;
    int isOpen_998_;
    int textSoundType_99c_;
    int messageState_9a0_;
    int unknown_9a4_;
    unsigned char unknown_878_[8];
    int unknown_880_;
    int unknown_9b4_;
    Struct_0204166c unknown_9b8_[0x80];
    unsigned char unknown_17b8_[0x80];
    int npcIndex_1838_;
    int savedNPCFacing_183c_;
    int unknown_1710_;
    int npcTargetFacing_1844_;
    unsigned char unknown_1718_[0x10];
    int unknown_1728_;
    int unknown_172c_;
    int unknown_1730_;
    int lineHeight_1864_;
    int scrollOffset_1868_;
    unsigned char unknown_173c_[0x10];
    short unknown_174c_;
    short unknown_174e_;
    unsigned char unknown_1750_[2];
    unsigned short unknown_1752_[0x10];
    unsigned short unknown_1772_;
    short unknown_1774_;
    unsigned char unknown_1776_[2];
    signed char unknown_1778_[4];
    signed char unknown_177c_[4];
    unsigned char entryKinds_1952_[4];
    unsigned char unknown_1784_;
    unsigned char entryIndex_1957_;
    unsigned char closeTicksLeft_1958_;
    unsigned char unknown_1787_[1];
    unsigned char unknown_1788_;
    unsigned char messageFlags_195b_;
    unsigned char unknown_178a_[1];
    unsigned char timerTicksLeft_195d_;
    unsigned char unknown_178c_[2];
    unsigned char pauseTicks_1960_;
    unsigned char pauseTicksLeft_1961_;
    unsigned char unknown_1790_[4];
    Struct_0204500c unknown_1964_[2];
    unsigned char waitIndex_19ac_;
    unsigned char unknown_17dd_;
    unsigned char nextPageMarkerCounter_19ae_;
    unsigned char isNextPageMarkerVisible_19af_;
    unsigned char unknown_17e0_;
    unsigned char isFrameVisible_19b1_;
    unsigned char hasTextSound_19b2_;
    unsigned char unknown_19b3_;
    unsigned char isScrolling_19b4_;
    unsigned char unknown_19b5_;
    unsigned char isTurningNPC_19b6_;
    unsigned char unknown_17e7_;
    unsigned char isTextCentered_19b8_;
    unsigned char unknown_17e9_[2];
    unsigned char unknown_17eb_;
    unsigned char unknown_19bc_;
    unsigned char unknown_19bd_;
    unsigned char unknown_19be_;
    unsigned char unknown_19bf_;
    unsigned char isShaking_19c0_;
    unsigned char unknown_19c1_;
    unsigned char unknown_17f2_;
    unsigned char unknown_17f3_;
    unsigned char unknown_19c3_;
    unsigned char unknown_19c4_;
    unsigned char isFastText_19c5_;
    unsigned char isRevivalSkipped_19c6_;
    unsigned char isAilmentCureSkipped_19c7_;
    unsigned char hasSpeakerlessTextSound_19c8_;
    unsigned char isWaitingForJingle_19c9_;
    unsigned char hasNextPageMarker_19ca_;
    unsigned char unknown_17fc_[1];
    unsigned char isDrawnOnBG_19cc_;
    unsigned char isCharacterDataClearPending_19cd_;
    Struct_020439b0_2 unknown_17ff_;
    unsigned char unknown_1800_[0x1c4c - 0x1800];
    TextureVRAMArea_0203d028* pTextureArena_1e28_;
    int func_020656e4(int arg0);
    int func_02042a90(unsigned char* arg0, unsigned int arg1);
    void func_020444d4(int arg0);
    unsigned short func_020656d0();
    void func_02045740();
    void func_020455f8();
    void func_02045688();
    int func_020440cc();
};


#else

struct Struct_0204500c_2 {
    char* unknown_0_;
    char* unknown_4_;
    int unknown_8_;
};


struct Struct_02042c68 {
    unsigned char unknown_0_[0x1c];
};

struct DisplayWindow_020439b0 {
    unsigned char unknown_0_[0x24];
};

struct TextureVRAMArea_0203d028;
struct Struct_0204394c;
struct Struct_0204500c_3;
struct Struct_0204500c_4;
struct Struct_02042c68_2;

struct MessageWindow_02021b84 {
    unsigned char unknown_0_[0x18];
    Struct_0204500c_2* unknown_18_;
    unsigned char unknown_1c_[0x14];
    signed char unknown_30_;
    signed char unknown_31_;
    unsigned char unknown_32_[0x6];
    void* unknown_38_;
    unsigned char unknown_3c_[0x4];
    int unknown_40_;
    int unknown_44_;
    void* unknown_48_;
    unsigned short* pGlyphCodes_4c_;
    void* unknown_50_;
    unsigned char unknown_54_[0xc];
    char* unknown_60_;
    char* unknown_64_;
    unsigned char unknown_68_[4];
    unsigned int glyphCodeCount_6c_;
    unsigned char unknown_70_[8];
    unsigned int typingPosition_78_;
    unsigned char unknown_7c_[0x10];
    unsigned char* pQuestDisplay_8c_;
    unsigned char unknown_90_[0x23c];
    unsigned char unknown_2cc_[4];
    unsigned char unknown_2d0_[0x642];
    unsigned char unknown_912_;
    unsigned char unknown_913_[0x1d];
    Struct_02042c68 unknown_930_;
    int scrollAndChoiceState_94c_[4];
    unsigned char unknown_95c_[0x20];
    unsigned char unknown_97c_[0x10];
    unsigned char unknown_98c_[0x4];
    int unknown_990_;
    int unknown_994_;
    int isOpen_998_;
    int textSoundType_99c_;
    int messageState_9a0_;
    int unknown_9a4_;
    unsigned char unknown_9a8_[0x8];
    int unknown_9b0_;
    int unknown_9b4_;
    Struct_0204166c unknown_9b8_[0x80];
    unsigned char unknown_17b8_[0x80];
    int npcIndex_1838_;
    int savedNPCFacing_183c_;
    int unknown_1840_;
    int npcTargetFacing_1844_;
    unsigned char unknown_1848_[0x10];
    int unknown_1858_;
    int unknown_185c_;
    int unknown_1860_;
    int lineHeight_1864_;
    int scrollOffset_1868_;
    unsigned char unknown_186c_[0x10];
    short unknown_187c_;
    short unknown_187e_;
    unsigned char unknown_1880_[0x2];
    unsigned short unknown_1882_[0x40];
    unsigned char unknown_1902_[0x40];
    unsigned short unknown_1942_;
    unsigned short unknown_1944_;
    unsigned short unknown_1946_;
    unsigned char unknown_1948_[0x2];
    signed char unknown_194a_[4];
    signed char unknown_194e_[4];
    unsigned char entryKinds_1952_[4];
    unsigned char unknown_1956_;
    unsigned char entryIndex_1957_;
    unsigned char closeTicksLeft_1958_;
    unsigned char unknown_1959_[0x1];
    unsigned char unknown_195a_;
    unsigned char messageFlags_195b_;
    unsigned char unknown_195c_[0x1];
    unsigned char timerTicksLeft_195d_;
    unsigned char unknown_195e_[0x2];
    unsigned char pauseTicks_1960_;
    unsigned char pauseTicksLeft_1961_;
    unsigned char unknown_1962_[2];
    DisplayWindow_020439b0 unknown_1964_[2];
    unsigned char waitIndex_19ac_;
    unsigned char unknown_19ad_;
    unsigned char nextPageMarkerCounter_19ae_;
    unsigned char isNextPageMarkerVisible_19af_;
    unsigned char unknown_19b0_;
    unsigned char isFrameVisible_19b1_;
    unsigned char hasTextSound_19b2_;
    unsigned char unknown_19b3_;
    unsigned char isScrolling_19b4_;
    unsigned char unknown_19b5_;
    unsigned char isTurningNPC_19b6_;
    unsigned char unknown_19b7_;
    unsigned char isTextCentered_19b8_;
    unsigned char unknown_19b9_[0x2];
    unsigned char unknown_19bb_;
    unsigned char unknown_19bc_;
    unsigned char unknown_19bd_;
    unsigned char unknown_19be_;
    unsigned char unknown_19bf_;
    unsigned char isShaking_19c0_;
    unsigned char unknown_19c1_;
    unsigned char unknown_19c2_;
    unsigned char unknown_19c3_;
    unsigned char unknown_19c4_;
    unsigned char isFastText_19c5_;
    unsigned char isRevivalSkipped_19c6_;
    unsigned char isAilmentCureSkipped_19c7_;
    unsigned char hasSpeakerlessTextSound_19c8_;
    unsigned char isWaitingForJingle_19c9_;
    unsigned char hasNextPageMarker_19ca_;
    unsigned char unknown_19cb_[0x1];
    unsigned char isDrawnOnBG_19cc_;
    unsigned char isCharacterDataClearPending_19cd_;
    unsigned char unknown_19ce_;
    unsigned char unknown_19cf_;
    unsigned char isMessageHeld_19d0_;
    unsigned char isDismissed_19d1_;
    unsigned char unknown_19d2_;
    unsigned char unknown_19d3_;
    unsigned char unknown_19d4_[0x8];
    unsigned char unknown_19dc_;
    unsigned char unknown_19dd_[0x44b];
    TextureVRAMArea_0203d028* pTextureArena_1e28_;
    int func_020656e4(int arg0);
    int func_02042a90(unsigned char* arg0, unsigned int arg1);
    void func_020444d4(int arg0);
    unsigned short func_020656d0();
    void func_02045740();
    void func_020455f8();
    void func_02045688();
    int func_020440cc();
};

#endif

#if defined(jpn)
extern "C" void StartMessage_0204500c(MessageWindow_02021b84* window, const char* text, int arg2);
#else
extern "C" void StartMessage_0204500c(MessageWindow_02021b84* window, const char* text, int arg2, int arg3);
#endif
