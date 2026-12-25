#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/Brightness.h"

extern "C" void InitHeapNode_ov011_021842a0(void* heap);
extern "C" void SaveMainBGControl_02074af4(void* save);

struct Struct_ov011_0218438c;
extern "C" void InitMenuObjectList_ov023_021f672c(struct Struct_ov011_0218438c* objectList);

struct BGControlSave_02074b64;
extern "C" void SaveSubBGControl_02074b64(struct BGControlSave_02074b64* save);

struct Struct_ov011_0218438c_2 {
    char unknown_0_[0x9c];
    int pCharacterData_9c_;
    int characterDataSize_a0_;
    int characterDataHeapId_a4_;
    int pScriptData_a8_;
    int scriptSize_ac_;
    int unknown_b0_;
    int unknown_b4_;
    char unknown_b8_[0x54];
    int pendingScriptEntry_10c_;
    int runningScriptEntry_110_;
    int fieldUnloadFlags_114_;
    char unknown_118_[0x72];
    char unknown_18a_[2];
    int archiveLoadTaskId_18c_;
    int savedMainScreenOnTopBit_190_;
    char unknown_194_[0x10];
    unsigned char unknown_1a4_;
    unsigned char unknown_1a5_;
    char unknown_1a6_[2];
    int savedMainScreenLayers_1a8_;
    int savedSubScreenLayers_1ac_;
    short activeGridId_1b0_;
    short cursorObjectId_1b2_;
    int pCallbacks_1b4_;
    int callbackCount_1b8_;
    short runningCallback_1bc_;
    short defaultCallback_1be_;
    short firstChoiceCallbackIndex_1c0_;
    short secondChoiceCallbackIndex_1c2_;
    short firstChoiceScriptEntryId_1c4_;
    short secondChoiceScriptEntryId_1c6_;
    int isGridRefreshPending_1c8_;
    unsigned char isFinished_1cc_;
    unsigned char unknown_1cd_;
    char unknown_1ce_[2];
    int idleTicks_1d0_;
    int savedMainBGVRAMBanks_1d4_;
    int savedSubBGVRAMBanks_1d8_;
    int hostDisconnectedHandler_1dc_;
};

// USA: func_ov011_0218438c
extern "C" ARM void func_ov011_0218438c(struct Struct_ov011_0218438c_2* arg0) {
    InitHeapNode_ov011_021842a0(arg0);
    arg0->pScriptData_a8_ = 0;
    arg0->scriptSize_ac_ = 0;
    arg0->pCharacterData_9c_ = 0;
    arg0->characterDataSize_a0_ = 0;
    arg0->characterDataHeapId_a4_ = -1;
    arg0->unknown_b0_ = 0;
    arg0->unknown_b4_ = 0;
    memset(arg0->unknown_b8_, 0, 0x54);
    arg0->runningScriptEntry_110_ = -1;
    arg0->pendingScriptEntry_10c_ = 0;
    arg0->fieldUnloadFlags_114_ = 0;
    InitMenuObjectList_ov023_021f672c((struct Struct_ov011_0218438c*)((char*)arg0 + 0x118));
    arg0->archiveLoadTaskId_18c_ = -1;
    SetFlags04(GetGameResources(), 0xc0);
    arg0->savedMainScreenOnTopBit_190_ = (*(unsigned short*)0x4000304 & 0x8000) >> 15;
    arg0->unknown_1a4_ = 0;
    arg0->unknown_1a5_ = 0;
    SaveMainBGControl_02074af4((char*)arg0 + 0x194);
    SaveSubBGControl_02074b64((struct BGControlSave_02074b64*)((char*)arg0 + 0x194));
    arg0->savedMainScreenLayers_1a8_ = (*(unsigned int*)0x4000000 & 0x1f00) >> 8;
    arg0->savedSubScreenLayers_1ac_ = (*(unsigned int*)0x4001000 & 0x1f00) >> 8;
    arg0->activeGridId_1b0_ = 0;
    arg0->cursorObjectId_1b2_ = 0;
    arg0->pCallbacks_1b4_ = 0;
    arg0->callbackCount_1b8_ = 0;
    arg0->runningCallback_1bc_ = 0;
    arg0->defaultCallback_1be_ = 0;
    arg0->firstChoiceCallbackIndex_1c0_ = 0;
    arg0->secondChoiceCallbackIndex_1c2_ = 0;
    arg0->firstChoiceScriptEntryId_1c4_ = 0;
    arg0->secondChoiceScriptEntryId_1c6_ = 0;
    arg0->isGridRefreshPending_1c8_ = 0;
    arg0->idleTicks_1d0_ = 0;
    arg0->savedMainBGVRAMBanks_1d4_ = 0;
    arg0->savedSubBGVRAMBanks_1d8_ = 0;
    arg0->hostDisconnectedHandler_1dc_ = 0;
    arg0->isFinished_1cc_ = 0;
    arg0->unknown_1cd_ = 0;
}
