//
//*******************************************************************
//
//	BpmSetupInterface.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//
//-------------------------------------------------------------------
//

#include "BpmVer1Setup.h"
#include "BpmVer2OneBucketSetup.h"
#include "BpmVer2NoThmbSetup.h"
#include "testerbus/manager/TesterBusIf.h"

//---------------------------------------------------------
//
using namespace CSC::Services;
using namespace CSC::Services::Dibu;

//---------------------------------------------------------
//
static BpmSetupInterface* g_bpmSetupInterface = 0;

//---------------------------------------------------------
//
/*
 * This routine gets the only bpm setup interface.
 *      if it does not exist it will create one depending 
 *     on what kind of bpm we have
 */
BpmSetupInterface* 
BpmSetupInterface::getInstance ( CSCRM_ResMapInterface* pRsMap,
				 CSCInstrumentType*     pDibu,
				 unsigned bpmflag )
{
  if ( 0 == g_bpmSetupInterface ) {
    createBpmInterface ( pRsMap, pDibu );
  } else if ( g_bpmSetupInterface->sameResMapAndDibu ( pRsMap, pDibu ) == false ) {
    delete g_bpmSetupInterface;
    createBpmInterface ( pRsMap, pDibu );
  }

    return g_bpmSetupInterface;
}

/*
 * This routine
 */
void
BpmSetupInterface::createBpmInterface ( CSCRM_ResMapInterface* pRsMap,
					CSCInstrumentType*     pDibu )
{
    DIBUType* dibuType       = static_cast<DIBUType*>(pDibu);
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    // get first module
    int module;
    translator.systemSlot2physicalCageSlot(CSCTHConfigMap::getInstance()->getConfigTable().begin()->first, module);
    DIBUCardImp* dibuCardImp = dibuType->getDibuCardImpBySlot(translator.physicalCageSlot2systemSlot(module, 9));

    eBpmType ebpmType = dibuCardImp->getBpmType ( );

    switch ( ebpmType ) {
    case ebpmVer1: 
	g_bpmSetupInterface = new CSC::Services::BpmVer1Setup ( pRsMap, pDibu ); 
	break;
    case ebpmVer2: 
	if ( numberOfModules ( ) == 1 ) {
	    g_bpmSetupInterface = new CSC::Services::BpmVer2OneBucketSetup ( pRsMap, pDibu ); 
	} else {
	    g_bpmSetupInterface = new CSC::Services::BpmVer2NoThmbSetup ( pRsMap, pDibu ); 
	}
	break;
    default: ;
    }
    
}

size_t
BpmSetupInterface::numberOfModules (  )
{
    SetOfModules allModules;
    getAllModules ( allModules );
    return allModules.size ( );
}

/*
 * This routine get all the modules in the test head system
 */
void
BpmSetupInterface::getAllModules ( SetOfModules& allModules )
{
    allModules.clear ( );

    CSCMessageDriverInterface *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
    CSCTHConfigMap::SlotConfigTable slotConfigMaps;
    pMsgDrvIF->getTestHeadConfig(slotConfigMaps);

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    for (CSCTHConfigMap::SlotConfigTable::iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
	    int module;
	    translator.systemSlot2physicalCageSlot(itr->second.get_m_slot(), module);
	    allModules.insert(module);
    }
}

/*
 * This routine gets 
 */
void
BpmSetupInterface::getActiveSlots ( MapOfModuleSlots&      mapOfModuleSlots,
				    CSCRM_ResMapInterface* pRsMap,
				    DIBUType*              dibuType )
{
  int rsCount = pRsMap->getResourceCount();
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  for (int idx(0); idx < rsCount; ++idx) {
    CSCRM_ResourceInfo *pRsInfo= pRsMap->getResourceInfo(idx); 
    if (!pRsInfo) continue;

    if (pRsInfo->getInstrumentType()== csc::keInstrumentType_DPin96) {
      int slotD96(pRsInfo->getSlot());
      int module;
      int slotD96PerModule(translator.systemSlot2physicalCageSlot(slotD96, module));

      MapOfModuleSlots::iterator itor = mapOfModuleSlots.find(module);
      if (itor == mapOfModuleSlots.end()) {
        mapOfModuleSlots[module] = SetOfSlots();
        itor = mapOfModuleSlots.find(module);

        // add the dibu if it is present in the module
        int slotDibuPerModule(9);
        int slotDibu(translator.physicalCageSlot2systemSlot(module, slotDibuPerModule));
        if (dibuType->isDibuPresent(slotDibu)) {
          SetOfSlots &slotSet = itor->second;
          slotSet.insert(slotDibuPerModule);
        }
      }
      SetOfSlots &slotSet = itor->second;
	    slotSet.insert(slotD96PerModule);
    }
  }
}
