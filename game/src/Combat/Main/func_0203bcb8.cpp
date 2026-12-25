#include <globaldefs.h>

extern char gBGVRAMManager_02105254;

struct BGImage_02020fc4_3 {
    unsigned char width_0_;
    unsigned char height_1_;
    unsigned char unknown_2_[6];
    unsigned int screenData_8_;
    unsigned char unknown_c_[8];
    unsigned short characterBase_14_;
    unsigned short isSubScreen_16_;
    unsigned short bgIndex_18_;
};

extern "C" void func_0203b8bc(void* arg0, int arg1, int arg2, int arg3, int arg4,
                              unsigned int arg5, int arg6, int arg7, int arg8);

// USA: DrawBGImage_0203bcb8
extern "C" ARM void DrawBGImage_0203bcb8(struct BGImage_02020fc4_3* image, int x, int y) {
    func_0203b8bc(&gBGVRAMManager_02105254, image->isSubScreen_16_, image->bgIndex_18_, x, y,
                  image->screenData_8_, image->width_0_, image->height_1_, image->characterBase_14_);
}
