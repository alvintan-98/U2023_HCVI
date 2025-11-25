/**
 * WaveformCapture.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "WaveformCapture.h"
#include "WFCapture.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<WAVEFORM_CAPTURE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<WaveformCaptureServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<WAVEFORM_CAPTURE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVW_WFCapture(name.c_str());
        }

        WaveformCaptureServantImpl::WaveformCaptureServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
      
    }
}
