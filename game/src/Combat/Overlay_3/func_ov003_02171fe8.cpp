#include "GameState/GameState.h"
#include "Grotto/Main/TreasureMapMetadata.h"
#include "std_library_functions.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void __clear(void *arg0, int arg1);
extern "C" void func_ov003_02170a7c(char *arg0, char *arg1);
extern "C" void func_020426bc(const char *arg0, char *arg1, int arg2);
extern "C" void *GetZone3D_02012fe4(void);
extern "C" int func_ov003_021725a4(void *arg0, void *arg1);

struct Struct_02000c9c_8;
extern "C" int func_0200fb08(Struct_02000c9c_8 *arg0);
extern "C" int func_0209890c(void *arg0, void *arg1);
#if defined(jpn)
extern "C" void *func_0202ae18(void);
extern "C" void GetFoundHost_0202bad4(void *wireless, unsigned char hostIndex);
#endif

extern const char *gJapaneseGuestGreetings_ov003_021805bc[];

struct Struct_ov003_02171fe8_4 {
    char unknown_0_[6];
};
struct Struct_ov003_02171fe8_5 {
    char unknown_0_[11];
};
struct Struct_ov003_02171fe8_6 {
    unsigned short unknown_0_[14];
};
struct Struct_ov003_02171fe8_7 {
    int unknown_0_[6];
};
struct Struct_ov003_02171fe8_8 {
    int words_0_[31];
};

struct Struct_ov003_02171fe8_9 {
    unsigned int unknown_0_0_ : 25;
    unsigned int gender_3_1_ : 1;
    unsigned int unknown_3_2_ : 6;
    int unknown_4_0_ : 9;
    int locationId_5_1_ : 10;
    int titleId_6_3_ : 11;
    int unknown_7_6_ : 2;
    int unknown_8_[29];
};

struct Struct_ov000_021700dc {
    Struct_ov003_02171fe8_5 unknown_0_;
    unsigned char unknown_b_0_ : 7;
    unsigned char hasCanvassMap_b_7_ : 1;
    unsigned int unknown_c_0_ : 4;
    unsigned int unknown_c_4_ : 4;
    unsigned int level_d_0_ : 7;
    unsigned int unknown_d_7_ : 17;
    int unknown_10_;
    Struct_ov003_02171fe8_4 playerId_14_;
    Struct_ov003_02171fe8_6 unknown_1a_;
    Struct_ov003_02171fe8_7 unknown_38_;
    Struct_ov003_02171fe8_6 unknown_50_;
    Struct_ov003_02171fe8_8 profile_6c_;
};

struct Struct_ov003_02171fe8 {
    Struct_ov003_02171fe8_5 name_0_;
    unsigned char unknown_b_;
    unsigned int unknown_c_;
    int unknown_10_;
    Struct_ov003_02171fe8_4 playerId_14_;
    Struct_ov003_02171fe8_6 appearance_1a_;
    Struct_ov003_02171fe8_7 recordSummary_38_;
    Struct_ov003_02171fe8_6 canvassMap_50_;
    Struct_ov003_02171fe8_8 profile_6c_;
};

struct Struct_ov003_02171fe8_2 {
    Struct_ov003_02171fe8_5 name_0_;
    unsigned char vocation_b_;
    unsigned char level_c_;
    unsigned char hasCanvassMap_d_;
    Struct_ov003_02171fe8_4 playerId_e_;
    Struct_ov003_02171fe8_8 profile_14_;
    Struct_ov003_02171fe8_6 appearance_90_;
    Struct_ov003_02171fe8_7 recordSummary_ac_;
    TreasureMapMetadata canvassMap_c4_;
};

