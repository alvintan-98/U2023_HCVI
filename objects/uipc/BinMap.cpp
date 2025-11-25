/**
 * BinMap.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <string>
#include <set>
#include "BinMap.h"
#include "Bin.h"
#include "ObjectManager.h"
#include "UTL_OA_BinMap.h"
#include "UTL_OA_Bin.h"
#include "Bin.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<BIN_MAP_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<BinMapServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<BIN_MAP_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_BinMap(name.c_str());
        }

        BinMapServantImpl::BinMapServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {
        }

        ObjectData BinMapServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);

            auto * ptr   = GetEVO_BinMap();
            auto * clone = new(BASE_SHMINFO) EVO_BinMap(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");

            return data->first;
        }
        
        UTL::BinMap & BinMapServantImpl::Get()
        {
            return cast<UTL::BinMap>();
        }

        EVO_BinMap * BinMapServantImpl::GetEVO_BinMap()
        {
            EVO_BinMap * binMap = static_cast<EVO_BinMap*>(getBaseSymbol());
            if (!binMap)
                throw std::runtime_error("Invalid object");
            return binMap;
        }

        namespace
        {
            bool compare(EVO_Bin *bin1, EVO_Bin *bin2)
            {
                return (bin1->GetSoftBinNumber() < bin2->GetSoftBinNumber());
            }

            std::vector<BinMapRow> GetBins(EVO_BinMap const * ptr, GetDataContext const & context)
            {
                // get all bins
                BaseSymbol *allBins[1024];
                int numBins = EV_GetObjectPtrList(allBins, 1024, EV_BIN);

                std::vector<EVO_Bin *> bins;
                bins.reserve(numBins);

                for (int idx = 0; idx < numBins; ++idx)
                {
                    BaseSymbol *bin = allBins[idx];
                    if (bin && bin->GetName())
                        bins.push_back(static_cast<EVO_Bin *>(bin));
                }

                // sort by soft bin
                std::sort(bins.begin(), bins.end(), compare);

                // build the array to return
                std::vector<BinMapRow> ret;
                ret.reserve(numBins);
                for (auto itr = bins.begin(); itr != bins.end(); ++itr)
                {
                    auto binObj = ObjectManagerServantImpl::instance()->serve(*itr);
                    ret.push_back(BinMapRow{binObj, ptr->GetHWBin(**itr)});
                }

                return ret;
            }
        }
        
        AllBinMapData BinMapServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetEVO_BinMap();
            auto & obj = Get();

            AllBinMapData ret = AllBinMapData();
            ret.Name          = obj.GetName().operator const char *();
            ret.Comment       = ptr->GetComment() ? : "";
            ret.Bins          = GetBins(ptr, context);
            ret.TransactionId = ptr->GetTransactionId();

            return ret;
        }

        void BinMapServantImpl::SetComment(const std::string &Comment)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * binmap = GetEVO_BinMap();
            SetProcessTypeAsUI ui;
            binmap->PutComment(Comment.c_str());
        }

        void BinMapServantImpl::SetHwBin(const std::string &BinName, int32_t BinNum)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            UTL::Bin bin(UTL::Bin::Find(BinName.c_str()));
            if (!bin.Valid())
                throw std::runtime_error("Invalid Bin");

            auto & obj = Get();
            SetProcessTypeAsUI ui;
            if (BinNum < 0)
                obj.RemoveBinNumber(bin);
            else
                obj.SetBinNumber(bin, BinNum);
        }

        void BinMapServantImpl::SetHwBin(const LTXC::Uipc::Object &BinObj, int32_t BinNum)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(BinObj.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid Bin");

            auto bin = dynamic_cast<BinServantImpl*>(servant.get());
            if (!bin)
                throw std::runtime_error("Invalid Bin");

            auto & obj = Get();
            SetProcessTypeAsUI ui;
            if (BinNum < 0)
                obj.RemoveBinNumber(bin->Get());
            else
                obj.SetBinNumber(bin->Get(), BinNum);
        }
    }
}
