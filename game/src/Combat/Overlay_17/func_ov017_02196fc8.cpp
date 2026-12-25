#include <globaldefs.h>
#include "World/Object3D.h"
#include "GameState/GameState.h"
struct GameObject;

struct Struct_02077788_2;
extern "C" int GetFieldMonsterSize_02077a20(struct Struct_02077788_2* monster);

int fix32abs(int x);

// USA: AreObjectsTouching_ov017_02196fc8
extern "C" ARM int AreObjectsTouching_ov017_02196fc8(GameObject* object, GameObject* other, int margin) {
	unsigned char* var0 = (unsigned char*)other;
	int radius = object->obj3D_.GetRadius();
	int otherHalfSize;

	if (other->obj3D_.unknown_0_ & 0x20) {
		int scaleX = other->obj3D_.GetScale().x * 15;
		int halfSize = GetFieldMonsterSize_02077a20((struct Struct_02077788_2*)var0) >> 1;
		otherHalfSize = (int)(((long long)halfSize * scaleX + 0x800) >> 12);
	} else {
		otherHalfSize = other->obj3D_.GetRadius() >> 1;
	}

	int reach = margin + (otherHalfSize + (radius >> 1));

	if (reach < fix32abs(object->obj3D_.position_.x - other->obj3D_.position_.x)) return 0;
	if (reach < fix32abs(object->obj3D_.position_.z - other->obj3D_.position_.z)) return 0;

	int distance = Vector3fix_Distance(&object->obj3D_.position_, &other->obj3D_.position_);
	if (reach < distance) return 0;

	return distance != 0;
}