struct Struct_ov003_02171fe8_3 {
    char unknown_0_[0x199];
    unsigned char protagonistObjectIndex_199_;
#if defined(jpn)
    char unknown_19a_[0x27c - 0x19a];
    Struct_ov003_02171fe8_2 receivedRecord_2a0_;
#else
    char unknown_19a_[0x2a0 - 0x19a];
    Struct_ov003_02171fe8_2 receivedRecord_2a0_;
    char unknown_380_[0x460 - 0x380];
#endif
    Struct_ov000_021700dc guests_460_[3];
    unsigned char guestCount_718_;
    char unknown_719_[3];
    int isRecordReceived_71c_;
    int unknown_720_;
    int hasReceivedData_724_;
    char unknown_728_[4];
    int exchangeTime_72c_;
};

// USA: ReceiveGuestRecord_ov003_02171fe8
extern "C" ARM void ReceiveGuestRecord_ov003_02171fe8(Struct_ov003_02171fe8_3 *tagMode, int senderIndex, void *recordChunk, unsigned int chunkSize, unsigned int chunkOffset) {
#if defined(jpn)
    Struct_ov000_021700dc guest;
    if (tagMode->protagonistObjectIndex_199_ == senderIndex) {
        tagMode->hasReceivedData_724_ = 1;
        tagMode->exchangeTime_72c_ = 0;
        memcpy((char *) &tagMode->receivedRecord_2a0_ + chunkOffset, recordChunk, chunkSize);
        if (chunkOffset + chunkSize >= 0xe0) {
            tagMode->isRecordReceived_71c_ = 1;
            GetFoundHost_0202bad4(func_0202ae18(), tagMode->protagonistObjectIndex_199_);
            tagMode->receivedRecord_2a0_.canvassMap_c4_.SetDiscoveryState(DiscoveryState_Undiscovered);
            tagMode->receivedRecord_2a0_.canvassMap_c4_.ClearInitialByteUnknownBit();
            strcpy((char *) &guest.unknown_0_, (char *) &tagMode->receivedRecord_2a0_.name_0_);
            guest.unknown_c_0_   = tagMode->receivedRecord_2a0_.vocation_b_;
            guest.level_d_0_  = tagMode->receivedRecord_2a0_.level_c_;
            guest.hasCanvassMap_b_7_ = tagMode->receivedRecord_2a0_.hasCanvassMap_d_;
            memcpy(&guest.profile_6c_, &tagMode->receivedRecord_2a0_.profile_14_, 0x7c);
            memcpy(&guest.unknown_1a_, &tagMode->receivedRecord_2a0_.appearance_90_, 0x1c);
            memcpy(&guest.unknown_38_, &tagMode->receivedRecord_2a0_.recordSummary_ac_, 0x18);
            memcpy(&guest.unknown_50_, &tagMode->receivedRecord_2a0_.canvassMap_c4_, 0x1c);
            memcpy(&guest.playerId_14_, &tagMode->receivedRecord_2a0_.playerId_e_, 6);
            guest.profile_6c_.words_0_[0] |= 0x4000000;
            char *zone = (char *) GetZone3D_02012fe4();
            if (tagMode->guestCount_718_ < 3) {
                if (func_0209890c(zone + 0x860, &guest) != 0) {
                    if (func_ov003_021725a4(tagMode, &guest) != 0) {
                        Struct_ov003_02171fe8 *newGuest  = (Struct_ov003_02171fe8 *) &tagMode->guests_460_[tagMode->guestCount_718_];
                        newGuest->name_0_    = ((Struct_ov003_02171fe8 *) &guest)->name_0_;
                        newGuest->unknown_b_     = ((Struct_ov003_02171fe8 *) &guest)->unknown_b_;
                        newGuest->unknown_c_     = ((Struct_ov003_02171fe8 *) &guest)->unknown_c_;
                        newGuest->unknown_10_     = ((Struct_ov003_02171fe8 *) &guest)->unknown_10_;
                        newGuest->playerId_14_     = ((Struct_ov003_02171fe8 *) &guest)->playerId_14_;
                        newGuest->appearance_1a_     = ((Struct_ov003_02171fe8 *) &guest)->appearance_1a_;
                        newGuest->recordSummary_38_     = ((Struct_ov003_02171fe8 *) &guest)->recordSummary_38_;
                        newGuest->canvassMap_50_     = ((Struct_ov003_02171fe8 *) &guest)->canvassMap_50_;
                        newGuest->profile_6c_     = ((Struct_ov003_02171fe8 *) &guest)->profile_6c_;
                        tagMode->guestCount_718_ = tagMode->guestCount_718_ + 1;
                    }
                }
            }
        }
    }
#else
    char romanizedText[11];
    char kanaText[11];
    Struct_ov000_021700dc guest;
    if (tagMode->protagonistObjectIndex_199_ == senderIndex) {
        tagMode->exchangeTime_72c_ = 0;
        memcpy((char *) &tagMode->receivedRecord_2a0_ + chunkOffset, recordChunk, chunkSize);
        if (chunkOffset + chunkSize >= 0xe0) {
            tagMode->isRecordReceived_71c_ = 1;
            tagMode->hasReceivedData_724_ = 1;
            if (*(unsigned int *) ((char *) tagMode + 0x34c) >> 31) {
                tagMode->receivedRecord_2a0_.canvassMap_c4_.SetDiscoveryState(DiscoveryState_Undiscovered);
                tagMode->receivedRecord_2a0_.canvassMap_c4_.ClearInitialByteUnknownBit();
                strcpy((char *) &guest.unknown_0_, (char *) &tagMode->receivedRecord_2a0_.name_0_);
                guest.unknown_c_0_   = tagMode->receivedRecord_2a0_.vocation_b_;
                guest.level_d_0_  = tagMode->receivedRecord_2a0_.level_c_;
                guest.hasCanvassMap_b_7_ = tagMode->receivedRecord_2a0_.hasCanvassMap_d_;
                memcpy(&guest.profile_6c_, &tagMode->receivedRecord_2a0_.profile_14_, 0x7c);
                memcpy(&guest.unknown_1a_, &tagMode->receivedRecord_2a0_.appearance_90_, 0x1c);
                memcpy(&guest.unknown_38_, &tagMode->receivedRecord_2a0_.recordSummary_ac_, 0x18);
                memcpy(&guest.unknown_50_, &tagMode->receivedRecord_2a0_.canvassMap_c4_, 0x1c);
                memcpy(&guest.playerId_14_, &tagMode->receivedRecord_2a0_.playerId_e_, 6);
                guest.profile_6c_.words_0_[0] |= 0x4000000;
            } else {
                GameState *gameState = GameState::GetInstance();
                tagMode->receivedRecord_2a0_.canvassMap_c4_.SetDiscoveryState(DiscoveryState_Undiscovered);
                tagMode->receivedRecord_2a0_.canvassMap_c4_.ClearInitialByteUnknownBit();
                guest.unknown_c_0_   = tagMode->receivedRecord_2a0_.vocation_b_;
                guest.level_d_0_  = tagMode->receivedRecord_2a0_.level_c_;
                guest.hasCanvassMap_b_7_ = tagMode->receivedRecord_2a0_.hasCanvassMap_d_;
                memcpy(&guest.profile_6c_, &tagMode->receivedRecord_2a0_.profile_14_, 0x7c);
                memcpy(&guest.unknown_1a_, &tagMode->receivedRecord_2a0_.appearance_90_, 0x1c);
                memcpy(&guest.unknown_38_, &tagMode->receivedRecord_2a0_.recordSummary_ac_, 0x18);
                memcpy(&guest.unknown_50_, &tagMode->receivedRecord_2a0_.canvassMap_c4_, 0x1c);
                memcpy(&guest.playerId_14_, &tagMode->receivedRecord_2a0_.playerId_e_, 6);
                guest.profile_6c_.words_0_[0] |= 0x4000000;
                int language = func_0200fb08((Struct_02000c9c_8 *) gameState);
                int languageIndex  = 0;
                switch (language) {
                    case 2: languageIndex = 1; break;
                    case 3: languageIndex = 2; break;
                    case 4: languageIndex = 3; break;
                    case 5: languageIndex = 4; break;
                }
                __clear(romanizedText, 11);
                memset(romanizedText, 0, 0xb);
                func_ov003_02170a7c((char *) &tagMode->receivedRecord_2a0_.name_0_, romanizedText);
                memset(&tagMode->receivedRecord_2a0_.name_0_, 0, 0xb);
                func_020426bc(romanizedText, (char *) &guest.unknown_0_, 1);
                func_020426bc(gJapaneseGuestGreetings_ov003_021805bc[languageIndex], (char *) &guest.profile_6c_.words_0_[2], 1);
                Struct_ov003_02171fe8_9 *profile = (Struct_ov003_02171fe8_9 *) &guest.profile_6c_;
                if (profile->locationId_5_1_ >= 100) {
                    if (profile->locationId_5_1_ < 200) {
                        profile->locationId_5_1_ = 396;
                    }
                }
                if (profile->gender_3_1_ == 1) {
                    if (profile->titleId_6_3_ >= 700 && profile->titleId_6_3_ < 750) {
                        profile->titleId_6_3_ = profile->titleId_6_3_ + 50;
                    } else if (profile->titleId_6_3_ >= 800) {
                        profile->titleId_6_3_ = profile->titleId_6_3_ + 100;
                    }
                }
                char *canvassMap = (char *) &guest.unknown_50_;
                __clear(kanaText, 11);
                memset(romanizedText, 0, 0xb);
                memset(kanaText, 0, 0xb);
                memcpy(kanaText, canvassMap + 1, 10);
                func_ov003_02170a7c(kanaText, romanizedText);
                memset(canvassMap + 1, 0, 10);
                func_020426bc(romanizedText, canvassMap + 1, 1);
                memset(romanizedText, 0, 0xb);
                memset(kanaText, 0, 0xb);
                memcpy(kanaText, canvassMap + 0xb, 10);
                func_ov003_02170a7c(kanaText, romanizedText);
                memset(canvassMap + 0xb, 0, 10);
                func_020426bc(romanizedText, canvassMap + 0xb, 1);
            }
            char *zone = (char *) GetZone3D_02012fe4();
            if (tagMode->guestCount_718_ < 3) {
                if (func_0209890c(zone + 0x840, &guest) != 0) {
                    if (func_ov003_021725a4(tagMode, &guest) != 0) {
                        Struct_ov003_02171fe8 *newGuest  = (Struct_ov003_02171fe8 *) &tagMode->guests_460_[tagMode->guestCount_718_];
                        newGuest->name_0_    = ((Struct_ov003_02171fe8 *) &guest)->name_0_;
                        newGuest->unknown_b_     = ((Struct_ov003_02171fe8 *) &guest)->unknown_b_;
                        newGuest->unknown_c_     = ((Struct_ov003_02171fe8 *) &guest)->unknown_c_;
                        newGuest->unknown_10_     = ((Struct_ov003_02171fe8 *) &guest)->unknown_10_;
                        newGuest->playerId_14_     = ((Struct_ov003_02171fe8 *) &guest)->playerId_14_;
                        newGuest->appearance_1a_     = ((Struct_ov003_02171fe8 *) &guest)->appearance_1a_;
                        newGuest->recordSummary_38_     = ((Struct_ov003_02171fe8 *) &guest)->recordSummary_38_;
                        newGuest->canvassMap_50_     = ((Struct_ov003_02171fe8 *) &guest)->canvassMap_50_;
                        newGuest->profile_6c_     = ((Struct_ov003_02171fe8 *) &guest)->profile_6c_;
                        tagMode->guestCount_718_ = tagMode->guestCount_718_ + 1;
                    }
                }
            }
        }
    }
#endif
}
