#if defined(jpn)
enum {Enum_ov023_021f3fbc_3756=0xe28, Enum_ov023_021f3fbc_21896=0x5778};
#else
enum {Enum_ov023_021f3fbc_3756=0xeac, Enum_ov023_021f3fbc_21896=0x5588};
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" int IsJinglePlaying_0209ca2c(void* manager);
extern "C" void CloseResultPanel_ov023_021d8af8(void* resultPanel);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" void* GetParty_02010828(GameState*);
extern "C" void func_ov017_021cc730(int arg0, unsigned char arg1, unsigned char arg2, unsigned char arg3);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void* func_020d6c00(void);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4*, unsigned int);
extern "C" void SetBattleSceneState_ov000_02160d80(void* battleScene, int state);
struct MusicManager_02109bf4_4;
extern "C" void StopMusic_0209c678(struct MusicManager_02109bf4_4*, int);
extern "C" void PopSubOverlay_020a1f4c(int);

extern char gMusicManager_02109bf4;

// USA: UpdateBattleEndFinishPhase_ov023_021f3fbc
extern "C" ARM int UpdateBattleEndFinishPhase_ov023_021f3fbc(char* battleScene) {
    if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4)) {
        return *(int*)(battleScene + Enum_ov023_021f3fbc_3756);
    }

    if (*(void**)(battleScene + Enum_ov023_021f3fbc_21896) != 0) {
        CloseResultPanel_ov023_021d8af8(*(void**)(battleScene + Enum_ov023_021f3fbc_21896));
        *(void**)(battleScene + Enum_ov023_021f3fbc_21896) = 0;
    }

    if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18())) {
        GameState* gameState = GameState::GetInstance();
        unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
        for (int i = 0; i < party[0xf7c]; i++) {
            unsigned char* memberBase = party + i;
            func_ov017_021cc730(memberBase[0xf78], 0, 0, 1);
        }
    }

    int messageWindowAddress = GetMessageWindow_020421a0();
    ResetMessageWindow_02043204((char*)messageWindowAddress);
    CloseMessageWindow_02043124((char*)messageWindowAddress);
    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x20000);
    SetBattleSceneState_ov000_02160d80(battleScene, 4);
    StopMusic_0209c678((struct MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0);
    PopSubOverlay_020a1f4c(1);
    return *(int*)(battleScene + Enum_ov023_021f3fbc_3756);
}
