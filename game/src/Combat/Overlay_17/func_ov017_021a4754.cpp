#include <globaldefs.h>
#include "NitroSDK/Matrix.h"

struct Struct_ov009_0218aa28 { int unknown_0_, unknown_4_, unknown_8_; };
extern "C" short GetAngleToTarget_ov017_021a4700(struct Struct_ov009_0218aa28* position, int facing, struct Struct_ov009_0218aa28* targetPosition);
int fix32abs(int x);

// USA: GetAbsoluteAngleToTarget_ov017_021a4754
extern "C" ARM short GetAbsoluteAngleToTarget_ov017_021a4754(Vector3fix* position, int facing, Vector3fix* targetPosition) {
	struct Struct_ov009_0218aa28* var0 = (struct Struct_ov009_0218aa28*)position;
	struct Struct_ov009_0218aa28* var1 = (struct Struct_ov009_0218aa28*)targetPosition;
	return (short)fix32abs(GetAngleToTarget_ov017_021a4700(var0, facing, var1));
}
