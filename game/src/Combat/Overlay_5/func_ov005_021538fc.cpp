#include <globaldefs.h>
#include <Graphics/Vector.h>

static inline fix32_t inline_02061c04_5(fix32_t arg0, fix32_t arg1) {
    long long var0 = (long long)arg0 * arg1;
    return (fix32_t)((var0 + 0x800) >> 12);
}

// USA: EaseTowardTarget_ov005_021538fc
extern "C" ARM void EaseTowardTarget_ov005_021538fc(void* frame, fix32_t* target, fix32_t* value, fix32_t step, fix32_t snapDistance) {
    fix32_t difference = *target - *value;
    if (fix32abs(difference) < snapDistance) {
        *value = *target;
        return;
    }
    *value += inline_02061c04_5(difference, step);
}
