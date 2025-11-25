/**
 * FunctionCall.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "FunctionCall.h"
#include "UTL_OA_FunctionCall.h"
#include "UTL_FunctionCall.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<FUNCTION_CALL_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<FunctionCallServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<FUNCTION_CALL_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UTL_FunctionCall(name.c_str());
        }

        FunctionCallServantImpl::FunctionCallServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
        UTL_FunctionCall * FunctionCallServantImpl::GetUTL_FunctionCall()
        {
            UTL_FunctionCall * functionCall = static_cast<UTL_FunctionCall*>(getBaseSymbol());
            if (!functionCall)
                throw std::runtime_error("Invalid object");
            return functionCall;
        }
    }
}
