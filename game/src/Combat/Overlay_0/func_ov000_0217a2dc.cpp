#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "Resource/StringList.h"

struct Struct_0201099c_3;

extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);

extern "C" int AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" const char** FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" int AppendHorizontalLineTag_02041cc0(char* buffer, int y);
#if defined(jpn)
extern "C" void* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void*);
extern "C" void SetMessageString_02046574(void*, int, const char*);
extern "C" void __clear(void*, int);
extern "C" void func_02041f50(const char*, char*);
extern char data_ov000_021851af[];
#endif

struct Struct_ov000_0217a2dc {
    char unknown_0_[0x10];
    unsigned short actionIds_10_[5];
    signed char actionCount_1a_;
#if defined(jpn)
    char unknown_1b_[0x1fa5 - 0x1b];
#else
    char unknown1_1b_[0x1d6d - 0x1b];
#endif
    signed char coOpActionRow_1d6d_;
    char unknown_1d6e_[0x1d81 - 0x1d6e];
    unsigned char windowRebuildStep_1d81_;
};

// USA: BuildCoOpDeGraceMenuText_ov000_0217a2dc
extern "C" ARM void BuildCoOpDeGraceMenuText_ov000_0217a2dc(struct Struct_ov000_0217a2dc* battleUI, int panel, char* text) {
    struct Struct_0201099c_3* stringList = (struct Struct_0201099c_3*)((char*)battleUI + 0xb8);
    const char* coupDeGraceText = (const char*)((int)((StringList*)(stringList))->GetString(0x1f));
    const char* separatorText = (const char*)((int)((StringList*)(stringList))->GetString(0));
    signed char cursorIndex = battleUI->coOpActionRow_1d6d_;
    AppendText_02042058(text, separatorText);

    if (battleUI->windowRebuildStep_1d81_) {
        if (HasCursorFrame_ov000_0217542c(battleUI)) {
            AppendFrameTag_02041c08(text, cursorIndex, 8, 5, 5, 5);
        }
        ActionTables_02108e10* actionTables = GetActionTables_020797dc();
        if (actionTables == NULL) {
            return;
        }
        for (int i = 0; i < battleUI->actionCount_1a_; i++) {
#if defined(jpn)
            if (i == cursorIndex) {
                AppendTextColorTag_02041e70(text, 5);
            } else {
                AppendTextColorTag_02041e70(text, 3);
            }
#else
            int colorIndex = 3;
            if (i == cursorIndex) {
                colorIndex = 5;
            }
            AppendTextColorTag_02041e70(text, colorIndex);
#endif
            if (battleUI->actionIds_10_[i] == 0) {
                AppendText_02042058(text, coupDeGraceText);
            } else {
                const char** action = FindActionData_02079e2c((char*)actionTables, (short)battleUI->actionIds_10_[i]);
                if (action == NULL) {
                    continue;
                }
#if defined(jpn)
                char plainActionName[0x40];
                __clear(plainActionName, sizeof(plainActionName));
                func_02041f50(*action, plainActionName);
                AppendText_02042058(text, plainActionName);
#else
                AppendText_02042058(text, *action);
#endif
            }
            if (i == battleUI->actionCount_1a_ - 1) {
                continue;
            }
            AppendText_02042058(text, separatorText);
        }
    } else {
        if (HasCursorFrame_ov000_0217542c(battleUI)) {
            AppendFrameTag_02041c08(text, cursorIndex, 8, 5, 5, 5);
        }
        AppendCursorTag_02041ea4(text, cursorIndex);
        ActionTables_02108e10* actionTables = GetActionTables_020797dc();
        if (actionTables == NULL) {
            return;
        }
        for (int i = 0; i < battleUI->actionCount_1a_; i++) {
            if (battleUI->actionIds_10_[i] == 0) {
                AppendMenuEntry_02041b70(text, i, coupDeGraceText);
            } else {
                const char** action = FindActionData_02079e2c((char*)actionTables, (short)battleUI->actionIds_10_[i]);
                if (action == NULL) {
                    continue;
                }
#if defined(jpn)
                char plainActionName[0x40];
                __clear(plainActionName, sizeof(plainActionName));
                func_02041f50(*action, plainActionName);
                AppendMenuEntry_02041b70(text, i, plainActionName);
#else
                AppendMenuEntry_02041b70(text, i, *action);
#endif
            }
            if (i == battleUI->actionCount_1a_ - 1) {
                continue;
            }
            AppendText_02042058(text, separatorText);
        }
    }

    AppendTextColorTag_02041e70(text, 0xf);
#if defined(jpn)
    void* messageWindow = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(messageWindow);
    SetMessageString_02046574(messageWindow, 0,
        (const char*)((int)((StringList*)(stringList))->GetString(0x21)));
    AppendText_02042058(text, data_ov000_021851af);
#else
    const char* titleText = (const char*)((int)((StringList*)(stringList))->GetString(0x21));
    AppendPositionTag_02041a90(text, (0xb0 - func_020420e8(titleText, 0)) >> 1, 5);
    AppendText_02042058(text, titleText);
    AppendHorizontalLineTag_02041cc0(text, 0x11);
#endif
}
