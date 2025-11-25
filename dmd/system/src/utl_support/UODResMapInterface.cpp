#include "UODResMapInterface.h"
#include "CSCRM_ResMap.h"  // libDMDDevice
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "CSCRM_ResChannelPairImpl.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include <map>                               //    STL map class
#include "CInstrumentManager.h" // libDMDSer
#include "Profiler/Region_Timer.hxx"

#include "UTLDMDHelpers.h"
#include <stack>

using namespace LTXC;

namespace {
	Cosmos::Mutex m_mutex(__FILE__);

	struct LCL_InstrTypeInfo {
		int          maxChannel;
		int          sigMapStart;
		enum CsType { CS_None, CS_Full, CS_Any } channelShare;
	};
	void initInstrTypeInfo(LCL_InstrTypeInfo &info, int m, int s, LCL_InstrTypeInfo::CsType t) {
		info.maxChannel   = m;
		info.sigMapStart  = s;
		info.channelShare = t;
	}

	typedef std::map<csc::teInstrumentType, LCL_InstrTypeInfo> DMD_SysDef;
	DMD_SysDef m_sysDef; // System config: Hardcoded based on legacy sysdef.txt contents.
    std::map<int, csc::teInstrumentType> m_hwTypeToInstrumentType; // System config: unison hwType -> diamond instrument type

	// Map of type / SigCount. Used to determine free locations in the instrument for pinGroup programming.
    typedef std::map<csc::teInstrumentType, Cosmos::AutoInt> SigCountByInstrtypeMap;
    SigCountByInstrtypeMap m_mapInstrTypeToSigCount; // instrumentType->SignalCount 

    int m_resIndex(0);
    typedef std::map<csc::UINT32, std::vector<CSCRM_ResChannelPair*> *> SiteChannelMapType;
    typedef std::map<csc::SignalID, SiteChannelMapType *> SignalMapType;
    struct SigInfo {
        int filter;
        std::map<int, SignalMapType *> *sigInfoMap;
    };
    std::stack <SigInfo> m_saveSigInfo;
    int m_savePgid(-2); // current filter pin pgid.

	struct PgidNilSigIDInfo {
		int pgid;
		int slot;
		int hwType;
		PgidNilSigIDInfo(int pgid = -1, int slot = -1, int hwType = -1):
			pgid(pgid), slot(slot), hwType(hwType) {}
	};
	typedef std::map<csc::teInstrumentType, PgidNilSigIDInfo> PgidByHwTypeMap;
	PgidByHwTypeMap pgidNilSigIDByHwType;

	//----------------------------------------------------------------------------------------------------
	//Private methods: 

    // Generate new signal ID and create the Pgid map. signalID format = InstrumentID(4bits)+SignalNo(4bits)
    std::map<csc::InstrumentTypeID, csc::SignalID> m_mapInstrTypeToSigID; // instrumentTypeID->SignalID
	std::map<int, csc::SignalID> 				   m_mapVI1xToSigID; 	  // special mapping for SignalID
    csc::SignalID lclCreateSignalID(csc::InstrumentTypeID uiInstrID, int hwType, int Pgid, int slot = -1, int chan = -1 ) {
		csc::teInstrumentType instrType(getInstrumentType(uiInstrID)); //** Global - getInstrumentType defines in idTranslation.h.
		csc::SignalID uiSigGroupID(0);
		bool	foundVI1( false );
		int		slotChan( -1 );
		bool	hwTypeIsVI1x( UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_VI1) == hwType );
		std::map<int, csc::SignalID>::iterator vi1xSigIDPos;
		if ( hwTypeIsVI1x )
		{
			if ( slot >= 0 )
			{
				slotChan = (Pgid * 10000) + (slot * 100) + chan;		//	need to also include the Pgid
				vi1xSigIDPos = m_mapVI1xToSigID.find( slotChan );
				if (vi1xSigIDPos != m_mapVI1xToSigID.end()) {
					uiSigGroupID = vi1xSigIDPos->second;
					foundVI1 = true;
				}
			}
		}
		if ( ! foundVI1 )
		{
			std::map<csc::InstrumentTypeID, csc::SignalID>::iterator sigIDPos(m_mapInstrTypeToSigID.find(uiInstrID));
			if (sigIDPos == m_mapInstrTypeToSigID.end()) {
				DMD_SysDef::const_iterator itr(m_sysDef.find(instrType));
				if (itr != m_sysDef.end())
					uiSigGroupID = itr->second.sigMapStart;
			}
			else 
			{
				uiSigGroupID = sigIDPos->second + 1;
			}
		}
		if ( hwTypeIsVI1x )
		{
			m_mapVI1xToSigID[ slotChan ] = uiSigGroupID;
		}
		m_mapInstrTypeToSigID[uiInstrID] = uiSigGroupID;
		csc::SignalID sigID(createSignalID(uiInstrID, uiSigGroupID)); // call diamond code in src/common/idTranslation.cpp

