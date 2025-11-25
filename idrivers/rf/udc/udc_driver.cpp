/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "udc_driver.h" // First include to assure can compile standlalone
#include "support_lib/rf_config/RFConfigManager.h"
#include "config/xseries_udc_brick/UDC_Globals.h"
#include "cosmlib/numeric/EngValue.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "utl_PinML.h" // For utl_PinDriverCache
#include "target_name.h" // for BUILD_ID
#include "udc_hardware.h"
#include "udc_props.h"
#include "UTLXferProperty.h"
#include "rf/diag/RFDiag.h" // For debug flags.

using namespace LTXC;
using namespace mmWave_UpDownConverter;

//*************************************************************
namespace { // Local private space.
    const char UDC_BOARD_NAME[] = "RF_UDC"; // Needs to match configDriver name
    const char DRIVER_NAME[] = "UpDownConverter";
    UTL_PROPERTY_MANAGER *_rfPropMgr(0); // RF PropertyManager
    UDC_DRIVER           *_udcDriver(0);
    int _udcHwType(0);
    int _udcDebugEnable(0);
    
    // Cache indexers for Brick
    const UTL_PROPERTY_PINBASE_INDEXER *brickIndexer  (&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *portModIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    const UTL_PROPERTY_PINBASE_INDEXER *channelIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    
    // UDC is a plugin idriver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    class UDCFactory : public UTL_DRIVER_MANAGER::PluginFactory<UDC_DRIVER> {
    public:
        UDCFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<UDC_DRIVER>(DRIVER_NAME) {
            _rfPropMgr = getPropertyManager();
            _udcDriver = static_cast<UDC_DRIVER*>(getDriver());
        }
        ~UDCFactory() {}
    };
    
    UDCFactory myFac; // Our load-time instantiator.  Replaces the extern C get_driver interface.
}
//********************************************************************
// constructor creates single object
UDC_DRIVER::UDC_DRIVER() :
    UTL_DRIVER(DRIVER_NAME, "rf", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    if (_udcDriver != 0)  // Singleton instance, should only be created once.
        std::cout<<"**** UDC_Driver duplicate instantiation.  System is corrupted."<<std::endl;
    
    _udcDebugEnable = RF_DEBUG_OFF; // setup for debug if applicable
    if (getenv("UDC_DEBUG_FILE"))      _udcDebugEnable |= RF_DEBUG_FILE;
    if (getenv("UDC_DEBUG_TRACE"))     _udcDebugEnable |= RF_DEBUG_TRACE;
    if (getenv("UDC_DEBUG_HARDWARE"))  _udcDebugEnable |= RF_DEBUG_HARDWARE;
    if (getenv("UDC_DEBUG_MODULE"))    _udcDebugEnable |= RF_DEBUG_MODULE;
    if (getenv("UDC_DEBUG_MODULE"))    _udcDebugEnable |= RF_DEBUG_INFO;
    if (getenv("UDC_DEBUG_REGISTER"))  _udcDebugEnable |= RF_DEBUG_REGISTERS;
    if (getenv("UDC_DEBUG_GENERATOR")) _udcDebugEnable |= RF_DEBUG_GENERATORS;
    if (getenv("UDC_DEBUG_DUMP"))      _udcDebugEnable |= RF_DEBUG_DUMP;
    
    if (IsDebugActive())
        GetDebugLog()<<"UDC_DRIVER::UDC_DRIVER()"<<std::endl;
    
    // register all supported hardware types
    _udcHwType = RegisterHardwareType(UTL_HWTYPE_UDC);
}

UDC_DRIVER::~UDC_DRIVER()
{
    if (IsDebugActive())
        GetDebugLog()<<"UDC_DRIVER::~UDC_DRIVER()"<<std::endl;
    
    // Reset / Disable UDC HW on unload.
    UDC_HARDWARE::get().shutdown(Core::HWContext::getCurrentThreadHWContext());
}

bool UDC_DRIVER::IsDiagMode() const
{
    return UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG; 
}

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
namespace { 
    // Private helper objects: 
    //---------------------------------------------------------------------------------------------
    // Udc ResourceMap: Used before TestProgram / PinMap are setup.   
    class UdcResourceMap { // UDC ResourceMap is static-const.  It is built upon access (1st time).
        typedef std::map<int, int> URsrcMap;
        URsrcMap m_map;  // UTL::Resource to UTL::Resource.  Both ways [udc] = base, [base] = udc.
        Cosmos::BitMask m_udcRsrcs;  // These are the Udc UTL::Resource's

