#include <iostream>
#include <stdlib.h>
#include <vector>
#include <string>



#include <map>
#include <set>
#include "DPIN96FixtureCalLoader.h"

#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <cstring>
#include "DibuTriggerRouter.h"

#include "Dpin96TimingTestBaseClass.h"

#include "CardImpCreator.h"
#include "CSCRelayBoard.h"

#include "PhxUtils.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
//------------------------------------------------------------------------------
//
using namespace std;
using namespace CSC::Services;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace LTXC;

const unsigned int c_omniPatterStartTriggerNumber = 0;
const unsigned int c_omniPatterStopTriggerNumber  = 2;

vector<unsigned int> Dpin96TimingTestBaseClass::c_validGroupSignalNumbers;
// static unsigned int brdNumber;
// static unsigned int startBit;
// static unsigned long long signalInBrdOffset;
/*-----------------------------------------------------------------------------
 *
 *
 */

Dpin96TimingTestBaseClass::Dpin96TimingTestBaseClass(unsigned int slot)
    : m_cscSigGroup ( 0 ),
      m_slot9Dibu ( 0 ),
      m_dibuSlot(-1),
      m_slot ( slot ),
      m_numberOfSignals ( 0 ),
      m_Period (800000),
      m_evFolder (0)

{
    createSgnalGroup ( );

    setupValidGroupSignalNumbers ( );

    getAllDpin96CardImps (  );

    m_numberOfSignals = m_allDpin96CardImps.size ( ) * dpin96::NUM_OF_CHNLS_PER_BRD;

    setupSigUtilVpmapInOmni ( );

    enableUtiltyChannelsTgs ( );

    loadCalValues ( );

    setOmniPatternStartCmdStack ( );

    setOmniPatternStopCmdStack ( );

    //__FIX_ME__  This access the DIBU
    if(!PhxUtils::isPhoenixSystem())
        // Needs to be before event routing
        createSlot9Dibu ( );

    // tell the dpin96 to choose who is going to start and stop the pattern
    // this has to be done before routing is done
    m_dpin96Type->chooseMaster ( );

    // this has to be done after chooseMaster is called
    if (PhxUtils::isPhoenixSystem())
        setupPhxEventRouting ( );
    else
        setupDmdEventRouting();

    m_dpin96Type->sot ( );

    // this has to be done after sot is called
    setVenusToPatternDriveMode ( SigAllChannel );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96TimingTestBaseClass::~Dpin96TimingTestBaseClass ( )
{
    // tell the instrumnet mannager we are done.
    // this will delete all the dpin96cardimps and dpin96type.
    CSCInstrumentManager::getIMInstance()->detachedInstrumentManager ( );

    delete m_cscSigGroup;
    delete m_slot9Dibu;
    if (m_evFolder)
        m_evFolder->releaseFolder(m_evFolder->getThreadInfo().getHWContext());
    delete m_evFolder;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::createSlot9Dibu ( )
{
    m_slot9Dibu = CardImpCreator::getNewDibuCard(m_dibuSlot);

    m_slot9Dibu->init( );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCDPIN96CardImp*
Dpin96TimingTestBaseClass::dpinCardImpForSigId ( unsigned int signalId )
{
    return m_dpin96Type->getDpin96CardImp ( signalId  );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCDPIN96CardImp*
Dpin96TimingTestBaseClass::dpinCardImpForSignal ( unsigned int signalNumber )
{
    return dpinCardImpForSigId ( signalIdFor ( signalNumber ) ) ;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
unsigned int
Dpin96TimingTestBaseClass::slotNumberForSignal ( unsigned int signalNumber )
{
    return dpinCardImpForSignal ( signalNumber )->getSlot ( );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
// void
// Dpin96TimingTestBaseClass::selectUtilityChnlToTestPoint ( unsigned int utilSignal,
//                               unsigned int testPoint )
// {
//     unsigned int adrs = 0 ;
//     unsigned int muxSetting = 0;
//
//     switch ( utilSignal ) {
//     case SigUtil_0 : muxSetting = 0x10; break;
//     case SigUtil_1 : muxSetting = 0x11; break;
//     case SigUtil_2 : muxSetting = 0x12; break;
//     case SigUtil_3 : muxSetting = 0x13; break;
//     default: return;
//     }
//
//     switch ( testPoint ) {
//     case 0 : adrs = A_IC_SCOP_TP1; break;
//     case 1 : adrs = A_IC_SCOP_TP2; break;
//     default: return;
//     }
//
//     // select the utility channel
//     writeDpinRegs ( dpin96::Page_IC_0, adrs, muxSetting );
//
// }


/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setVenusToPatternDriveMode ( unsigned int signalNumber )
{
    csc::UINT32 signalId = signalIdFor ( signalNumber );

    m_dpin96Type->setForcePattern( signalId );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setFset(unsigned int signalNumber,
				   unsigned int offset,
				   unsigned int fset0,
				   unsigned int fset1,
				   unsigned int fset2,
				   unsigned int fset3)
{
    csc::UINT32 signalId = signalIdFor ( signalNumber );

    unsigned int allTgsFormat = ( fset3 << 24 ) |
	( fset2 << 16 ) | ( fset1 << 8 )| fset0 ;

    m_dpin96Type->setFormat(signalId, offset, allTgsFormat);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setPeriod( unsigned int signalNumber,
				      unsigned int offset,
				      unsigned int periodInPecoSecond )
{
   unsigned int address = A_TG_PER_RAM + (offset * 4 );
   //converting from pico second to LSB count
   unsigned int time  = (unsigned int)(periodInPecoSecond/(RtActivePeriod::Instance()->getActivePeriodLSB() * 1e12));
   writeDpinRegs( dpin96::Page_Omni_All, address,  time);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setTset( unsigned int signalNumber,
				    unsigned int offset,
				    unsigned int t0TimeInPecoSecond,
				    unsigned int t1TimeInPecoSecond,
				    unsigned int t2TimeInPecoSecond,
				    unsigned int t3TimeInPecoSecond )
{
    csc::UINT32 signalId = signalIdFor ( signalNumber );

    m_dpin96Type->setTiming(signalId, offset, 0, t0TimeInPecoSecond );
    m_dpin96Type->setTiming(signalId, offset, 1, t1TimeInPecoSecond );
    m_dpin96Type->setTiming(signalId, offset, 2, t2TimeInPecoSecond );
    m_dpin96Type->setTiming(signalId, offset, 3, t3TimeInPecoSecond );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setTset( unsigned int signalNumber,
				    unsigned int offset,
				    double        period,
				    double        t0TimeInSecond,
				    double        t1TimeInSecond,
				    double        t2TimeInSecond,
				    double        t3TimeInSecond )
{
    unsigned int t0InPecoSecond = toPicoSecond ( t0TimeInSecond );
    unsigned int t1InPecoSecond = toPicoSecond ( t1TimeInSecond );
    unsigned int t2InPecoSecond = toPicoSecond ( t2TimeInSecond );
    unsigned int t3InPecoSecond = toPicoSecond ( t3TimeInSecond );

    setTset ( signalNumber, offset,
	      t0InPecoSecond, t1InPecoSecond, t2InPecoSecond, t3InPecoSecond );

    unsigned int periodInPecoSecond = toPicoSecond ( period );

    setPeriod ( signalNumber, offset, periodInPecoSecond );
}

void
Dpin96TimingTestBaseClass::setUtilityTsetFsetTpt
    (unsigned int ts[], unsigned int fs[], CSCDPIN96CardImp &utImp)
{
   // = dpinCardImpForSignal(0);

   utImp.connectUtilityChnlToTestPoint
       (CSCDPIN96CardImp::Util_Ch0, CSCDPIN96CardImp::TestPt0);
   utImp.disableMultiSite();
   setFset(SigUtil_0, 0, fs[0], fs[1], fs[2], fs[3]);
   setTset(SigUtil_0, 0, ts[0], ts[1], ts[2], ts[3]);
   utImp.enableMultiSite();
}
/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setLevels( unsigned int signalNumber,
				      double       range,
				      double       vih,
				      double       vil )
{
    csc::UINT32 signalId = signalIdFor ( signalNumber );
    m_dpin96Type->setVIH( signalId, range, vih );
    m_dpin96Type->setVIHH( signalId, range, vih );
    //    m_dpin96Type->setVOL( signalId, range, vol );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::levelsInit( double range, double vi )
{
    csc::UINT32 signalId = signalIdFor ( SigAllChannel );
    m_dpin96Type->setVIL( signalId, range, vi );
    m_dpin96Type->setVIH( signalId, range, vi );
    m_dpin96Type->setVIHH( signalId, range, vi );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::loadUram ( unsigned int         signalNumber,
				      unsigned int         uramaddr,
				      const OmniUramImage& omniUramImage)
{
    if ( omniUramImage.size ( ) == 0 ) return;

    std::vector<CSCDPIN96CardImp*>::iterator dpinItor = m_allDpin96CardImps.begin ( );

    for ( ; dpinItor != m_allDpin96CardImps.end ( ); ++dpinItor ) {

	DPIN96RT* dpinRt = (*dpinItor)->getRT( );

	dpinRt->loadUramImage( dpin96::Page_Omni_All, omniUramImage );
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
int
Dpin96TimingTestBaseClass::setupUram( unsigned int     signalNumber,
				      unsigned int     uramaddr,
				      vector<string>&  instructions )
{
    CSCKalosRT* pRT = dpinCardImpForSignal ( 0 )->getKalosRT ( );

    pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);

    pRT->w_rt_asm_init(TRUE);

    vector<string>::iterator itor = instructions.begin ( );
    for ( ; itor != instructions.end ( ); ++itor ) {
	std::string& str = *itor;
	pRT->w_rt_asm_uram( str.c_str());
    }

    int status;

    if ( (status = pRT->w_rt_asm_load(OMNI,0) ) != ERROR ) {

	const OmniUramImage& omniUramImage = pRT->w_rt_asm_getUramImage( );
	loadUram ( signalNumber, uramaddr, omniUramImage );

    } else {
	cout << "%::setup_uram: asm_load error\n" << __FILE__ << endl;
    }
    return status;
}


/*-----------------------------------------------------------------------------
 *
 *
 */
unsigned int
Dpin96TimingTestBaseClass::getSignalsFailCnt ( unsigned int  signalNumber,
					       unsigned int  regAdrs )
{
    unsigned int chnlNumber  =  ( signalNumber % dpin96::NUM_OF_CHNLS_PER_BRD );
    unsigned int omniPageNum = chnlNumber < ( ( dpin96::NUM_OF_CHNLS_PER_BRD ) / 2 )
	? dpin96::Page_Omni_0 : dpin96::Page_Omni_1;

    return readDpinReg ( omniPageNum, signalNumber, regAdrs );
}
/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setOmniStartAddress ( unsigned int       signalNumber,
						 unsigned int  uramaddr )
{
    // Set pattern starting location
    writeDpinRegs( dpin96::Page_Omni_All, A_PG_URAM_ADD, uramaddr );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setVectorMemoryStartAddress ( unsigned int signalNumber,
							 unsigned int startAddress )
{
    csc::UINT32 signalId = signalIdFor ( signalNumber );

    m_dpin96Type->setVmcLoadAddress ( signalId, startAddress );
}


/*-----------------------------------------------------------------------------
 * This routine creats the signal group for the dpin channels, loads the signal
 * map to hardware and get the DPIN96Type. There is only one DPIN96Type per test.
 */
void
Dpin96TimingTestBaseClass::createSgnalGroup ( bool initInstrument )
{
    m_cscSigGroup = new CSCDiagSigGroup(m_slot, csc::keInstrumentType_DPin96);

    CSCInstrumentType *InstrumentType = CSCRM_ServicesResMapInterfaceImpl::getInterface()
	->getInstrumentTypePtr( csc::keInstrumentType_DPin96 );

    m_dpin96Type  = (CSCDPIN96Type*) InstrumentType;

    if ( 0 == m_dpin96Type  ) {
	cout << "No DPIN96 Type available" << endl;
	return;
    }

    if ( initInstrument ) m_dpin96Type->initInstruments ( );

    // this has to be done after initializing the instrument.
    m_cscSigGroup->loadResource ( );

}

/*-----------------------------------------------------------------------------
 * This routine creats the signal group for the dpin channels, loads the signal
 * map to hardware and get the DPIN96Type. There is only one DPIN96Type per test.
 */
void
Dpin96TimingTestBaseClass::setupValidGroupSignalNumbers ( )
{
    if ( c_validGroupSignalNumbers.size ( ) == 0 ) {
	c_validGroupSignalNumbers.push_back ( SigAllChannel );
	c_validGroupSignalNumbers.push_back ( SigEvenChnls );
	c_validGroupSignalNumbers.push_back ( SigOddChnls );
	c_validGroupSignalNumbers.push_back ( SigUtil_All );
	c_validGroupSignalNumbers.push_back ( SigUtil_0 );
	c_validGroupSignalNumbers.push_back ( SigUtil_1 );
	c_validGroupSignalNumbers.push_back ( SigUtil_2 );
	c_validGroupSignalNumbers.push_back ( SigUtil_3 );
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setupSigUtilVpmapInOmni ( )
{
    using namespace dpin96;

    unsigned int signals[ 6 ]        = { SigUtil_All, SigUtil_0, SigUtil_1,
					 SigUtil_All, SigUtil_2, SigUtil_3 };

    // the utility channel enable bits in the vp map ram are at
    // bit positions 24 and 25 in the second and fourth vp rams.
    unsigned int utilChnlbitPos[ 6 ]     = { 24, 24, 25, 24, 24, 25 };
    unsigned int utilChnlEnablebits[ 6 ] = {  3,  1,  1,  3,  1,  1 };

    unsigned int omni[ 6 ]           = { Page_Omni_0, Page_Omni_0, Page_Omni_0,
					 Page_Omni_1, Page_Omni_1, Page_Omni_1 };

    unsigned int icVpRam01Adrs[ 6 ]  = { A_IC_VP_MAP_RAM1, A_IC_VP_MAP_RAM1, A_IC_VP_MAP_RAM1,
					 A_IC_VP_MAP_RAM3, A_IC_VP_MAP_RAM3, A_IC_VP_MAP_RAM3 };

    for ( unsigned int utilChnl = 0 ; utilChnl < 6; ++ utilChnl ) {

	csc::UINT32 signalId = signalIdFor ( signals[ utilChnl ] );

	unsigned int chnlEnable =  utilChnlEnablebits[ utilChnl ] << utilChnlbitPos[ utilChnl ];

	unsigned int offset         = ( signalId & 0xFFFF ) * 4 ;

	// update the omni vp ram
	unsigned int omn0VpRamAdrs  =  A_OM_VP_RAM0 + offset;
	unsigned int omn1VpRamAdrs  =  A_OM_VP_RAM1 + offset;

	writeDpinRegs( Page_Omni_All, omn0VpRamAdrs, 0 );
	writeDpinRegs( omni[ utilChnl ], omn1VpRamAdrs, chnlEnable );


	// update the ic vpram
	unsigned int icVpRam0Adrs =  A_IC_VP_MAP_RAM + offset;
	unsigned int icVpRamAdrs  =  icVpRam01Adrs[ utilChnl ] + offset;

	writeDpinRegs( Page_IC_0, icVpRam0Adrs, 0 );
	writeDpinRegs( Page_IC_0, icVpRamAdrs, chnlEnable );
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::enableUtiltyChannelsTgs ( )
{
    // enable the utility channels TG Edges
    csc::UINT32 signalId = signalIdFor ( SigUtil_All );

    writeDpinRegs( dpin96::Page_Omni_All, A_CHAN_REG, signalId );
    writeDpinRegs( dpin96::Page_Omni_All, A_TG_EDGES_DIS, 0x0 );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setupDmdEventRouting ( )
{
    SlotList const &allSlots = m_cscSigGroup->getAllSlots();

    m_trigMasterDpinCardImp = static_cast<CSCDPIN96CardImp*>
	(m_dpin96Type->getPGMasterBoard ( ));

    unsigned int trigSourceSlot = m_trigMasterDpinCardImp->getSlot( );
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int trigSourceModule;
    translator.systemSlot2physicalCageSlot(trigSourceSlot, trigSourceModule);

    DibuTriggerRouter::configureEventLinesForPatternBurst(trigSourceSlot, allSlots);

    if(getSlot9Dibu()->bpTriggerLinesAreStar())
    {
        BPMSpiInterfaceImp *bpm = getSlot9Dibu()->getSpiInterfaceImp();
        std::vector<unsigned int> slots;
        std::vector<CSCDPIN96CardImp*>::iterator itor = m_allDpin96CardImps.begin ( );

        for ( ; itor != m_allDpin96CardImps.end ( ); ++itor )
        {
            slots.push_back((*itor)->getSlot());
        }
        bpm->makeCompatableToOldBackPlane(trigSourceModule, slots);
    }
}
void Dpin96TimingTestBaseClass::setupPhxEventRouting(void)
{
    const char* fold_name = "Dpin96DiagBurst";

    m_dpin96Type->setTrigEvFolder(fold_name);

    // Create the default UTLDigital folder.
    //  with 4 events: TestStart, TestKill, TestResume, and TestDone.
    //  with 8 events: DPin User -> all other instruments.
    m_evFolder = new Core::EventFolder(fold_name);
    Core::Resource digRsrcs("DD1096"); // All DPin1096 pins for now.
    Cosmos::PooledString _psTStrt("TestStart");
    Cosmos::PooledString _psTResm("TestResume");
    Cosmos::PooledString _psTKill("TestKill");
    Cosmos::PooledString _psTDone("TestDone");
    Cosmos::PooledString _psPFail("PFailGroup");
    Cosmos::PooledString _psSFail("SFailGroup");
    Cosmos::PooledString _psPat ("Pattern");
    Cosmos::PooledString _psFGrp("FailGroup");

    //  TestStart = CPU->DPin96 event0 = Start PatGen.
    //  TestKill  = CPU->DPin96 event2 = Kill PatGen.
    //  TestResume= CPU->DPin96 event3 = Resume PatGen.
    Core::EventMessage &tstrt(m_evFolder->createMessage(_psTStrt)); // Add the testStart message.
    tstrt.addIntent(new Core::EventMessage::Intent(_psPat, digRsrcs, "=Start"),  true);
    Core::EventMessage &tkill(m_evFolder->createMessage(_psTKill)); // Add the testKill message.
    tkill.addIntent(new Core::EventMessage::Intent(_psPat, digRsrcs, "=Kill"),   true);
    Core::EventMessage &tresm(m_evFolder->createMessage(_psTResm)); // Add the testResume message.
    tresm.addIntent(new Core::EventMessage::Intent(_psPat, digRsrcs, "=Resume"), true);

    // Fail grouping spans our site-Grouping
    Core::EventMessage &pfail(m_evFolder->createMessage(_psPFail)); // Add the PresentFail message.
    pfail.addIntent(new Core::EventMessage::Intent(_psFGrp, digRsrcs, "=PresentFail"), true);
    Core::EventMessage &sfail(m_evFolder->createMessage(_psSFail)); // Add the SyncronousFail message.
    sfail.addIntent(new Core::EventMessage::Intent(_psFGrp, digRsrcs, "=SequentialFail"), true);

    //  TestDone  = DPin96 sequencer Done -> eventLog = Omni not Busy status.
    Core::EventMessage &tdone(m_evFolder->createMessage(_psTDone)); // Add the testDone message.
    tdone.addIntent(new Core::EventMessage::Intent(_psPat, digRsrcs, "=Done"), false);

    // All defined, have the folder allocate/validate the setup.
    m_evFolder->allocateEvents();
    //evFolder->displayConfig(std::cout);
    Core::HWContext &hwc(m_evFolder->getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pusher(hwc, digRsrcs);
    //std::cout<<" StartBurst, digFolder Registered."<<std::endl;
    m_evFolder->registerFolder(hwc);	// Register/allocate event setup.
}
/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::getAllDpin96CardImps (  )
{
    int module(-1);
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    SlotList const &allSlots = m_cscSigGroup->getAllSlots();
    for (SlotList::const_iterator itr(allSlots.begin()), iEnd(allSlots.end()); itr != iEnd; ++itr ) {
	unsigned int slot = *itr;
	csc::teInstrumentType instrumentType = m_cscSigGroup->getInstrumentTypeFor(slot);

	if ( instrumentType == csc::keInstrumentType_DPin96 ) {
    int mod;
    translator.systemSlot2physicalCageSlot(slot, mod);
    if (mod != module && module!=-1) {
      throw CSCErrorException("Detected at least 2 IMA configurations. Only one IMA can be configured for this diag! ");
    }

    module=mod;
	    CSCDPIN96CardImp* dpin96CardImp = m_dpin96Type->getDpin96CardImpBySlot(slot);
	    m_allDpin96CardImps.push_back ( dpin96CardImp );
	}
    }

    m_dibuSlot=translator.physicalCageSlot2systemSlot(module, 9);

}

/*-----------------------------------------------------------------------------
 *
 *
 */
unsigned int
Dpin96TimingTestBaseClass::trigCmdStackAdrsRegBaseAdrs ( unsigned int  triggerNumber )
{
    // Note each trigger has 20 locations to store addresses
    // and the increment for an address is 4
    return A_BI_TRG_ADD + (triggerNumber * 0x20 * 4);
}

/**************************************************************
 *
 *
 */
unsigned int
Dpin96TimingTestBaseClass::trigCmdStackDataRegBaseAdrs ( unsigned int  triggerNumber )
{
    return A_BI_TRG_DAT + (triggerNumber * 0x20 * 4);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setOmniPatternStartCmdStack ( )
{
    unsigned int trigCmdAddrsRegAddrs   =
	trigCmdStackAdrsRegBaseAdrs ( c_omniPatterStartTriggerNumber );

    unsigned int trigCmdDataRegAddrs   =
	trigCmdStackDataRegBaseAdrs ( c_omniPatterStartTriggerNumber );

    unsigned int OmniTrigAdrs = A_SYS_PG_START;

    // then send the start pattern to the omni
    writeDpinRegs ( 0, trigCmdAddrsRegAddrs,
		    (OmniTrigAdrs >> 2 ) | (dpin96::Page_Omni_All << 22) | 0x40000000 );

    writeDpinRegs ( 0, trigCmdDataRegAddrs, 0x1 );

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setOmniPatternStopCmdStack ( )
{
    unsigned int trigCmdAddrsRegAddrs   =
	trigCmdStackAdrsRegBaseAdrs ( c_omniPatterStopTriggerNumber );

    unsigned int trigCmdDataRegAddrs   =
	trigCmdStackDataRegBaseAdrs ( c_omniPatterStopTriggerNumber );

    unsigned int OmniTrigAdrs = A_SYS_PG_STOP;

    // then send the stop pattern command to the omni
    writeDpinRegs ( 0, trigCmdAddrsRegAddrs,
		    (OmniTrigAdrs >> 2 ) | (dpin96::Page_Omni_All << 22) | 0x40000000 );

    writeDpinRegs ( 0, trigCmdDataRegAddrs, 1 );

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::sendTrigger ( unsigned int triggerNumber )
{
    m_dpin96Type->setLegacyTriggerMode( true );
    m_dpin96Type->fireTrigger( triggerNumber );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::startOmniPatternRun ( unsigned int startAddress )
{
    preconditionOmniForApatternStart ( startAddress );
    sendTrigger ( c_omniPatterStartTriggerNumber );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::stopOmniPatternRun ( )
{
    sendTrigger ( c_omniPatterStopTriggerNumber );

    /* Wait for it to finish */
    // what is this for?   OC 10/8/08 usleep ( 500 );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass:: preconditionOmniForApatternStart ( unsigned intstartAddress )
{
    std::vector<CSCDPIN96CardImp*>::iterator dpinItor = m_allDpin96CardImps.begin ( );

    for ( ; dpinItor != m_allDpin96CardImps.end ( ); ++dpinItor ) {

	CSCKalosRT* klosRT  = (*dpinItor)->getKalosRT( );

	klosRT->setInstrumentInfo ( klosRT->getInstrumentInfo ( ) );

	klosRT->w_rt_pg_precondition_for_pat_burst(OMNI, intstartAddress,
						   RT_RST_PG | RT_RST_FP);

    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::loadCalValues ( )
{
    initializeUtilityChannelsCalRAM ( );

    initializeUtilityChannelsVernCalRAM ( );

    loadAcCalibration ( );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::loadAcCalibration (CSCDpin96CompCalMode mode)
{
	std::vector<CSCDPIN96CardImp*>::iterator dpinItor = m_allDpin96CardImps.begin ( );
	std::string msg ;
	int n ;

	msg = "" ;
	try{
		for ( n = 0 ; dpinItor != m_allDpin96CardImps.end ( ); ++dpinItor, n++ ) {
			( *dpinItor)->loadAcCal ( mode );
#ifdef DEBUG_MODE
			cout << " done loadAcCal for " ;
			switch (n){
				case 0: cout << "1st" ; break;
				case 1: cout << "2nd" ; break;
				case 2: cout << "3rd" ; break;
				default: cout <<n+1<<"th" ; break;
			}
			cout << " dpin96" << endl;
#endif
		}
	}
	catch(CSCRtomAcCalOutOfRangeError& e){
		 msg = e.getMessage();
	}
	if ( msg != "" ) {
		cout << __FILE__ << ":" << __LINE__ << msg  << " " ;
		switch(n){
			case 0 :
				cout << " First Dpin96 " <<  endl ;
			break;
			case  1 :
				 cout << " Second Dpin96 " <<  endl ;
			break;
			default:
				 cout << n+1 <<"th Dpin96 " <<  endl ;
			break;
		}
	}
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::initializeUtilityChannelsCalRAM ( )
{
    std::vector<CSCDPIN96CardImp*>::iterator dpinItor = m_allDpin96CardImps.begin ( );

    for ( ; dpinItor != m_allDpin96CardImps.end ( ); ++dpinItor ) {
	DPIN96FixtureCalLoader fixtureCalLoader( getInstrumentInfo ( *dpinItor ));
	CSC::DMD::VenusDieId venusDieId = (*dpinItor)->getVenusType ( 0 );
	fixtureCalLoader.initUtilChannelsCalRam ( venusDieId );
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::initializeUtilityChannelsVernCalRAM ( )
{
    std::vector<CSCDPIN96CardImp*>::iterator dpinItor = m_allDpin96CardImps.begin ( );

    for ( ; dpinItor != m_allDpin96CardImps.end ( ); ++dpinItor ) {
	DPIN96FixtureCalLoader fixtureCalLoader( getInstrumentInfo ( *dpinItor ));
	fixtureCalLoader.initUtilChannelsVernierCalRam ( );
    }

}

/*-----------------------------------------------------------------------------
 *
 *
 */
Core::InstrumentInfo const *
Dpin96TimingTestBaseClass::getInstrumentInfo ( CSCDPIN96CardImp* dpin96CardImp )
{
    unsigned int slot   = dpin96CardImp->getSlot ( );

    CSCTHConfigMap::SlotConfigMap& entry =
	CSCTHConfigMap::getInstance()-> getConfigMapBySlot(slot);

    return entry.get_m_instInfoPtr( );
}

/*-----------------------------------------------------------------------------
 * This routine writes the given data to the given page::adrs on all the dpins
 * we are working with
 */
void
Dpin96TimingTestBaseClass::writeDpinRegs ( unsigned int page,
					   unsigned int adrs,
					   unsigned int data )


{
    std::vector<CSCDPIN96CardImp*>::iterator dpinItor = m_allDpin96CardImps.begin ( );

    for ( ; dpinItor != m_allDpin96CardImps.end ( ); ++dpinItor ) {
	(*dpinItor)->writePageDPIN96Reg( page, adrs, data );
    }
}
/*-----------------------------------------------------------------------------
 * This routine reads the data of the given signal from the given page::adrs
 */
unsigned int
Dpin96TimingTestBaseClass::readDpinReg ( unsigned int  page,
					 unsigned int  signalNumber,
					 unsigned int  regAdrs )
{
    CSCDPIN96CardImp* dpin96CarpImp = dpinCardImpForSignal ( signalNumber );

    // select the signal we want to read from
    csc::UINT32 signalId            = signalIdFor ( signalNumber );

    writeGroupId ( signalId );

    csc::UINT32 data;
    dpin96CarpImp->readPageDPIN96Reg( page, regAdrs, data );

    return static_cast<unsigned int>(data);
}

/*-----------------------------------------------------------------------------
 * This routine reads the data of the given signal from the given page::adrs
 */
void
Dpin96TimingTestBaseClass::writeGroupId ( unsigned int signalId )
{
    std::vector<CSCDPIN96CardImp*>::iterator dpinItor = m_allDpin96CardImps.begin ( );

    unsigned int groupId = getSignalGroup ( signalId );

    for ( ; dpinItor != m_allDpin96CardImps.end ( ); ++dpinItor ) {

	// write to the IC
	(*dpinItor)->writePageDPIN96Reg( dpin96::Page_IC_0, A_CHAN_REG, groupId );

	// write to the OMNI
	(*dpinItor)->writePageDPIN96Reg( dpin96::Page_Omni_All, A_CHAN_REG, groupId );
    }

}
void
Dpin96TimingTestBaseClass::loadPateDataByPin ( unsigned int pinNum, unsigned int pateOffset, unsigned int pateData)
{
    std::vector<CSCDPIN96CardImp*>::iterator dpinItor = m_allDpin96CardImps.begin ( );
    for ( ; dpinItor != m_allDpin96CardImps.end ( ); ++dpinItor ) {
	(*dpinItor)->loadPateDataByPin(pinNum, pateOffset, pateData );
    }
}
/*------------------------------------------------------------------------------
 * dibu in slot 9 routines
 */

/*------------------------------------------------------------------------------
 *
 */
// void
// Dpin96TimingTestBaseClass::setStartBitAndNoOfBits ( unsigned int signalNumber, unsigned int numberOfbitsPerBrd )
// {
//     brdNumber               = slotNumberForSignal ( signalNumber );
//     signalInBrdOffset       = signalNumber % dpin96::NUM_OF_CHNLS_PER_BRD;
//     startBit                = numberOfbitsPerBrd * brdNumber;
// }

/*------------------------------------------------------------------------------
 *
 */
// void
// Dpin96TimingTestBaseClass::selectSignalToDts ( unsigned int signalNumber )
// {
//
//     unsigned int numberOfbitsPerBrd = 7;
//     setStartBitAndNoOfBits ( signalNumber, numberOfbitsPerBrd );
//     m_slot9Dibu->setCBits ( ~signalInBrdOffset, startBit, numberOfbitsPerBrd );
// }

/*------------------------------------------------------------------------------
 *
 */
// void
// Dpin96TimingTestBaseClass:: connectSignalforDriveDeskew( unsigned int signalNumber )
// {
//
//     unsigned int numberOfbitsPerBrd = 10;
//     setStartBitAndNoOfBits ( signalNumber, numberOfbitsPerBrd );
//     m_slot9Dibu->setCBits ( ~signalInBrdOffset, startBit, numberOfbitsPerBrd );
// }

/*------------------------------------------------------------------------------
 *
 */
// void
// Dpin96TimingTestBaseClass:: connectSignalforVernierCal( unsigned int signalNumber )
// {
//     connectSignalforDriveDeskew( signalNumber );
// }

/*------------------------------------------------------------------------------
 *
 */
// void
// Dpin96TimingTestBaseClass::connectSignalforCompareDeskew ( unsigned int signalNumber )
// {
//
//     unsigned int numberOfbitsPerBrd = 10;
//     setStartBitAndNoOfBits ( signalNumber, numberOfbitsPerBrd );
//     unsigned long long value = 0xFFFFFDFF & (~signalInBrdOffset);
//     m_slot9Dibu->setCBits ( value, startBit, numberOfbitsPerBrd );
// }

/*------------------------------------------------------------------------------
 *
 */
// void
// Dpin96TimingTestBaseClass::connectSignalToSignalPlus16 ( unsigned int signalNumber )
// {
//
//     unsigned int numberOfbitsPerBrd = 10;
//     setStartBitAndNoOfBits ( signalNumber, numberOfbitsPerBrd );
//     unsigned long long value = 0xFFFFFE7F & (~signalInBrdOffset);
//     m_slot9Dibu->setCBits ( value, startBit, numberOfbitsPerBrd );
// }

/*------------------------------------------------------------------------------
 *
 */
// void
// Dpin96TimingTestBaseClass::connectSignalForTDR ( unsigned int signalNumber )
// {
//
//     unsigned int numberOfbitsPerBrd = 10;
//     setStartBitAndNoOfBits ( signalNumber, numberOfbitsPerBrd );
//     unsigned long long value = 0xFFFFFF7F & (~signalInBrdOffset);
//     m_slot9Dibu->setCBits ( value, startBit, numberOfbitsPerBrd );
// }

/*------------------------------------------------------------------------------
 *
 */
void
Dpin96TimingTestBaseClass::turnOnLbSupply
    (int module, CSC::Services::Dibu::eDibuPowerSupply  ePowerSupply,
    CSC::DMD::CSCSupplyMode supplyMode )
{
    if(PhxUtils::isPhoenixSystem())
       PhxUtils::msLoadboardPower(module, true); //Power up MainStreet board via SDU.
    else
        m_slot9Dibu->turnOnSupply ( ePowerSupply, supplyMode);
}

/*------------------------------------------------------------------------------
 *
 */
void
Dpin96TimingTestBaseClass::turnOffLbSupply
    (int module, CSC::Services::Dibu::eDibuPowerSupply  ePowerSupply )
{
    if(PhxUtils::isPhoenixSystem())
       PhxUtils::msLoadboardPower(module, false); //Power up MainStreet board via SDU.
    else
        m_slot9Dibu->turnOffSupply ( ePowerSupply );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setVTTMode ( unsigned int signalNumber )
{
    csc::UINT32 signalId = signalIdFor ( signalNumber );

    m_dpin96Type->setDriveModeVIHH(  signalId );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96TimingTestBaseClass::setHIZMode ( unsigned int signalNumber )
{
    csc::UINT32 signalId = signalIdFor ( signalNumber );

    m_dpin96Type->setDriveModeHiZ( signalId );
}

void Dpin96TimingTestBaseClass::getParams (CTaskBase *tbase)
{
    if (!tbase)
        return;
    double ftmp;
    if (DiagSupportLib::GetCharParameter("period", ftmp))
        m_Period = (unsigned int) (ftmp * 1e12);
    CSCRelayBoard::getParam(tbase);
}
