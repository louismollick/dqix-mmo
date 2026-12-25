#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov023_021d9988 {
	char unknown_0_[0x124];
	char partyOrder_124_[4];
	unsigned char partyOrderCount_128_;
};

// USA: SetResultPanelPartyOrder_ov023_021d9988
extern "C" ARM void SetResultPanelPartyOrder_ov023_021d9988(struct Struct_ov023_021d9988 *resultPanel, void *partyOrder, unsigned int partyOrderCount) {
	memcpy(resultPanel->partyOrder_124_, partyOrder, partyOrderCount);
	resultPanel->partyOrderCount_128_ = (unsigned char)partyOrderCount;
}
