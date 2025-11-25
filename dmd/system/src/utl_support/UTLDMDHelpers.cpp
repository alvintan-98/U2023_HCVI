#include <stack>
#include "UTLDMDHelpers.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include <map>                               //    STL map class
#include "UODResMapInterface.h"
#include "dev/UTL_ModelSupport.h"
#include "CInstrumentManager.h"

namespace {
  typedef std::vector<utl_IPinML> FilteredPinsList;
  FilteredPinsList filteredPins;
  typedef std::map<int, int> PgidByPgid; // pgid of results of idriver pins masked with filtered pins
  PgidByPgid maskedPgid;

//#define DEBUG_DMD_UTLSUPPORT
#ifdef DEBUG_DMD_UTLSUPPORT
#include <fstream>
  std::ofstream logfile("/tmp/debugDmdUtlSupport.log");
#endif
}

const unsigned short UTL_DMDHelpers::DMDModuleToCrateDelta = 105;
const unsigned short UTL_DMDHelpers::DMDSlotToSlotDelta = 1;
const unsigned short UTL_DMDHelpers::DMDSlotsPerTesthead = 10;

/**
 * Retrieve Diamond instrument information from eeprom and fill in DMD Testhead config
 */
void UTL_DMDGetBoardInfo()
{
	static bool isDone = false;
	if (!isDone) {
		CSCInstrumentManager::getIMInstance()->setBoardInfoToTHConfig();
		isDone = true;
	}
}

/**
 * Retrieve Diamond instrument information from DMD and fill in UTL board informations
 *
 * @param[in]  boardType DMD instrument type
 * @param[in]  getBoardName functor to get UTL board name of the Diamond instrument
 * @param[out] boards list of UTL board informations retrieved from DMD
 */
void UTL_DMDGetBoardIDs(csc::teInstrumentType boardType, UTL_DMDGetBoardNameBase const &getBoardName, UTL_DRIVER::UTL_BOARD_ENTRY_LIST &boards)
{
  boards.clear();

  // call DMD only if on real tester 
  if (UTL_DRIVER_MANAGER::isSimulator())
    return;

  // CSCTHConfigMap contains all DMD instruments info
  CSCTHConfigMap *const pTHConfig(CSCTHConfigMap::getInstance());
  //csc::teOnlineMode testerMode(pTHConfig->get_THConfigMode());
  // call DMD only if on DMD tester
  CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
  if (slotConfigMaps.empty())
    return;

  // retrieve boardInfo from eeprom
  UTL_DMDGetBoardInfo();

#ifdef DEBUG_DMD_UTLSUPPORT
  std::string boardName(getBoardName(0));
#endif

  // look for passed in instrument type
  for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
    CSCTHConfigMap::SlotConfigMap const &th_scfg(itr->second);
    csc::teInstrumentType const type(th_scfg.get_m_instrumentType());

    if (boardType == type) {
      //std::string const &name(getInstrumentName(type));
      unsigned short const crate( UTL_DMDHelpers::DMDModuleToCrateDelta ); // crate 105 is UTL GENERIC_TESTHEAD; always the same
      unsigned short const slot(th_scfg.get_m_slot() + UTL_DMDHelpers::DMDSlotToSlotDelta);

	  const LTXC::Core::InstrumentInfo *iInfo(th_scfg.get_m_instInfoPtr());
      unsigned short PNprefix(0);
      unsigned short PNnumber(0);
      unsigned short PNvariation(0);
      unsigned short PNrevision(0);
	  unsigned int  serial(0);
	  if (iInfo) {
		  const std::string &pNum(iInfo->getId().partNum());  // part number as ppp-nnnn 
		  const std::string &varS(iInfo->getId().variationId()); // variation   -xx
		  const std::string &brdR(iInfo->getId().revisionId());  // revision     AA
		  PNprefix = atoi(pNum.c_str());
		  PNnumber = (pNum.size() < 5) ? 0 : atoi(pNum.c_str() + 4);
		  PNvariation = atoi(varS.c_str());
		  PNrevision = (brdR.size() < 1) ? ' ' : toupper(brdR.at(0));
		  if (brdR.size() > 1) {
			  PNrevision <<= 8;
			  PNrevision |= toupper(brdR.at(1));
		  }
		  else
			  PNrevision |= PNrevision << 8; // duplicate the character (always uppercase)

		  serial = atol(iInfo->getId().serialNum().c_str());
	  }

      UTL_DRIVER::UTL_BOARD_ENTRY board = {
                     //       DMD                   =>   UTL
        crate,       // chassis/module 0            => crate     105
        slot,        // slot           0..9         => slot      1..10
        PNprefix,    // part number    PPP-nnnn-vvr => prefix    PPP
        PNnumber,    // part number    ppp-NNNN-vvr => number ID NNNN
        PNvariation, // part number    ppp-nnnn-VVr => variation VV
        PNrevision,  // part number    ppp-nnnn-vvR => revision  RR
        0,           // bank ?
        0,           // padding
        serial,      // serial number
        0,           // hss_ptr N/A
        0,           // hss offset N/A
        {0},         // padding[]
        '\0'};       // name  warning: must be literal C-String (no variable) in initialisation of char[]
      strcpy(board.brd_name, getBoardName(PNnumber));
#ifdef DEBUG_DMD_UTLSUPPORT
      boardName = getBoardName(PNnumber);
      logfile << "UTL_DMDGetBoardIDs board: crate=" << crate << ", slot=" << slot
              << ", PN=" << PNprefix << "-" << PNnumber << "-" << PNvariation << (char)(PNrevision >> 8) << (char)PNrevision
              << ", serial=" << serial << "=" << instrument.get_m_serialNum() << ", boardName=" << boardName << std::endl;
#endif
      boards.push_back(board);
    }
  }
