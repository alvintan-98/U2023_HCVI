/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//------------------------------------------------------------------------------------------------------
// reddragon_cache.cpp
//  Supports the reddragon operation in the Cache/HwState structure.
//  This code owns the processing of the Cache objects into HwState structures.
//  The HwState structures are defined here and then own the programming of the HW. 
//------------------------------------------------------------------------------------------------------
#include "reddragon.h"
#include "rf/reddragon/reddragon_properties.h"
#include "support_lib/rfgeneric_cache/UTLRFCacheData.h"
#include "support_lib/cache_data/HwState.h"
#include "testerbus/hwstate/HwStateIter.h"
#include "testerbus/resource/SitelessHwResource.h"

using namespace UTL;
using namespace LTXC;
using REDDRAGON::UTL_REDDRAGON_PR_SETUP_CACHEDATA;

//------------------------------------------------------------------------------------------------------
namespace {
    const Cosmos::KeyNameToken &_redDSrcGenName(Cosmos::KeyNameToken::get("RedDSrcGen", false));
    const Cosmos::KeyNameToken &_redDMsrLOName(Cosmos::KeyNameToken::get("RedDMeasLO", false));
    const Cosmos::KeyNameToken &_redDSrcStateName(Cosmos::KeyNameToken::get("RedDSrc", false));
    const Cosmos::KeyNameToken &_redDMsrStateName(Cosmos::KeyNameToken::get("RedDMsr", false));

    //--------------------------------------------------------------------------------------------------
    class RedD_GenState : public IDriver::HwState {
        Core::SitelessHwResource _myResources; // generator resource is always siteless.
        ~RedD_GenState(); // Only deletable via destroy method.
    public:
#ifdef UNUSED_CODE
        RedD_GenState(IDriver::RfSourceCacheData*, int genId);
#endif
        virtual IDriver::RfSourceCacheData *getParent() const {  // Polymorphic parent conversion.
            return static_cast<IDriver::RfSourceCacheData*>(HwStateItem::getParent()); 
        }

        double         _freq;
        double         _level;
        bool           _enableModulation;
        bool           _alcMode;
        unsigned int   _muxAddr; // Mux DSA address.
        unsigned int   _muxDsa;  // Final value 

        const Core::Resource &getResource() { return _myResources; }

        void markRebuilt() { setRebuilt(); }

        void setup(Core::HWContext&);
        void finalSetup(Core::HWContext&) {
            std::cout<<"redD:GenState:finalSetup-Noop:"<<*this<<std::endl;
        } // No re-arming for generator.
        void getTestStatus(Core::HWContext&, UTL::TestStatusList&) {} // No exec errors possible on generator
        void release(Core::HWContext&);   

        RedD_GenState(const RedD_GenState&) = delete; // No copies
        RedD_GenState &operator=(const RedD_GenState&) = delete; // No copies
    };

    //--------------------------------------------------------------------------------------------------
    class RedD_BrickSrcState : public IDriver::HwState {
        Core::Resource _myResources;
        ~RedD_BrickSrcState(); // Only deletable via destroy method.
    public:
        RedD_BrickSrcState(IDriver::RfSourceCacheData*);
        virtual IDriver::RfSourceCacheData *getParent() const {  // Polymorphic parent conversion.
            return static_cast<IDriver::RfSourceCacheData*>(HwStateItem::getParent()); 
        }

        void addPin(const utl_PinSRec &sRec) { _myResources |= sRec.GetTesterBusResourceItem(); }
        const Core::Resource &getResource() { return _myResources; }

        void markRebuilt() { setRebuilt(); }

        void setup(Core::HWContext&);
        void finalSetup(Core::HWContext&) {
            std::cout<<"redD:SrcState:finalSetup-Noop:"<<*this<<std::endl;
        } // No re-arming for brick.  Re-arm is on Awg for source side
        void getTestStatus(Core::HWContext&, UTL::TestStatusList&) {} // No exec errors possible on brick source
        void release(Core::HWContext&);   

        RedD_BrickSrcState(const RedD_BrickSrcState&) = delete; // No copies
        RedD_BrickSrcState &operator=(const RedD_BrickSrcState&) = delete; // No copies
    };
}

//------------------------------------------------------------------------------------------------------
#ifdef UNUSED_CODE
RedD_GenState::RedD_GenState(IDriver::RfSourceCacheData *par, int genId):
    HwState(_redDSrcGenName, par, false) // FIXME Default params
{
}
#endif

RedD_GenState::~RedD_GenState()
{
}

void RedD_GenState::setup(Core::HWContext&)
{
    std::cout<<"redD:GenState:setup:"<<*this<<std::endl;
    // Program generator   ?? Mark as allocated ??
}

