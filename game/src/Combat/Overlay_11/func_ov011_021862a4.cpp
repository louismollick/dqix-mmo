#include <globaldefs.h>

struct ScriptValue_ov011_02184c30 {
    int type_0_;
    union { int unknown_0_; float unknown1_0_; } value_4_;
};
extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);

typedef int (*Type_ov011_021862a4)(int, int, int, int, int);
typedef int (*Type_ov011_021862a4_2)(int, int, int, int);

struct Struct_ov011_021862a4 { void* setters_0_[4]; };
struct Struct_ov011_02188914 { struct Struct_ov011_021862a4 engines_0_[2]; };
extern struct Struct_ov011_02188914 gSetBGControlProcs_ov011_02188914;

// USA: SetBGControl_ov011_021862a4
extern "C" ARM int SetBGControl_ov011_021862a4(struct ScriptValue_ov011_02184c30* params) {
    int engine = func_ov011_02184c30(&params[0]);
    int bgIndex = func_ov011_02184c30(&params[1]);
    int screenSize = func_ov011_02184c30(&params[2]);
    int colorMode = func_ov011_02184c30(&params[3]);
    int screenBase = func_ov011_02184c30(&params[4]);
    int characterBase = func_ov011_02184c30(&params[5]);
    int extPaletteSlot = func_ov011_02184c30(&params[6]);

    struct Struct_ov011_02188914 controlSetters = gSetBGControlProcs_ov011_02188914;
    void* setter = controlSetters.engines_0_[engine].setters_0_[bgIndex];
    if (bgIndex < 2) {
        ((Type_ov011_021862a4)setter)(screenSize, colorMode, screenBase, characterBase, extPaletteSlot);
    } else {
        ((Type_ov011_021862a4_2)setter)(screenSize, colorMode, screenBase, characterBase);
    }
    return 1;
}
