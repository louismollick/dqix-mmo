#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "World/Object3D.h"
#include "GameState/GameState.h"
extern "C" void* GetBattleScene_ov000_02160130();
extern "C" float func_02049fec(char*);
struct Combatant_02049f50;
extern "C" void FadeCombatantAlpha_02049f50(Combatant_02049f50*,int,int);
extern "C" { int CollectCombatantIndices_ov000_02153e40(void*,short*,int,int); int func_02049fc0(void*); }
struct Struct_ov000_0215b278 { char unknown_0_[0x20]; unsigned short combatantIndex_20_; char unknown_22_[0xe]; Struct_ov000_0215b278* pNext_30_; };
struct Struct_ov000_0215440c_6 { char unknown_0_[0xe]; short unknown_e_[4]; unsigned char unknown_16_,indexCount_17_; char unknown_18_[8]; Struct_ov000_0215440c_6* pNext_20_; };
struct Struct_ov000_021537b8 { char unknown_0_[0x10]; Struct_ov000_0215b278* pFirstActor_10_; Struct_ov000_0215440c_6* pFirstTarget_14_; };
struct Struct_ov000_0216df00 { char unknown_0_[4]; Vector3i eye_4_; char unknown_10_[0x21c-0x10]; void* pBattle_21c_; unsigned char shotMode_220_,unknown_221_; char unknown_222_[2]; int anchorObjectIndex_224_; char unknown_228_[0x260-0x228]; unsigned char isActorTargetViewActive_260_,unknown_261_,actorIndex_262_,targetIndex_263_; char unknown_264_[0x278-0x264]; unsigned char isCombatantFadeEnabled_278_; char unknown_279_[3]; Struct_ov000_021537b8* pAction_27c_; };
inline int inline_ov000_0216f3d4(int arg0) { return (int)(((long long)arg0*arg0+0x800)>>12); }
// USA: FadeCombatantsNearCamera_ov000_0216f3d4
extern "C" ARM void FadeCombatantsNearCamera_ov000_0216f3d4(Struct_ov000_0216df00* camera) {
    if(!camera->pBattle_21c_ || !camera->isCombatantFadeEnabled_278_) return;
    short combatantIndices[12];
    int combatantCount=CollectCombatantIndices_ov000_02153e40(camera->pBattle_21c_,combatantIndices,12,0);
    GameState* gameState=GameState::GetInstance();
    int fadeDuration=180;
    if(camera->unknown_221_) { fadeDuration=0; camera->unknown_221_=0; }
    short* combatantIndex=combatantIndices;
    for(int i=0;i<combatantCount;i++,combatantIndex++) {
        GameObject* combatant=gameState->GetCombatantByIndex(*combatantIndex);
        if(!combatant || !combatant->obj3D_.IsVisible() || combatant->obj3D_.GetInheritedAlpha()<=0) continue;
        Vector3i cameraEye(camera->eye_4_);
        int halfRadius=combatant->obj3D_.GetRadius()/2;
        int fadeOutDistance=halfRadius+0x2000;
        int fadeInDistance=halfRadius+0x2b33;
        fadeOutDistance=inline_ov000_0216f3d4(fadeOutDistance); fadeInDistance=inline_ov000_0216f3d4(fadeInDistance);
        Vector3i eyePosition(cameraEye),combatantCenter(combatant->obj3D_.position_),eyeToCombatant;
        combatantCenter.y+=combatant->obj3D_.GetHeight()/2;
        Vector3fix_Subtract(&combatantCenter,&eyePosition,&eyeToCombatant);
        int distanceSquared=Vector3fix_InnerProduct(&eyeToCombatant,&eyeToCombatant);
        int isKeptOpaque=camera->anchorObjectIndex_224_==*combatantIndex;
        if(GetBattleScene_ov000_02160130() && (camera->isActorTargetViewActive_260_ || camera->pAction_27c_) && !isKeptOpaque) {
            Struct_ov000_021537b8* action=camera->pAction_27c_;
            if(action) {
                Struct_ov000_0215b278* actionActor=action->pFirstActor_10_;
                while(actionActor) { if(actionActor->combatantIndex_20_==*combatantIndex) { isKeptOpaque=1; break; } actionActor=actionActor->pNext_30_; }
                if(!isKeptOpaque) {
                    Struct_ov000_0215440c_6* actionTarget=action->pFirstTarget_14_;
                    while(actionTarget) {
                        short* targetCombatantIndex=actionTarget->unknown_e_;
                        for(int j=0;j<actionTarget->indexCount_17_;targetCombatantIndex++,j++) { if(*targetCombatantIndex==*combatantIndex) { isKeptOpaque=1; break; } }
                        if(isKeptOpaque) break;
                        actionTarget=actionTarget->pNext_20_;
                    }
                }
            } else if(camera->isActorTargetViewActive_260_) {
                if(camera->actorIndex_262_==*combatantIndex || camera->targetIndex_263_==*combatantIndex) isKeptOpaque=1;
            }
        }
        if(distanceSquared<=fadeOutDistance && !isKeptOpaque) {
            if((!func_02049fc0(combatant) && combatant->obj3D_.GetOwnAlpha()>0) || (func_02049fc0(combatant) && func_02049fec((char*)combatant)>0.0f))
                FadeCombatantAlpha_02049f50((Combatant_02049f50*)combatant,0,fadeDuration);
        } else {
            if(distanceSquared>=fadeInDistance || fadeDuration==0 || isKeptOpaque) {
                if(fadeDuration==0 || (!func_02049fc0(combatant) && combatant->obj3D_.GetOwnAlpha()<31) || (func_02049fc0(combatant) && func_02049fec((char*)combatant)<31.0f))
                    FadeCombatantAlpha_02049f50((Combatant_02049f50*)combatant,31,fadeDuration);
            }
        }
    }
}
