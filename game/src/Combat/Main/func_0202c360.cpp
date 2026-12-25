#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

extern "C" void __clear(char* arg0, int arg1);
extern "C" int func_020426bc(int text, char* outGlyphIndices, int font);
extern "C" void GetPartyMemberObjectIndices_02010890(GameState* gameState, int* outMemberObjectIndices, int* outMemberCount);

#if defined(jpn)
typedef const char* Type_0202c360;
#else
typedef int Type_0202c360;
#endif
// USA: SetLocalWirelessPlayerName_0202c360
extern "C" ARM void SetLocalWirelessPlayerName_0202c360(void* wireless, Type_0202c360 name) {
    char glyphIndices[0x14];
    int memberObjectIndices[4];
    int memberCount;
    GameState* gameState = GameState::GetInstance();
    unsigned char* nameLength = (unsigned char*)wireless + 0x1028;
#if defined(jpn)
    strcpy((char*)wireless + 0x1014, name);
    *nameLength = strlen(name);
#else
    __clear(glyphIndices, 0x14);
    func_020426bc(name, glyphIndices, 1);
    *nameLength = strlen(glyphIndices);
    memcpy((char*)wireless + 0x1014, glyphIndices, *nameLength + 1);
#endif
    GetPartyMemberObjectIndices_02010890(gameState, memberObjectIndices, &memberCount);
    *((unsigned char*)wireless + 0x1027) = (unsigned char)memberCount;
}
