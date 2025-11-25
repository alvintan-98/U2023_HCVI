/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "hmm_driver.h" // First include to assure can compile standlalone
#include "hmm_measure.h"
#include "hmm_diag.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include "config/xseries_hmm/HMM_Globals.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "utl_PinML.h" // For utl_PinDriverCache
#include "target_name.h" // for BUILD_ID
#include "hmm_hardware.h"
#include "hmm_props.h"
#include "hmm_cache_manager.h"
#include "rf/diag/RFDiag.h" // For debug flags.
#include "support_lib/rf/rf_overlay_callback.h" // for insertion loss
#include "hmm_gdt.h"

using namespace LTXC;
using namespace mmWave_HMM;

//*************************************************************
namespace { // Local private space.
    const char HMM_BOARD_NAME[] = "RF_HMM"; // Needs to match configDriver name
    const char DRIVER_NAME[] = "HMM";
    UTL_PROPERTY_MANAGER *_rfPropMgr(0); // RF PropertyManager
    HMM_DRIVER           *_hmmDriver(0);
    int _hmmHwType(0);
    int _hmmDebugEnable(0);
    
    // Cache indexers for Brick
    const UTL_PROPERTY_PINBASE_INDEXER *brickIndexer  (&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *portModIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *channelIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    class HMMInsertionLossLookup; //forward declare class
    const HMMInsertionLossLookup *hmmLookup(0);
    
    // HMM is a plugin idriver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    class HMMFactory : public UTL_DRIVER_MANAGER::PluginFactory<HMM_DRIVER> {
    public:
        HMMFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<HMM_DRIVER>(DRIVER_NAME) {
            _rfPropMgr = getPropertyManager();
            _hmmDriver = static_cast<HMM_DRIVER*>(getDriver());
        }
        ~HMMFactory() {}
    };
    
    HMMFactory myFac; // Our load-time instantiator.  Replaces the extern C get_driver interface.
}

Xfer_PROPERTY_ENUM_PM1D<RF_PATH_MODE> *PathMode  = NULL;
Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH> *ReceivePath = NULL;
UTL_PROPERTY_MANAGER* HMMPM = NULL;

