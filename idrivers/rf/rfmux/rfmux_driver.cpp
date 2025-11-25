/*
 * @file rfmux_driver.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          05/30/2023           Added UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF support.
 *@author Joao Mendes               02/01/2022           Added HARDWARE,BRICK and MODULE classes
 *@author Venkat Kandasamy          12/13/2022           Created skeleton Idriver based on HMM.
 *
 */

#include "rfmux_driver.h" // First include to assure can compile standlalone
#include "support_lib/rf_config/RFConfigManager.h"
#include "config/xseries_rfmux/RFMUX_Globals.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "utl_PinML.h"   // For utl_PinDriverCache
#include "target_name.h" // for BUILD_ID

#include "rfmux_hardware.h"
#include "rfmux_cache_manager.h"
#include "rf/diag/RFDiag.h"                     // For debug flags.
#include "support_lib/rf/rf_properties.h" //for RFS::PROPERTIES
#include "support_lib/rf/rfLicenseSupport.h"
#include "rfmux_gdt.h"
#include "rfmux_common_api.h"
#include "rfmux_noise_api.h"
#include "rfmux_swept_api.h"

#include "support_lib/data_buffer/namedBufferPerPin.h"


using namespace LTXC;
using namespace RFMUX;

//*************************************************************
namespace RFMUX
{                                             // Local private space.
  const char RFMUX_BOARD_NAME[] = "PORTEXP"; // Needs to match configDriver name
  const char DRIVER_NAME[] = "PORTEXP";
  UTL_PROPERTY_MANAGER *_rfPropMgr(0); // RF PropertyManager
  RFMUX_DRIVER *_rfmuxDriver(0);
  int _rfmuxHwType(0);
  int _rfmuxDebugEnable(0);

  // Cache indexers for Brick
  const UTL_PROPERTY_PINBASE_INDEXER *brickIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
  const UTL_PROPERTY_PINBASE_INDEXER *portModIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
  const UTL_PROPERTY_PINBASE_INDEXER *channelIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

  // RFMUX is a plugin idriver.  It is loaded by our instrument ConfigDriver.
  //  This eliminates the "extern C get_<>_driver_instance() method.
  class RFMUXFactory : public UTL_DRIVER_MANAGER::PluginFactory<RFMUX_DRIVER>
  {
  public:
    RFMUXFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<RFMUX_DRIVER>(DRIVER_NAME)
    {
      _rfPropMgr = getPropertyManager();
      _rfmuxDriver = static_cast<RFMUX_DRIVER *>(getDriver());
    }
    ~RFMUXFactory() {}
  };

  RFMUXFactory myFac; // Our load-time instantiator.  Replaces the extern C get_driver interface.
  
  RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get());
  UTL_RFMUX_PR_SOURCE_SETUP* RFMUXSourceSetup = NULL;
  
  //license for PORTEXP (if not found, RF33 to RF64 resources are not created)
  RFS::LicenseSupport RDPORTEXP("RDPORTEXP");
}

Xfer_PROPERTY_ENUM_PM1D<RF_PATH_MODE> *PathMode = NULL;
Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH> *ReceivePath = NULL;
UTL_PROPERTY_MANAGER *RFMUXPM = NULL;

namespace RFMUX 
{
    // common properties object
    RFS::PROPERTIES* PRS = NULL;
}

