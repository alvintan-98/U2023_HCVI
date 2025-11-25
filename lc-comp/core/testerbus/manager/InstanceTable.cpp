/*************************************************************************\    
* (c) Copyright 2011-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "InstanceTable.h" // First include to assure can complie standalone
#include "cosmlib/exception/Exceptions.h"

using namespace LTXC;
using Core::TesterBus::InstanceTable;

//---------------------------------------------------------------------------------------
InstanceTable::InstanceTable():
    _isInstancing(false), _instanceId(-1)
{
}

InstanceTable::~InstanceTable()
{
}

InstanceTable &InstanceTable::Reference()
{
    static InstanceTable *self(new InstanceTable);
    return *self;
}

void InstanceTable::defineSetup(int id, const InstanceTable::SlotBusTable &act, const InstanceTable::SlotBusTable &shr)
{
    if (id < 0) return;
    if (_instanceId < 0) {
        unsigned anyBus(0);
        unsigned idx(0);
        while(_activeTbl.size() < act.size()) _activeTbl.push_back(0);
        for(idx = 0; idx < act.size(); ++idx)
            anyBus |= (_activeTbl[idx] = act[idx]);
        for(; idx < _activeTbl.size(); ++idx)
            _activeTbl[idx] = 0;
        
        while(_sharedTbl.size() < shr.size()) _sharedTbl.push_back(0);
        for(idx = 0; idx < shr.size(); ++idx)
            _sharedTbl[idx] = shr[idx];
        for(; idx < _sharedTbl.size(); ++idx)
            _sharedTbl[idx] = 0;
        
        _isInstancing = anyBus != 0;
        if (_isInstancing) _instanceId = id;
    }
    else
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "TesterBus::InstanceTable::defineSetup setup already established", 
                     "re-definition not allowed");
}

bool InstanceTable::isSlotActive(unsigned slot) const
{
    return !isActive() ? true // All slots active if not instancing.
        : (slot < _activeTbl.size()) ? _activeTbl[slot] != 0 : false;
}

bool InstanceTable::isBusActive(unsigned slot, unsigned busId) const
{
    return !isActive() ? true // All slots active if not instancing.
        : (slot < _activeTbl.size()) ? (_activeTbl[slot] & (1 << busId)) != 0 : false;
}

bool InstanceTable::isSlotShared(unsigned slot) const
{ 
    return !isActive() ? false // Nothing shared if not instancing.
        : (slot < _sharedTbl.size()) ? (_sharedTbl[slot] != 0) : false;
}

bool InstanceTable::isBusShared(unsigned slot, unsigned busId) const
{
    return !isActive() ? false // Nothing shared if not instancing.
        : (slot < _sharedTbl.size()) ? ((_sharedTbl[slot] & (1 << busId)) != 0) : false;
}

unsigned InstanceTable::getBusMask(unsigned slot) const
{
    if (!isActive()) return 0xffffffff; // All bus's are active for process if Instancing is disabled.

    unsigned msk(0);
    if (slot < _activeTbl.size()) msk |= _activeTbl[slot];
    if (slot < _sharedTbl.size()) msk |= _sharedTbl[slot];
    return msk; // Return combo of active and shared bus (segments) for this slot.
}

//---------------------------------------------------------------------------------------
void InstanceTable::displayConfig(std::ostream &ost) const
{
    if(isActive()) {
        Cosmos::BitMask actSlots, shrSlots, prtSlots;
        for(int i((int)_activeTbl.size()); --i >= 0; )
            if      (_activeTbl[i] == 0xff) actSlots += i;
            else if (_activeTbl[i] != 0) prtSlots += i;

        for(int i((int)_sharedTbl.size()); --i >= 0; )
            if (_sharedTbl[i] != 0) shrSlots += i;

        ost<<"TesterBus::InstanceTable: Activated: Id="<<_instanceId;
        if (actSlots.any()) ost<<", activeSlots="<<actSlots;
        if (prtSlots.any()) ost<<", partialSlots="<<prtSlots;
        if (shrSlots.any()) ost<<", sharedSlots="<<shrSlots;
        ost<<std::endl;
    }
    else
        ost<<"TesterBus::InstanceTable: Instancing not activated."<<std::endl;
}

//---------------------------------------------------------------------------------------
