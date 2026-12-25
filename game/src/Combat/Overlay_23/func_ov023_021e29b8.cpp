#include <globaldefs.h>

struct Struct_ov023_021e29b8 {
	char unknown_0_[2];
	unsigned char type_2_;
};

extern "C" struct Struct_ov023_021e29b8 *FindLayoutGroupFirstElement_ov023_021e2418(void *layout, int groupId);

// USA: SetLayoutGroupElementType_ov023_021e29b8
extern "C" ARM void SetLayoutGroupElementType_ov023_021e29b8(void *layout, int groupId, unsigned char type) {
	struct Struct_ov023_021e29b8 *element = FindLayoutGroupFirstElement_ov023_021e2418(layout, groupId);
	if (element != NULL) {
		element->type_2_ = type;
	}
}
