#include <globaldefs.h>

// USA: FindPartyMemberPanel_ov024_021f69b4
extern "C" ARM void* FindPartyMemberPanel_ov024_021f69b4(char* battleUI, int memberIndex) {
#if defined(jpn)
 enum {Enum_ov024_021f69b4_1096=0x488};
#else
 enum {Enum_ov024_021f69b4_1096=0x448};
#endif
	int isPartyMemberIndex = (memberIndex >= 0 && memberIndex <= 3) ? 1 : 0;
	if (!isPartyMemberIndex) goto notfound;
	for (int i = 0; i < 4; i++) {
		int panelMemberIndex = *(int*)(battleUI + i * Enum_ov024_021f69b4_1096 + 0x9a4);
		if (memberIndex == panelMemberIndex) {
			return battleUI + 0x958 + i * Enum_ov024_021f69b4_1096;
		}
	}
notfound:
	return (void*)0;
}
