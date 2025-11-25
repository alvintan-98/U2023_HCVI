/**********************************************************************
 *  Module:     smc_chk_trg.cpp
 *  Purpose:    This file contains the diagnostic functions for
 *              testing input and output triggers
 *
 **********************************************************************/


#include "CardImpCreator.h"
#include <set>
#include <vector>
#include <map>
#include "DibuTriggerRouter.h"
#include "PhoenixTriggerRouter.h"

#include "smc_chk_trg.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "PhxUtils.h"
#include "testerbus/manager/TesterBusIf.h"

#define	DEBUG_ENABLE			0

// Register addresses
#define	PE_LVL_CVA				0x00C0000C
#define	IC_CH_REG				0x00800004
#define	BI_IC_EVENT_CNTL		0x000000D0
#define	BI_BP_EVENT_CNTL		0x000000D4
#define	IC_BI_EVENT_OUT_CNTL	0x0080020C
#define	IC_TMU_SEL_A 			0x00800100
#define PE_DRV_CNTL				0x00C00108
#define PE_CPU_FORCE			0x00C001C4

using namespace std;
using namespace CSC::Services;
using namespace CSC::Services::Dibu;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

CSCChkTrigger::CSCChkTrigger(unsigned int       idSlot,
			     Core::InstrumentInfo const * instInfo,
			     CTaskBase*         pDCInterface)
    : m_pDPIN96 ( 0 ),
      m_DCInterface ( pDCInterface ),
      m_diagDisplayUtil ( 0 ),
      m_uModule(-1),
      m_uSlot ( idSlot )
{
    m_test_data = 0x11;

    m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( m_DCInterface );

    m_diagDisplayUtil->setDisplayAddress( false );

    m_diagDisplayUtil->setDisplayDataName( true );

    m_pDPIN96 = new CSCDPIN96CardImp(instInfo, m_uSlot, "");

    if (PhxUtils::isPhoenixSystem()) // KRB SPR 133928
    {
        m_starBus = false;
        m_slot9DibuCardImp = 0;
    }
    else
    {
        m_starBus =  CSCTHConfigMap::getInstance( )->isStarBPM ( );
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        translator.systemSlot2physicalCageSlot(m_uSlot, m_uModule);
        m_slot9DibuCardImp = CardImpCreator::getNewDibuCard(translator.physicalCageSlot2systemSlot(m_uModule, 9));
        DibuTriggerRouter::routeOneInstTrigger(m_uSlot, m_uSlot);
    }
    setupSfSyncMode ( );

}

CSCChkTrigger::~CSCChkTrigger ( )
{
    delete m_pDPIN96;

    m_pDPIN96 = 0;

    delete m_diagDisplayUtil;

    m_diagDisplayUtil = 0;
}

//----------------------------------------------------------------------------
//
void
CSCChkTrigger::setupSfSyncMode ( )
{

    // KRB SPR133928
    // In a PHoenix system m_starBus should be false.
    //
    if ( m_starBus ) {

	EventsSyncModeMap eventsSyncModeMap;

	bool synchronousS = true;
	for (  unsigned int event = 0 ; event < 10; ++event ) {
	    eventsSyncModeMap [ event ] = synchronousS;
	}

	map<unsigned int, EventsSyncModeMap> syncModMap;
	syncModMap[ m_uSlot ] = eventsSyncModeMap;

	BPMSpiInterfaceImp* bpmInterfce = m_slot9DibuCardImp->getSpiInterfaceImp ( );

	bpmInterfce->setEventsSynchronusMode ( m_uModule, syncModMap );

    }
}

//----------------------------------------------------------------------------
//
bool
CSCChkTrigger::canCheckSfPf ( )
{
    if ( (false == m_starBus)  || ( 0 == m_slot9DibuCardImp )) {
	return false;
    }

    csc::UINT32 major;
    csc::UINT32 minor;
    csc::UINT32 build;

    m_pDPIN96->getIC_FW_Rev( major, minor, build );

    CSCSFWVersion currentFirmwVersion ( "IC", major, minor, build );

    CSCSFWVersion minFirmwVersion ( "IC", 1, 2, 3 );

    if ( m_pDPIN96->getVMemDepth ( ) == CSCCardImpBase::VM_32M ) {
	minFirmwVersion.setMajorVer ( 4 );
	minFirmwVersion.setMinorVer ( 2 );
	minFirmwVersion.setBuildVer ( 8 );
    } else {
	minFirmwVersion.setMajorVer ( 3 );
	minFirmwVersion.setMinorVer ( 5 );
	minFirmwVersion.setBuildVer ( 3 );
    }

    return currentFirmwVersion >= minFirmwVersion;
}