#ifdef DEBUG_DMD_UTLSUPPORT
  logfile << "  UTL_DMDGetBoardIDs for " << boardName << " returns " << boards.size() << " boards." << std::endl;
#endif
}

// get DMD instrument type reference by DMD SignalID
CSCInstrumentType *UTL_DMDGetInstrumentType(csc::SignalID sigrefID)
{
  return CSCRM_ServicesResMapInterfaceImpl::getInterface()->getInstrumentType(sigrefID);
}

// get DMD instrument type reference by DMD Instrument type (for all pins)
CSCInstrumentType *UTL_DMDGetInstrumentType(csc::teInstrumentType type)
{
  return CSCInstrumentManager::getIMInstance()->getInstrumentTypePtr(type);
}

// get DMD signalID associated to utl_IPinML
csc::SignalID UTL_DMDGetSignalID(utl_IPinML const &pins, int hwType)
{
    static int IFid = UTL_GetInfrastructureID(SYSTEM_DMD_NAME);

    int pgid = pins.GetPgid();

    if (!filteredPins.empty()) {
        if (!maskedPgid.count(pgid)) {
        // there are filtered pins, search for intersect
        // do not take into account site info since Filtered pins apply to all active sites
        // Site control is handled elsewhere
            utl_IPinML currentFilteredPins(filteredPins.back());

            // we only care the filter pins with hardware type.
            currentFilteredPins.SetFilter(utl_HWAttr(hwType));
            bool const isSingleIdriverPin(pins.GetNumPins() == 1);
            int currentFilteredNumPins(currentFilteredPins.GetNumPins());
            bool const isSingleFilteredPin(currentFilteredNumPins == 1);

            // no intersection or empty filter pin, NIL signal ID will be returned;
            if (!currentFilteredNumPins || !pins.HasIntersection(currentFilteredPins )) {
                    maskedPgid[pgid] = UODResMapInterface::Instance()->getNilSignalIDPgid(hwType);
            }
            else if (isSingleIdriverPin && isSingleFilteredPin) {
                // if pin is filtered, use single pin pgid (pgid same for all sites) else use NilSignalID
                maskedPgid[pgid] = pgid;
            }
            else if (isSingleIdriverPin || isSingleFilteredPin) {
                // if pin is filtered, use single pin pgid (pgid same for all sites) else use NilSignalID
                  utl_IPinML const &singlePin((isSingleIdriverPin) ? pins : currentFilteredPins);
                  maskedPgid[pgid] = singlePin.GetPgid();
            }
            else {
                // both are multiple pins: if they are intersected, same pgid will
                // returned, and the channel map need to be updated. otherwise, NIL pgid will
                // be returned.
                if ( pins > currentFilteredPins ) {
                    maskedPgid[pgid] = currentFilteredPins.GetPgid();
                    if (UTL_ModelPinGroupDirty(maskedPgid[pgid], IFid)) {
                        UODResMapInterface::Instance()->LoadDiamondPinGroup(currentFilteredPins);
                    }
                }
                else  {
                    // has intersection. load original pin group first.
                    if (UTL_ModelPinGroupDirty(pgid, IFid)) {
                        UODResMapInterface::Instance()->LoadDiamondPinGroup(pins);
                    }
                    if ( currentFilteredPins >= pins ) {
                        // filter pins includes pins. return pins pgid
                        maskedPgid[pgid] = pgid;
                    }
                    else if ( pins > currentFilteredPins ) {
                        // pins includes filter pins. return filter
                        // pins pgid.
                        maskedPgid[pgid] = currentFilteredPins.GetPgid();
                        if (UTL_ModelPinGroupDirty(currentFilteredPins.GetPgid(), IFid)) {
                            UODResMapInterface::Instance()->LoadDiamondPinGroup(currentFilteredPins);
                        }
                    }
                    else {
                        maskedPgid[pgid] = pgid;
                        // intersect. 
                        // save original pin map and restore later.
                        UODResMapInterface::Instance()->saveSigInfo(pins, currentFilteredPins.GetPgid());
                        // load pin group with filter set.
                        UODResMapInterface::Instance()->LoadDiamondPinGroup(pins, true);
                    }
                }
            }
#ifdef DEBUG_DMD_UTLSUPPORT
std::cout << "M " << ((!currentFilteredNumPins) ? " D0" : (isSingleIdriverPin && isSingleFilteredPin) ? " SS" : (isSingleIdriverPin) ? " SM" : (isSingleFilteredPin) ? " MS" : " MM") << " oripgid=" << pgid << " pgid=" << maskedPgid[pgid] << std::endl;
#endif
        }
        pgid = maskedPgid[pgid];
        if (pgid < -1) // get correct hwType
            UODResMapInterface::Instance()->getNilSignalIDPgid(hwType);

    }
    else { // normal usage
    // check if the pin group dirty bit is set.
        if (UTL_ModelPinGroupDirty(pgid, IFid))
             UODResMapInterface::Instance()->LoadDiamondPinGroup(pins);
#ifdef DEBUG_DMD_UTLSUPPORT
std::cout << "M D- pgid=" << pgid << std::endl;
#endif
    }
    return UTL_DMDHelpers::Instance()->GetSignalIDbyPgid(pgid, hwType);
}