		static int dpinHwType = -1;
		int		locHwType = hwType;
		if ( instrType == csc::keInstrumentType_DPin96 ) {
			// All DPIN96-<64,32,16>'s goes to same diamond instrument type.
			if ( dpinHwType == -1 ) {
				dpinHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_16);
			}
			locHwType = dpinHwType;
		}
		UTL_DMDHelpers::Instance()->AddPgidToSignalIDMap(Pgid, locHwType, sigID);

#if 0
		printf( "\t #### Pgid %4d  slotChan %8d  hwtype %4d  locHwType %4d sigID %0#10X\n", Pgid, slotChan, hwType, locHwType, sigID );
#endif

		return sigID;
	}

    // Generate a new instrumentTypeID = type(2bits)+version(2bits)
    csc::InstrumentTypeID lclCreateInstrumentID(csc::teInstrumentType instrType) {
		int version(0);
		//**** Look at this.  CSCRS_InstrumentType *pInstr(m_sysDef->getInstrumentTypeByType(instrType));
		//if ( pInstr ) version = pInstr->getLastVersion();
		csc::InstrumentTypeID id = version;
		setInstrumentType(id, instrType);    //** Global WHERE FROM??
		return id;
	}

    // return DMD instrument type by unison hwType.
    csc::teInstrumentType lclGetInstrumentType(int hwType) {
		std::map<int, csc::teInstrumentType>::iterator iter(m_hwTypeToInstrumentType.find(hwType));
		if (iter != m_hwTypeToInstrumentType.end()) return iter->second;
		return csc::keInstrumentType_Unknown;
	}

    // Generate diamond resource ID.
    std::map<int, csc::ResID> m_locToResID;	// Map to determine if a new ID.
   //resID format= InstrumentID(4bytes)+slot(2bytes)+brdNo(2bytes)
    bool lclCreateResID(csc::InstrumentTypeID instID, int slot, csc::ResID &resID) {
		int loc(slot & 0xffff);
		std::map<int, csc::ResID>::iterator iter(m_locToResID.find(loc));
		if (iter != m_locToResID.end()) {
			resID = iter->second;
			return false;
		}
		resID = m_resIndex; // the brd ID auto increment.
		++m_resIndex;

		setInstrumentIDInResID(resID, instID); //** Global WHERE FROM??
		setSlotInResID(resID, slot);           //** Global WHERE FROM??

		m_locToResID.insert(std::make_pair(loc, resID));
		return true;
	}

	void lclValidationCheck(csc::UINT32 resId, csc::UINT32 channel, int sdx, csc::UINT32 &uiSame) {
		static std::map<csc::UINT32, std::set<csc::UINT32> > mapResToChan; // resource validatation.
		std::map<csc::UINT32, set<csc::UINT32> >::iterator iter;
		std::set<csc::UINT32> setChannels;

		if ( !sdx )  {
			for(iter = mapResToChan.begin(); iter != mapResToChan.end(); ++iter)
				iter->second.clear();
			mapResToChan.clear();
		}

		// resource validatation check.
		iter = mapResToChan.find(resId);
		if (iter == mapResToChan.end()) {
			setChannels.clear();
			setChannels.insert(channel);
			mapResToChan[resId] = setChannels;
		}
		else {
			if (iter->second.find(channel) == iter->second.end()) 
				iter->second.insert(channel);
			else
				uiSame++;
		}
	}

	std::string DMD_GetPinNameFromPgid(int pgid) {
		std::string pname = UTL_GetPinName(pgid);
		if (pname.empty()) return "Unknown";
		return pname;
	}

	//----------------------------------------------------------------------------------------------------
	UODResMapInterface *m_instance(0);
}

UODResMapInterface *UODResMapInterface::Instance()
{
	if (!m_instance) m_instance = new UODResMapInterface();
	return m_instance;
}

