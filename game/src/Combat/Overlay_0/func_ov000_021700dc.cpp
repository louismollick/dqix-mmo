#include <globaldefs.h>

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif
struct Struct_ov000_021700dc {char unknown_0_[0xc];short unknown_c_;char unknown_e_[2];signed char unknown_10_[8],unknown_18_;char unknown_19_[0xb];unsigned char flags_24_;char unknown_25_[0x27];int memberIndex_4c_;
#if defined(jpn)
char unknown_50_[0x424];
#else
char unknown1_50_[0x3e4];
#endif
float highlightPulseAngle_434_;};
struct Struct_ov000_021537b8_5 {char unknown_0_[0x3b];unsigned char unknown_3b_0_:3,isCoupDeGraceReady_3b_3_:1,coupDeGraceTurnsLeft_3b_4_:4;};
struct GameObject {char unknown_0_[0x138];Struct_ov000_021537b8_5* unknown_138_;};
class GameState {public:static GameState* GetInstance();GameObject* GetCombatantByIndex(int);};
struct Struct_ov000_021700dc_2 {
#if defined(jpn)
char unknown_0_[0x3508];
#else
char unknown1_0_[0x3718];
#endif
void* pBattleManager_3718_;};
struct Struct_ov000_021700dc_3 {char unknown_0_[0x17c];int selectedMemberIndex_17c_;};
extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int*);extern "C" int GetResources_0200fb8c(int*);extern "C" void* GetBattleUI_ov000_02160f08(void*);extern "C" void RebuildCursorMarkedWindowText_ov000_02170078(char*);
struct Struct_ov000_02184288_2 {int unknown_0_,listedEnemyCount_4_,unknown_8_;};extern int data_ov000_02183ff0;extern Struct_ov000_02184288_2 data_ov000_02184288;
extern "C" {void* func_ov017_021b8468(void*);int UpdatePanelCommandMenu_ov000_0217ae90(void*);int UpdatePanelEnemyTargetMenu_ov000_0217b380(void*,int,int);int UpdatePanelSpellMenu_ov000_0217b518(void*,int,int);int UpdatePanelAbilityMenu_ov000_0217b6d0(void*,int,int);int UpdatePanelItemMenu_ov000_0217b8a4(void*,int,int);int UpdatePanelAllyTargetMenu_ov000_0217bb2c(void*,int,int);int UpdatePanelCoupDeGraceMenu_ov000_0217bdf4(void*,int,int);int func_ov000_0217bfbc(void*,int,int);int func_ov000_0217c094(void*);}
// USA: UpdatePartyMemberPanelMenu_ov000_021700dc
extern "C" ARM int UpdatePartyMemberPanelMenu_ov000_021700dc(Struct_ov000_021700dc* panel){
 if(panel->memberIndex_4c_<0)return -1;if(!(panel->flags_24_&1))return -1;if(panel->unknown_c_==0)return -1;
 if(IsPanelMemberIncapacitated_ov000_021719f8((int*)panel)){panel->unknown_10_[panel->unknown_18_]=100;return 100;}
 GameState* gameState=GameState::GetInstance();Struct_ov000_021700dc_2* gameResources=(Struct_ov000_021700dc_2*)GetResources_0200fb8c((int*)gameState);if(!gameResources)return -1;
 void* battleScene=gameResources->pBattleManager_3718_;if(!battleScene)return -1;battleScene=func_ov017_021b8468(battleScene);if(!battleScene)return -1;Struct_ov000_021700dc_3* battleUI=(Struct_ov000_021700dc_3*)GetBattleUI_ov000_02160f08(battleScene);if(!battleUI)return -1;
 GameObject* selectedMember=gameState->GetCombatantByIndex(battleUI->selectedMemberIndex_17c_);
 if(selectedMember&&selectedMember->unknown_138_->isCoupDeGraceReady_3b_3_){if(selectedMember->unknown_138_->coupDeGraceTurnsLeft_3b_4_==1)panel->highlightPulseAngle_434_+=0.2f;else panel->highlightPulseAngle_434_+=0.05f;if(panel->highlightPulseAngle_434_>=3.141592f)panel->highlightPulseAngle_434_=0.0f;}
 RebuildCursorMarkedWindowText_ov000_02170078((char*)panel);
 switch(panel->unknown_10_[panel->unknown_18_]){
 case 13:return UpdatePanelCommandMenu_ov000_0217ae90(panel);
 case 14:return UpdatePanelEnemyTargetMenu_ov000_0217b380(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 15:return UpdatePanelSpellMenu_ov000_0217b518(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 16:return UpdatePanelAbilityMenu_ov000_0217b6d0(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 17:return UpdatePanelItemMenu_ov000_0217b8a4(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 18:case 19:case 20:return UpdatePanelAllyTargetMenu_ov000_0217bb2c(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 21:return UpdatePanelCoupDeGraceMenu_ov000_0217bdf4(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 26:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 27:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 28:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 29:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 30:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 37:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 38:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 39:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 40:return func_ov000_0217bfbc(panel,data_ov000_02183ff0,data_ov000_02184288.listedEnemyCount_4_);
 case 100:return func_ov000_0217c094(panel);
 default:return -1;
 }
}
