/**
 * Pattern.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "TIPattern.hxx"
#include "Pattern.h"
#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>
#include <dev/UTLPropertyManager.h>
#include <tester_config.h>
#include "UTL_OA_Pattern.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<PATTERN_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<PatternServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<PATTERN_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_TIPattern(name.c_str());
        }

        PatternServantImpl::PatternServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
