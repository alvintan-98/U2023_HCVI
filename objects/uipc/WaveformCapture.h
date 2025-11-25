/**
 * WaveformCapture.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/WaveformCaptureInterface.h"
#include "client_lib/Common.h"

class EVW_WFCapture;

namespace LTXC
{
    namespace ObjectAccess
    {
        class WaveformCaptureServantImpl : virtual public LTXC::ObjectAccess::UipcWaveformCaptureServant, virtual public ObjectServantImpl
        {
        public:
            WaveformCaptureServantImpl(BaseSymbol * ptr);
            virtual ~WaveformCaptureServantImpl() {}

        };
    }
}
