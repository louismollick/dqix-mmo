#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int* GetResources_0200fb8c(int*);
struct GameResources;
void SetBrightness(GameResources*, int, int);
void SetSubBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);

struct Struct_0209cae8;
extern "C" short GetMusicIndex_0209cae8(struct Struct_0209cae8* manager);

struct MusicManager_02109bf4_4;
extern "C" void StopMusic_0209c678(struct MusicManager_02109bf4_4* manager, int fadeDuration);

extern int gMusicManager_02109bf4;

struct Struct_ov008_021868a8 {
    char unknown_0_[0xb10];
    unsigned char state_b10_;
    unsigned char step_b11_;
    char unknown_b12_;
    unsigned char selectedList_b13_;
    char unknown_b14_[0xb24 - 0xb14];
    int unknown_b24_;
};

// USA: CloseBattleRecords_ov008_021868a8
extern "C" ARM void CloseBattleRecords_ov008_021868a8(struct Struct_ov008_021868a8* battleRecords) {
    int* gameResources = GetResources_0200fb8c((int*)GameState::GetInstance());
    unsigned char step = battleRecords->step_b11_;
    if (step == 0) {
        if (battleRecords->unknown_b24_ == 0) {
            SetBrightness((GameResources*)gameResources, -16, 15);
            if (battleRecords->selectedList_b13_ == 0) {
                if (GetMusicIndex_0209cae8((struct Struct_0209cae8*)&gMusicManager_02109bf4) != 0x29) {
                    StopMusic_0209c678((struct MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 15);
                }
            }
        } else {
            SetSubBrightness((GameResources*)gameResources, -16, 15);
        }
        battleRecords->step_b11_ = battleRecords->step_b11_ + 1;
        return;
    }
    if (step != 1) return;
    if (IsBrightnessTransitionActive((GameResources*)gameResources) != 0) return;
    if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4) != 0) return;
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)((char*)battleRecords + 0x130), 1);
    battleRecords->state_b10_ = 0xe;
    battleRecords->step_b11_ = 0;
}
