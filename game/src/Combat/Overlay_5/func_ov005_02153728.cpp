#include <globaldefs.h>
#include <Graphics/Vector.h>

extern "C" void EaseTowardTarget_ov005_021538fc(void* frame, fix32_t* target, fix32_t* value, fix32_t step, fix32_t snapDistance);

struct Struct_ov005_02153728 {
    char unknown_0_[0x18];
    fix32_t targets_18_[4];
    fix32_t values_28_[4];
};

// USA: UpdateSelectionFrame_ov005_02153728
extern "C" ARM void UpdateSelectionFrame_ov005_02153728(Struct_ov005_02153728* frame, int stepScale) {
    if (stepScale == 0) { stepScale = 1; }
    fix32_t step = stepScale * 0xb33;
    fix32_t snapDistance = stepScale * 0xccc;
    EaseTowardTarget_ov005_021538fc(frame, &frame->targets_18_[0], &frame->values_28_[0], step, snapDistance);
    EaseTowardTarget_ov005_021538fc(frame, &frame->targets_18_[1], &frame->values_28_[1], step, snapDistance);
    EaseTowardTarget_ov005_021538fc(frame, &frame->targets_18_[2], &frame->values_28_[2], step, snapDistance);
    EaseTowardTarget_ov005_021538fc(frame, &frame->targets_18_[3], &frame->values_28_[3], step, snapDistance);
}
