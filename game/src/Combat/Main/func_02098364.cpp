#include <globaldefs.h>
#include "std_library_functions.h"
#include "NitroSDK/Memory.h"

struct Appearance_020827c4 { char unknown_0_[0x1c]; };
extern "C" void InitAppearance_020827c4(Appearance_020827c4*);

struct Struct_02098364 {
    char unknown_0_[11];
    unsigned char addedYear_b_0_ : 7;
    unsigned char hasCanvassMap_b_7_ : 1;
    unsigned int vocation_c_0_ : 4;
    unsigned int suiteNumber_c_4_ : 4;
    unsigned int unknown_d_0_ : 7;
    unsigned int addedMonth_d_7_ : 4;
    unsigned int addedDay_e_3_ : 5;
    unsigned int npcId_f_0_ : 6;
    unsigned int isDrawnFromAppearance_f_6_ : 1;
    unsigned int unknown_f_7_ : 1;
    unsigned int slotState_10_0_ : 2;
    unsigned int guestNumber_10_2_ : 30;
    char playerId_14_[6];
    Appearance_020827c4 appearance_1a_;
    char unknown_36_[2];
    char recordSummary_38_[0x18];
    char canvassMap_50_[0x1c];
    unsigned int birthYear_6c_0_ : 12;
    unsigned int birthMonth_6d_4_ : 4;
    unsigned int birthDay_6e_0_ : 5;
    unsigned int speechStyle_6e_5_ : 4;
    unsigned int gender_6f_1_ : 1;
    unsigned int isProfileSet_6f_2_ : 1;
    unsigned int isSpeechStyleSet_6f_3_ : 1;
    unsigned int isBirthDateSet_6f_4_ : 1;
    unsigned int isTitleSet_6f_5_ : 1;
    unsigned int isVocationTitle_6f_6_ : 1;
    unsigned int isAgeShown_6f_7_ : 1;
    unsigned int age_70_0_ : 9;
    unsigned int locationId_71_1_ : 10;
    unsigned int titleId_72_3_ : 11;
    unsigned int hasSeenIntroduction_73_6_ : 1;
    unsigned int unknown_73_7_ : 1;
    unsigned char messageText_74_;
};

// USA: ResetGuestRecord_02098364
extern "C" ARM void ResetGuestRecord_02098364(Struct_02098364* guest) {
    memset(guest, 0, 11);
    guest->vocation_c_0_ = 0;
    guest->suiteNumber_c_4_ = 0;
    guest->addedYear_b_0_ = 0;
    guest->addedMonth_d_7_ = 0;
    guest->addedDay_e_3_ = 0;
    guest->npcId_f_0_ = 0;
    guest->isDrawnFromAppearance_f_6_ = 0;
    guest->slotState_10_0_ = 0;
    guest->unknown_f_7_ = 0;
    guest->hasCanvassMap_b_7_ = 0;
    guest->guestNumber_10_2_ = 0;
    VectorizedMemset(guest->playerId_14_, 0, 6);
    guest->birthYear_6c_0_ = 2000;
    guest->birthMonth_6d_4_ = 1;
    guest->birthDay_6e_0_ = 1;
    guest->isBirthDateSet_6f_4_ = 0;
    guest->speechStyle_6e_5_ = 0;
    guest->isSpeechStyleSet_6f_3_ = 0;
    guest->gender_6f_1_ = 0;
    guest->isProfileSet_6f_2_ = 0;
    guest->isTitleSet_6f_5_ = 0;
    guest->isVocationTitle_6f_6_ = 1;
    guest->isAgeShown_6f_7_ = 0;
    guest->age_70_0_ = 511;
    guest->hasSeenIntroduction_73_6_ = 0;
    guest->locationId_71_1_ = 300;
    guest->titleId_72_3_ = 706;
    guest->messageText_74_ = 0;
    InitAppearance_020827c4(&guest->appearance_1a_);
    VectorizedMemset(guest->recordSummary_38_, 0, 0x18);
    VectorizedMemset(guest->canvassMap_50_, 0, 0x1c);
}
