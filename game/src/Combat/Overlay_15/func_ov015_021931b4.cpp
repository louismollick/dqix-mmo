#include <globaldefs.h>

struct Struct_ov015_02190d7c { char unknown_0_[0x1a8]; int unknown_1a8_[32]; int previousMenuPageCount_228_; };

// USA: PushViewerMenuPage_ov015_021931b4
extern "C" ARM void PushViewerMenuPage_ov015_021931b4(struct Struct_ov015_02190d7c* scene, int menuPage) {
	scene->unknown_1a8_[scene->previousMenuPageCount_228_++] = menuPage;
}
