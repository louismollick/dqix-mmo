#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"

struct Struct_02000c9c_75 {
    char unknown_0_[0xc20];
};

class Struct_ov023_021fc518 {
public:
    unsigned short type_4_;
    unsigned short id_6_;
    unsigned short unknown_8_;
    unsigned short unknown_a_;
    unsigned char unknown_c_;
    char unknown_d_[3];
    const char* unknown_10_;
    void* unknown_14_;
    void* unknown_18_;
    int unknown_1c_;
    Struct_02000c9c_75 unknown_20_[2];
    int unknown_1860_;
    unsigned char unknown_1864_0_ : 1;
    unsigned char unknown_1864_1_ : 1;
    unsigned char unknown_1864_2_ : 1;
    unsigned char unknown_1864_3_ : 1;
    void (**unknown_1868_)(void* script);
    void (**unknown_186c_)(void* script);

    virtual void inline_ov023_021fc518_54(void* arg0);
};

class Struct_ov023_021fc518_3 {
public:
    virtual void inline_ov023_021fc518_55();
    virtual void inline_ov023_021fc518_56();
    virtual void inline_ov023_021fc518_57();
    virtual void inline_ov023_021fc518_58();
    virtual void inline_ov023_021fc518_59();
    virtual void inline_ov023_021fc518_60();
    virtual void inline_ov023_021fc518();
    virtual void inline_ov023_021fc518_2();
    virtual void inline_ov023_021fc518_3();
    virtual void inline_ov023_021fc518_4();
    virtual void inline_ov023_021fc518_5();
    virtual void inline_ov023_021fc518_6();
    virtual void inline_ov023_021fc518_7();
    virtual void inline_ov023_021fc518_8();
    virtual void inline_ov023_021fc518_9();
    virtual void inline_ov023_021fc518_10();
    virtual void inline_ov023_021fc518_11();
    virtual void inline_ov023_021fc518_12();
    virtual void inline_ov023_021fc518_13();
    virtual void inline_ov023_021fc518_14();
    virtual void inline_ov023_021fc518_15();
    virtual void inline_ov023_021fc518_16();
    virtual void inline_ov023_021fc518_17();
    virtual void inline_ov023_021fc518_18();
    virtual void inline_ov023_021fc518_19();
    virtual void inline_ov023_021fc518_20();
    virtual void inline_ov023_021fc518_21();
    virtual void inline_ov023_021fc518_22();
    virtual void inline_ov023_021fc518_23();
    virtual void inline_ov023_021fc518_24();
    virtual void inline_ov023_021fc518_25();
    virtual void inline_ov023_021fc518_26();
    virtual void inline_ov023_021fc518_27();
    virtual void inline_ov023_021fc518_28();
    virtual void inline_ov023_021fc518_29();
    virtual void inline_ov023_021fc518_30();
    virtual void inline_ov023_021fc518_31();
    virtual void inline_ov023_021fc518_32();
    virtual void inline_ov023_021fc518_33();
    virtual void inline_ov023_021fc518_34();
    virtual void inline_ov023_021fc518_35();
    virtual void inline_ov023_021fc518_36();
    virtual void inline_ov023_021fc518_37();
    virtual void inline_ov023_021fc518_38();
    virtual void inline_ov023_021fc518_39();
    virtual void inline_ov023_021fc518_40();
    virtual void inline_ov023_021fc518_41();
    virtual void inline_ov023_021fc518_42();
    virtual void inline_ov023_021fc518_43();
    virtual void inline_ov023_021fc518_44();
    virtual void inline_ov023_021fc518_45();
    virtual void inline_ov023_021fc518_46();
    virtual void inline_ov023_021fc518_47();
    virtual void inline_ov023_021fc518_48();
    virtual void inline_ov023_021fc518_49();
    virtual void inline_ov023_021fc518_50();
    virtual void inline_ov023_021fc518_51();
    virtual void inline_ov023_021fc518_52();
    virtual int inline_ov023_021fc518_53();
};

struct Struct_ov023_021fc518_2 {
    int unknown_0_;
    SafeAllocator unknown_4_;
};

struct MenuObject_ov023_021f6ed8;
struct TextureVRAMArea_0203d028;
struct Camera_0202e5c0;
struct Struct_0202df68;

