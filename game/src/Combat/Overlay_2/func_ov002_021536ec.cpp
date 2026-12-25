#include <globaldefs.h>

#if defined(jpn)
#define data_ov002_0216ccc4 data_ov002_0216d2e4
#endif

class Struct_ov002_021536ec {
public:
    char *pActionTables_0_;
};
typedef int (Struct_ov002_021536ec::*Type_ov002_021536ec)(void *arg, void *item, int mode);

struct Struct_ov002_0216ccc0 {
    short key_0_;
    Type_ov002_021536ec handler_4_;
};
struct Struct_ov002_021536ec_2 {
    char unknown_0_[0x18];
    unsigned int addedEffect_18_0_ : 5;
    unsigned int effect_18_5_ : 7;
    unsigned int unknown_19_4_ : 20;
};
struct Struct_ov002_0216ccc4 {
    int handlerAddress_0_;
    int unknown_4_[2];
};

extern "C" void *FindActionData_02079e2c(char *actionTables, int actionId);

extern "C" unsigned int data_ov002_0216d3a0[2];
extern "C" Type_ov002_021536ec gNullMemberFunctionPointer_020e6d5c;
extern "C" struct Struct_ov002_0216ccc0 gFieldEffectHandlers_ov002_0216cce4[12];
extern "C" struct Struct_ov002_0216ccc4 data_ov002_0216cce8[12];
extern "C" struct Struct_ov002_0216ccc0 gFieldAddedEffectHandlers_ov002_0216ccc0[3];
extern "C" struct Struct_ov002_0216ccc4 data_ov002_0216ccc4[3];

// USA: ApplyFieldActionEffects_ov002_021536ec
extern "C" ARM int ApplyFieldActionEffects_ov002_021536ec(Struct_ov002_021536ec *actionContext, short *request) {
    if (actionContext->pActionTables_0_ == NULL) return 0;
    if (request == NULL) return 0;
    struct Struct_ov002_021536ec_2 *actionData = (struct Struct_ov002_021536ec_2 *) FindActionData_02079e2c(actionContext->pActionTables_0_, *request);
    if (actionData == NULL) return 0;
    struct Struct_ov002_0216ccc0 *addedEffectHandlers;

    int effectResult = 0;
    if (!(data_ov002_0216d3a0[1] & 1)) {
        Type_ov002_021536ec nullHandler            = gNullMemberFunctionPointer_020e6d5c;
        gFieldEffectHandlers_ov002_0216cce4[0].handler_4_  = nullHandler;
        gFieldEffectHandlers_ov002_0216cce4[11].handler_4_ = nullHandler;
        data_ov002_0216d3a0[1] |= 1;
    }
    unsigned int effect = actionData->effect_18_5_;
    for (int i = 0; gFieldEffectHandlers_ov002_0216cce4[i].key_0_ >= 0; i++) {
        if (effect == gFieldEffectHandlers_ov002_0216cce4[i].key_0_) {
            if (data_ov002_0216cce8[i].handlerAddress_0_ != 0) {
                effectResult = (actionContext->*gFieldEffectHandlers_ov002_0216cce4[i].handler_4_)(request, actionData, 0);
            }
            break;
        }
    }

    int addedEffectResult = 0;
    if (!(data_ov002_0216d3a0[0] & 1)) {
        Type_ov002_021536ec nullAddedEffectHandler           = gNullMemberFunctionPointer_020e6d5c;
        gFieldAddedEffectHandlers_ov002_0216ccc0[0].handler_4_ = nullAddedEffectHandler;
        gFieldAddedEffectHandlers_ov002_0216ccc0[2].handler_4_ = nullAddedEffectHandler;
        data_ov002_0216d3a0[0] |= 1;
    }
    unsigned int addedEffect = actionData->addedEffect_18_0_;
    int i;
    for (i = 0, addedEffectHandlers = (gFieldEffectHandlers_ov002_0216cce4 - 3); addedEffectHandlers[i].key_0_ >= 0; i++) {
        if (addedEffect == addedEffectHandlers[i].key_0_) {
            if (data_ov002_0216ccc4[i].handlerAddress_0_ != 0) {
                addedEffectResult = (actionContext->*addedEffectHandlers[i].handler_4_)(request, actionData, 1);
            }
            break;
        }
    }
    return (effectResult || addedEffectResult) ? 1 : 0;
}
