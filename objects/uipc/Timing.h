/**
 * Timing.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/TimingInterface.h"
#include "client_lib/Common.h"

class EVO_TimeSet;

namespace LTXC
{
    namespace ObjectAccess
    {
        class TimingServantImpl : virtual public LTXC::ObjectAccess::UipcTimingServant, virtual public ObjectServantImpl
        {
        public:
            TimingServantImpl(BaseSymbol * ptr);
            virtual ~TimingServantImpl() {}

        };
    }
}
