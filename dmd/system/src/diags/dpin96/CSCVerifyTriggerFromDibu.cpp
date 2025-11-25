//
//*******************************************************************
//
//	CSCVmcVecInsertDelete.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#include <sstream>




#include "CSCVerifyTriggerFromDibu.h"

#include "DibuTriggerRouter.h"
#include "testerbus/manager/TesterBusIf.h"

//_____________________________________________________________________________
//
using namespace CSC::Diag::Dpin96;
using CSC::Services::Dibu::DIBUCardImp;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

//_____________________________________________________________________________
//

BackPlaneTriggerManager::BackPlaneTriggerManager ( DIBUCardImp* dibuCardImp,
						   unsigned int dpinSlot )
    : m_dibuCardImp ( dibuCardImp ) ,
      m_dpinSlot ( dpinSlot )
{
}


ThmbBackPlaneTriggerManager::ThmbBackPlaneTriggerManager  ( DIBUCardImp* dibuCardImp,
							    unsigned int dpinSlot )
    : BackPlaneTriggerManager(dibuCardImp, dpinSlot)
{
    assert ( m_dibuCardImp->getBpmType ( ) == CSC::Services::ebpmVer2 );
}

ThmbBackPlaneTriggerManager::~ThmbBackPlaneTriggerManager ( )
{
}

void 
ThmbBackPlaneTriggerManager::setUpBackPlaneConnectionCommon(unsigned int trigSrcSlot, unsigned int trigTargetSlot)
{
    using namespace CSC::Services;

    DibuTriggerRouter::routeOneInstTrigger(trigSrcSlot, trigTargetSlot, true);
}

void 
ThmbBackPlaneTriggerManager::setUpBackPlaneConnectionToTriggerFromDibu ( )
{
    setUpBackPlaneConnectionCommon(m_dibuCardImp->getSlot(), m_dpinSlot);
}

void 
ThmbBackPlaneTriggerManager::setUpBackPlaneConnectionToTriggerFromDpin ( )
{
    setUpBackPlaneConnectionCommon(m_dpinSlot, m_dibuCardImp->getSlot());
}

/*-----------------------------------------------------------------------------
 *
 *
 */
NoThmbBackPlaneTriggerManager::NoThmbBackPlaneTriggerManager  ( DIBUCardImp* dibuCardImp,
								unsigned int dpinSlot )
    : BackPlaneTriggerManager(dibuCardImp, dpinSlot)
{
    assert ( m_dibuCardImp->getBpmType ( ) == CSC::Services::ebpmVer2 );
}

NoThmbBackPlaneTriggerManager::~NoThmbBackPlaneTriggerManager ( )
{

}


void 
NoThmbBackPlaneTriggerManager::setUpBackPlaneConnectionToTriggerFromDibu ( )
{
    using namespace CSC::Services;
    BPMInterface* pbmInterface = m_dibuCardImp->getBpmInterface ( );

    std::vector<unsigned int> slotsUsed;
    slotsUsed.push_back ( m_dpinSlot );
    slotsUsed.push_back ( m_dibuCardImp->getSlot ( ) );

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(m_dpinSlot, module);
    BPMSpiInterfaceImp* bpm = static_cast<BPMSpiInterfaceImp*>(pbmInterface);
    bpm->makeCompatableToOldBackPlane(module, slotsUsed, 8);
}

void 
NoThmbBackPlaneTriggerManager::setUpBackPlaneConnectionToTriggerFromDpin ( )
{
    setUpBackPlaneConnectionToTriggerFromDibu ( );
}

