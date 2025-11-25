/**
 * MixedSignalDigital.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "MixedSignalDigital.h"
//#include "EV_DigitalBase.hxx"
#include "EVO_Msd.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<MIXED_SIGNAL_DIGITAL_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<MixedSignalDigitalServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<MIXED_SIGNAL_DIGITAL_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_MSD(name.c_str());
        }

        MixedSignalDigitalServantImpl::MixedSignalDigitalServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
