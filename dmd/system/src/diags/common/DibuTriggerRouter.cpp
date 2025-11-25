/**********************************************************************
 *  File:       DibuTriggerRouter.cpp
 *  Purpose:    interface to the backplane mezanine
 *
 **********************************************************************/

#include "CInstrumentManager.h"

#include <vector>
#include <map>

#include "DibuTriggerRouter.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
//
using namespace std;
using namespace CSC::Services;
using namespace CSC::Services::Dibu;
using namespace LTXC;

//-----------------------------------------------------------------------------
//
const int SFailEventNumber        = 7;
const int PFailEventNumber        = 8;

static const int starBpSFailEventNumber = 8;
static const int starBpPFailEventNumber = 9;

const int SFailLogicalEventNumber = 0;
const int PFailLogicalEventNumber = 1;

/*-----------------------------------------------------------------------------
 *
 *
 */
BPMI2cInterfaceImp* DibuTriggerRouter::s_bpmI2cInterface = 0;

BPMSpiInterfaceImp* DibuTriggerRouter::s_bpmSpiInterface = 0;
DIBUCardImp*        DibuTriggerRouter::s_dibuCardImp = 0;

/*-----------------------------------------------------------------------------
 *
 *
 */
bool
DibuTriggerRouter::isStarBPM ( )
{
    return CSCTHConfigMap::getInstance()->isStarBPM ( );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
BPMI2cInterfaceImp*
DibuTriggerRouter::getBpmI2cInterface ( )
{
    if ( ( 0 == s_bpmI2cInterface ) && DIBUCardImp::bpTriggerLinesAreStar ( ) ) {

	getBpmSpiInterface ( );

    } else {
      int slot(-1);
      CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(CSCTHConfigMap::getInstance()->getConfigTable());
      for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd && slot < 0; ++itr) {
        if (csc::keInstrumentType_DIBU == itr->second.get_m_instrumentType())
          slot = itr->first; // found first dibu
      }
      if (slot < 0) return 0;

      Core::InstrumentInfo const *instInfo(CSCMessageDriverInterface::getInstance()->getInstInfoObj(slot));
      if (!instInfo) return 0;

      s_dibuCardImp = new DIBUCardImp(instInfo, slot, "");
      s_bpmI2cInterface = static_cast<BPMI2cInterfaceImp *>(s_dibuCardImp->getBpmInterface());
    }

    return s_bpmI2cInterface;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
BPMSpiInterfaceImp*
DibuTriggerRouter::getBpmSpiInterface ( )
{
    if ( ( 0 == s_bpmSpiInterface ) && DIBUCardImp::bpTriggerLinesAreStar ( ) == false ) {

	getBpmI2cInterface ( );

    } else {
      int slot(-1);
      CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(CSCTHConfigMap::getInstance()->getConfigTable());
      for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd && slot < 0; ++itr) {
        if (csc::keInstrumentType_DIBU == itr->second.get_m_instrumentType())
          slot = itr->first; // found first dibu
      }
      if (slot < 0) return 0;

      Core::InstrumentInfo const *instInfo(CSCMessageDriverInterface::getInstance()->getInstInfoObj(slot));
      if (!instInfo) return 0;

      s_dibuCardImp = new DIBUCardImp(instInfo, slot, "");
      s_bpmSpiInterface = static_cast<BPMSpiInterfaceImp *>(s_dibuCardImp->getBpmInterface());
    }

    return s_bpmSpiInterface;
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::setOneInstTriggerSyncMode(unsigned int destSlot)
{
    if ( BPMSpiInterfaceImp* bpm = getBpmSpiInterface ( ) ) {

	EventsSyncModeMap eventSyncStateModeMap;

	for (  unsigned int event = 0 ; event < 10; ++event ) {
	    eventSyncStateModeMap [ event ] = true;
	}

	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	int destModule;
	int destSlotByModule(translator.systemSlot2physicalCageSlot(destSlot, destModule));
	bpm->setOneInstrumentsEventsSynchronusMode(destModule, destSlotByModule, eventSyncStateModeMap);
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
DibuTriggerRouter::routeOneInstTrigger(unsigned int sourceSlot, unsigned int destSlot, unsigned int delayCount)
{

    if ( BPMSpiInterfaceImp* bpm = getBpmSpiInterface ( ) ) {

	unsigned int numberOfEvents = 10;

	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	int destModule;
	int destSlotByModule(translator.systemSlot2physicalCageSlot(destSlot, destModule));
	OneInstEventRouting oneInstEventRouting(destModule, destSlotByModule);

	for ( unsigned int event = 0; event < numberOfEvents; ++event ) {

	    oneInstEventRouting.addEvent ( event, sourceSlot, event );

	    if ( delayCount != 0xFFFF ) {
        //TODO destSlotByModule here?
		bpm->setEventsOutDelay(destModule, destSlotByModule * 10 + event, delayCount);
	    }
	}

	bpm->routeOneInstrumentsEvents(destModule, destSlotByModule, oneInstEventRouting);

	setOneInstTriggerSyncMode(destSlot);
    }

}


/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::routeThmbOneInstTrigger(unsigned int sourceSlot, unsigned int destSlot, unsigned int slotDelay)
{
    if ( BPMSpiInterfaceImp* bpm = getBpmSpiInterface ( ) ) {
	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	int sourceModule, destModule;
	translator.systemSlot2physicalCageSlot(sourceSlot, sourceModule);
	int destSlotByModule(translator.systemSlot2physicalCageSlot(destSlot, destModule));

	// setup the trigger source to send the triggers to the thmb
	OneInstEventRouting tgriSrcInstEventRouting ( sourceModule, c_thmbInstrumentNumber );
	for ( unsigned int targetEvent = 0 ; targetEvent < 10; ++ targetEvent ){

	    int srcEvent = targetEvent;

	    tgriSrcInstEventRouting.addEvent ( targetEvent, sourceSlot, srcEvent );

	    bpm->setEventsOutDelay ( sourceModule, c_thmbInstrumentNumber * 10 + targetEvent,
				     slotDelay );
	}

	bpm->routeOneInstrumentsEvents ( sourceModule, c_thmbInstrumentNumber, tgriSrcInstEventRouting );

	// setup the thmb to pass the triggers from the source instrumnet
	// to the backplane the target instrument is on
	OneInstEventRouting thmbInstEventRouting ( CSC::Services::Dibu::c_BpmThmbModuleNumber,
						   destModule );

	for ( unsigned int targetEvent = 0 ; targetEvent < 10; ++targetEvent ){
	    int srcEvent = targetEvent;
	    thmbInstEventRouting.addEvent ( targetEvent, sourceModule, srcEvent );
	}

	bpm->routeOneInstrumentsEvents ( CSC::Services::Dibu::c_BpmThmbModuleNumber,
					 destModule, thmbInstEventRouting );

	// setup the traget instrument to receive triggers from the thmb
	OneInstEventRouting targetInstEventRouting(destModule, destSlotByModule);

	for ( unsigned int targetEvent = 0 ; targetEvent < 10; ++ targetEvent ){
	    int srcEvent = targetEvent;
	    targetInstEventRouting.addEvent ( targetEvent, c_thmbInstrumentNumber, srcEvent );

	}

	bpm->routeOneInstrumentsEvents(destModule, destSlotByModule, targetInstEventRouting);
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::routeOneInstTrigger(unsigned int sourceSlot,
					  unsigned int destSlot,
					  bool         useThmb,
					  unsigned int slotDelay )
{
		Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int sourceModule, destModule;
    int sourceSlotByModule(translator.systemSlot2physicalCageSlot(sourceSlot, sourceModule));
    int destSlotByModule(translator.systemSlot2physicalCageSlot(destSlot, destModule));
    if ( useThmb || (sourceModule != destModule) ) {

	routeThmbOneInstTrigger(sourceSlot, destSlot, slotDelay);
    } else {
	routeOneInstTrigger(sourceSlot, destSlot);
    }

}


/*-----------------------------------------------------------------------------
 *
 *
 */
bool DibuTriggerRouter::areInstrumentsInMultipleBuckets(SlotList const &slots)
{
  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int firstModule(-1);
  for (SlotList::const_iterator str(slots.begin()), sEnd(slots.end()); str != sEnd; ++str) {
    int module;
    translator.systemSlot2physicalCageSlot(*str, module);
    if (firstModule < 0)
      firstModule = module;
    else if (module != firstModule)
      return true;
  }
  return false;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::routeTriggers(unsigned int sourceSlot, SlotList const &destSlots)
{
    if ( isStarBPM ( ) == false ) {

	CSCInstrumentManager::getIMInstance( )->setupBPM( );

    } else {

	bool usethmb = areInstrumentsInMultipleBuckets(destSlots);

	for (SlotList::const_iterator str(destSlots.begin()), sEnd(destSlots.end()); str != sEnd; ++str) {
    routeOneInstTrigger(sourceSlot, *str, usethmb);
	}
    }

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::setOneInstPfailSyncMode(unsigned int destSlot)
{
    if ( BPMSpiInterfaceImp* bpm = getBpmSpiInterface ( ) ) {

	EventsSyncModeMap eventSyncStateModeMap;

	unsigned int pFail = isStarBPM ( ) ? starBpPFailEventNumber : PFailEventNumber;
	eventSyncStateModeMap [ pFail ] = false;

	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	int destModule;
	int destSlotByModule(translator.systemSlot2physicalCageSlot(destSlot, destModule));
	bpm->setOneInstrumentsEventsSynchronusMode(destModule, destSlotByModule, eventSyncStateModeMap);
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::setPfailSyncMode(SlotList const &destSlots)
{
	for (SlotList::const_iterator str(destSlots.begin()), sEnd(destSlots.end()); str != sEnd; ++str) {
	setOneInstPfailSyncMode(*str);
    }
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::routePfailAndSfail(unsigned int sourceModule, SlotList const &destSlots)

{
    bool startBp = isStarBPM( );

    if ( BPMSpiInterfaceImp* bpm = getBpmSpiInterface ( ) ) {
	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());

	for (SlotList::const_iterator str(destSlots.begin()), sEnd(destSlots.end()); str != sEnd; ++str) {
	    int destModule;
	    int destSlotByModule(translator.systemSlot2physicalCageSlot(*str, destModule));

	    unsigned int sFail = startBp ? starBpSFailEventNumber : SFailEventNumber;
	    bpm->routeOneEvent ( sourceModule,
				 c_LogicalEventSrcInstrument, SFailLogicalEventNumber,
				 destSlotByModule, sFail,
				 true, true );

	    unsigned int pFail = startBp ? starBpPFailEventNumber : PFailEventNumber;
	    bpm->routeOneEvent ( sourceModule,
				 c_LogicalEventSrcInstrument, PFailLogicalEventNumber,
				 destSlotByModule, pFail,
				 false, false );
	}
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
DibuTriggerRouter::setupLogicalEvent ( unsigned int                  module,
				       unsigned int                  logicalEventNumber,
				       const vector<SlotEventPair>&  orSourceEvents )
{
    if ( BPMSpiInterfaceImp* bpm = getBpmSpiInterface ( ) ) {

	vector<SlotEventPair>::const_iterator itor = orSourceEvents.begin ( );

	for ( ; itor != orSourceEvents.end ( ); ++itor ) {
	    bpm->addOrEventsFromAnInstToAlgicalEvent ( module,
						       logicalEventNumber,
						       itor->first,
						       EventList(1,itor->second)  );
	}
    }

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::setUpPfailAndSfailEvents(unsigned int sourceSlot, SlotList const &destSlots)
{
		Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    vector<SlotEventPair> sfailSlotEventPair;
    vector<SlotEventPair> pfailSlotEventPair;

    bool startBp = isStarBPM ( );

	for (SlotList::const_iterator str(destSlots.begin()), sEnd(destSlots.end()); str != sEnd; ++str) {
	    int destModule;
	    int destSlotByModule(translator.systemSlot2physicalCageSlot(*str, destModule));

	unsigned int sFail = startBp ? starBpSFailEventNumber : SFailEventNumber;
	sfailSlotEventPair.push_back(SlotEventPair(destSlotByModule, sFail));

	unsigned int pFail = startBp ? starBpPFailEventNumber : PFailEventNumber;
	pfailSlotEventPair.push_back(SlotEventPair(destSlotByModule, pFail));
    }

    int sourceModule;
    translator.systemSlot2physicalCageSlot(sourceSlot, sourceModule);
    setupLogicalEvent ( sourceModule, SFailLogicalEventNumber, sfailSlotEventPair );
    setupLogicalEvent ( sourceModule, PFailLogicalEventNumber, pfailSlotEventPair );

    routePfailAndSfail(sourceModule, destSlots);

    setPfailSyncMode(destSlots);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void DibuTriggerRouter::configureEventLinesForPatternBurst(unsigned int sourceSlot, SlotList const &destSlots)
{
    DibuTriggerRouter::routeTriggers(sourceSlot, destSlots);
    DibuTriggerRouter::setUpPfailAndSfailEvents(sourceSlot, destSlots);
}
