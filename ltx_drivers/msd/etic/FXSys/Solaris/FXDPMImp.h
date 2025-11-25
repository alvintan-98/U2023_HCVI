#ifndef FXDPMIMP_H
#define FXDPMIMP_H

// This file defines DPM memory manager class for Unix platform (with enVision)

#include "FXDPM.h"
#include "msd/etic/FXSys/FXConst.h"
#include <map>
using std::map;

typedef int32 PidType;
typedef map<address_t, PidType> PidMap;

class FXDPMSolaris: public FXDPM {  
public:
    FXDPMSolaris();
    virtual const address_t Alloc(process_t process, address_t size, address_t module=0);
    virtual void Free(process_t process, address_t ptr);
private:
    PidMap m_pidMap;
};



#endif //FXDPMIMP_H
