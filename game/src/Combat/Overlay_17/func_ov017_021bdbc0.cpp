#include <globaldefs.h>
#if defined(jpn)
#define REGION_FIELD 0x114
#else
#define REGION_FIELD 0x334
#endif

struct Struct_ov017_021bdbc0 { char unknown_0_[REGION_FIELD]; int pWingsObject_334_; };

// USA: GetWingsObject_ov017_021bdbc0
extern "C" ARM int GetWingsObject_ov017_021bdbc0(unsigned char* gameResources) {
	Struct_ov017_021bdbc0* wingsBase = (Struct_ov017_021bdbc0*)(gameResources + 0x4000);
	return wingsBase->pWingsObject_334_;
}
