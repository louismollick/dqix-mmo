#include <globaldefs.h>
#include "GameState/GameState.h"
extern "C" int GetDampedEnemySizeScale_ov000_0216352c(int,float,float);
extern "C" void GetCameraOrbit_0202e7d4(unsigned char*,int*,int*,int*);
int fix32abs(int);
int Vector3fixSquaredDistance(const Vector3i*,const Vector3i*);
extern "C" void SetBattleCameraAnchor_ov000_0216d530(void*,int);
extern "C" void SetCameraTarget_0202e5c8(unsigned char*,int,int,int);
extern "C" void* GetBattleScene_ov000_02160130();
extern "C" { void ResetBattleCamera_ov000_0216d370(void*,int,int,int); void SetCameraOrbit_0202e5d8(void*,int,int,int); void PlaceAllCombatantsOnCells_ov000_02167f10(void*); }
struct Struct_ov000_0216df00 { char unknown_0_[0x10]; Vector3i unknown_10_; char unknown_1c_[0x5c-0x1c]; int fieldOfViewSine_5c_,fieldOfViewCosine_60_; char unknown_64_[0x220-0x64]; unsigned char shotMode_220_; char unknown_221_[3]; int anchorObjectIndex_224_; char unknown_228_[0x23c-0x228]; int distancePerUpdate_23c_; };
inline int inline_ov000_021537b8(int arg0) { return arg0>=0 && arg0<=3; }
inline int inline_ov000_0216df00(int arg0) { return arg0>=0xc0 && arg0<=0xc7; }
inline int inline_ov000_0216df00_2(int arg0,float arg1) { return arg0-(int)(4096.0f*arg1); }
inline int inline_ov000_0216df00_3(int arg0,int arg1) { return (int)(((long long)arg0*arg1+0x800)>>12); }
// USA: AimBattleCameraAtCombatant_ov000_0216df00
extern "C" ARM void AimBattleCameraAtCombatant_ov000_0216df00(Struct_ov000_0216df00* camera,int combatantIndex,int isReframeForced,float partyTargetDrop,float partyDistanceScale) {
    GameObject* combatant=GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
    if(!combatant) return;
    int isAlreadyAimed=0;
    if(camera->anchorObjectIndex_224_==combatantIndex && camera->shotMode_220_==1 && isReframeForced==0) isAlreadyAimed=1;
    int isPartyMember=0;
    if(inline_ov000_021537b8(combatantIndex)) isPartyMember=1;
    int height=combatant->obj3D_.GetHeight();
    int targetHeight=height/2;
    if(targetHeight<0x1000) targetHeight=0x1000;
    int minDistance=(targetHeight+0x800)*camera->fieldOfViewCosine_60_/camera->fieldOfViewSine_5c_;
    int distance=inline_ov000_0216df00_3(height,0x1ccc)+0x4000;
    if(isPartyMember) distance=inline_ov000_0216df00_3(height,(int)(4096.0f*partyDistanceScale))+0x4000;
    if(inline_ov000_0216df00(combatantIndex)) distance+=inline_ov000_0216df00_3(GetDampedEnemySizeScale_ov000_0216352c(combatantIndex,1.5f,0.5f),0x1000);
    if(distance<minDistance) distance=minDistance;
    if(isAlreadyAimed) {
        int currentYaw=0,currentHeight=0,currentDistance=0;
        GetCameraOrbit_0202e7d4((unsigned char*)camera,&currentYaw,&currentHeight,&currentDistance);
        if(currentYaw==0) {
            int distanceTolerance=inline_ov000_0216df00_3(distance,0x400);
            if(fix32abs(currentDistance-distance)<distanceTolerance) {
                Vector3i currentTarget(camera->unknown_10_), wantedTarget;
                wantedTarget.z=0; wantedTarget.x=0; wantedTarget.y=targetHeight;
                if(Vector3fixSquaredDistance(&currentTarget,&wantedTarget)<0x1000) return;
            }
        }
    }
    ResetBattleCamera_ov000_0216d370(camera,1,1,1);
    camera->shotMode_220_=1;
    SetBattleCameraAnchor_ov000_0216d530(camera,combatantIndex);
    if(isPartyMember) { int loweredTargetHeight=inline_ov000_0216df00_2(targetHeight,partyTargetDrop); SetCameraTarget_0202e5c8((unsigned char*)camera,0,loweredTargetHeight,0); }
    else SetCameraTarget_0202e5c8((unsigned char*)camera,0,targetHeight,0);
    int orbitHeight=targetHeight-0x1800;
    if(orbitHeight<0) orbitHeight=0;
    SetCameraOrbit_0202e5d8(camera,0,orbitHeight,distance);
    camera->distancePerUpdate_23c_=-20;
    Vector3i position(combatant->obj3D_.position_);
    int groundPosition[2]={position.x,position.z};
    int isPositionClamped=0;
    int* coordinate=groundPosition;
    for(int i=0;i<2;i++,coordinate++) {
        if(*coordinate>0x6000) { *coordinate=0x6000; isPositionClamped=1; }
        else if(*coordinate<-0x6000) { *coordinate=-0x6000; isPositionClamped=1; }
    }
    position.x=groundPosition[0]; position.z=groundPosition[1];
    if(isPositionClamped) {
        position.y=0xcc;
        PlaceAllCombatantsOnCells_ov000_02167f10(GetBattleScene_ov000_02160130());
        combatant->obj3D_.position_=position;
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
