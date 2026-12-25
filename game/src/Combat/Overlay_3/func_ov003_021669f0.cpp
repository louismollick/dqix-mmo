#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif



#if defined(jpn)
enum { Enum_ov003_021669f0_1152 = 0x2a8 };
#else
enum { Enum_ov003_021669f0_1152 = 0x480 };
#endif

extern "C" void* GetParty_02010828(GameState*);
extern "C" int UpdateJoinPattyMember_ov003_02166a90(char* menu, int id);

struct Party_02086a04;
extern "C" int RemovePattyMember_02086a04(struct Party_02086a04* party, int id);

extern "C" void* func_0205ec34(void);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);

// USA: UpdateCallUpPattyMember_ov003_021669f0
extern "C" ARM int UpdateCallUpPattyMember_ov003_021669f0(char* menu) {
	GameState* gameState;
	void* party;
	int status;
	GameObject* protagonist;

	if (*(short*)(menu + Enum_ov003_021669f0_1152) < 0) return 1;

	gameState = GameState::GetInstance();
	party = GetParty_02010828(gameState);
	status = UpdateJoinPattyMember_ov003_02166a90(menu, *(short*)(menu + Enum_ov003_021669f0_1152));
	if (status == 0) return 0;
	if (status == 1) {
		RemovePattyMember_02086a04((struct Party_02086a04*)party, (signed char)*(short*)(menu + Enum_ov003_021669f0_1152));
		void* flagManager = func_0205ec34();
		SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, 0x784, 1);
	}

	protagonist = gameState->GetProtagonist();
	if (protagonist != NULL) {
		DisablePlayerControl_020397cc((struct Struct_02018300_3*)protagonist, 1);
	}
	return 1;
}
