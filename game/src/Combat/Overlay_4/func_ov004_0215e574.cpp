#include <globaldefs.h>
#include <NitroSDK/Matrix.h>

class Struct_ov004_0215e574 {
public:
    virtual void inline_ov004_0215e574(); virtual void inline_ov004_0215e574_2(); virtual void inline_ov004_0215e574_3(); virtual void inline_ov004_0215e574_4();
    virtual void inline_ov004_0215e574_5(); virtual void inline_ov004_0215e574_6(); virtual void inline_ov004_0215e574_7();
    virtual void inline_ov004_0215e574_8(const Vector3i& arg0);
    virtual Vector3i inline_ov004_0215e574_9();
};

extern "C" int GetMenuTextLabelWidth_ov004_0215e4e8(void* menu, int id);
extern "C" Struct_ov004_0215e574* FindMenuObject_ov004_0215e47c(void* menu, int id);

// USA: CenterMenuTextLabel_ov004_0215e574
extern "C" ARM void CenterMenuTextLabel_ov004_0215e574(void* menu, int id, int width, int x) {
    int textWidth = GetMenuTextLabelWidth_ov004_0215e4e8(menu, (short)id);
    Struct_ov004_0215e574* label = FindMenuObject_ov004_0215e47c(menu, id);
    if (!label) return;
    Vector3i position;
    const Vector3i& currentPosition = label->inline_ov004_0215e574_9();
    position = currentPosition;
    position.x = (x + ((width - textWidth) >> 1)) << 12;
    label->inline_ov004_0215e574_8(position);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