UODResMapInterface::UODResMapInterface()
{
	const std::map<std::string, csc::teInstrumentType>&instrumentNameToType = UTL_DMDHelpers::Instance()->GetInstrNameToTypeMap();

	UTL_RESOURCE_MANAGER *UOD_ResourceManager = UTL_RESOURCE_MANAGER::instance();
	int hwTypeNum = UOD_ResourceManager->GetHardwareTypeNum();
	for ( int i = 0; i < hwTypeNum; i++) {
		const char *hwName = UOD_ResourceManager->GetHardwareTypeName(i);
		std::map<std::string, csc::teInstrumentType>::const_iterator iter(instrumentNameToType.find(hwName));
		if (iter != instrumentNameToType.end()) 
			m_hwTypeToInstrumentType.insert(std::make_pair(i, iter->second)); 
	}
	// System config: Hardcoded based on legacy sysdef.txt contents.
	//                                                       MaxChan, sigMapStart,  channelSharingType
	initInstrTypeInfo(m_sysDef[csc::keInstrumentType_DPin96],     96, 4096, LCL_InstrTypeInfo::CS_Full);
	initInstrTypeInfo(m_sysDef[csc::keInstrumentType_DPS16],      30,    0, LCL_InstrTypeInfo::CS_Any);
	initInstrTypeInfo(m_sysDef[csc::keInstrumentType_VIS16],      24,    0, LCL_InstrTypeInfo::CS_Any);
	initInstrTypeInfo(m_sysDef[csc::keInstrumentType_MULTI_WAVE],  8,    0, LCL_InstrTypeInfo::CS_Any);
	initInstrTypeInfo(m_sysDef[csc::keInstrumentType_DIBU],      256,    0, LCL_InstrTypeInfo::CS_Any);
	initInstrTypeInfo(m_sysDef[csc::keInstrumentType_HDVI],      135, 4096, LCL_InstrTypeInfo::CS_Full);
}

UODResMapInterface::~UODResMapInterface()
{ // Never destroyed.
}

// Clear out sigMap related tables not the system / instrument Type tables that do not change.
void UODResMapInterface::clear()
{
	m_locToResID.clear();
	m_mapInstrTypeToSigID.clear();
	m_mapVI1xToSigID.clear();
	m_mapInstrTypeToSigCount.clear();
	pgidNilSigIDByHwType.clear();
	m_resIndex = 0;
	m_savePgid = -2;
	UTL_DMDHelpers::Instance()->ClearPgidToSigMap();
}

void UODResMapInterface::printResMap(std::ostream &log)
{
	CSCRM_ResMap *resMapInterface = CSCRM_ResMap::getInterface();
	resMapInterface->print(log);
}

// return nilSignalID pgid and associated hwtype it was created with
int UODResMapInterface::getNilSignalIDPgid(int &hwType)
{
	PgidNilSigIDInfo &info(pgidNilSigIDByHwType.find(lclGetInstrumentType(hwType))->second);
	hwType = info.hwType;
	return info.pgid;
}

// return ResID for given slot
int UODResMapInterface::getResID(int slot)
{
        int resID(-1);
        int loc(slot & 0xffff);
        std::map<int, csc::ResID>::iterator iter(m_locToResID.find(loc));
        if (iter != m_locToResID.end()) {
                resID = iter->second;
        }
	return resID;
}