void RedD_GenState::release(Core::HWContext&)
{
    std::cout<<"redD:GenState:release:"<<*this<<std::endl;
    // if generator allocated in setup, release it here.
}

//------------------------------------------------------------------------------------------------------
RedD_BrickSrcState::RedD_BrickSrcState(IDriver::RfSourceCacheData *par):
    HwState(_redDSrcStateName, par, true)
{
}

RedD_BrickSrcState::~RedD_BrickSrcState()
{
}

void RedD_BrickSrcState::setup(Core::HWContext &hwc)
{
    Core::Resource ldRsrc;
    for(Core::TesterBus::HwStateIter hItr(getResource()); !hItr.atEnd(); ++hItr)
        if (hItr.isLoadCorrupt(this)) {
            hItr.setLoadedState(this);

            const Core::Resource &curRsrc(*hItr);
            ldRsrc |= curRsrc;
            std::cout<<"redD:SrcState:setup:"<<*this<<", "<<curRsrc<<std::endl;

            // FIXME: Program hardware here.
        }

    if (ldRsrc.any()) {
        IDriver::RfSourceCacheData *par(getParent());
        
        utl_IPinML ipins(UTL_GetInternalPinML(par->getPins()));
        ipins.FilterToTesterBusRsrc(ldRsrc);

        utl_IPinMLIter pItr;
        utl_IRFloatM1DIter i_lev1 (par->Level1,     pItr);
        utl_IRFloatM1DIter i_freq1(par->Frequency1, pItr);
        utl_IRFloatM1DIter i_lev2 (par->Level2,     pItr);
        utl_IRFloatM1DIter i_freq2(par->Frequency2, pItr);
        for(pItr = ipins.Begin(); !pItr.atEnd(); ++pItr) {
            int instance(pItr->GetInstance());

            int tones =0;
            using namespace REDDRAGON;
            // Cache items needing setup
            //REDDRAGONModulation->SetCache(instance, false);
            REDDRAGONFrequencyTone1       ->SetCache(instance, *i_freq1);
            REDDRAGONLevelTone1           ->SetCache(instance, *i_lev1);
            REDDRAGONFrequencyTone2       ->SetCache(instance, (tones == 2 ? *i_freq2 : 0.0));
            REDDRAGONLevelTone2           ->SetCache(instance, (tones == 2 ? *i_lev2 : -200.0));
            REDDRAGONConnection           ->SetCache(instance, CONNECT_ON);
            REDDRAGONNoiseSourceConnection->SetCache(instance, CONNECT_OFF);
            REDDRAGONNoiseSource          ->SetCache(instance, RF_NOISE_OFF);
            REDDRAGONSourcePerformance    ->SetCache(par->Performance); // FIXME?? Not visible to user API.
            //REDDRAGONSourcePath->SetCache(instance, curPath);
            //REDDRAGONGenLevelTone1->SetCache(instance, curGenLevel[0]);
            //REDDRAGONGenLevelTone2->SetCache(instance, curGenLevel[1]);
        }
    }
}

void RedD_BrickSrcState::release(Core::HWContext &hwc)
{
    const Core::Resource &curRsrc(getResource());
    std::cout<<"redD:SrcState:release:"<<*this<<", "<<curRsrc<<std::endl;

    // Release any HW registration items here.
}

//------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------
namespace {
    class RedD_LOState : public IDriver::HwState {
        Core::SitelessHwResource _myResources; // generator resource is always siteless.
        ~RedD_LOState(); // Only deletable via destroy method.
    public:
        RedD_LOState(IDriver::RfMeasureCacheData*);
        virtual IDriver::RfMeasureCacheData *getParent() const {  // Polymorphic parent conversion.
            return static_cast<IDriver::RfMeasureCacheData*>(HwStateItem::getParent()); 
        }

        double         _freq;
        unsigned int   _muxAddr; // Mux DSA address.
        unsigned int   _muxDsa;  // Final value 

        const Core::Resource &getResource() { return _myResources; }

        void markRebuilt() { setRebuilt(); }

        void setup(Core::HWContext&);
        void finalSetup(Core::HWContext&) {
            std::cout<<"redD:LOState:finalSetup-Noop:"<<*this<<std::endl;
        } // No re-arming for LO generator.
        void getTestStatus(Core::HWContext&, UTL::TestStatusList&) {} // No exec errors possible on LO generator
        void release(Core::HWContext&);   

        RedD_LOState(const RedD_LOState&) = delete; // No copies
        RedD_LOState &operator=(const RedD_LOState&) = delete; // No copies
    };

