#if defined(jpn)
#define R(j,u) (j)
#define data_ov001_02164ca4 data_ov001_02166270
#define data_ov028_021d9aa0 data_ov028_021da400
#define func_ov014_0218854c func_ov014_0218942c
#define func_ov014_021885bc func_ov014_0218948c
#define func_ov015_02191f04 func_ov015_02192a48
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

#include <NitroSDK/Matrix.h>

struct Struct_ov001_02159ef0 {
    int unknown_0_;
};

struct Struct_ov001_0215a134 {
    struct Struct_ov001_02159ef0* pFirstCommand_0_;
    struct Struct_ov001_02159ef0* pLastCommand_4_;
};

struct Struct_ov001_0215a134_2 {
    void* unknown_0_;
    int unknown_4_;
    struct Struct_ov001_0215a134 commandLists_8_[8];
    char unknown_48_[0x28];
    int actorIndex_70_;
    Vector3fix position_74_;
    Vector3fix rotation_80_;
    float alpha_8c_;
    int radius_90_;
};

struct Struct_020130a8;

typedef int (*Type_020130a8)(struct Struct_ov001_02159ef0* node, struct Struct_ov001_0215a134_2* actor);

extern struct Struct_020130a8* gEventObjectSlots_ov001_02165884;
extern Type_020130a8 data_ov001_02164ca4[];

extern "C" int func_ov001_02164418(struct Struct_020130a8* arg0, int arg1, Vector3fix* arg2);
extern "C" int func_ov001_021644c8(struct Struct_020130a8* arg0, int arg1, Vector3fix* arg2);
extern "C" int func_ov001_0216427c(struct Struct_020130a8* arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" int func_ov001_02164320(struct Struct_020130a8* arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" int func_ov001_02164908(struct Struct_020130a8* arg0, int arg1, int arg2);
extern "C" int func_ov001_021649d4(struct Struct_020130a8* arg0, int arg1, int arg2);
extern "C" void ResetEventActorState_ov001_02159d9c(struct Struct_ov001_0215a134_2* actorState);
extern "C" struct Struct_ov001_02159ef0* func_ov001_02159ef0(void* arg0, struct Struct_ov001_02159ef0* arg1);

// USA: UpdateEventActor_ov001_0215a134
extern "C" ARM void UpdateEventActor_ov001_0215a134(struct Struct_ov001_0215a134_2* actorState) {
    struct Struct_ov001_02159ef0* command;
    int i;
    struct Struct_ov001_02159ef0** firstCommandLink;
    struct Struct_ov001_02159ef0** lastCommandLink;

    if (actorState->actorIndex_70_ <= -1) {
        return;
    }
    if (func_ov001_02164418(gEventObjectSlots_ov001_02165884, actorState->actorIndex_70_, &actorState->position_74_) == 0) {
        ResetEventActorState_ov001_02159d9c(actorState);
        return;
    }
    func_ov001_021644c8(gEventObjectSlots_ov001_02165884, actorState->actorIndex_70_, &actorState->rotation_80_);

    for (i = 0; i < 8; i++) {
        switch (i) {
        case 0:
            firstCommandLink = &actorState->commandLists_8_[0].pFirstCommand_0_;
            lastCommandLink = &actorState->commandLists_8_[0].pLastCommand_4_;
            break;
        case 1:
            firstCommandLink = &actorState->commandLists_8_[1].pFirstCommand_0_;
            lastCommandLink = &actorState->commandLists_8_[1].pLastCommand_4_;
            break;
        case 2:
            firstCommandLink = &actorState->commandLists_8_[2].pFirstCommand_0_;
            lastCommandLink = &actorState->commandLists_8_[2].pLastCommand_4_;
            break;
        case 3:
            firstCommandLink = &actorState->commandLists_8_[3].pFirstCommand_0_;
            lastCommandLink = &actorState->commandLists_8_[3].pLastCommand_4_;
            break;
        case 4:
            firstCommandLink = &actorState->commandLists_8_[4].pFirstCommand_0_;
            lastCommandLink = &actorState->commandLists_8_[4].pLastCommand_4_;
            break;
        case 5:
            firstCommandLink = &actorState->commandLists_8_[5].pFirstCommand_0_;
            lastCommandLink = &actorState->commandLists_8_[5].pLastCommand_4_;
            break;
        case 6:
            firstCommandLink = &actorState->commandLists_8_[6].pFirstCommand_0_;
            lastCommandLink = &actorState->commandLists_8_[6].pLastCommand_4_;
            break;
        case 7:
            firstCommandLink = &actorState->commandLists_8_[7].pFirstCommand_0_;
            lastCommandLink = &actorState->commandLists_8_[7].pLastCommand_4_;
            break;
        }

        command = *firstCommandLink;
        while (command != NULL) {
            if (command->unknown_0_ > 0 && command->unknown_0_ < 0x1a) {
                if (data_ov001_02164ca4[command->unknown_0_](command, actorState) != 0) {
                    break;
                }
            } else {
                command = NULL;
                break;
            }
            command = func_ov001_02159ef0(actorState, command);
        }
        *firstCommandLink = command;
        if (command == NULL) {
            *lastCommandLink = NULL;
        }
    }

    Vector3fix position = actorState->position_74_;
    func_ov001_0216427c(gEventObjectSlots_ov001_02165884, actorState->actorIndex_70_, position.x, position.y, position.z);
    Vector3fix rotation = actorState->rotation_80_;
    func_ov001_02164320(gEventObjectSlots_ov001_02165884, actorState->actorIndex_70_, rotation.x, rotation.y, rotation.z);
    func_ov001_02164908(gEventObjectSlots_ov001_02165884, actorState->actorIndex_70_, actorState->alpha_8c_);
    func_ov001_021649d4(gEventObjectSlots_ov001_02165884, actorState->actorIndex_70_, actorState->radius_90_);
}