//create the diamond resource map which includes the signal map, sysdef and resDef objects.
//This is for pin map changes. For group/expression, it should use different 
//fucntion which only load one entry. 
// the two args are passed in from UTL. pinML includes all pins defined in the loadboard.
// loadboard is the current active load board.
void UODResMapInterface::LoadDiamondResource(const utl_IPinML &pinML/*, const Adapterboard &adapterbrd*/)
{
    int nsites = 0;
    const SITE *Sites = UTL_SiteInfo::GetLoadedSites(nsites);
    try {
        clear();
    	// create service resmap interface.
    	CSCRM_ServicesResMapInterfaceImpl* serviceResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();

    	// fill up signalMap (PinMap in unison). This is one to one for all signals in the loadboard.
    	CSCRM_ResMap *resMapInterface = serviceResMap->getResMap();

    	int numPins = pinML.GetNumPins();
    	typedef std::map<int, int> LocationCountMap;
    	LocationCountMap locToCount;
    	LocationCountMap::iterator pos;

    	//  count Signal Group Count for each Instrument Type
    	for (int pin = 0; pin < numPins; ++pin) {
            bool foundDMDType = false;
			csc::teInstrumentType currInstrType = csc::keInstrumentType_Unknown;
            for (int sdx = 0; sdx < nsites; ++sdx) {
                utl_PinSRec psRec = pinML.GetPinRec(Sites[sdx], pin);
                csc::teInstrumentType instrType(lclGetInstrumentType(psRec.GetHardwareType()));
                if ( !sdx ) { // first site. 
                    if (instrType != csc::keInstrumentType_Unknown) {
                        ++m_mapInstrTypeToSigCount[instrType];
                        foundDMDType = true;
                    }
                }
                else {
                    if ( instrType != currInstrType ) {
                        std::string sigName;
                        resMapInterface->clear();
                        // report error.  all sites have to be same instruments
                        CSCErrorException e("Signal is connected to different instrument types across sites.  All sites have to be same instrument.");
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
						return;
                   }
                }
                currInstrType = instrType;
                // get resource count.
                if ( foundDMDType ) {
                    int loc = psRec.GetBoardSlot() & 0xffff;
                    ++locToCount[loc];
                }
            } // sdx
        } // pin

        // add the NIL SignalID per instrument type (with the first hwtype):
        // increment sigcount per instrument type once
        for(SigCountByInstrtypeMap::iterator str(m_mapInstrTypeToSigCount.begin()),
                sEnd(m_mapInstrTypeToSigCount.end()); str != sEnd; ++str)
            ++str->second;

		// increment location as many times as there are sites
    	for (LocationCountMap::iterator ltr(locToCount.begin()), lEnd(locToCount.end()); ltr != lEnd; ++ltr)
      		ltr->second += nsites;

    	// always init to the max resource number to avoid relocate memory.
    	serviceResMap->init(locToCount.size(), (csc::UINT32)nsites, UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester(), UTL_RESOURCE_MANAGER::instance()->GetSlotsPerCage());
    	serviceResMap->setApplicationMode();

    	// add instrument type in ResMap.
		const SigCountByInstrtypeMap::const_iterator sEnd(m_mapInstrTypeToSigCount.end());
		for(DMD_SysDef::const_iterator itr(m_sysDef.begin()), etr(m_sysDef.end()); itr != etr; ++itr) {
      		SigCountByInstrtypeMap::const_iterator str(m_mapInstrTypeToSigCount.find(itr->first));
      		int sigID((str == sEnd) ? 0 : (int) str->second);
      		resMapInterface->addInstrumentType(itr->first, sigID, itr->second.sigMapStart, itr->second.maxChannel);
    	}

    	int pgidNilSignalID = -1; // NilSignalID pgid starts at -2 and decrements, -1 may be overused already in UTL as non valid pgid
		bool sigMapValid = true;
		std::string instrName;
    	// fill up the pin map
    	for (int pin = 0; pin < numPins; ++pin) {
			const LCL_InstrTypeInfo *pInstrType(0);
      		csc::teInstrumentType instrType(csc::keInstrumentType_Unknown);
      		csc::InstrumentTypeID instrTypeID;
      		csc::SignalID sigID;
			csc::UINT32 uiSame = 0;
			std::string sigName;
      		for (int sdx = 0; sdx < nsites; ++sdx) {
       			utl_PinSRec const &psRec(pinML.GetPinRec(Sites[sdx], pin));
       			int hwType(psRec.GetHardwareType());
       			int slot(psRec.GetBoardSlot());
       			int chan(psRec.GetBoardChannel());
				instrName = psRec.GetTesterBusResourceItem().getInstrInfo().getName();
				sigName = DMD_GetPinNameFromPgid(psRec.GetPgid());
       			if (!sdx) {
       				// all sites should be same resource.
       				instrType = lclGetInstrumentType(hwType);
					DMD_SysDef::const_iterator itr(m_sysDef.find(instrType));
					if (itr == m_sysDef.end()) 
            			break;

					pInstrType = &itr->second;
          			instrTypeID = lclCreateInstrumentID(instrType);
          			if (!pgidNilSigIDByHwType.count(instrType)) {
            			pgidNilSigIDByHwType.insert(std::make_pair(instrType, PgidNilSigIDInfo(--pgidNilSignalID, slot, hwType)));
		  			}
					uiSame = 0;
        		}
        		csc::ResID resID;
       			if (lclCreateResID(instrTypeID, slot, resID))
       				resMapInterface->addResource(resID, instrType, slot);

        		if (!sdx) // signal ID is for all sites: CreateSignalID must be called after CreateResID
       				sigID = lclCreateSignalID(instrTypeID, hwType, psRec.GetPgid(), slot, chan);	
#if 0
		printf( "\t#### sigName %-12s :: sigId %0#10X instrType %4d / hwType %4d : slot %3d : chan %3d\n", sigName.c_str(), sigID, 
				instrType, (int)hwType, (int)slot, chan );
#endif
       			// for now just use pseudo, it will be filled later
       			resMapInterface->addSignal(sigID, CSC::DMD::SIGTYPE_PSEUDO, sdx, resID, psRec.GetBoardChannel());
				if (pInstrType->channelShare == LCL_InstrTypeInfo::CS_Full)
					lclValidationCheck(resID, psRec.GetBoardChannel(), sdx, uiSame);
			}
        	if (!UTL_DRIVER_MANAGER::isSimulator() && uiSame > 0) {
            	if ((pInstrType->channelShare == LCL_InstrTypeInfo::CS_Full) && (uiSame != nsites - 1)) {
                	CSCErrorChannelSharingViolation e("Channel sharing violation");
                	e.setFormattedMessage(e.getFormat(), sigName.c_str(), "No", instrName.c_str());
					UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            	}
   			}
		}

    	// add the NIL SignalID per hwType
		for (PgidByHwTypeMap::const_iterator ptr(pgidNilSigIDByHwType.begin()), pEnd(pgidNilSigIDByHwType.end()); ptr != pEnd; ++ptr) {
    		csc::teInstrumentType const instrType(ptr->first);
      		// pgidNilSigIDByHwType was filled in with valid instrument type
      		csc::InstrumentTypeID const instrTypeID(lclCreateInstrumentID(instrType)); // all sites should be same resource
      		int const hwType(ptr->second.hwType);
      		int const slot(ptr->second.slot);

#if 0
		printf( "\t #### LoadDiamondResource get ( hwType %4d : slot %3d\n", (int)hwType, (int)slot );
#endif

      		csc::SignalID sigID;
      		for (int sdx = 0; sdx < nsites; ++sdx) {
        		csc::ResID resID;
        		if (lclCreateResID(instrTypeID, slot, resID))
          			resMapInterface->addResource(resID, instrType, slot);
        		if (!sdx) // signal ID is for all sites: CreateSignalID must be called after CreateResID
          			sigID = lclCreateSignalID(instrTypeID, hwType, ptr->second.pgid);	

        		resMapInterface->addSignal(sigID, CSC::DMD::SIGTYPE_PSEUDO, sdx, resID, csc::NIL_CHANNELID/*no channels to set*/);	
      		}

#if 0
			printf( "\t      LoadDiamondResource get ( hwType %4d : slot %3d\n", (int)hwType, (int)slot );
#endif
    	}
#if 0
			printf( "\n" );
#endif

	    CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();

    	std::vector<csc::UINT32> failSlot;
    	std::vector<csc::UINT32> failInstType;
    	pIManager->initResourceMap(serviceResMap, failSlot, failInstType);
    	serviceResMap->generateTables();
	    pIManager->loadResource();
    	pIManager->loadInit();
	}
	catch (CSCErrorException &exc) {
    	std::cout << exc.getInternalMessage();
  	}
	CSCException::clearException();
}