// get DMD signalID associated to utl_PinSRec available in a UTL pin iteration
csc::SignalID UTL_DMDGetSignalID(utl_PinSRec const &pin)
{
  int hwType(pin.GetHardwareType());
  int pgid = pin.GetPgid();
  if (!filteredPins.empty()) {
    if (!maskedPgid.count(pgid)) { // not yet stored
      // there are new filtered pins, find intersect and store resulting pgid
      utl_IPinML currentFilteredPins(filteredPins.back());
      if (!currentFilteredPins.GetNumPins())
        maskedPgid[pgid] = UODResMapInterface::Instance()->getNilSignalIDPgid(hwType);
      else {
        // we only care the filter pins with hardware type.
        currentFilteredPins.SetFilter(utl_HWAttr(hwType));
        bool isFilteredPinFound = false;
        for (utl_IPinMLIter ptr(currentFilteredPins.Begin()); !ptr.End() && !isFilteredPinFound; ++ptr)
          if (pin == *ptr)
            isFilteredPinFound = true;
        // if intersect, pin is included in filtered pins, thus use it else use NilSignalID
        maskedPgid[pgid] = (!isFilteredPinFound) ? UODResMapInterface::Instance()->getNilSignalIDPgid(hwType) : pgid;
      }
    }
#ifdef DEBUG_DMD_UTLSUPPORT
std::cout << "S " << ((!filteredPins.back().GetNumPins()) ? " D0" : " SX") << " oripgid=" << pgid << " pgid=" << maskedPgid[pgid] << std::endl;
#endif
    pgid = maskedPgid[pgid];
    if (pgid < -1) // get correct hwType
      UODResMapInterface::Instance()->getNilSignalIDPgid(hwType);
  }
#ifdef DEBUG_DMD_UTLSUPPORT
else std::cout << "S D- pgid=" << pgid << std::endl;
#endif

  return UTL_DMDHelpers::Instance()->GetSignalIDbyPgid(pgid, hwType);
}

// set UTL filtered pins
void UTL_DMDSetFilteredPins(utl_IPinML const &pins)
{
  filteredPins.push_back(pins);
  maskedPgid.clear();
}

// remove last filtered pins (in stack)
void UTL_DMDUnfilterPins(bool unsetAll)
{
  if ( unsetAll ) {
        UODResMapInterface::Instance()->restoreSigInfo();
        filteredPins.clear();
  }
  else {
        utl_IPinML currentFilteredPins(filteredPins.back());
        UODResMapInterface::Instance()->restoreSigInfo(currentFilteredPins);
        filteredPins.pop_back();
  }
  maskedPgid.clear();
}

// UTL_DMDHelpers class - it is utility class for instrument name to type map and Pgid to signalID  map.
UTL_DMDHelpers *UTL_DMDHelpers::Instance()
{
  static UTL_DMDHelpers *instance = new UTL_DMDHelpers();

  return instance;
}

