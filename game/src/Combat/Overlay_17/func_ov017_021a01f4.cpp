#include <globaldefs.h>
#include "NitroSDK/Matrix.h"

extern int gLeaderRepositionZoneIds_ov017_021d65f4[];
extern signed char gLeaderRepositionTimesOfDay_ov017_021d65ec[];
extern short gLeaderRepositionNPCIds_ov017_021d6618[];

extern Vector3i gLeaderRepositionPositions_ov017_021d6600[];

extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void* FindNPCById_0203df78(void* npcManager, int id);
extern "C" int GetNPCData_02040528(int* npc);
extern "C" int CollideObjectWithNPC_ov017_0218dd18(void* object, void* npc, int isNPCPushed);

// USA: func_ov017_021a01f4
extern "C" ARM int func_ov017_021a01f4(void* arg0, int arg1, int arg2, void* arg3, int* arg4) {
	int* var0 = gLeaderRepositionZoneIds_ov017_021d65f4;
	for (int var1 = 0; *var0 != -1; var0++, var1++) {
		if (*var0 != arg1) continue;

		signed char var2 = gLeaderRepositionTimesOfDay_ov017_021d65ec[var1];
		if (var2 != arg2 && var2 != 4) continue;

		void* var3 = GetNPCManager_0203cf4c();
		short* var4 = gLeaderRepositionNPCIds_ov017_021d6618 + var1 * 8;

		while (*var4 != -1) {
			void* var5 = FindNPCById_0203df78(var3, *var4);
			if (!var5) { var4++; continue; }

			int var6 = GetNPCData_02040528((int*)var5);
			if (!var6) { var4++; continue; }

			if (*((unsigned char*)var6 + 2) == 1) { var4++; continue; }

			if (CollideObjectWithNPC_ov017_0218dd18(arg3, var5, 0)) {
				*(Vector3i*)arg4 = gLeaderRepositionPositions_ov017_021d6600[var1];
				return 1;
			}

			var4++;
		}
	}

	return 0;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
