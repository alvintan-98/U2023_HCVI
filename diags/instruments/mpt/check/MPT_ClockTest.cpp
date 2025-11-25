/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_ClockTest.cpp
//
// Purpose: Contains MPT Basic Clock Test implementaion.  
//
// Description:  This test will verify the path of TXCK, ATXCK, and RXCK
//   from the referencd clock divider to the PEICs.
//     
//
// History:
//          8/26/2013  Mike Bruno  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>
#include "MPT_CheckerSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "MPT_Check_TestID_Registry.h"    // for MPT_ck_Registry
#include "MPT_ClockTest.h"                // class definition.
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "SYSTEMDiag.h"                                         // for UTL_SYSTEMDIAG

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    typedef enum {
	txCkPath = 0,
	atxCkPath = 1,
	rxCkPath = 2
    } clockPaths;

    bool simMode =  UTL::UTL_SYSTEMDIAG::IsSimulationMode();
};

void MPT_ClockTest::TaskSetup(const utl_IPinML& iPins)
{
    // ========== Begin pin group creation ==========

    //The following instrument channels correspond to ports that
    //need to be tested:
    //   TX      =  0, 12, 24, 36, 48, 60, 72
    //   TX Port =  0,  1,  2,  3,  4,  5,  6
    //
    //   ATX      =  10, 22, 34, 46, 58, 70, 82
    //   ATX Port =   0,  1,  2,  3,  4,  5,  6,
    //
    //   RX      =  0, 12, 24, 36, 48, 60, 72
    //   RX Port =  0,  1,  2,  3,  4,  5,  6
    //
    //Iterate over the IPinML to build a sub-groups
    std::set<int> chSlotSet;
    int chNum, slot;

    for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
    {
	//Populate rsrc from iPins
	const Core::ResourceItem &rsrc(tempIter->GetTesterBusResourceItem());
	slot = rsrc.getSlotId();
	chNum = rsrc.getInstrRelativeId();

	//Shift slot to upper 16 bits so our set contains slot | channel in UPPER | LOWER 16 bits
	int slotGrpNum = (slot << 16) | (chNum);

	if (chSlotSet.find(slotGrpNum) == chSlotSet.end())
	{
	    // we don't want to add the channel if it has been added before
	    PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
	    if (tempPinM.ValidPin())
	    {
		if ((chNum % 12) == 0)
		{
		    fpgaPortsTX_PinMl += tempPinM;
		    fpgaPortsRX_PinMl += tempPinM;
		}
		if ((chNum % 12) == 10)
		{ fpgaPortsATX_PinMl += tempPinM; }
	    }
	}
    }  //end pin group setup loop

    fpgaPortsTX_Pins = UTL_GetInternalPinML(fpgaPortsTX_PinMl);
    fpgaPortsATX_Pins = UTL_GetInternalPinML(fpgaPortsATX_PinMl);
    fpgaPortsRX_Pins = UTL_GetInternalPinML(fpgaPortsRX_PinMl);

    if (0)  //debugPrint())
    {
	for (utl_IPinMLIter tempIter (fpgaPortsTX_Pins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    const Core::ResourceItem &rsrc(tempIter->GetTesterBusResourceItem());
	    slot = rsrc.getSlotId();
	    chNum = rsrc.getInstrRelativeId();
	    printf("MPT_TCalBase::TaskSetup -- added TX pin %d\n", chNum); 
	}

	for (utl_IPinMLIter tempIter (fpgaPortsATX_Pins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    const Core::ResourceItem &rsrc(tempIter->GetTesterBusResourceItem());
	    slot = rsrc.getSlotId();
	    chNum = rsrc.getInstrRelativeId();
	    printf("MPT_TCalBase::TaskSetup -- added ATX pin %d\n", chNum); 
	}

	for (utl_IPinMLIter tempIter (fpgaPortsRX_Pins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    const Core::ResourceItem &rsrc(tempIter->GetTesterBusResourceItem());
	    slot = rsrc.getSlotId();
	    chNum = rsrc.getInstrRelativeId();
	    printf("MPT_TCalBase::TaskSetup -- added RX pin %d\n", chNum); 
	}
    }
}  //::initPinGroups

void MPT_ClockTest::checkClockConnections(const utl_IPinML& iPins, int vernType)
{
    signed int wrDat = 0;
    char dlogMsg[256];
    signed int testID = 0;

    //Set here and use for the whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Stuff rsrc object with pins  
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    char ckName[32];
    if (vernType == txCkPath)
	snprintf(ckName, sizeof(ckName), "TX");
    else if (vernType == atxCkPath)
    {
	testID = 1000;
	snprintf(ckName, sizeof(ckName), "ATX");
    }
    else
    {
	testID = 2000;
	snprintf(ckName, sizeof(ckName), "RX");
    }

    //
    //The first part of this test uses the clocks running at full rate (1066MHz) and sees
    //if it can clock through a solid 1 or solid 0.
    //

    //Loop on all slots - setup path and write initial vernier values
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());

	wrDat =  PE_CH_DA_PATH_CTL_SEL_FD_DA_WE | PE_CH_DA_PATH_CTL_HIZ_MD_WE | PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE;
	if (vernType != rxCkPath)
    { wrDat |=  PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE; }
	else
    { wrDat |=   PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE; }
    
	reg.write(PE_CH_DA_PATH_CTL, wrDat);

	wrDat = PE_CH_CMP_PATH_CTL_SP_CA_WE | PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE |
		PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE | PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE| PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE;  // 


	if (vernType == rxCkPath)
	    //Select SYNC data (uses RX CK)
	{ wrDat |= PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE; }
	else
	{ wrDat |= PE_CH_CMP_PATH_CTL_SEL_CA_DIAG | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE; }

	reg.write(PE_CH_CMP_PATH_CTL, wrDat);

	reg.write(PE_TX_FRC_MODE, 1);  //enable TX force mode
	reg.write(PE_TXEN_FRC, 1);     //driver enabled
 	reg.write(PE_TX_FRC, 0);     //drive LO

	//Set max fail count window
	reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_BASE_CNT_WE | PE_CAL_FAIL_CNT_BASE_CNT);

    }  //Slot iterator

    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	int slotNum = rsrcItr.getSlotId();
	int chanNum = rsrcItr.getInstrRelativeId();
	int modChan = chanNum % 12;  //LTXC::MAX_CHANNELS_PER_PORT_MP1;
	int ckPins = 1 << modChan;

	Core::HWContext::ResourcePusher slotPush(hwc, *rsrcItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());

	if (vernType != rxCkPath)
	    reg.write(PE_TX_FRC, 1);     //drive TX data HI
	else
	    //drive CMP data HI
	    reg.write(PE_CH_CMP_PATH_CTL, PE_CH_CMP_PATH_CTL_SP_CA | PE_CH_CMP_PATH_CTL_SP_CA_WE);

	//Select 0/1 counting mode
	//Enable fails for pin being checked
	reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL_WE | ((ckPins & PE_CAL_CTL_CH_EN) | PE_CAL_CTL_CH_EN_WE));

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(100); }

	//Start fail counter
	reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_CNT_EN);

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(100); }

	signed int rdVal = (simMode) ? 1024 : (reg.read(PE_CAL_FAIL_CNT) & PE_CAL_FAIL_CNT_FAIL_CNT) >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET;

	snprintf(dlogMsg, sizeof(dlogMsg), "%s - check clock static HI data", ckName);
	DCV::GenericDlog::DLog(testID,          //const int testID
			       slotNum,   chanNum,
			       rdVal,     //value
			       1024,      //expected
			       1024,      //loLimit
			       1024,      //hiLimit
			       DCV::DLOG_SCALE_NONE,
			       DCV::DLOG_UNIT_INT,   //HEX16,
			       dlogMsg, 0);

	if (vernType != rxCkPath)
	    reg.write(PE_TX_FRC, 0);     //drive TX data LO
	else
	    //drive CMP data LO
	    reg.write(PE_CH_CMP_PATH_CTL, PE_CH_CMP_PATH_CTL_SP_CA_WE);

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(100); }

	//Start fail counter
	reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_CNT_EN);

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(100); }

	rdVal = (simMode) ? 0 : (reg.read(PE_CAL_FAIL_CNT) & PE_CAL_FAIL_CNT_FAIL_CNT) >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET;

	snprintf(dlogMsg, sizeof(dlogMsg), "%s - check static LO data", ckName);
	DCV::GenericDlog::DLog(testID + 100,          //const int testID
			       slotNum,   chanNum,
			       rdVal,     //value
			       0,      //expected
			       0,      //loLimit
			       0,      //hiLimit
			       DCV::DLOG_SCALE_NONE,
			       DCV::DLOG_UNIT_INT,   //HEX16,
			       dlogMsg, 0);


    }  //Resource loop

    //
    //The next part of this test uses the clocks running at 1/4 rate and sends the
    //clocks straight through to the MPAT counter where we expect to see a 50%
    //distribution of 1s and 0s because the clock that is used to drive the sampler
    //(sequencer clock) is still running at full rate, i.e. we're over-sampling.
    //

    testID += 200;

    //Loop on all slots - setup path and write initial vernier values
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());

	reg.write(RATE_CLKDIV, 0x32000);  //RX div 64
	reg.write(RATE_CLKDIV, 0x32001);  //TX div 64
	reg.write(RATE_CLKDIV, 0x32002);  //TX div 64

	wrDat = PE_CH_CMP_PATH_CTL_SP_CA_WE |   //0x00
	    PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE | //0x10
	    PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE | //0x20
	    PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG | PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE |  //0x40
	    PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE;  //0x200

	if (vernType != rxCkPath)
	{
	    wrDat |=  PE_CH_CMP_PATH_CTL_SEL_DIAG_CK | PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE;  //0x4000
	}


	reg.write(PE_CH_CMP_PATH_CTL, wrDat);

	//Set max fail count window
	reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_BASE_CNT_WE | PE_CAL_FAIL_CNT_BASE_CNT);
    }  //Slot iterator

    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	int slotNum = rsrcItr.getSlotId();
	int chanNum = rsrcItr.getInstrRelativeId();
	int modChan = chanNum % 12;  //LTXC::MAX_CHANNELS_PER_PORT_MP1;
	int ckPins = 1 << modChan;

	Core::HWContext::ResourcePusher slotPush(hwc, *rsrcItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());

	if (vernType != rxCkPath)
	    reg.write(PE_TX_FRC, 1);     //drive TX data HI
	else
	    //drive CMP data HI
	    reg.write(PE_CH_CMP_PATH_CTL, PE_CH_CMP_PATH_CTL_SP_CA | PE_CH_CMP_PATH_CTL_SP_CA_WE | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE);

	//Enable fails for pin being checked
	reg.write(PE_CAL_CTL, (ckPins & PE_CAL_CTL_CH_EN) | PE_CAL_CTL_CH_EN_WE);

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(100); }

	//Start fail counter
	reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_CNT_EN);

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(100); }

	signed int rdVal = (simMode) ? 512 : (reg.read(PE_CAL_FAIL_CNT) & PE_CAL_FAIL_CNT_FAIL_CNT) >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET;

	snprintf(dlogMsg, sizeof(dlogMsg), "%s - check direct clock measure", ckName);
	DCV::GenericDlog::DLog(testID,          //const int testID
			       slotNum,   chanNum,
			       rdVal,    //value
			       512,      //expected
			       488,      //loLimit
			       536,      //hiLimit
			       DCV::DLOG_SCALE_NONE,
			       DCV::DLOG_UNIT_INT,   //HEX16,
			       dlogMsg, 0);

    }  //resource loop
}  //MPT_ClockTest::checkClockConnections