        int         m_baseHwType; // HwType of base RF resource the Udc overlays.  CANNOT mix types.
        UTL_DRIVER *m_baseDriver; //  Base Driver.
        
        UdcResourceMap();
        ~UdcResourceMap() {}
    public:
        static const UdcResourceMap &get() {
            static UdcResourceMap *self(new UdcResourceMap); // Compiler assures one time thread-safe instantiation.
            return *self;
        }
        
        int         baseHwType() const { return m_baseHwType; }
        UTL_DRIVER *baseDriver() const { return m_baseDriver; }
        bool isUdcId (int rsrcId) const { return m_udcRsrcs[rsrcId]; }		
        int  getMappedRsrcId(int rsrcId) const {
            URsrcMap::const_iterator itr(m_map.find(rsrcId));
            return itr != m_map.end() ? itr->second : -1;
        }
        
        UdcResourceMap(const UdcResourceMap&) = delete;
        UdcResourceMap &operator=(const UdcResourceMap&) = delete;
    };
    
    //---------------------------------------------------------------------------------------------
    // RFSetupHelper builds and manages the PinML maps between Overlay to RFPort pins.
    //  It supports runtime building and restarts from scratch on any AdapterBoard reload.
    class UDC_RfSetupHelper : public UTL_RF_SETUP::OVERLAY_HELPER {
        typedef std::vector<int> RsrcArr;
        typedef std::map<RsrcArr, UTL::PinM> PinMTable;
        typedef std::map<const utl_IPinML, utl_IPinML> CacheTable;
        Cosmos::Mutex _mu;
        PinMTable  _pinMTable;
        CacheTable _iPinMLCache;
        
        UDC_RfSetupHelper(): OVERLAY_HELPER(UDC_DRIVER::GetHardwareType()) { }
        ~UDC_RfSetupHelper() { }
    public:
        static UDC_RfSetupHelper &get() {
            static UDC_RfSetupHelper *self(new UDC_RfSetupHelper); // Compiler assures 1 time thread-safe construction.
            return *self;
        }
        
        void clearMappings() {
            Cosmos::Mutex::Lock lock(_mu);
            if (_udcDriver->IsDebugActive())
                _udcDriver->GetDebugLog()<<"UDC::RFSetupHelper::clearMappings: basePins:"<<_pinMTable.size()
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
                if (_udcDriver->IsDebugActive())
                    _udcDriver->GetDebugLog()<<"UDC::RFSetupHelper::getBasePin: created pin:"<<basePin<<std::endl;
            }
            return basePin;
        }
        
        bool adjustPins(PinML &basePins, PinML &overPins, utl_HWAttr &hwTypes, RF_SETUP_MODE, RF_RESOURCE_MODE);
        bool findBaseIPins(const utl_IPinML&, XferPropInfo::XferPins&);
    };
    
    //---------------------------------------------------------------------------------------------
    // XferPropHelper re-directs UDC driver calls to RFPort driver.
    class UDC_XferPropHelper : public UTL::XferPropInfo::Helper {
    public:
        UDC_XferPropHelper() {}
        ~UDC_XferPropHelper() {}

        bool isXferNeeded(const UTL::XferPropInfo&) const { 
            return true;
        }
        void fillInfo(UTL::XferPropInfo &xInfo) const {
            const UdcResourceMap &udcMap(UdcResourceMap::get());
            setToDriver(xInfo, udcMap.baseDriver());
            if (xInfo.toDriver() && xInfo.fromProp()) {
                UTL_PROPERTY *toProp(xInfo.toDriver()->GetProperty(xInfo.fromProp()->GetID()));
                if (toProp) {
                    int expType(xInfo.fromProp()->GetValueType());
                    if ((expType < 0) || (expType == toProp->GetValueType())) {
                        if (xInfo.getIPinML().Valid())  // Need to remap pins.
                            if (!UDC_RfSetupHelper::get().findBaseIPins(xInfo.getIPinML(), accessPins(xInfo))) {
                                xInfo.genPinsError();
                                return; 
                            }
                        setToProp(xInfo, toProp); // Set To Prop/HwType and return.
                        if ((xInfo.getHwType() < 0) || (xInfo.getHwType() == _udcHwType))
                            setToHwType(xInfo, udcMap.baseHwType());
                        return; 
                    }
                    xInfo.genTypeError();
                }
            }
            xInfo.genPropError();
        }
        
        std::ostream *displayOverhead() const {
            return _udcDriver->IsDebugActive() ? &_udcDriver->GetDebugLog() : 0;
        }
    };
}

