#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
struct Struct_02040774_2; struct Struct_02033834; struct Struct_02010604; struct LocalWireless_0202c1a4;
struct ActiveZone_020fdd44 { unsigned short zoneId_0_; unsigned short unknown_2_0_:2,unknown_2_2_:14; };
struct Struct_ov017_021c48f0_3 { int unknown_0_,unknown_4_,unknown_8_; };
union Struct_ov017_021c48f0_4 { Struct_ov017_021c48f0_3 components_0_; Vector3i vector_0_; };
struct Struct_ov017_021c48f0_5 { unsigned char unknown_0_,unknown_1_[3]; unsigned short zoneId_4_; unsigned char mapType_6_,isKeptHidden_7_; unsigned short bossMonsterId_8_; short positionX_a_,positionY_c_,positionZ_e_,facing_10_; };
struct Struct_ov017_021c48f0_6 { Object3D unknown_0_; char unknown_ac_[2]; short targetFacing_ae_; char unknown_b0_[0xd4-0xb0]; Vector3i moveTarget_d4_; unsigned char stateFlags_e0_; char unknown_e1_[0x130-0xe1]; unsigned int state_130_; char unknown_134_[0x158-0x134]; Vector3i targetPosition_158_; unsigned short targetNodeId_164_,targetObjectIndex_166_; };
struct Struct_ov017_021c48f0_7 { char unknown_0_[0x130]; unsigned int* pStatus_130_; };
#if defined(jpn)
struct Struct_ov017_021c48f0_8 { char unknown_0_[3]; unsigned char isRunning_3_; char unknown_4_[0xfd-4]; unsigned char isMainScreenFaded_101_; };
#else
struct Struct_ov017_021c48f0_8 { char unknown_0_[3]; unsigned char isRunning_3_; char unknown_4_[0x101-4]; unsigned char isMainScreenFaded_101_; };
#endif
struct Struct_ov017_021c48f0 { char unknown_0_[0xf7d]; unsigned char npcCompanionKind_f7d_; };
#if defined(jpn)
struct Struct_ov017_021c48f0_2 { char unknown_0_[0x34c0]; unsigned char* pSubScreenDisplay_36d0_; char unknown_34c4_[0x3524-0x34c4]; Struct_ov017_021c48f0_8* pEventTask_3734_; };
#else
struct Struct_ov017_021c48f0_2 { char unknown_0_[0x36d0]; unsigned char* pSubScreenDisplay_36d0_; char unknown_36d4_[0x3734-0x36d4]; Struct_ov017_021c48f0_8* pEventTask_3734_; };
#endif
extern "C" int GetPartyLeaderObjectIndex_02039888(void*); extern "C" void ClearFadeInOnMove_02039d58(unsigned char*);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*,int); extern "C" int GetLeaderObjectIndex_020546a8(void*);
extern "C" unsigned short* GetZone3D_02012fe4(); extern "C" void ResetFollowTrail_02039d24(unsigned char*);
extern "C" void SetObject3DPosition_020407b4(Struct_02040774_2*,int,int,int); extern "C" void SetFacingInstantly_02033874(Struct_02033834*,int); extern "C" void SetMotion_02033b88(Struct_02010604*,int);
extern "C" void UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(void*,void*); extern "C" void InvalidatePartyMapIcon_02026bc8(unsigned char*,int);
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" void ActivateZoneForMember_ov017_0219dc90(GameResources*,int,int,int,int);
extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4(); extern "C" ActiveZone_020fdd44* FindActiveZone_02028bd0(ActiveZone_020fdd44*,int);
extern "C" void func_ov017_021c8f3c(int,int); extern "C" void __clear(void*,int);
extern "C" void SendFieldMonsterState_ov017_021c95ec(int,int,int,int,int,Struct_ov017_021c48f0_3,int,int,int);
extern "C" void func_ov017_021c9168(int,int,int,int,Struct_ov017_021c48f0_3,Struct_ov017_021c48f0_3,int);
extern "C" void SendFieldMonsterMoveState_ov017_021c927c(int,int,int,Struct_ov017_021c48f0_3,int,int,int);
extern "C" int IsNotLocalWirelessGuest_0202c508(void*); extern "C" void SendNPCCompanion_ov017_021ce400(int,int);
extern "C" int TestPartyMemberFlags_02039790(void*,int); extern "C" void func_ov017_021bd4d0(void*,int,int,int); extern "C" void SendPartyPositions_ov017_021c3e18(unsigned char);

