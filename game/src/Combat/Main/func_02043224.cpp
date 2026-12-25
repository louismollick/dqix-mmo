#include <globaldefs.h>


enum { Enum_02043224_6624 = 0x19e0, Enum_02043224_7712 = 0x1e20, Enum_02043224_2352 = 0x930, Enum_02043224_2324 = 0x914, Enum_02043224_6577 = 0x19b1, Enum_02043224_6200 = 0x1838, Enum_02043224_6204 = 0x183c, Enum_02043224_6604 = 0x19cc, Enum_02043224_2484 = 0x9b4, Enum_02043224_2488 = 0x9b8, Enum_02043224_6072 = 0x17b8, Enum_02043224_0 = 0 };


struct Struct_0204166c;
extern "C" void func_020416c0(struct Struct_0204166c* arg0);

extern "C" void CloseMessageWindow_02043124(void* window);

struct Struct_020430b0;
extern "C" void func_02043110(struct Struct_020430b0* arg0);

// USA: ClearMessageWindowContents_02043224
extern "C" ARM void ClearMessageWindowContents_02043224(char* window) {
    *(unsigned char*)(window + Enum_02043224_6604) = 0;
    *(int*)(window + Enum_02043224_2484) = Enum_02043224_0;

    for (int i = Enum_02043224_0; i < 0x80; i++) {
        func_020416c0((struct Struct_0204166c*)(window + Enum_02043224_2488 + i * 0x1c));
        *(unsigned char*)(window + i + Enum_02043224_6072) = 0;
    }

    CloseMessageWindow_02043124(window);
    func_02043110((struct Struct_020430b0*)(window + Enum_02043224_6624));
    *(int*)(window + Enum_02043224_7712) = (int)(window + Enum_02043224_2352);
    func_02043110((struct Struct_020430b0*)(window + Enum_02043224_6624));
    *(int*)(window + Enum_02043224_7712) = (int)(window + Enum_02043224_2324);
    *(unsigned char*)(window + Enum_02043224_6577) = 0;
    *(int*)(window + Enum_02043224_6200) = -1;
    *(int*)(window + Enum_02043224_6204) = 0;
}
