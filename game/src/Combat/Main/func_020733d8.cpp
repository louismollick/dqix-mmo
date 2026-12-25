#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"
#include "Graphics/Vector.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define data_020e88a8 data_020e89bc
struct Struct_020733d8_2;
enum { Enum_020733d8_24 = 0x14, Enum_020733d8_96 = 0x5c };
#else
enum { Enum_020733d8_24 = 0x18, Enum_020733d8_96 = 0x60 };
#endif

extern "C" void* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int FindFreeFieldMonsterObjectIndex_ov017_021a20c0(int unused, int slotIndex, int objectCount);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void* func_0202ae18(void);
extern "C" void VectorizedInvertedMemcpy(const void* arg0, void* arg1, unsigned int arg2);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct LocalWireless_0202b2f0;
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int GetPartyLeaderObjectIndex_02039888(void* object);

extern "C" void func_02034104(void* arg0, GameObject* arg1);

struct Struct_02028430_2 { unsigned char unknown_0_; unsigned char unknown_1_[0xF]; };
struct Struct_02028430 { unsigned char unknown_0_[2]; unsigned char nodeCount_2_; unsigned char unknown_3_; struct Struct_02028430_2* pNodes_4_; };
extern "C" struct Struct_02028430_2* GetNodeGraphNodeByIndex_02028430(struct Struct_02028430* graph, int nodeIndex);

struct NodeGraphNode_020283c0 { unsigned char id_0_; unsigned char unknown_1_[0xF]; };
struct NodeGraph_0201a300_11 { unsigned char unknown_0_[2]; unsigned char nodeCount_2_; unsigned char unknown_3_; struct NodeGraphNode_020283c0* pNodes_4_; };
extern "C" struct NodeGraphNode_020283c0* FindNodeGraphNode_020283c0(struct NodeGraph_0201a300_11* graph, int nodeId);

struct NodeGraph_02028460_2 { unsigned char unknown_0_[2]; unsigned char nodeCount_2_; unsigned char unknown_3_[1]; void* pNodes_4_; };
extern "C" int FindNearestNodeGraphNodeIndex_02028460(struct NodeGraph_02028460_2* graph, Vector3i* position);

struct Struct_020733d8 { Vector3i maxCorner_0_; Vector3i minCorner_c_; };
extern "C" int IsPointInBoundingBox_02031118(Vector3i* point, struct Struct_020733d8* box);
extern "C" int GetDistanceToSegment_02031468(Vector3i* segmentStart, Vector3i* segmentEnd, Vector3i* point, Vector3i* nearestPoint);

extern "C" void func_02073d50(struct Struct_020733d8_2* arg0, int arg1, int arg2, int arg3);
extern "C" int func_02073d58(int arg0, void* arg1, int arg2);
extern "C" int func_02073dfc(unsigned char* arg0, Vector3i* arg1);
extern "C" void* PickFieldEncounterGroup_02073ec4(int areaMask, void* groups);
extern "C" int func_02073fdc(void* arg0);
extern "C" int SpawnFieldMonster_ov017_021a2128(void* gameResources, int zoneId, int monsterId, int encounterGroupId, Vector3i* spawnPosition, int angle, int nodeId, int monsterFlags);

extern "C" int rand(void);

struct Struct_020e88a8 { int objectIndices_0_[4]; };
extern struct Struct_020e88a8 data_020e88a8;

struct Struct_020733d8_3 { int coordinates_0_[3]; };

struct Struct_020733d8_4 {
    unsigned short slotIndex_0_0_ : 2;
    unsigned short unknown_0_2_ : 14;
};

struct Struct_020733d8_5 {
    unsigned char unknown_0_0_ : 6;
    unsigned char hasNodeIndex_0_6_ : 1;
    unsigned char unknown_0_7_ : 1;
};

struct Struct_020733d8_6 {
    unsigned int unknown_0_0_ : 21;
    unsigned int spawnRate_2_5_ : 4;
    unsigned int unknown_3_1_ : 7;
};

struct Struct_020733d8_7 {
    unsigned char id_0_;
    unsigned char areaMask_1_;
    unsigned char linkCount_2_;
    unsigned char flags_3_;
    short positionX_4_;
    short positionY_6_;
    short positionZ_8_;
    unsigned char unknown_a_[2];
    struct Struct_020733d8_7** pLinks_c_;
};

static inline int inline_020733d8(unsigned char* arg0) {
    return ((struct NodeGraph_0201a300_11*)(arg0 + Enum_020733d8_24))->nodeCount_2_;
}