/**************************************************************
 *
 *
 */
int
CSCChkTrigger::compareAndDisplayOneResult ( unsigned int  expectedValue,
					    unsigned int  readValue,
					    unsigned int  mask,
                        unsigned int  testID,
                        const char*   comment)
{
    unsigned int adrs = 0;

    int result = m_diagDisplayUtil->compareAndDisplayExpectData ( expectedValue,
								  readValue,
								  adrs,
								  mask,
								  testID,
                                  comment);

//    m_DCInterface->ReportMsrmntResult ( CSC::Diag::keCalDiagPass == result ?
//					keTR_PASSED : keTR_FAILED );

    return result;
}

//----------------------------------------------------------------------------
//
teTaskResult
CSCChkTrigger::chk_sf(unsigned int testID)
{
    teTaskResult overallResult = keTR_PASSED;

    static const unsigned int c_ResetPingValue = 0x01400000;

    static const unsigned int c_PingSF         = 0x00800000;

    //m_diagDisplayUtil->displaySubTitle( "Check SF" );

    //m_diagDisplayUtil->setDataName ("Sf Round Trip Count" );

    m_hdrDisplayedFlag = 0;

    // drive the trigger bus
    enableBKPLtristate(FALSE);

    if (PhxUtils::isPhoenixSystem()) // KRB SPR 133928
        return keTR_ABORTED;

    BPMSpiInterfaceImp* bpmInterfce = m_slot9DibuCardImp->getSpiInterfaceImp ( );

    assert ( bpmInterfce != 0 );

    if ( 0 == bpmInterfce ) return keTR_PASSED;

    m_pDPIN96->writePageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_BRD_LOOP_EN, 0 );

    unsigned int sfEvent = 8;
    for ( unsigned int delay = 0 ; delay < 15; ++delay ) {

	unsigned int expectedData = 0xb + delay;

	bpmInterfce->setEventsOutDelay ( m_uModule, m_uSlot, sfEvent, delay );

	// clear the sf ping value and the SF counters
	m_pDPIN96->writePageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, c_ResetPingValue );

	// fire sf
	m_pDPIN96->writePageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, c_PingSF );

	// wait unitl the sf makes the round trip
	MicroSecDelay::wait ( 1000 );

	csc::UINT32 sfPipeDepth;

	// get the round trip value
	m_pDPIN96->readPageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, sfPipeDepth );

	unsigned int pingRoundTrip = ( sfPipeDepth >> 16 ) & 0x7F;

	if ( CSC::Diag::keCalDiagFail ==
        compareAndDisplayOneResult ( expectedData, pingRoundTrip, 0x7F, testID, "Check SF") ) {
	    overallResult = keTR_FAILED;
	}
    }

    // clear the sf ping value and the SF counters
    m_pDPIN96->writePageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, c_ResetPingValue );

    return overallResult;

}

//----------------------------------------------------------------------------
//
teTaskResult
CSCChkTrigger::chk_pf( unsigned int testID)
{
    teTaskResult overallResult = keTR_PASSED;

    static const unsigned int c_PingPfCmd      = 1 << 28;

    static const unsigned int c_PfPresentBitPos  =  29;
    static const unsigned int c_PfPresentMask    = 1 << c_PfPresentBitPos;

    //m_diagDisplayUtil->displaySubTitle( "Check PF" );

    //m_diagDisplayUtil->setDataName ("Pf Round Trip Present" );

    m_pDPIN96->writePageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_BRD_LOOP_EN, 0x1 );

    m_hdrDisplayedFlag = 0;

    csc::UINT32 initialSfPipeDpthReg = 0;
    m_pDPIN96->readPageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, initialSfPipeDpthReg );

    // clear the PFcmd
    unsigned int data = initialSfPipeDpthReg & ~c_PingPfCmd;
    m_pDPIN96->writePageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, data );

    MicroSecDelay::wait ( 1000 );

    csc::UINT32 sfPipeDepth;
    m_pDPIN96->readPageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, sfPipeDepth );

    unsigned int pfPresentBeforePing = (sfPipeDepth & c_PfPresentMask) >> c_PfPresentBitPos;

    if ( CSC::Diag::keCalDiagFail ==
        compareAndDisplayOneResult ( 0, pfPresentBeforePing, 1, testID, "Check PF Before Ping") ) {
	overallResult = keTR_FAILED;
    }

    // issue the PF ping command
    data = initialSfPipeDpthReg | c_PingPfCmd;
    m_pDPIN96->writePageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, c_PingPfCmd );

    MicroSecDelay::wait ( 1000 );

    m_pDPIN96->readPageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, sfPipeDepth );

    unsigned int pfPresentAfterPing = (sfPipeDepth & c_PfPresentMask) >> c_PfPresentBitPos;

    if ( CSC::Diag::keCalDiagFail ==
        compareAndDisplayOneResult ( 1, pfPresentAfterPing, 1, testID + 10, "Check PF After Ping" ) ) {
	overallResult = keTR_FAILED;
    }
    // clear the PF ping command
    data = initialSfPipeDpthReg | ~c_PingPfCmd;
    m_pDPIN96->writePageDPIN96Reg ( dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, c_PingPfCmd );

    return overallResult;
}