// USA: HandleZoneArrivalPacket_ov017_021c48f0
extern "C" ARM void HandleZoneArrivalPacket_ov017_021c48f0(int protagonistObjectIndex,Struct_ov017_021c48f0_5* packet,GameState* gameState,GameResources* gameResources,LocalWireless_0202c1a4* wireless) {
    int leaderObjectIndex;
    ActiveZone_020fdd44* activeZone;
    Struct_ov017_021c48f0_8* eventTask;
    eventTask=((Struct_ov017_021c48f0_2*)gameResources)->pEventTask_3734_;
    int zoneId=packet->zoneId_4_;
    Vector3i arrivalPosition;
    arrivalPosition.x=packet->positionX_a_<<5; arrivalPosition.y=packet->positionY_c_<<5; arrivalPosition.z=packet->positionZ_e_<<5;
    if(zoneId==10000) zoneId=0x170c; else if(zoneId==10100) zoneId=0x1901;
    int memberCount=0; leaderObjectIndex=0;
    GameObject* members[4]; members[memberCount++]=gameState->GetPartyMemberByIndex(protagonistObjectIndex);
    if(members[0]!=NULL) {
        GameObject* protagonist=members[0];
        if(*((Struct_ov017_021c48f0_7*)protagonist)->pStatus_130_&1) { leaderObjectIndex=GetPartyLeaderObjectIndex_02039888(protagonist); GameObject* partyLeader=gameState->GetPartyMemberByIndex(leaderObjectIndex); if(partyLeader!=NULL) ClearFadeInOnMove_02039d58((unsigned char*)partyLeader); }
        else { ClearFadeInOnMove_02039d58((unsigned char*)protagonist); leaderObjectIndex=protagonistObjectIndex; }
        for(int i=0;i<4;i++) { GameObject* companion=GetCompanionByIndex_0200ff58(gameState,i); if(companion!=NULL && protagonistObjectIndex==GetLeaderObjectIndex_020546a8(companion)) members[memberCount++]=companion; }
        int isPlacementAllowed=(eventTask->isRunning_3_==0 || eventTask->isMainScreenFaded_101_==0)?1:0;
        for(int i=0;i<memberCount;i++) {
            GameObject* member=members[i];
            if(member==NULL) continue;
            if(!member->obj3D_.IsVisible() && isPlacementAllowed) {
                if(packet->isKeptHidden_7_==0 || zoneId!=*GetZone3D_02012fe4()) member->obj3D_.MakeVisible();
                ResetFollowTrail_02039d24((unsigned char*)member);
                if(packet->zoneId_4_==10000 && GetPartyLeaderObjectIndex_02039888(member)!=-1) SetObject3DPosition_020407b4((Struct_02040774_2*)member,0xff000,0,0xff000);
                else member->obj3D_.position_=arrivalPosition;
                SetFacingInstantly_02033874((Struct_02033834*)member,packet->facing_10_);
                if(i!=0) SetMotion_02033b88((Struct_02010604*)member,0);
                ((Struct_ov017_021c48f0_6*)members[i])->moveTarget_d4_=arrivalPosition;
                ((Struct_ov017_021c48f0_6*)members[i])->stateFlags_e0_|=0x20;
            }
            if(packet->zoneId_4_==10000 && leaderObjectIndex==member->obj3D_.unknown_4_ && isPlacementAllowed) {
                SetObject3DPosition_020407b4((Struct_02040774_2*)members[i],0x5f0a,0x3614,0x570);
                SetFacingInstantly_02033874((Struct_02033834*)members[i],0x4b66);
            }
            member->obj3D_.EnableFlag(0x4000000);
            if(eventTask->isRunning_3_==0) UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(member,0);
            InvalidatePartyMapIcon_02026bc8(((Struct_ov017_021c48f0_2*)gameResources)->pSubScreenDisplay_36d0_,member->obj3D_.unknown_4_);
        }
    }
    if(GetOwnProtagonistObjectIndex_0202c1a4(wireless)==0) {
        ActivateZoneForMember_ov017_0219dc90(gameResources,protagonistObjectIndex,packet->zoneId_4_,packet->mapType_6_,packet->bossMonsterId_8_);
        activeZone=FindActiveZone_02028bd0(GetActiveZones_02027ca4(),zoneId);
        if(activeZone!=NULL) {
            int targetFacing;
            Struct_ov017_021c48f0_4 monsterPosition,monsterRotation,targetPosition;
            Struct_ov017_021c48f0_3 emptyPosition,emptyTargetPosition,emptyArrivalPosition;
            for(int i=0;i<12;i++) {
                int firstMonsterIndex=activeZone->unknown_2_0_*12+0x70;
                GameObject* monster=gameState->GetMaybeFieldMonsterByIndex(i+firstMonsterIndex);
                if(monster==NULL || monster->obj3D_.unknown_2_<0) continue;
                int targetObjectIndex;
                int monsterId=monster->obj3D_.unknown_2_;
                monsterPosition=*(Struct_ov017_021c48f0_4*)&monster->obj3D_.position_;
                monsterRotation=*(Struct_ov017_021c48f0_4*)&monster->obj3D_.rotation_;
                targetObjectIndex=((Struct_ov017_021c48f0_6*)monster)->targetObjectIndex_166_;
                func_ov017_021c8f3c(i+firstMonsterIndex,protagonistObjectIndex);
                switch(((Struct_ov017_021c48f0_6*)monster)->state_130_) {
                case 1: __clear(&emptyPosition,12); SendFieldMonsterState_ov017_021c95ec(zoneId,i,monsterId,1,-1,emptyPosition,0,0,0); break;
                case 2: func_ov017_021c9168(zoneId,i,monsterId,((Struct_ov017_021c48f0_6*)monster)->targetNodeId_164_,monsterPosition.components_0_,monsterRotation.components_0_,protagonistObjectIndex); break;
                case 3: targetPosition.vector_0_=((Struct_ov017_021c48f0_6*)monster)->targetPosition_158_; SendFieldMonsterMoveState_ov017_021c927c(zoneId,i,monsterId,targetPosition.components_0_,targetFacing,3,-1); break;
                case 4: __clear(&emptyTargetPosition,12); SendFieldMonsterState_ov017_021c95ec(zoneId,i,monsterId,4,targetObjectIndex,emptyTargetPosition,0,0,0); break;
                case 5: targetFacing=((Struct_ov017_021c48f0_6*)monster)->targetFacing_ae_; targetPosition.vector_0_=((Struct_ov017_021c48f0_6*)monster)->targetPosition_158_; SendFieldMonsterMoveState_ov017_021c927c(zoneId,i,monsterId,targetPosition.components_0_,targetFacing,5,targetObjectIndex); break;
                case 6: targetFacing=((Struct_ov017_021c48f0_6*)monster)->targetFacing_ae_; targetPosition.vector_0_=((Struct_ov017_021c48f0_6*)monster)->targetPosition_158_; SendFieldMonsterMoveState_ov017_021c927c(zoneId,i,monsterId,targetPosition.components_0_,targetFacing,6,targetObjectIndex); break;
                case 7: targetFacing=((Struct_ov017_021c48f0_6*)monster)->targetFacing_ae_; targetPosition.vector_0_=((Struct_ov017_021c48f0_6*)monster)->targetPosition_158_; SendFieldMonsterMoveState_ov017_021c927c(zoneId,i,monsterId,targetPosition.components_0_,targetFacing,7,targetObjectIndex); break;
                case 9: __clear(&emptyArrivalPosition,12); SendFieldMonsterState_ov017_021c95ec(zoneId,i,monsterId,9,protagonistObjectIndex,emptyArrivalPosition,0,0,0); break;
                }
            }
        }
    }
    Struct_ov017_021c48f0* party=(Struct_ov017_021c48f0*)GetParty_02010828(gameState);
    if(IsNotLocalWirelessGuest_0202c508(wireless) && party->npcCompanionKind_f7d_!=0) SendNPCCompanion_ov017_021ce400(party->npcCompanionKind_f7d_,*GetZone3D_02012fe4());
    if(gameState->GetPartyMemberByIndex(leaderObjectIndex)!=NULL && TestPartyMemberFlags_02039790(gameState->GetPartyMemberByIndex(leaderObjectIndex),0x20)) func_ov017_021bd4d0(eventTask,(unsigned char)leaderObjectIndex,0,1);
    if(zoneId==*GetZone3D_02012fe4()) SendPartyPositions_ov017_021c3e18(0);
}
