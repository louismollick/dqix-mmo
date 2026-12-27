#include <globaldefs.h>
#include "Input/Input.h"
struct Struct_ov000_021700dc {char unknown_0_[0x10];signed char unknown_10_[8],unknown_18_;char unknown_19_[0x17];signed char* pAllyTargetIndices_30_;signed char allyTargetCount_34_;char unknown_35_[3];void* unknown_38_;char unknown_3c_[0x10];int memberIndex_4c_;
char unknown1_50_[0x3f1];
unsigned char targetListPanelCount_441_;char unknown_442_[6];};
struct Struct_ov000_021682ec_5 {char unknown_0_[0x6c];signed char unknown_6c_[4];char unknown_70_[4];signed char allyTargetIndices_74_[4],allyTargetCount_78_;char unknown_79_[0x9f];int cursorChange_118_;char unknown_11c_[0x60];int selectedMemberIndex_17c_;char unknown_180_[0x7d8];Struct_ov000_021700dc panels_958_[4];};
struct TextWindowManager_0205d81c;extern "C" unsigned char* FindTextWindow_0205d81c(TextWindowManager_0205d81c*,int);struct Struct_ov000_02171640;extern "C" int CountPanelSpells_ov000_02171698(Struct_ov000_02171640*);struct Struct_ov000_02171968;extern "C" int CountPanelAbilities_ov000_021719c0(Struct_ov000_02171968*);extern "C" int GetMenuCursorItemCount_0205bafc(void*);extern "C" void SetTextWindowPageNumberShown_02050400(unsigned char*,int);extern "C" void func_ov000_0217f78c(void*);
extern "C" {void RestartPartyCommandInput_ov000_0217fa60(void*);void ResetToPartyCommandMenu_ov000_02174c14(void*);void func_ov000_0217f304(void*,int,int,void*);int UpdatePartyMemberPanelMenu_ov000_021700dc(void*);void func_ov000_0217edd4(void*,signed char*,signed char*);void func_ov000_0217ee7c(signed char*,signed char*,signed char,int);void OpenPanelMenu_ov000_02176634(void*,void*,int,int,int);int func_ov000_0217c158(void*);void UpdateBattleMenuWindowText_ov000_02177038(void*,void*,int,int,int);}
extern bool BattlePlanStalled(void*);
// USA: UpdateSelectedMemberPanelMenu_ov000_0217f00c
extern "C" ARM void UpdateSelectedMemberPanelMenu_ov000_0217f00c(Struct_ov000_021682ec_5* battleUI,int panelCount,int enemyTargetCount){
 if (battleUI->selectedMemberIndex_17c_ < 0) {
    if (g_keyManager.TestKeysPressed(0x802) || g_touchInput.pressed_ || BattlePlanStalled(battleUI)) {
        RestartPartyCommandInput_ov000_0217fa60(battleUI);
        ResetToPartyCommandMenu_ov000_02174c14(battleUI);
    }
    return;
 }
 for(int i=0;i<4;i++){
  Struct_ov000_021700dc* panel=&battleUI->panels_958_[battleUI->unknown_6c_[i]];if(battleUI->selectedMemberIndex_17c_!=panel->memberIndex_4c_)continue;
  unsigned char* textWindow;func_ov000_0217f304(battleUI,panelCount,enemyTargetCount,panel);int nextWindowId=UpdatePartyMemberPanelMenu_ov000_021700dc(panel);
  switch(nextWindowId){
  case -3:RestartPartyCommandInput_ov000_0217fa60(battleUI);ResetToPartyCommandMenu_ov000_02174c14(battleUI);break;
  case -2:func_ov000_0217f78c(battleUI);break;
  case 15:case 16:case 17:case 18:{
   int isPageNumberShown=0;func_ov000_0217edd4(battleUI,battleUI->allyTargetIndices_74_,&battleUI->allyTargetCount_78_);signed char allyTargetCount=battleUI->allyTargetCount_78_;panel->pAllyTargetIndices_30_=battleUI->allyTargetIndices_74_;panel->allyTargetCount_34_=allyTargetCount;panel->targetListPanelCount_441_=panelCount;OpenPanelMenu_ov000_02176634(battleUI,panel,nextWindowId,panelCount,enemyTargetCount);
   textWindow=FindTextWindow_0205d81c((TextWindowManager_0205d81c*)panel->unknown_38_,(unsigned char)nextWindowId);
   if(nextWindowId==15){if(CountPanelSpells_ov000_02171698((Struct_ov000_02171640*)panel)>4)isPageNumberShown=1;}
   else if(nextWindowId==16){if(CountPanelAbilities_ov000_021719c0((Struct_ov000_02171968*)panel)>4)isPageNumberShown=1;}
   else if(nextWindowId==17){if(GetMenuCursorItemCount_0205bafc((char*)panel->unknown_38_+0x54)>4)isPageNumberShown=1;}
   if(textWindow)SetTextWindowPageNumberShown_02050400(textWindow,isPageNumberShown);break;
  }
  case 19:{
   func_ov000_0217edd4(battleUI,battleUI->allyTargetIndices_74_,&battleUI->allyTargetCount_78_);func_ov000_0217ee7c(battleUI->allyTargetIndices_74_,&battleUI->allyTargetCount_78_,-1,1);signed char ownPartyMemberCount=battleUI->allyTargetCount_78_;panel->pAllyTargetIndices_30_=battleUI->allyTargetIndices_74_;panel->allyTargetCount_34_=ownPartyMemberCount;panel->targetListPanelCount_441_=panelCount;OpenPanelMenu_ov000_02176634(battleUI,panel,nextWindowId,panelCount,enemyTargetCount);break;}
  case 20:{
   func_ov000_0217edd4(battleUI,battleUI->allyTargetIndices_74_,&battleUI->allyTargetCount_78_);func_ov000_0217ee7c(battleUI->allyTargetIndices_74_,&battleUI->allyTargetCount_78_,(signed char)panel->memberIndex_4c_,2);signed char otherAllyCount=battleUI->allyTargetCount_78_;panel->pAllyTargetIndices_30_=battleUI->allyTargetIndices_74_;panel->allyTargetCount_34_=otherAllyCount;panel->targetListPanelCount_441_=panelCount;OpenPanelMenu_ov000_02176634(battleUI,panel,nextWindowId,panelCount,enemyTargetCount);break;}
  default:OpenPanelMenu_ov000_02176634(battleUI,panel,nextWindowId,panelCount,enemyTargetCount);break;
  }
  if(func_ov000_0217c158(panel))battleUI->cursorChange_118_=1;
  UpdateBattleMenuWindowText_ov000_02177038(battleUI,panel,panel->unknown_10_[panel->unknown_18_],panelCount,enemyTargetCount);break;
 }
}