//----------------------------------------------------------------------------
//
teTaskResult CSCChkTrigger::chk_sf_pf(unsigned int &testID)
{
    teTaskResult testResult = keTR_PASSED;

    if ( canCheckSfPf ( ) ) {
        teTaskResult sfResult = chk_sf (testID);
        testID += 10;
        teTaskResult pfResult = chk_pf (testID);
        testID += 10;
	testResult = sfResult == keTR_PASSED ? pfResult : sfResult;
    }

    return testResult;
}

//----------------------------------------------------------------------------
//
teTaskResult CSCChkTrigger::chk_uncond_arm(unsigned int &testID)
{

	teTaskResult 			overallResult = keTR_PASSED;
	int 					iRet;
	teTaskResult 			result;
	UINT 					iTrigger;
	UINT 					start_trig;
	UINT 					end_trig;
	unsigned int 			id_increment;
	PhoenixTriggerRouter	router;

	if (m_pDPIN96->is16MegType())
	{
		start_trig 		= 1;
		end_trig   		= 2;
		id_increment	= 80;
	}
	else
	{
		start_trig 		= 0;
		end_trig   		= 8;
		id_increment 	= 10;
	}

    //SPR 137352 - This accesses TesterBus which requries
    //true slot number
    router.LoopInstTrigger(DiagSupportLib::GetSlotNumber());

	for (iTrigger = 0; iTrigger < 8; iTrigger ++)
	{
		assignInstructions(iTrigger);
 	}

	//***********************************************************************************
	//* The following section is used to test the trigger signal from PE to trigger bus
	//***********************************************************************************
	// Get virtual base channel number of this DPIN96
	unsigned int chan_base = m_pDPIN96->getVPM()->getIO_DiagMapOffset();

	// IC_CH_REG - specify the channel of PE
	m_pDPIN96->writePageDPIN96Reg(0x04, IC_CH_REG, chan_base);
	// PE_LVL_CVA is set to 2.5V
	m_pDPIN96->writePageDPIN96Reg(0x04, PE_LVL_CVA, 0x7000);

	// Initialize VIH and VIL for every channel
	unsigned int allPins = m_pDPIN96->getVPM()->getBoardAll();
	m_pDPIN96->setVIH (allPins, 8, 3);	// VIH = 3V
	m_pDPIN96->setVIL (allPins, 8, 0);	// VIL = 0V

	// Write to BI_EVENT_CSR to enable event use
	m_pDPIN96->writePageDPIN96Reg(0x04, 0x0CC, 0x81);

	// Add 80 uS set up time. -- SPR146190
	MicroSecDelay::wait(80);

	for (unsigned int chan = 0; chan < 96; chan++)
	{
		// IC_CH_REG - specify the channel of PE
		m_pDPIN96->writePageDPIN96Reg(0x04, IC_CH_REG, chan + chan_base);
		// MicroSecDelay::wait(50);

		for (iTrigger = start_trig; iTrigger < end_trig; iTrigger ++)
		{
			// Write BI_IC_EVENT_CNTL to select trigger line between BI and IC
			m_pDPIN96->writePageDPIN96Reg(dpin96::Page_IC_0, BI_IC_EVENT_CNTL, ((0x01 << iTrigger) | 0x0FF000));
			// Write BI_BP_EVENT_CNTL to select trigger line between BI and backplane
			m_pDPIN96->writePageDPIN96Reg(dpin96::Page_IC_0, BI_BP_EVENT_CNTL, ((0x01 << iTrigger) | 0x0FF000));
			// Write to IC_BI_EVENT_OUT_CNTL to enable the trigger line using comp_trigger
    		m_pDPIN96->writePageDPIN96Reg(dpin96::Page_IC_0, IC_BI_EVENT_OUT_CNTL, ((0x00100 << iTrigger) | 0x02));

			// write to IC_TMU_SEL_A, to connect selected channel compare-Hi wire, positive edge is used.
    		m_pDPIN96->writePageDPIN96Reg(dpin96::Page_IC_0, IC_TMU_SEL_A, chan );

			// Clean up IC_SCOP_TP2
			if (!clearRegister())
			{
				overallResult = keTR_FAILED;
    			router.ReleaseLoop();
    			return overallResult;
			}

			// PE_DRV_CNTL - CPU_D & CPU_EN
			m_pDPIN96->writePageDPIN96Reg(0x04, PE_DRV_CNTL, 0x0A);
			// PE_CPU_FORCE
			m_pDPIN96->writePageDPIN96Reg(0x04, PE_CPU_FORCE, 0x0C);

			enableBKPLtristate(FALSE);
			enableTrigger(iTrigger);
			armTrigger(iTrigger);

#			if (DEBUG_ENABLE)
			if ((chan == 5) && (iTrigger == 5))
			{
			}
			else
			{
#			endif 	// DEBUG_ENABLE
			// Create trigger
			m_pDPIN96->writePageDPIN96Reg(0x04, PE_LVL_CVA, 0x000);		// -1.0V
			//MicroSecDelay::wait(50);
			m_pDPIN96->writePageDPIN96Reg(0x04, PE_LVL_CVA, 0x7000);	// +2.5V
#			if (DEBUG_ENABLE)
			}
#			endif 	// DEBUG_ENABLE

			MicroSecDelay::wait(50);

			if (!checkPeToTriggerDone(iTrigger,testID, chan))
			{
				result  = keTR_FAILED;
			}
			else
			{
				result  = keTR_PASSED;
			}
           	testID += id_increment;

			iRet = m_DCInterface->ReportMsrmntResult(result);
			if(iRet == keCMD_STOP)
			{
				overallResult = keTR_ABORTED;
				break;
			}
			else if(iRet == keCMD_MAX_FAIL)
			{
				overallResult = keTR_FAILED;
				break;
			}
			if (result == keTR_FAILED && overallResult == keTR_PASSED)
			{
				overallResult = keTR_FAILED;
			}

			disarmTrigger(iTrigger);
			disableTrigger();
			enableBKPLtristate(TRUE);
 		}
	}

	// Write to BI_EVENT_CSR to disable event use
	m_pDPIN96->writePageDPIN96Reg(0x04, 0x0CC, 0x80);

	//******************************************************************
	//* The following section is used to test the trigger instruction
	//******************************************************************
	for (iTrigger = 0; iTrigger < 8; iTrigger ++)
	{
		if (!clearRegister())
		{
			overallResult = keTR_FAILED;
			break;
		}
		iRet = keCMD_REPEAT_MEASUREMENT;

		while (iRet == keCMD_REPEAT_MEASUREMENT)
		{
			m_pDPIN96->writePageDPIN96Reg(0x04, 0xA00078uL, 0uL);

		    enableBKPLtristate(FALSE);
			enableTrigger(iTrigger);
			armTrigger(iTrigger);
			fireOutputTrigger(iTrigger);
			MicroSecDelay::wait(50);


			if (!checkInstructionsDone(iTrigger,testID, 0))
			{
				result  = keTR_FAILED;
			}
			else
			{
				result  = keTR_PASSED;
			}
            testID += 10;
			disarmTrigger(iTrigger);
			disableTrigger();

			enableBKPLtristate(TRUE);

			iRet = m_DCInterface->ReportMsrmntResult(result);
		}
		if(iRet == keCMD_STOP)
		{
			overallResult = keTR_ABORTED;
			break;
		}
		else if(iRet == keCMD_MAX_FAIL)
		{
			overallResult = keTR_FAILED;
			break;
		}
		if (result == keTR_FAILED && overallResult == keTR_PASSED)
		{
			overallResult = keTR_FAILED;
		}
 	}

    router.ReleaseLoop();
    return overallResult;
}

