#include <globaldefs.h>

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void SubmitChestPrompt_ov017_02197e2c(void* gameResources);
struct Queue_02046b1c;
extern "C" int GetQueueHead_02046b1c(struct Queue_02046b1c* queue);
extern "C" void TryStartLadderClimb_ov017_021975e4(void* gameResources);
extern "C" void UpdateDoorInteraction_ov017_02197a64(void* gameResources);
extern "C" void func_ov017_0219814c(void* arg0);
extern "C" void ApplyZoneCameraFeature_ov017_021982ac(void* gameResources);
extern "C" void func_ov017_021983e0(void* arg0);
extern "C" void func_ov017_021984f4(void* arg0);
extern "C" void func_ov017_02198618(void* arg0);
extern "C" void func_ov017_021986fc(void* arg0);
extern "C" void UpdateGrottoSpotInteraction_ov017_02198aa0(void* gameResources);
extern "C" void UpdateCurrentTriggerArea_ov017_02198e30(void* gameResources);

#if defined(jpn)
struct Struct_ov017_0219755c { unsigned char unknown_0_[0x444]; int isLoadPending_424_; };
#else
struct Struct_ov017_0219755c { unsigned char unknown_0_[0x424]; int isLoadPending_424_; };
#endif

// USA: UpdateZoneFeatureInteractions_ov017_0219755c
extern "C" ARM void UpdateZoneFeatureInteractions_ov017_0219755c(unsigned char* gameResources) {
#if defined(jpn)
 enum {Enum_ov017_0219755c_1788=0x4ec};
#else
 enum {Enum_ov017_0219755c_1788=0x6fc};
#endif
	if (((Struct_ov017_0219755c*)GetZone3D_02012fe4())->isLoadPending_424_ != 0) return;

	SubmitChestPrompt_ov017_02197e2c(gameResources);
	if (GetQueueHead_02046b1c((struct Queue_02046b1c*)*(void**)(gameResources + 0x3000 + Enum_ov017_0219755c_1788)) != 0) return;

	TryStartLadderClimb_ov017_021975e4(gameResources);
	UpdateDoorInteraction_ov017_02197a64(gameResources);
	func_ov017_0219814c(gameResources);
	ApplyZoneCameraFeature_ov017_021982ac(gameResources);
	func_ov017_021983e0(gameResources);
	func_ov017_021984f4(gameResources);
	func_ov017_02198618(gameResources);
	func_ov017_021986fc(gameResources);
	UpdateGrottoSpotInteraction_ov017_02198aa0(gameResources);
	UpdateCurrentTriggerArea_ov017_02198e30(gameResources);
}
