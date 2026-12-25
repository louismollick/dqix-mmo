#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void CancelFontLoad_02094ab0(void);

extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" int GetFontLoader_02094a00(void);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void EnableCameraTurning_020a27ac(void* camera);

// USA: EndEvacOfferTask_020d9ab0
extern "C" ARM void EndEvacOfferTask_020d9ab0(void* task) {
    GameState* gameState = GameState::GetInstance();
    ResetMessageWindow_02043204((char*)GetMessageWindow_020421a0());
    GetFontLoader_02094a00();
    CancelFontLoad_02094ab0();
    EnableCameraTurning_020a27ac((void*)GetFollowCamera_020100f8((char*)gameState));
    *((unsigned char*)task + 1) = 1;
}
