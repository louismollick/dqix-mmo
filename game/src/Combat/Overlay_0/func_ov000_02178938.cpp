#include <globaldefs.h>
#include <GameState/GameState.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;
struct Struct_ov000_02178938_3 { char* pSingularText_0_; char* pPluralText_4_; unsigned int grammar_8_; };
struct MessageWindow_020465c0 { char unknown_0_[0x20]; Struct_ov000_02178938_3* pEnemyTargetNoun_20_; };
struct Struct_ov000_02178938 { char unknown_0_[0xb8]; char stringList_b8_[0x20]; char unknown_d8_[0x1c44]; int enemyTargetGroupIndices_1d1c_[8]; int enemyCombatantIndices_1d3c_[8]; };
struct Struct_ov000_02178938_2 { char unknown_0_[0x1d]; signed char enemyTargetSlot_1d_; };
extern "C" int func_ov000_02175348(void*, int);
extern "C" int HasCursorFrame_ov000_0217542c(void*);
extern "C" MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" void AppendFrameTag_02041c08(char*, int, int, int, int, int);
extern "C" void AppendCursorTag_02041ea4(char*, int);
extern "C" void AppendText_02042058(char*, const char*);
extern "C" void __clear(void*, int);
extern "C" void ClearMessageParams_02046380(MessageWindow_020465c0*);
extern "C" void InitNoun_020e46c4(void*);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" void InitEnemyNoun_020e4ce8(Struct_ov000_02178938_3*, GameObject*, int);
extern "C" void func_ov000_0217aa08(char*, char*);
extern "C" void CopyNoun_020e4f18(Struct_ov000_02178938_3*, Struct_ov000_02178938_3*, int);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void func_02046608(MessageWindow_020465c0*, int, const char*, char*, int, int, unsigned char);
extern "C" void AppendMenuEntry_02041b70(char*, int, const char*);
extern const char gListEndXPositionTag_ov000_02184060[];


// USA: BuildPanelEnemyTargetListText_ov000_02178938
extern "C" ARM void BuildPanelEnemyTargetListText_ov000_02178938(Struct_ov000_02178938* battleUI, Struct_ov000_02178938_2* panel, int enemyTargetCount, char* text) {
    if (!text) return;
    int previousGroupIndex = -1;
    int cursorEntryIndex = 0;
    int hasListedGroup = 0;
    int enemyTargetSlot = panel->enemyTargetSlot_1d_;
    for (int i = 0; i < enemyTargetCount; i++) {
        int groupIndex = battleUI->enemyTargetGroupIndices_1d1c_[i];
        if (previousGroupIndex != groupIndex) {
            previousGroupIndex = groupIndex;
            int enemyCount = func_ov000_02175348(battleUI, groupIndex);
            if (i <= enemyTargetSlot && enemyTargetSlot < i + enemyCount) cursorEntryIndex = i;
        }
    }
    int hasFrame = HasCursorFrame_ov000_0217542c(battleUI);
    MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
    GameState* gameState = GameState::GetInstance();
    const char* separatorText = (const char*)((int)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0));
    const char* entryFormat = (const char*)((int)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x754f));
    previousGroupIndex = -1;
    if (hasFrame) {
        AppendFrameTag_02041c08(text, cursorEntryIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(text, cursorEntryIndex);
    for (int i = 0; i < enemyTargetCount; i++) {
        int groupIndex = battleUI->enemyTargetGroupIndices_1d1c_[i];
        if (previousGroupIndex != groupIndex) {
            previousGroupIndex = groupIndex;
            int enemyCount = func_ov000_02175348(battleUI, groupIndex);
            if (enemyCount) {
                if (hasListedGroup) AppendText_02042058(text, separatorText);
                char entryText[128];
                __clear(entryText, 128);
                int namedTargetSlot = i;
                if (i <= enemyTargetSlot && enemyTargetSlot < i + enemyCount) namedTargetSlot = enemyTargetSlot;
                ClearMessageParams_02046380(messageWindow);
                Struct_ov000_02178938_3 enemyNoun;
                InitNoun_020e46c4(&enemyNoun);
                GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, battleUI->enemyCombatantIndices_1d3c_[namedTargetSlot]);
                char singularText[128];
                char pluralText[128];
                __clear(singularText, 128);
                __clear(pluralText, 128);
                if (enemy) {
                    InitEnemyNoun_020e4ce8(&enemyNoun, enemy, 1);
                    Struct_ov000_02178938_3 sourceNoun;
                    InitEnemyNoun_020e4ce8(&sourceNoun, enemy, 0);
                    func_ov000_0217aa08(enemyNoun.pSingularText_0_, singularText);
                    func_ov000_0217aa08(enemyNoun.pPluralText_4_, pluralText);
                    enemyNoun.pSingularText_0_ = singularText;
                    enemyNoun.pPluralText_4_ = pluralText;
                    CopyNoun_020e4f18(&sourceNoun, &enemyNoun, 2);
                    enemyNoun.grammar_8_ &= ~0x80000000;
                }
                messageWindow->pEnemyTargetNoun_20_ = &enemyNoun;
                SetMessageNumber_020465c0(messageWindow, 0, enemyCount);
                func_02046608(messageWindow, 10, entryFormat, entryText, 256, 0, 0);
                AppendMenuEntry_02041b70(text, i, entryText);
                hasListedGroup = 1;
            }
        }
    }
    AppendText_02042058(text, gListEndXPositionTag_ov000_02184060);
}
