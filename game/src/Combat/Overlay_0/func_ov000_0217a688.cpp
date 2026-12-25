#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Resource/CharacterCreationUI.h>
#include "Resource/StringList.h"

struct Struct_020200c0_5 { char* pSingularText_0_; char* pPluralText_4_; unsigned int grammar_8_; };
struct MessageWindow_020465c0 { char unknown_0_[0x20]; Struct_020200c0_5* pEnemyTargetNoun_20_; };
struct Struct_ov000_02178938 {
    char unknown_0_[0x1c];
    signed char selectedEnemyIndex_1c_;
    char unknown_1d_[0xb8 - 0x1d];
    Struct_0201099c_3 stringList_b8_;
#if defined(jpn)
    char unknown_c0_[0x1d94 - 0xc0];
    char enemyNameTexts_1d94_[8][0x38];
#else
    char unknown1_c0_[0x1d1c - 0xc0];
#endif
    int enemyTargetGroupIndices_1d1c_[8];
    int enemyCombatantIndices_1d3c_[8];
};

extern "C" int func_ov000_02175348(void*, int);
extern "C" MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" int HasCursorFrame_ov000_0217542c(void*);
extern "C" int AppendFrameTag_02041c08(char*, int, int, int, int, int);
extern "C" int AppendCursorTag_02041ea4(char*, int);
extern "C" int AppendText_02042058(char*, const char*);
extern "C" void* __clear(void*, int);
extern "C" void ClearMessageParams_02046380(MessageWindow_020465c0*);
extern "C" void* InitNoun_020e46c4(void*);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" void InitEnemyNoun_020e4ce8(Struct_020200c0_5*, GameObject*, int);
extern "C" void func_ov000_0217aa08(char*, char*);
extern "C" void CopyNoun_020e4f18(Struct_020200c0_5*, Struct_020200c0_5*, int);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void func_02046608(MessageWindow_020465c0*, int, const char*, char*, int, int, unsigned char);
extern "C" int AppendMenuEntry_02041b70(char*, int, const char*);
extern char gListEndXPositionTag_ov000_02184060[];

#if defined(jpn)
extern "C" void func_0203bdf4(char*, char*);
extern "C" void SetMessageString_02046574(MessageWindow_020465c0*, int, char*);
extern "C" void func_020474a8(MessageWindow_020465c0*, int, const char*, char*);
#endif

// USA: BuildPartyEnemyTargetListText_ov000_0217a688
extern "C" ARM void BuildPartyEnemyTargetListText_ov000_0217a688(Struct_ov000_02178938* battleUI, void* panel, int enemyTargetCount, char* text) {
    if (!text) return;
    int cursorEntryIndex;
    unsigned int previousGroupIndex;
#if defined(jpn)
    bool hasListedGroup;
#else
    int hasListedGroup;
#endif
    int selectedEnemyIndex;
    int targetIndex;
    previousGroupIndex = -1;
    cursorEntryIndex = 0;
    hasListedGroup = 0;
    targetIndex = 0;
    selectedEnemyIndex = battleUI->selectedEnemyIndex_1c_;
    for (; targetIndex < enemyTargetCount; ++targetIndex) {
        int groupIndex = battleUI->enemyTargetGroupIndices_1d1c_[targetIndex];
        if (previousGroupIndex == groupIndex) continue;
        previousGroupIndex = groupIndex;
        int enemyCount = func_ov000_02175348(battleUI, groupIndex);
        if (targetIndex <= selectedEnemyIndex && selectedEnemyIndex < targetIndex + enemyCount) cursorEntryIndex = targetIndex;
    }
    MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
#if !defined(jpn)
    GameState* gameState = GameState::GetInstance();
    const char* separatorText = (const char*)((int)((StringList*)(&battleUI->stringList_b8_))->GetString(0));
    const char* entryFormat = (const char*)((int)((StringList*)(&battleUI->stringList_b8_))->GetString(0x754f));
#endif
    previousGroupIndex = -1;
#if defined(jpn)
    int hasFrame = HasCursorFrame_ov000_0217542c(battleUI);
    if (hasFrame)
#else
    if (HasCursorFrame_ov000_0217542c(battleUI))
#endif
        AppendFrameTag_02041c08(text, cursorEntryIndex, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(text, cursorEntryIndex);
    for (int i = 0; i < enemyTargetCount; ++i) {
        int groupIndex = battleUI->enemyTargetGroupIndices_1d1c_[i];
        if (previousGroupIndex == groupIndex) continue;
        previousGroupIndex = groupIndex;
        int enemyCount = func_ov000_02175348(battleUI, groupIndex);
        if (!enemyCount) continue;
#if defined(jpn)
        if (hasListedGroup) AppendText_02042058(text, (const char*)((int)((StringList*)(&battleUI->stringList_b8_))->GetString(0)));
#else
        if (hasListedGroup) AppendText_02042058(text, separatorText);
#endif
#if defined(jpn)
        char enemyName[0x20];
        __clear(enemyName, sizeof(enemyName));
        char entryText[0x40];
        __clear(entryText, sizeof(entryText));
#else
        char entryText[0x80];
        __clear(entryText, sizeof(entryText));
#endif
        int namedTargetSlot = i;
        if (i <= selectedEnemyIndex && selectedEnemyIndex < i + enemyCount) namedTargetSlot = selectedEnemyIndex;
#if defined(jpn)
        func_0203bdf4(battleUI->enemyNameTexts_1d94_[namedTargetSlot], enemyName);
        if (hasFrame && cursorEntryIndex == i) {
            char suffixedName[0x20];
            __clear(suffixedName, sizeof(suffixedName));
            memcpy(suffixedName, enemyName, sizeof(suffixedName));
            memset(enemyName, 0, sizeof(enemyName));
            func_ov000_0217aa08(suffixedName, enemyName);
        }
        ClearMessageParams_02046380(messageWindow);
        SetMessageString_02046574(messageWindow, 0, enemyName);
        SetMessageNumber_020465c0(messageWindow, 0, enemyCount);
        func_020474a8(messageWindow, 10, (const char*)((int)((StringList*)(&battleUI->stringList_b8_))->GetString(0x754f)), entryText);
#else
        ClearMessageParams_02046380(messageWindow);
        Struct_020200c0_5 enemyNoun;
        InitNoun_020e46c4(&enemyNoun);
        GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, battleUI->enemyCombatantIndices_1d3c_[namedTargetSlot]);
        char singularText[0x80];
        __clear(singularText, sizeof(singularText));
        char pluralText[0x80];
        __clear(pluralText, sizeof(pluralText));
        if (enemy) {
            InitEnemyNoun_020e4ce8(&enemyNoun, enemy, 1);
            Struct_020200c0_5 sourceNoun;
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
        func_02046608(messageWindow, 10, entryFormat, entryText, 0x100, 0, 0);
#endif
        AppendMenuEntry_02041b70(text, i, entryText);
        hasListedGroup = 1;
    }
#if !defined(jpn)
    AppendText_02042058(text, gListEndXPositionTag_ov000_02184060);
#endif
}