int 
NoThmbBackPlaneTriggerManager::numberOfTriggers ( )
{
    // TODO is this correct, comparing module and slot?
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(m_dibuCardImp->getSlot(), module);
    return (module == m_dpinSlot) ? 8 : 4;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
BussBackPlaneTriggerManager::BussBackPlaneTriggerManager  ( DIBUCardImp* dibuCardImp,
							    DIBUCardImp* other_module_dibuCardImp,
							    unsigned int dpinSlot )
    : BackPlaneTriggerManager(dibuCardImp, dpinSlot),
      m_other_module_dibuCardImp ( other_module_dibuCardImp )
{
    assert ( m_dibuCardImp->getBpmType ( ) == CSC::Services::ebpmVer1 );
}

BussBackPlaneTriggerManager::~BussBackPlaneTriggerManager ( )
{
    delete m_other_module_dibuCardImp;
}


void 
BussBackPlaneTriggerManager::setUpBackPlaneConnectionToTriggerFromDibu ( )
{
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int moduleDpin, moduleDibu;
    translator.systemSlot2physicalCageSlot(m_dpinSlot, moduleDpin);
    translator.systemSlot2physicalCageSlot(m_dibuCardImp->getSlot(), moduleDibu);
    if (moduleDibu == moduleDpin) {

	m_dibuCardImp->setInterModuleTriggerMask ( 0, 0 );

    } else {

	m_dibuCardImp->setInterModuleTriggerMask ( 0, 1 );
	m_other_module_dibuCardImp->setInterModuleTriggerMask ( 1, 1 );

	if ( 0 != m_other_module_dibuCardImp ) {
	    m_other_module_dibuCardImp->turnTristateContrlOff ( );
	}
    }
}

void 
BussBackPlaneTriggerManager::setUpBackPlaneConnectionToTriggerFromDpin ( )
{

}

int 
BussBackPlaneTriggerManager::numberOfTriggers ( )
{
    // TODO is this correct, comparing module and slot?
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(m_dibuCardImp->getSlot(), module);
    return (module == m_dpinSlot) ? 8 : 4;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
TriggerTestCtrl::TriggerTestCtrl ( CSCDPIN96CardImp*                 dpin96CardImp,
				   CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
				   DiagDisplayUtil*                  diagDisplayUtil,
				   int&                              hdrDisplayedFlag,
				   unsigned int                      testRegAdrs)
    : m_dpin96CardImp ( dpin96CardImp ),
      m_dibuCardImp ( dibuCardImp ),
      m_diagDisplayUtil ( diagDisplayUtil ),
      m_hdrDisplayedFlag ( hdrDisplayedFlag ),
      m_testRegAdrs ( testRegAdrs )
{	
}

TriggerTestCtrl::~TriggerTestCtrl ( )
{
}

unsigned int 
TriggerTestCtrl::cmdStackBaseAdrs ( unsigned int triggerNumber )
{
    // Note each trigger has 20 locations to store addresses and 
    // and the increment for an address is 4
    return 0x0800 + (triggerNumber * 0x20 * 4);
}

unsigned int 
TriggerTestCtrl::cmdAdrsOffset ( unsigned int cmdNumber )
{
    return cmdNumber * 4;
}

DibuTriggerSourceCtrl::DibuTriggerSourceCtrl ( CSCDPIN96CardImp*                 dpin96CardImp,
					       CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
					       DiagDisplayUtil*                  diagDisplayUtil,
					       int&                              hdrDisplayedFlag,
					       unsigned int                      testRegAdrs,
						   CTaskBase * dcInterface
							   )
    : TriggerTestCtrl ( dpin96CardImp, dibuCardImp, diagDisplayUtil, hdrDisplayedFlag, testRegAdrs )
{	
	m_dcInterface = dcInterface;
}

void
DibuTriggerSourceCtrl::connectTriggerSource ( unsigned int triggerNumber )
{
    m_dibuCardImp->connectDibuTrigger ( triggerNumber );
}

void
DibuTriggerSourceCtrl::sendTrigger ( unsigned int triggerNumber )
{
    m_dibuCardImp->sendDibuTrigger ( triggerNumber );
}

void
DibuTriggerSourceCtrl::disConnectTriggerSource ( )
{
    m_dibuCardImp->disConnectDibuTrigger ( );
}


void
DibuTriggerSourceCtrl::clearTestRegister ( )
{
    csc::UINT32 data;

    m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_IC_0, m_testRegAdrs, 0x0);
    m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_IC_0, m_testRegAdrs, data);

    assert ( 0 == data );
}

void
DibuTriggerSourceCtrl::armTarget ( unsigned int triggerNumber )
{
    m_dpin96CardImp->armTrigger ( triggerNumber );
}