void MPT_ClockTest::checkTrefConnections(const utl_IPinML& iPins)
{
    //Set here and use for the whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Stuff rsrc object with pins  
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    //Loop on all slots - setup path and write initial vernier values
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());

	unsigned dat = 0x00003;
	reg.write(TGEN_MOON_REF50_CNT, (TGEN_MOON_REF50_CNT_CVAL_WE | dat));  //Set up TREF to 25MHz
	reg.write(TGEN_MOON_TREF_CNT,  dat);  //Set up TREF to 25MHz
	reg.write(TREF_CTL, TREF_CTL_SEL_WE | TREF_CTL_XDLY_WE);      //Select TREF based on VAR200
	reg.write(TGEN_CTL, TGEN_CTL_TREF_SEL_WE | 0);  //Select TREF timing delay for Clk100
	reg.write(CLKDIV_CTL, CLKDIV_CTL_VAR200_SYNC);    //Issue VAR200_SYNC
	if (!simMode);
	{ Cosmos::MicroSecDelay::wait(10000); }  //10mS

	//Set max fail count window
	reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_BASE_CNT_WE | PE_CAL_FAIL_CNT_BASE_CNT);

	signed int wrDat = PE_CH_CMP_PATH_CTL_SP_CA_WE   | PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE ;

	//Enable pass-through of TREF
	wrDat |= (PE_CH_CMP_PATH_CTL_SEL_CA_DIAG | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE | PE_CH_CMP_PATH_CTL_SEL_PE_DIAG |PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE);

	reg.write(PE_CH_CMP_PATH_CTL, wrDat);


    }  //Slot iterator

    char dlogMsg[256];
    signed int testID = 3000;

    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	int slotNum = rsrcItr.getSlotId();
	int chanNum = rsrcItr.getInstrRelativeId();
	int modChan = chanNum % 12;  //LTXC::MAX_CHANNELS_PER_PORT_MP1;
	int ckPins = 1 << modChan;

	Core::HWContext::ResourcePusher slotPush(hwc, *rsrcItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());

	//Enable fails for pin being checked
	reg.write(PE_CAL_CTL, (ckPins & PE_CAL_CTL_CH_EN) | PE_CAL_CTL_CH_EN_WE);

	if (!simMode);
	{ Cosmos::MicroSecDelay::wait(100); }

	//Start fail counter
	reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_CNT_EN);

	if (!simMode);
	{ Cosmos::MicroSecDelay::wait(100); }

	signed int rdVal = (simMode) ? 512 : (reg.read(PE_CAL_FAIL_CNT) & PE_CAL_FAIL_CNT_FAIL_CNT) >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET;

	snprintf(dlogMsg, sizeof(dlogMsg), "TREF - check direct clock measure");
	DCV::GenericDlog::DLog(testID,          //const int testID
			       slotNum,   chanNum,
			       rdVal,     //value
			       512,      //expected
			       488,      //loLimit
			       536,      //hiLimit
			       DCV::DLOG_SCALE_NONE,
			       DCV::DLOG_UNIT_INT,   //HEX16,
			       dlogMsg, 0);


    }
}  //MPT_ClockTest::checkTrefConnections


