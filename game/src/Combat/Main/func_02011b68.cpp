#include <globaldefs.h>
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"

struct Struct_02011b68 {
    unsigned char bytes_0_[6];
};
struct Struct_02011b68_2 {
    unsigned char isActive_0_0_ : 1;
    unsigned char unknown_0_1_ : 7;
};
struct Struct_0200f3a4_11 {
    Struct_02011b68 playerId_0_;
    Struct_02011b68_2 flags_6_;
    unsigned char unknown_7_;
    float elapsedSeconds_8_;
};
struct Struct_02011b68_3 {
    Struct_02011b68 playerId_0_;
    signed char senderId_6_;
    char unknown_7_[3];
};
struct Struct_02011b68_4 {
    Struct_02011b68 playerId_0_;
    char unknown_6_[0xb];
    unsigned char sharedTimeMinutes_11_;
    unsigned short sharedTimeHours_12_0_ : 14;
    unsigned short isInUse_13_6_ : 1;
    unsigned short unknown_13_7_ : 1;
    char unknown_14_[0x18];
};
struct KeyManager {
    char unknown_0_[0x3ac];
    int protagonistObjectIndex_3ac_;
    char unknown_3b0_[0x14];
    unsigned int numTicks_3c4_;
    char unknown_3c8_[0xc];
    float daySpeed_3d4_;
#if defined(jpn)
    char unknown_3d8_[0x50e5];
#else
    char unknown1_3d8_[0x5345];
#endif
    unsigned char partyOrder_571d_[4];
    signed char partyCount_5721_;
#if defined(jpn)
    char unknown_54c2_[0x1afe];
#else
    char unknown_5722_[0x1ade];
#endif
    Struct_02011b68_4 palRecords_7200_[16];
    Struct_02011b68_3 receiveSlots_74c0_[3];
#if defined(jpn)
    char unknown_729e_[0xa1a];
#else
    char unknown_74de_[0xaae];
#endif
    Struct_0200f3a4_11 palTimers_7f8c_[3];
};
extern "C" int func_02011fb4(unsigned char*, Struct_02011b68);
extern "C" void func_0200fad4(Struct_0200f3a4_11*);

// USA: UpdatePalSharedTimes_02011b68
extern "C" ARM void UpdatePalSharedTimes_02011b68(KeyManager* gameState) {
    unsigned char partyOrder[4] = {0};
    memcpy(partyOrder, gameState->partyOrder_571d_, (unsigned char)gameState->partyCount_5721_);
    int partyCount = gameState->partyCount_5721_;
    signed char newPlayerCount = 0;
    Struct_02011b68 newPlayerIds[4];
    memset(newPlayerIds, 0, sizeof(newPlayerIds));
    Struct_02011b68_3* receiveSlot = gameState->receiveSlots_74c0_;
    for (int i = 0; i < 3; i++) gameState->palTimers_7f8c_[i].flags_6_.isActive_0_0_ = 0;
    for (int i = 0; i < 3; i++, receiveSlot++) {
        int isUntimed = 0;
        Struct_02011b68 playerId;
        VectorizedMemset(&playerId, isUntimed, sizeof(playerId));
        for (int j = 0; j < partyCount; j++) {
            if (receiveSlot->senderId_6_ == partyOrder[j]) {
                playerId = receiveSlot->playerId_0_;
                if (receiveSlot->senderId_6_ >= 0 && receiveSlot->senderId_6_ != gameState->protagonistObjectIndex_3ac_) {
                    isUntimed = 1;
                    for (int k = 0; k < 3; k++) {
                        if (func_02011fb4(gameState->palTimers_7f8c_[k].playerId_0_.bytes_0_, playerId)) {
                            gameState->palTimers_7f8c_[k].flags_6_.isActive_0_0_ = 1;
                            isUntimed = 0;
                            break;
                        }
                    }
                }
            }
        }
        if (isUntimed) {
            newPlayerIds[newPlayerCount] = playerId;
            newPlayerCount++;
        }
    }
    for (int i = 0; i < newPlayerCount; i++) {
        int isEmptyId;
        for (int j = 0; j < 6; j++) {
            if (newPlayerIds[i].bytes_0_[j] != 0) {
                isEmptyId = 0;
                goto checkedKey;
            }
        }
        isEmptyId = 1;
checkedKey:
        if (!isEmptyId) {
            for (int j = 0; j < 3; j++) {
                if (!gameState->palTimers_7f8c_[j].flags_6_.isActive_0_0_) {
                    Struct_0200f3a4_11* timer = &gameState->palTimers_7f8c_[j];
                    func_0200fad4(timer);
                    gameState->palTimers_7f8c_[j].flags_6_.isActive_0_0_ = 1;
                    timer->playerId_0_ = newPlayerIds[i];
                    break;
                }
            }
        }
    }
    float elapsedSeconds = (float)gameState->numTicks_3c4_ * gameState->daySpeed_3d4_;
    for (int i = 0; i < 3; i++) {
        if (gameState->palTimers_7f8c_[i].flags_6_.isActive_0_0_) {
            gameState->palTimers_7f8c_[i].elapsedSeconds_8_ += elapsedSeconds;
            if (gameState->palTimers_7f8c_[i].elapsedSeconds_8_ >= 60.0f) {
                Struct_02011b68_4* palRecord = gameState->palRecords_7200_;
                for (int j = 0; j < 16; j++, palRecord++) {
                    if (palRecord->isInUse_13_6_ && func_02011fb4(palRecord->playerId_0_.bytes_0_, gameState->palTimers_7f8c_[i].playerId_0_)) {
                        if (++palRecord->sharedTimeMinutes_11_ >= 60) {
                            if (palRecord->sharedTimeHours_12_0_ >= 9999) palRecord->sharedTimeMinutes_11_ = 59;
                            else {
                                palRecord->sharedTimeHours_12_0_++;
                                palRecord->sharedTimeMinutes_11_ = 0;
                            }
                        }
                        break;
                    }
                }
                gameState->palTimers_7f8c_[i].elapsedSeconds_8_ -= 60.0f;
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        if (!gameState->palTimers_7f8c_[i].flags_6_.isActive_0_0_) func_0200fad4(&gameState->palTimers_7f8c_[i]);
    }
}
