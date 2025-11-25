/**
 * PatternDebug.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "PatternDebug.h"
#include "PatternDebug.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<PATTERN_DEBUG_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<PatternDebugServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<PATTERN_DEBUG_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_PatternDebug(name.c_str());
        }

        PatternDebugServantImpl::PatternDebugServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
      
        EVO_PatternDebug * PatternDebugServantImpl::GetPatternDebug()
        {
            EVO_PatternDebug * patternDebug = static_cast<EVO_PatternDebug*>(getBaseSymbol());
            if (!patternDebug)
                throw std::runtime_error("Invalid object");
            return patternDebug;
        }
    }
}