LTXC::DCVAPI::DiagStatus MPT_ClockTest::Execute(const utl_IPinML& iPins)
{
    //Set here and use for the whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Clock Connection Chk");

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    // call the MP1DiagPatternLoader::setPeriod() instead of UTL DIGITAL_DIAG
    // to avoid utl_IPinML->PinML->utl_IPinML->Resource conversion.
    // OK to use MP1DiagPatternLoader since this code is for MP1 only.
    // MP1DiagPatternLoader::setPeriod() handles all the digital events registration.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);
    MP1DiagPatternLoader::instance()->setPeriod(hwc, 937.5e-12);;  //UI of 937.5pS or 1066MHz sequencer period
    MP1SetPeriod::instance()->setCalibrationProgram(false);

    signed int wrDat = 0x10000;  //full rate
    //long wrDat = 0x30800;  //Set up div 16
    //long wtDat = 0x32000;  //Set up div 64

    //Loop on all slots - setup path and write initial vernier values
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());

	//Enable clocks and set up clock dividers
	reg.write(RATE_CLKDIV, wrDat);      //RX
	reg.write(RATE_CLKDIV, wrDat + 1);  //TX 
	reg.write(RATE_CLKDIV, wrDat + 2);  //TX 
	reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);  // re-sync clock divider
    }

    checkClockConnections(fpgaPortsTX_Pins, txCkPath);
    checkClockConnections(fpgaPortsATX_Pins, atxCkPath);
    checkClockConnections(fpgaPortsRX_Pins, rxCkPath);
    checkTrefConnections(fpgaPortsTX_Pins);
    return DCVAPI::DIAGSTATUS_FAIL;	// Return 0 to satisfy compiler, not used for pass/fail status
}

