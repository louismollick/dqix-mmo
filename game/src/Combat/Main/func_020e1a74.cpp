#include <globaldefs.h>

struct DisplayWindow_020439b0;
extern "C" ARM void SetDisplayWindowEnabled_020e2cc4(struct DisplayWindow_020439b0*, int);

struct Struct_020e13dc;
extern "C" ARM void RestoreVRAMBackup_020e13dc(struct Struct_020e13dc*);

extern "C" ARM void SetDisplayWindowScreen_020e2d4c(unsigned char*, unsigned char);

struct DisplayWindow_020439b0_3;
extern "C" ARM void SetDisplayWindowRect_020e2d2c(struct DisplayWindow_020439b0_3*, int, int, int, int);

struct DisplayWindow_020439b0_4;
extern "C" ARM void ApplyDisplayWindow_020e2c34(struct DisplayWindow_020439b0_4*);

struct CanvasLayout_020e1a74 {
    unsigned char unknown_0_[0x38];
    unsigned char x_38_;
    unsigned char y_39_;
    unsigned char width_3a_;
    unsigned char height_3b_;
    unsigned char unknown_3c_[2];
    unsigned char isSubScreen_3e_;
    union {
        unsigned char flags_3f_;
        struct {
            unsigned char isOpen_3f_0_ : 1;
            unsigned char isClosePending_3f_1_ : 1;
        };
    };
};

struct CanvasWindow_020e1a74_2 {
    char unknown_0_[4];
    struct CanvasLayout_020e1a74* pLayout_4_;
};

// USA: UpdateCanvasDisplayWindow_020e1a74
extern "C" ARM void UpdateCanvasDisplayWindow_020e1a74(struct CanvasWindow_020e1a74_2* canvasWindow) {
    if (canvasWindow->pLayout_4_ == 0) return;
    if (canvasWindow->pLayout_4_->isClosePending_3f_1_) {
        SetDisplayWindowEnabled_020e2cc4((struct DisplayWindow_020439b0*)((char*)canvasWindow + 0x28), 0);
        RestoreVRAMBackup_020e13dc((struct Struct_020e13dc*)((char*)canvasWindow->pLayout_4_ + 0xc));
        canvasWindow->pLayout_4_->flags_3f_ &= ~2;
    }
    if (canvasWindow->pLayout_4_->isOpen_3f_0_) {
        SetDisplayWindowScreen_020e2d4c((unsigned char*)((char*)canvasWindow + 0x28), canvasWindow->pLayout_4_->isSubScreen_3e_);
        int displayWindowX = canvasWindow->pLayout_4_->x_38_ + 2;
        int displayWindowY = canvasWindow->pLayout_4_->y_39_ + 2;
        int displayWindowWidth = canvasWindow->pLayout_4_->width_3a_ - 4;
        int displayWindowHeight = canvasWindow->pLayout_4_->height_3b_ - 4;
        SetDisplayWindowRect_020e2d2c((struct DisplayWindow_020439b0_3*)((char*)canvasWindow + 0x28), displayWindowX, displayWindowY, displayWindowWidth, displayWindowHeight);
        ApplyDisplayWindow_020e2c34((struct DisplayWindow_020439b0_4*)((char*)canvasWindow + 0x28));
    }
}
