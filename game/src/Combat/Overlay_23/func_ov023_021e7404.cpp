#include "GameState/BattleRecordSnapshot.h"
#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void UpdateTextWindowManager_0205d0e0(void* windowManager, int ticks);
struct GameState_020103f0;
extern "C" void GetElapsedPlayTime_020103f0(struct GameState_020103f0* gameState, unsigned short* hours, unsigned char* minutes, unsigned char* seconds);
extern "C" void AddPlayTimeHours_020ac614(struct PlayTime_020ac4f8* playTime, int hours);
extern "C" void AddPlayTimeMinutes_020ac644(struct PlayTime_020ac4f8* playTime, int minutes);
struct Struct_ov023_021e71a0;
extern "C" void func_ov023_021e71a0(struct Struct_ov023_021e71a0* arg0);
class Struct_ov012_0218adac;
extern "C" void func_ov023_021e7c58(Struct_ov012_0218adac* arg0, unsigned int arg1, int arg2);

// USA: UpdatePlayerInfoPanel_ov023_021e7404
extern "C" ARM void UpdatePlayerInfoPanel_ov023_021e7404(char* panel, int ticks) {
#if defined(jpn)
 enum {Enum_ov023_021e7404_260=0x2c4, Enum_ov023_021e7404_29696=0x7000, Enum_ov023_021e7404_1552=0x606, Enum_ov023_021e7404_1550=0x604, Enum_ov023_021e7404_1553=0x607};
#else
 enum {Enum_ov023_021e7404_260=0x104, Enum_ov023_021e7404_29696=0x7400, Enum_ov023_021e7404_1552=0x610, Enum_ov023_021e7404_1550=0x60e, Enum_ov023_021e7404_1553=0x611};
#endif
    int elapsedTicks = ticks;
    if (elapsedTicks == 0) elapsedTicks = 1;

    if (*(int*)(panel + 0x5dc) == 0) {
        return;
    }

    UpdateTextWindowManager_0205d0e0(panel + 0x78, elapsedTicks);
    *(int*)0x4001010 = 0;

    if (*(int*)(panel + 0x3c) == 0) {
        void* gameState = GameState::GetInstance();
        char* recordsBase = (char*)gameState + Enum_ov023_021e7404_260 + Enum_ov023_021e7404_29696;
        int isPlayTimeUnset = 0;
        unsigned char previousMinutes = *(unsigned char*)(panel + Enum_ov023_021e7404_1552);

        unsigned short elapsedHours;
        unsigned char elapsedSeconds;
        unsigned char elapsedMinutes;
        elapsedHours = 0;
        elapsedMinutes = 0;
        elapsedSeconds = 0;

        if (*(unsigned short*)(panel + Enum_ov023_021e7404_1550) == 0 && *(unsigned char*)(panel + Enum_ov023_021e7404_1552) == 0) {
            isPlayTimeUnset = 1;
        }

        gameState = GameState::GetInstance();
        GetElapsedPlayTime_020103f0((struct GameState_020103f0*)gameState, &elapsedHours, &elapsedMinutes, &elapsedSeconds);

        func_ov023_021e71a0((struct Struct_ov023_021e71a0*)(panel + Enum_ov023_021e7404_1550));

        unsigned short savedHours = *(unsigned short*)(recordsBase + 0x3c);
        AddPlayTimeHours_020ac614((struct PlayTime_020ac4f8*)(panel + Enum_ov023_021e7404_1550), (unsigned short)(savedHours + elapsedHours));

        unsigned char savedMinutes = *(unsigned char*)(recordsBase + 0x3e);
        AddPlayTimeMinutes_020ac644((struct PlayTime_020ac4f8*)(panel + Enum_ov023_021e7404_1550), (unsigned char)(savedMinutes + elapsedMinutes));

        unsigned char savedSeconds = *(unsigned char*)(recordsBase + 0x3f);
        *(unsigned char*)(panel + Enum_ov023_021e7404_1553) = *(unsigned char*)(panel + Enum_ov023_021e7404_1553) + (unsigned char)(savedSeconds + elapsedSeconds);

        if (*(unsigned char*)(panel + Enum_ov023_021e7404_1553) > 0x3b) {
            unsigned char carriedMinutes = *(unsigned char*)(panel + Enum_ov023_021e7404_1553) / 60;

            if (*(unsigned short*)(panel + Enum_ov023_021e7404_1550) == 0x270f) {
                int totalMinutes = *(unsigned char*)(panel + Enum_ov023_021e7404_1552) + carriedMinutes;
                if (totalMinutes > 0x3b) {
                    *(short*)(panel + Enum_ov023_021e7404_1550) = 0x270f;
                    *(unsigned char*)(panel + Enum_ov023_021e7404_1552) = 0x3b;
                    *(unsigned char*)(panel + Enum_ov023_021e7404_1553) = 0x3b;
                    goto afterMinuteCarry;
                }
            }

            AddPlayTimeMinutes_020ac644((struct PlayTime_020ac4f8*)(panel + Enum_ov023_021e7404_1550), carriedMinutes);
            *(unsigned char*)(panel + Enum_ov023_021e7404_1553) = *(unsigned char*)(panel + Enum_ov023_021e7404_1553) % 60;
        }
afterMinuteCarry:

        int isRefreshNeeded;
        if (isPlayTimeUnset != 0) {
            isRefreshNeeded = 1;
        } else {
            isRefreshNeeded = (previousMinutes != *(unsigned char*)(panel + Enum_ov023_021e7404_1552)) ? 1 : 0;
        }
        if (isRefreshNeeded != 0) {
            func_ov023_021e7c58((Struct_ov012_0218adac*)panel, 0, 0);
        }
    }

    *(int*)(panel + 0x5e8) = *(int*)(panel + 0x5e8) - (elapsedTicks << 11);
    *(int*)(panel + 0x5ec) = *(int*)(panel + 0x5ec) + (elapsedTicks << 11);

    if (*(int*)(panel + 0x5e8) < -0x100000) {
        *(int*)(panel + 0x5e8) += 0x100000;
    }
    if (*(int*)(panel + 0x5ec) > 0x100000) {
        *(int*)(panel + 0x5ec) = *(int*)(panel + 0x5ec) - 0x100000;
    }

    int scrollY = *(int*)(panel + 0x5ec) >> 12;
    *(int*)0x4001014 = ((*(int*)(panel + 0x5e8) >> 12) & 0x1ff) | ((0x1ff << 16) & (scrollY << 16));
}
