/**
 * GDT.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/GDTInterface.h"
#include "client_lib/Common.h"

class EVO_GDT;

namespace LTXC
{
    namespace ObjectAccess
    {
        class GDTServantImpl : virtual public LTXC::ObjectAccess::UipcGDTServant, virtual public ObjectServantImpl
        {
        public:
            GDTServantImpl(BaseSymbol * ptr);
            virtual ~GDTServantImpl() {}
        };
    }
}
