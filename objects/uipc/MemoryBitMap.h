/**
 * MemoryBitMap.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/MemoryBitMapInterface.h"
#include "client_lib/Common.h"

namespace UTL { class BitMap; }
class EV_BitMapContainer;

namespace LTXC
{
    namespace ObjectAccess
    {
        class MemoryBitMapServantImpl : virtual public LTXC::ObjectAccess::UipcMemoryBitMapServant, virtual public ObjectServantImpl
        {
        public:
            MemoryBitMapServantImpl(BaseSymbol * ptr);
            virtual ~MemoryBitMapServantImpl() {}

        };
    }
}