//----------------------------------------------------------------------------
//
bool CSCChkTrigger::clearRegister()
{
		assert(m_pDPIN96);
		assert(m_DCInterface);

	const csc::UINT32 page = 0x4;				// IC (instrument controller) page
	csc::UINT32 regAddress = getTestRegisterAddress();
	csc::UINT32 data;					// in this register will be read 0x0

	// Clears the register IC_SCOP_TP2, where will be written test data
	m_pDPIN96->writePageDPIN96Reg(page, regAddress, 0x0);		// Writing into the BI_TRG_ADD the calculated regAddress
	m_pDPIN96->readPageDPIN96Reg(page, regAddress, data);

	if (data != 0x0)
	{
		stringstream sout;
		sout << "Writing to or reading from the register IC_SCOP_TP2, address - " << getTestRegisterAddress() << ", failed.";
		m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);

		return FALSE;
	}
	return TRUE;
}

//----------------------------------------------------------------------------
//
bool CSCChkTrigger::checkInstructionsDone(UINT iTrigger, unsigned int testID, unsigned int chan)
{
		assert(m_pDPIN96);

	const csc::UINT32 page = 0x4;					// IC (instrument controller) page
	csc::UINT32 regAddress = getTestRegisterAddress();
	csc::UINT32 data;								// in this register will be read m_test_data

	m_pDPIN96->readPageDPIN96Reg(page, regAddress, data);

	/*if (data != m_test_data)
	{
		dlog_btest(regAddress, data, m_test_data);
		return FALSE;
	}
	dlog_btest(regAddress, data, m_test_data);
	return TRUE;*/
    char comment1[50] = "";
    sprintf(comment1, "Check Instructions for Trigger %u ",  iTrigger);  
    return dlog_btest(regAddress, data, m_test_data, testID, comment1, chan);
}

