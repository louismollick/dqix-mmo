#if defined(jpn)
#define R(j,u) (j)
#define func_0202920c func_02028dc4
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

extern "C" int func_ov015_02190c98(void* arg0);
extern "C" void func_02029060();
extern "C" void func_02028d58(int arg0);
extern "C" void UpdateTextMenu_02029988(void* menu, int ticks);
extern "C" void func_0202920c(int arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" void FlushScreenBitmap_02029088();
extern "C" void func_020bbcb4();
extern "C" void func_ov015_02190acc(void* arg0);

struct Struct_ov015_02190428 {
    char unknown_0_[0x328];
    unsigned short firstVisibleIndex_328_;
    char unknown_32a_[0x330 - 0x328 - 2];
    unsigned char menuState_330_;
    char unknown_331_[0x334 - 0x330 - 1];
    unsigned char isPagingEnabled_334_;
    char unknown_335_[0x348 - 0x334 - 1];
    int scrollBarHeight_348_;
    float scrollBarStep_34c_;
    unsigned char isRedrawNeeded_350_;
    char unknown_351_[0x354 - 0x350 - 1];
    int textColor_354_;
};

// USA: RedrawViewerMenu_ov015_02190428
extern "C" ARM void RedrawViewerMenu_ov015_02190428(struct Struct_ov015_02190428* scene) {
    if (!func_ov015_02190c98(scene)) return;
    func_02029060();
    if (scene->menuState_330_ != 2) scene->isRedrawNeeded_350_ = 0;
    func_02028d58(scene->textColor_354_);
    UpdateTextMenu_02029988((char*)scene + 0x2c4, 1);
    scene->isPagingEnabled_334_ = 0;
    func_02028d58(0);
    func_0202920c(0xf, 0x81, 0x17, 6, 0x9e);
    func_0202920c(1, 0x82, 0x18, 4, 0x9c);
    int scrollBarY = (int)(24.0f + scene->scrollBarStep_34c_ * (float)(int)scene->firstVisibleIndex_328_);
    func_0202920c(0xf, 0x82, scrollBarY, 4, scene->scrollBarHeight_348_);
    func_ov015_02190acc(scene);
    FlushScreenBitmap_02029088();
    func_020bbcb4();
}