extern "C" void InitMenuObjectBase_ov023_021f6ed8(MenuObject_ov023_021f6ed8* object);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" Struct_ov023_021fc518_3* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" Struct_ov023_021fc518_2* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void InitCharacterModel_ov023_021e4e8c(void* characterModel);
extern "C" void CreateCharacterModelAllocators_ov023_021e4f64(void* characterModel, SafeAllocator* allocator);
extern "C" void InitCharacterModelTextureArenas_ov023_021e4fd8(void* model);
extern "C" void SetCharacterModelItemTable_ov023_021e6198(void* model, int itemTable);
extern "C" void func_ov023_021e6150(void* arg0, unsigned char arg1);
extern "C" void SetCharacterModelFacing_ov023_021e60e0(void* characterModel, unsigned int angle);
extern "C" void func_ov023_021fc71c(void* arg0, int arg1, int arg2);
extern "C" char* GetFollowCamera_020100f8(char* gameState);
extern "C" void SetCameraEye_0202e5c0(Camera_0202e5c0* camera, int x, int y, int z);
extern "C" void SetCameraTarget_0202e5c8(unsigned char* camera, int x, int y, int z);
extern "C" int GetCameraFieldOfView_0202e9ec(void* camera);
extern "C" void SetCameraFieldOfView_0202e9a4(Struct_0202df68* camera, int halfAngle);
extern "C" void DisableCameraFollow_020a27a0(void* camera);

// USA: func_ov023_021fc518
extern "C" ARM int func_ov023_021fc518(Struct_ov023_021fc518* arg0, void* arg1, int arg2, int arg3, int arg4, int arg5) {
    InitMenuObjectBase_ov023_021f6ed8((MenuObject_ov023_021f6ed8*)arg0);
    arg0->type_4_ = 5;
    arg0->id_6_ = arg2;
    arg0->unknown_8_ = arg3;
    arg0->unknown_a_ = 0;
    arg0->unknown_10_ = NULL;
    arg0->unknown_1864_0_ = 0;
    arg0->unknown_1860_ = 0;
    arg0->unknown_1864_3_ = 0;
    arg0->unknown_1864_1_ = 0;
    arg0->unknown_1864_2_ = 0;
    arg0->unknown_1868_ = NULL;
    arg0->unknown_186c_ = NULL;

    Struct_ov023_021fc518_3* var0 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg1), arg4);
    Struct_ov023_021fc518_2* var1 = func_ov011_021845f8(arg1, arg3);
    int var2 = var0->inline_ov023_021fc518_53();

#if defined(jpn)
    char* var3 = (char*)GetGameResources() + 0x27c;
#else
    char* var3 = GetGameResources()->unknown_2cc_;
#endif
    ((TextureArena*)((TextureVRAMArea_0203d028*)var3))->Reset();
    ((TextureArena*)(var3))->Restore();
    for (int var4 = 0; var4 < 2; var4++) {
        InitCharacterModel_ov023_021e4e8c(&arg0->unknown_20_[var4]);
        CreateCharacterModelAllocators_ov023_021e4f64(&arg0->unknown_20_[var4], &var1->unknown_4_);
        InitCharacterModelTextureArenas_ov023_021e4fd8(&arg0->unknown_20_[var4]);
        SetCharacterModelItemTable_ov023_021e6198(&arg0->unknown_20_[var4], var2);
        func_ov023_021e6150(&arg0->unknown_20_[var4], 1);
    }
    ((TextureArena*)(var3))->Save();

    SetCharacterModelFacing_ov023_021e60e0(&arg0->unknown_20_[0], 0x1eb);
    SetCharacterModelFacing_ov023_021e60e0(&arg0->unknown_20_[1], 0x1eb);
    if (arg5 >= 0)
        func_ov023_021fc71c(arg0, arg5, 0);

    char* var5 = GetFollowCamera_020100f8((char*)GameState::GetInstance());
    SetCameraEye_0202e5c0((Camera_0202e5c0*)var5, 0xb666, 0xb800, 0x42ccc);
    SetCameraTarget_0202e5c8((unsigned char*)var5, 0xb666, 0xb800, 0);
    arg0->unknown_1860_ = GetCameraFieldOfView_0202e9ec(var5);
    SetCameraFieldOfView_0202e9a4((Struct_0202df68*)var5, 0xf000);
    DisableCameraFollow_020a27a0(var5);
    return 1;
}
