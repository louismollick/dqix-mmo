#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "NitroSDK/Graphics3D/RenderConfig.h"

// USA: SetRenderConfigView_ov017_02196048
extern "C" ARM void SetRenderConfigView_ov017_02196048(int* eyePosition, int* upDirection, int* targetPosition) {
	g_nitro3DRenderConfig.eyeVector = *(Vector3i*)eyePosition;
	g_nitro3DRenderConfig.upVector = *(Vector3i*)upDirection;
	g_nitro3DRenderConfig.targetVector = *(Vector3i*)targetPosition;
	Mat4x3_WriteViewMatrix((Vector3i*)eyePosition, (Vector3i*)upDirection, (Vector3i*)targetPosition, &g_nitro3DRenderConfig.viewMatrix);
	g_nitro3DRenderConfig.flags &= ~0xe8;
}
