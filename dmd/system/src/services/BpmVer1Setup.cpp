//
//*******************************************************************
//
//	BpmVer1Setup.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//
//-------------------------------------------------------------------
//

#include "BpmVer1Setup.h"
#include "testerbus/manager/TesterBusIf.h"

//---------------------------------------------------------
//
using namespace CSC::Services::Dibu;
using namespace CSC::Services;

//---------------------------------------------------------
//

BpmVer1Setup::BpmVer1Setup ( CSCRM_ResMapInterface* pRsMap,
			     CSCInstrumentType*     pDibu )
{
    m_pRsMap   = pRsMap;
    m_dibuType = static_cast<DIBUType*>( pDibu );
}

/*
 * This routine
 */
bool
BpmVer1Setup::setupForTestRuns ( unsigned int masterModule, 
				 unsigned int masterSlot )
{
    SetOfModules allModules;
    getAllModules ( allModules );

    SetOfModules modulesUsed;
    getActiveModules ( modulesUsed );

    // set all slots to Fail Group 0 
    // and turn off all fail masks.
    bool fstatus = setToDefaultFailMaskAndFailGroup ( allModules );

    fstatus = fstatus && setupActiveSlotsFailGroup ( modulesUsed );

    fstatus = fstatus && doHdwsetup ( allModules, modulesUsed, masterModule );
    
    return fstatus;
}

bool
BpmVer1Setup::setupAllForTestRuns ( unsigned int masterModule, 
				    unsigned int masterSlot )
{
    SetOfModules allModules;
    getAllModules ( allModules );

    // set all slots to Fail Group 0 
    // and turn off all fail masks.
    bool fstatus = setToDefaultFailMaskAndFailGroup ( allModules );

    fstatus = fstatus && setupAllActiveSlotsFailGroup ( allModules );

    fstatus = fstatus && doHdwsetup ( allModules, allModules, masterModule );

    return fstatus;
}

/*
 * This routine
 */
bool
BpmVer1Setup::doHdwsetup (SetOfModules&  allModules,
			  SetOfModules&  modulesUsed,
			  unsigned int masterModule )
{


    bool setToDefault = true;
    bool fstatus = /*fstatus &&*/ setupInterModuleTriggerMask ( allModules, setToDefault );

    setToDefault = false;
    fstatus = fstatus && setupInterModuleTriggerMask ( allModules, setToDefault );

    connectDibuTriggerLinesInNoneMasterModule (  allModules, masterModule );

    return fstatus;
}

/*
 * This routine
 */
bool
BpmVer1Setup::testingIsDone ( )
{    
    bool fstatus = true;
    int rsCount = 0;
    int i       = 0;

    // this is BPM default fail group setup
    const int failGrp[10] = { 1, 1, 1, 2,
			      3, 4, 5, 6,
			      7, 8 };

    rsCount = m_pRsMap->getResourceCount();  

    for( i = 0; i < rsCount; ++i ) {
    
	CSCRM_ResourceInfo *pRsInfo= m_pRsMap->getResourceInfo( i ); 

	if (!pRsInfo) {
	    break;
	}

	if( pRsInfo->getInstrumentType()== csc::keInstrumentType_DPin96 ) {
	    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	    int slotD96(pRsInfo->getSlot());
	    int module;
	    int slotD96inModule(translator.systemSlot2physicalCageSlot(slotD96, module));
	    if (m_dibuType->isBpmAccessable(module)) {
		fstatus = fstatus && 
		    m_dibuType->setBpmInstrumentFailGroup(module, slotD96inModule, failGrp[slotD96inModule]);
	  
		fstatus = fstatus &&
		    m_dibuType->setBpmInstrumentFailMask(module, slotD96inModule, true);
	    }
	}
    }

    SetOfModules allModules;
    getAllModules ( allModules );

    bool setToDefault = true;
    fstatus = fstatus && setupInterModuleTriggerMask ( allModules, setToDefault );

    return fstatus;
}

/*
 * This routine
 */
bool 
BpmVer1Setup::setupActiveSlotsFailGroup ( const SetOfModules& modulesUsed )
{
  bool fOK= true;

  // If we have only one module (bucket) being used put the active
  // DPIN96 boards in Fail Group 1 otherwise put them in 
  // failgroup 0xf
  const int failGrpNum = modulesUsed.size ( ) == 1 ? 1 : 0xF;

  int rsCount = m_pRsMap->getResourceCount();
  for( int idx(0); idx < rsCount; ++idx) {
    CSCRM_ResourceInfo *pRsInfo= m_pRsMap->getResourceInfo(idx);
    if (!pRsInfo) continue;

    if (pRsInfo->getInstrumentType()== csc::keInstrumentType_DPin96) {
	    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	    int slotD96(pRsInfo->getSlot());
	    int module;
	    int slotD96inModule(translator.systemSlot2physicalCageSlot(slotD96, module));
	    fOK = fOK && m_dibuType->setBpmInstrumentFailGroup(module, slotD96inModule, failGrpNum);
	    fOK = fOK && m_dibuType->setBpmInstrumentFailMask(module, slotD96inModule, true);
    }
  }
  return fOK;
}

 bool 