//----------------------------------------------------------

void MPT_ClockTest::TaskCleanup(const utl_IPinML& iPins)
{

  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());  //Used for register access
  
  //Loop on all slots
  for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
      Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
      reg.setResource(hwc.getResource());  //Set reg to current resource
      unsigned data =  PE_CH_DA_PATH_CTL_SEL_FD_DA | PE_CH_DA_PATH_CTL_SEL_FD_DA_WE |
        0                            | PE_CH_DA_PATH_CTL_HIZ_MD_WE |
        PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE ;
      reg.write(PE_CH_DA_PATH_CTL, data);
      data = PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT  | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE |
             PE_CH_CMP_PATH_CTL_SEL_CA_SRC      | PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE |
             0                                  | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE |
             0                                  | PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE ;
      reg.write(PE_CH_CMP_PATH_CTL, data);
      reg.write(PE_TX_FRC_MODE, 0);  //Restore: Select Sequencer pattern data to drive the Tx and TxEn (Normal mode), 

      unsigned dat = 999;
      reg.write(TGEN_MOON_REF50_CNT, (TGEN_MOON_REF50_CNT_CVAL_WE | dat));
      reg.write(TGEN_MOON_TREF_CNT,  dat); 
      reg.write(TREF_CTL, 0x0);
#if 0
      reg.write(CLKDIV_CTL, CLKDIV_CTL_VAR200_SYNC);
      hwc.usDelay() |= reg.getTag(1000).get();
      hwc.usDelay().wait();  // wait for delay to complete
      reg.write(CLKDIV_CTL, CLKDIV_CTL_FIX200_SYNC);
      hwc.usDelay() |= reg.getTag(1000).get();
      hwc.usDelay().wait();
#endif
      reg.write(PE_CAL_CTL, 0x0);    // per-pin
      // Restore TX and RX clock dividers to full rate.  Then re-sync.
      unsigned wrDat = 0x10000;
      reg.write(RATE_CLKDIV, wrDat | 0);  //RX
      reg.write(RATE_CLKDIV, wrDat | 1);  //TX right
      reg.write(RATE_CLKDIV, wrDat | 2);  //TX left
      reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);
      hwc.usDelay() |= reg.getTag(1000).get();
      hwc.usDelay().wait();
#if 0
      //========================
      // Full Reset of Instrument
      //========================
      {
        int thisSlot = slotItr.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable()
                                                   .getInstrument(thisSlot));
        instr->fullReset(hwc); // It calls the full reset routine for MP1
      }
      TIME.Wait(1);  //1s delay
#endif

    }

}

//----------------------------------------------------------
