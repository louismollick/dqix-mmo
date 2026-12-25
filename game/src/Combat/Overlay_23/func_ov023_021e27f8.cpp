#include <globaldefs.h>

struct Struct_ov023_021e27f8 {
	unsigned short unknown_0_;
	unsigned short elementCount_2_;
	short* pElementIds_4_;
};

struct Struct_ov023_021e257c_3 {
	int unknown_0_[2];
	struct Struct_ov023_021e27f8* pGroups_8_;
	int unknown_c_[2];
	unsigned short groupCount_14_;
};

// USA: FindLayoutElementGroup_ov023_021e27f8
extern "C" ARM void* FindLayoutElementGroup_ov023_021e27f8(struct Struct_ov023_021e257c_3* layout, int elementId) {
	struct Struct_ov023_021e27f8* groups = layout->pGroups_8_;
	unsigned short groupCount = layout->groupCount_14_;
	unsigned short i;
	for (i = 0; i < groupCount; i++) {
		struct Struct_ov023_021e27f8* group = (struct Struct_ov023_021e27f8*)((char*)groups + i * 0x18);
		unsigned short elementCount = group->elementCount_2_;
		unsigned short j;
		for (j = 0; j < elementCount; j++) {
			if (group->pElementIds_4_[j] == elementId) return group;
		}
	}
	return NULL;
}