void UODResMapInterface::LoadDiamondPinGroup(const utl_IPinML &pinML, bool filtered)
{
	try {
		int numPins = pinML.GetNumPins();       
		int nsites = 0;
		const SITE *Sites = UTL_SiteInfo::GetLoadedSites(nsites);
		CSCRM_ResMap *resMapInterface =  CSCRM_ResMap::getInterface();
		static int dpin64HwType = -1;
		static int dpin32HwType = -1;
		static int dpin16HwType = -1;
		
		if ( dpin64HwType == -1 ) {
			dpin64HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
		}
		if ( dpin32HwType == -1 ) {
			dpin32HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
		}
		if ( dpin16HwType == -1 ) {
			dpin16HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_16);
		}

		if ( numPins  == 0) {
			return;
		}
		int Pgid = pinML.GetPgid();
		std::vector<int> hwTypes;
		int numHWTypes = pinML.GetAllTypes().StuffHWTypes(hwTypes);
		csc::SignalID sigID;
		csc::InstrumentTypeID instrTypeID;
		std::map<csc::ResID, std::set<csc::SignalID> > updateSigList;
		std::map<csc::SignalID, bool> isNewSigGrp;
		CSCRM_InstrumentTypeInfo *resInstrPtr;
		bool isDpin96 = false;
		for ( int i = 0; i < numHWTypes; i++ ) {
			// dpin1096-16 and dpin96-32 are same instrument type in diamond. so
			// we only create one instrument type.
			if ( isDpin96 && (hwTypes[i] == dpin64HwType || hwTypes[i] == dpin32HwType ||
							  hwTypes[i] == dpin16HwType) ) 
				continue;

			csc::teInstrumentType instrType(lclGetInstrumentType(hwTypes[i]));

			if ( (sigID = UTL_DMDHelpers::Instance()->GetSignalIDbyPgid(Pgid, hwTypes[i])) == 0) {
				// new signal group, add instrument.
				// assume all pins are same instrument.
				if (instrType == csc::keInstrumentType_Unknown) 
					continue;

				instrTypeID = lclCreateInstrumentID(instrType);

				// update the last group count.
				resInstrPtr = resMapInterface->getInstrumentTypeByType(instrType);
				SigCountByInstrtypeMap::iterator sigIDPos(m_mapInstrTypeToSigCount.find(instrType));
				if (sigIDPos == m_mapInstrTypeToSigCount.end()) {
					m_mapInstrTypeToSigCount[instrType] = 1;
					resInstrPtr->setLastGroup(1);
				}
				else {
					int sigCount = ++sigIDPos->second;
					resInstrPtr->setLastGroup(sigCount);
				}
				sigID = lclCreateSignalID(instrTypeID, hwTypes[i], Pgid);
				isNewSigGrp[sigID] = true;
			}
			else {
				// existing signal ID, remove the channel map.
				resInstrPtr = resMapInterface->getInstrumentTypeByTypeEx(resMapInterface->getInstrumentTypeForSignal(sigID));
				if ( resInstrPtr ) 
					resInstrPtr->deleteSigGroup(sigID);
            
				CSCRM_ResourceInfoImpl*     pResource;
				CSCRM_SigChannelPairsImpl*  pPairs;
				for (csc::UINT32 uiResource = 0; uiResource < resMapInterface->getResourceCount(); ++uiResource) {
					pResource = resMapInterface->getResourceInfoEx(uiResource);
					if ( instrType != pResource->getInstrumentType()) 
						continue;

					for (csc::UINT32 uiSite = 0; uiSite < nsites; ++uiSite) {
						pPairs = resMapInterface->getSignalChannelEx(pResource->getID(), uiSite);
						if ( pPairs ) {
							pPairs->deleteSigInfo(sigID);
						}
					}
				}
				isNewSigGrp[sigID] = false;
			}
			if ( hwTypes[i] == dpin16HwType || hwTypes[i] == dpin32HwType || hwTypes[i] == dpin64HwType ) {
                isDpin96 = true;
			}
		}
		csc::SignalID lastSigId = 0;
		// fill up the channel info.
		for ( int pin = 0; pin < numPins; pin++) {
			for (int i = 0; i < nsites; i++) {
				csc::teInstrumentType instrType;
				csc::InstrumentTypeID instrTypeID;

				utl_PinSRec psRec;
				if ( !filtered ) { 
					psRec = pinML.GetPinRec(Sites[i], pin);
				}
				else {
					psRec = pinML.GetFilteredPinRec(Sites[i], pin);
					if (psRec.Valid() != true )
                        continue;
				}
				if ( i == 0 ) {
					// all sites should be same resource.
					instrType = lclGetInstrumentType(psRec.GetHardwareType());
					if (instrType != csc::keInstrumentType_Unknown) {
						instrTypeID = lclCreateInstrumentID(instrType);
					}
					else 
						break;
				}

				sigID = UTL_DMDHelpers::Instance()->GetSignalIDbyPgid(Pgid, psRec.GetHardwareType());
				if ( sigID == 0 ) break;

				csc::ResID resID;
				int slot(psRec.GetBoardSlot());
				if (lclCreateResID(instrTypeID, slot, resID))
					resMapInterface->addResource(resID,instrType, slot);

				// get type for signal type.
				// for now just use pseduo, it will be filled later.
				resMapInterface->addSignalGroup(sigID, i, resID,psRec.GetBoardChannel());
				std::map<csc::ResID, std::set<csc::SignalID> >::iterator pos;
				if ( (pos = updateSigList.find(resID)) == updateSigList.end()) {
					std::set<csc::SignalID> sigIds;
					sigIds.insert(sigID);
					updateSigList.insert(make_pair(resID, sigIds));
				}
				else {
					std::set<csc::SignalID> &sigIds = pos->second;
					std::set<csc::SignalID>::iterator pos = sigIds.find(sigID);
					if ( pos == sigIds.end() ) {
						sigIds.insert(sigID);
						//   updateSigList[resID] = sigIds;
					}
				}
			}
		}
		// search all resource if there same type, add it to sig list, so all same
		// instruments have same group count.
		CSCRM_ResourceInfoImpl*     pResource;
		for (csc::UINT32 uiResource = 0; uiResource < resMapInterface->getResourceCount(); ++uiResource) {
			pResource = resMapInterface->getResourceInfoEx(uiResource);
			csc::ResID resId = pResource->getID();
			csc::InstrumentTypeID instrId = getInstrumentIDByResID(resId);
			if ( updateSigList.find(resId) == updateSigList.end()) {
				// check if same type. if so, add it in.
				std::map<csc::ResID, std::set<csc::SignalID> >::iterator pos;
				for ( pos = updateSigList.begin(); pos != updateSigList.end(); ++pos) {
					if ( getInstrumentIDByResID(pos->first) == instrId ) {
						std::set<csc::SignalID> sigIds(pos->second);
						updateSigList.insert(make_pair(resId, sigIds));
						break;
					}
				}    
			}
		}

		CSCRM_ServicesResMapInterfaceImpl* serviceResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();   
		// update the signal map table for the signal list.
		serviceResMap->updateTables(updateSigList, isNewSigGrp);
		CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
		pIManager->updateResource(updateSigList);
	}
	UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