bool
DibuTriggerSourceCtrl::checkTestRegister ( unsigned int triggerNumber,
                                           unsigned int expectedData,
                                           unsigned int     &testID,
                                           const char       *comment)
{
    csc::UINT32 readData;

    m_dpin96CardImp->readPageDPIN96Reg( dpin96::Page_IC_0, m_testRegAdrs, readData);

    std::stringstream strStream;
    strStream << comment <<", Trigger " << triggerNumber;

	char addr[60] = "";
	sprintf(addr," 0x%x",m_testRegAdrs);

    m_dcInterface->m_dlog->DLog( testID, strStream.str().c_str(), readData, expectedData, expectedData,
                                 U_HEX32, addr, DiagSupportLib::GetSlotNumber(), TR_NO_INT);

    testID += 10;

    m_diagDisplayUtil->reportMeasurementResultToSpeCtrler ( expectedData == readData );


    return expectedData == readData;
}

bool
DibuTriggerSourceCtrl::didTargetTrigger ( unsigned int triggerNumber,
                                          unsigned int expectedData,
                                          unsigned int     &testID,
                                          const char       *comment){

    return checkTestRegister ( triggerNumber, expectedData, testID, comment);
}

void
DibuTriggerSourceCtrl::setCommandStack ( unsigned int triggerNumber,
					 unsigned int cmdNumber,
					 unsigned int testData )
{
    // when the bi trigger sends the address it shifts
    // it by 2 to the left. so we need to shift it down by 2.
    unsigned int regAddress = m_testRegAdrs >> 2;
    
    // setting D30 to '1' enables this instruction to be executed
    regAddress |= 0x48000000;

    // Write into the BI_TRG_ADD the calculated regAddress.

    // the calculated regAddress is the address of the register 
    // we want to written into when the trigger happens

    unsigned int biTrgADD_addr = cmdStackBaseAdrs ( triggerNumber );
    biTrgADD_addr             += cmdAdrsOffset ( cmdNumber );

    m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_IC_0, biTrgADD_addr, regAddress);


    // Note each trigger has 20 locations to store data and 
    // and the increment for an address is 4
    const csc::UINT32 reg_BI_TRG_DAT_addr = 0x0400 + (triggerNumber * 4 * 0x20) ;
    m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_IC_0, reg_BI_TRG_DAT_addr, testData);
}

void
DibuTriggerSourceCtrl::clearCmdStack ( unsigned int triggerNumber,
				       unsigned int cmdNumber )
{
    unsigned int  addrs =  cmdStackBaseAdrs ( triggerNumber );

    addrs += cmdAdrsOffset ( cmdNumber );

    m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_IC_0, addrs, 0);

}

Dpin96TriggerSourceCtrl::Dpin96TriggerSourceCtrl ( CSCDPIN96CardImp*                 dpin96CardImp,
						   CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
						   DiagDisplayUtil*                  diagDisplayUtil,
						   int&                              hdrDisplayedFlag,
						   unsigned int                      testRegAdrs,
						   CTaskBase * dcInterface)
    : TriggerTestCtrl ( dpin96CardImp, dibuCardImp, diagDisplayUtil, hdrDisplayedFlag, testRegAdrs )
{
	m_dcInterface = dcInterface;
}

void
Dpin96TriggerSourceCtrl::connectTriggerSource ( unsigned int triggerNumber )
{
    m_dpin96CardImp->connectTrigger ( triggerNumber );
}

void
Dpin96TriggerSourceCtrl::sendTrigger ( unsigned int triggerNumber )
{
    m_dpin96CardImp->fireTrigger ( triggerNumber );
}

void
Dpin96TriggerSourceCtrl::disConnectTriggerSource ( )
{
    m_dpin96CardImp->disconnectTrigger (  );
}


void
Dpin96TriggerSourceCtrl::armTarget ( unsigned int triggerNumber )
{
    m_dibuCardImp->armDibu ( triggerNumber, CSC::Services::Dibu::DibuArmOnAnyTrigger );
}

