#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif

#include <GameState/GameState.h>
#include <NitroSDK/Memory.h>
struct Struct_020abb64 { unsigned int birthYear_0_0_:12, birthMonth_1_4_:4, birthDay_2_0_:5, speechStyle_2_5_:4, gender_3_1_:1, isProfileSet_3_2_:1, isSpeechStyleSet_3_3_:1, isBirthDateSet_3_4_:1, isTitleSet_3_5_:1, isVocationTitle_3_6_:1, isAgeShown_3_7_:1; };
struct Struct_020abb64_2 { unsigned int age_0_0_:9, locationId_1_1_:10, titleId_2_3_:11, hasSeenIntroduction_3_6_:1, unknown_3_7_:1; };
struct Struct_020abb64_3 { Struct_020abb64 unknown_0_; Struct_020abb64_2 unknown_4_; unsigned char messageText_8_; };
struct Struct_020abb64_4 { char unknown_0_[IS_JPN ? 0x543c : 0x569c]; Struct_020abb64_3 profile_569c_; char unknown_56a8_[0xcd8]; char wifiSaveBlock_6380_[0x54]; };
extern "C" char* GetPartyMemberDataByIndex_020108d8(char*, int);
extern "C" void InitPartyMemberData_02082828(char*);
extern "C" int ClearSaveHeader_020aba5c(int);
extern "C" int func_020abae8(int);
extern "C" void InitParty_0208660c(char*);
// USA: ClearSaveData_020abb64
extern "C" ARM int ClearSaveData_020abb64() {
    GameState* gameState = GameState::GetInstance();
    for (int i = 0;i < 4;i++) { char* memberData = GetPartyMemberDataByIndex_020108d8((char*)gameState, i); if (memberData) InitPartyMemberData_02082828(memberData); }
    if (!ClearSaveHeader_020aba5c(0)) return 0;
    if (!ClearSaveHeader_020aba5c(1)) return 0;
    if (!func_020abae8(0)) return 0;
    if (!func_020abae8(1)) return 0;
    Struct_020abb64_4* gameStateView = (Struct_020abb64_4*)gameState;
    gameStateView->profile_569c_.unknown_0_.birthYear_0_0_ = 2000;
    gameStateView->profile_569c_.unknown_0_.birthMonth_1_4_ = 1;
    gameStateView->profile_569c_.unknown_0_.birthDay_2_0_ = 1;
    gameStateView->profile_569c_.unknown_0_.isBirthDateSet_3_4_ = 0;
    gameStateView->profile_569c_.unknown_0_.speechStyle_2_5_ = 0;
    gameStateView->profile_569c_.unknown_0_.isSpeechStyleSet_3_3_ = 0;
    gameStateView->profile_569c_.unknown_0_.gender_3_1_ = 0;
    gameStateView->profile_569c_.unknown_0_.isProfileSet_3_2_ = 0;
    gameStateView->profile_569c_.unknown_0_.isTitleSet_3_5_ = 0;
    gameStateView->profile_569c_.unknown_0_.isVocationTitle_3_6_ = 1;
    gameStateView->profile_569c_.unknown_0_.isAgeShown_3_7_ = 0;
    Struct_020abb64_3* profile = &gameStateView->profile_569c_;
    profile->unknown_4_.age_0_0_ = 511;
    profile->unknown_4_.hasSeenIntroduction_3_6_ = 0;
    profile->unknown_4_.locationId_1_1_ = 300;
    profile->unknown_4_.titleId_2_3_ = 706;
    profile->messageText_8_ = 0;
    InitParty_0208660c((char*)GetParty_02010828(gameState));
    VectorizedMemset(gameStateView->wifiSaveBlock_6380_, 0, 0x54);
    return 1;
}
