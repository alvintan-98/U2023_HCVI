#pragma once
/*************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* DPS1x VI Physical driver header file                                    *
\*************************************************************************/

#include <mutex>
#include "dev/UnisonDriver.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/RsrcItemIter.h"

namespace LTXC {
    namespace DPS1_VI {
        char const DRIVER_NAME[] = "dps1";
    }
}

std::recursive_mutex &GetMtx();
LTXC::Core::SitelessHwResource &GetRsrcDps16Compa();
LTXC::Core::SitelessHwResource &GetRsrcMasterGang();
int GetGangMultiplier(LTXC::Core::ResourceItem const &rsrcItem);

typedef std::map<int, LTXC::Core::SitelessHwResource> GangRsrcMap; // <master resID, ganged rsrcgrp>

GangRsrcMap &GetGangRsrcMap();

template<typename TBase, typename TValue>
class DPS1_PR_NUM_PM1D : public TBase
{
    typedef typename TBase::TFund TFund;

public:
    DPS1_PR_NUM_PM1D(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init, UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
        TBase(propertyId, usageFlags, maxRsrcPerBucket, init, idxer),
        _min(mini), _max(maxi) {
    }

    void GetConstraints(TFund &mini, TFund &maxi) const {
        mini = _min; maxi = _max;
    }

private:
    TFund _min, _max;
};

// set isGang to true to return the ganged constraints and store and initialize ganged values (constraints and values are adjusted by the property)
// isGang true is valid only with UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
template<typename TBase, typename TValue>
class DPS1_PR_NUM_PM1D_IF : public TBase
{
protected:
    static const UTL::SV_TYPE ITER_SVTYPE = TValue::TYPE;
    typedef typename TBase::TFund TFund;

public:
    DPS1_PR_NUM_PM1D_IF(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund min1, TFund max1, TFund min2, TFund max2, TFund init1, TFund init2,
                        UTL_PROPERTY_PINBASE_INDEXER const &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), bool isGang = false, bool useCacheWhenGanged = false) :
        TBase(propertyId, usageFlags, maxRsrcPerBucket, init1, idxer), min1(min1), max1(max1), min2(min2), max2(max2), init2(init2),
        isGang(isGang), useCacheWhenGanged(useCacheWhenGanged) {}

    virtual ~DPS1_PR_NUM_PM1D_IF() {}

