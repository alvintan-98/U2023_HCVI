/**
 * MixedSignalDigital.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/MixedSignalDigitalInterface.h"
#include "client_lib/Common.h"

class EVO_MSD;

namespace LTXC
{
    namespace ObjectAccess
    {
        class MixedSignalDigitalServantImpl : virtual public LTXC::ObjectAccess::UipcMixedSignalDigitalServant, virtual public ObjectServantImpl
        {
        public:
            MixedSignalDigitalServantImpl(BaseSymbol * ptr);
            virtual ~MixedSignalDigitalServantImpl() {}

        };
    }
}