//------------------------------------------------------------------------------------------------------
UdcResourceMap::UdcResourceMap(): m_baseHwType(-1), m_baseDriver(0)
{
    RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
    if (!rfConfig.isConfigValid()) return;
    
    UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::GetResourceManager());
    Core::Resource udcRsrcs("UDC"); 
    for(Core::RsrcItemIter rItr(udcRsrcs); !rItr.atEnd(); ++rItr) {
        const RFSystem::RfConnectionList &cList(rfConfig.getInterposerList(rItr.getResourceItem()));
        const RFSystem::RfConnection *rCon(!cList.empty() ? cList.front() : 0);
        if (rCon != 0) {
            int cSeqSize(rCon->getConnectionSequence().size());
            int udcURnum(utlRMgr->GetResource(rCon->getSrc().getName()));
            if (udcURnum<0 && cSeqSize>0)
                udcURnum = utlRMgr->GetResource(rCon->getConnectionSequence()[0].cString());
            int basURnum(utlRMgr->GetResource(rCon->getDest().getName()));
            if (basURnum<0 && cSeqSize>1)
                basURnum = utlRMgr->GetResource(rCon->getConnectionSequence()[cSeqSize-1].cString());

            if (udcURnum < 0 || basURnum < 0) {
                std::cout<<"**** UDC Connection mapping did not resolve to valid UTL_Resources:"
                         <<" Num="<<udcURnum<<" name="<<rCon->getSrc().getName()
                         <<" Num="<<basURnum<<" name="<<rCon->getDest().getName();
                if (cSeqSize > 1) 
                    std::cout<<", "<<rCon->getConnectionSequence()[0]<<" : "<<rCon->getConnectionSequence()[cSeqSize-1];
                std::cout<<std::endl;
                m_map.clear(); // clearmap and stop.
                return; 
            }

            if (m_baseHwType == -1) m_baseHwType = utlRMgr->GetHardwareType(basURnum);
            else if (m_baseHwType != utlRMgr->GetHardwareType(basURnum)) {
                std::cout<<"********************************************************\n"
                         <<"**** UDC RFchannel mapping contains mixed types and is not supported.\n"
                         <<"********************************************************\n"
                         <<std::endl;
                m_map.clear(); // clearmap and stop.
                return; 
            }
            m_map[udcURnum] = basURnum;
            m_map[basURnum] = udcURnum;
            m_udcRsrcs += udcURnum;
        }
    }
    m_baseDriver = _rfPropMgr->GetDriver(UTL_RF_PR_PREPARE, m_baseHwType);
    
    if (_udcDriver->IsDebugActive()) {
        std::ostream &ostr(_udcDriver->GetDebugLog());
        ostr<<"UdcRsrcMap: "<<_udcDriver->GetGenericName()<<"."<<_udcDriver->GetDriverName()<<" Type:"<<_udcHwType
            <<" ver:"<<_udcDriver->GetDriverVersion()
            <<" => "<<m_baseDriver->GetGenericName()<<"."<<m_baseDriver->GetDriverName()<<" Type:"<<m_baseHwType
            <<" ver:"<<m_baseDriver->GetDriverVersion()
            <<"\n";
        for(URsrcMap::const_iterator itr(m_map.begin()), etr(m_map.end()); itr != etr; ++itr)
            ostr<<"   ["<<itr->first<<"] = "<<itr->second<<"\n";
        ostr<<std::endl;
    }
}

