/**
 * PinType.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/PinTypeInterface.h"
#include "client_lib/Common.h"

namespace UTL { class PinType; }
class EVO_PinType;

namespace LTXC
{
    namespace ObjectAccess
    {
        class PinTypeServantImpl : virtual public LTXC::ObjectAccess::UipcPinTypeServant, virtual public ObjectServantImpl
        {
        public:
            PinTypeServantImpl(BaseSymbol * ptr);
            virtual ~PinTypeServantImpl() {}
        };
    }
}
