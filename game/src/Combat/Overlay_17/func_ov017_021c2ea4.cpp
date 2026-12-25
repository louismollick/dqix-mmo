#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/TextQueue.h"
#include "Resource/GameStrings.h"


extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void* GetTimedMessageQueue_020d7a50(void);
struct Struct_0208b494;
extern "C" Struct_0208b494* func_0208a9b4(void);
extern "C" void func_0208b494(struct Struct_0208b494* arg0);

extern "C" ARM void func_02046608(void* arg0, int arg1, int arg2, void* arg3, int arg4, int arg5, unsigned char arg6);

// USA: func_ov017_021c2ea4
extern "C" ARM void func_ov017_021c2ea4(unsigned char* arg0) {
    char var0[0xc];
    char var2[0x80];
    GameState::GetInstance();
    void* var4 = GetMessageWindow_020421a0();
    InitPartyMemberNoun_020e4bf4(var0, arg0[0x95]);
    *(void**)var4 = var0;
    int var6 = ((int)GetGameString((eGameString)(0x31)));
    func_02046608(var4, 0xc, var6, var2, 0xe3, 0, 1);
    void* var7 = GetTimedMessageQueue_020d7a50();
    func_020d7e10(var7, var2, 0, 0, 1, 1);
    Struct_0208b494* var8 = func_0208a9b4();
    func_0208b494(var8);
    arg0[0x8c] = 3;
}