bool UDC_RfSetupHelper::adjustPins(PinML &basePins, PinML &overPins, utl_HWAttr &hwAttr, RF_SETUP_MODE, RF_RESOURCE_MODE)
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
    const UdcResourceMap &udcMap(UdcResourceMap::get());
    hwAttr += udcMap.baseHwType(); // Grow the HwType to include the base RFPins.
    
    // Our builder only runs when the pins are Udc-OverlayPins
    // In this case we need to build basePins in same order as overPins.
    //  This way all svarrayMxD indexing of parameter data works transparently.
    Sites saveSites(ActiveSites);
    RunTime.SetActiveSites(EnabledSites); // Set to all enabled sites so iterations pick up all values.
    int num_pins(ipins.GetNumPins());
    UnsignedM1D baseRsrcs(num_pins,-1);
    utl_IPinMLIter i_pin(ipins.Begin());
    utl_IRWUnsignedM1DIter i_baseRsrc(baseRsrcs, i_pin);
    for( ; !i_pin.End(); ++i_pin) 
        *i_baseRsrc = udcMap.getMappedRsrcId(i_pin->GetResource());
    
    int numSites(LoadedSites.GetLargestSite()); // loop sites
    std::vector<int> rsrcArr(numSites + 1, -1);  // initialize to all -1's
    for(int pinIdx(0); pinIdx < overPins.GetNumPins(); ++pinIdx) {
        for(SiteIter site(ActiveSites.Begin()); !site.End(); ++site)
            rsrcArr[int(*site)] = baseRsrcs[*site][pinIdx];
        basePins += getBasePin(std::string(overPins[pinIdx].GetName())+"_BASE", rsrcArr);
    }
    RunTime.SetActiveSites(saveSites);
    if (_udcDriver->IsDebugActive())
        _udcDriver->GetDebugLog()<<"UDC::RFSetupHelper::adjustPins: "<<" basePins= "<<basePins<<" overPins= "<<overPins<<std::endl;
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