void
Dpin96TriggerSourceCtrl::clearTestRegister ( )
{
    csc::UINT32 data;

    m_dibuCardImp->writeReg( m_testRegAdrs, 0x0);
    m_dibuCardImp->readReg( m_testRegAdrs, data);

    assert ( 0 == data );
}

bool
Dpin96TriggerSourceCtrl::checkTestRegister ( unsigned int triggerNumber,
                                             unsigned int expectedData,
                                             unsigned int     &testID,
                                             const char       *comment)
{
    csc::UINT32 readData;

    m_dibuCardImp->readReg( m_testRegAdrs, readData );

    std::stringstream strStream;
    strStream << comment << ", Trigger " << triggerNumber;

	char addr[60] = "";
	sprintf(addr,"0x%x",m_testRegAdrs);

    m_dcInterface->m_dlog->DLog( testID, strStream.str().c_str(), readData, expectedData, expectedData,
                                 U_HEX32, addr, DiagSupportLib::GetSlotNumber(), TR_NO_INT);
   testID += 10;

    m_diagDisplayUtil->reportMeasurementResultToSpeCtrler ( expectedData == readData );

    return expectedData == readData;
}

bool
Dpin96TriggerSourceCtrl::didTargetTrigger ( unsigned int triggerNumber,
                                            unsigned int expectedData ,
                                            unsigned int     &testID,
                                            const char       *comment)
{
    return checkTestRegister ( triggerNumber, expectedData, testID, comment);
}

void
Dpin96TriggerSourceCtrl::setCommandStack ( unsigned int triggerNumber,
					   unsigned int cmdNumber,
					   unsigned int testData )
{
    // when the bi trigger sends the address it shifts
    // it by 2 to the left. so we need to shift it down by 2.
    unsigned int regAddress = m_testRegAdrs >> 2;
    
    // setting D30 to '1' enables this instruction to be executed
    regAddress |= 0x40000000;

    // Write into the BI_TRG_ADD the calculated regAddress.

    // the calculated regAddress is the address of the register 
    // we want to written into when the trigger happens

    unsigned int biTrgADD_addr = cmdStackBaseAdrs ( triggerNumber );
    biTrgADD_addr             += cmdAdrsOffset ( cmdNumber );

    m_dibuCardImp->writeReg( biTrgADD_addr, regAddress );


    // Note each trigger has 20 locations to store data and 
    // and the increment for an address is 4
    unsigned int reg_BI_TRG_DAT_addr = ( m_dibuCardImp->getBiVersion ( ) >= 0x10501)
	? 0x1000 : 0x0400;

    reg_BI_TRG_DAT_addr +=  (triggerNumber * 4 * 0x20) ;
    m_dibuCardImp->writeReg( reg_BI_TRG_DAT_addr, testData );
}

