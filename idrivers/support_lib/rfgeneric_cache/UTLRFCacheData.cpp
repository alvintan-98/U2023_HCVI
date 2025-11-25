/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "UTLRFCacheData.h" // First include to assure compilation.
#include "support_lib/cache_data/TestContext.h"
#include "testerbus/hwstate/HwStateIter.h"
#include "include/dev/UTLPropertyManager.h"
#include "include/dev/UTLRFSupport.h"
#include "include/dev/UTLDriver.h"

using namespace UTL;
using namespace LTXC;
using IDriver::RfSourceCacheData;
using IDriver::RfMeasureCacheData;

namespace {
    class CacheDataRoot {
        const Cosmos::KeyNameToken &_rfSourceCacheName;
        const Cosmos::KeyNameToken &_rfMeasureCacheName;
        const Cosmos::KeyNameToken &_rfPrepareHwStateName;
        UTL_DRIVER           *_rfAreaDvr;
        UTL_PROPERTY_MANAGER *_rfPropMgr;

        CacheDataRoot():
            _rfSourceCacheName (Cosmos::KeyNameToken::get("RFSource", false)),
            _rfMeasureCacheName(Cosmos::KeyNameToken::get("RFMeasure", false)),
            _rfPrepareHwStateName(Cosmos::KeyNameToken::get("RFPrepare", false)),
            _rfAreaDvr(UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("rf")),
            _rfPropMgr(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf"))
        {
        }
        ~CacheDataRoot() {
        }
    public:
        static CacheDataRoot &get() {
            static CacheDataRoot *self(new CacheDataRoot); // Compiler assures one time thread safe instantiation.
            return *self;
        }

        const Cosmos::KeyNameToken &getRfSourceCacheName() const { return _rfSourceCacheName; }
        const Cosmos::KeyNameToken &getRfMeasureCacheName() const { return _rfMeasureCacheName; }
        const Cosmos::KeyNameToken &getRfPrepareHwStateName() const { return _rfPrepareHwStateName; }
        UTL_DRIVER                *getAreaDriver() const { return _rfAreaDvr; }
        UTL_PROPERTY_MANAGER *getPropertyManager() const { return _rfPropMgr; }
    };

    class RfPrepareHwState : public UTL::IDriver::HwState {
        TestContext     &_parent; // The TestContext we belong to.
        Core::TesterBus::HwStateUniqueIdSet _dependencySet;
        Core::Resource   _preparedRsrcs;
    public:
        RfPrepareHwState(TestContext &tcxt):
            HwState(CacheDataRoot::get().getRfPrepareHwStateName(), 0, true), _parent(tcxt) {
        }
        ~RfPrepareHwState() { 
        }

        static const Cosmos::KeyNameToken &getLookupKey() { return CacheDataRoot::get().getRfPrepareHwStateName(); }

        void updateDependency(UTL::IDriver::CacheData *rhs) {
            _dependencySet += rhs; // Assure prepare has reference to Cache and resources.
            const Core::ResourceId &rsrcId(UTL_GetInternalPinML(rhs->getPins()).GetInternalTesterBusResourceId());
            if (!_preparedRsrcs.fullyContains(rsrcId)) {
                _preparedRsrcs |= rsrcId; 
                updateCount();
            }
        } 

        const Core::Resource &getResource() { return _preparedRsrcs; }

        virtual void setup     (LTXC::Core::HWContext&) {
            for(Core::TesterBus::HwStateIter hItr(getResource()); !hItr.atEnd(); ++hItr)
                if (hItr.isLoadCorrupt(this)) {
                    // FIXME:: setup hwState to the HW for the given resources.
                    hItr.setLoadedState(this);
                }
            std::cout<<"RFPrepareState:setup:"<<*this<<std::endl;
            // FIXME.  This is where RFPrepare work needs to be performed.
        }

        virtual void finalSetup(LTXC::Core::HWContext&) { 
            std::cout<<"RFPrepareState:finalSetup:"<<*this<<std::endl;
        }

        virtual void getTestStatus(LTXC::Core::HWContext&, UTL::TestStatusList&) {
            std::cout<<"RFPrepareState:getTestStatus:"<<*this<<std::endl;
        }
        virtual void release   (LTXC::Core::HWContext&) {
            std::cout<<"RFPrepareState:release:"<<*this<<std::endl;
        }