bool UDC_RfSetupHelper::findBaseIPins(const utl_IPinML &udcPins, XferPropInfo::XferPins &xPins)
{
    Cosmos::Mutex::Lock lock(_mu);
    utl_IPinML &basePins(_iPinMLCache[udcPins]); // Auto insert new entry
    bool rebuild(basePins.GetNumSRecs() != udcPins.GetNumSRecs());
    const utl_PinDriverCache *pCache(udcPins.GetCache());                        
    if (rebuild) { // need to (re)build xfer pins.
        const UdcResourceMap &resMap(UdcResourceMap::get());
        UTL_PinResDef *rTbl(new UTL_PinResDef[pCache->GetNumRecs()]);
        int usedRecs(0), mappedRecs(0);
        for(int pi(0); pi < pCache->GetNumPins(); ++pi)
            for(int si(0); si < pCache->GetNumSites(); ++si) {
                const utl_PinSRec &sRec(pCache->GetPinRec(SITE(SITE_1 + si), pi));
                UTL_PinResDef &rDef(rTbl[usedRecs++]);                                
                rDef = sRec;
                if (resMap.isUdcId(rDef.Res)) {
                    rDef.Res = resMap.getMappedRsrcId(rDef.Res);
                    mappedRecs++;
                }
            }
        basePins = UTL_GetIPinMLFromResources(rTbl,usedRecs);
        delete [] rTbl;
    }
    xPins.iPins = &basePins; // xferPins gets a pointer the const IPinML
    
    if (_udcDriver->IsDebugActive()) {
        std::ostream &ostr(_udcDriver->GetDebugLog());
        ostr<<"UDC::RFSetupHelper::findBaseIPins: "<<pCache->GetParent()<<" Pgid:"<<pCache->GetPgid()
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

//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
// Static global get methods:
UDC_DRIVER &UDC_DRIVER::get() { return *_udcDriver; } // Auto created on library load.

int                   UDC_DRIVER::GetHardwareType()    { return _udcHwType;   }
UTL_PROPERTY_MANAGER *UDC_DRIVER::GetRFPropManager()   { return _rfPropMgr; }
UTL_DRIVER           *UDC_DRIVER::GetBaseRFPinDriver() { return UdcResourceMap::get().baseDriver(); }

bool                  UDC_DRIVER::IsDebugActive(int f) { return (_udcDebugEnable & f) != 0; }
std::ostream         &UDC_DRIVER::GetDebugLog()        { return std::cout; }

const UTL_PROPERTY_PINBASE_INDEXER &UDC_DRIVER::PerBrickIndexer()   { return *brickIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &UDC_DRIVER::PerPortModIndexer() { return *portModIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &UDC_DRIVER::PerChannelIndexer() { return *channelIndexer; }

// We are only loaded if the RF_UDC configDriver exists, so simply set our 
//  board name for the DriverManager to see what instrument we are associated with.
void UDC_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    if (IsDebugActive())
        GetDebugLog()<<"UDC_DRIVER::SetBoardIDs()"<<std::endl;
    
    OkayToUnload = UDC_HARDWARE::get().getNumBricks() == 0; 
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_BOARD_NAME_UDC);
    
    if (IsDebugActive())
        GetDebugLog()<<"  UNLOAD="<<(OkayToUnload?"YES":"NO")
                     <<"  RFConfig="<<(RFSystem::HwConfigTable::get().isConfigValid()?"Good":"**NotValid**")
                     <<std::endl;
}

//-------------------------------------------------------------------------------------------------------
namespace {
    // Cache indexers for the UDC instrument.
    class UdcIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
        const UTL_RESOURCE_DESCRIPTOR &_rsrcDescr;
        const unsigned int _divider;
    public:
        UdcIndexer(const UTL_RESOURCE_DESCRIPTOR &r, unsigned int d=1): _rsrcDescr(r), _divider(d) {}
        ~UdcIndexer() {}
        
        int GetPinInstance(const utl_PinSRec &ps) const {
            return ps.GetInstance() / _divider;
        }
        int GetNumInstances(int) const {
            return _rsrcDescr.GetResourceNum() / _divider;
        }
        UdcIndexer(const UdcIndexer &) = delete;  // No copies
        UdcIndexer &operator=(const UdcIndexer &) = delete; // No assignment
    };
}

void UDC_DRIVER::Initialize(UTL_DRIVER_MODE drvMode)
{
    if (IsDebugActive())
        GetDebugLog()<<"UDC_DRIVER::Initialize(mode="<<drvMode<<")"<<std::endl;
    
    int numChans(0);
    if (UTL_DRIVER_MODE_RUNTIME == drvMode) {
        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        boardInfo.BoardName    = UTL_BOARD_NAME_UDC;
        boardInfo.PartNumber   = "974-1810";
        boardInfo.HardwareType = GetHardwareType();
        
        UTL_RESOURCE_DESCRIPTOR *rdsc(new UTL_RESOURCE_DESCRIPTOR(UTL_HWTYPE_UDC, MAX_CHANNELS_PER_UDC, 
                                                                  1, 1, EVc_AnalogPin, UTL::PINTYPE_RF_PIN));
        rdsc->AddHardwareType(GetHardwareType(), boardInfo);
        rdsc->SetPrefix("UDC");
        RegisterResource(rdsc);
        
        // Create the Udc RFSetup helper to map Udc-Overlay and RF-Base pins in the RfSetup object.
        //  This self registers to the UTLRFSetupManager and is used in RF.DefineSetup statements.
        //  This is the primary linkage to allow re-use across all the RF api's.
        UDC_RfSetupHelper::get();
        
        brickIndexer   = new UdcIndexer(*rdsc, MAX_CHANNELS_PER_UDC);
        portModIndexer = new UdcIndexer(*rdsc, MAX_CHANNELS_PER_UDC_PORT);
        channelIndexer = new UdcIndexer(*rdsc);
        numChans = rdsc->GetResourceNum();
    }
    // Trigger Hw config and initialize if not already done.
    UDC_HARDWARE::get().initialize(Core::HWContext::getCurrentThreadHWContext());
    
    UDC_XferPropHelper &xferHelper(*new UDC_XferPropHelper());
    
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE      = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ_ONLY  = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE      = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
    UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ);
    
    RegisterProperty ( new UTL_RFUpDown_PR_PREPARE               (UTL_RF_PR_PREPARE,             DESCRIPTION_SETUP_ONLY));
    RegisterProperty ( new UTL_RFUpDown_PR_SETUP                 (UTL_RF_PR_SETUP,               DESCRIPTION_SETUP_ONLY));
    //RegisterProperty ( new UTL_RFUpDown_PR_SOURCE_SETUP          (UTL_RF_PR_SOURCE_SETUP,        DESCRIPTION_SETUP));
    //RegisterProperty ( new UTL_RFUpDown_PR_USER_MEASURE_SETUP    (UTL_RF_PR_USER_MEASURE_SETUP,  DESCRIPTION_SETUP));
    //RegisterProperty ( new UTL_RFUpDown_PR_DIG_MEASURE_SETUP     (UTL_RF_PR_DIG_MEASURE_SETUP,   DESCRIPTION_SETUP));
    //RegisterProperty ( new UTL_RFUpDown_PR_MEASURE_START         (UTL_RF_PR_MEASURE_START,       DESCRIPTION_SETUP_ONLY));
    //RegisterProperty ( new UTL_RFUpDown_PR_TIME_DOMAIN_READ_DATA (UTL_RF_PR_TIME_DOMAIN_READ_DATA, DESCRIPTION_SETUP_ONLY));
    //RegisterProperty ( new UTL_RFUpDown_PR_TIME_DOMAIN_READ      (UTL_RF_PR_TIME_DOMAIN_READ,      DESCRIPTION_READ));
    
    // Default implement everything else as a transfer method.
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_AVERAGE_MODE>   (UTL_RF_PR_AVERAGE_MODE,              DESCRIPTION_CACHE, xferHelper, numChans,RF_AVERAGE_UTP));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_AVERAGES,                  DESCRIPTION_CACHE, xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_BIN,                   DESCRIPTION_CACHE_ONLY,xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_CARRIER,                   DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>     (UTL_RF_PR_CONNECTION,                DESCRIPTION_CACHE, xferHelper, numChans,CONNECT_OFF));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_CONVERTER_RATE,            DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_DECIMATION_RATIO,          DESCRIPTION_CACHE, xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_DECIMATION_RATIO_READ, DESCRIPTION_CACHE_ONLY,xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DIG_FILTER_FREQUENCY,      DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DIG_IF_FREQUENCY,          DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DIG_LO_FREQUENCY,          DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_DIG_MEASURE_SETUP,         DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DIPLEXER_FREQUENCY,        DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_DOWN_CONVERSION,           DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_DOWN_CONVERSION_READ,  DESCRIPTION_CACHE_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DUT_GAIN,                  DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_ENVELOPE_POWER,            DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_ENVELOPE_POWER_READ,       DESCRIPTION_READ,  xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_FILTER_FREQUENCY,          DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE>    (UTL_RF_PR_FILTER_TYPE,               DESCRIPTION_CACHE, xferHelper, numChans,RF_FILTER_LOW_PASS));
    RegisterProperty ( new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_FIR_FILTER,            DESCRIPTION_CACHE_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_FIR_FILTER_COPY,       DESCRIPTION_CACHE_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_FREQUENCY_DOMAIN_READ,     DESCRIPTION_READ,  xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA,DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_FREQUENCY_TONE_1,          DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_FREQUENCY_TONE_2,          DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_FREQUENCY_TYPE> (UTL_RF_PR_FREQUENCY_TYPE,            DESCRIPTION_CACHE, xferHelper, numChans,RF_IF_FREQUENCY));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_GENERATOR_COMMAND,         DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_GENERATOR>      (UTL_RF_PR_GENERATOR_ID_TONE_1,       DESCRIPTION_CACHE, xferHelper, numChans,RF_GENERATOR_NONE));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_GENERATOR>      (UTL_RF_PR_GENERATOR_ID_TONE_2,       DESCRIPTION_CACHE, xferHelper, numChans,RF_GENERATOR_NONE));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_GENERATOR_LEVEL_TONE_1,    DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_GENERATOR_LEVEL_TONE_2,    DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_HARMONIC,                  DESCRIPTION_CACHE, xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_DSA_GAIN,           DESCRIPTION_CACHE_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_FREQUENCY,              DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_GAIN,                   DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_DET_TO_DIG_SLOPE,       DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_DET_TO_DIG_OFFSET,      DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>     (UTL_RF_PR_IF_OUTPUT,                 DESCRIPTION_CACHE, xferHelper, numChans,CONNECT_OFF));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_IF_OUTPUT>      (UTL_RF_PR_IF_OUTPUT_PATH,            DESCRIPTION_CACHE, xferHelper, numChans,RF_IF_TO_ANALOG_MONITOR));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_IF_OUTPUT_SETUP,           DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_RESPONSE,               DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_INT                          (UTL_RF_PR_INITIALIZE,                DESCRIPTION_WRITE, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_INVALID_MEASURE_VALUE, DESCRIPTION_CACHE_ONLY,xferHelper, numChans,UTL_FAIL_VALUE));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_LEVEL_TONE_1,              DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_LEVEL_TONE_2,              DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_LO_FREQUENCY,              DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_LO_OFFSET,                 DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_LOOPS,                     DESCRIPTION_CACHE, xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_LOW_SAMPLING,              DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_FREQUENCY,         DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_FREQUENCY_STEP,    DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_LEVEL,             DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_LEVEL_OFFSET,      DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_MEASURE_LO_FREQUENCY,      DESCRIPTION_WRITE, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_MEASURE_MODE>   (UTL_RF_PR_MEASURE_MODE,              DESCRIPTION_CACHE, xferHelper, numChans,RF_SCALAR));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE>       (UTL_RF_PR_MEASURE_PERFORMANCE,   DESCRIPTION_CACHE_ONLY,xferHelper,RF_PERFORMANCE_HIGH_LINEARITY));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_READ,              DESCRIPTION_READ,  xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_MEASURE_SETUP,             DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_INT_PINML                    (UTL_RF_PR_MEASURE_START,             DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT                       (UTL_RF_PR_MODIFY_CAL_FILE,           DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_MODULATION,                DESCRIPTION_WRITE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_NOISE_MEASURE_READ,        DESCRIPTION_READ,  xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_NOISE_MEASURE_SETUP,       DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_NOISE_POWER_COLD,          DESCRIPTION_CACHE, xferHelper, numChans,RF_SCALAR));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_NOISE_POWER_HOT,           DESCRIPTION_CACHE, xferHelper, numChans,RF_SCALAR));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE>   (UTL_RF_PR_NOISE_SOURCE,          DESCRIPTION_WRITE_ONLY,xferHelper, numChans,RF_NOISE_OFF));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>     (UTL_RF_PR_NOISE_SOURCE_CONNECTION,   DESCRIPTION_CACHE, xferHelper, numChans,CONNECT_OFF));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_NOISE_SOURCE_FREQUENCY,    DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR>(UTL_RF_PR_NOMINAL_CAL_FACTOR,    DESCRIPTION_CACHE_ONLY,xferHelper,RF_NOMINAL_CAL_FACTOR_NONE));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_OCCUPIED_BANDWIDTH,        DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_PATH_MODE>      (UTL_RF_PR_PATH_MODE,                 DESCRIPTION_CACHE, xferHelper, numChans,RF_PATH_NORMAL));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_POWER,                     DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_PRECISION>      (UTL_RF_PR_PRECISION,                 DESCRIPTION_CACHE, xferHelper, numChans,RF_LOW_PRECISION));
    RegisterProperty ( new Xfer_PROPERTY_BOOL_S                       (UTL_RF_PR_QUIET_MODE,                DESCRIPTION_WRITE, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML 	              (UTL_RF_PR_READ_CALFACTORS,       DESCRIPTION_WRITE_ONLY,xferHelper)); 
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_IF_CALFACTORS,     DESCRIPTION_READ_ONLY,xferHelper, numChans)); 
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_NOISE_CALFACTORS,  DESCRIPTION_READ_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML 	              (UTL_RF_PR_READ_SETUP,            DESCRIPTION_SETUP_ONLY,xferHelper)); 
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS,DESCRIPTION_READ_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS,DESCRIPTION_READ_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS,DESCRIPTION_READ_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS,DESCRIPTION_READ_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH>       (UTL_RF_PR_RECEIVE_PATH,              DESCRIPTION_CACHE, xferHelper, numChans,RF_RCV_PATH_UNKNOWN));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH>       (UTL_RF_PR_RECEIVE_PATH_FILTER,   DESCRIPTION_CACHE_ONLY,xferHelper, numChans,RF_RCV_PATH_1));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH>       (UTL_RF_PR_RECEIVE_PATH_NO_FILTER,DESCRIPTION_CACHE_ONLY,xferHelper, numChans,RF_RCV_PATH_1));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RECV_IF_DSA,           DESCRIPTION_CACHE_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RECV_RX_DSA,           DESCRIPTION_CACHE_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RESOLUTION_BANDWIDTH,      DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_BOOL_S                       (UTL_RF_PR_RF_AWG_EXTERNAL,           DESCRIPTION_WRITE, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RF_CALFACTOR,              DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RF_GAIN,                   DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SAMPLE_RATE,               DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_SAMPLES,                   DESCRIPTION_CACHE, xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE>  (UTL_RF_PR_SEQUENCE_MODE,             DESCRIPTION_CACHE, xferHelper, numChans,RF_SEQUENCE_INTERNAL));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT                       (UTL_RF_PR_SET_USERCAL,               DESCRIPTION_WRITE, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_SLICE_SAMPLES,             DESCRIPTION_CACHE, xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_ALC_MODE>       (UTL_RF_PR_SOURCE_ALC_MODE_TONE_1,DESCRIPTION_WRITE_ONLY,xferHelper, numChans,RF_ALC_TABLE_ON));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_ALC_MODE>       (UTL_RF_PR_SOURCE_ALC_MODE_TONE_2,DESCRIPTION_WRITE_ONLY,xferHelper, numChans,RF_ALC_TABLE_ON));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_LEVEL_OFFSET,       DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_NOISE_SETUP,    DESCRIPTION_WRITE_ONLY,xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SOURCE_SETUP,              DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_SRC_PATH>       (UTL_RF_PR_SOURCE_PATH,               DESCRIPTION_CACHE, xferHelper, numChans,RF_SRC_PATH_UNKNOWN));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE>       (UTL_RF_PR_SOURCE_PERFORMANCE,    DESCRIPTION_CACHE_ONLY,xferHelper,RF_PERFORMANCE_HIGH_LINEARITY));
    RegisterProperty ( new Xfer_PROPERTY_INT_PINML                    (UTL_RF_PR_START,                 DESCRIPTION_SETUP_ONLY,xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_SWEPT_1PORT_MEASURE_READ,  DESCRIPTION_READ,  xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP, DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_SWEPT_2PORT_MEASURE_READ,  DESCRIPTION_READ,  xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP, DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_S1D                    (UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES,DESCRIPTION_CACHE_ONLY,xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SWEPT_MEASURE_READ_DATA,   DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_ENUM_S<RF_SYNC_MODE>         (UTL_RF_PR_SYNC_MODE,             DESCRIPTION_CACHE_ONLY,xferHelper,RF_SYNC_MODE_SYNCHRONOUS));
    RegisterProperty ( new Xfer_PROPERTY_INT_PINML                    (UTL_RF_PR_TERMINATION,           DESCRIPTION_SETUP_ONLY,xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_TIME_DOMAIN_READ,          DESCRIPTION_READ,  xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_TIME_DOMAIN_READ_DATA,     DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_TO_DSP_GAIN_OFFSET,        DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_UNDERSAMPLING_FACTOR,  DESCRIPTION_CACHE_ONLY,xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_USER_MEASURE_READ,         DESCRIPTION_READ,  xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_USER_MEASURE_READ_DATA,    DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_USER_MEASURE_SETUP,        DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_VECTOR_1PORT_MEASURE_READ, DESCRIPTION_READ,  xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP,DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D                   (UTL_RF_PR_VECTOR_2PORT_MEASURE_READ, DESCRIPTION_READ,  xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP,DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_VECTOR_MEASURE_READ_DATA,  DESCRIPTION_SETUP, xferHelper));
    RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_VECTOR_RATIO_AVERAGES,     DESCRIPTION_CACHE, xferHelper, numChans,1));
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_VECTOR_WAIT,               DESCRIPTION_CACHE, xferHelper, numChans));
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_WAVEFORM_LOAD,             DESCRIPTION_READ,  xferHelper));

    if (IsDiagMode())
        RegisterDiagProperties();
}

