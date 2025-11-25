/**
 * Bin.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <string>
#include "Bin.h"
#include "UTL_OA_Bin.h"
#include "Bin.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<BIN_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<BinServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<BIN_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_Bin(name.c_str());
        }

        BinServantImpl::BinServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {
        }
        
        ObjectData BinServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);

            auto * ptr   = GetEVO_Bin();
            auto * clone = new(BASE_SHMINFO) EVO_Bin(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");

            return data->first;
        }
        
	UTL::Bin & BinServantImpl::Get()
        {
            return cast<UTL::Bin>();
        }

        EVO_Bin * BinServantImpl::GetEVO_Bin()
        {
            EVO_Bin * bin = static_cast<EVO_Bin*>(getBaseSymbol());
            if (!bin)
                throw std::runtime_error("Invalid object");
            return bin;
        }

         
        AllBinData BinServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetEVO_Bin();
            auto & obj = Get();

            AllBinData ret = AllBinData();

            ret.Name          = obj.GetName().operator const char *();
            ret.Comment       = ptr->GetComment() ? : "";
            ret.SwBin         = ptr->GetSoftBinNumber();
            ret.Count         = ptr->GetCount();
            ret.MaxCount      = ptr->GetMaxCount();
            ret.BinType       = (ptr->GetBinType() == EVB_PASS);
            ret.OverFlow      = ptr->GetOverFlow();
            ret.ColorMapIndex = ptr->GetXColorMapIndex();
            ret.TransactionId = ptr->GetTransactionId();

            return ret;
        }

        void BinServantImpl::SetComment(const std::string &Comment)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * bin = GetEVO_Bin();
            SetProcessTypeAsUI ui;
            bin->PutComment(Comment.c_str());
        }

        void BinServantImpl::SetSwBin(int32_t BinNum)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * bin = GetEVO_Bin();
            SetProcessTypeAsUI ui;
            bin->PutSoftBinNumber(BinNum);
        }

        void BinServantImpl::SetMaxCount(int32_t Count)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * bin = GetEVO_Bin();
            SetProcessTypeAsUI ui;
            bin->PutMaxCount(Count);
        }

        void BinServantImpl::SetBinType(bool IsPass)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * bin = GetEVO_Bin();
            SetProcessTypeAsUI ui;
            bin->SetBinType(IsPass ? EVB_PASS : EVB_FAIL);
        }

        void BinServantImpl::SetOverFlow(bool IsByPass)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * bin = GetEVO_Bin();
            SetProcessTypeAsUI ui;
            bin->SetOverFlow(IsByPass);
        }

        void BinServantImpl::SetColorMapIndex(int32_t Index)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * bin = GetEVO_Bin();
            SetProcessTypeAsUI ui;
            bin->PutXColorMapIndex(Index);
        }
    }
}
