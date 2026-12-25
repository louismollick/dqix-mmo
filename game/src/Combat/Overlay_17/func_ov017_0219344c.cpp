#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"

struct QueueNode_02015438;
struct Struct_02033f2c;
struct Struct_02033f44;
struct Struct_02010604;
struct Struct_02018300_3;
struct Zone3D_02017098;
struct Struct_ov009_0218aa28;

class Struct_ov017_0219344c_2 : public Object3D {
public:
    short fallSpeed_ac_;
    unsigned char unknown_ae_[0xc1 - 0xae];
    unsigned char unknown_c1_0_ : 3;
    unsigned char isLaunched_c1_3_ : 1;
    unsigned char unknown_c1_4_ : 4;
#if defined(jpn)
    unsigned char unknown_c2_[0x180 - 0xc2];
#else
    unsigned char unknown1_c2_[0x18c - 0xc2];
#endif
    unsigned int memberFlags_18c_;
};

struct Struct_ov017_0219344c_3 {
    unsigned short currentZoneID_0_;
#if defined(jpn)
    unsigned char unknown_2_[0x84c - 0x2];
#else
    unsigned char unknown1_2_[0x82c - 0x2];
#endif
    int blockCount_82c_;
    unsigned char unknown_830_[0x23b8 - 0x830];
    unsigned char isInMainGrottoFloor_23b8_;
};

struct Struct_ov017_0219344c_4 {
    Vector3i upperCorner_0_;
    Vector3i lowerCorner_c_;
};

struct Struct_ov017_0219344c_5 {
    unsigned char unknown_0_[0x980];
};

struct Struct_ov017_0219344c {
    unsigned char kind_0_;
    unsigned char unknown_1_;
    unsigned short targetIndex_2_;
};

extern "C" void* GetZone3D_02012fe4(void);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438** queue);
extern "C" void ClearWallCollision_02033f2c(Struct_02033f2c* object);
extern "C" int func_ov017_0218df50(void* arg0, void* arg1);
extern "C" int UpdatePotOrBarrelContact_ov017_0218dfd8(Struct_ov017_0219344c_2* object);
extern "C" int GetCollidedWallTriangle_02033f44(Struct_02033f44* object);
extern "C" int func_02039dcc(unsigned char* arg0);
extern "C" int func_ov017_02193290(Struct_ov017_0219344c_4* arg0, Struct_ov017_0219344c_2* arg1, Vector3i* arg2, Vector3i* arg3, int* arg4, int* arg5, int arg6);
extern "C" int GetCollisionTriangles_02017d90(Struct_ov017_0219344c_3* zone, int blockIndex, Struct_ov017_0219344c_5* packedTriangles, Struct_ov017_0219344c_4 searchBox, Struct_ov017_0219344c_2* object);
extern "C" int CollideObjectWithTriangles_ov017_02192b48(Struct_ov017_0219344c_5* packedTriangles, Struct_ov017_0219344c_4* searchBox, int triangleCount, Struct_ov017_0219344c_2* object, int storeWallAttributes, Vector3i* previousPosition, Vector3i* position, int* startHeight, int* highestGroundHeight, int isWallCollisionEnabled, int* isOnGround, int storeAttributes, int blockIndex, int isSnappingToGround);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" int SetMotion_02033b88(Struct_02010604* object, int motion);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void StopGesture_020531f0(GameObject* gameObject);
extern "C" unsigned char* GetChest_020177a8(unsigned char* zone, int index);
extern "C" void func_ov017_0218daa8(void* arg0, Struct_ov009_0218aa28* arg1, int arg2, int arg3, unsigned char arg4);
extern "C" unsigned char* GetPotOrBarrel_0201777c(Zone3D_02017098* zone, int index);

#define SETUP_PROBE()                                          \
    do {                                                       \
        searchBox.upperCorner_0_ = position;                                       \
        searchBox.lowerCorner_c_ = position;                                    \
        searchBox.upperCorner_0_.x += object->GetRadius() / 2;                  \
        searchBox.upperCorner_0_.y += object->GetHeight();                      \
        searchBox.upperCorner_0_.z += object->GetRadius() / 2;                  \
        searchBox.lowerCorner_c_.x -= object->GetRadius() / 2;               \
        searchBox.lowerCorner_c_.y -= 0xa000;                              \
        searchBox.lowerCorner_c_.z -= object->GetRadius() / 2;               \
    } while (0)