#define SELF_MODE(self) (((struct Struct_020733d8_4*)((self) + 2))->slotIndex_0_0_)
#define SET_VEC3(v, x, y, z) func_02073d50((struct Struct_020733d8_2*)(v), x, y, z)

// USA: UpdateFieldMonsterSpawn_020733d8
extern "C" ARM void UpdateFieldMonsterSpawn_020733d8(unsigned char* activeZone, int unused) {
    if (activeZone == 0 || activeZone[0xc] == 0) {
        return;
    }

    void* flagManager = func_0205ec34();
    if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x79a) != 0 &&
        *(unsigned short*)activeZone >= 0x190 && *(unsigned short*)activeZone <= 0x199) {
        return;
    }

    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    unsigned short zoneId = *(unsigned short*)activeZone;
    int spawnTimer = *(int*)(activeZone + 8) + gameState->GetTrueDeltaTime();
    *(int*)(activeZone + 8) = spawnTimer;
    if (spawnTimer < 0x3e8) {
        return;
    }

    if (FindFreeFieldMonsterObjectIndex_ov017_021a20c0((int)gameResources, SELF_MODE(activeZone), 0xc) < 0) {
        return;
    }

    Vector3i spawnPosition;
    void* encounterGroup = 0;
    __clear(&spawnPosition, sizeof(spawnPosition));

    struct Struct_020e88a8 triedTargets = data_020e88a8;
    int triedTargetCount;
    int targetObjectIndex = -1;
    int spawnNodeId = -1;
    triedTargetCount = 0;
    int i;
    struct Struct_020733d8_7* spawnNode;
    int spawnRate;
    int delaySeconds;
    int monsterId;
    GameObject* partyMemberBase;
    int rotationY;
    struct Struct_020733d8_3 partyMemberPosition;
    Vector3i directionToPartyMember;
    struct Struct_020733d8_3 fetchedPartyMemberPosition;

    for (i = 0; i < 4; i++) {
#if !defined(jpn)
        encounterGroup = 0;
#endif

        do {
            struct Struct_020733d8_3 fetchedLeaderPosition;
            int eligibleIndex;
            int bestObjectIndex;
            int fewestMonsters;
            int nearbyMonsterCount;
            int leaderIndex;
            int eligibleCount;
            int eligibleMonsterCounts[4];
            int eligibleObjectIndices[4];
            GameObject* monster;
            int monsterSlot;
            struct Struct_020733d8 nearbyBox;
            struct Struct_020733d8_3 leaderPosition;
            GameObject* leader;
            int candidateIndex;
            int nearbyMonsterCounts[4];
            int k;
            int isTried;
            int leaderObjectIndex;
            GameObject* partyMember;
            int j;
            GameObject* currentLeader;
            int leaderObjectIndices[4];
            int leaderCount;
            int triedObjectIndices[4];
            int* localWireless;
            GameState* gameState;

            gameState = GameState::GetInstance();
            localWireless = (int*)func_0202ae18();
            VectorizedInvertedMemcpy(triedTargets.objectIndices_0_, triedObjectIndices, 0x10);

            leaderCount = 0;
            if (IsLocalWirelessOn_0202b7d8(localWireless) == 0) {
                currentLeader = gameState->GetUnknownGameObject();
                if (currentLeader != 0 && triedObjectIndices[0] == -1) {
                    leaderObjectIndices[0] = currentLeader->obj3D_.unknown_4_;
                    leaderCount = 1;
                }
            } else {
                for (j = 0; j < 4; j++) {
                    if (!IsLocalWirelessPlayerJoined_0202c1c0((struct LocalWireless_0202b2f0*)localWireless, j)) {
                        continue;
                    }
                    partyMember = gameState->GetPartyMemberByIndex(j);
                    if (partyMember == 0) {
                        continue;
                    }
                    if (*(unsigned short*)activeZone != partyMember->obj3D_.GetField06()) {
                        continue;
                    }

                    if (GetPartyLeaderObjectIndex_02039888(partyMember) < 0) {
                        leaderObjectIndex = j;
                    } else {
                        leaderObjectIndex = GetPartyLeaderObjectIndex_02039888(partyMember);
                    }

                    isTried = 0;
                    for (k = 0; k < 4; k++) {
                        if (leaderObjectIndex == triedObjectIndices[k]) {
                            isTried = 1;
                            break;
                        }
                    }
                    if (isTried) {
                        continue;
                    }
                    if (leaderObjectIndex != -1) {
                        leaderObjectIndices[leaderCount++] = leaderObjectIndex;
                    }
                }
            }

            if (leaderCount == 0) {
                targetObjectIndex = -1;
                break;
            }

            for (candidateIndex = 0; candidateIndex < leaderCount; candidateIndex++) {
                nearbyMonsterCounts[candidateIndex] = 0;
                leader = gameState->GetMaybeWanderingMonsterByIndex(leaderObjectIndices[candidateIndex]);
                func_02034104(&fetchedLeaderPosition, leader);
                leaderPosition = fetchedLeaderPosition;

                nearbyBox.maxCorner_0_.x = leaderPosition.coordinates_0_[0] + 0xf000;
                nearbyBox.maxCorner_0_.y = leaderPosition.coordinates_0_[1] + 0x1800;
                nearbyBox.maxCorner_0_.z = leaderPosition.coordinates_0_[2] + 0xf000;
                SET_VEC3(&nearbyBox.minCorner_c_, leaderPosition.coordinates_0_[0] - 0xf000, leaderPosition.coordinates_0_[1] - 0x800, leaderPosition.coordinates_0_[2] - 0xf000);

                for (monsterSlot = 0; monsterSlot < 0xc; monsterSlot++) {
                    monster = gameState->GetGameObjectByIndex(monsterSlot + (SELF_MODE(activeZone) * 0xc + 0x70));
                    if (monster == 0) {
                        continue;
                    }
                    if (!monster->obj3D_.IsVisible()) {
                        continue;
                    }
                    if (IsPointInBoundingBox_02031118(&monster->obj3D_.position_, &nearbyBox)) {
                        nearbyMonsterCounts[candidateIndex]++;
                    }
                }
            }

            eligibleCount = 0;
            for (leaderIndex = 0; leaderIndex < leaderCount; leaderIndex++) {
                nearbyMonsterCount = nearbyMonsterCounts[leaderIndex];
                if (nearbyMonsterCount < 3) {
                    eligibleObjectIndices[eligibleCount] = leaderObjectIndices[leaderIndex];
                    eligibleMonsterCounts[eligibleCount] = nearbyMonsterCount;
                    eligibleCount++;
                }
            }

            if (eligibleCount == 0) {
                targetObjectIndex = -1;
                break;
            }

            fewestMonsters = 0xc;
            bestObjectIndex = -1;
            for (eligibleIndex = 0; eligibleIndex < eligibleCount; eligibleIndex++) {
                if (eligibleMonsterCounts[eligibleIndex] < fewestMonsters) {
                    bestObjectIndex = eligibleObjectIndices[eligibleIndex];
                    fewestMonsters = eligibleMonsterCounts[eligibleIndex];
                }
            }
            targetObjectIndex = bestObjectIndex;
        } while (0);

        if (targetObjectIndex < 0) {
            return;
        }
        triedTargets.objectIndices_0_[triedTargetCount++] = targetObjectIndex;

        do {
            struct Struct_020733d8_3 fetchedPartyMemberPosition;
            Vector3i lookupPosition;
            int offsetLength;
            Vector3i offset;
            int maxOffset;
            int segmentDistance;
            Vector3i nearestPoint;
            Vector3i nextNodePosition;
            struct Struct_020733d8_7* nextNode;
            int alignment;
            Vector3i directionToCandidate;
            Vector3i candidatePosition;
            int bestAlignment;
            int candidateNodeIndex;
            struct Struct_020733d8_7* candidateNode;
            int listedIndex;
            int isUnlisted;
            unsigned char currentNodeId;
            Vector3i currentNodePosition;
            int j;
            struct Struct_020733d8_7* candidateNodes[16];
            int nextNodeId;
            int candidateCount;
            Vector3i facingDirection;
            struct Struct_020733d8_3 partyMemberPosition;
            int nearestNodeIndex;
            struct Struct_020733d8_7* currentNode;
            GameObject* partyMemberBase;

            partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), targetObjectIndex);
            if (partyMemberBase == 0) {
                spawnNodeId = -1;
                break;
            }
            if (!((struct Struct_020733d8_5*)((char*)partyMemberBase + 0xc2))->hasNodeIndex_0_6_) {
                spawnNodeId = -1;
                break;
            }

            currentNode = (struct Struct_020733d8_7*)GetNodeGraphNodeByIndex_02028430(
                (struct Struct_02028430*)(activeZone + Enum_020733d8_24), *(unsigned short*)((char*)partyMemberBase + 0xb8));
            if (currentNode == 0) {
                func_02034104(&lookupPosition, partyMemberBase);
                nearestNodeIndex = FindNearestNodeGraphNodeIndex_02028460((struct NodeGraph_02028460_2*)(activeZone + Enum_020733d8_24), &lookupPosition);
                if (nearestNodeIndex < 0) {
                    spawnNodeId = -1;
                    break;
                }
                currentNode = (struct Struct_020733d8_7*)GetNodeGraphNodeByIndex_02028430((struct Struct_02028430*)(activeZone + Enum_020733d8_24), nearestNodeIndex);
                if (currentNode == 0) {
                    spawnNodeId = -1;
                    break;
                }
                *(unsigned short*)((char*)partyMemberBase + 0xb8) = nearestNodeIndex;
            }
            if (currentNode == 0 || currentNode->linkCount_2_ == 0) {
                spawnNodeId = -1;
                break;
            }

            func_02034104(&fetchedPartyMemberPosition, partyMemberBase);
            partyMemberPosition = fetchedPartyMemberPosition;
            __clear(&facingDirection, sizeof(facingDirection));
            facingDirection.x = fix32sin(partyMemberBase->obj3D_.rotation_.y);
            facingDirection.z = fix32cos(partyMemberBase->obj3D_.rotation_.y);

            nextNodeId = -1;
            candidateCount = 0;
            for (j = 0; j < currentNode->linkCount_2_; j++) {
                if (func_02073d58(currentNode->pLinks_c_[j]->id_0_, activeZone, nextNodeId) != 0) {
                    continue;
                }
                candidateNodes[candidateCount++] = currentNode->pLinks_c_[j];
            }

            currentNodePosition.x = currentNode->positionX_4_ << 12;
            currentNodePosition.y = currentNode->positionY_6_ << 12;
            currentNodePosition.z = currentNode->positionZ_8_ << 12;
            if (Vector3fix_Distance(&currentNodePosition, (Vector3fix*)&partyMemberPosition) > 0x5000) {
                currentNodeId = currentNode->id_0_;
                isUnlisted = 1;
                for (listedIndex = 0; listedIndex < candidateCount; listedIndex++) {
                    if (currentNodeId == candidateNodes[listedIndex]->id_0_) {
                        isUnlisted = 0;
                        break;
                    }
                }
                if (isUnlisted) {
                    if (func_02073d58(currentNodeId, activeZone, -1) == 0) {
                        candidateNodes[candidateCount++] = currentNode;
                    }
                }
            }

            bestAlignment = 0;
            for (candidateNodeIndex = 0; candidateNodeIndex < candidateCount; candidateNodeIndex++) {
                candidateNode = candidateNodes[candidateNodeIndex];
                SET_VEC3(&candidatePosition, candidateNode->positionX_4_ << 12, candidateNode->positionY_6_ << 12, candidateNode->positionZ_8_ << 12);
                Vector3fix_Subtract(&candidatePosition, (Vector3fix*)&partyMemberPosition, &directionToCandidate);
                facingDirection.y = 0;
                Vector3fix_Normalize(&directionToCandidate, &directionToCandidate);
                alignment = Vector3fix_InnerProduct(&facingDirection, &directionToCandidate);
                if (alignment <= 0) {
                    continue;
                }
                if (bestAlignment < alignment) {
                    bestAlignment = alignment;
                    nextNodeId = candidateNode->id_0_;
                }
            }

            if (nextNodeId < 0) {
                if (candidateCount == 0) {
                    spawnNodeId = -1;
                    break;
                }
                nextNodeId = candidateNodes[rand() % candidateCount]->id_0_;
            }

            nextNode = (struct Struct_020733d8_7*)FindNodeGraphNode_020283c0((struct NodeGraph_0201a300_11*)(activeZone + Enum_020733d8_24), nextNodeId);
            if (nextNode == 0) {
                spawnNodeId = -1;
                break;
            }

            nextNodePosition.x = nextNode->positionX_4_ << 12;
            nextNodePosition.y = nextNode->positionY_6_ << 12;
            nextNodePosition.z = nextNode->positionZ_8_ << 12;
            spawnPosition = nextNodePosition;

            if (currentNode != nextNode && Vector3fix_Distance(&nextNodePosition, (Vector3fix*)&partyMemberPosition) > 0xa000) {
                segmentDistance = GetDistanceToSegment_02031468(&nextNodePosition, &currentNodePosition, (Vector3fix*)&partyMemberPosition, &nearestPoint);
                if (segmentDistance > 0) {
                    if (segmentDistance < 0xa000) {
                        maxOffset = FIX32_MULTIPLY(fix32_Sqrt(0x1000 - fix32_Divide(FIX32_MULTIPLY(segmentDistance, segmentDistance), 0x64000)), 0xa000);
                        if (maxOffset > 0x5000) {
                            Vector3fix_Subtract(&nextNodePosition, &nearestPoint, &offset);
                            offsetLength = Vector3fix_Length(&offset);
                            Vector3fix_Normalize(&offset, &offset);
                            if (offsetLength < maxOffset) {
                                Vector3fixMultiplyScalar(&offset, offsetLength, &offset);
                            } else {
                                Vector3fixMultiplyScalar(&offset, maxOffset, &offset);
                            }
                            Vector3fix_Add(&nearestPoint, &offset, &spawnPosition);
                        }
                    } else {
                        spawnNodeId = -1;
                        break;
                    }
                }
            }

            if (func_02073dfc(activeZone, &spawnPosition) != 0 && inline_020733d8(activeZone) > 4) {
                spawnNodeId = -1;
                break;
            }
            spawnNodeId = nextNodeId;
        } while (0);

        if (spawnNodeId < 0) {
            continue;
        }
        if (func_02073dfc(activeZone, &spawnPosition) != 0) {
            continue;
        }

        int isCrowded;
        {
            GameObject* monster;
            int j;
            struct Struct_020733d8 crowdBox;
            GameState* gameState;

            gameState = GameState::GetInstance();
            SET_VEC3(&crowdBox.maxCorner_0_, spawnPosition.x + 0x3000, spawnPosition.y + 0x5000, spawnPosition.z + 0x3000);
            SET_VEC3(&crowdBox.minCorner_c_, spawnPosition.x - 0x3000, spawnPosition.y - 0x5000, spawnPosition.z - 0x3000);
            for (j = 0; j < 0xc; j++) {
                monster = gameState->GetGameObjectByIndex(j + (SELF_MODE(activeZone) * 0xc + 0x70));
                if (monster == 0) {
                    continue;
                }
                if (!monster->obj3D_.IsVisible()) {
                    continue;
                }
                if (IsPointInBoundingBox_02031118(&monster->obj3D_.position_, &crowdBox)) {
                    isCrowded = 1;
                    goto crowdChecked;
                }
            }
            isCrowded = 0;
        }
    crowdChecked:
        if (isCrowded) {
            continue;
        }

        spawnNode = (struct Struct_020733d8_7*)FindNodeGraphNode_020283c0((struct NodeGraph_0201a300_11*)(activeZone + Enum_020733d8_24), spawnNodeId);
        if (spawnNode == 0) {
            continue;
        }
        if (spawnNode != 0 && (spawnNode->flags_3_ & 2)) {
            continue;
        }
        encounterGroup = PickFieldEncounterGroup_02073ec4(spawnNode->areaMask_1_, activeZone + Enum_020733d8_96);
        if (encounterGroup == 0) {
            continue;
        }

        spawnRate = ((struct Struct_020733d8_6*)((char*)encounterGroup + 4))->spawnRate_2_5_;
        delaySeconds = 6 - spawnRate;
        delaySeconds = delaySeconds + 1;
        if (*(int*)(activeZone + 8) >= delaySeconds * 0x3e8) {
            break;
        }
    }

    if (encounterGroup == 0) {
        return;
    }
    monsterId = func_02073fdc(encounterGroup);
    if (monsterId == -1) {
        return;
    }

    partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, targetObjectIndex);
    rotationY = 0;
    if (partyMemberBase != 0) {
        func_02034104(&fetchedPartyMemberPosition, partyMemberBase);
        partyMemberPosition = fetchedPartyMemberPosition;
        Vector3fix_Subtract((Vector3fix*)&partyMemberPosition, &spawnPosition, &directionToPartyMember);
        Vector3fix_Normalize(&directionToPartyMember, &directionToPartyMember);
        rotationY = fix32_Atan2(directionToPartyMember.x, directionToPartyMember.z);
    }

    if (SpawnFieldMonster_ov017_021a2128(gameResources, zoneId, monsterId, *(unsigned short*)encounterGroup, &spawnPosition, rotationY,
                            (unsigned short)spawnNodeId, 0) != 0) {
        *(int*)(activeZone + 8) = 0;
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
