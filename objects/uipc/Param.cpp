/**
 * Param.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "Param.h"
#include "UTL_OA_Parameter.h"
#include "EVO_Parameter.hxx"
#include "EVO_Spec.hxx"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<PARAM_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<ParamServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<PARAM_OBJECT>::CreateObject(std::string const & name)
        {
            //return new(BASE_SHMINFO) EVO_Parameter(name.c_str());
	    throw std::runtime_error("Param can not be created through UIPC");
        }

        ParamServantImpl::ParamServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
        EVO_Parameter * ParamServantImpl::GetParam()
        {
            EVO_Parameter * param = static_cast<EVO_Parameter*>(getBaseSymbol());
            if (!param)
                throw std::runtime_error("Invalid object");
            return param;
        }

        std::string ParamServantImpl::GetSpecName()
        {
            ShmSemaphore sem;
            EVO_Parameter *pParam = GetParam();
            SetProcessTypeAsUI ui;
            EVO_Spec *pSpec = pParam->GetParentSpec();
            if(pSpec)
            {
                if(pSpec->GetName())
                {
                    return std::string(pSpec->GetName());
                }
            }
            return "";
        }
    }
}
