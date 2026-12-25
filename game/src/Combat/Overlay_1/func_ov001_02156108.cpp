#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
enum { Enum_ov001_02156108_140 = 0x4c };
#else
enum { Enum_ov001_02156108_140 = 0x8c };
#endif

extern "C" char* GetMessageWindow_020421a0(void);
extern "C" void func_0208beb4(unsigned char* arg0);
extern "C" void UpdateQuestDisplay_0208bb78(void* display, int ticks);
struct QuestDisplay_0208ba54;
extern "C" void ReleaseQuestDisplay_0208ba54(struct QuestDisplay_0208ba54*);
extern "C" int StartEventScriptEntry_ov001_02153948(unsigned short entryId);

struct Struct_ov001_02156108 {
    char unknown_0_[0xa];
    unsigned short state_a_;
    char unknown_c_[0x42];
    unsigned short endScriptEntryId_4e_;
    unsigned short flags_50_;
#if defined(jpn)
    char unknown_52_[0xa8];
#else
    char unknown1_52_[0xac];
#endif
    unsigned char isPenSpriteShown_fe_;
    char unknown_ff_[0x21];
    void* pQuestDisplay_120_;
};

// USA: UpdateEventEndScriptStartState_ov001_02156108
extern "C" ARM int UpdateEventEndScriptStartState_ov001_02156108(struct Struct_ov001_02156108* eventTask) {
    GameState* gameState = GameState::GetInstance();
    char* messageWindow = GetMessageWindow_020421a0();
    unsigned int* gameResources = (unsigned int*)((int)GetGameResources());

    if ((eventTask->flags_50_ & 0x2) || (eventTask->flags_50_ & 0x8)) {
        void* questDisplay = eventTask->pQuestDisplay_120_;
        if (questDisplay) {
            if (*(short*)((char*)questDisplay + 0xd2) >= 0) {
                func_0208beb4((unsigned char*)questDisplay);
                unsigned int ticks = gameState->GetTickCount();
                UpdateQuestDisplay_0208bb78(eventTask->pQuestDisplay_120_, ticks);
                return eventTask->state_a_;
            }
            ReleaseQuestDisplay_0208ba54((struct QuestDisplay_0208ba54*)questDisplay);
        }
        *(int*)(messageWindow + Enum_ov001_02156108_140) = 0;
        eventTask->pQuestDisplay_120_ = 0;
    }

    if (TestFlags00((GameResources*)gameResources, 0x1000) == 0) {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        CancelFontLoad_02094ab0(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x6f, 0x1388, 1, 1);
    }
    eventTask->isPenSpriteShown_fe_ = 0;
    StartEventScriptEntry_ov001_02153948(eventTask->endScriptEntryId_4e_);
    return 0xb;
}