    //--------------------------------------------------------------------------------------------------
    class RedD_BrickMsrState : public IDriver::HwState {
        Core::Resource _myResources;
        ~RedD_BrickMsrState(); // Only deletable via destroy method.
    public:
        RedD_BrickMsrState(IDriver::RfMeasureCacheData*);
        virtual IDriver::RfMeasureCacheData *getParent() const {  // Polymorphic parent conversion.
            return static_cast<IDriver::RfMeasureCacheData*>(HwStateItem::getParent()); 
        }

        void addPin(const utl_PinSRec &sRec) { _myResources |= sRec.GetTesterBusResourceItem(); }
        const Core::Resource &getResource() { return _myResources; }

        void markRebuilt() { setRebuilt(); }

        void setup(Core::HWContext&);
        void finalSetup(Core::HWContext&) {
            std::cout<<"redD:MsrState:finalSetup-Noop:"<<*this<<std::endl;
        } // No re-arming for brick.  Re-arm is on Dig for measure side
        void getTestStatus(Core::HWContext&, UTL::TestStatusList&) {} // Get errors since last finalSetup.
        void release(Core::HWContext&);   

        RedD_BrickMsrState(const RedD_BrickMsrState&) = delete; // No copies
        RedD_BrickMsrState &operator=(const RedD_BrickMsrState&) = delete; // No copies
    };
}

//------------------------------------------------------------------------------------------------------
RedD_LOState::RedD_LOState(IDriver::RfMeasureCacheData *par):
    HwState(_redDMsrLOName, par, false) // FIXME Default params
{
}

RedD_LOState::~RedD_LOState()
{
}

void RedD_LOState::setup(Core::HWContext&)
{
    std::cout<<"redD:LOState:setup:"<<*this<<std::endl;
    // Program generator   ?? Mark as allocated ??
}

void RedD_LOState::release(Core::HWContext&)
{
    std::cout<<"redD:LOState:release:"<<*this<<std::endl;
    // if generator allocated in setup, release it here.
}

//------------------------------------------------------------------------------------------------------
RedD_BrickMsrState::RedD_BrickMsrState(IDriver::RfMeasureCacheData *par):
    HwState(_redDMsrStateName, par, true)
{
}

RedD_BrickMsrState::~RedD_BrickMsrState()
{
}

void RedD_BrickMsrState::setup(Core::HWContext &hwc)
{
    Core::Resource ldRsrc;
    for(Core::TesterBus::HwStateIter hItr(getResource()); !hItr.atEnd(); ++hItr)
        if (hItr.isLoadCorrupt(this)) {
            hItr.setLoadedState(this);
            const Core::Resource &curRsrc(*hItr);
            ldRsrc |= curRsrc;
            std::cout<<"redD:MsrState:setup:"<<*this<<", "<<curRsrc<<std::endl;

            // FIXME: Program hardware here.

        }

    if (ldRsrc.any()) {
        IDriver::RfMeasureCacheData *par(getParent());
        
        utl_IPinML ipins(UTL_GetInternalPinML(par->getPins()));
        ipins.FilterToTesterBusRsrc(ldRsrc);

        utl_IPinMLIter pItr;
        utl_IRFloatM1DIter i_level(par->Level,     pItr);
        utl_IRFloatM1DIter i_freq (par->Frequency, pItr);
        for(pItr = ipins.Begin(); !pItr.atEnd(); ++pItr) {
            int instance(pItr->GetInstance());

            using namespace REDDRAGON;
            // Cache items needing setup
            REDDRAGONMeasureMode->SetCache(instance,      par->Mode);
            REDDRAGONMeasureLevel->SetCache(instance,     *i_level);
            REDDRAGONMeasureFrequency->SetCache(instance, *i_freq);
            REDDRAGONHarmonic->SetCache(instance,         par->Harmonic);
            //REDDRAGONLOOffset->SetCache(instance, lo_data.offset);
            //REDDRAGONIFFrequency->SetCache(instance, lo_data.if_frequency);
            //REDDRAGONLOFrequency->SetCache(instance, lo_data.frequency);
            //REDDRAGONFilterType->SetCache(instance, filter_type);
            //REDDRAGONFilterFrequency->SetCache(instance, hw_filter_frequency);
            //REDDRAGONDiplexerFrequency->SetCache(instance, hw_diplexer_frequency);
            //REDDRAGONOccupiedBandwidth->SetCache(instance, occupied_bandwidth);
            //REDDRAGONReceivePath->SetCache(instance, path);
            //REDDRAGONBin->SetCache(instance, REDDRAGONDownConversion->GetCache(instance) ? 0 : RFS::MATH::Bin(REDDRAGONSamples->GetCache(instance), REDDRAGONSampleRate->GetCache(instance), lo_data.if_frequency, REDDRAGONDigLOFrequency->GetCache(instance)));
            //REDDRAGONRFGain->SetCache(instance, rf_gain);
            //REDDRAGONRFCalfactor->SetCache(instance, -(rf_gain + if_gain));
            //REDDRAGONIFGain->SetCache(instance, if_gain);
            //TODO Mcollins Remove if_response
            //REDDRAGONIFResponse->SetCache(instance, if_response);
            //REDDRAGONIFDetSlope->SetCache(instance, if_det_slope_offset[0]);
            //REDDRAGONIFDetOffset->SetCache(instance, if_det_slope_offset[1]);
            ///REDDRAGONIFDSAGain->SetCache(instance, if_dsa_gain_cache);
            //REDDRAGONDecimationRatioRead->SetCache(instance, 1);
            //REDDRAGONDownConversionRead->SetCache(instance, false);
            //REDDRAGONUndersamplingFactor->SetCache(instance, 1);
            //REDDRAGONRecvRXDsa->SetCache(instance, port_dsa_attn_value);
            //TODO Mcollins need seperate Cache for if_dsa_attn_value and msb_dsa_attn_value
            //REDDRAGONRecvIFDsa->SetCache(instance, if_dsa_attn_value + msb_dsa_attn_value);
        }
    }
}