void UDC_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
    if (IsDebugActive())
        GetDebugLog()<<"UDC_DRIVER::ProcessEvent(event="<<driver_event<<")"<<std::endl;
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    
    // process events
    switch(driver_event) {
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
        //RAVENHW->FindDIGResources();            
        //RAVENAwgExternal->InitializeCache();
        UDC_RfSetupHelper::get().clearMappings();  // Clear all prior pinmappings.
        break;
        
    case UTL_DRIVER_EVENT_END_OF_TEST:
        // make sure to turn on the SBC clock
        //if (RAVENQuietMode)
        //RAVENQuietMode->Write(false);
        break;
        
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        // Default on Clock for all bricks in our area.
        UDC_HARDWARE::get().setSbcClock(hwc, true);
        break;
        
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        UDC_HARDWARE::get().shutdown(hwc); // Shutdown UDC HW on unload.
        break;
        
    case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON:
        //for (RF_GENERATOR gen = RF_GENERATOR_1; gen <= RF_GENERATOR_2; ++gen) {
        //if (RAVENHW->GetGenerator(gen)) //
        //if(RAVENHW->GetGenerator(gen)->CanModulate())
        //					RAVENHW->GetGenerator(gen)->SetModulation(true);
        //}
        break; 
        
    case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF:
        //for (RF_GENERATOR gen = RF_GENERATOR_1; gen <= RF_GENERATOR_2; ++gen) {
        //if (RAVENHW->GetGenerator(gen)) //
        //if(RAVENHW->GetGenerator(gen)->CanModulate())
        //					RAVENHW->GetGenerator(gen)->SetModulation(false);
        //}
        break;
        
    default:
        break;
    }
}