void
Dpin96TriggerSourceCtrl::clearCmdStack ( unsigned int triggerNumber,
					 unsigned int cmdNumber )
{
    unsigned int  addrs =  cmdStackBaseAdrs ( triggerNumber );

    addrs += cmdAdrsOffset ( cmdNumber );

    m_dibuCardImp->writeReg( addrs, 0);

}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCVerifyTriggerFromDibu::CSCVerifyTriggerFromDibu(int slot, CTaskBase *dcInterface)
    : m_dpinSlot ( slot ), 
      m_dpin96CardImp ( 0 ), 
      m_other_module_dibuCardImp ( 0 ),
      m_diagDisplayUtil ( 0 )
{
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(m_dpinSlot, module);
    m_M0S9dibuCardImp = createDibuInstrument(translator.physicalCageSlot2systemSlot(module, 9));
    
    m_dpin96CardImp              = createDpin96Instrument(m_dpinSlot);
    //TODO other module is assuming mod 0 and 1 only
    m_other_module_dibuCardImp   = createDibuInstrument(translator.physicalCageSlot2systemSlot((module) ? 0 : 1, 9));

    m_backPlaneTriggerManager    = createBackPlaneTriggerManager ( );

    m_diagDisplayUtil = new DiagDisplayUtil ( dcInterface );
	
	m_dcInterface = dcInterface;
  
}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCVerifyTriggerFromDibu::~CSCVerifyTriggerFromDibu ( )
{
    delete m_M0S9dibuCardImp;

    delete m_dpin96CardImp;

    delete m_other_module_dibuCardImp;
    
    delete m_diagDisplayUtil;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCDPIN96CardImp *CSCVerifyTriggerFromDibu::createDpin96Instrument(int slot)
{
    CSCDPIN96CardImp*  dpin96CardImp        = 0;

    CSCTHConfigMap      *thConfigMap     = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigMap& entry = thConfigMap->getConfigMapBySlot(slot);

    if ( csc::keInstrumentType_DPin96 == entry.get_m_instrumentType( ) ) {
        Core::InstrumentInfo const * instInfo(entry.get_m_instInfoPtr( ));
	if (instInfo) dpin96CardImp = new CSCDPIN96CardImp(instInfo, slot, "");
    }
    
    return dpin96CardImp;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
DIBUCardImp *CSCVerifyTriggerFromDibu::createDibuInstrument(int slot)
{
    DIBUCardImp*  dibuCardImp  = 0;

    CSCTHConfigMap      *thConfigMap     = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigMap& entry = thConfigMap->getConfigMapBySlot(slot);

    if ( csc::keInstrumentType_DIBU == entry.get_m_instrumentType( ) ) {
        Core::InstrumentInfo const * instInfo(entry.get_m_instInfoPtr( ));
	if (instInfo) dibuCardImp  = new DIBUCardImp(instInfo, slot, "");
    }
    
    return dibuCardImp;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
BackPlaneTriggerManager*
CSCVerifyTriggerFromDibu::createBackPlaneTriggerManager ( )
{
    using namespace CSC::Services;

    CSC::Services::eBpmType bpmType = m_M0S9dibuCardImp->getBpmType ( );
    if ( bpmType == CSC::Services::ebpmVer1 ) {
	return new BussBackPlaneTriggerManager ( m_M0S9dibuCardImp , 
						 m_other_module_dibuCardImp,
						 m_dpinSlot );

    } 

    if ( m_M0S9dibuCardImp->getBpmType ( ) != CSC::Services::ebpmVer2 ) {
	return 0;
    }

    if ( m_M0S9dibuCardImp->isThmbPresent ( ) ) {
	return new ThmbBackPlaneTriggerManager(m_M0S9dibuCardImp, m_dpinSlot);
    } 
	

    return new NoThmbBackPlaneTriggerManager(m_M0S9dibuCardImp, m_dpinSlot);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVerifyTriggerFromDibu::testATrigger ( bool&            overAllTestPassed,
                     TriggerTestCtrl* triggerTestCtrl,
                     unsigned int     triggerNumber, 
                     unsigned int     expectedData,
                     unsigned int     &testID,
                     const char       *comment) 
{
    triggerTestCtrl->clearTestRegister ( );

    triggerTestCtrl->connectTriggerSource ( triggerNumber );

    int cmdNumber = 0;
    triggerTestCtrl->setCommandStack ( triggerNumber, cmdNumber, expectedData );
    
    triggerTestCtrl->armTarget ( triggerNumber ); 

    // make sure the test register is still clear
    if ( triggerTestCtrl->checkTestRegister ( triggerNumber, 0, testID, comment) == false ) {
	overAllTestPassed = false;
    }

    triggerTestCtrl->sendTrigger ( triggerNumber );

    // wait until the trigger is done
    MicroSecDelay::wait ( 50 );

    if ( triggerTestCtrl->didTargetTrigger ( triggerNumber, expectedData, testID, comment) == false ) {
	overAllTestPassed = false;
    }
  
    triggerTestCtrl->disConnectTriggerSource ( );

    triggerTestCtrl->clearCmdStack ( triggerNumber, cmdNumber );

    triggerTestCtrl->clearTestRegister ( );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVerifyTriggerFromDibu::setupTriggerConnectionsToTriggerFromDibu ( )
{
    m_backPlaneTriggerManager->setUpBackPlaneConnectionToTriggerFromDibu ( );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVerifyTriggerFromDibu::setupTriggerConnectionsToTriggerFromDpin ( )
{
    if ( DIBUCardImp::bpTriggerLinesAreStar ( ) ) {
	m_dpin96CardImp->writePageDPIN96Reg( dpin96::Page_IC_0, A_BI_TRG_BKPL, 0x300 );
    }
    m_backPlaneTriggerManager->setUpBackPlaneConnectionToTriggerFromDpin ( );
}

static unsigned int dataPrefex ;
/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVerifyTriggerFromDibu::testTriggersCommon ( bool&  testPassed, TriggerTestCtrl*  triggerTestCtrl,
                                               unsigned int &testID, const char *comment)
{
    m_hdrDisplayedFlag = 0;

    // TODO is this correct, comparing module and slot?
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module, moduleDibu;
    translator.systemSlot2physicalCageSlot(m_dpin96CardImp->getSlot(), module);
    translator.systemSlot2physicalCageSlot(m_M0S9dibuCardImp->getSlot(), moduleDibu);
    unsigned int numberOfTriggers = (m_M0S9dibuCardImp->isThmbPresent() || module == moduleDibu) ? 8 : 4;

    for ( unsigned int triggerNum  = 0; triggerNum < numberOfTriggers; triggerNum ++) {
        unsigned int expectedData = dataPrefex + triggerNum;
        testATrigger (  testPassed, triggerTestCtrl, triggerNum, expectedData, testID, comment);
    }

}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVerifyTriggerFromDibu::testTriggersFromDpin96 ( bool& testPassed, unsigned int &testID )
{
    std::stringstream strStrm;

    strStrm << "Trigger Source Dpin96, Trigger target Dibu" ;

    setupTriggerConnectionsToTriggerFromDpin ( );

    Dpin96TriggerSourceCtrl* triggerTestCtrl = 
	new Dpin96TriggerSourceCtrl ( m_dpin96CardImp, m_M0S9dibuCardImp,
				      m_diagDisplayUtil, m_hdrDisplayedFlag,
				      CSC::Services::Dibu::DibuLedArs,
					  m_dcInterface);

    dataPrefex = 0;
    testTriggersCommon ( testPassed, triggerTestCtrl, testID, strStrm.str().c_str());
    // SPR 161384 Klocwork memory leak
    delete triggerTestCtrl;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVerifyTriggerFromDibu::testTriggersFromDibu ( bool& testPassed, unsigned int &testID )
{
    std::stringstream strStrm;
    
    strStrm << "Trigger Source Dibu, Trigger target DPIN96 ";

    setupTriggerConnectionsToTriggerFromDibu ( );

    DibuTriggerSourceCtrl* triggerTestCtrl = 
	new DibuTriggerSourceCtrl ( m_dpin96CardImp, m_M0S9dibuCardImp,
				    m_diagDisplayUtil, m_hdrDisplayedFlag,
				    A_IC_CH_REG , m_dcInterface);

    dataPrefex = 0x10;
    testTriggersCommon ( testPassed, triggerTestCtrl, testID, strStrm.str().c_str());
    // SPR 161384 Klocwork memory leak
    delete triggerTestCtrl;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
bool 
CSCVerifyTriggerFromDibu::canRunTest ( )
{

    if ( 0 == m_dpin96CardImp || 0 == m_M0S9dibuCardImp ) return false;

    return true;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVerifyTriggerFromDibu::cleanup ( )
{

}

/*-----------------------------------------------------------------------------
 *
 *
 */
teTaskResult
CSCVerifyTriggerFromDibu::runTest ( )
{
    bool testPassed = true;

    try {
	
	if ( !canRunTest ( ) ) return keTR_NONE;

	m_diagDisplayUtil->setDisplayDataName( true );

        // For Star BPM, the trigger line test from DPIN96 has to be 
	// performed first, otherwise the test will fail on slot 6 DPIN96.
	// This particular fail was seen for D10 system only.
    unsigned int testID = 0;
	testTriggersFromDpin96 ( testPassed, testID);

	testTriggersFromDibu ( testPassed, testID);

    } catch ( ... ) {
	cleanup ( );
	return keTR_ABORTED;
    }


    cleanup ( );

    return testPassed ? keTR_PASSED : keTR_FAILED;
}