void RedD_BrickMsrState::release(Core::HWContext &hwc)
{
    const Core::Resource &curRsrc(getResource());
    std::cout<<"redD:MsrState:release:"<<*this<<", "<<curRsrc<<std::endl;

    // Release any HW registration items here.
}

//------------------------------------------------------------------------------------------------------
namespace {
    void buildSourceHwState(const utl_IPinML &ipins, TestContext &tcxt, IDriver::RfSourceCacheData *srcCache) {
        if (!srcCache) {
            std::cout<<"redDragon::UTLRFCacheData::Write:buildSourceHwState(<null>)"<<std::endl;
            return;
        }
        std::cout<<"redDragon::UTLRFCacheData::Write("<<*srcCache<<"): buildSourceHwState"<<std::endl;

        std::vector<RedD_GenState*> usedGens;
        RedD_BrickSrcState *brickState(new RedD_BrickSrcState(srcCache));
        for(utl_IPinMLIter pIter(ipins.Begin()); !pIter.atEnd(); ++pIter) {
            brickState->addPin(*pIter);
            // Update hwLoad data here.
        }
        brickState->markRebuilt();
        // Add gens first so they start running (in background thread) before brickState is loaded to HW 
        //  for the best efficiency.
        for(auto x : usedGens)
            if (x) srcCache->appendHwState(x);
        srcCache->appendHwState(brickState);
    }

    void buildMeasureHwState(const utl_IPinML &ipins, TestContext &tcxt, IDriver::RfMeasureCacheData *msrCache) {
        if (!msrCache) {
            std::cout<<"redDragon::UTLRFCacheData::Write:buildMeasureHwState(<null>)"<<std::endl;
            return;
        }
        std::cout<<"redDragon::UTLRFCacheData::Write("<<*msrCache<<"): buildMeasureHwState"<<std::endl;

        RedD_LOState *loState(new RedD_LOState(msrCache));
        RedD_BrickMsrState *brickState(new RedD_BrickMsrState(msrCache));
        for(utl_IPinMLIter pIter(ipins.Begin()); !pIter.atEnd(); ++pIter) {
            brickState->addPin(*pIter);
            // Update hwLoad data here.
        }
        brickState->markRebuilt();
        // Add LO first so it starts running (in background thread) 
        //  before brickState is loaded to HW 
        //  for the best efficiency.
        msrCache->appendHwState(loState);
        msrCache->appendHwState(brickState);
    }
}

//------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SETUP_CACHEDATA::Write(const utl_IPinML& ipins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_RF_SETUP_CACHEDATA_STRUCT &st(static_cast<const UTL_RF_SETUP_CACHEDATA_STRUCT&>(value));

    switch(st.task) {
    case UTL_RF_SETUP_CACHEDATA_SOURCE_TASK: 
        {
            IDriver::RfSourceCacheData *srcCache(static_cast<IDriver::RfSourceCacheData*>(st.cachePtr.get())); 
            buildSourceHwState(ipins, st.testContext, srcCache);
        }
        break;

    case UTL_RF_SETUP_CACHEDATA_MEASURE_TASK: 
        {
            IDriver::RfMeasureCacheData *msrCache(static_cast<IDriver::RfMeasureCacheData*>(st.cachePtr.get())); 
            buildMeasureHwState(ipins, st.testContext, msrCache);
        }
        break;

    default:
        //UTL_REPORT_ERROR( unknown type. );
        std::cout<<"** Error Got here:redDragon::UTLRFCacheData::Write("<<st.cachePtr.get()<<"): unknown task="<<st.task<<std::endl;
        break;
    }
}


//------------------------------------------------------------------------------------------------------
