#if defined(jpn)
enum { Enum_ov017_0218dba0_14076 = 0x34ec, Enum_ov017_0218dba0_56 = 0x58, Enum_ov017_0218dba0_60 = 0x5c };
#else
enum { Enum_ov017_0218dba0_14076 = 0x36fc, Enum_ov017_0218dba0_56 = 0x38, Enum_ov017_0218dba0_60 = 0x3c };
#endif

#include <globaldefs.h>
#include "Combat/ActorAction.h"
#include "GameState/GameState.h"
#include "NitroSDK/Graphics3D/RenderConfig.h"
#include "Resource/GameResources.h"

extern "C" void* GetZone3D_02012fe4(void);

struct Struct_0203402c;
extern "C" int IsInPitfall_0203402c(struct Struct_0203402c* gameObject);

extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);

struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);

struct Struct_ov017_0218dba0;

extern "C" void DrawShadow_0208f87c(const void* position, int color, int scale, int alpha, int polygonId);

// USA: DrawPartyMemberShadow_ov017_0218dba0
extern "C" ARM void DrawPartyMemberShadow_ov017_0218dba0(int memberIndex) {
    GameState* gameState = GameState::GetInstance();
    GameObject* member = gameState->GetPartyMemberByIndex(memberIndex);
    if (member == 0) {
        return;
    }
    if (IsInPitfall_0203402c((struct Struct_0203402c*)member) != 0) {
        return;
    }

    unsigned short color;
    int zoneShadowAlpha;
    void* taskQueue;

    void* gameResources = GetGameResources();
    taskQueue = *(void**)((char*)gameResources + Enum_ov017_0218dba0_14076);
    void* zone = GetZone3D_02012fe4();
    color = *(unsigned short*)((char*)zone + Enum_ov017_0218dba0_56);
    zoneShadowAlpha = *(int*)((char*)zone + Enum_ov017_0218dba0_60);

    Vector3fix shadowPosition = member->obj3D_.MaybeGetShadowSource();

    int memberAlpha = ((Object3D*)((struct Struct_ov017_0218dba0*)member))->GetCombinedAlpha();
    float alphaScale = (float)zoneShadowAlpha / 31.0f;
    int shadowAlpha = (int)(alphaScale * (float)memberAlpha);

    if (member != 0) {
        LadderAction_02037d10* ladderAction = GetLadderAction_020399a8(member);
        if (ladderAction->isOnLadder_0_ != 0) {
            ladderAction = GetLadderAction_020399a8(member);
            unsigned char ladderPhase = ladderAction->phase_1_;
            if (ladderPhase == 1 || ladderPhase == 4) {
                shadowAlpha = ladderAction->shadowAlpha_50_;
            }
            if (ladderPhase == 2 || ladderPhase == 6) {
                shadowAlpha = ladderAction->shadowAlpha_50_;
                shadowPosition.y = ladderAction->shadowY_4c_;
            }
        }
    }

    if (*(short*)((char*)GetZoneEntry_0200fd0c(gameState) + 0x6c) == 0x270f) {
        if (GetQueueHeadType_02046b24((struct QueueNode_02015438**)taskQueue) == 3) {
            shadowAlpha = 0;
        }
    }

    if (member->obj3D_.GetFlag(0x10) == 0) {
        int scale = (int)(0.9f * (float)((Object3D*)((unsigned char*)member))->GetRadius());
        DrawShadow_0208f87c(&shadowPosition, color, scale, shadowAlpha, 8);
    } else {
        Nitro3DRenderConfig::SubmitToFifo();
    }
}
