#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_021758cc_4154 = 0xfb6 };
enum { Enum_ov003_021758cc_2164 = 0x7f0 };
#else
enum { Enum_ov003_021758cc_4154 = 0x103a };
enum { Enum_ov003_021758cc_2164 = 0x874 };
#endif

#include "GameState/GameState.h"

struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" unsigned int GetShopItemPrice_ov003_02175898(char* shop, void* item);
extern "C" void* GetParty_02010828(GameState* gameState);

// USA: func_ov003_021758cc
extern "C" ARM int func_ov003_021758cc(char* arg0, int arg1) {
	short var0 = *(short*)(arg0 + Enum_ov003_021758cc_4154);
	struct ItemData_0201099c_9* var1 = FindItemData_020dedd0((struct ItemTable_0201099c_10*)(arg0 + Enum_ov003_021758cc_2164), var0);
	if (var1 == NULL)
		return 0;
	unsigned int var2 = arg1 * GetShopItemPrice_ov003_02175898(arg0, var1);
	int var3 = 0;
	if (var2 <= *(unsigned int*)((char*)GetParty_02010828(GameState::GetInstance()) + 0xf6c))
		var3 = 1;
	return var3;
}