//********************************************************************
// constructor creates single object
HMM_DRIVER::HMM_DRIVER() :
    UTL_DRIVER(DRIVER_NAME, "rf", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
    , hmmDiag(0)
{
    if (_hmmDriver != 0)  // Singleton instance, should only be created once.
        std::cout<<"**** HMM_Driver duplicate instantiation.  System is corrupted."<<std::endl;
    
    _hmmDebugEnable = RF_DEBUG_OFF; // setup for debug if applicable
    if (getenv("HMM_DEBUG_FILE"))      _hmmDebugEnable |= RF_DEBUG_FILE;
    if (getenv("HMM_DEBUG_TRACE"))     _hmmDebugEnable |= RF_DEBUG_TRACE;
    if (getenv("HMM_DEBUG_HARDWARE"))  _hmmDebugEnable |= RF_DEBUG_HARDWARE;
    if (getenv("HMM_DEBUG_MODULE"))    _hmmDebugEnable |= RF_DEBUG_MODULE;
    if (getenv("HMM_DEBUG_INFO"))      _hmmDebugEnable |= RF_DEBUG_INFO;
    if (getenv("HMM_DEBUG_REGISTER"))  _hmmDebugEnable |= RF_DEBUG_REGISTERS;
    if (getenv("HMM_DEBUG_GENERATOR")) _hmmDebugEnable |= RF_DEBUG_GENERATORS;
    if (getenv("HMM_DEBUG_DUMP"))      _hmmDebugEnable |= RF_DEBUG_DUMP;
    
    if (IsDebugActive())
        GetDebugLog()<<"HMM_DRIVER::HMM_DRIVER()"<<std::endl;
    
    // register all supported hardware types
    _hmmHwType = RegisterHardwareType(UTL_HWTYPE_HMM);
}

HMM_DRIVER::~HMM_DRIVER()
{
    if (IsDebugActive())
        GetDebugLog()<<"HMM_DRIVER::~HMM_DRIVER()"<<std::endl;
    
    // Reset / Disable HMM HW on unload.
    HMM_HARDWARE::get().shutdown(Core::HWContext::getCurrentThreadHWContext());
}

bool HMM_DRIVER::IsDiagMode() const
{
    return UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG; 
}

//-----------------------------------------------------------------------------------------------
namespace { 
    // Private helper objects: 
    //---------------------------------------------------------------------------------------------
    // HMM ResourceMap: Used before TestProgram / PinMap are setup.   
    class HmmResourceMap { // HMM ResourceMap is static-const.  It is built upon access (1st time).
        typedef std::map<int, int> URsrcMap;
        URsrcMap m_map;  // UTL::Resource to UTL::Resource.  Both ways [hmm] = base, [base] = hmm.
        Cosmos::BitMask m_hmmRsrcs;   // These are the HMM UTL::Resource's
        
        int             m_baseHwType; // HwType of base RF resource the HMM overlays.  CANNOT mix types.
        UTL_DRIVER     *m_baseDriver; //  The driver.
        UTL_RESOURCE_MANAGER *m_resourceManager;
        
        HmmResourceMap();
        ~HmmResourceMap() {}
    public:
        static const HmmResourceMap &get() {
            static HmmResourceMap *self(new HmmResourceMap); // Compiler assures one time thread-safe instantiation.
            return *self;
        }
        
        int         baseHwType() const { return m_baseHwType; }
        UTL_DRIVER *baseDriver() const { return m_baseDriver; }
        bool isHmmId (int rsrcId) const { return m_hmmRsrcs[rsrcId]; }		
        int  getMappedRsrcId(int rsrcId) const {
            URsrcMap::const_iterator itr(m_map.find(rsrcId));
            return itr != m_map.end() ? itr->second : -1;
        }

        UTL_RESOURCE_MANAGER *utlResourceMananger() const { return m_resourceManager; }
        
        HmmResourceMap(const HmmResourceMap&) = delete;
        HmmResourceMap &operator=(const HmmResourceMap&) = delete;
    };
    
    //-------------------------------------------------------------------
    // iPinML < diff without looking at internal UTL::PinML pointer since it can go stale.
    bool iPinML_LT(const utl_IPinML &lhs, const utl_IPinML &rhs) {
        const utl_PinDriverCache *lhc(lhs.GetCache());
        const utl_PinDriverCache *rhc(rhs.GetCache());
        if (!lhc) return rhc != 0; 
        if (!rhc) return false;  // lcache but no rcache, not LT
        // both have caches, check ipin HWtype info.
        if (lhs.GetHWTypes() == rhs.GetHWTypes()) {
            if (lhc->GetNumRecs() == rhc->GetNumRecs()) {
                if (lhc->GetNumSites() == rhc->GetNumSites()) {
                    if (lhc->GetNumPins() == rhc->GetNumPins()) { // Must be dimensionally equal to need pin check.
                        for(int s(UTL::SITE_1), ns(rhc->GetNumSites()); s <= ns; ++s)
                            for(int p(0), np(rhc->GetNumPins()); p < np; ++p) {
                                const utl_PinSRec &lpin(lhc->GetPinRec((UTL::SITE)s,p));
                                const utl_PinSRec &rpin(rhc->GetPinRec((UTL::SITE)s,p));
                                if (lpin.GetResource() == rpin.GetResource()) continue; // Must be equal to continue.
                                return lpin.GetResource() < rpin.GetResource();
                            }
                        return false; // If all pins are equal, not LT
                    }
                    return lhc->GetNumPins() < rhc->GetNumPins();
                }
                return lhc->GetNumSites() < rhc->GetNumSites();
            }
            return lhc->GetNumRecs() < rhc->GetNumRecs();
        }
        return lhs.GetHWTypes() < rhs.GetHWTypes();
    }
    struct iPinML_LTComp : public std::binary_function<utl_IPinML, utl_IPinML, void> {
    public: 
        bool operator()(utl_IPinML const &lhs, utl_IPinML const &rhs) const {
            return iPinML_LT(lhs, rhs);
        }
    };

    //---------------------------------------------------------------------------------------------
    // RFSetupHelper builds and manages the PinML maps between Overlay to RFPort pins.
    //  It supports runtime building and restarts from scratch on any AdapterBoard reload.
    class HMM_RfSetupHelper : public UTL_RF_SETUP::OVERLAY_HELPER {
        typedef std::vector<int> RsrcArr;
        typedef std::map<RsrcArr, UTL::PinM> PinMTable;
        typedef std::map<const utl_IPinML, utl_IPinML, iPinML_LTComp> CacheTable;
        
        Cosmos::Mutex _mu;
        PinMTable  _pinMTable;
        CacheTable _iPinMLCache;
        
        HMM_RfSetupHelper(): OVERLAY_HELPER(HMM_DRIVER::GetHardwareType()) { }
        ~HMM_RfSetupHelper() { }
    public:
        static HMM_RfSetupHelper &get() {
            static HMM_RfSetupHelper *self(new HMM_RfSetupHelper); // Compiler assures 1 time thread-safe construction.
            return *self;
        }
        
        void clearMappings() {
            Cosmos::Mutex::Lock lock(_mu);
            if (_hmmDriver->IsDebugActive())
                _hmmDriver->GetDebugLog()<<"HMM::RFSetupHelper::clearMappings: basePins:"<<_pinMTable.size()
                                         <<" IPinCache:"<<_iPinMLCache.size()<<std::endl;
            for(PinMTable::iterator itr(_pinMTable.begin()), etr(_pinMTable.end()); itr != etr; ++itr)
                UTL_DeallocDynamicPin(itr->second);
            _pinMTable.clear();
            _iPinMLCache.clear();
        }
        const UTL::PinM &getBasePin(const std::string &name, const RsrcArr &rArr) {
            Cosmos::Mutex::Lock lock(_mu);
            UTL::PinM &basePin(_pinMTable[rArr]);
            if (!basePin.Valid()) {
                basePin = UTL_AllocateDynamicPin(name, rArr);
                if (_hmmDriver->IsDebugActive())
                    _hmmDriver->GetDebugLog()<<"HMM::RFSetupHelper::getBasePin: created pin:"<<basePin<<std::endl;
            }
            return basePin;
        }
        
        bool adjustPins(PinML &basePins, PinML &overPins, utl_HWAttr &hwTypes, RF_SETUP_MODE, RF_RESOURCE_MODE);
        bool findBaseIPins(const utl_IPinML&, XferPropInfo::XferPins&);
    };

    // XferPropInfo::Helper re-directs HMM driver calls to RFPort driver.
    class HMM_XferHelper : public UTL::XferPropInfo::Helper {
        UTL_RF_SETUP_MANAGER *_rfSm;
    public:
        HMM_XferHelper(UTL_RF_SETUP_MANAGER *sm): _rfSm(sm) {}
        ~HMM_XferHelper() {}

        bool isXferNeeded(const UTL::XferPropInfo &xInfo) const {
            return (!_rfSm || !_rfSm->CurrentSetup(RF_SETUP_MEASURE, false) || !_rfSm->IsMeasureExtended());
        }

        void fillInfo(UTL::XferPropInfo &xInfo) const {
            const HmmResourceMap &hmmMap(HmmResourceMap::get());
            setToDriver(xInfo, hmmMap.baseDriver());
            if (xInfo.toDriver() && xInfo.fromProp()) {
                UTL_PROPERTY *toProp(xInfo.toDriver()->GetProperty(xInfo.fromProp()->GetID()));
                if (toProp) {
                    int expType(xInfo.fromProp()->GetValueType());
                    if ((expType < 0) || (expType == toProp->GetValueType())) {
                        if (xInfo.getIPinML().Valid()) { // Need to remap pins.
                            if (!HMM_RfSetupHelper::get().findBaseIPins(xInfo.getIPinML(), accessPins(xInfo))) {
                                xInfo.genPinsError();
                                return;
                            }
                        }
                        setToProp(xInfo, toProp); // Set To Prop/HwType and return.
                        if ((xInfo.getHwType() < 0) || (xInfo.getHwType() == _hmmHwType))
                            setToHwType(xInfo, hmmMap.baseHwType());
                        return;
                    }
                    xInfo.genTypeError();
                }
            }
            xInfo.genPropError();
        }

        std::ostream *displayOverhead() const {
            return _hmmDriver->IsDebugActive() ? &_hmmDriver->GetDebugLog() : 0;
        }
    };
}

//---------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------
HmmResourceMap::HmmResourceMap(): m_baseHwType(-1), m_baseDriver(0), m_resourceManager(0)
{
    RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
    if (!rfConfig.isConfigValid()) return;

    m_resourceManager = UTL_RESOURCE_MANAGER::GetResourceManager();
    Core::Resource hmmRsrcs("HMM"); 
    for(Core::RsrcItemIter rItr(hmmRsrcs); !rItr.atEnd(); ++rItr) {
        const RFSystem::RfConnectionList &cList(rfConfig.getInterposerList(rItr.getResourceItem()));
        const RFSystem::RfConnection *rCon(!cList.empty() ? cList.front() : 0);
        if (rCon != 0) {
            int cSeqSize(rCon->getConnectionSequence().size());
            int hmmURnum(m_resourceManager->GetResource(rCon->getSrc().getName()));
            if (hmmURnum<0 && cSeqSize>0)
                hmmURnum = m_resourceManager->GetResource(rCon->getConnectionSequence()[0].cString());
            int basURnum(m_resourceManager->GetResource(rCon->getDest().getName()));
            if (basURnum<0 && cSeqSize>1)
                basURnum = m_resourceManager->GetResource(rCon->getConnectionSequence()[cSeqSize-1].cString());

            if (hmmURnum < 0 || basURnum < 0) {
                std::cout<<"**** HMM Connection mapping did not resolve to valid UTL_Resources:"
                         <<" Num="<<hmmURnum<<" name="<<rCon->getSrc().getName()
                         <<" Num="<<basURnum<<" name="<<rCon->getDest().getName();
                if (cSeqSize > 1) 
                    std::cout<<", "<<rCon->getConnectionSequence()[0]<<" : "<<rCon->getConnectionSequence()[cSeqSize-1];
                std::cout<<std::endl;
                m_map.clear(); // clearmap and stop.
                return; 
            }

            if (m_baseHwType == -1) m_baseHwType = m_resourceManager->GetHardwareType(basURnum);
            else if (m_baseHwType != m_resourceManager->GetHardwareType(basURnum)) {
                std::cout<<"********************************************************\n"
                         <<"**** HMM RFchannel mapping contains mixed types and is not supported.\n"
                         <<"********************************************************\n"
                         <<std::endl;
                m_map.clear(); // clearmap and stop.
                return; 
            }

            m_map[hmmURnum] = basURnum;
            m_map[basURnum] = hmmURnum;
            m_hmmRsrcs += hmmURnum;
        }
    }
    m_baseDriver = _rfPropMgr->GetDriver(UTL_RF_PR_PREPARE, m_baseHwType);
    
    if (_hmmDriver->IsDebugActive()) {
        std::ostream &ostr(_hmmDriver->GetDebugLog());
        ostr<<"HmmRsrcMap: "<<_hmmDriver->GetGenericName()<<"."<<_hmmDriver->GetDriverName()<<" Type:"<<_hmmHwType
            <<" ver:"<<_hmmDriver->GetDriverVersion()
            <<" => "<<m_baseDriver->GetGenericName()<<"."<<m_baseDriver->GetDriverName()<<" Type:"<<m_baseHwType
            <<" ver:"<<m_baseDriver->GetDriverVersion()
            <<"\n";
        for(URsrcMap::const_iterator itr(m_map.begin()), etr(m_map.end()); itr != etr; ++itr)
            ostr<<"   ["<<itr->first<<"] = "<<itr->second<<"\n";
        ostr<<std::endl;
    }
}

bool HMM_RfSetupHelper::adjustPins(PinML &basePins, PinML &overPins, utl_HWAttr &hwAttr, RF_SETUP_MODE, RF_RESOURCE_MODE)
{
    bool doBuild(false);
    utl_IPinML ipins;
    if (basePins != UTL_VOID) {
        ipins = UTL_GetInternalPinML(basePins);
        utl_HWAttr pAttr(ipins.GetAllTypes());
        hwAttr += pAttr;
        doBuild = pAttr.Contains(getHwType());
    }
    if (!doBuild && (overPins != UTL_VOID) && (basePins == UTL_VOID)) {
        ipins = UTL_GetInternalPinML(overPins);
        utl_HWAttr pAttr(ipins.GetAllTypes());
        hwAttr += pAttr;
        doBuild = pAttr.Contains(getHwType());
    }
    if (!doBuild) 
        return false; // No changes to the pinML setup.
    
    if (basePins != UTL_VOID) {
        overPins = basePins; // Establish the overlayPins
        basePins = UTL_VOID; //  and start BasePins for buildup.
    }
    const HmmResourceMap &hmmMap(HmmResourceMap::get());
    hwAttr += hmmMap.baseHwType(); // Grow the HwType to include the base RFPins.
    
    // Our builder only runs when the pins are HMM-OverlayPins
    // In this case we need to build basePins in same order as overPins.
    //  This way all svarrayMxD indexing of parameter data works transparently.
    Sites saveSites(ActiveSites);
    RunTime.SetActiveSites(EnabledSites); // Set to all enabled sites so iterations pick up all values.
    int num_pins(ipins.GetNumPins());
    UnsignedM1D baseRsrcs(num_pins,-1);
    utl_IPinMLIter i_pin(ipins.Begin());
    utl_IRWUnsignedM1DIter i_baseRsrc(baseRsrcs, i_pin);
    for( ; !i_pin.End(); ++i_pin) 
        *i_baseRsrc = hmmMap.getMappedRsrcId(i_pin->GetResource());
    
    int numSites(LoadedSites.GetLargestSite()); // loop sites
    std::vector<int> rsrcArr(numSites + 1, -1);  // initialize to all -1's
    for(int pinIdx(0); pinIdx < overPins.GetNumPins(); ++pinIdx) {
        for(SiteIter site(ActiveSites.Begin()); !site.End(); ++site)
            rsrcArr[int(*site)] = baseRsrcs[*site][pinIdx];
        basePins += getBasePin(std::string(overPins[pinIdx].GetName())+"_BASE", rsrcArr);
    }
    RunTime.SetActiveSites(saveSites);
    if (_hmmDriver->IsDebugActive())
        _hmmDriver->GetDebugLog()<<"HMM::RFSetupHelper::adjustPins: "<<" basePins= "<<basePins<<" overPins= "<<overPins<<std::endl;
    return true; // We updated the base PinML
}

//------------------------------------------------------------------------------------------------------
namespace {
    void printSRec(std::ostream &ost, const char *name, const utl_PinSRec &srec) {
        ost<<name<<" Res:"<<srec.GetResource()
           <<" Pgid:"<<srec.GetPgid()
           <<" Hwt:"<<srec.GetHardwareType()
           <<" Inst:"<<srec.GetInstance()
           <<" Site:"<<srec.GetSite()
           <<" Index:"<<srec.GetPinIndex()
           <<" Name:"<<srec.GetPinName()
           <<" "<<srec.GetResourceName()
           <<" TBus:"<<srec.GetTesterBusResourceItem()
           <<std::endl;
    }
}

bool HMM_RfSetupHelper::findBaseIPins(const utl_IPinML &hmmPins, XferPropInfo::XferPins &xPins)
{
    Cosmos::Mutex::Lock lock(_mu);
    utl_IPinML &basePins(_iPinMLCache[hmmPins]); // Auto insert new entry
    bool rebuild(basePins.GetNumSRecs() != hmmPins.GetNumSRecs());

    const utl_PinDriverCache *pCache(hmmPins.GetCache());                        
    if (rebuild) { // need to (re)build xfer pins.
        const HmmResourceMap &resMap(HmmResourceMap::get());
        UTL_PinResDef *rTbl(new UTL_PinResDef[pCache->GetNumRecs()]);
        int usedRecs(0), mappedRecs(0);
        for(int pi(0); pi < pCache->GetNumPins(); ++pi)
            for(int si(0); si < pCache->GetNumSites(); ++si) {
                const utl_PinSRec &sRec(pCache->GetPinRec(SITE(SITE_1 + si), pi));
                UTL_PinResDef &rDef(rTbl[usedRecs++]);                                
                rDef = sRec;
                if (resMap.isHmmId(rDef.Res)) {
                    rDef.Res = resMap.getMappedRsrcId(rDef.Res);
                    mappedRecs++;
                }
            }
        basePins = UTL_GetIPinMLFromResources(rTbl,usedRecs);
        delete [] rTbl;
    }
    xPins.iPins = &basePins; // xferPins gets a pointer the const IPinML
    
    if (_hmmDriver->IsDebugActive(RF_DEBUG_DUMP)) {
        std::ostream &ostr(_hmmDriver->GetDebugLog());
        ostr<<"HMM::RFSetupHelper::findBaseIPins: "<<pCache->GetParent()<<" Pgid:"<<pCache->GetPgid()
            <<" SitePins:"<<pCache->GetNumSites()<<"x"<<pCache->GetNumPins()<<"="<<pCache->GetNumRecs()
            <<std::endl;
        if (rebuild) {
            for(int pi(0); pi < pCache->GetNumPins(); ++pi)
                for(int si(0); si < pCache->GetNumSites(); ++si)
                    printSRec(ostr, " ParPin: ", pCache->GetPinRec(SITE(SITE_1+si),pi));
            const utl_PinDriverCache *nCache(basePins.GetCache());
            for(int pi(0); pi < nCache->GetNumPins(); ++pi)
                for(int si(0); si < nCache->GetNumSites(); ++si)
                    printSRec(ostr, " NewPin: ", nCache->GetPinRec(SITE(SITE_1+si),pi));
        }
    }
    return true;
}

//-----------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
// Static global get methods:
HMM_DRIVER &HMM_DRIVER::get() { return *_hmmDriver; } // Auto created on library load.

int                   HMM_DRIVER::GetHardwareType()    { return _hmmHwType;   }
UTL_PROPERTY_MANAGER *HMM_DRIVER::GetRFPropManager()   { return _rfPropMgr; }
UTL_DRIVER           *HMM_DRIVER::GetBaseRFPinDriver() { return HmmResourceMap::get().baseDriver(); }

bool                  HMM_DRIVER::IsDebugActive(int f) { return (_hmmDebugEnable & f) != 0; }
std::ostream         &HMM_DRIVER::GetDebugLog()        { return std::cout; }
void                 HMM_DRIVER::SetDebugActive(int f)     { _hmmDebugEnable |= f; }

const UTL_PROPERTY_PINBASE_INDEXER &HMM_DRIVER::PerBrickIndexer()   { return *brickIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &HMM_DRIVER::PerPortModIndexer() { return *portModIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &HMM_DRIVER::PerChannelIndexer() { return *channelIndexer; }

// We are only loaded if the RF_HMM configDriver exists, so simply set our 
//  board name for the DriverManager to see what instrument we are associated with.
void HMM_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    if (IsDebugActive())
        GetDebugLog()<<"HMM_DRIVER::SetBoardIDs()"<<std::endl;
    
    OkayToUnload = HMM_HARDWARE::get().getNumBricks() == 0; 
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_BOARD_NAME_HMM);
    
    if (IsDebugActive())
        GetDebugLog()<<"  UNLOAD="<<(OkayToUnload?"YES":"NO")
                     <<"  RFConfig="<<(RFSystem::HwConfigTable::get().isConfigValid()?"Good":"**NotValid**")
                     <<std::endl;
}

//--------------------------------------------------------------------------------------------------
const int HMM_DRIVER::channelToInstance(const RF_PORT chan) {
    //chanMapping[channel-1] = instance
    static const int chanMapping[8] = {1, 4, 2, 7, 0, 6, 3, 5};
    if (chan > 0 && chan <= 8) {
        return chanMapping[chan-1];
    }
    else
        return -1;
}
namespace {
    //------------------------------------------------------------------------------------------------------------------
    // class UTL_RESOURCE_HMM_DESCRIPTOR :: 
    //  == Numbering tracks from the ConfigDriver and HW layout.
    //  Slot     HMM_Port#    UTL-Resource  Instance  Channel  Core::Resource-RelativeId
    //  ====     =========    ============  ========  =======  =========================
    //  SlotX    5            0             0         5        0
    //  SlotX    1            1             1         1        1
    //  SlotX    3            2             2         3        2
    //  SlotX    7            3             3         7        3
    //  SlotX    2            4             4         2        4
    //  SlotX    8            5             5         8        5
    //  SlotX    6            6             6         6        6
    //  SlotX    4            7             7         4        7
    //------------------------------------------------------------------------------------------------------------------
    class HMM_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR {
        Core::Resource _hmmRsrc;
    public:
        HMM_RESOURCE_DESCRIPTOR(const Core::Resource &hmmRsrc):
            UTL_RESOURCE_DESCRIPTOR(LTXC::UTL_HWTYPE_HMM,hmmRsrc.getNumResourceItems(),1,1,EVc_AnalogPin,UTL::PINTYPE_RF_PIN,false),
            _hmmRsrc(hmmRsrc)
        {
        }
        
        void Initialize(int res_type_id, int first_instance_id) { 
            static int debugging(LTXC::Cosmos::EnvAccess::getInt("LTXC_DEBUG_UTL_RESOURCE_EXEC", 0));
            my_ResourceType  = res_type_id;
            my_FirstResource = first_instance_id;
            if ( my_NumResourcesPerChannel < 1 )
                my_NumResourcesPerChannel = 1;			//	just for protection

            UTL_RESOURCE_MANAGER *pURM = UTL_RESOURCE_MANAGER::GetResourceManager();
            ProcessSlots(pURM, debugging);
            if (debugging) {
                fprintf( stderr, "\t\t ######## Instrument %-20s installed in %d slots with %3d channels per board and %3d resources per channel for a total of %4d resources\n",
                         this->GetResourceTypeName(), (int)installedSlots.numBits(), my_NumChannelsPerBoard, my_NumResourcesPerChannel, my_ResourceNum );
            }
            //	now we know how many instances to make
            //		- 	number of slots time number of channels per board plus the offset
            if ( my_Instances != NULL ) delete [] my_Instances;
            if ( installedSlots.empty() )	
                return; //	no RF found

            //	RF always wants two slots worth of board for 32 ports (instances)
            my_ResourceNum = _hmmRsrc.getNumResourceItems();
            my_Instances = new RESOURCE_DATA[ my_ResourceNum ];
            for(Core::RsrcItemIter rItr(_hmmRsrc); !rItr.atEnd(); ++rItr) {
                int inst((rItr.getInstrInfo().getInstanceIndex()*LTXC::MAX_CHANNELS_PER_HMM)+rItr.getInstrRelativeId());
                int slot(rItr.getInstrInfo().getSlotId());
                const std::string &iName(rItr.getResourceItem().getName());
                int chan(iName.back()-'0');
                my_Instances[inst].SetType( my_InitialLegacyResourceType, pURM->GetBoardSlotInfo(slot).HardwareType);
                my_Instances[inst].SetSlotChan(slot,chan);
                my_Instances[inst].SetInstanceName(*this,inst,iName);
                if (debugging) {
                    fprintf ( stderr, "\t\t ##### Setting up HMM instance %5d of %5d  : slot %3d  channel %3d  :: legacy type %d  hwtype %2d  :: %5d  %-20s\n",
                              inst, my_ResourceNum, slot, chan, my_Instances[inst].GetType(), my_Instances[inst].GetHardwareType(), my_ResourceType, this->GetResourceTypeName());
                }
            }
            if ( debugging ) {
                int		loops = my_ResourceNum;
                for ( int instance = 0;  instance < loops; instance++ ) {
                    const	char *resName	= GetResourceNameFromInstance( instance );
                    int		resNum 			= (resName != NULL ) ? GetResource( resName ) : -1;
                    int 	hw_type 		= (resNum != -1 )    ? GetHardwareTypeFromInstance( GetInstance( resNum ) ) : -1;
                    int		instNum			= GetInstance( resNum );
                    int		resource		= GetResource( instNum );
                    int		slot 			= 0;
                    int		channel 		= 0;
                    GetSlotAndChannel(instance + GetFirstResource(), slot, channel);
                    fprintf ( stderr, "\t ##### GetResource %6d of %6d  name %-20s  :: resource %6d <%5d>  instance %4d :: hardware type %3d  :: instrument %-20s\n",
                              instance + 1, my_ResourceNum, resName, resNum, resource, instNum, hw_type, this->GetResourceTypeName() );
                    fprintf(stderr, "\t\t       GetSlotAndChannel :  slot %3d  channel %4d\n", slot, channel);
                }
                fprintf( stdout, "\n" );
            }
        }

        bool GetIndirectTriggerFlag() const { return true; }
    };
    
    // Cache indexers for the HMM instrument.
    class HmmIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
        const UTL_RESOURCE_DESCRIPTOR &_rsrcDescr;
        const unsigned int _divider;
    public:
        HmmIndexer(const UTL_RESOURCE_DESCRIPTOR &r, unsigned int d=1): _rsrcDescr(r), _divider(d) {}
        ~HmmIndexer() {}
        
        int GetPinInstance(const utl_PinSRec &ps) const {
            return ps.GetInstance() / _divider;
        }
        int GetNumInstances(int) const {
            return _rsrcDescr.GetResourceNum() / _divider;
        }
        HmmIndexer(const HmmIndexer &) = delete;  // No copies
        HmmIndexer &operator=(const HmmIndexer &) = delete; // No assignment
    };

    HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());

    class HMMInsertionLossLookup : public RFSystem::OverlayInsertionLossLookup { 
    public:
        HMMInsertionLossLookup(const int brickHwType) : OverlayInsertionLossLookup(_hmmHwType, brickHwType) {};
        const double getInsertionLoss(const int portUtlResourceNum, const double msrFrequency) {
            const HmmResourceMap &rMap(HmmResourceMap::get());
            const UTL_RESOURCE_MANAGER *utlRsrcManager(rMap.utlResourceMananger());
            const int hmmRsrc(rMap.getMappedRsrcId(portUtlResourceNum));
            int boardSlot(0);
            int boardChannel(0);
            double calVal(0);

            utlRsrcManager->GetSlotAndChannel(portUtlResourceNum, boardSlot, boardChannel);

            if (rMap.isHmmId(hmmRsrc)) {
                const int hmmCalPort(boardChannel);
                if (cacheMan.NominalCalFactor->GetCache() & HMM_NOMINAL_CAL_FACTOR_ALL)
                    calVal = 0; // use insertion loss from HMM one-line diagram
                else {
                    double *tempCalVal(cacheMan.ReadCalFactors->Get(HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN, hmmCalPort, 0, 0, 0, 0, 0, 0, 0, msrFrequency));
                    calVal = *tempCalVal;
                }
            }
            return calVal;
        }

    };
}

