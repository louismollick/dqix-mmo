#include <globaldefs.h>

extern "C" void ClearMapList_02099898(unsigned int*);
extern "C" void func_0200f3a4(void*);

// USA: ConstructGameState_02012200
extern "C" ARM char* ConstructGameState_02012200(char* gameState) {
    ClearMapList_02099898((unsigned int*)(gameState + 0x468));
    func_0200f3a4(gameState);
    return gameState;
}