UTL_DMDHelpers::UTL_DMDHelpers() : m_PgidToSigID(), m_instrumentNameToType()
{
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DD1096_16, csc::keInstrumentType_DPin96));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DD1096_32, csc::keInstrumentType_DPin96));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DD1096_64, csc::keInstrumentType_DPin96));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUCBIT, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUP5V, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUN5V, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUR5V, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUP12V, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUF24V, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUSPI, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUI2C, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIBUCAL, csc::keInstrumentType_DIBU));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DPS16, csc::keInstrumentType_DPS16));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_VIS16, csc::keInstrumentType_VIS16));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_VI1, csc::keInstrumentType_VIS16));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_AWGMW, csc::keInstrumentType_MULTI_WAVE));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_DIGMW, csc::keInstrumentType_MULTI_WAVE));
  m_instrumentNameToType.insert(std::make_pair(UTL_DMD_HWTYPE_HDVI, csc::keInstrumentType_HDVI));

}

UTL_DMDHelpers::~UTL_DMDHelpers()
{
    for (SignalIDByPgidMap::iterator iter = m_PgidToSigID.begin(); iter != m_PgidToSigID.end(); ++iter)
    {
        delete iter->second;
    }
}

// add a Pgid to signalID entry in the map.
void
UTL_DMDHelpers::AddPgidToSignalIDMap(int Pgid, int hwType, csc::SignalID sigID)
{
    SignalIDByPgidMap::iterator iter;
    HWToSig *hwToSigMap;
    if ( (iter= m_PgidToSigID.find(Pgid)) == m_PgidToSigID.end()) {
        hwToSigMap = new HWToSig();
        hwToSigMap->add(hwType, sigID);
        m_PgidToSigID.insert(std::make_pair(Pgid,hwToSigMap));
    }
    else {
         hwToSigMap = iter->second;
         hwToSigMap->add(hwType,sigID);
    }
}

// Isolation of CSCInstrumentManager interface.
void UTL_DMDHelpers::unload()
{
	CSCInstrumentManager::getIMInstance()->unload();
}

void UTL_DMDHelpers::startOfTest()
{
	CSCInstrumentManager::getIMInstance()->sot();
}

void UTL_DMDHelpers::endOfTest()
{
	CSCInstrumentManager::getIMInstance()->eot();
}

void UTL_DMDHelpers::loadResource()
{
	CSCInstrumentManager::getIMInstance()->loadResource();
}

// return the signalID by Pgid.
csc::SignalID
UTL_DMDHelpers::GetSignalIDbyPgid(int Pgid, int hwType)
{
    static int const dpin64HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
    static int const dpin32HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
    static int const dpin16HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_16);

    if ( hwType == dpin32HwType || hwType == dpin64HwType ) {
        hwType = dpin16HwType;
    }

    SignalIDByPgidMap::iterator iter;
    if ((iter= m_PgidToSigID.find(Pgid)) != m_PgidToSigID.end()) {
        HWToSig *hwToSigMap = iter->second;
#ifdef DEBUG_DMD_UTLSUPPORT
std::cout << " pgid=" << Pgid << " hwType=" << hwType << std::endl;
#endif
        return (hwToSigMap->get(hwType));
    }
    return 0;
}
void
UTL_DMDHelpers::ClearPgidToSigMap()
{
    SignalIDByPgidMap::iterator iter;
    for ( iter = m_PgidToSigID.begin(); iter != m_PgidToSigID.end(); ++iter){
        delete iter->second;
    }
    m_PgidToSigID.clear();
}

void
UTL_DMDHelpers::printPgidToSigID(std::ostream& stream)
{
    SignalIDByPgidMap::iterator iter;
    for ( iter = m_PgidToSigID.begin(); iter != m_PgidToSigID.end();
++iter){
        stream<<"Pgid:  "<<iter->first<<std::endl;
        HWToSig* hwToSigMap = iter->second;
        hwToSigMap->print(stream);
    }
}

// return the instrment name to intrumentType map.
UTL_DMDHelpers::InstrTypeByNameMap const &UTL_DMDHelpers::GetInstrNameToTypeMap()
{
	return m_instrumentNameToType;
}

//////////////////////////////// DMD Serializer Iterator /////////////////////////
void UTL_SERIALIZER_DMD_ITER::Begin() 
{
	Serializer.Resolve();
	
	if (CurrentIterator) delete CurrentIterator;
    
	if (Serializer.GetPinsToSerialize().GetNumPins() && 
    	(Mode & SERIAL_GROUP))
    {
    	CurrentIterator = new UTL_SERIALIZER_DMD_PIN_SITE_ITER (
        	Serializer, Instrument, RestoreSites);
        CurrentMode = SERIAL_GROUP; 
    }
    else if (Serializer.GetPgidAndValuesPairs().size() && 
    	(Mode & PARALLEL_GROUPS))
    {
    	CurrentIterator = new UTL_SERIALIZER_PARALLEL_ITER (Serializer);
        CurrentMode = PARALLEL_GROUPS; 
    }
    else
    {
    	CurrentIterator = NULL;
        CurrentMode = ALL_GROUPS;
    }
}

void UTL_SERIALIZER_DMD_ITER::CacheUpdate(bool update)
{
	UpdateCache = update;
}
