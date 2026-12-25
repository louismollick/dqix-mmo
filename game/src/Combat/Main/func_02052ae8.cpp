#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif
#if defined(jpn)
#define func_02052bfc func_02053fd8
#endif

int fix32abs(int x);
extern "C" void UpdateNoTextureTimer_0205416c(void* partyMember);

extern "C" {
    void _ZN8Object3D14AdvanceEffectsEv(void* arg0);
    void UpdateGesture_02053634(void* gameObject);
    void UpdateCombatant_020489e8(void* combatant);
    void func_02052bfc(void* arg0);
}

struct Struct_02037d88_11 {
    char unknown_0_[IS_JPN ? 0x170 : 0x17c];
    signed char gestureCount_17c_;
    char unknown_17d_[0x1b4 - 0x17d];
    int targetHeightOffset_1b4_;
    int heightOffset_1b8_;
    int heightOffsetSpeed_1bc_;
};

// USA: UpdatePartyMemberBase_02052ae8
extern "C" ARM void UpdatePartyMemberBase_02052ae8(struct Struct_02037d88_11* partyMember) {
    int isPerformingGesture = partyMember->gestureCount_17c_ > 0;
    if (isPerformingGesture) {
        _ZN8Object3D14AdvanceEffectsEv(partyMember);
        UpdateGesture_02053634(partyMember);
    } else {
        UpdateCombatant_020489e8(partyMember);
        func_02052bfc(partyMember);
    }

    if (partyMember->targetHeightOffset_1b4_ > 0 || partyMember->heightOffset_1b8_ > 0) {
        int heightStep = fix32abs((int)((float)(partyMember->targetHeightOffset_1b4_ - partyMember->heightOffset_1b8_) * 0.1f));
        if (heightStep == 0) {
            partyMember->heightOffset_1b8_ = partyMember->targetHeightOffset_1b4_;
        }
        if (heightStep < partyMember->heightOffsetSpeed_1bc_) {
            partyMember->heightOffsetSpeed_1bc_ = heightStep;
        } else if (partyMember->heightOffsetSpeed_1bc_ < heightStep) {
            partyMember->heightOffsetSpeed_1bc_ += 0x14;
            if (heightStep < partyMember->heightOffsetSpeed_1bc_) {
                partyMember->heightOffsetSpeed_1bc_ = heightStep;
            }
            if (partyMember->heightOffsetSpeed_1bc_ > 0x199) {
                partyMember->heightOffsetSpeed_1bc_ = 0x199;
            }
            heightStep = partyMember->heightOffsetSpeed_1bc_;
        }

        if (partyMember->targetHeightOffset_1b4_ < partyMember->heightOffset_1b8_) {
            partyMember->heightOffset_1b8_ = partyMember->heightOffset_1b8_ - heightStep;
            if (partyMember->heightOffset_1b8_ < partyMember->targetHeightOffset_1b4_) {
                partyMember->heightOffset_1b8_ = partyMember->targetHeightOffset_1b4_;
            }
        } else if (partyMember->heightOffset_1b8_ < partyMember->targetHeightOffset_1b4_) {
            partyMember->heightOffset_1b8_ = partyMember->heightOffset_1b8_ + heightStep;
            if (partyMember->targetHeightOffset_1b4_ < partyMember->heightOffset_1b8_) {
                partyMember->heightOffset_1b8_ = partyMember->targetHeightOffset_1b4_;
            }
        }
    }

    UpdateNoTextureTimer_0205416c(partyMember);
}
