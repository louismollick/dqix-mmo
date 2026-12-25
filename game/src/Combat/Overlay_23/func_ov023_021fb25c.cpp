#include <globaldefs.h>

struct Struct_ov004_0215de9c {
	char unknown_0_[0x30];
	unsigned short touchOffsetX_30_;
	unsigned short touchOffsetY_32_;
	unsigned short touchWidth_34_;
	unsigned short touchHeight_36_;
};

// USA: SetMenuSpriteTouchRect_ov023_021fb25c
extern "C" ARM void SetMenuSpriteTouchRect_ov023_021fb25c(Struct_ov004_0215de9c* menuSprite, unsigned int touchOffsetX, unsigned int touchOffsetY, unsigned int touchWidth, int touchHeight) {
	menuSprite->touchOffsetX_30_ = touchOffsetX;
	menuSprite->touchOffsetY_32_ = touchOffsetY;
	menuSprite->touchWidth_34_ = touchWidth;
	menuSprite->touchHeight_36_ = touchHeight;
}
