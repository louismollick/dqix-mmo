#if defined(jpn)
#define INIT_PAIR_OFFSET 0x54cc
#else
#define INIT_PAIR_OFFSET 0x572c
#endif
#if defined(jpn)
#define INIT_DATA_OFFSET 0x54d4
#else
#define INIT_DATA_OFFSET 0x5734
#endif
#include <globaldefs.h>
#include "std_library_functions.h"

struct SkillTable_0200f3a4_8;
extern "C" void ClearSkillTable_0209a338(SkillTable_0200f3a4_8* table);
extern "C" void LoadSkillBonusTable_0209a3dc(void* table, void* entries);

// USA: InitSkillBonusTable_0201133c
extern "C" ARM void InitSkillBonusTable_0201133c(char* gameState) {
    memset(gameState + INIT_DATA_OFFSET, 0, 0x570);
    ClearSkillTable_0209a338((SkillTable_0200f3a4_8*)(gameState + INIT_PAIR_OFFSET));
    LoadSkillBonusTable_0209a3dc(gameState + INIT_PAIR_OFFSET, gameState + INIT_DATA_OFFSET);
}
