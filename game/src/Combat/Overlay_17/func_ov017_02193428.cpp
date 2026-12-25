#include <globaldefs.h>

extern "C" void UpdateGameObjectCollision_ov017_0219344c(void*, void*, int, int, int, int);

// USA: UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428
extern "C" ARM void UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(void* object, void* isWallAttributeUpdateEnabled) {
	UpdateGameObjectCollision_ov017_0219344c(object, isWallAttributeUpdateEnabled, 0, 0, 0, 0);
}
