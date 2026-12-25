#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct Struct_ov015_02190d7c { char unknown_0_[0x1a8]; int unknown_1a8_[32]; int previousMenuPageCount_228_; };
extern "C" ARM void PushViewerMenuPage_ov015_021931b4(struct Struct_ov015_02190d7c* scene, int menuPage);

struct Struct_ov015_021900dc {
    void* pScene_0_;
    char unknown_4_[0x38 - 0x4];
    short motionEntryIndex_38_;
    char unknown_3a_[0x4c - 0x3a];
    int savedFrameRate_4c_;
};
extern "C" ARM void SaveViewerMotionFrameRate_ov015_021900dc(struct Struct_ov015_021900dc* model);

extern "C" void BuildViewerMenu_ov015_02192700(void* scene, int textColor);

// USA: func_ov015_02191ba0
extern "C" ARM void func_ov015_02191ba0(void* arg0, int arg1) {
    void* var0 = *(void**)((char*)arg0 + 0x2c);
    if (var0 == 0) {
        return;
    }
    int var1;
    for (var1 = 0; var1 < arg1; var1++) {
        var0 = *(void**)((char*)var0 + 4);
    }
    if (var0 == 0) {
        return;
    }
    *(void**)((char*)arg0 + 0x30) = *(void**)var0;
    unsigned char var2 = *(unsigned char*)((char*)*(void**)var0 + 0x1c);
    switch (var2) {
    case 0:
    case 1:
        PushViewerMenuPage_ov015_021931b4((struct Struct_ov015_02190d7c*)arg0, *(int*)((char*)arg0 + 0x1a4));
        *(int*)((char*)arg0 + 0x1a4) = 0x22;
        BuildViewerMenu_ov015_02192700(arg0, 0);
        return;
    case 2:
        PushViewerMenuPage_ov015_021931b4((struct Struct_ov015_02190d7c*)arg0, *(int*)((char*)arg0 + 0x1a4));
        *(int*)((char*)arg0 + 0x1a4) = 0x21;
        BuildViewerMenu_ov015_02192700(arg0, 0);
        return;
    default:
        *(int*)((char*)arg0 + 0x194) = 1;
        BuildViewerMenu_ov015_02192700(arg0, 0);
        *(unsigned short*)((char*)*(void**)((char*)arg0 + 0x30) + 0x38) = 0;
        SaveViewerMotionFrameRate_ov015_021900dc((struct Struct_ov015_021900dc*)*(void**)((char*)arg0 + 0x30));
        return;
    }
}