void HMM_DRIVER::Initialize(UTL_DRIVER_MODE drvMode)
{
    if (IsDebugActive())
        GetDebugLog()<<"HMM_DRIVER::Initialize(mode="<<drvMode<<")"<<std::endl;

    int numChans(0);
    if (UTL_DRIVER_MODE_RUNTIME == drvMode) {
        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        boardInfo.BoardName    = UTL_BOARD_NAME_HMM;
        boardInfo.PartNumber   = "974-1626";
        boardInfo.HardwareType = GetHardwareType();
        
        Core::Resource hmmRsrc(LTXC::UTL_HWTYPE_HMM);
        HMM_RESOURCE_DESCRIPTOR *rdsc(new HMM_RESOURCE_DESCRIPTOR(hmmRsrc));
        rdsc->AddHardwareType(GetHardwareType(), boardInfo);
        boardInfo.PartNumber   = "979-1626";
        rdsc->AddHardwareType(GetHardwareType(), boardInfo);
        rdsc->SetPrefix("HMM");
        RegisterResource(rdsc);
        
        // Create the HMM RFSetup helper to map Hmm-Overlay and RF-Base pins in the RfSetup object.
        //  This self registers to the UTLRFSetupManager and is used in RF.DefineSetup statements.
        //  This is the primary linkage to allow re-use across all the RF api's.
        HMM_RfSetupHelper::get();
        
        brickIndexer   = new HmmIndexer(*rdsc, MAX_CHANNELS_PER_HMM);
        portModIndexer = new HmmIndexer(*rdsc, MAX_CHANNELS_PER_HMM_PORT);
        channelIndexer = new HmmIndexer(*rdsc);
        numChans = rdsc->GetResourceNum();

        // creates and registers callback for insertion loss
        const HmmResourceMap &hmmMap(HmmResourceMap::get());
        hmmLookup = new HMMInsertionLossLookup(hmmMap.baseHwType());
        
        if (IsDebugActive()) {
            std::ostream &ostr(GetDebugLog());
            ostr<<" HMM Driver initialize: numRsrcs="<<rdsc->GetResourceNum()
                <<" perChan="<<rdsc->GetNumResourcesPerChannel()
                <<" perBrd="<<hmmRsrc.getNumResourceItems()
                <<" chanOffs="<<rdsc->GetChannelOffset()
                <<" type="<<rdsc->GetResourceType()
                <<" ("<<rdsc->GetResourceTypeName()<<")"
                <<std::endl;
            for(int x(rdsc->GetFirstResource()), num(rdsc->GetResourceNum()); --num>=0; x++) {
                int slot,chan;
                rdsc->GetSlotAndChannel(x,slot,chan);
                std::string rName(rdsc->GetResourceName(x));
                int i(rdsc->GetInstance(x));
                ostr<<" ["<<i<<"]:"<<x
                    <<" / "<<rdsc->GetResource(i)
                    <<" :: Slot.Chan "<<slot<<"."<<chan
                    <<" = "<<rName<<" / "<<rdsc->GetResourceNameFromInstance(i)
                    <<" = "<<rdsc->GetResource(rName)
                    <<std::endl;
            }
        }
    }
    // Trigger Hw config and initialize if not already done.
    HMM_HARDWARE::get().initialize(Core::HWContext::getCurrentThreadHWContext());
    
    HMM_XferHelper &measXfer(*new HMM_XferHelper(UTL_RF_SETUP_MANAGER::GetRFSetupManager()));
    HMM_XferHelper &alwsXfer(*new HMM_XferHelper(0)); // Always transfer RF Source setups.
    
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE      = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ_ONLY  = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE      = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ);

    std::set<int> property_set;
    UTL_DRIVER *base_driver = HmmResourceMap::get().baseDriver();
    int numProps(base_driver->GetPropertiesNum());
		for(int i(0); i < numProps; ++i) {
      if(base_driver->GetProperty(i))
        property_set.insert(base_driver->GetProperty(i)->GetID());
    }

    if(property_set.count(UTL_RF_PR_PREPARE)!=0)
      RegisterProperty ( new UTL_HMM_PR_PREPARE               (UTL_RF_PR_PREPARE,             DESCRIPTION_SETUP_ONLY));
    if(property_set.count(UTL_RF_PR_SETUP)!=0)
      RegisterProperty ( new UTL_HMM_PR_SETUP                 (UTL_RF_PR_SETUP,               DESCRIPTION_SETUP_ONLY));
    if(property_set.count(UTL_RF_PR_DIG_MEASURE_SETUP)!=0)
      RegisterProperty ( cacheMan.DigMeasureSetup = new UTL_HMM_PR_DIG_MEASURE_SETUP     (UTL_RF_PR_DIG_MEASURE_SETUP,   DESCRIPTION_SETUP, measXfer));
    if(property_set.count(UTL_RF_PR_USER_MEASURE_SETUP)!=0)
      RegisterProperty ( cacheMan.UserMeasureSetup = new UTL_HMM_PR_USER_MEASURE_SETUP    (UTL_RF_PR_USER_MEASURE_SETUP,  DESCRIPTION_SETUP, measXfer));
    if(property_set.count(UTL_RF_PR_MEASURE_START)!=0)
      RegisterProperty ( cacheMan.MeasureStart = new UTL_HMM_PR_MEASURE_START (UTL_RF_PR_MEASURE_START, DESCRIPTION_SETUP_ONLY, measXfer));
    if(property_set.count(UTL_RF_PR_TIME_DOMAIN_READ_DATA)!=0)
      RegisterProperty ( cacheMan.TimeDomainReadData = new UTL_HMM_PR_TIME_DOMAIN_READ_DATA (UTL_RF_PR_TIME_DOMAIN_READ_DATA, DESCRIPTION_SETUP_ONLY, measXfer));
    if(property_set.count(UTL_RF_PR_TIME_DOMAIN_READ)!=0)
      RegisterProperty ( cacheMan.TimeDomainRead = new UTL_HMM_PR_TIME_DOMAIN_READ (UTL_RF_PR_TIME_DOMAIN_READ, DESCRIPTION_READ, measXfer));
      
      // Default implement everything else as a transfer method.
    if(property_set.count(UTL_RF_PR_AVERAGE_MODE)!=0)
      RegisterProperty ( cacheMan.AverageMode = new UTL_HMM_PR_AVERAGE_MODE   (UTL_RF_PR_AVERAGE_MODE,              DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_ENVELOPE_POWER)!=0)
      RegisterProperty ( new UTL_HMM_PR_ENVELOPE_POWER                  (UTL_RF_PR_ENVELOPE_POWER,            DESCRIPTION_SETUP, measXfer));
    if(property_set.count(UTL_RF_PR_ENVELOPE_POWER_READ)!=0)
      RegisterProperty ( new UTL_HMM_PR_ENVELOPE_POWER_READ             (UTL_RF_PR_ENVELOPE_POWER_READ,       DESCRIPTION_READ,  measXfer, numChans));
    if(property_set.count(UTL_RF_PR_FILTER_TYPE)!=0)
      RegisterProperty ( cacheMan.FilterType = new UTL_HMM_PR_FILTER_TYPE    (UTL_RF_PR_FILTER_TYPE,               DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_FREQUENCY_DOMAIN_READ)!=0)
      RegisterProperty ( cacheMan.FrequencyDomainRead = new UTL_HMM_PR_FREQUENCY_DOMAIN_READ (UTL_RF_PR_FREQUENCY_DOMAIN_READ,     DESCRIPTION_READ,  measXfer));
    if(property_set.count(UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA)!=0)
      RegisterProperty ( cacheMan.FrequencyDomainReadData = new UTL_HMM_PR_FREQUENCY_DOMAIN_READ_DATA (UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA,DESCRIPTION_SETUP_ONLY, measXfer));
    if(property_set.count(UTL_RF_PR_IF_OUTPUT)!=0)
      RegisterProperty ( new UTL_HMM_PR_IF_OUTPUT                       (UTL_RF_PR_IF_OUTPUT,                 DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_IF_OUTPUT_PATH)!=0)
      RegisterProperty ( new UTL_HMM_PR_IF_OUTPUT_PATH                  (UTL_RF_PR_IF_OUTPUT_PATH,            DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_INITIALIZE)!=0)
      RegisterProperty ( new UTL_HMM_PR_INITIALIZE                      (UTL_RF_PR_INITIALIZE,                DESCRIPTION_WRITE));
    if(property_set.count(UTL_RF_PR_LO_FREQUENCY)!=0)
      RegisterProperty ( cacheMan.LOFrequency = new UTL_HMM_PR_LO_FREQUENCY                   (UTL_RF_PR_LO_FREQUENCY,              DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_MEASURE_FREQUENCY)!=0)
      RegisterProperty ( cacheMan.MeasureFrequency = new UTL_HMM_PR_MEASURE_FREQUENCY                   (UTL_RF_PR_MEASURE_FREQUENCY,         DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_MEASURE_LO_FREQUENCY)!=0)
      RegisterProperty ( new UTL_HMM_PR_MEASURE_LO_FREQUENCY (UTL_RF_PR_MEASURE_LO_FREQUENCY,      DESCRIPTION_WRITE_ONLY, measXfer));
    if(property_set.count(UTL_RF_PR_MEASURE_MODE)!=0)
      RegisterProperty ( cacheMan.MeasureMode = new UTL_HMM_PR_MEASURE_MODE   (UTL_RF_PR_MEASURE_MODE,              DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_MEASURE_PERFORMANCE)!=0)
      RegisterProperty ( cacheMan.MeasurePerformance = new UTL_HMM_PR_MEASURE_PERFORMANCE       (UTL_RF_PR_MEASURE_PERFORMANCE,   DESCRIPTION_CACHE_ONLY,measXfer));
    if(property_set.count(UTL_RF_PR_MEASURE_READ)!=0)
      RegisterProperty ( new UTL_HMM_PR_MEASURE_READ                    (UTL_RF_PR_MEASURE_READ,              DESCRIPTION_READ,  measXfer, numChans));
    if(property_set.count(UTL_RF_PR_MEASURE_SETUP)!=0)
      RegisterProperty ( new UTL_HMM_PR_MEASURE_SETUP                   (UTL_RF_PR_MEASURE_SETUP,             DESCRIPTION_SETUP, measXfer));
    if(property_set.count(UTL_RF_PR_NOMINAL_CAL_FACTOR)!=0)
      RegisterProperty ( cacheMan.NominalCalFactor = new UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR> (UTL_RF_PR_NOMINAL_CAL_FACTOR, DESCRIPTION_CACHE_ONLY, RF_NOMINAL_CAL_FACTOR_NONE));
    if(property_set.count(UTL_RF_PR_OVERLAY_CONTROL)!=0)
      RegisterProperty ( cacheMan.OverlayControl = new UTL_HMM_PR_OVERLAY_CONTROL (UTL_RF_PR_OVERLAY_CONTROL,             DESCRIPTION_SETUP_ONLY,  alwsXfer));
    if(property_set.count(UTL_RF_PR_PATH_MODE)!=0)
      RegisterProperty ( cacheMan.PathMode = new UTL_HMM_PR_PATH_MODE      (UTL_RF_PR_PATH_MODE,                 DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_PRECISION)!=0)
      RegisterProperty ( cacheMan.Precision = new UTL_HMM_PR_PRECISION      (UTL_RF_PR_PRECISION,                 DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_READ_CALFACTORS)!=0)
      RegisterProperty ( cacheMan.ReadCalFactors = new UTL_HMM_PR_READ_CALFACTORS	              (UTL_RF_PR_READ_CALFACTORS,       DESCRIPTION_WRITE, measXfer)); 
    if(property_set.count(UTL_RF_PR_READ_IF_CALFACTORS)!=0)
      RegisterProperty ( new UTL_HMM_PR_READ_IF_CALFACTORS              (UTL_RF_PR_READ_IF_CALFACTORS,        DESCRIPTION_READ,  measXfer, numChans));
    if(property_set.count(UTL_RF_PR_SEQUENCE_MODE)!=0)
      RegisterProperty ( new UTL_HMM_PR_SEQUENCE_MODE                   (UTL_RF_PR_SEQUENCE_MODE,             DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_SET_USERCAL)!=0)
      RegisterProperty ( cacheMan.SetUserCal = new UTL_HMM_PR_SET_USERCAL (UTL_RF_PR_SET_USERCAL,               DESCRIPTION_WRITE, measXfer));
    if(property_set.count(UTL_RF_PR_SYNC_MODE)!=0)
      RegisterProperty ( cacheMan.SyncMode = new UTL_HMM_PR_SYNC_MODE         (UTL_RF_PR_SYNC_MODE,             DESCRIPTION_CACHE_ONLY,measXfer));
    if(property_set.count(UTL_RF_PR_TERMINATION)!=0)
      RegisterProperty ( cacheMan.Termination = new UTL_HMM_PR_TERMINATION (UTL_RF_PR_TERMINATION, DESCRIPTION_SETUP_ONLY,measXfer));
    if(property_set.count(UTL_RF_PR_USER_MEASURE_READ)!=0)
      RegisterProperty ( new UTL_HMM_PR_USER_MEASURE_READ               (UTL_RF_PR_USER_MEASURE_READ,         DESCRIPTION_READ,  measXfer));
    if(property_set.count(UTL_RF_PR_USER_MEASURE_READ_DATA)!=0)
      RegisterProperty ( cacheMan.UserMeasureReadData = new UTL_HMM_PR_USER_MEASURE_READ_DATA (UTL_RF_PR_USER_MEASURE_READ_DATA,    DESCRIPTION_SETUP_ONLY, measXfer));
    if(property_set.count(UTL_RF_PR_AVERAGES)!=0)
      RegisterProperty ( cacheMan.Averages = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_AVERAGES,                  DESCRIPTION_CACHE, measXfer, numChans, 1));
    if(property_set.count(UTL_RF_PR_BIN)!=0)
      RegisterProperty ( cacheMan.Bin = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_BIN,                   DESCRIPTION_CACHE_ONLY,measXfer, numChans, 1));
    if(property_set.count(UTL_RF_PR_CARRIER)!=0)
      RegisterProperty ( cacheMan.Carrier = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_CARRIER,     DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_CONVERTER_RATE)!=0)
      RegisterProperty ( cacheMan.ConverterRate = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_CONVERTER_RATE,            DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DECIMATION_RATIO)!=0)
      RegisterProperty ( cacheMan.DecimationRatio = new Xfer_PROPERTY_UNSIGNED_PM1D (UTL_RF_PR_DECIMATION_RATIO,          DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DECIMATION_RATIO_READ)!=0)
      RegisterProperty ( cacheMan.DecimationRatioRead = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_DECIMATION_RATIO_READ, DESCRIPTION_CACHE_ONLY, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DIG_FILTER_FREQUENCY)!=0)
      RegisterProperty ( cacheMan.DigFilterFrequency = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_DIG_FILTER_FREQUENCY,      DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DIG_IF_FREQUENCY)!=0)
      RegisterProperty ( cacheMan.DigIFFrequency = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_DIG_IF_FREQUENCY,          DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DIG_LO_FREQUENCY)!=0)
      RegisterProperty ( cacheMan.DigLOFrequency = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_DIG_LO_FREQUENCY,          DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DIPLEXER_FREQUENCY)!=0)
      RegisterProperty ( cacheMan.DiplexerFrequency = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DIPLEXER_FREQUENCY,        DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DOWN_CONVERSION)!=0)
      RegisterProperty ( cacheMan.DownConversion = new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_DOWN_CONVERSION,           DESCRIPTION_CACHE_ONLY, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DOWN_CONVERSION_READ)!=0)
      RegisterProperty ( cacheMan.DownConversionRead = new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_DOWN_CONVERSION_READ,  DESCRIPTION_CACHE_ONLY, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_FILTER_FREQUENCY)!=0)
      RegisterProperty ( cacheMan.FilterFrequency = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_FILTER_FREQUENCY,          DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_FIR_FILTER)!=0)
      RegisterProperty ( cacheMan.FIRFilter = new Xfer_PROPERTY_BOOL_PM1D (UTL_RF_PR_FIR_FILTER,            DESCRIPTION_CACHE_ONLY,measXfer, numChans));
    if(property_set.count(UTL_RF_PR_FIR_FILTER_COPY)!=0)
      RegisterProperty ( cacheMan.FIRFilterCopy = new Xfer_PROPERTY_BOOL_PM1D (UTL_RF_PR_FIR_FILTER_COPY,       DESCRIPTION_CACHE_ONLY,measXfer, numChans));
    if(property_set.count(UTL_RF_PR_HARMONIC)!=0)
      RegisterProperty ( cacheMan.Harmonic = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_HARMONIC,                  DESCRIPTION_CACHE, measXfer, numChans, 1));
    if(property_set.count(UTL_RF_PR_IF_DSA_GAIN)!=0)
      RegisterProperty ( cacheMan.IFDSAGain = new Xfer_PROPERTY_FLOAT_PM1D  (UTL_RF_PR_IF_DSA_GAIN,           DESCRIPTION_CACHE_ONLY, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_IF_FREQUENCY)!=0)
      RegisterProperty ( cacheMan.IFFrequency = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_FREQUENCY,              DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_IF_GAIN)!=0)
      RegisterProperty ( cacheMan.IFGain = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_GAIN,                   DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_IF_DET_TO_DIG_SLOPE)!=0)
      RegisterProperty ( cacheMan.IFDetSlope = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_DET_TO_DIG_SLOPE,       DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_IF_DET_TO_DIG_OFFSET)!=0)
      RegisterProperty ( cacheMan.IFDetOffset = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_DET_TO_DIG_OFFSET,      DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_IF_RESPONSE)!=0)
      RegisterProperty ( cacheMan.IFResponse = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_IF_RESPONSE,               DESCRIPTION_CACHE_ONLY, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_INVALID_MEASURE_VALUE)!=0)
      RegisterProperty ( cacheMan.InvalidMeasureValue = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_INVALID_MEASURE_VALUE, DESCRIPTION_CACHE_ONLY,measXfer, numChans));
    if(property_set.count(UTL_RF_PR_LO_OFFSET)!=0)
      RegisterProperty ( cacheMan.LOOffset = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_LO_OFFSET,                 DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_LOOPS)!=0)
      RegisterProperty ( cacheMan.Loops = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_LOOPS,                     DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_LOW_SAMPLING)!=0)
      RegisterProperty ( cacheMan.LowSampling = new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_LOW_SAMPLING,              DESCRIPTION_CACHE_ONLY, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_MEASURE_FREQUENCY_STEP)!=0)
      RegisterProperty ( cacheMan.MeasureFrequencyStep = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_FREQUENCY_STEP,    DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_MEASURE_LEVEL)!=0)
      RegisterProperty ( cacheMan.MeasureLevel = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_LEVEL,             DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_MEASURE_LEVEL_OFFSET)!=0)
      RegisterProperty ( cacheMan.MeasureLevelOffset = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_LEVEL_OFFSET,      DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_OCCUPIED_BANDWIDTH)!=0)
      RegisterProperty ( cacheMan.OccupiedBandwidth = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_OCCUPIED_BANDWIDTH,        DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_POWER)!=0)
      RegisterProperty ( cacheMan.Power = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_POWER,                     DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_RECEIVE_PATH)!=0)
      RegisterProperty ( cacheMan.ReceivePath = new Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH>       (UTL_RF_PR_RECEIVE_PATH,              DESCRIPTION_CACHE, measXfer, numChans)); // TODO needs research
    if(property_set.count(UTL_RF_PR_RECEIVE_PATH_FILTER)!=0)
      RegisterProperty ( cacheMan.ReceivePathFilter = new Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH>       (UTL_RF_PR_RECEIVE_PATH_FILTER,   DESCRIPTION_CACHE_ONLY,measXfer, numChans)); // TODO needs research
    if(property_set.count(UTL_RF_PR_RECEIVE_PATH_NO_FILTER)!=0)
      RegisterProperty ( cacheMan.ReceivePathNoFilter = new Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH>       (UTL_RF_PR_RECEIVE_PATH_NO_FILTER,DESCRIPTION_CACHE_ONLY,measXfer, numChans)); // TODO needs research
    if(property_set.count(UTL_RF_PR_RECV_IF_DSA)!=0)
      RegisterProperty ( cacheMan.ReceiveIFDSA = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RECV_IF_DSA,           DESCRIPTION_CACHE_ONLY,measXfer, numChans));
    if(property_set.count(UTL_RF_PR_RECV_RX_DSA)!=0)
      RegisterProperty ( cacheMan.ReceiveRXDSA = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RECV_RX_DSA,           DESCRIPTION_CACHE_ONLY,measXfer, numChans));
    if(property_set.count(UTL_RF_PR_RESOLUTION_BANDWIDTH)!=0)
      RegisterProperty ( cacheMan.ResolutionBandwidth = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_RESOLUTION_BANDWIDTH,      DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_RF_CALFACTOR)!=0)
      RegisterProperty ( cacheMan.CalFactor = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RF_CALFACTOR,              DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_RF_GAIN)!=0)
      RegisterProperty ( cacheMan.Gain = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RF_GAIN,                   DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_SAMPLE_RATE)!=0)
      RegisterProperty ( cacheMan.SampleRate = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SAMPLE_RATE,               DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_SAMPLES)!=0)
      RegisterProperty ( cacheMan.Samples = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_SAMPLES,                   DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_UNDERSAMPLING_FACTOR)!=0)
      RegisterProperty ( cacheMan.UnderSamplingFactor = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_UNDERSAMPLING_FACTOR,  DESCRIPTION_CACHE_ONLY,measXfer, numChans));
    if(property_set.count(UTL_RF_PR_DUT_GAIN)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DUT_GAIN,                  DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_IF_OUTPUT_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_IF_OUTPUT_SETUP,           DESCRIPTION_SETUP, measXfer));
    if(property_set.count(UTL_RF_PR_CONNECTION)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>   (UTL_RF_PR_CONNECTION,  DESCRIPTION_CACHE, alwsXfer, numChans, CONNECT_OFF));
    if(property_set.count(UTL_RF_PR_FREQUENCY_TONE_1)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_FREQUENCY_TONE_1,          DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_FREQUENCY_TONE_2)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_FREQUENCY_TONE_2,          DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_FREQUENCY_TYPE)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE> (UTL_RF_PR_FREQUENCY_TYPE,            DESCRIPTION_CACHE, alwsXfer, numChans, RF_IF_FREQUENCY));
    if(property_set.count(UTL_RF_PR_GENERATOR_COMMAND)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_GENERATOR_COMMAND,         DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_GENERATOR_ID_TONE_1)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_GENERATOR>      (UTL_RF_PR_GENERATOR_ID_TONE_1,       DESCRIPTION_CACHE, alwsXfer, numChans, RF_GENERATOR_NONE));
    if(property_set.count(UTL_RF_PR_GENERATOR_ID_TONE_2)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_GENERATOR>      (UTL_RF_PR_GENERATOR_ID_TONE_2,       DESCRIPTION_CACHE, alwsXfer, numChans, RF_GENERATOR_NONE));
    if(property_set.count(UTL_RF_PR_GENERATOR_LEVEL_TONE_1)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_GENERATOR_LEVEL_TONE_1,    DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_GENERATOR_LEVEL_TONE_2)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_GENERATOR_LEVEL_TONE_2,    DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_LEVEL_TONE_1)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_LEVEL_TONE_1,              DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_LEVEL_TONE_2)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_LEVEL_TONE_2,              DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_QUIET_MODE)!=0)
      RegisterProperty ( new Xfer_PROPERTY_BOOL_S                       (UTL_RF_PR_QUIET_MODE,                DESCRIPTION_WRITE, measXfer));
    if(property_set.count(UTL_RF_PR_MODIFY_CAL_FILE)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT                       (UTL_RF_PR_MODIFY_CAL_FILE,           DESCRIPTION_SETUP, measXfer));
    if(property_set.count(UTL_RF_PR_MODULATION)!=0)
      RegisterProperty ( new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_MODULATION,                DESCRIPTION_WRITE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_NOISE_MEASURE_READ)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_NOISE_MEASURE_READ,        DESCRIPTION_READ,  measXfer));
    if(property_set.count(UTL_RF_PR_NOISE_MEASURE_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_NOISE_MEASURE_SETUP,       DESCRIPTION_SETUP, measXfer));
    if(property_set.count(UTL_RF_PR_NOISE_POWER_COLD)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_NOISE_POWER_COLD,          DESCRIPTION_CACHE, alwsXfer, numChans, RF_SCALAR));
    if(property_set.count(UTL_RF_PR_NOISE_POWER_HOT)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_NOISE_POWER_HOT,           DESCRIPTION_CACHE, alwsXfer, numChans, RF_SCALAR));
    if(property_set.count(UTL_RF_PR_NOISE_SOURCE)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE>   (UTL_RF_PR_NOISE_SOURCE,          DESCRIPTION_WRITE_ONLY, alwsXfer, numChans, RF_NOISE_OFF));
    if(property_set.count(UTL_RF_PR_NOISE_SOURCE_CONNECTION)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>     (UTL_RF_PR_NOISE_SOURCE_CONNECTION,   DESCRIPTION_CACHE, alwsXfer, numChans, CONNECT_OFF));
    if(property_set.count(UTL_RF_PR_NOISE_SOURCE_FREQUENCY)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_NOISE_SOURCE_FREQUENCY,    DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_READ_NOISE_CALFACTORS)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_NOISE_CALFACTORS,  DESCRIPTION_READ,measXfer, numChans)); 
    if(property_set.count(UTL_RF_PR_READ_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML 	              (UTL_RF_PR_READ_SETUP,            DESCRIPTION_SETUP,measXfer)); 
    if(property_set.count(UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS,DESCRIPTION_READ, alwsXfer, numChans)); 
    if(property_set.count(UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS,DESCRIPTION_READ, alwsXfer, numChans)); 
    if(property_set.count(UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS,DESCRIPTION_READ, alwsXfer, numChans)); 
    if(property_set.count(UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS,DESCRIPTION_READ, alwsXfer, numChans)); 
    if(property_set.count(UTL_RF_PR_RF_AWG_EXTERNAL)!=0)
      RegisterProperty ( new Xfer_PROPERTY_BOOL_S                       (UTL_RF_PR_RF_AWG_EXTERNAL,           DESCRIPTION_WRITE, alwsXfer));
    if(property_set.count(UTL_RF_PR_SLICE_SAMPLES)!=0)
      RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_SLICE_SAMPLES,             DESCRIPTION_CACHE, measXfer, numChans));
    if(property_set.count(UTL_RF_PR_SOURCE_ALC_MODE_TONE_1)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_ALC_MODE>       (UTL_RF_PR_SOURCE_ALC_MODE_TONE_1,DESCRIPTION_WRITE_ONLY, alwsXfer, numChans, RF_ALC_TABLE_ON));
    if(property_set.count(UTL_RF_PR_SOURCE_ALC_MODE_TONE_2)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_ALC_MODE>       (UTL_RF_PR_SOURCE_ALC_MODE_TONE_2,DESCRIPTION_WRITE_ONLY, alwsXfer, numChans, RF_ALC_TABLE_ON));
    if(property_set.count(UTL_RF_PR_SOURCE_LEVEL_OFFSET)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_LEVEL_OFFSET,       DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_SOURCE_NOISE_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_NOISE_SETUP,    DESCRIPTION_WRITE_ONLY, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_SOURCE_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SOURCE_SETUP,              DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_SOURCE_PATH)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_SRC_PATH>       (UTL_RF_PR_SOURCE_PATH,               DESCRIPTION_CACHE, alwsXfer, numChans, RF_SRC_PATH_UNKNOWN));
    if(property_set.count(UTL_RF_PR_SOURCE_PERFORMANCE)!=0)
      RegisterProperty ( new Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE>       (UTL_RF_PR_SOURCE_PERFORMANCE,    DESCRIPTION_CACHE_ONLY, alwsXfer, RF_PERFORMANCE_HIGH_LINEARITY));   
    if(property_set.count(UTL_RF_PR_SOURCE_PAPR_TONE_1)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_PAPR_TONE_1,    DESCRIPTION_CACHE_ONLY, alwsXfer, numChans)); 
    if(property_set.count(UTL_RF_PR_SOURCE_PAPR_TONE_2)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_PAPR_TONE_2,    DESCRIPTION_CACHE_ONLY, alwsXfer, numChans)); 
    if(property_set.count(UTL_RF_PR_START)!=0)
      RegisterProperty ( new Xfer_PROPERTY_INT_PINML                    (UTL_RF_PR_START,                 DESCRIPTION_SETUP_ONLY,measXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_1PORT_MEASURE_READ)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_SWEPT_1PORT_MEASURE_READ,  DESCRIPTION_READ,  alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP, DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_2PORT_MEASURE_READ)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_SWEPT_2PORT_MEASURE_READ,  DESCRIPTION_READ,  alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP, DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_S1D                    (UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES,DESCRIPTION_CACHE_ONLY, alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_MEASURE_READ_DATA)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SWEPT_MEASURE_READ_DATA,   DESCRIPTION_SETUP_ONLY, alwsXfer));
    if(property_set.count(UTL_RF_PR_TO_DSP_GAIN_OFFSET)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_TO_DSP_GAIN_OFFSET,        DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_VECTOR_1PORT_MEASURE_READ)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_VECTOR_1PORT_MEASURE_READ, DESCRIPTION_READ,  alwsXfer));
    if(property_set.count(UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP,DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_VECTOR_2PORT_MEASURE_READ)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_VECTOR_2PORT_MEASURE_READ, DESCRIPTION_READ,  alwsXfer));
    if(property_set.count(UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP,DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_VECTOR_MEASURE_READ_DATA)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_VECTOR_MEASURE_READ_DATA,  DESCRIPTION_SETUP_ONLY, alwsXfer));
    if(property_set.count(UTL_RF_PR_VECTOR_RATIO_AVERAGES)!=0)
      RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_VECTOR_RATIO_AVERAGES,     DESCRIPTION_CACHE, alwsXfer, numChans, 1));
    if(property_set.count(UTL_RF_PR_VECTOR_WAIT)!=0)
      RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_VECTOR_WAIT,               DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_WAVEFORM_LOAD)!=0)
      RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_WAVEFORM_LOAD,             DESCRIPTION_READ,  alwsXfer));

    // Register Autocal Loadboard properties (HMM only so not Xfer method)
    RegisterProperty(new UTL_HMM_PR_AUTOCAL_CONNECT                     (UTL_RF_PR_AUTOCAL_CONNECT,                    DESCRIPTION_WRITE_ONLY ));
    RegisterProperty(new UTL_HMM_PR_AUTOCAL_FACTORS_READ                (UTL_RF_PR_AUTOCAL_FACTORS_READ,               DESCRIPTION_READ_ONLY  ));
    RegisterProperty(new UTL_HMM_PR_AUTOCAL_FACTORS_READ_DATA           (UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA,          DESCRIPTION_WRITE_ONLY ));
    RegisterProperty(new UTL_PROPERTY_STRUCT (UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER, DESCRIPTION_CACHE_ONLY ));
