#ifndef UTL_SERMAPSTRUCT_H
#define UTL_SERMAPSTRUCT_H
#include <dev/PinSupport.h>

typedef std::vector<int> IndexArray;
struct LoopDataStruct {
    UTL::Sites ActiveSites;
    IndexArray ActiveGroupIndices;
    IndexArray ActivePinIndices;
    UTL::PinML ActivePins;
    utl_IPinML PinFilter;
    LoopDataStruct() : PinFilter(), ActivePins() {
        ActiveSites = UTL::NO_SITES;
        ActiveGroupIndices.clear();
        ActivePinIndices.clear();
    }
    ~LoopDataStruct() { 
         ActiveGroupIndices.clear();
         ActivePinIndices.clear();
    }
};
#endif
