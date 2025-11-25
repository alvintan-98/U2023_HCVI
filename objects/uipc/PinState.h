/**
 * PinState.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/PinStateInterface.h"
#include "client_lib/Common.h"

class EVO_PinState;

namespace LTXC
{
    namespace ObjectAccess
    {
        class PinStateServantImpl : virtual public LTXC::ObjectAccess::UipcPinStateServant, virtual public ObjectServantImpl
        {
        public:
            PinStateServantImpl(BaseSymbol * ptr);
            virtual ~PinStateServantImpl() {}

        };
    }
}