    virtual void GetConstraints(utl_IPinML const &pins, TValue &mini, TValue &maxi) const {
        std::unique_lock<std::recursive_mutex> lock(GetMtx());
        LTXC::Core::SitelessHwResource const lrsrcDps16Compa(GetRsrcDps16Compa());
        lock.unlock();
        if ( useCacheWhenGanged ) {
            utl_IPinMLIter pinItr;
            utl_IRWDataM1DIter<ITER_SVTYPE> minItr(mini, pinItr);
            utl_IRWDataM1DIter<ITER_SVTYPE> maxItr(maxi, pinItr);
            for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
                LTXC::Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
                bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
                *minItr = isDps16Compa ? min2 : min1;
                // if not ganged return the h/w constraint values, otherwise (when ganged) return the user specified constraint value
                if ( 1 == GetGangMultiplier(rsrcItem) ) {
                    *maxItr = isDps16Compa ? max2 : max1;
                } else {
                    *maxItr = this->GetCache(pinItr->GetInstance());
                }
            }
        } else {
            utl_IPinMLIter pinItr;
            utl_IRWDataM1DIter<ITER_SVTYPE> minItr(mini, pinItr);
            utl_IRWDataM1DIter<ITER_SVTYPE> maxItr(maxi, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                LTXC::Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
                bool const isDps16Compa(lrsrcDps16Compa.hasIntersect(rsrcItem));
                TFund const gangMultiplier((isGang) ? GetGangMultiplier(rsrcItem) : 1);
                *minItr = ((isDps16Compa) ? min2 : min1) * gangMultiplier;
                *maxItr = ((isDps16Compa) ? max2 : max1) * gangMultiplier;
            }
        }
    }

    virtual void GetConstraints(int hwType, TFund &mini, TFund &maxi) const {
        // TODO how to implement? for now always dps1 native
        mini = min1;
        maxi = max1;
    }

    // Warning call GetInitValue() to get init1
    // call GetInitValue2() to get init2
    TFund GetInitValue2() { return init2; }

    virtual void InitializeCache(int const instance = -1) {
        TBase::InitializeCache(instance); // init to init1 //TODO need fix for idxer
        if (this->HasCache()) {
            std::unique_lock<std::recursive_mutex> lock(GetMtx());
            LTXC::Core::SitelessHwResource const lrsrcDps16Compa(GetRsrcDps16Compa());
            LTXC::Core::SitelessHwResource rsrcMasterGangNative(GetRsrcMasterGang());
            lock.unlock();
            if (lrsrcDps16Compa.any()) { // now init some to init2 and adjust with gang multiplier
                if (instance == -1) { // if entire cache
                    for (LTXC::Core::RsrcItemIter rItr(lrsrcDps16Compa); !rItr.atEnd(); ++rItr) {
                        LTXC::Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
                        TFund const gangMultiplier((isGang) ? GetGangMultiplier(rsrcItem) : 1);
#ifdef DPS1_DEBUG
                        std::cout<<"DPS1d ("<<rsrcItem<<") InitializeCache: " << static_cast<char const *>(this->GetName()) << ", isGang(" << isGang << ")" << std::endl;
                        std::cout<<"  gangMultiplier=" << gangMultiplier << std::endl;
                        std::cout<<"  init2=" << init2 << std::endl;
#endif
                        SetCache(this->GetIndexer().GetPinInstance(utl_PinSRec::Lookup(rsrcItem)), init2 * gangMultiplier);
                    }
                } else { // if single instance (1-based)
                    COSMOS_THROW(LTXC::Cosmos::RuntimeError, static_cast<char const *>(this->GetName()), "InitializeCache(instance != -1) is not supported (DPS16 compatible)");
                }
            }

            if (isGang) { // adjust with gang multiplier
                TFund const init1(this->GetInitValue());
                if (instance == -1) { // if entire cache
                    lock.lock();
                    GangRsrcMap const lgangRsrcMap(GetGangRsrcMap());
                    lock.unlock();
                    GangRsrcMap::const_iterator const &itrEnd(lgangRsrcMap.end());
#ifdef DPS1_DEBUG
                    std::cout<<"InitializeCache: "<<static_cast<char const *>(this->GetName())
                                <<"\n  rsrcMasterGang="<<rsrcMasterGangNative
                                <<"\n  rsrcDps16Compa="<<lrsrcDps16Compa<<std::endl;
#endif
        rsrcMasterGangNative -= lrsrcDps16Compa;
#ifdef DPS1_DEBUG
        std::cout<<"  rsrcMasterGangNative="<<rsrcMasterGangNative<<std::endl;
#endif
                    for (LTXC::Core::RsrcItemIter rItr(rsrcMasterGangNative); !rItr.atEnd(); ++rItr) {
                        GangRsrcMap::const_iterator itr(lgangRsrcMap.find(rItr.getIterId()));
                        TFund const gangMultiplier((itr != itrEnd) ? itr->second.getNumResourceItems() : 1);
                        SetCache(this->GetIndexer().GetPinInstance(utl_PinSRec::Lookup(rItr.getResourceItem())), init1 * gangMultiplier);
                    }
                } else { // if single instance (1-based)
                    COSMOS_THROW(LTXC::Cosmos::RuntimeError, static_cast<char const *>(this->GetName()), "InitializeCache(instance != -1) is not supported");
                }
            }
        }
    }

    // warning: caller is responsible to adjust value with gang and dps16Compa when calling SetCache(int instance, ...)
    using TBase::SetCache;

    // overwrite SetCache(utl_IPinML, ...) to adjust with gang multiplier
    virtual void SetCache(utl_IPinML const &pins, TValue const &value) {
        if (this->HasCache()) {
            utl_IPinMLIter pinItr;
            utl_IRDataM1DIter<ITER_SVTYPE> valItr(const_cast<TValue &>(value), pinItr);
            for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
                // TODO - Handle master pin of ganged group (save user specified ganged value) vs slaves (save portion of ganged value attributable to this slave?)
                //TFund const gangMultiplier((isGang) ? GetGangMultiplier(pinItr->GetTesterBusResourceItem()) : 1);
                SetCache(this->GetIndexer().GetPinInstance(*pinItr), (*valItr) /* / or * gangMultiplier*/);
            }
        }
    }

protected:
    bool const isGang;
    bool const useCacheWhenGanged;

private:
    TFund min1, max1, min2, max2, init2;
};

typedef DPS1_PR_NUM_PM1D   <UTL_PROPERTY_FLOAT_PM1D   , FloatM1D     > DPS1_PR_FLOAT_PM1D;
typedef DPS1_PR_NUM_PM1D   <UTL_PROPERTY_INT_PM1D     , IntM1D       > DPS1_PR_INT_PM1D;
typedef DPS1_PR_NUM_PM1D   <UTL_PROPERTY_UNSIGNED_PM1D, UnsignedM1D  > DPS1_PR_UNSIGNED_PM1D;
typedef DPS1_PR_NUM_PM1D_IF<UTL_PROPERTY_FLOAT_PM1D   , UTL::FloatM1D> DPS1_PR_FLOAT_PM1D_IF;

class DPS1_DRIVER : public UTL_DRIVER
{
public:
  static int GetHardwareType(char const* hwTypeName);
  static bool CapSupport(const std::string& key, const std::string& value);

  DPS1_DRIVER();
  virtual ~DPS1_DRIVER();

  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  // create and register resource and properties
  void Initialize(UTL_DRIVER_MODE driver_mode);
  void ProcessEvent(UTL_DRIVER_EVENT driver_event);
  void initDeviceSetup(int MaxResources);

private:
  static int hwTypeNative;
  static int hwTypeDps16Compa;
};
