#include <globaldefs.h>

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

extern "C" void* func_020d6c00(void);

struct GlobalFlags_02012de8;
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);

extern "C" {
    void LoadZoneMapDisplay_02021578(void* subScreenDisplay);
    void LoadTreasureMapDisplay_02021b84(void* subScreenDisplay);
    void LoadTreasureMapInfoDisplay_020e081c(void* subScreenDisplay);
    void LoadGrottoMapDisplay_02021f88(void* subScreenDisplay);
    void LoadWorldMapDisplay_020227dc(void* subScreenDisplay);
}

struct Struct_020214f0 {
#if defined(jpn)
    char unknown_0_[0x915];
#else
    char unknown1_0_[0x9c1];
#endif
    unsigned char mode_9c1_;
    unsigned char unknown_9c2_;
    unsigned char isLoading_9c3_;
};

// USA: UpdateMapDisplayLoad_020214f0
extern "C" ARM void UpdateMapDisplayLoad_020214f0(struct Struct_020214f0* subScreenDisplay) {
    if (subScreenDisplay->isLoading_9c3_ == 0) {
        return;
    }
    if (func_02046708((struct GlobalFlags_02012de8*)func_020d6c00(), 0x41)) {
        return;
    }

    switch (subScreenDisplay->mode_9c1_) {
    case 0:
        LoadZoneMapDisplay_02021578(subScreenDisplay);
        break;
    case 1:
        LoadTreasureMapDisplay_02021b84(subScreenDisplay);
        break;
    case 2:
        LoadTreasureMapInfoDisplay_020e081c(subScreenDisplay);
        break;
    case 3:
        LoadGrottoMapDisplay_02021f88(subScreenDisplay);
        break;
    case 4:
        LoadWorldMapDisplay_020227dc(subScreenDisplay);
        break;
    }
}
