#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov017_021b9bcc;
extern "C" int GetStorySubStep_02010804(char* gameState);

struct Struct_ov017_021d8438 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    int unknown_4_;
    int unknown_8_;
    int matchedSubStep_c_;
    int unknown_10_;
    void* pText_14_;
    int talkCount_18_;
    char unknown_1c_[4];
    int zoneTalkCount_20_;
};
extern struct Struct_ov017_021d8438 gTalkScriptState_ov017_021d8438;

// USA: SetTalkTextIfKeyMatches_ov017_021b9bcc
extern "C" ARM int SetTalkTextIfKeyMatches_ov017_021b9bcc(int lineKey, void* text) {
    struct Struct_ov017_021b9bcc* gameState = (struct Struct_ov017_021b9bcc*)GameState::GetInstance();
    int keyInGroup = lineKey % 80;
    int lineKind = keyInGroup / 16;
    int lineNumber = keyInGroup % 16;
    int keyGroup = lineKey / 80;
    int scriptKey = gTalkScriptState_ov017_021d8438.unknown_8_;
    if (keyGroup != scriptKey / 80) return 0;

    if (lineKind == 0) {
        if (lineNumber <= gTalkScriptState_ov017_021d8438.talkCount_18_) {
            gTalkScriptState_ov017_021d8438.pText_14_ = text;
        } else {
            return 0;
        }
    } else if (lineKind == 1) {
        if (lineNumber <= gTalkScriptState_ov017_021d8438.zoneTalkCount_20_) {
            gTalkScriptState_ov017_021d8438.pText_14_ = text;
        } else {
            return 0;
        }
    } else if (lineKind == 2) {
        if (lineKey == scriptKey) {
            gTalkScriptState_ov017_021d8438.pText_14_ = text;
        } else {
            return 0;
        }
    } else if (lineKind == 3) {
        if (lineKey == scriptKey) {
            gTalkScriptState_ov017_021d8438.pText_14_ = text;
        } else {
            return 0;
        }
    } else if (lineKind == 4) {
        int storySubStep = GetStorySubStep_02010804((char*)gameState);
        if (lineNumber <= storySubStep && lineNumber >= gTalkScriptState_ov017_021d8438.matchedSubStep_c_) {
            gTalkScriptState_ov017_021d8438.pText_14_ = text;
            gTalkScriptState_ov017_021d8438.matchedSubStep_c_ = lineNumber;
        } else {
            return 0;
        }
    }
    return 1;
}
