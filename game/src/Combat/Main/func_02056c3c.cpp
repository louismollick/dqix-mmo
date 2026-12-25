#include <globaldefs.h>

#include "Combat/DistanceSort.h"

extern "C" int _fls(int arg0, int arg1);
extern "C" int _fgr(int arg0, int arg1);

// USA: SortParticlesByDistance_02056c3c
extern "C" ARM void SortParticlesByDistance_02056c3c(void* emitter, struct Struct_02056c3c* distanceEntries, const int first, const int last) {
    int left = first;
    int right = last;
    int pivotDistance = distanceEntries[left].distanceBits_4_;
    for (;;) {
        while (_fls(distanceEntries[left].distanceBits_4_, pivotDistance)) {
            left++;
        }
        while (_fgr(distanceEntries[right].distanceBits_4_, pivotDistance)) {
            right--;
        }
        if (left >= right) {
            break;
        }
        int leftDistance = distanceEntries[left].distanceBits_4_;
        void* leftParticle = distanceEntries[left].pParticle_0_;
        distanceEntries[left].distanceBits_4_ = distanceEntries[right].distanceBits_4_;
        distanceEntries[left].pParticle_0_ = distanceEntries[right].pParticle_0_;
        distanceEntries[right].distanceBits_4_ = leftDistance;
        distanceEntries[right].pParticle_0_ = leftParticle;
        left++;
        right--;
    }
    if (first < left - 1) {
        SortParticlesByDistance_02056c3c(emitter, distanceEntries, first, left - 1);
    }
    if (right + 1 >= last) {
        return;
    }
    SortParticlesByDistance_02056c3c(emitter, distanceEntries, right + 1, last);
}