bool CSCChkTrigger::checkPeToTriggerDone(UINT iTrigger, unsigned int testID, unsigned int chan)
{
		assert(m_pDPIN96);

	const csc::UINT32 page = 0x4;					// IC (instrument controller) page
	csc::UINT32 regAddress = getTestRegisterAddress();
	csc::UINT32 data;								// in this register will be read m_test_data

	m_pDPIN96->readPageDPIN96Reg(page, regAddress, data);

    char comment1[128] = "";
    sprintf(comment1, "Check trigger from channel %u to trigger %u", chan, iTrigger);  
    return dlog_btest(regAddress, data, m_test_data, testID, comment1, chan);
}


//----------------------------------------------------------------------------
//
void CSCChkTrigger::assignInstructions(UINT iTrigger)
{
		assert(m_pDPIN96);

	const csc::UINT32 page = 0x4;				// IC (instrument controller) page
	csc::UINT32 regAddress = getTestRegisterAddress();

	// Address calculation

	regAddress >>= 2;							// Shifting 2 bits right
	const csc::UINT32 d20mask = 0x1fffff;
	regAddress &= d20mask;						// masking off (zeroing) everything higher than bit D20

//	regAddress |= 0x48400000;

//	const csc::UINT32 d22d23mask = 0x400000;	// filling bits D22-23 with the chip ID (chip ID == 1)
//	regAddress |= d22d23mask;

	const csc::UINT32 d27d29mask = 0x08000000;	// filling bits D27-29 with the chip type (chip type == 1 (instrument controller))
	regAddress |= d27d29mask;

	const csc::UINT32 d30mask = 0x40000000;		// D30 to '1' to enable this instruction
	regAddress |= d30mask;

//	const csc::UINT32 d31mask = 0x00000000;		// D31 to '1' to continue to the next this instruction
//	regAddress |= d31mask;

//	regAddress = 0x4808001E;	//chip ID = 0
	//0x4848001E  chip ID = 1

	const csc::UINT32 reg_BI_TRG_ADD_addr = 0x0800 + iTrigger * 4 * 0x20;
	m_pDPIN96->writePageDPIN96Reg(page, reg_BI_TRG_ADD_addr, regAddress);		// Writing into the BI_TRG_ADD the calculated regAddress

	const csc::UINT32 reg_BI_TRG_DAT_addr = 0x0400 + iTrigger * 4 * 0x20;
	m_pDPIN96->writePageDPIN96Reg(page, reg_BI_TRG_DAT_addr, m_test_data);	// Writing into the BI_TRG_DAT m_test_data
}

