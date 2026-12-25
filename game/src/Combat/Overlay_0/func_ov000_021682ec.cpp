#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/GameResources.h"
struct Struct_ov000_021682ec {char unknown_0_[0x49c];unsigned char gender_49c_0_:1,unknown_49c_1_:7;};
struct Struct_ov000_021682ec_2 {char unknown_0_[0x52c];SafeAllocator animationAllocator_52c_,extraAnimationAllocator_540_;};
struct Struct_ov000_021682ec_3 {char unknown_0_[0x13c];int* unknown_13c_;
#if defined(jpn)
char unknown_140_[4];
#else
char unknown1_140_[16];
#endif
Struct_ov000_021682ec* pPartyMemberData_150_;Struct_ov000_021682ec_2* pModelMemory_154_;};
inline int inline_ov000_021682ec(Struct_ov000_021682ec_3* arg0,int arg1){return arg0->unknown_13c_?(*arg0->unknown_13c_=arg1):0;}
struct Struct_ov000_021682ec_4 {signed char memberIndex_0_;unsigned char step_1_;short standRunAnimationLoadTaskId_2_,battleAnimationLoadTaskId_4_;};
struct Struct_ov000_021682ec_5 {
#if defined(jpn)
char unknown_0_[0x79c6];
#else
char unknown1_0_[0x77d6];
#endif
Struct_ov000_021682ec_4 loadEntries_77d6_[4];unsigned char loadEntryCount_77ee_;inline int inline_ov000_021682ec_2(){return loadEntryCount_77ee_;}};
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*,int);extern "C" int IsQueueEmpty_02046b08(void**);extern "C" void FormatPartyMemberAnimationName_02072c9c(int,char*);
struct ObjectArchiveLoadInfo_0203d028_11;extern "C" void ClearObjectArchiveLoadInfo_0203dafc(ObjectArchiveLoadInfo_0203d028_11*);struct Struct_02013fb4;extern "C" void ParseBACTData_ov000_0216d1c4(int,Struct_02013fb4*,int,int*);struct Struct_02010604;extern "C" void SetMotion_02033b88(Struct_02010604*,int);
extern "C" {int sprintf(char*,const char*,...);void func_ov000_0216867c(Struct_ov000_021682ec_5*,int);extern const char gCharacterStandRunAnimationFileNameFormat_ov000_02183ad8[],gCharacterAnimationArchivePath_ov000_02183ae0[],gCharacterBattleAnimationFileNameFormat_ov000_02183afb[],gBACTExtension_ov000_02183b03[];}
// USA: UpdatePartyMemberAnimationLoads_ov000_021682ec
extern "C" ARM void UpdatePartyMemberAnimationLoads_ov000_021682ec(Struct_ov000_021682ec_5* battleScene){
 int loadEntryCount=battleScene->loadEntryCount_77ee_;BackgroundLoader* backgroundLoader;GameState* gameState;SafeAllocator* allocator;int i;Struct_ov000_021682ec_4* loadEntry;GameObject* partyMemberBase; if(loadEntryCount==0)return;gameState=GameState::GetInstance();backgroundLoader=BackgroundLoader::GetInstance();void** queue=(void**)GetGameResources()->unknown_ptr_array_36fc[1];
 char filename[64];ObjectArchiveLoadInfo standRunLoadInfo,battleLoadInfo;char animationName[8];void* fileData;unsigned int fileSize;const void* modelBACTData;unsigned int modelBACTSize;int firstBACTEntry;
 for(i=0;i<battleScene->inline_ov000_021682ec_2();i++){
  loadEntry=&battleScene->loadEntries_77d6_[i];
  if(loadEntry->step_1_==0){
   if(!IsQueueEmpty_02046b08(queue))return;partyMemberBase=GetPartyMemberBaseByIndex_0200ff1c(gameState,loadEntry->memberIndex_0_);if(partyMemberBase)partyMemberBase->obj3D_.RemoveAllAnimationPackages();backgroundLoader->AddFence();FormatPartyMemberAnimationName_02072c9c(loadEntry->memberIndex_0_,animationName);sprintf(filename,gCharacterStandRunAnimationFileNameFormat_ov000_02183ad8,animationName);
   if(partyMemberBase&&((Struct_ov000_021682ec_3*)partyMemberBase)->pPartyMemberData_150_->gender_49c_0_==1)filename[0]='w';
   loadEntry->standRunAnimationLoadTaskId_2_=backgroundLoader->QueueLoadFileInGP2(gCharacterAnimationArchivePath_ov000_02183ae0,filename,0);sprintf(filename,gCharacterBattleAnimationFileNameFormat_ov000_02183afb,animationName);loadEntry->battleAnimationLoadTaskId_4_=backgroundLoader->QueueLoadFileInGP2(gCharacterAnimationArchivePath_ov000_02183ae0,filename,0);loadEntry->step_1_++;
  }else if(loadEntry->step_1_==1){
   if(!backgroundLoader->GetTaskStatus(loadEntry->standRunAnimationLoadTaskId_2_))continue;partyMemberBase=GetPartyMemberBaseByIndex_0200ff1c(gameState,loadEntry->memberIndex_0_);
   if(partyMemberBase&&backgroundLoader->GetDetailedTaskStatus(loadEntry->standRunAnimationLoadTaskId_2_)==2){
    backgroundLoader->GetLoadedFileByID(loadEntry->standRunAnimationLoadTaskId_2_,&fileData,&fileSize);Struct_ov000_021682ec_2* modelMemory=((Struct_ov000_021682ec_3*)partyMemberBase)->pModelMemory_154_;
    if(modelMemory&&fileData){allocator=&modelMemory->animationAllocator_52c_;allocator->Reset();ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&standRunLoadInfo);standRunLoadInfo.unk_10=1;standRunLoadInfo.packageID=0;standRunLoadInfo.fileData=fileData;standRunLoadInfo.unk_8=fileSize;standRunLoadInfo.allocator=allocator;partyMemberBase->obj3D_.LoadFromCCHROrCMOTArchive(&standRunLoadInfo,0);}
   }
   backgroundLoader->RemoveTask(loadEntry->standRunAnimationLoadTaskId_2_);loadEntry->standRunAnimationLoadTaskId_2_=0xffff;loadEntry->step_1_++;
  }else if(loadEntry->step_1_==2){
   if(!backgroundLoader->GetTaskStatus(loadEntry->battleAnimationLoadTaskId_4_))continue;partyMemberBase=GetPartyMemberBaseByIndex_0200ff1c(gameState,loadEntry->memberIndex_0_);
   if(partyMemberBase&&backgroundLoader->GetDetailedTaskStatus(loadEntry->battleAnimationLoadTaskId_4_)==2){
    backgroundLoader->GetLoadedFileByID(loadEntry->battleAnimationLoadTaskId_4_,&fileData,&fileSize);Struct_ov000_021682ec_2* modelMemory=((Struct_ov000_021682ec_3*)partyMemberBase)->pModelMemory_154_;
    if(modelMemory&&fileData){allocator=&modelMemory->extraAnimationAllocator_540_;allocator->Reset();ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&battleLoadInfo);battleLoadInfo.unk_10=1;battleLoadInfo.packageID=1;battleLoadInfo.fileData=fileData;battleLoadInfo.unk_8=fileSize;battleLoadInfo.allocator=allocator;partyMemberBase->obj3D_.LoadFromCCHROrCMOTArchive(&battleLoadInfo,0);
     if(FindFilesInNarcBySubstring(fileData,gBACTExtension_ov000_02183b03,&modelBACTData,&modelBACTSize,1)){ParseBACTData_ov000_0216d1c4((int)allocator,(Struct_02013fb4*)modelBACTData,modelBACTSize,&firstBACTEntry);inline_ov000_021682ec((Struct_ov000_021682ec_3*)partyMemberBase,firstBACTEntry);}
     SetMotion_02033b88((Struct_02010604*)partyMemberBase,0);
    }
   }
   backgroundLoader->RemoveTask(loadEntry->battleAnimationLoadTaskId_4_);loadEntry->battleAnimationLoadTaskId_4_=0xffff;func_ov000_0216867c(battleScene,loadEntry->memberIndex_0_);
  }
 }
}