//********************************************************************
// constructor creates single object
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::RFMUX_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_DRIVER::RFMUX_DRIVER() : UTL_DRIVER(DRIVER_NAME, "rf", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
//, rfmuxDiag(0)
{
  if (_rfmuxDriver != 0) // Singleton instance, should only be created once.
    std::cout << "**** RFMUX_Driver duplicate instantiation.  System is corrupted." << std::endl;

  _rfmuxDebugEnable = RF_DEBUG_OFF; // setup for debug if applicable
  if (getenv("RFMUX_DEBUG_FILE"))
    _rfmuxDebugEnable |= RF_DEBUG_FILE;
  if (getenv("RFMUX_DEBUG_TRACE"))
    _rfmuxDebugEnable |= RF_DEBUG_TRACE;
  if (getenv("RFMUX_DEBUG_HARDWARE"))
    _rfmuxDebugEnable |= RF_DEBUG_HARDWARE;
  if (getenv("RFMUX_DEBUG_MODULE"))
    _rfmuxDebugEnable |= RF_DEBUG_MODULE;
  if (getenv("RFMUX_DEBUG_INFO"))
    _rfmuxDebugEnable |= RF_DEBUG_INFO;
  if (getenv("RFMUX_DEBUG_REGISTER"))
    _rfmuxDebugEnable |= RF_DEBUG_REGISTERS;
  if (getenv("RFMUX_DEBUG_GENERATOR"))
    _rfmuxDebugEnable |= RF_DEBUG_GENERATORS;
  if (getenv("RFMUX_DEBUG_DUMP"))
    _rfmuxDebugEnable |= RF_DEBUG_DUMP;
  if (getenv("RFMUX_DEBUG_TIME"))
    _rfmuxDebugEnable |= RF_DEBUG_TIME;

  if (IsDebugPrintActive())
    GetDebugLog() << "RFMUX_DRIVER::RFMUX_DRIVER()" << std::endl;

   // common properties object
   RFMUX::PRS = RFS::PROPERTIES::Instance();

  // register all supported hardware types
  _rfmuxHwType = RegisterHardwareType(UTL_HWTYPE_RFMUX);
  
  new NAMEDBUFFER_PERPIN_DRIVER(RFMUX_BOARD_NAME, GetHWTypeFilter()); // auto add itself as plugin physical idriver
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::~RFMUX_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_DRIVER::~RFMUX_DRIVER()
{
  if (IsDebugPrintActive())
    GetDebugLog() << "RFMUX_DRIVER::~RFMUX_DRIVER()" << std::endl;

  // Reset / Disable RFMUX HW on unload.
  RFMUX_HARDWARE::get().shutdown(Core::HWContext::getCurrentThreadHWContext());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::IsDiagMode()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUX_DRIVER::IsDiagMode() const
{
  return UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG;
}

//-----------------------------------------------------------------------------------------------
namespace
{
  //-------------------------------------------------------------------
  // iPinML < diff without looking at internal UTL::PinML pointer since it can go stale.
  bool iPinML_LT(const utl_IPinML &lhs, const utl_IPinML &rhs)
  {
    const utl_PinDriverCache *lhc(lhs.GetCache());
    const utl_PinDriverCache *rhc(rhs.GetCache());
    if (!lhc)
      return rhc != 0;
    if (!rhc)
      return false; // lcache but no rcache, not LT
    // both have caches, check ipin HWtype info.
    if (lhs.GetHWTypes() == rhs.GetHWTypes())
    {
      if (lhc->GetNumRecs() == rhc->GetNumRecs())
      {
        if (lhc->GetNumSites() == rhc->GetNumSites())
        {
          if (lhc->GetNumPins() == rhc->GetNumPins())
          { // Must be dimensionally equal to need pin check.
            for (int s(UTL::SITE_1), ns(rhc->GetNumSites()); s <= ns; ++s)
              for (int p(0), np(rhc->GetNumPins()); p < np; ++p)
              {
                const utl_PinSRec &lpin(lhc->GetPinRec((UTL::SITE)s, p));
                const utl_PinSRec &rpin(rhc->GetPinRec((UTL::SITE)s, p));
                if (lpin.GetResource() == rpin.GetResource())
                  continue; // Must be equal to continue.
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
  struct iPinML_LTComp : public std::binary_function<utl_IPinML, utl_IPinML, void>
  {
  public:
    bool operator()(utl_IPinML const &lhs, utl_IPinML const &rhs) const
    {
      return iPinML_LT(lhs, rhs);
    }
  };

  //---------------------------------------------------------------------------------------------
  // RFSetupHelper builds and manages the PinML maps between Overlay to RFPort pins.
  //  It supports runtime building and restarts from scratch on any AdapterBoard reload.
  class RFMUX_RfSetupHelper : public UTL_RF_SETUP::OVERLAY_HELPER
  {
    typedef std::vector<int> RsrcArr;
    typedef std::map<RsrcArr, UTL::PinM> PinMTable;
    typedef std::map<const utl_IPinML, utl_IPinML, iPinML_LTComp> CacheTable;

    Cosmos::Mutex _mu;
    PinMTable _pinMTable;
    CacheTable _iPinMLCache;

    RFMUX_RfSetupHelper() : OVERLAY_HELPER(RFMUX_DRIVER::GetHardwareType()) {}
    ~RFMUX_RfSetupHelper() {}

  public:
    static RFMUX_RfSetupHelper &get()
    {       
      static RFMUX_RfSetupHelper *self(new RFMUX_RfSetupHelper); // Compiler assures 1 time thread-safe construction.
      return *self;
    }

    void clearMappings()
    {
      Cosmos::Mutex::Lock lock(_mu);
      if (_rfmuxDriver->IsDebugPrintActive())
        _rfmuxDriver->GetDebugLog() << "RFMUX::RFSetupHelper::clearMappings: basePins:" << _pinMTable.size()
                                    << " IPinCache:" << _iPinMLCache.size() << std::endl;
      for (PinMTable::iterator itr(_pinMTable.begin()), etr(_pinMTable.end()); itr != etr; ++itr)
        UTL_DeallocDynamicPin(itr->second);
      _pinMTable.clear();
      _iPinMLCache.clear();
    }
    const UTL::PinM &getBasePin(const std::string &name, const RsrcArr &rArr)
    {
      Cosmos::Mutex::Lock lock(_mu);
      UTL::PinM &basePin(_pinMTable[rArr]);
      if (!basePin.Valid())
      {
        basePin = UTL_AllocateDynamicPin(name, rArr);
        if (_rfmuxDriver->IsDebugPrintActive())
          _rfmuxDriver->GetDebugLog() << "RFMUX::RFSetupHelper::getBasePin: created pin:" << basePin << std::endl;
      }
      return basePin;
    }

    bool adjustPins(PinML &basePins, PinML &overPins, utl_HWAttr &hwTypes, RF_SETUP_MODE, RF_RESOURCE_MODE);
    bool findBaseIPins(const utl_IPinML &, XferPropInfo::XferPins &);
  };

  // XferPropInfo::Helper re-directs RFMUX driver calls to RFPort driver.
  class RFMUX_XferHelper : public UTL::XferPropInfo::Helper
  {
    UTL_RF_SETUP_MANAGER *_rfSm;

  public:
    RFMUX_XferHelper(UTL_RF_SETUP_MANAGER *sm) : _rfSm(sm) {}
    ~RFMUX_XferHelper() {}

    bool isXferNeeded(const UTL::XferPropInfo &xInfo) const
    {
      return true;//(!_rfSm || !_rfSm->CurrentSetup(RF_SETUP_MEASURE, false) || !_rfSm->IsMeasureExtended());
    }

    void fillInfo(UTL::XferPropInfo &xInfo) const
    {
      const RFMuxResourceMap &rfmuxMap(RFMuxResourceMap::get());
      setToDriver(xInfo, rfmuxMap.baseDriver());
      if (xInfo.toDriver() && xInfo.fromProp())
      {
        UTL_PROPERTY *toProp(xInfo.toDriver()->GetProperty(xInfo.fromProp()->GetID()));
        if (toProp)
        {
          int expType(xInfo.fromProp()->GetValueType());
          if ((expType < 0) || (expType == toProp->GetValueType()))
          {
            if (xInfo.getIPinML().Valid())
            { // Need to remap pins.
              if (!RFMUX_RfSetupHelper::get().findBaseIPins(xInfo.getIPinML(), accessPins(xInfo)))
              {
                xInfo.genPinsError();
                return;
              }
            }
            setToProp(xInfo, toProp); // Set To Prop/HwType and return.
            if ((xInfo.getHwType() < 0) || (xInfo.getHwType() == _rfmuxHwType))
              setToHwType(xInfo, rfmuxMap.baseHwType());
            return;
          }
          xInfo.genTypeError();
        }
      }
      xInfo.genPropError();
    }

    std::ostream *displayOverhead() const
    {
      return _rfmuxDriver->IsDebugActive() ? &_rfmuxDriver->GetDebugLog() : 0;
    }
  };
}

//---------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------
RFMuxResourceMap::RFMuxResourceMap() : m_baseHwType(-1), m_baseDriver(0), m_resourceManager(0)
{  
   RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
  if (!rfConfig.isConfigValid())
    return;

  m_resourceManager = UTL_RESOURCE_MANAGER::GetResourceManager();
  Core::Resource rfmuxRsrcs("PORTEXP");
  for (Core::RsrcItemIter rItr(rfmuxRsrcs); !rItr.atEnd(); ++rItr)
  {
    const RFSystem::RfConnectionList &cList(rfConfig.getInterposerList(rItr.getResourceItem()));
    const RFSystem::RfConnection *rCon(!cList.empty() ? cList.front() : 0);
    if (rCon != 0)
    {
      int cSeqSize(rCon->getConnectionSequence().size());
      int rfmuxURnum(m_resourceManager->GetResource(rCon->getSrc().getName()));
      if (rfmuxURnum < 0 && cSeqSize > 0)
        rfmuxURnum = m_resourceManager->GetResource(rCon->getConnectionSequence()[0].cString());
      int basURnum(m_resourceManager->GetResource(rCon->getDest().getName()));
      if (basURnum < 0 && cSeqSize > 1)
        basURnum = m_resourceManager->GetResource(rCon->getConnectionSequence()[cSeqSize - 1].cString());

      if (rfmuxURnum < 0 || basURnum < 0)
      {
        std::cout << "**** RFMUX Connection mapping did not resolve to valid UTL_Resources:"
                  << " Num=" << rfmuxURnum << " name=" << rCon->getSrc().getName()
                  << " Num=" << basURnum << " name=" << rCon->getDest().getName();
        if (cSeqSize > 1)
          std::cout << ", " << rCon->getConnectionSequence()[0] << " : " << rCon->getConnectionSequence()[cSeqSize - 1];
        std::cout << std::endl;
        m_map.clear(); // clearmap and stop.
        return;
      }

      if (m_baseHwType == -1)
        m_baseHwType = m_resourceManager->GetHardwareType(basURnum);
      else if (m_baseHwType != m_resourceManager->GetHardwareType(basURnum))
      {
        std::cout << "********************************************************\n"
                  << "**** RFMUX RFchannel mapping contains mixed types and is not supported.\n"
                  << "********************************************************\n"
                  << std::endl;
        m_map.clear(); // clearmap and stop.
        return;
      }

      m_map[rfmuxURnum] = basURnum;
      m_map[basURnum] = rfmuxURnum;
      m_rfmuxRsrcs += rfmuxURnum;       
    }
  }
  m_baseDriver = _rfPropMgr->GetDriver(UTL_RF_PR_PREPARE, m_baseHwType);

  if (_rfmuxDriver->IsDebugPrintActive())
  {
    std::ostream &ostr(_rfmuxDriver->GetDebugLog());
    ostr << "RFMuxRsrcMap: " << _rfmuxDriver->GetGenericName() << "." << _rfmuxDriver->GetDriverName() << " Type:" << _rfmuxHwType
         << " ver:" << _rfmuxDriver->GetDriverVersion()
         << " => " << m_baseDriver->GetGenericName() << "." << m_baseDriver->GetDriverName() << " Type:" << m_baseHwType
         << " ver:" << m_baseDriver->GetDriverVersion()
         << "\n";
    for (URsrcMap::const_iterator itr(m_map.begin()), etr(m_map.end()); itr != etr; ++itr)
      ostr << "   [" << itr->first << "] = " << itr->second << "\n";
    ostr << std::endl;
  }
  
  m_baseHardwareName = m_resourceManager->GetHardwareTypeName(m_baseHwType);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_RfSetupHelper::adjustPins()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUX_RfSetupHelper::adjustPins(PinML &basePins, PinML &overPins, utl_HWAttr &hwAttr, RF_SETUP_MODE, RF_RESOURCE_MODE)
{
  bool doBuild(false);
  utl_IPinML ipins;
  if (basePins != UTL_VOID)
  {
    ipins = UTL_GetInternalPinML(basePins);
    utl_HWAttr pAttr(ipins.GetAllTypes());
    hwAttr += pAttr;
    doBuild = pAttr.Contains(getHwType());
  }
  if (!doBuild && (overPins != UTL_VOID) && (basePins == UTL_VOID))
  {
    ipins = UTL_GetInternalPinML(overPins);
    utl_HWAttr pAttr(ipins.GetAllTypes());
    hwAttr += pAttr;
    doBuild = pAttr.Contains(getHwType());
  }
  if (!doBuild)
    return false; // No changes to the pinML setup.

  if (basePins != UTL_VOID)
  {
    overPins = basePins; // Establish the overlayPins
    basePins = UTL_VOID; //  and start BasePins for buildup.
  }

  const RFMuxResourceMap &rfmuxMap(RFMuxResourceMap::get());
  hwAttr += rfmuxMap.baseHwType(); // Grow the HwType to include the base RFPins.

  // Our builder only runs when the pins are RFMUX-OverlayPins
  // In this case we need to build basePins in same order as overPins.
  //  This way all svarrayMxD indexing of parameter data works transparently.
  Sites saveSites(ActiveSites);
  RunTime.SetActiveSites(EnabledSites); // Set to all enabled sites so iterations pick up all values.
  int num_pins(ipins.GetNumPins());
  UnsignedM1D baseRsrcs(num_pins, -1);
  utl_IPinMLIter i_pin(ipins.Begin());
  utl_IRWUnsignedM1DIter i_baseRsrc(baseRsrcs, i_pin);
  for (; !i_pin.End(); ++i_pin)
    *i_baseRsrc = rfmuxMap.getMappedRsrcId(i_pin->GetResource());

  int numSites(LoadedSites.GetLargestSite()); // loop sites
  std::vector<int> rsrcArr(numSites + 1, -1); // initialize to all -1's
  for (int pinIdx(0); pinIdx < overPins.GetNumPins(); ++pinIdx)
  {
    for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site)
      rsrcArr[int(*site)] = baseRsrcs[*site][pinIdx];
    basePins += getBasePin(std::string(overPins[pinIdx].GetName()) + "_BASE", rsrcArr);
  }
  RunTime.SetActiveSites(saveSites);
  if (_rfmuxDriver->IsDebugPrintActive())
    _rfmuxDriver->GetDebugLog() << "RFMUX::RFSetupHelper::adjustPins: "
                                << " basePins= " << basePins << " overPins= " << overPins << std::endl;
  return true; // We updated the base PinML
}

//------------------------------------------------------------------------------------------------------
namespace
{
  void printSRec(std::ostream &ost, const char *name, const utl_PinSRec &srec)
  {
    ost << name << " Res:" << srec.GetResource()
        << " Pgid:" << srec.GetPgid()
        << " Hwt:" << srec.GetHardwareType()
        << " Inst:" << srec.GetInstance()
        << " Site:" << srec.GetSite()
        << " Index:" << srec.GetPinIndex()
        << " Name:" << srec.GetPinName()
        << " " << srec.GetResourceName()
        << " TBus:" << srec.GetTesterBusResourceItem()
        << std::endl;
  }

  // void printIPinML(std::ostream &ost, const utl_IPinML &pin, bool oktop = false)
  // {
  //   const utl_PinDriverCache *cache(pin.GetCache());
  //   ost << &pin << ",Cache=" << cache;
  //   if (cache)
  //   {
  //     const utl_PinML *par(cache->GetParent());
  //     ost << ",Pgid:" << cache->GetPgid() << ",NRecs" << cache->GetNumRecs() << ",Pin:" << par;
  //     if (par && oktop)
  //     {
  //       ost << ",Text=" << par->GetText();
  //     }
  //   }
  //   ost << std::endl;
  // }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_RfSetupHelper::findBaseIPins()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUX_RfSetupHelper::findBaseIPins(const utl_IPinML &rfmuxPins, XferPropInfo::XferPins &xPins)
{
  Cosmos::Mutex::Lock lock(_mu);
  utl_IPinML &basePins(_iPinMLCache[rfmuxPins]); // Auto insert new entry
  bool rebuild(basePins.GetNumSRecs() != rfmuxPins.GetNumSRecs() || _rfmuxDriver->IsNewSelectSetup());

  const utl_PinDriverCache *pCache(rfmuxPins.GetCache());
  if (rebuild)
  { // need to (re)build xfer pins.
    const RFMuxResourceMap &resMap(RFMuxResourceMap::get());
    UTL_PinResDef *rTbl(new UTL_PinResDef[pCache->GetNumRecs()]);
    int usedRecs(0), mappedRecs(0);
    for (int pi(0); pi < pCache->GetNumPins(); ++pi)
      for (int si(0); si < pCache->GetNumSites(); ++si)
      {
        const utl_PinSRec &sRec(pCache->GetPinRec(SITE(SITE_1 + si), pi));
        UTL_PinResDef &rDef(rTbl[usedRecs++]);
        rDef = sRec;
        if (resMap.isRFMuxId(rDef.Res))
        {
          rDef.Res = resMap.getMappedRsrcId(rDef.Res);
          mappedRecs++;
        }
      }
    basePins = UTL_GetIPinMLFromResources(rTbl, usedRecs);
    delete[] rTbl;
    _rfmuxDriver->SetNewSelectSetup(false);
  }
  xPins.iPins = &basePins; // xferPins gets a pointer the const IPinML

  if (_rfmuxDriver->IsDebugActive(RF_DEBUG_DUMP))
  {
    std::ostream &ostr(_rfmuxDriver->GetDebugLog());
    ostr << "RFMUX::RFSetupHelper::findBaseIPins: " << pCache->GetParent() << " Pgid:" << pCache->GetPgid()
         << " SitePins:" << pCache->GetNumSites() << "x" << pCache->GetNumPins() << "=" << pCache->GetNumRecs()
         << std::endl;
    if (rebuild)
    {
      for (int pi(0); pi < pCache->GetNumPins(); ++pi)
        for (int si(0); si < pCache->GetNumSites(); ++si)
          printSRec(ostr, " ParPin: ", pCache->GetPinRec(SITE(SITE_1 + si), pi));
      const utl_PinDriverCache *nCache(basePins.GetCache());
      for (int pi(0); pi < nCache->GetNumPins(); ++pi)
        for (int si(0); si < nCache->GetNumSites(); ++si)
          printSRec(ostr, " NewPin: ", nCache->GetPinRec(SITE(SITE_1 + si), pi));
    }
  }
  return true;
}

//-----------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
// Static global get methods:
RFMUX_DRIVER &RFMUX_DRIVER::get() { return *_rfmuxDriver; } // Auto created on library load.

int RFMUX_DRIVER::GetHardwareType() { return _rfmuxHwType; }
UTL_PROPERTY_MANAGER *RFMUX_DRIVER::GetRFPropManager() { return _rfPropMgr; }
UTL_DRIVER *RFMUX_DRIVER::GetBaseRFPinDriver() { return RFMuxResourceMap::get().baseDriver(); }

bool RFMUX_DRIVER::IsDebugActive(int f) { return (_rfmuxDebugEnable & f) != 0; }
bool RFMUX_DRIVER::IsDebugPrintActive() { return (_rfmuxDebugEnable & 0x5 /*RF_DEBUG_INFO | RF_DEBUG_TRACE*/) != 0; }
std::ostream &RFMUX_DRIVER::GetDebugLog() { return std::cout; }
void RFMUX_DRIVER::SetDebugActive(int f) { _rfmuxDebugEnable |= f; }

const UTL_PROPERTY_PINBASE_INDEXER &RFMUX_DRIVER::PerBrickIndexer() { return *brickIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &RFMUX_DRIVER::PerPortModIndexer() { return *portModIndexer; }
const UTL_PROPERTY_PINBASE_INDEXER &RFMUX_DRIVER::PerChannelIndexer() { return *channelIndexer; }


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::SetBoardIDs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  // We are only loaded if the RF_RFMUX configDriver exists, so simply set our
  //  board name for the DriverManager to see what instrument we are associated with.
  if (IsDebugPrintActive())
    GetDebugLog() << "RFMUX_DRIVER::SetBoardIDs()" << std::endl;

  OkayToUnload = false; // TODO RFMUX_HARDWARE::get().getNumBricks() == 0;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_BOARD_NAME_RFMUX);

  if (IsDebugPrintActive())
    GetDebugLog() << "  UNLOAD=" << (OkayToUnload ? "YES" : "NO")
                  << "  RFConfig=" << (RFSystem::HwConfigTable::get().isConfigValid() ? "Good" : "**NotValid**")
                  << std::endl;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::channelToInstance()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const int RFMUX_DRIVER::channelToInstance(const RF_PORT chan)
{
  // chanMapping[channel-1] = instance
  static const int chanMapping[8] = {1, 4, 2, 7, 0, 6, 3, 5}; // TODO
  if (chan > 0 && chan <= 8)
  {
    return chanMapping[chan - 1];
  }
  else
    return -1;
}

namespace
{
  //------------------------------------------------------------------------------------------------------------------
  // class UTL_RESOURCE_RFMUX_DESCRIPTOR ::
  //  == Numbering tracks from the ConfigDriver and HW layout.
  //  Slot     RFMUX_Port#    UTL-Resource  Instance  Channel  Core::Resource-RelativeId
  //  ====     =========    ============  ========  =======  =========================
  //  SlotX    1             0             0         1         0
  //  SlotX    33            1             1         33        1
  //  SlotX    35            2             2         35        2
  //  SlotX    37            3             3         37        3
  //  SlotX    39            4             4         39        4
  //  SlotX    42            5             5         41        5
  //  SlotX    45            6             6         45        6
  //  SlotX    47            7             7         47        7
  //  etc...
  //------------------------------------------------------------------------------------------------------------------
  class RFMUX_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR {
      bool _hasLic;
  public:
    RFMUX_RESOURCE_DESCRIPTOR():
        UTL_RESOURCE_DESCRIPTOR(LTXC::UTL_HWTYPE_RFMUX, 64, 1, 1, EVc_AnalogPin, UTL::PINTYPE_RF_PIN)
      { }

      bool GetIndirectTriggerFlag() { return true; }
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

          // RFMux should be a single slot.
          Core::Resource rfmuxRsrc(LTXC::UTL_HWTYPE_RFMUX);
          my_ResourceNum = rfmuxRsrc.getNumResourceItems();
          my_Instances = new RESOURCE_DATA[ my_ResourceNum ];

          int inst(0);
          for (Core::RsrcItemIter rItr(rfmuxRsrc); !rItr.atEnd(); ++rItr, ++inst) {
              int slot(rItr.getSlotId());
              my_Instances[inst].SetType( my_InitialLegacyResourceType, pURM->GetBoardSlotInfo(slot).HardwareType);
              my_Instances[inst].SetSlotChan(slot,inst+my_ChannelOffset);
              my_Instances[inst].SetInstanceName(*this, inst, rItr.getResourceItem().getName());
              if (debugging) {
                  fprintf ( stderr, "\t\t ##### Setting up RF instance %5d of %5d  : slot %3d  channel %3d  :: legacy type %d  hwtype %2d  :: %5d  %-20s\n",
                            inst, my_ResourceNum, slot, inst+my_ChannelOffset, my_Instances[inst].GetType(), my_Instances[inst].GetHardwareType(), my_ResourceType, this->GetResourceTypeName());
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
  };

  // Cache indexers for the RFMUX instrument.
  class RFMuxIndexer : public UTL_PROPERTY_PINBASE_INDEXER
  {
    const UTL_RESOURCE_DESCRIPTOR &_rsrcDescr;
    const unsigned int _divider;

  public:
    RFMuxIndexer(const UTL_RESOURCE_DESCRIPTOR &r, unsigned int d = 1) : _rsrcDescr(r), _divider(d) {}
    ~RFMuxIndexer() {}

    int GetPinInstance(const utl_PinSRec &ps) const
    {
      return ps.GetInstance() / _divider;
    }
    int GetNumInstances(int) const
    {
      return _rsrcDescr.GetResourceNum() / _divider;
    }
    RFMuxIndexer(const RFMuxIndexer &) = delete;            // No copies
    RFMuxIndexer &operator=(const RFMuxIndexer &) = delete; // No assignment
  };

  //RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get()); //TODO
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_DRIVER::Initialize(UTL_DRIVER_MODE drvMode)
{
  if (IsDebugPrintActive())
    GetDebugLog() << "RFMUX_DRIVER::Initialize(mode=" << drvMode << ")" << std::endl;

  int numChans(0);
  if (UTL_DRIVER_MODE_RUNTIME == drvMode)
  {
    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.Revision = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    boardInfo.BoardName = UTL_BOARD_NAME_RFMUX;
    boardInfo.PartNumber = "979-2028";
    boardInfo.HardwareType = GetHardwareType();

    bool includePORTEXPports = false;
    
    // RDPORTEXP licensing check here- do not create RF33-RF64 resources if no license found
    const unsigned numLicenseNeeded(1);
    unsigned numRDPORTEXPLicense = RDPORTEXP.CheckAndAcquireLicenses(numLicenseNeeded);
    if (using_sim || numRDPORTEXPLicense >= numLicenseNeeded)
    {
        includePORTEXPports = true;
    }
    else
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "RDPORTEXP license not found, could not load PORTEXP resources.");
    }
    (void) includePORTEXPports; // Stop compiler warning.
    UTL_RESOURCE_DESCRIPTOR *rdsc(new RFMUX_RESOURCE_DESCRIPTOR());
    rdsc->AddHardwareType(GetHardwareType(), boardInfo);
    boardInfo.PartNumber = "979-2028";
    rdsc->AddHardwareType(GetHardwareType(), boardInfo);
    rdsc->SetPrefix("RFMUX");
    RegisterResource(rdsc);

    // Create the RFMUX RFSetup helper to map RFMux-Overlay and RF-Base pins in the RfSetup object.
    //  This self registers to the UTLRFSetupManager and is used in RF.DefineSetup statements.
    //  This is the primary linkage to allow re-use across all the RF api's.
    RFMUX_RfSetupHelper::get();

    brickIndexer = new RFMuxIndexer(*rdsc, MAX_CHANNELS_PER_RFMUX);
    portModIndexer = new RFMuxIndexer(*rdsc, MAX_CHANNELS_PER_RFMUX_PORT);
    channelIndexer = new RFMuxIndexer(*rdsc);
    numChans = rdsc->GetResourceNum();

    // creates and registers callback for insertion loss
    const RFMuxResourceMap &rfmuxMap(RFMuxResourceMap::get());    
    insertionLossCallBack = new RFMUXInsertionLossLookup(_rfmuxHwType, rfmuxMap.baseHwType());

    if (IsDebugPrintActive())
    {
      std::ostream &ostr(GetDebugLog());
      ostr << " RFMUX Driver initialize: numRsrcs=" << rdsc->GetResourceNum()
           << " perChan=" << rdsc->GetNumResourcesPerChannel()
           << " perBrd=" << rdsc->GetNumChannelsPerBoard()
           << " chanOffs=" << rdsc->GetChannelOffset()
           << " type=" << rdsc->GetResourceType()
           << " (" << rdsc->GetResourceTypeName() << ")"
           << std::endl;
      for (int x(rdsc->GetFirstResource()), num(rdsc->GetResourceNum()); --num >= 0; x++)
      {
        int slot, chan;
        rdsc->GetSlotAndChannel(x, slot, chan);
        std::string rName(rdsc->GetResourceName(x));
        int i(rdsc->GetInstance(x));
        ostr << " [" << i << "]:" << x
             << " / " << rdsc->GetResource(i)
             << " :: Slot.Chan " << slot << "." << chan
             << " = " << rName << " / " << rdsc->GetResourceNameFromInstance(i)
             << " = " << rdsc->GetResource(rName)
             << std::endl;
      }
    }
  }

  RFMUX_XferHelper &alwsXfer(*new RFMUX_XferHelper(UTL_RF_SETUP_MANAGER::GetRFSetupManager())); // Always transfer RF Source setups.
  //RFMUX_XferHelper &measXfer(*new RFMUX_XferHelper(UTL_RF_SETUP_MANAGER::GetRFSetupManager())); //do we need measXfer?
  std::set<int> property_set;
  UTL_DRIVER *base_driver = RFMuxResourceMap::get().baseDriver();
  int numProps = 0;
  if (base_driver) 
    numProps = base_driver->GetPropertiesNum();

  for (int i(0); i < numProps; ++i)
  {
    if (base_driver->GetProperty(i))
      property_set.insert(base_driver->GetProperty(i)->GetID());
  }

  UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE      = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ);
  UTL_PROPERTY_DESCRIPTION DESCRIPTION_CACHE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
  UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ       = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
  //UTL_PROPERTY_DESCRIPTION DESCRIPTION_READ_ONLY  = (UTL_PROPERTY_DESCRIPTION)(                             UTL_PROPERTY_WITHOUT_WRITE                             | UTL_PROPERTY_WITHOUT_VALIDATE);
  UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP      = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ);
  UTL_PROPERTY_DESCRIPTION DESCRIPTION_SETUP_ONLY = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE                              | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
  UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE      = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE);
  UTL_PROPERTY_DESCRIPTION DESCRIPTION_WRITE_ONLY = (UTL_PROPERTY_DESCRIPTION)(                                                          UTL_PROPERTY_WITHOUT_READ);
  
  if (property_set.count(UTL_RF_PR_CONNECTION) != 0)
    RegisterProperty(cacheMan.Connection = new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>(UTL_RF_PR_CONNECTION, DESCRIPTION_CACHE, alwsXfer, numChans, CONNECT_OFF));
  if(property_set.count(UTL_RF_PR_PREPARE)!=0)
    RegisterProperty ( new UTL_RFMUX_PR_PREPARE               (UTL_RF_PR_PREPARE,             DESCRIPTION_SETUP_ONLY));
  if(property_set.count(UTL_RF_PR_SETUP)!=0)
    RegisterProperty ( new UTL_RFMUX_PR_SETUP                 (UTL_RF_PR_SETUP,               DESCRIPTION_SETUP_ONLY));
  if(property_set.count(UTL_RF_PR_SOURCE_SETUP)!=0)
    RegisterProperty ( RFMUXSourceSetup = new UTL_RFMUX_PR_SOURCE_SETUP                 (UTL_RF_PR_SOURCE_SETUP,               DESCRIPTION_SETUP, alwsXfer));    
  if(property_set.count(UTL_RF_PR_INITIALIZE)!=0)
    RegisterProperty ( new UTL_RFMUX_PR_INITIALIZE                      (UTL_RF_PR_INITIALIZE,                DESCRIPTION_WRITE));
  if(property_set.count(UTL_RF_PR_NOMINAL_CAL_FACTOR)!=0)
    RegisterProperty ( cacheMan.NominalCalFactor = new UTL_PROPERTY_ENUM_S<RF_NOMINAL_CAL_FACTOR> (UTL_RF_PR_NOMINAL_CAL_FACTOR, DESCRIPTION_CACHE_ONLY, RF_NOMINAL_CAL_FACTOR_NONE));
  if(property_set.count(UTL_RF_PR_AVERAGE_MODE)!=0)
    RegisterProperty ( cacheMan.AverageMode = new UTL_RFMUX_PR_AVERAGE_MODE   (UTL_RF_PR_AVERAGE_MODE,              DESCRIPTION_CACHE, alwsXfer, numChans));
  if(property_set.count(UTL_RF_PR_ENVELOPE_POWER)!=0)
    RegisterProperty ( new UTL_RFMUX_PR_ENVELOPE_POWER                  (UTL_RF_PR_ENVELOPE_POWER,            DESCRIPTION_SETUP, alwsXfer));
  if(property_set.count(UTL_RF_PR_DIG_MEASURE_SETUP)!=0)
    RegisterProperty ( cacheMan.DigMeasureSetup = new UTL_RFMUX_PR_DIG_MEASURE_SETUP     (UTL_RF_PR_DIG_MEASURE_SETUP,   DESCRIPTION_SETUP, alwsXfer));
  if(property_set.count(UTL_RF_PR_USER_MEASURE_SETUP)!=0)
    RegisterProperty ( cacheMan.UserMeasureSetup = new UTL_RFMUX_PR_USER_MEASURE_SETUP    (UTL_RF_PR_USER_MEASURE_SETUP,  DESCRIPTION_SETUP, alwsXfer));
  if(property_set.count(UTL_RF_PR_MEASURE_START)!=0)
    RegisterProperty ( cacheMan.MeasureStart = new UTL_RFMUX_PR_MEASURE_START (UTL_RF_PR_MEASURE_START, DESCRIPTION_SETUP_ONLY, alwsXfer));
   if(property_set.count(UTL_RF_PR_SOURCE_ALC_MODE_TONE_1)!=0)
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_ALC_MODE>       (UTL_RF_PR_SOURCE_ALC_MODE_TONE_1,DESCRIPTION_WRITE_ONLY, alwsXfer, numChans, RF_ALC_TABLE_ON));
   if(property_set.count(UTL_RF_PR_SOURCE_ALC_MODE_TONE_2)!=0)
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_ALC_MODE>       (UTL_RF_PR_SOURCE_ALC_MODE_TONE_2,DESCRIPTION_WRITE_ONLY, alwsXfer, numChans, RF_ALC_TABLE_ON));
   if(property_set.count(UTL_RF_PR_TO_DSP_GAIN_OFFSET)!=0)
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_TO_DSP_GAIN_OFFSET,        DESCRIPTION_SETUP, alwsXfer));
   if(property_set.count(UTL_RF_PR_MODULATION)!=0)
    RegisterProperty ( new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_MODULATION,                DESCRIPTION_WRITE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_SOURCE_LEVEL_OFFSET)!=0)
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_LEVEL_OFFSET,       DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_MEASURE_LEVEL_OFFSET)!=0)
    RegisterProperty ( cacheMan.MeasureLevelOffset = new Xfer_PROPERTY_FLOAT_PM1D  (UTL_RF_PR_MEASURE_LEVEL_OFFSET,      DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_NOISE_SOURCE_CONNECTION)!=0)
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>     (UTL_RF_PR_NOISE_SOURCE_CONNECTION,   DESCRIPTION_CACHE, alwsXfer, numChans, CONNECT_OFF));
   
   if(property_set.count(UTL_RF_PR_FREQUENCY_TONE_1)!=0)
    RegisterProperty ( cacheMan.FrequencyTone1 = new UTL_RFMUX_PR_FREQUENCY_TONE_1  (UTL_RF_PR_FREQUENCY_TONE_1,  DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_FREQUENCY_TONE_2)!=0)
    RegisterProperty ( cacheMan.FrequencyTone2 = new UTL_RFMUX_PR_FREQUENCY_TONE_2  (UTL_RF_PR_FREQUENCY_TONE_2,  DESCRIPTION_CACHE, alwsXfer, numChans));    
   
   if(property_set.count(UTL_RF_PR_LEVEL_TONE_2)!=0)
    RegisterProperty ( cacheMan.LevelTone2 = new UTL_RFMUX_PR_LEVEL_TONE_2(UTL_RF_PR_LEVEL_TONE_2,  DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_LEVEL_TONE_1)!=0)
    RegisterProperty ( cacheMan.LevelTone1 = new UTL_RFMUX_PR_LEVEL_TONE_1(UTL_RF_PR_LEVEL_TONE_1,  DESCRIPTION_CACHE, alwsXfer, numChans));    
   
   if(property_set.count(UTL_RF_PR_GENERATOR_LEVEL_TONE_1)!=0)
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_GENERATOR_LEVEL_TONE_1,    DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_GENERATOR_LEVEL_TONE_2)!=0)
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_GENERATOR_LEVEL_TONE_2,    DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_DOWN_CONVERSION)!=0)
    RegisterProperty ( cacheMan.DownConversion = new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_DOWN_CONVERSION,           DESCRIPTION_CACHE_ONLY, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_DOWN_CONVERSION_READ)!=0)
    RegisterProperty ( cacheMan.DownConversionRead = new Xfer_PROPERTY_BOOL_PM1D                    (UTL_RF_PR_DOWN_CONVERSION_READ,  DESCRIPTION_CACHE_ONLY, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_SAMPLES)!=0)
    RegisterProperty ( cacheMan.Samples = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_SAMPLES,                   DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_FREQUENCY_DOMAIN_READ)!=0)
    RegisterProperty ( cacheMan.FrequencyDomainRead = new UTL_RFMUX_PR_FREQUENCY_DOMAIN_READ (UTL_RF_PR_FREQUENCY_DOMAIN_READ,     DESCRIPTION_READ,  alwsXfer));
   if(property_set.count(UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA)!=0)
    RegisterProperty ( cacheMan.FrequencyDomainReadData = new Xfer_PROPERTY_STRUCT_PINML (UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA,DESCRIPTION_SETUP_ONLY, alwsXfer));
   if(property_set.count(UTL_RF_PR_MEASURE_READ)!=0)
    RegisterProperty ( new UTL_RFMUX_PR_MEASURE_READ                    (UTL_RF_PR_MEASURE_READ,  DESCRIPTION_READ,  alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_TIME_DOMAIN_READ_DATA)!=0)
    RegisterProperty ( cacheMan.TimeDomainReadData = new Xfer_PROPERTY_STRUCT_PINML (UTL_RF_PR_TIME_DOMAIN_READ_DATA, DESCRIPTION_SETUP_ONLY, alwsXfer));
   if(property_set.count(UTL_RF_PR_TIME_DOMAIN_READ)!=0)
    RegisterProperty ( cacheMan.TimeDomainRead = new UTL_RFMUX_PR_TIME_DOMAIN_READ (UTL_RF_PR_TIME_DOMAIN_READ, DESCRIPTION_READ, alwsXfer));
   if(property_set.count(UTL_RF_PR_INVALID_MEASURE_VALUE)!=0)
    RegisterProperty ( cacheMan.InvalidMeasureValue = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_INVALID_MEASURE_VALUE, DESCRIPTION_CACHE_ONLY,alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_MEASURE_SETUP)!=0)
    RegisterProperty (new UTL_RFMUX_PR_MEASURE_SETUP                   (UTL_RF_PR_MEASURE_SETUP,             DESCRIPTION_SETUP, alwsXfer));
   if(property_set.count(UTL_RF_PR_LO_FREQUENCY)!=0)
    RegisterProperty ( cacheMan.LOFrequency = new UTL_RFMUX_PR_LO_FREQUENCY    (UTL_RF_PR_LO_FREQUENCY,   DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_ENVELOPE_POWER_READ)!=0)
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D             (UTL_RF_PR_ENVELOPE_POWER_READ,       DESCRIPTION_READ,  alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_CARRIER)!=0)
    RegisterProperty ( cacheMan.Carrier = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_CARRIER,     DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_CONVERTER_RATE)!=0)
    RegisterProperty ( cacheMan.ConverterRate = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_CONVERTER_RATE,            DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_DECIMATION_RATIO)!=0)
    RegisterProperty ( cacheMan.DecimationRatio = new Xfer_PROPERTY_UNSIGNED_PM1D (UTL_RF_PR_DECIMATION_RATIO,          DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_DIG_FILTER_FREQUENCY)!=0)
    RegisterProperty ( cacheMan.DigFilterFrequency = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_DIG_FILTER_FREQUENCY,      DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_DIG_IF_FREQUENCY)!=0)
    RegisterProperty ( cacheMan.DigIFFrequency = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_DIG_IF_FREQUENCY,          DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_DIG_LO_FREQUENCY)!=0)
    RegisterProperty ( cacheMan.DigLOFrequency = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_DIG_LO_FREQUENCY,          DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_LOOPS)!=0)
    RegisterProperty ( cacheMan.Loops = new Xfer_PROPERTY_UNSIGNED_PM1D       (UTL_RF_PR_LOOPS,                     DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_PRECISION)!=0)
    RegisterProperty ( cacheMan.Precision = new Xfer_PROPERTY_ENUM_PM1D<RF_PRECISION>      (UTL_RF_PR_PRECISION,                 DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_AVERAGES)!=0)
    RegisterProperty ( cacheMan.Averages = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_AVERAGES,                  DESCRIPTION_CACHE, alwsXfer, numChans, 1));
   if(property_set.count(UTL_RF_PR_BIN)!=0)
    RegisterProperty ( cacheMan.Bin = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_BIN,                   DESCRIPTION_CACHE_ONLY,alwsXfer, numChans, 1));
   if(property_set.count(UTL_RF_PR_DIPLEXER_FREQUENCY)!=0)
    RegisterProperty ( cacheMan.DiplexerFrequency = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DIPLEXER_FREQUENCY,        DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_FILTER_FREQUENCY)!=0)
    RegisterProperty ( cacheMan.FilterFrequency = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_FILTER_FREQUENCY,          DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_FILTER_TYPE)!=0)
    RegisterProperty ( cacheMan.FilterType = new Xfer_PROPERTY_ENUM_PM1D<RF_FILTER_TYPE>    (UTL_RF_PR_FILTER_TYPE,               DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_MEASURE_FREQUENCY)!=0)
    RegisterProperty ( cacheMan.MeasureFrequency = new UTL_RFMUX_PR_MEASURE_FREQUENCY                   (UTL_RF_PR_MEASURE_FREQUENCY,         DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_RECV_IF_DSA)!=0)
    RegisterProperty ( cacheMan.ReceiveIFDSA = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RECV_IF_DSA,           DESCRIPTION_CACHE_ONLY,alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_IF_FREQUENCY)!=0)
    RegisterProperty ( cacheMan.IFFrequency = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_FREQUENCY,              DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_IF_GAIN)!=0)
    RegisterProperty ( cacheMan.IFGain = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_IF_GAIN,                   DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_MEASURE_LEVEL)!=0)
    RegisterProperty ( cacheMan.MeasureLevel = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_MEASURE_LEVEL,             DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_LO_OFFSET)!=0)
    RegisterProperty ( cacheMan.LOOffset = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_LO_OFFSET,                 DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_MEASURE_MODE)!=0)
    RegisterProperty ( cacheMan.MeasureMode = new UTL_RFMUX_PR_MEASURE_MODE   (UTL_RF_PR_MEASURE_MODE,              DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_OCCUPIED_BANDWIDTH)!=0)
    RegisterProperty ( cacheMan.OccupiedBandwidth = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_OCCUPIED_BANDWIDTH,        DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_RESOLUTION_BANDWIDTH)!=0)
    RegisterProperty ( cacheMan.ResolutionBandwidth = new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_RESOLUTION_BANDWIDTH,      DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_RF_GAIN)!=0)
    RegisterProperty ( cacheMan.Gain = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RF_GAIN,                   DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_RECV_RX_DSA)!=0)
    RegisterProperty ( cacheMan.ReceiveRXDSA = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_RECV_RX_DSA,           DESCRIPTION_CACHE_ONLY,alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_SAMPLE_RATE)!=0)
    RegisterProperty ( cacheMan.SampleRate = new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SAMPLE_RATE,               DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_SEQUENCE_MODE)!=0)
    RegisterProperty ( new  Xfer_PROPERTY_ENUM_PM1D<RF_SEQUENCE_MODE>   (UTL_RF_PR_SEQUENCE_MODE,             DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_IF_OUTPUT_SETUP)!=0)
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_IF_OUTPUT_SETUP,           DESCRIPTION_SETUP, alwsXfer));
   if(property_set.count(UTL_RF_PR_IF_OUTPUT)!=0)
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>      (UTL_RF_PR_IF_OUTPUT,                 DESCRIPTION_CACHE, alwsXfer, numChans));  
   if(property_set.count(UTL_RF_PR_USER_MEASURE_READ)!=0)
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM2D      (UTL_RF_PR_USER_MEASURE_READ,         DESCRIPTION_READ,  alwsXfer));
   if(property_set.count(UTL_RF_PR_USER_MEASURE_READ_DATA)!=0)
    RegisterProperty ( cacheMan.UserMeasureReadData = new Xfer_PROPERTY_STRUCT_PINML(UTL_RF_PR_USER_MEASURE_READ_DATA,    DESCRIPTION_SETUP_ONLY, alwsXfer));
   if(property_set.count(UTL_RF_PR_READ_TEMPERATURE)!=0)
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML           (UTL_RF_PR_READ_TEMPERATURE,            DESCRIPTION_READ, alwsXfer));
   if(property_set.count(UTL_RF_PR_GENERATOR_COMMAND)!=0)
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_GENERATOR_COMMAND,         DESCRIPTION_SETUP, alwsXfer));
   if(property_set.count(UTL_RF_PR_CONNECTION)!=0)
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<CONNECT_STATE>   (UTL_RF_PR_CONNECTION,  DESCRIPTION_CACHE, alwsXfer, numChans, CONNECT_OFF));
   if(property_set.count(UTL_RF_PR_FIR_FILTER)!=0)
    RegisterProperty ( cacheMan.FIRFilter = new Xfer_PROPERTY_BOOL_PM1D (UTL_RF_PR_FIR_FILTER,            DESCRIPTION_CACHE_ONLY,alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_HARMONIC)!=0)
    RegisterProperty ( cacheMan.Harmonic = new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_HARMONIC,                  DESCRIPTION_CACHE, alwsXfer, numChans, 1));
   if(property_set.count(UTL_RF_PR_PATH_MODE)!=0)
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_PATH_MODE> (UTL_RF_PR_PATH_MODE,   DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_TERMINATION)!=0)
    RegisterProperty ( cacheMan.Termination = new UTL_RFMUX_PR_TERMINATION (UTL_RF_PR_TERMINATION, DESCRIPTION_SETUP_ONLY, alwsXfer));
   if(property_set.count(UTL_RF_PR_LEVEL_CONSTRAINTS)!=0)
    RegisterProperty ( cacheMan.LevelConstraints        = new UTL_RFMUX_PR_LEVEL_CONSTRAINTS (UTL_RF_PR_LEVEL_CONSTRAINTS, UTL_PROPERTY_WITHOUT_CACHE, alwsXfer));
   if(property_set.count(UTL_RF_PR_SOURCE_PAPR_TONE_1)!=0)
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_PAPR_TONE_1,    DESCRIPTION_CACHE_ONLY, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_SOURCE_PAPR_TONE_2)!=0)
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_SOURCE_PAPR_TONE_2,    DESCRIPTION_CACHE_ONLY, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_START)!=0)
    RegisterProperty ( cacheMan.Start = new UTL_RFMUX_PR_START                    (UTL_RF_PR_START,                 DESCRIPTION_SETUP_ONLY,alwsXfer));
   if(property_set.count(UTL_RF_PR_READ_IF_CALFACTORS)!=0)
    RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D  (UTL_RF_PR_READ_IF_CALFACTORS,        DESCRIPTION_READ,  alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_READ_CALFACTORS)!=0)
    RegisterProperty ( cacheMan.ReadCalFactors = new UTL_RFMUX_PR_READ_CALFACTORS(UTL_RF_PR_READ_CALFACTORS,            DESCRIPTION_WRITE, alwsXfer));
   if(property_set.count(UTL_RF_PR_RF_CALFACTOR)!=0)
    RegisterProperty ( cacheMan.RFCalFactor = new UTL_RFMUX_PR_RF_CALFACTOR(UTL_RF_PR_RF_CALFACTOR,   DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_READ_RF_CALFACTORS)!=0)
      RegisterProperty ( cacheMan.ReadRFCalFactors = new UTL_RFMUX_PR_READ_RF_CALFACTORS(UTL_RF_PR_READ_RF_CALFACTORS, DESCRIPTION_READ, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_SOURCE_PATH)!=0)
    RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_SRC_PATH>       (UTL_RF_PR_SOURCE_PATH,               DESCRIPTION_CACHE, alwsXfer, numChans, RF_SRC_PATH_UNKNOWN));
   if(property_set.count(UTL_RF_PR_TIMEDOMAIN_TO_DATABUFF)!=0)
    RegisterProperty ( new UTL_RFMUX_PR_TIMEDOMAIN_TO_DATABUFF(UTL_RF_PR_TIMEDOMAIN_TO_DATABUFF, DESCRIPTION_SETUP, alwsXfer));
   if(property_set.count(UTL_RF_PR_SOURCE_NOISE_SETUP) != 0)  
    RegisterProperty(cacheMan.SourceNoiseSetup = new UTL_RFMUX_PR_SOURCE_NOISE_SETUP(UTL_RF_PR_SOURCE_NOISE_SETUP, DESCRIPTION_SETUP, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_NOISE_MEASURE_READ) != 0)
    RegisterProperty(new UTL_RFMUX_PR_NOISE_MEASURE_READ(UTL_RF_PR_NOISE_MEASURE_READ, DESCRIPTION_READ, alwsXfer));
   if(property_set.count(UTL_RF_PR_NOISE_MEASURE_SETUP) != 0)
    RegisterProperty(new UTL_RFMUX_PR_NOISE_MEASURE_SETUP(UTL_RF_PR_NOISE_MEASURE_SETUP, DESCRIPTION_SETUP, alwsXfer));
   if(property_set.count(UTL_RF_PR_NOISE_POWER_COLD) != 0)
    RegisterProperty(new Xfer_PROPERTY_FLOAT_PM1D(UTL_RF_PR_NOISE_POWER_COLD, DESCRIPTION_CACHE, alwsXfer, numChans, RF_SCALAR));
   if(property_set.count(UTL_RF_PR_NOISE_POWER_HOT) != 0)
    RegisterProperty(new Xfer_PROPERTY_FLOAT_PM1D(UTL_RF_PR_NOISE_POWER_HOT, DESCRIPTION_CACHE, alwsXfer, numChans, RF_SCALAR));
   if(property_set.count(UTL_RF_PR_NOISE_SOURCE) != 0)
    RegisterProperty(new UTL_RFMUX_PR_NOISE_SOURCE(UTL_RF_PR_NOISE_SOURCE, DESCRIPTION_WRITE_ONLY, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_NOISE_SOURCE_FREQUENCY) != 0)
    RegisterProperty(new Xfer_PROPERTY_FLOAT_PM1D(UTL_RF_PR_NOISE_SOURCE_FREQUENCY, DESCRIPTION_CACHE, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_SOURCE_LEVEL_RANGE_MIN) != 0)
    RegisterProperty (new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_SOURCE_LEVEL_RANGE_MIN,  DESCRIPTION_CACHE_ONLY, alwsXfer, numChans));
   if(property_set.count(UTL_RF_PR_SOURCE_LEVEL_RANGE_MAX) != 0)
    RegisterProperty (new Xfer_PROPERTY_FLOAT_PM1D (UTL_RF_PR_SOURCE_LEVEL_RANGE_MAX,  DESCRIPTION_CACHE_ONLY, alwsXfer, numChans));
    

   if(property_set.count(UTL_RF_PR_VECTOR_1PORT_MEASURE_READ) != 0)
    RegisterProperty(new UTL_RFMUX_PR_VECTOR_1PORT_MEASURE_READ(UTL_RF_PR_VECTOR_1PORT_MEASURE_READ, DESCRIPTION_READ, alwsXfer));
   if(property_set.count(UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP) != 0)
    RegisterProperty(new UTL_RFMUX_PR_VECTOR_1PORT_MEASURE_SETUP(UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP, DESCRIPTION_SETUP, alwsXfer));


  if(property_set.count(UTL_RF_PR_SWEPT_MEASURE_READ_DATA)!=0)
        RegisterProperty ( cacheMan.SweptMeasureReadData = new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SWEPT_MEASURE_READ_DATA,   DESCRIPTION_SETUP_ONLY, alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_1PORT_MEASURE_READ)!=0)
        RegisterProperty( cacheMan.Swept1PortMeasureRead = new UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_READ (UTL_RF_PR_SWEPT_1PORT_MEASURE_READ,  DESCRIPTION_READ,  alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP)!=0)
        RegisterProperty( cacheMan.Swept1PortSetup = new UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_SETUP(UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP, DESCRIPTION_SETUP, alwsXfer));
    




   if(property_set.count(UTL_RF_PR_DIGITIZER_LO_FREQUENCY) != 0)
    RegisterProperty(new Xfer_PROPERTY_FLOAT_PM1D(UTL_RF_PR_DIGITIZER_LO_FREQUENCY, DESCRIPTION_WRITE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_MEASURE_LO_FREQUENCY)!=0)
    RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML (UTL_RF_PR_MEASURE_LO_FREQUENCY, DESCRIPTION_WRITE, alwsXfer));
  if(property_set.count(UTL_RF_PR_MEASURE_PERFORMANCE)!=0)
    RegisterProperty ( cacheMan.MeasurePerformance = new Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE>       (UTL_RF_PR_MEASURE_PERFORMANCE,   DESCRIPTION_CACHE_ONLY,alwsXfer));
   if(property_set.count(UTL_RF_PR_SOURCE_PERFORMANCE)!=0)
    RegisterProperty ( cacheMan.SourcePerformance = new Xfer_PROPERTY_ENUM_S<RF_PERFORMANCE>       (UTL_RF_PR_SOURCE_PERFORMANCE,    DESCRIPTION_CACHE_ONLY, alwsXfer, RF_PERFORMANCE_HIGH_LINEARITY));
   if(property_set.count(UTL_RF_PR_START)!=0)
    RegisterProperty ( new Xfer_PROPERTY_INT_PINML                    (UTL_RF_PR_START,                 DESCRIPTION_SETUP_ONLY, alwsXfer));

    if(property_set.count(UTL_RF_PR_SWEPT_MEASURE_READ_DATA)!=0)
        RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_SWEPT_MEASURE_READ_DATA,   DESCRIPTION_SETUP_ONLY, alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_1PORT_MEASURE_READ)!=0)
        RegisterProperty( new UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_READ (UTL_RF_PR_SWEPT_1PORT_MEASURE_READ,  DESCRIPTION_READ,  alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP)!=0)
        RegisterProperty( new UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_SETUP(UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP, DESCRIPTION_SETUP, alwsXfer));
    
    if(property_set.count(UTL_RF_PR_VECTOR_2PORT_MEASURE_READ)!=0)
        RegisterProperty ( new UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_READ                   (UTL_RF_PR_VECTOR_2PORT_MEASURE_READ, DESCRIPTION_READ,  alwsXfer));
    if(property_set.count(UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP)!=0)
        RegisterProperty (cacheMan.Vector2PortSetup = new UTL_RFMUX_PR_VECTOR_2PORT_MEASURE_SETUP                 (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP,DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_2PORT_MEASURE_READ)!=0)
        RegisterProperty (new UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_READ (UTL_RF_PR_SWEPT_2PORT_MEASURE_READ,  DESCRIPTION_READ,  alwsXfer));
    if(property_set.count(UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP)!=0)
        RegisterProperty (cacheMan.Swept2PortSetup = new UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_SETUP                 (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP, DESCRIPTION_SETUP, alwsXfer));
    if(property_set.count(UTL_RF_PR_RECEIVE_PATH)!=0)
        RegisterProperty ( cacheMan.ReceivePath = new Xfer_PROPERTY_ENUM_PM1D<RF_RCV_PATH>       (UTL_RF_PR_RECEIVE_PATH,              DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS)!=0)
        RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS,DESCRIPTION_READ, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS)!=0)
        RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS,DESCRIPTION_READ, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS)!=0)
        RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS,DESCRIPTION_READ, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS)!=0)
        RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS,DESCRIPTION_READ, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_VECTOR_WAIT)!=0)
        RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_VECTOR_WAIT,               DESCRIPTION_CACHE, alwsXfer, numChans));       
     if(property_set.count(UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES)!=0)
       RegisterProperty ( new Xfer_PROPERTY_FLOAT_S1D                    (UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES,DESCRIPTION_CACHE_ONLY, alwsXfer));
 
     
    if(property_set.count(UTL_RF_PR_READ_NOISE_CALFACTORS)!=0)
        RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_READ_NOISE_CALFACTORS,  DESCRIPTION_READ, alwsXfer, numChans));   
    if(property_set.count(UTL_RF_PR_DUT_GAIN)!=0)
        RegisterProperty ( new Xfer_PROPERTY_FLOAT_PM1D                   (UTL_RF_PR_DUT_GAIN,                  DESCRIPTION_CACHE, alwsXfer, numChans));
    if(property_set.count(UTL_RF_PR_GENERATOR_ID_TONE_1)!=0)
        RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_GENERATOR>      (UTL_RF_PR_GENERATOR_ID_TONE_1,       DESCRIPTION_CACHE, alwsXfer, numChans, RF_GENERATOR_NONE));
    if(property_set.count(UTL_RF_PR_GENERATOR_ID_TONE_2)!=0)
        RegisterProperty ( new Xfer_PROPERTY_ENUM_PM1D<RF_GENERATOR>      (UTL_RF_PR_GENERATOR_ID_TONE_2,       DESCRIPTION_CACHE, alwsXfer, numChans, RF_GENERATOR_NONE));
    if(property_set.count(UTL_RF_PR_READ_SETUP)!=0)
        RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_READ_SETUP,            DESCRIPTION_SETUP, alwsXfer));

    if(property_set.count(UTL_RF_PR_SYNC_MODE)!=0)
        RegisterProperty ( new Xfer_PROPERTY_ENUM_S<RF_SYNC_MODE> (UTL_RF_PR_SYNC_MODE,   DESCRIPTION_CACHE_ONLY,alwsXfer));
    if(property_set.count(UTL_RF_PR_VECTOR_RATIO_AVERAGES)!=0)
        RegisterProperty ( new Xfer_PROPERTY_UNSIGNED_PM1D                (UTL_RF_PR_VECTOR_RATIO_AVERAGES,     DESCRIPTION_CACHE, alwsXfer, numChans, 1));
   
   if(property_set.count(UTL_RF_PR_RF_AWG_EXTERNAL)!=0)
       RegisterProperty ( new Xfer_PROPERTY_BOOL_S                       (UTL_RF_PR_RF_AWG_EXTERNAL,           DESCRIPTION_WRITE, alwsXfer));
   if(property_set.count(UTL_RF_PR_WAVEFORM_LOAD)!=0)
       RegisterProperty ( new Xfer_PROPERTY_STRUCT_PINML                 (UTL_RF_PR_WAVEFORM_LOAD,             DESCRIPTION_READ,  alwsXfer));

   
   // property not implemented in base driver, PORTEXP only, so no check against property_set 
   RegisterProperty (cacheMan.AttenUserDSA  = new UTL_RFMUX_PR_ATTEN_USER_DSA        (UTL_RF_PR_ATTEN_USER_DSA,     DESCRIPTION_WRITE_ONLY, numChans));
   RegisterProperty (cacheMan.SetupInit = new UTL_RFMUX_PR_SETUP_INIT                (UTL_RF_PR_SETUP_INIT,         DESCRIPTION_SETUP_ONLY));

   // Trigger Hw config and initialize if not already done.
   RFMUX_HARDWARE::get().initialize(Core::HWContext::getCurrentThreadHWContext());  

  RegisterGDTInstrument(new RFMUX_GDT_Instrument(_rfmuxHwType, RFMuxResourceMap::get().baseHwType(), DRIVER_NAME));


  // register common properties
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_CONNECT));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_CONNECT_MODE));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_FACTORS_READ));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_POWER_READ));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_POWER_READ_DATA));
  RegisterProperty(PRS->Add(UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA));
  RegisterProperty(PRS->Add(UTL_RF_PR_MODIFY_CAL_FILE));
  RegisterProperty(PRS->Add(UTL_RF_PR_TIME_DOMAIN_READ_DATA));
  RegisterProperty(PRS->Add(UTL_RF_PR_USER_MEASURE_READ_DATA));
  RegisterProperty(PRS->Add(UTL_RF_PR_VECTOR_MEASURE_READ_DATA));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_NOISE));
  RegisterProperty(PRS->Add(UTL_RF_PR_AUTOCAL_FILEINFO));
   
  if (IsDiagMode())
      RegisterDiagProperties();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::InitializeEntirePropertyCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_DRIVER::InitializeEntirePropertyCache()
{
  // debug
  if (IsDebugPrintActive())
    GetDebugLog() << "RFMUX_DRIVER::InitializeEntirePropertyCache()" << std::endl;
  
  // clear cache of each property
  for (short id = 0; id < GetPropertiesNum(); id++)
    if (GetProperty(id))
      GetProperty(id)->InitializeCache();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::SetNewSelectSetup()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_DRIVER::SetNewSelectSetup(bool isNewSetup)
{
    _isNewSelectSetup = isNewSetup;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::IsNewSelectSetup()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUX_DRIVER::IsNewSelectSetup()
{
    return _isNewSelectSetup;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::ProcessEvent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  if (IsDebugPrintActive())
    GetDebugLog() << "RFMUX_DRIVER::ProcessEvent(event=" << driver_event << ")" << std::endl;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); 

  // process events
  switch (driver_event)
  {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    RFMUX_RfSetupHelper::get().clearMappings();  // Clear all prior pinmappings.//TODO
    break;

  case UTL_DRIVER_EVENT_END_OF_TEST:
    break;

  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    // Default on Clock for all bricks in our area.
    RFMUX_HARDWARE::get().setSbcClock(hwc, true);
    break;

  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    RFMUX_HARDWARE::get().shutdown(hwc); // Shutdown RFMUX HW on unload
    break;

  case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON:
    break;

  case UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF:
    break;

  default:
    break;
  }
}