//----------------------------------------------------------------------------
//
void CSCChkTrigger::enableBKPLtristate(bool bEnable)
{
    assert(m_pDPIN96);

    if (bEnable){
	if ( false == m_starBus ) m_pDPIN96->disableTrigOut ( );    // enable tristate
    } else{
	m_pDPIN96->enableTrigOut ( );    // disable tristate, drive the trigger bus
    }
}

//----------------------------------------------------------------------------
//
void CSCChkTrigger::enableTrigger(UINT iTrigger)
{
		assert(m_pDPIN96);

	const csc::UINT32 reg_BI_TRG_BKPL_addr = 0x0148;
	const csc::UINT32 reg_BI_TRG_BKPL_data = 0x030 + iTrigger;

	m_pDPIN96->writeDPIN96RegLow(reg_BI_TRG_BKPL_addr, reg_BI_TRG_BKPL_data);
}

//----------------------------------------------------------------------------
//
void CSCChkTrigger::disableTrigger()
{
		assert(m_pDPIN96);

	const csc::UINT32 reg_BI_TRG_BKPL_addr = 0x0148;
	const csc::UINT32 reg_BI_TRG_BKPL_data = 0x20;

	m_pDPIN96->writeDPIN96RegLow(reg_BI_TRG_BKPL_addr, reg_BI_TRG_BKPL_data);
}

//----------------------------------------------------------------------------
//
void CSCChkTrigger::armTrigger(UINT iTrigger)
{
		assert(m_pDPIN96);

	const csc::UINT32 reg_BI_TRG_ARM_addr = 0x00A0 + iTrigger * 4;// * 0x20;
	const csc::UINT32 reg_BI_TRG_ARM_data = 0x030;

	m_pDPIN96->writeDPIN96RegLow(reg_BI_TRG_ARM_addr, reg_BI_TRG_ARM_data);
}

//----------------------------------------------------------------------------
//
void CSCChkTrigger::disarmTrigger(UINT iTrigger)
{
		assert(m_pDPIN96);

	const csc::UINT32 reg_BI_TRG_ARM_addr = 0x00A0 + iTrigger * 4;// * 0x20;
	const csc::UINT32 reg_BI_TRG_ARM_data = 0x000;

	m_pDPIN96->writeDPIN96RegLow(reg_BI_TRG_ARM_addr, reg_BI_TRG_ARM_data);
}


//----------------------------------------------------------------------------
//
void CSCChkTrigger::fireOutputTrigger(UINT iTrigger)
{
		assert(m_pDPIN96);

	const csc::UINT32 reg_BI_TRG_BKPL_addr = 0x0148;
	const csc::UINT32 reg_BI_TRG_BKPL_data = 0x070 + iTrigger;

	m_pDPIN96->writeDPIN96RegLow(reg_BI_TRG_BKPL_addr, reg_BI_TRG_BKPL_data);
}

//----------------------------------------------------------------------------
//
bool CSCChkTrigger::dlog_btest(UINT addr, UINT act, UINT exp, unsigned int testID, const char *comment1, unsigned int chan)
{
  assert(m_DCInterface);

  /*static BOOL only_once = FALSE;
  static BOOL show_pass = FALSE;
  stringstream sout;
  teDcLogLevel logLevel;

  if (!only_once) {
     only_once = TRUE;
     show_pass = (getenv("NOPASS") == NULL);
  }*/

  char comment2[50] = "";
  sprintf(comment2, " Address 0x%x", addr); 

  bool pass = m_DCInterface->m_dlog->DLog(
      testID,
      comment1,
      act,
      exp,
      exp,
      U_HEX32,
      comment2,
      DiagSupportLib::GetSlotNumber(),
      chan
      );

/*  if ((show_pass) || (act != exp)) {

     sout << getSlot() << "  ";
     sout << hex;
     sout << addr << "  " << act << "  " << exp << "  ";

     if (act == exp)
     {
          sout << "PASS";
          logLevel = keDCLOG_PASS;
     }
     else
     {
          sout << "**FAIL**";
          logLevel = keDCLOG_FAIL;
     }

     sout << endl << dec;

     m_DCInterface->LogMessage(1,sout);
  }*/
  return pass;
}

