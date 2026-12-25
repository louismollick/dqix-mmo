#include "Filesystem/GPCImplementationDetails.h"

template<> char VersionedGPCSignature<1>::bytes[] = "GPC1";
template<> char VersionedGPCSignature<0>::bytes[] = "GPC0";
template<> char VersionedGPCSignature<2>::bytes[] = "GPC2";