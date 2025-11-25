/**
 * Mask.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "Mask.h"
#include "UTL_OA_Mask.h"
#include "EVO_Mask.hxx"
#include "EVO_Spec.hxx"
#include <fstream>


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<MASK_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<MaskServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<MASK_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_Mask(name.c_str());
        }

        MaskServantImpl::MaskServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
        LTXC::ObjectAccess::AllMaskData MaskServantImpl::GetData(GetDataContext const & context)
        {
            LTXC::ObjectAccess::AllMaskData data = LTXC::ObjectAccess::AllMaskData();
            return data;
        }

        ObjectData MaskServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);
            
            EVO_Mask * ptr = GetMask();

            EVO_Mask * clone = new(BASE_SHMINFO) EVO_Mask(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");
            return data->first;
        }

        EVO_Mask * MaskServantImpl::GetMask()
        {
            EVO_Mask * mask = static_cast<EVO_Mask*>(getBaseSymbol());
            if (!mask)
                throw std::runtime_error("Invalid object");
            return mask;
        }

        std::string MaskServantImpl::GetSpecName()
        {
            ShmSemaphore sem;
            EVO_Mask *pMask = GetMask();
            SetProcessTypeAsUI ui;
            if(pMask->NumberOfSpecs())
            {
                const EVO_Spec *pSpec = pMask->GetSpec(0);
                if(pSpec)
                {
                    if(pSpec->GetName())
                    {
                        return std::string(pSpec->GetName());
                    }
                }
            }
            return "";
        }
    }
}
