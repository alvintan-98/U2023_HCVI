/**
 * ExternalRef.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/ExternalRefInterface.h"
#include "client_lib/Common.h"

class EVO_ExternalRef;

namespace LTXC
{
    namespace ObjectAccess
    {
        class ExternalRefServantImpl : virtual public LTXC::ObjectAccess::UipcExternalRefServant, virtual public ObjectServantImpl
        {
        public:
            ExternalRefServantImpl(BaseSymbol * ptr);
            virtual ~ExternalRefServantImpl() {}

        };
    }
}