//    RegisterProperty(new UTL_PROPERTY_ENUM_S<RF_EXTERNAL_SOURCE> (UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF,     DESCRIPTION_CACHE_ONLY, RF_EXTERNAL_SOURCE_OFF ));
//    RegisterProperty(new UTL_HMM_PR_AUTOCAL_FILEINFO                    (UTL_RF_PR_AUTOCAL_FILEINFO,                   DESCRIPTION_CACHE_ONLY ));
    RegisterProperty(new UTL_HMM_PR_AUTOCAL_CONNECT_MODE                (UTL_RF_PR_AUTOCAL_CONNECT_MODE,               DESCRIPTION_READ_ONLY, numChans));

    RegisterGDTInstrument(new HMM_GDT_Instrument(_hmmHwType));

    if (IsDiagMode())
        hmmDiag = new HMM_DIAG(*this);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_DRIVER::InitializeEntirePropertyCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_DRIVER::InitializeEntirePropertyCache()
{
	// debug
	if (IsDebugActive())
		GetDebugLog()<<"HMM_DRIVER::InitializeEntirePropertyCache()"<<std::endl;;

	// clear cache of each property
  for (short id = 0 ; id < GetPropertiesNum() ; id++)
		if (GetProperty(id))
			GetProperty(id)->InitializeCache();
}

void HMM_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
    if (IsDebugActive())
        GetDebugLog()<<"HMM_DRIVER::ProcessEvent(event="<<driver_event<<")"<<std::endl;
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    
    // process events
    switch(driver_event) {
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
        HMM_RfSetupHelper::get().clearMappings();  // Clear all prior pinmappings.
        break;
        
    case UTL_DRIVER_EVENT_END_OF_TEST:
        break;
        
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        // Default on Clock for all bricks in our area.
        HMM_HARDWARE::get().setSbcClock(hwc, true);
        break;
        
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        HMM_HARDWARE::get().shutdown(hwc); // Shutdown HMM HW on unload.
        break;
        
    case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON:
        break; 
        
    case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF:
        break;
        
    default:
        break;
    }
}