void UODResMapInterface::saveSigInfo(const utl_IPinML &pinML, int filteredPgid, bool restoreAll)
{
    Region_Timer rt( "saveSigInfo", __FILE__, __LINE__, 0 );
    int nsites = 0;
    const SITE *Sites = UTL_SiteInfo::GetLoadedSites(nsites);

    int pgid = pinML.GetPgid();
    SigInfo sigInfo;

	std::map<int, SignalMapType *> * sigInfoMap;
    bool isNew = false;
    if ( restoreAll ) {
        isNew = m_saveSigInfo.empty();
    }
    else {
        isNew = (m_savePgid != filteredPgid);
    }
    if ( !isNew ) {
        // save filter pins.
        sigInfoMap = m_saveSigInfo.top().sigInfoMap;
        if ( sigInfoMap->find(pgid) != sigInfoMap->end()) {
            return;
        }
        sigInfo = m_saveSigInfo.top();
        m_saveSigInfo.pop();
    }
    else {
        sigInfoMap = new std::map<int, SignalMapType *> ;
        sigInfo.filter = filteredPgid;
        sigInfo.sigInfoMap = sigInfoMap;
    }

	std::vector<int> hwTypes;
    int numHWTypes = pinML.GetAllTypes().StuffHWTypes(hwTypes);   
    CSCRM_ResMap *resMapInterface =  CSCRM_ResMap::getInterface();
    static int dpin64HwType = -1;
    static int dpin32HwType = -1;
    static int dpin16HwType = -1;

    if ( dpin64HwType == -1 ) {
        dpin64HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
    }
    if ( dpin32HwType == -1 ) {
        dpin32HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
    }
    if ( dpin16HwType == -1 ) {
        dpin16HwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_16);
    }

    CSCRM_InstrumentTypeInfo *resInstrPtr;
    bool isDpin96 = false;
    
	std::map<csc::SignalID, SiteChannelMapType*> *sigMap = new std::map<csc::SignalID, SiteChannelMapType*>;
    
    for ( int i = 0; i < numHWTypes; i++ ) {
        // dpin1096-16 and dpin96-32 are same instrument type in diamond. so
        // we only create one instrument type.
        if ( hwTypes[i] == dpin64HwType || hwTypes[i] == dpin32HwType || hwTypes[i] == dpin16HwType)  {
            if ( isDpin96 ) continue;
            isDpin96 = true;
        }

        csc::SignalID sigID;
        if ( (sigID = UTL_DMDHelpers::Instance()->GetSignalIDbyPgid(pgid, hwTypes[i])) == 0) {
			return;
        }
        resInstrPtr = resMapInterface->getInstrumentTypeByTypeEx(resMapInterface->getInstrumentTypeForSignal(sigID));
        SiteChannelMapType *mapSiteChannels = new SiteChannelMapType;
        for (csc::UINT32 uiSite = 0; uiSite < nsites; ++uiSite) {
			std::vector<CSCRM_ResChannelPair*>* pPairs = resInstrPtr->getResChannel(getSignalGroup(sigID), uiSite);
			std::vector<CSCRM_ResChannelPair*>::iterator pos;
			std::vector<CSCRM_ResChannelPair*> *channelPairs = new std::vector<CSCRM_ResChannelPair*>;
            mapSiteChannels->insert(make_pair(uiSite, channelPairs));
            for ( pos = pPairs->begin(); pos != pPairs->end(); ++pos) {
                CSCRM_ResChannelPairImpl * pPair = new CSCRM_ResChannelPairImpl();
                pPair->setChannel((*pos)->getChannel());
                pPair->setResourceID((*pos)->getResource());
                channelPairs->push_back(pPair);
            }
        }
        sigMap->insert(make_pair(sigID, mapSiteChannels));
    }
    sigInfoMap->insert(make_pair(pgid, sigMap));
    m_saveSigInfo.push(sigInfo);
    m_savePgid = filteredPgid;
}

