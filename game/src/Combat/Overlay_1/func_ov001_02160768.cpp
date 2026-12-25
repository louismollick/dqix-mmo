#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" void* GetScriptValueAsString_ov017_021d612c(void*);
extern "C" int ResolveEventObjectIndex_ov001_0215ad2c(int scriptObjectId);
extern SafeAllocator* data_ov001_021658b8[8];
extern "C" void* GetZoneAndSavedCamera_02010768(void* gameState);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);

struct BoneCamera_0204a120;
extern "C" void InitBoneCamera_0204a120(struct BoneCamera_0204a120* camera);

struct BoneCamera_0204a3f0_2;
struct Struct_0204a3f0;
extern "C" void SetBoneCameraObject_0204a3f0(struct BoneCamera_0204a3f0_2* camera, struct Struct_0204a3f0* trackedObject);

extern "C" void SetBoneCameraEyeBone_0204a440(char* camera, const char* boneName);
extern "C" void SetBoneCameraTargetBone_0204a464(char* camera, const char* boneName);
extern "C" void func_0204a488(char* arg0, const char* arg1);

struct Struct_0204a5dc;
extern "C" void func_0204a5dc(struct Struct_0204a5dc* arg0, int arg1);

// USA: func_ov001_02160768
extern "C" ARM int func_ov001_02160768(char* arg0) {
	GameState* var0 = GameState::GetInstance();
	SafeAllocator* var1 = data_ov001_021658b8[0];
	void* var2 = GetZoneAndSavedCamera_02010768(var0);

	int var3 = GetScriptValueAsInt_ov017_021d60f4(arg0);
	void* var4 = GetScriptValueAsString_ov017_021d612c(arg0 + 0x8);
	void* var5 = GetScriptValueAsString_ov017_021d612c(arg0 + 0x10);
	void* var6 = GetScriptValueAsString_ov017_021d612c(arg0 + 0x18);
	int var7 = GetScriptValueAsInt_ov017_021d60f4(arg0 + 0x20);

	int var8 = ResolveEventObjectIndex_ov001_0215ad2c(var3);
	int var9 = ResolveEventObjectIndex_ov001_0215ad2c(var7);

	GameObject* var10 = var0->GetGameObjectByIndex(var8);
	if (var10 == NULL) return 0;

	GameObject* var11 = var0->GetGameObjectByIndex(var9);
	if (var11 == NULL) return 0;

	void* var12 = var1->Allocate(0x268);

	*(void**)((char*)var2 + 0x4) = func_020100bc(var0);

	InitBoneCamera_0204a120((struct BoneCamera_0204a120*)var12);
	SetBoneCameraObject_0204a3f0((struct BoneCamera_0204a3f0_2*)var12, (struct Struct_0204a3f0*)var10);
	SetBoneCameraEyeBone_0204a440((char*)var12, (const char*)var4);
	SetBoneCameraTargetBone_0204a464((char*)var12, (const char*)var5);
	func_0204a488((char*)var12, (const char*)var6);
	func_0204a5dc((struct Struct_0204a5dc*)var12, (int)var11);

	((Object3D*)((unsigned char*)var10))->EnableFlag(1);
	((Object3D*)((unsigned char*)var10))->EnableFlag(0x20);

	SetCamera_020100c4(var0, (int)var12);
	return 1;
}
