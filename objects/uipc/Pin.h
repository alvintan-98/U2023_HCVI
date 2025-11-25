/**
 * Pin.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/PinInterface.h"
#include "client_lib/Common.h"

class EVO_Pin;

namespace LTXC
{
    namespace ObjectAccess
    {
        class PinServantImpl : virtual public LTXC::ObjectAccess::UipcPinServant, virtual public ObjectServantImpl
        {
        public:
            PinServantImpl(BaseSymbol * ptr);
            virtual ~PinServantImpl() {}

        };
    }
}