BpmVer1Setup::setupAllActiveSlotsFailGroup ( const SetOfModules& modulesUsed )
{
  bool fOK= true;

  // If we have only one module (bucket) being used put the active
  // DPIN96 boards in Fail Group 1 otherwise put them in 
  // failgroup 0xf
  const int failGrpNum = modulesUsed.size ( ) == 1 ? 1 : 0xF;

  CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
  CSCTHConfigMap::SlotConfigTable slotConfigMaps;
  pMsgDrvIf->getTestHeadConfig(slotConfigMaps);

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  for (CSCTHConfigMap::SlotConfigTable::iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
    if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
	    int slotD96(itr->second.get_m_slot());
	    int module;
	    int slotD96inModule(translator.systemSlot2physicalCageSlot(slotD96, module));
	    fOK = fOK && m_dibuType->setBpmInstrumentFailGroup(module, slotD96inModule, failGrpNum);
 	    fOK = fOK && m_dibuType->setBpmInstrumentFailMask(module, slotD96inModule, true);
    }
  }
  return fOK;
}

/*
 * This routine
 */
bool
BpmVer1Setup::setToDefaultFailMaskAndFailGroup ( const SetOfModules& allModules )
{
    bool fOK= true;

    const unsigned int MAX_SLOT   = 10;

    vector<unsigned int> vSlot;
    for ( unsigned int slot = 0 ; slot < MAX_SLOT ; ++slot ) vSlot.push_back ( slot );

    SetOfModules::iterator moduleItor = allModules.begin ( );
    for( ; moduleItor != allModules.end ( ); ++moduleItor ) {

	const int defaultFailGrp = 0;

	fOK = fOK &&
	    m_dibuType->setBpmInstrumentFailGroup( *moduleItor, vSlot, defaultFailGrp );
	
	fOK = fOK &&
	    m_dibuType->setBpmInstrumentFailMask( *moduleItor, vSlot, false );	  
    } 

    return fOK;
}

bool 
BpmVer1Setup::isInterModuleTriggerAllowed ( const SetOfModules& modulesUsed,
					    bool                setToDefault )
{
  if ( setToDefault ||  modulesUsed.size ( ) == 1 ) {
    return false;
  }

  // if we have more than one module and if there is a dibu in each 
  // bucket ( module ) allow inter module trigger.

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  SetOfModules::const_iterator itor = modulesUsed.begin();
  for ( ; itor != modulesUsed.end(); ++itor) {
    int slotDibu(translator.physicalCageSlot2systemSlot(*itor, 9));
    if (!m_dibuType->getDibuCardImpBySlot(slotDibu)) return false;
  }
  return true;
}

/*
 * This routine
 */
bool 
BpmVer1Setup::setupInterModuleTriggerMask ( const SetOfModules& modules,
					    bool                setToDefault )
{
    bool fOk = true;

    bool allowInterModuleTrigger = isInterModuleTriggerAllowed ( modules, setToDefault );

    SetOfModules::const_iterator itor  = modules.begin ( ); 

    for ( ; itor != modules.end ( ); ++ itor ) {
	int moduleNumber = *itor;
	fOk = fOk && 
	    m_dibuType->setInterModuleTriggerMask( moduleNumber, allowInterModuleTrigger );
    }

    return fOk;
}

/*
 * This routine
 */
void
BpmVer1Setup::connectDibuTriggerLinesInNoneMasterModule ( SetOfModules& allModules,
							  unsigned int masterModule )
{
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  SetOfModules::iterator moduleItor = allModules.begin();
  for( ; moduleItor != allModules.end(); ++moduleItor) {
    if (*moduleItor == masterModule) continue;
    int slotDibu(translator.physicalCageSlot2systemSlot(*moduleItor, 9));
    if (!m_dibuType->isDibuPresent(slotDibu)) continue;
    DIBUCardImp *dibuCardImp = m_dibuType->getDibuCardImpBySlot(slotDibu);
    dibuCardImp->turnTristateContrlOff();
  }
}


/*
 * This routine
 */
void
BpmVer1Setup::getActiveModules ( SetOfModules& modulesUsed )
{
  modulesUsed.clear();
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  unsigned int numOfSites = m_pRsMap->getSiteCount();
  for (csc::UINT32 site = 0; site < numOfSites; ++site) {
    vector<csc::ResID> listResources;
    m_pRsMap->getResourcesBySite(site, listResources);
    vector<csc::ResID>::iterator resItor = listResources.begin();
    for ( ; resItor != listResources.end(); ++resItor) {
	    CSCRM_ResourceInfo *pRsInfo = m_pRsMap->getResourceInfoByID( *resItor );
	    if (!pRsInfo) continue;
      int slot(pRsInfo->getSlot());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      modulesUsed.insert(module);
    }
  }
}