        RfPrepareHwState(const RfPrepareHwState&) = delete;
        RfPrepareHwState &operator=(const RfPrepareHwState&) = delete;
    };
}

//---------------------------------------------------------------------------------------
RfSourceCacheData::RfSourceCacheData():
    CacheData(CacheDataRoot::get().getRfSourceCacheName())
{
}

RfSourceCacheData::~RfSourceCacheData()
{
}

UTL_DRIVER *RfSourceCacheData::getGenericDriver()
{
    return CacheDataRoot::get().getAreaDriver();
}

const Cosmos::KeyNameToken &RfSourceCacheData::getLookupKey()
{
    return CacheDataRoot::get().getRfSourceCacheName();
}

void RfSourceCacheData::markUpdated()
{
    updateCount();
}

//---------------------------------------------------------------------------------------
void RfSourceCacheData::display(std::ostream &ost, bool fullDetails, const std::string &offs) const
{
    CacheData::display(ost, fullDetails, offs);
}

void RfSourceCacheData::validate(UTL::TestContext &tcxt)
{
    std::cout<<"RFSourceCache:validate:"<<*this<<std::endl;
    if (needsValidation()) { // Only perform validation if needed.
        if (!tcxt.findCacheData<RfSourceCacheData>(this))
            tcxt.appendCache(this); // Assure we are part of TestContext

        clearHwStateTable(); // Clear out the HWStateTable for this cache, we are rebuilding.

        setRebuilt(); // Mark cache as rebuilt prior to having caches lockin the new buildCount.
        CacheDataRoot::get().getPropertyManager()->WriteProperty(UTL_RF_PR_SETUP_CACHEDATA, getPins(), UTL_RF_SETUP_CACHEDATA_STRUCT(UTL_RF_SETUP_CACHEDATA_SOURCE_TASK, this, tcxt));

        RfPrepareHwState *rfPrepState(tcxt.findHwState<RfPrepareHwState>());
        if (!rfPrepState)
            tcxt.appendHwState(rfPrepState = new RfPrepareHwState(tcxt)); // Insert new rfPrepareSetup to the TestContext.

        rfPrepState->updateDependency(this);
    }
}

void RfSourceCacheData::setup(UTL::TestContext &tcxt)
{
    std::cout<<"RFSourceCache:setup:"<<*this<<std::endl;
    validate(tcxt);

    std::cout<<"RFSourceCache:doSetup:"<<*this<<std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    for(auto hwState : getHwStateTable()) 
        hwState->setup(hwc); // setup hwState to the HW for the given resources.
}

//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
RfMeasureCacheData::RfMeasureCacheData():
    CacheData(CacheDataRoot::get().getRfMeasureCacheName())
{
}

RfMeasureCacheData::~RfMeasureCacheData()
{
}

UTL_DRIVER *RfMeasureCacheData::getGenericDriver()
{
    return CacheDataRoot::get().getAreaDriver();
}

const Cosmos::KeyNameToken &RfMeasureCacheData::getLookupKey()
{
    return CacheDataRoot::get().getRfMeasureCacheName();
}

void RfMeasureCacheData::markUpdated()
{
    updateCount();
}

//---------------------------------------------------------------------------------------
void RfMeasureCacheData::display(std::ostream &ost, bool fullDetails, const std::string &offs) const
{
    CacheData::display(ost, fullDetails, offs);
}

void RfMeasureCacheData::validate(UTL::TestContext &tcxt)
{
    std::cout<<"RFMeasureCache:validate:"<<*this<<std::endl;
    if (needsValidation()) { // Only perform validation if needed.
        if (!tcxt.findCacheData<RfMeasureCacheData>(this))
            tcxt.appendCache(this); // Assure we are part of TestContext

        clearHwStateTable(); // Clear out the HWStateTable for this cache, we are rebuilding.

        setRebuilt(); // Mark cache as rebuilt prior to having caches lockin the new buildCount.
        CacheDataRoot::get().getPropertyManager()->WriteProperty(UTL_RF_PR_SETUP_CACHEDATA, getPins(), UTL_RF_SETUP_CACHEDATA_STRUCT(UTL_RF_SETUP_CACHEDATA_MEASURE_TASK, this, tcxt));

        RfPrepareHwState *rfPrepState(tcxt.findHwState<RfPrepareHwState>());
        if (!rfPrepState)
            tcxt.appendHwState(new RfPrepareHwState(tcxt)); // Insert new rfPrepareSetup to the TestContext.
    }
}

void RfMeasureCacheData::setup(UTL::TestContext &tcxt)
{
    std::cout<<"RFMeasureCache:setup:"<<*this<<std::endl;
    validate(tcxt); // Assure everything is upto date.

    std::cout<<"RFMeasureCache:doSetup:"<<*this<<std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    for(auto x : getHwStateTable()) 
        for(Core::TesterBus::HwStateIter hItr(x->getResource()); !hItr.atEnd(); ++hItr)
            if (hItr.isLoadCorrupt(x)) {
                Core::HWContext::ResourcePusher push(hwc, *hItr);
                x->setup(hwc); // setup hwState to the HW for the given resources.
                hItr.setLoadedState(x);
            }
}

//---------------------------------------------------------------------------------------
