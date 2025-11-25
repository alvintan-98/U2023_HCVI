/**
 * Timing.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "Timing.h"
#include "UnisonVars.h"
#include "TimeSet.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<TIMING_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<TimingServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<TIMING_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_TimeSet(name.c_str());
        }

        TimingServantImpl::TimingServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
