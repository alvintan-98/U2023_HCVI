#ifndef _REG_SIM_PROPAGATION_CLASSES_H_
#define _REG_SIM_PROPAGATION_CLASSES_H_

#include "map"
#include "CSCRegSimManager.h"

class Propagate_VMC_PVL_STREAM : public IPropagate
{
public:
    Propagate_VMC_PVL_STREAM();
    bool propagate( csc::UINT32 addr, PropagationArguments* pArgs );
};

#endif //_REG_SIM_PROPAGATION_CLASSES_H_
