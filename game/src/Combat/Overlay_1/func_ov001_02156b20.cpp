#include <globaldefs.h>
#include "Resource/Brightness.h"

extern "C" int GetMusicState_0209ca68(char* manager);
extern "C" void EndBattleMusic_0209c530(void* manager);
extern "C" void* GetZone3D_02012fe4(void);

extern char gMusicManager_02109bf4;

// USA: ClearBattleStateAfterEvent_ov001_02156b20
extern "C" ARM void ClearBattleStateAfterEvent_ov001_02156b20(void*) {
	unsigned int* gameResources = (unsigned int*)GetGameResources();
	if (GetMusicState_0209ca68(&gMusicManager_02109bf4) == 2) {
		EndBattleMusic_0209c530(&gMusicManager_02109bf4);
	}
	unsigned short zoneId = *(unsigned short*)GetZone3D_02012fe4();
	if (zoneId != 0x2710) {
		ClearFlags04((GameResources*)gameResources, 0x4);
	}
	ClearFlags04((GameResources*)gameResources, 0x40);
	ClearFlags04((GameResources*)gameResources, 0x10);
	ClearFlags04((GameResources*)gameResources, 0x2);
	ClearFlags00((GameResources*)gameResources, 0x4);
}