// USA: UpdateGameObjectCollision_ov017_0219344c
extern "C" ARM int UpdateGameObjectCollision_ov017_0219344c(Struct_ov017_0219344c_2* object, int isWallAttributeUpdateEnabled, Vector3i* previousPosition, int stepCount, int* hasHitNPC, int* hasHitObstacle) {
    Struct_ov017_0219344c_5 packedTriangles;
    int isGrounded;
    int highestGroundY;
    int startPositionY;
    GameState* gameState;
    Struct_ov017_0219344c_3* zone;
    int totalTriangleCount;
    int isGroundSnapRequested;
    int isWallCollisionEnabled;
    int grottoTile;
    int isAttributeUpdateEnabled;
    int isInMainGrottoFloor;
    int chestWallHitCount;
    int recheckChestWallHitCount;
    int wallHitCount;
    int hasHitNPCAtMidPosition;
    int hasHitObstacleAtMidPosition;
    int currentZoneId;
    int previousFallSpeed;

    gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    zone = (Struct_ov017_0219344c_3*)GetZone3D_02012fe4();
    totalTriangleCount = 0;
    QueueNode_02015438** queue = (QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0];
    currentZoneId = zone->currentZoneID_0_;
    Vector3i startPosition = object->position_;
    previousFallSpeed = object->fallSpeed_ac_;
    isGroundSnapRequested = object->GetFlags() & 0x4000000;
    object->DisableFlag(0x4000000);
    isWallCollisionEnabled = 1;
    if (TestFlags00(gameResources, 0x400) != 0 && g_keyManager.TestKeysHeld(1) != 0) {
        isWallCollisionEnabled = 0;
    }
    if ((object->unknown_0_ & 0x100) && (object->memberFlags_18c_ & 1)) {
        isWallCollisionEnabled = 0;
    }
    Struct_ov017_0219344c_4 searchBox;
    Vector3i position = object->position_;
    Vector3i stepOffset;
    Vector3i stepEntryPosition;
    SETUP_PROBE();
    isGrounded = 1;
    if (GetQueueHeadType_02046b24(queue) != 3 || object->isLaunched_c1_3_) {
        object->fallSpeed_ac_ += 0x51;
    }
    if (object->fallSpeed_ac_ > 0x1000) {
        object->fallSpeed_ac_ = 0x1000;
    }
    ClearWallCollision_02033f2c((Struct_02033f2c*)object);
    isAttributeUpdateEnabled = 1;
    isInMainGrottoFloor = zone->isInMainGrottoFloor_23b8_;
    if (isInMainGrottoFloor != 0) {
        grottoTile = (int)(((float)(object->position_.x + 0x4000) / 4096.0f) / 8.0f)
             + ((int)(((float)(object->position_.z + 0x4000) / 4096.0f) / 8.0f) << 4);
    }
    highestGroundY = object->position_.y - 0xa000;
    startPositionY = object->position_.y;

    if (stepCount == 2 && previousPosition != NULL) {
        stepCount = 2;
        Vector3fix_Subtract(&position, previousPosition, &stepOffset);
        Vector3fixMultiplyScalar(&stepOffset, 0x800, &stepOffset);
        Vector3i midPosition = *previousPosition;
        Vector3fix_Add(&midPosition, &stepOffset, &midPosition);
        object->position_ = midPosition;
        position = midPosition;
    } else {
        stepCount = 1;
    }

    Vector3i* stepFallbackPosition = previousPosition;
    chestWallHitCount = 0;
    recheckChestWallHitCount = 0;
    hasHitNPCAtMidPosition = 0;
    hasHitObstacleAtMidPosition = 0;
    for (int i = 0; i < stepCount; i++) {
        if (stepCount == 2 && i == 0 && hasHitNPC != NULL && hasHitObstacle != NULL) {
            stepEntryPosition = object->position_;
            stepFallbackPosition = &stepEntryPosition;
            hasHitNPCAtMidPosition |= func_ov017_0218df50(object, 0);
            hasHitObstacleAtMidPosition |= hasHitNPCAtMidPosition;
            hasHitObstacleAtMidPosition |= UpdatePotOrBarrelContact_ov017_0218dfd8(object);
            Vector3i pushedPosition = object->position_;
            position = pushedPosition;
            *hasHitNPC = hasHitNPCAtMidPosition;
            *hasHitObstacle = hasHitObstacleAtMidPosition;
            SETUP_PROBE();
        }
        if (i == 1) {
            stepEntryPosition = object->position_;
            stepFallbackPosition = &stepEntryPosition;
            if (hasHitNPC != NULL && hasHitObstacle != NULL) {
                if (GetCollidedWallTriangle_02033f44((Struct_02033f44*)object) && !func_02039dcc((unsigned char*)object) && hasHitObstacleAtMidPosition != 0) {
                    object->position_ = *previousPosition;
                    break;
                }
                if (GetCollidedWallTriangle_02033f44((Struct_02033f44*)object)) {
                    *hasHitNPC |= func_ov017_0218df50(object, 0);
                    *hasHitObstacle |= *hasHitNPC;
                    *hasHitObstacle |= UpdatePotOrBarrelContact_ov017_0218dfd8(object);
                    if (*hasHitObstacle != 0) {
                        object->position_ = *previousPosition;
                        break;
                    }
                }
            }
            Vector3i nextPosition = object->position_;
            Vector3fix_Add(&nextPosition, &stepOffset, &nextPosition);
            object->position_ = nextPosition;
            if (hasHitNPC != NULL && hasHitObstacle != NULL) {
                *hasHitNPC |= func_ov017_0218df50(object, 0);
                *hasHitObstacle |= *hasHitNPC;
                *hasHitObstacle |= UpdatePotOrBarrelContact_ov017_0218dfd8(object);
                if (GetCollidedWallTriangle_02033f44((Struct_02033f44*)object) && *hasHitObstacle != 0) {
                    object->position_ = *previousPosition;
                    break;
                }
            }
            position = object->position_;
            SETUP_PROBE();
        }
        wallHitCount = 0;
        chestWallHitCount = 0;
        if (isWallCollisionEnabled != 0) {
            chestWallHitCount += func_ov017_02193290(&searchBox, object, stepFallbackPosition, &position, &startPositionY, &highestGroundY, isGroundSnapRequested);
        }
        for (int j = 0; j < zone->blockCount_82c_; j++) {
            if (isInMainGrottoFloor != 0) {
                if (j == 0x100) {
                    isAttributeUpdateEnabled = 0;
                } else if (j != grottoTile) {
                    continue;
                }
            }
            int triangleCount = GetCollisionTriangles_02017d90(zone, j, &packedTriangles, searchBox, object);
            if (triangleCount > 0) {
                totalTriangleCount += triangleCount;
                wallHitCount += CollideObjectWithTriangles_ov017_02192b48(&packedTriangles, &searchBox, triangleCount, object, isWallAttributeUpdateEnabled, stepFallbackPosition, &position, &startPositionY, &highestGroundY, isWallCollisionEnabled, &isGrounded, isAttributeUpdateEnabled, j, isGroundSnapRequested);
            }
        }
        if (stepFallbackPosition != NULL && wallHitCount != 0) {
            short objectIndex = object->unknown_4_;
            if (objectIndex != GetOwnPartyLeaderObjectIndex_020100b0(gameState)) {
                continue;
            }
            recheckChestWallHitCount = func_ov017_02193290(&searchBox, object, stepFallbackPosition, &position, &startPositionY, &highestGroundY, isGroundSnapRequested);
            if (recheckChestWallHitCount != 0) {
                position.x = stepFallbackPosition->x;
                position.z = stepFallbackPosition->z;
                object->position_ = *previousPosition;
                break;
            }
        }
    }

    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader->obj3D_.GetFlag(0x8000000)) {
        isGrounded = 0;
    }
    if (currentZoneId == 10000) {
        isGrounded = 1;
    }
    if (isGrounded != 0) {
        if (previousFallSpeed != 0 && currentLeader->obj3D_.unknown_4_ == object->unknown_4_) {
            EnablePlayerControl_020397c0(currentLeader);
        }
        object->fallSpeed_ac_ = 0;
    } else if (previousFallSpeed == 0) {
        SetMotion_02033b88((Struct_02010604*)object, 0);
        if (currentLeader->obj3D_.unknown_4_ == object->unknown_4_) {
            DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
            if (!currentLeader->obj3D_.GetFlag(0x1000)) {
                StopGesture_020531f0(currentLeader);
            }
        }
    }

    GameResources* gameResourcesForPrompt = GetGameResources();
    unsigned char* zoneForPrompt = (unsigned char*)GetZone3D_02012fe4();
    Vector3i endPosition = object->position_;
    Struct_ov017_0219344c* prompt = (Struct_ov017_0219344c*)gameResourcesForPrompt->unknown_36b4_;
    if (prompt != NULL && !(startPosition.x == endPosition.x && startPosition.y == endPosition.y && startPosition.z == endPosition.z)) {
        if (prompt->kind_0_ == 2) {
            unsigned char* chest = GetChest_020177a8(zoneForPrompt, prompt->targetIndex_2_);
            if (chest != NULL) {
                func_ov017_0218daa8(gameResourcesForPrompt, (Struct_ov009_0218aa28*)chest, 0xccc, 0, 0);
            }
        } else if (chestWallHitCount == 0 && recheckChestWallHitCount == 0 && prompt->kind_0_ == 5) {
            unsigned char* potOrBarrel = GetPotOrBarrel_0201777c((Zone3D_02017098*)zoneForPrompt, prompt->targetIndex_2_);
            if (potOrBarrel != NULL) {
                func_ov017_0218daa8(gameResourcesForPrompt, (Struct_ov009_0218aa28*)(potOrBarrel + 0x24), 0xc51, 0, 0);
            }
        }
    }
    return totalTriangleCount;
}
