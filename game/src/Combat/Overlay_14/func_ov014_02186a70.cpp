#include <globaldefs.h>

struct StringTable_0201099c_14;
struct KeyRepeat_02081ee4;
struct RepeatedKey_02081ee4_2;

extern "C" void func_ov014_021844c4(void* arg0);
extern "C" void ClearMonsterListTable_020972b0(int* monsterListTable);
extern "C" void InitKeyRepeat_02081ee4(KeyRepeat_02081ee4* keyRepeat, RepeatedKey_02081ee4_2* repeatedKey);
#include "std_library_functions.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

// USA: ResetDefeatedMonsterListMenu_ov014_02186a70
extern "C" ARM void ResetDefeatedMonsterListMenu_ov014_02186a70(char* defeatedMonsterList) {
    func_ov014_021844c4(defeatedMonsterList);
    ClearMonsterListTable_020972b0((int*)(defeatedMonsterList + 0xa4));
    *(int*)(defeatedMonsterList + 0xb4) = 0;
    *(int*)(defeatedMonsterList + 0xb8) = 0;
    *(int*)(defeatedMonsterList + 0xbc) = 0;
    *(int*)(defeatedMonsterList + 0xc0) = 0;
    *(int*)(defeatedMonsterList + 0xc4) = 0;
    *(int*)(defeatedMonsterList + 0xc8) = 0;
    *(int*)(defeatedMonsterList + 0xcc) = 0;
    *(int*)(defeatedMonsterList + 0xd0) = 0;
    *(int*)(defeatedMonsterList + 0xd4) = 0;
    *(int*)(defeatedMonsterList + 0xd8) = 0;
    *(int*)(defeatedMonsterList + 0xdc) = 0;
    ((StringList*)((StringTable_0201099c_14*)(defeatedMonsterList + 0xe0)))->Reset();
    ((OBJSpriteSet*)(defeatedMonsterList + 0xf8))->Reset();
    InitKeyRepeat_02081ee4((KeyRepeat_02081ee4*)(defeatedMonsterList + 0x14c), (RepeatedKey_02081ee4_2*)(defeatedMonsterList + 0x158));
    *(int*)(defeatedMonsterList + 0x15c) = 0;
    *(int*)(defeatedMonsterList + 0x160) = 0;
    *(int*)(defeatedMonsterList + 0x164) = 0;
    *(int*)(defeatedMonsterList + 0x168) = -1;
    *(short*)(defeatedMonsterList + 0x170) = -1;
    *(short*)(defeatedMonsterList + 0x172) = -1;
    *(short*)(defeatedMonsterList + 0x174) = -1;
    *(short*)(defeatedMonsterList + 0x176) = -1;
    *(short*)(defeatedMonsterList + 0x178) = -1;
    *(char*)(defeatedMonsterList + 0x17a) = 0;
    *(char*)(defeatedMonsterList + 0x17b) = 0;
    *(char*)(defeatedMonsterList + 0x17c) = 0;
    *(char*)(defeatedMonsterList + 0x17d) = -1;
    *(char*)(defeatedMonsterList + 0x17e) = 0;
    *(char*)(defeatedMonsterList + 0x17f) = 0;
    *(short*)(defeatedMonsterList + 0x180) = 0;
    memset(defeatedMonsterList + 0x182, 0, 0x10);
}