void UODResMapInterface::restoreSigInfo(const utl_IPinML &pinML)
{
    if ( pinML.GetPgid() != m_savePgid ) {
        // no need to restore.
        return;
    }
    restoreSigInfo();
}

void UODResMapInterface::restoreSigInfo()
{
    Region_Timer rt( "restoreSigInfo", __FILE__, __LINE__, 0 );
    if ( m_saveSigInfo.empty() ) {
        return;
    }
    int nsites = 0;
    const SITE *Sites = UTL_SiteInfo::GetLoadedSites(nsites);
    CSCRM_ResMap *resMapInterface =  CSCRM_ResMap::getInterface();
	std::map<csc::ResID, std::set<csc::SignalID> > updateSigList;
	std::map<csc::ResID, std::set<csc::SignalID> >::iterator sigIter;
	std::map<csc::SignalID, bool> isNewSigGrp;
	std::map<int, SignalMapType *> *sigInfoMap = m_saveSigInfo.top().sigInfoMap;
	std::map<int, SignalMapType *>::iterator infoIter;
    for ( infoIter = sigInfoMap->begin(); infoIter != sigInfoMap->end(); ++infoIter) { 
		std::map<csc::SignalID, SiteChannelMapType*> *sigMap = infoIter->second;
		std::map<csc::SignalID, SiteChannelMapType*>::iterator pos;
        for ( pos = sigMap->begin(); pos != sigMap->end(); ++pos) {
            csc::SignalID sigID = pos->first;
			csc::teInstrumentType instrType = resMapInterface->getInstrumentTypeForSignal(sigID);
            CSCRM_InstrumentTypeInfoImpl *resInstrPtr = resMapInterface->getInstrumentTypeByTypeEx(instrType);

			// clear ResChannelPairs list for this sigID before adding the restored SigInfo
			resInstrPtr->deleteSigGroup(sigID);
			// clear SigChannelPairs lists for this sigID before adding the restored SigInfo
            CSCRM_ResourceInfoImpl*     pResource;
            CSCRM_SigChannelPairsImpl*  pPairs;
            for (csc::UINT32 uiResource = 0; uiResource < resMapInterface->getResourceCount(); ++uiResource) {
                pResource = resMapInterface->getResourceInfoEx(uiResource);
                if ( instrType != pResource->getInstrumentType()) {
                    continue;
                }
                for (csc::UINT32 uiSite = 0; uiSite < nsites; ++uiSite) {
                    pPairs = resMapInterface->getSignalChannelEx(pResource->getID(), uiSite);
                    if ( pPairs ) {
                        pPairs->deleteSigInfo(sigID);
                    }
                }
            }

            SiteChannelMapType *siteChannels = pos->second;
            SiteChannelMapType::iterator siter;
			std::set<csc::ResID> resList;
            resList.clear();
            for ( siter = siteChannels->begin(); siter != siteChannels->end(); ++siter) {
                csc::UINT32 uiSite = siter->first;
				std::vector<CSCRM_ResChannelPair*> *cpairs = siter->second;
				std::vector<CSCRM_ResChannelPair*>::iterator citer;
                for ( citer = cpairs->begin(); citer != cpairs->end(); ++citer) {
                    CSCRM_ResChannelPair* pair = *citer;
                    csc::ResID resID = pair->getResource();
                    if ( resList.find(resID) == resList.end()) {
                        if ( (sigIter = updateSigList.find(resID)) == updateSigList.end()) {
							std::set<csc::SignalID> sigIds;
                            sigIds.insert(sigID);
                            updateSigList.insert(make_pair(resID, sigIds));
                        }
                        else {
							std::set<csc::SignalID> &sigIds = sigIter->second;
                            sigIds.insert(sigID);
                        }
                        resList.insert(resID);
                    }    

                    csc::Channel uiChannel = pair->getChannel();
					// add signal in instrument type.
                    resInstrPtr->addSignal(getSignalGroup(sigID), true, CSC::DMD::SIGTYPE_PSEUDO, uiSite, resID, uiChannel);
                    CSCRM_SigChannelPairsImpl*  pPairs = resMapInterface->getSignalChannelEx(resID, uiSite);
					// add channel map in site signal map.
                    pPairs->addInfo(sigID, uiChannel); 
                }
            }
        }
    }
    CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();

    CSCRM_ServicesResMapInterfaceImpl* serviceResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    // update the signal map table for the signal list.
    serviceResMap->updateTables(updateSigList, isNewSigGrp);
    pIManager->updateResource(updateSigList);
    for ( infoIter = sigInfoMap->begin(); infoIter != sigInfoMap->end(); ++infoIter) {
		std::map<csc::SignalID, SiteChannelMapType*> *sigMap = infoIter->second;
		std::map<csc::SignalID, SiteChannelMapType*>::iterator pos;

        // delete sigMap.
        for ( pos = sigMap->begin(); pos != sigMap->end(); ++pos) {
            SiteChannelMapType *siteChannels = pos->second;
            SiteChannelMapType::iterator siter;
            for ( siter = siteChannels->begin(); siter != siteChannels->end(); ++siter) {
                csc::UINT32 uiSite = siter->first;
				std::vector<CSCRM_ResChannelPair*> *cpairs = siter->second;
				std::vector<CSCRM_ResChannelPair*>::iterator citer;
                for ( citer = cpairs->begin(); citer != cpairs->end(); ++citer) {
                    CSCRM_ResChannelPair* pair = *citer;
                    if ( pair) {
                        delete pair;
                    }
                }
                if ( cpairs) delete cpairs;
            }
           if (siteChannels ) delete siteChannels;
        }
        if ( sigMap ) delete sigMap;
    }
    if ( sigInfoMap ) delete sigInfoMap;
    sigInfoMap = 0;

    m_saveSigInfo.pop();
    if ( !m_saveSigInfo.empty()) {
        m_savePgid = m_saveSigInfo.top().filter;
    }
    else m_savePgid = -2;
}
