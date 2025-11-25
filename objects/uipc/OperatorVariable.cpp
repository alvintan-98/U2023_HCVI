/**
 * OperatorVariable.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "OperatorVariable.h"
#include "UTL_OA_OpVar.h"
#include "EVO_Option.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<OPERATOR_VARIABLE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<OperatorVariableServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<OPERATOR_VARIABLE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_Option(name.c_str());
        }

        OperatorVariableServantImpl::OperatorVariableServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
    }
}
