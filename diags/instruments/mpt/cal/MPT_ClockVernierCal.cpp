//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012-2014 by LTX-Credence, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module:  MPT_ClockVernierCal.cpp
// Description:  Implementation of the class for the MP1 board vernier calibration.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "MPT_ClockVernierCal.h"  //class definition.
#include "instruments/mpt/cal/MPT_CalSupport.h"

// These header files include various API's useful for diagnostics.

#include "manager/ThreadInfo.h"  //LTXC::Core::TesterBus::ThreadInfo

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry

#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "common/MPT_CalfileTask.h"
#include "testerbus/manager/TesterBusIf.h"                      // for TesterBusIf
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter

using namespace DCV;  //for DLOG

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    //    const signed int HALF_FAIL_MIN = HALF_FAIL - 7;
    //    const signed int HALF_FAIL_MAX = HALF_FAIL + 7;

    enum { search_ClkDly = 0, search_Phaser, search_MAX };
    enum { invalid_SrchRsrc = -1, failCntrNotDone = -2, noEdgeFound = -3 };

    double ckVernCalLsbLowLim = 0;
    double ckVernCalLsbHiLim = 0;
    bool ckVernCalMeasDelta = false;

    enum
    {
	mptVernTxClk = 0,
	mptVernAltTxClk = 1,
	mptVernRxClk = 2,
	NUM_MPT_CLK_VERNS
    };

    const signed int CLKVERN_DEBUG_TREF  = 0x1;
    const signed int CLKVERN_DEBUG_DDS_COARSE  = 0x2;
    const signed int CLKVERN_DEBUG_DDS_FINE  = 0x4;
    const signed int CLKVERN_DEBUG_CLKVERN  = 0x8;

    const signed int CLKVERN_DEBUG_DDS_EXP  = 0x10;

    const signed int CLKVERN_DEBUG_SETUP  = 0x100;  //256
};

MPT_ClkVernCalCoarse::MPT_ClkVernCalCoarse()
{ debugEnable = false; };

//
//calClockVernCoarse
//This uses the TREF as the data source to do a coarse calibrattion of
//the MPT clock verniers.
//
//NOTE: This function expects a pin list containing one pin per port
//
//Setup:
// 1) Set rate clock to 800MHz
// 2) Set up TREF to produce 12.5MHz, running off of the VAR200 clock
// 3) Set up TXCK to run at 12.5MHz (div 64)
//
//Cal:
// 1) Set the clock vernier to a binary value of 100pS and get the initial
//   'fail' counts for all ports from the MPAT
// 2) Search forward using the internal TREF delay (5nS LSB) until the first
//    port changes state,  i.e. all 1s to all 0s or vice-versa.  NOTE: There
//    doesn't seem to any way to predict what the inintial phase alignment
//    between TXCK and TREF, hence the ambiguity of what to expect in terms
//    of clocked data.
// 3) Make sure all ports have changed state by getting the current 'fail'
//    counts and comparing them to the original.
// 4) Search forward using the DDS phase until a 50% fail density is seen
//    on all ports.
// 5) Search bacwards using the DDS phase, this time using the LSB of the
//    DDS phase, until a 50% fail density is achieved.  This search is done
//    on a per-port basis and the DDS phase seetting is saved for each port.
// 6) On a per-port basis change the DDS phase by a known value, currently 3.75nS,
//    and search for TREF using the clock vernier, reading back the fail count from
//    the MPAT,  until a 50% fail density is achieved.
// 7) Calculate the difference from phase delay in step 6 above that the
//    clock venier had to move to find the delayed TREF and use it to calculate
//    the vernier gain.
//
//NOTE: All three TX/RX clock verniers as well as the TREF vernier
//      have 9-bit values with a 5pS LSB for a total span of 5.115nS
//      There is currently no calibration of the TREF vernier
//
LTXC::DCVAPI::DiagStatus MPT_ClkVernCalCoarse::calClockVernCoarse(const utl_IPinML& iPins, int vernType)
{
    signed int testID = vernType * 1000;
    int portNum;
    char dlogMsg[256];
    const signed int initClkVernVal = 0x14;  //20 * 5pS = 100pS
    unsigned int clkVernReg = 0;
    std::string clkVernName = "";

//    const signed int HALF_FAIL_MIN = (simMode) ? MPAT_HALF_FAIL - 15 : MPAT_HALF_FAIL - 5;
//    const signed int HALF_FAIL_MAX = (simMode) ? MPAT_HALF_FAIL + 15 : MPAT_HALF_FAIL + 5;

    //This map holds the clock venier cal info where the key is the
    //slot number and the internal key used by MPT_pinGroupInfo is
    //the group within the slot (channel / 12)
    typedef map < int, MPT_pinGroupInfo > locVernInfo;
    locVernInfo::iterator vernInfoItr;
    locVernInfo clkVernInfo;

    bool allDone;
    int tryNum = 0;
    int calPins = 0;
    int modChan;
    signed int ddsPhaseOffset, initPhaseOffset;
    signed int zeroCnt = 0, oneCnt = 0;

    ddsPhaseOffset = initPhaseOffset = 0x1000;

    switch (vernType)
    {
    case mptVernTxClk:
	clkVernReg = TX_CLK_DIV_OS;
	clkVernName = "TX_CK";
	break;
    case mptVernAltTxClk:
	clkVernReg = TX_CLK_DIV_OS;
	clkVernName = "ALT_TX_CK";
	break;
    case mptVernRxClk:
	clkVernReg = RX_CLK_DIV_OS;
	clkVernName = "RX_CK";
	break;
    }

//    printf("   Calibrating %s\n", clkVernName.c_str());

    //Set here and use for the whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Stuff rsrc object with pins  
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    reg.setResource(rsrc);  //hwc.getResource());

    //Reset DDS phase offset word
    setDdsPhaseOffset(reg, 0);

    //Set DDS phase offset word to 0x1000 or 90deg phase shift (20nS at 12.5MHz)
    setDdsPhaseOffset(reg, initPhaseOffset);

    //setMuxPath(m_chan, INTERN_LOOP, DRIVE_SYNC, COMP_ASYNC);
    //Set TX/RX clock vernier to inital value of of 100pS
    reg.write(clkVernReg, initClkVernVal);

    //Set internal TREF vernier to 0 delay
    writeTrefVern(reg, mptVernTRefInt50, 0);

    //Set external TREF vernier to inital value
    writeTrefVern(reg, mptVernTRefExt50, 0);

    //Set maximum fail count window for MPAT
    setMpatFailCntWind(reg, PE_CAL_FAIL_CNT_BASE_CNT >> PE_CAL_FAIL_CNT_BASE_CNT_OFFSET);

    reg.write(PE_DRV_CTL, PE_DRV_CTL_DIG_CON | PE_DRV_CTL_DIG_CON_WE);  //enable write to drive path control register

    reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL_WE);  //Select 1/0 RX logging mode

    //Select TREF as data input
    signed int wrDat = PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE;  //PE_CH_DA_PATH_CTL_WE_ALL;

    if (vernType != mptVernRxClk)
	//Select synchronous TX data path
	wrDat |=  PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
	    (3 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET) | PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE;
    else
	//Select asynchronous TX data path
	wrDat |= PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE | (3 << PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_OFFSET) |
	    PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE;

    reg.write(PE_CH_DA_PATH_CTL, wrDat);

    wrDat = PE_CH_CMP_PATH_CTL_SEL_CA_DIAG | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE;

    if (vernType == mptVernRxClk)
	//Select synchronous compare data (uses RX CK), diag path, disable CMP FD vernier
	wrDat |= (PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE |
		  PE_CH_CMP_PATH_CTL_SEL_CA_WE | PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE | PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE);
    else
	//Select asynchronous compare path with direct pattern data
	wrDat |= (PE_CH_CMP_PATH_CTL_SEL_ALT_CA | PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE);

    reg.write(PE_CH_CMP_PATH_CTL, wrDat);

    selectTRefSource(reg, mptTrefSrc50);

    //Set MOON counter to 7, i.e. 12.5MHz with 800MHz rate clock (3 = 25MHz)
    wrDat = TGEN_MOON_REF50_CNT_CVAL_WE | (7 << TGEN_MOON_REF50_CNT_CVAL_OFFSET);
    reg.write(TGEN_MOON_REF50_CNT, wrDat);  //Set CLKREF50 MOON counter
    reg.write(TGEN_MOON_TREF_CNT, wrDat);

    reg.write(TX_CLK_DIV_OS, initClkVernVal);
    reg.write(RX_CLK_DIV_OS, initClkVernVal);
    reg.write(RX_PE_CLK_DLY_ADJ, 0);

    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	m_slot = rsrcItr.getSlotId();
	m_chan = rsrcItr.getInstrRelativeId();
	portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

	//Init temporary data
	clkVernInfo[m_slot].clkDly[portNum] = initClkVernVal;
 	clkVernInfo[m_slot].clkDlyTref[portNum] = 0;
	clkVernInfo[m_slot].clkDlyDds[portNum] = 0;
	clkVernInfo[m_slot].failCnt[portNum] = 0;
	clkVernInfo[m_slot].dlogDone[portNum] = false;

	reg.setResource(*rsrcItr);  //hwc.getResource());
	switch (vernType)
	{
	case mptVernTxClk:
	case mptVernAltTxClk:
	    reg.write(TX_PE_CLK_DLY_ADJ, 0);
	    break;
	case mptVernRxClk:
	    reg.write(RX_PE_CLK_DLY_ADJ, 0);
	    break;
	}
    }

    signed int trefDly = 0;
    signed int simFailCnt = 0;

    //
    //Step 1
    //    Take initial fail counts for all groups
    //

    //Loop on all resources and set up the fail count masks
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	m_chan = rsrcItr.getInstrRelativeId();
	modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	calPins = 1 << modChan;  //Use to select fail logging channel

	reg.setResource(*rsrcItr);  //hwc.getResource());
 
	setMpatFailCntPins(reg, calPins);
    }

    //Loop on all resources and obtain the initial fail count
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	m_slot = rsrcItr.getSlotId();
	m_chan = rsrcItr.getInstrRelativeId();
	portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
//	modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;

	reg.setResource(*rsrcItr);
 
	clkVernInfo[m_slot].initFailCnt[portNum] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, simFailCnt);  //readMpatFailCnt(reg, simFailCnt + (portNum * 10));

	if (debugPrint() & CLKVERN_DEBUG_TREF)
	{
	    snprintf(dlogMsg, sizeof(dlogMsg),
		     "DEBUG -- Initial fail count for %s vernier, slot %d, channel %d, group %d = %d at TXCK vernier = 0x%X, TREF vernier = 0x%X\n",
		     clkVernName.c_str(),
		     m_slot, m_chan, portNum,
		     clkVernInfo[m_slot].initFailCnt[portNum],
		     clkVernInfo[m_slot].clkDly[portNum],
		     clkVernInfo[m_slot].clkDlyTref[portNum]);
	    DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
	}
    }  //Resource loop

    //
    //Step 2
    //    Move TREF internal delay (5nS LSB) until a change is seen in the state of each port.
    //    This is done in the first pin only of every port
    //

    std::map<int, bool> portDone;

    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	m_chan = (*rsrcItr).getInstrRelativeId();
	portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	portDone[portNum] = false;
    }

    tryNum = 0;
    do
    {
	allDone = true;
	simFailCnt = tryNum * 15;

	//Loop on all resources at the current TREF delay and get the fail count for ports that aren't done.
	for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    reg.setResource(*rsrcItr);

	    m_slot = (*rsrcItr).getSlotId();
	    m_chan = (*rsrcItr).getInstrRelativeId();
	    portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;

  	    if ((trefDly > 0x1F) && (!portDone[portNum]))
	    {
		//Delay is out of range.
		snprintf(dlogMsg, sizeof(dlogMsg), "%s coarse cal - TREF vernier exceeds limit", clkVernName.c_str());
		DCV::GenericDlog::DLog(testID,
				       m_slot, m_chan,
				       trefDly,     //value
				       0x1,      //expected
				       0x2,        //loLimit
				       0x1F,      //hiLimit
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_HEX16,
				       dlogMsg, 0);
		portDone[portNum] = true;
		clkVernInfo[m_slot].initFailCnt[portNum] = -1;  //Flag as error
	    }

	    if (!portDone[portNum])
	    {
		clkVernInfo[m_slot].failCnt[portNum] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, simFailCnt + (portNum * 10));

		if (debugPrint() & CLKVERN_DEBUG_TREF)
		{
		    snprintf(dlogMsg, sizeof(dlogMsg),
			     "DEBUG -- Fail count = %d for slot %d, channel %d, group %d with a TREF vernier value of %d\n",
			     clkVernInfo[m_slot].failCnt[portNum], m_slot, m_chan, portNum, trefDly);
		    DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
		}

		if ((simMode) ||
		    ((clkVernInfo[m_slot].initFailCnt[portNum] == MPAT_FAIL_MAX) && (clkVernInfo[m_slot].failCnt[portNum] == 0)))
		{
		    if (simMode)
		    { trefDly = m_slot; }

		    clkVernInfo[m_slot].clkDlyTref[portNum] = trefDly;  //save current delay

		    int TREF_DLY_EXPECT = 1;
		    int TREF_DLY_MIN = 1;
		    int TREF_DLY_MAX = 0xA0;

		    snprintf(dlogMsg, sizeof(dlogMsg), "%s coarse cal - TREF vernier found transition", clkVernName.c_str());
		    DCV::GenericDlog::DLog(testID,
					   m_slot, m_chan,
					   clkVernInfo[m_slot].clkDlyTref[portNum],       //value
					   TREF_DLY_EXPECT,  //expected
					   TREF_DLY_MIN,     //loLimit
					   TREF_DLY_MAX,     //hiLimit
					   DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_HEX16,
					   dlogMsg, 0);

		    portDone[portNum] = true;

		}  //if transition found
		else
		{
		    allDone = false;

		    if ((clkVernInfo[m_slot].initFailCnt[portNum] < MPAT_FAIL_MAX) && (clkVernInfo[m_slot].failCnt[portNum] == MPAT_FAIL_MAX))
		    {
			if (debugPrint() & CLKVERN_DEBUG_TREF)
			{ printf(">>>>> DEBUG -- initFailCnt for port %d != all 1s so inverting\n", portNum); }

			//Reset initial fail count if we started at something other than MPAT_FAIL_MAX
			clkVernInfo[m_slot].initFailCnt[portNum] = MPAT_FAIL_MAX;  //Reset initial fail count if we started at 0
		    }
		}
	    }  //if !portDone

	}  //port loop

	if (!allDone)
	{
	    trefDly++;  //Increment clock vernier

	    writeTrefVern(reg, mptVernTRefInt50, trefDly);
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(5000); }  //5mS

	    tryNum++;
	}
    } while (!allDone);

    //
    //Step 3
    //    3.1) Search using the DDS phase offset with a coarse step until a 50% fail
    //         density is seen at the MPAT FPGA
    //    3.2) Search using the DDS phase offset with a fine step until a 50% fail
    //         density is seen at the MPAT FPGA
    //    NOTE: This is currently just a linear search

    tryNum = 0;
    //signed int ddsStep = 0x8;  //39.0625pS
    //signed int ddsStep = 0x10;  //78.125pS
    signed int ddsStep = 0x20;  //156.25pS
    int curTRef = -1;

    do
    {
	allDone = true;
	signed int simFailCnt = tryNum * 15;

	//Update DDS
	Core::Resource firstPin(rsrc.getFirstResourceItem());  //(*slotItr).getFirstResourceItem());  //point to first pin in slot
	reg.setResource(firstPin);

	setDdsPhaseOffset(reg, ddsPhaseOffset);

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(5000); }  //5mS

	//Loop on all resources and obtain the fail count
	//for ports that aren't done.
	for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    m_slot = rsrcItr.getSlotId();
	    m_chan = rsrcItr.getInstrRelativeId();
	    portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    signed int &phaseOffset = clkVernInfo[m_slot].clkDlyDds[portNum];
	    signed int &failCnt = clkVernInfo[m_slot].failCnt[portNum];

	    if ((failCnt < MPAT_HALF_FAIL) && (clkVernInfo[m_slot].initFailCnt[portNum] != -1))
	    {
		reg.setResource(*rsrcItr);

		if (clkVernInfo[m_slot].clkDlyTref[portNum] != curTRef)
		{
		    writeTrefVern(reg, mptVernTRefInt50, clkVernInfo[m_slot].clkDlyTref[portNum]);  //Set up TREF for this port
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(5000); }  //5mS
		    curTRef = clkVernInfo[m_slot].clkDlyTref[portNum];

		    if (debugPrint() & CLKVERN_DEBUG_DDS_COARSE)
			printf("Updating TREF to %d for port %d\n", clkVernInfo[m_slot].clkDlyTref[portNum], portNum);
		}
		phaseOffset = ddsPhaseOffset;  //Store current DDS phase offset

		failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, simFailCnt);  //readMpatFailCnt(reg, simFailCnt + (portNum * 10));

		if (debugPrint() & CLKVERN_DEBUG_DDS_COARSE)
//		    if (clkVernInfo[m_slot].initFailCnt[portNum] != -1)
		    {
//		    printf(" DEBUG - 5 samples showed %d zeroCnt and %d oneCnt\n", zeroCnt, oneCnt);
			snprintf(dlogMsg, sizeof(dlogMsg),
				 "DEBUG Coarse Search -- Fail count for %s vernier, slot %d, channel %d, group %d = %d at DDS phase offset = 0x%X, CK vernier = 0x%X\n",
				 clkVernName.c_str(),
				 m_slot, m_chan, portNum,
				 clkVernInfo[m_slot].failCnt[portNum],
				 phaseOffset,
				 clkVernInfo[m_slot].clkDly[portNum]);
			DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
		    }
	    }  //Need to re-read fail count
	}  //Resource loop

	//Loop on all resources and re-measure as needed
	for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    reg.setResource(*rsrcItr);

	    m_slot = rsrcItr.getSlotId();
	    m_chan = rsrcItr.getInstrRelativeId();
	    portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    signed int &failCnt = clkVernInfo[m_slot].failCnt[portNum];
	    signed int &phaseOffset = clkVernInfo[m_slot].clkDlyDds[portNum];
	    bool &dlogDone = clkVernInfo[m_slot].dlogDone[portNum];

	    if (simMode)
	    {
		phaseOffset = ddsPhaseOffset = 0x1300;
		failCnt = MPAT_HALF_FAIL + 1;
	    }

	    if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
	    { continue; }

	    if (failCnt < MPAT_HALF_FAIL)
	    {
		if (ddsPhaseOffset > 0x1500)
		{
		    //Delay is out of range.
		    snprintf(dlogMsg, sizeof(dlogMsg), "%s coarse DDS phase search exceeds limit", clkVernName.c_str());
		    DCV::GenericDlog::DLog(testID + 20000,          //const int testID
					   m_slot, m_chan,
					   ddsPhaseOffset,     //value
					   0x1008,      //expected
					   0x1000,        //loLimit
					   0x1500,      //hiLimit
					   DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_HEX16,
					   dlogMsg, 0);

		    //Assign dummy val to take this pin out of the test set
		    clkVernInfo[m_slot].initFailCnt[portNum] = -1;  //MPAT_HALF_FAIL;
		    dlogDone = true;
		}

		if (debugPrint() & CLKVERN_DEBUG_DDS_COARSE)
		{
		    snprintf(dlogMsg, sizeof(dlogMsg),
			     "DEBUG Coarse Search -- Updating phase offset for slot %d, channel %d, group %d with a value of %d\n",
			     m_slot, m_chan, portNum, phaseOffset);
		    DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
		}

		allDone = false;
	    }
	    else if (!dlogDone)  //((!dlogDone) && debugPrint())
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "%s coarse DDS phase search", clkVernName.c_str());
		DCV::GenericDlog::DLog(testID + 20000,          //const int testID
				       m_slot, m_chan,
				       phaseOffset,     //value
				       0x1300,      //expected
				       0x1000 + ddsStep,        //loLimit
				       0x1500,      //hiLimit
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_HEX16,
				       dlogMsg, 0);
		dlogDone = true;
	    }
	}  //Resource loop

	tryNum++;

	if (!allDone)
	    ddsPhaseOffset += ddsStep;

    } while (!allDone);

    curTRef = -1;
    signed int curDds = -1;
    tryNum = 0;
    //Loop through all ports, back up DDS by two coarse steps, and get fail counts
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	m_slot = rsrcItr.getSlotId();
	m_chan = rsrcItr.getInstrRelativeId();
	portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	signed int &phaseOffset = clkVernInfo[m_slot].clkDlyDds[portNum];
	signed int &trefDelay = clkVernInfo[m_slot].clkDlyTref[portNum];
	signed int &failCnt = clkVernInfo[m_slot].failCnt[portNum];

	if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
	    continue;

	clkVernInfo[m_slot].dlogDone[portNum] = false;

	reg.setResource(*rsrcItr);

	if (curTRef != trefDelay)
	{
	    if (debugPrint() & CLKVERN_DEBUG_DDS_COARSE)
		printf("Updating TREF to %d for port %d\n", trefDelay, portNum);

	    writeTrefVern(reg, mptVernTRefInt50, trefDelay);  //Set up TREF for this port
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(5000); }  //5mS
	    curTRef = trefDelay;
	}

	phaseOffset -= (ddsStep * 2);

	if (curDds != phaseOffset)
	{
	    setDdsPhaseOffset(reg, phaseOffset);
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(5000); }  //5mS

//printf("Updating DDS for port %d to 0x%X\n", portNum, phaseOffset);
	    curDds = clkVernInfo[m_slot].clkDlyDds[portNum];
	}

	 failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, simFailCnt);

	if (debugPrint() & CLKVERN_DEBUG_DDS_COARSE)
	{
	    snprintf(dlogMsg, sizeof(dlogMsg),
		     "DEBUG --  %s vernier: Re-check fail count for slot %d, channel %d, group %d = %d at TXCK vernier = 0x%X, TREF vernier = 0x%X\n",
		     clkVernName.c_str(),
		     m_slot, m_chan, portNum,
		     clkVernInfo[m_slot].failCnt[portNum],
		     clkVernInfo[m_slot].clkDly[portNum],
		     trefDelay);
	    DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
	}
    }  //Resource loop

    //Now step backwards with 1 DDS phase LSB
    ddsStep = 0x1;  //4.8828125pS
    tryNum = 0;
    curTRef = -1;
    curDds = -1;

    do
    {
	allDone = true;
	signed int simFailCnt = tryNum * 15;

	//Loop on all resources and obtain the fail count
	//for ports that aren't done.
	for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    m_slot = rsrcItr.getSlotId();
	    m_chan = rsrcItr.getInstrRelativeId();
	    portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    signed int &phaseOffset = clkVernInfo[m_slot].clkDlyDds[portNum];
	    signed int &trefDelay = clkVernInfo[m_slot].clkDlyTref[portNum];
	    signed int &failCnt = clkVernInfo[m_slot].failCnt[portNum];

	    if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
		continue;

	    if (failCnt < MPAT_HALF_FAIL)
	    {
		reg.setResource(*rsrcItr);

		if (curTRef != trefDelay)
		{
		    if (debugPrint() & CLKVERN_DEBUG_DDS_COARSE)
			printf("Updating TREF to %d for port %d\n", trefDelay, portNum);

		    writeTrefVern(reg, mptVernTRefInt50, trefDelay);  //Set up TREF for this port
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(5000); }  //5mS
 		     curTRef = trefDelay;
		}

		if (curDds != phaseOffset)
		{
		    setDdsPhaseOffset(reg, phaseOffset);
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(5000); }  //5mS

//printf("Updating DDS for port %d to 0x%X\n", portNum, phaseOffset);
		    curDds = phaseOffset;
		}

		failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, simFailCnt);  //readMpatFailCnt(reg, simFailCnt + (portNum * 10));

		if (debugPrint() & CLKVERN_DEBUG_DDS_FINE)
		{
		    if (clkVernInfo[m_slot].initFailCnt[portNum] != -1)
		    {
//		    printf(" DEBUG - 5 samples showed %d zeroCnt and %d oneCnt\n", zeroCnt, oneCnt);
			snprintf(dlogMsg, sizeof(dlogMsg),
				 "DEBUG -- Fail count for %s vernier, slot %d, channel %d, group %d = %d at DDS phase fine adjust = %d, CK vernier = 0x%X\n",
				 clkVernName.c_str(),
				 m_slot, m_chan, portNum,
				 failCnt,
				 phaseOffset,
				 clkVernInfo[m_slot].clkDly[portNum]);
			DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
		    }
		}

		allDone = false;
	    }  //Need to re-read fail count
	}  //Resource loop

	//Loop on all resources and re-measure as needed
	for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    reg.setResource(*rsrcItr);

	    m_slot = rsrcItr.getSlotId();
	    m_chan = rsrcItr.getInstrRelativeId();
	    portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    signed int &failCnt = clkVernInfo[m_slot].failCnt[portNum];
	    signed int &phaseOffset = clkVernInfo[m_slot].clkDlyDds[portNum];
	    signed int &trefDelay = clkVernInfo[m_slot].clkDlyTref[portNum];
	    bool &dlogDone = clkVernInfo[m_slot].dlogDone[portNum];

	    if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
	    { continue; }

	    if (simMode)
	    {
		phaseOffset = 0x1200;
		failCnt = MPAT_HALF_FAIL + 1;
	    }

	    if (failCnt < MPAT_HALF_FAIL)
	    {
		allDone = false;
		phaseOffset += ddsStep;

		if (debugPrint() & CLKVERN_DEBUG_DDS_FINE)
		{
		    snprintf(dlogMsg, sizeof(dlogMsg),
			     "DEBUG DDS Fine Search -- Updating phase offset for slot %d, channel %d, group %d with a value of %d\n",
			     m_slot, m_chan, portNum, phaseOffset);
		    DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
		}
	    }
	    else if (!dlogDone)
	    {
		if (ckVernCalMeasDelta)
		{
		    //DEBUG ONLY - set TREF and DDS for breakpoint if we want to measure how the clock search
		    //lines up with the DDS search
		    curTRef = trefDelay;
		    writeTrefVern(reg, mptVernTRefInt50, trefDelay);  //Set up TREF for this port
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(5000); }  //5mS

		    setDdsPhaseOffset(reg, phaseOffset);
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(5000); }  //5mS
//printf("DEBUG - set DDS for port %d to 0x%X\n", portNum, phaseOffset);
		}

		snprintf(dlogMsg, sizeof(dlogMsg), "%s vernier cal final DDS phase setting, fine adjust", clkVernName.c_str());
		DCV::GenericDlog::DLog(testID + 30000,          //const int testID
				       m_slot, m_chan,
				       phaseOffset,     //value
				       0x1200,      //expected
				       0x1000 + ddsStep,        //loLimit
				       0x1420,   //0x1400,      //hiLimit
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_HEX16,
				       dlogMsg, 0);
		dlogDone = true;
	    }
	}  //Resource loop

	tryNum++;

    } while ((!allDone) && (tryNum < 2048));

    //Loop over all ports and update DDS and clock vernier
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	m_slot = rsrcItr.getSlotId();
	m_chan = rsrcItr.getInstrRelativeId();
	portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

	//Bump phase offset by 3.75nS
	//NOTE: the original design called for bumping the phase by 0x350 or  4.140625nS but the
	//span of the clock verniers is only about 4.5nS and I was having issues with the search
	//not converging when trying for a 4.1nS bump
	//768 * 4.8828125 = 3.75nS
	clkVernInfo[m_slot].clkDlyDds[portNum] -= 0x300;

	//Increment vernier value by 3.75nS (750 * 5pS = 3.75nS)
	clkVernInfo[m_slot].clkDly[portNum] += 0x258;  //3.0nS  was 0x2EE;

	clkVernInfo[m_slot].dlogDone[portNum] = false;
	if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
	    continue;

	clkVernInfo[m_slot].dlogDone[portNum] = false;

	reg.setResource(*rsrcItr);

	reg.write(clkVernReg, clkVernInfo[m_slot].clkDly[portNum]);
    }

    if (!simMode)
    { Cosmos::MicroSecDelay::wait(5000); }  //5mS

    //
    //Get fail counts of all ports at new bumped DDS and vernier settings
    //
    curTRef = -1;
    curDds = -1;
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	m_slot = rsrcItr.getSlotId();
	m_chan = rsrcItr.getInstrRelativeId();
	portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	signed int &phaseOffset = clkVernInfo[m_slot].clkDlyDds[portNum];
	signed int &trefDelay = clkVernInfo[m_slot].clkDlyTref[portNum];

	if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
	    continue;

	reg.setResource(*rsrcItr);

	if (curTRef != trefDelay)
	{
	    if (debugPrint() & CLKVERN_DEBUG_DDS_COARSE)
		printf("Updating TREF to %d for port %d\n", trefDelay, portNum);

	    writeTrefVern(reg, mptVernTRefInt50, clkVernInfo[m_slot].clkDlyTref[portNum]);  //Set up TREF for this port
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(5000); }  //5mS

	    curTRef = trefDelay;
	}

	if (curDds != phaseOffset)
	{
	    setDdsPhaseOffset(reg, clkVernInfo[m_slot].clkDlyDds[portNum]);
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(5000); }  //5mS

	    curDds = phaseOffset;
	}

	clkVernInfo[m_slot].failCnt[portNum] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, simFailCnt);

	if (debugPrint() & CLKVERN_DEBUG_CLKVERN)
	{
	    snprintf(dlogMsg, sizeof(dlogMsg),
		     "DEBUG --  %s vernier: New fail count for slot %d, channel %d, group %d = %d at CK vernier = 0x%X, bumped phase offset = 0x%X\n",
		     clkVernName.c_str(),
		     m_slot, m_chan, portNum,
		     clkVernInfo[m_slot].failCnt[portNum],
		     clkVernInfo[m_slot].clkDly[portNum],
		     clkVernInfo[m_slot].clkDlyDds[portNum]);
	    DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
	}

    }  //Resource loop


    //
    //Step 4
    //    Clock vernier searches
    //

    curTRef = -1;
    curDds = -1;

    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	m_slot = rsrcItr.getSlotId();
	m_chan = rsrcItr.getInstrRelativeId();
	portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	signed int &clkDly = clkVernInfo[m_slot].clkDly[portNum];
	bool &dlogDone = clkVernInfo[m_slot].dlogDone[portNum];
	signed int &failCnt = clkVernInfo[m_slot].failCnt[portNum];
	signed int &phaseOffset = clkVernInfo[m_slot].clkDlyDds[portNum];
	signed int &trefDelay = clkVernInfo[m_slot].clkDlyTref[portNum];

//	printf("Starting clock delay for channel %d = 0x%X\n", m_chan, clkDly);

	if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
	    continue;

	reg.setResource(*rsrcItr);

	if (curTRef != trefDelay)
	{
	    if (debugPrint() & CLKVERN_DEBUG_DDS_COARSE)
		printf("Updating TREF to %d for port %d\n", trefDelay, portNum);

	    writeTrefVern(reg, mptVernTRefInt50, clkVernInfo[m_slot].clkDlyTref[portNum]);  //Set up TREF for this port
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(5000); }  //5mS
	    curTRef = clkVernInfo[m_slot].clkDlyTref[portNum];
	}

	if (curDds != phaseOffset)
	{
	    setDdsPhaseOffset(reg, clkVernInfo[m_slot].clkDlyDds[portNum]);
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(5000); }  //5mS

	    if (debugPrint() & CLKVERN_DEBUG_CLKVERN)
		printf("Updating DDS phase offset for port %d to 0x%X\n", portNum, phaseOffset);

	    curDds = phaseOffset;
	}

	tryNum = 0;

	do
	{
	    allDone = true;
	    signed int simFailCnt = tryNum * 15;

	    if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
		continue;

	    if (simMode)
	    {
		clkDly = 0x300;
		failCnt = MPAT_HALF_FAIL + 1;
	    }

	    if (failCnt < MPAT_HALF_FAIL)
	    {
		clkVernInfo[m_slot].failCnt[portNum] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, simFailCnt);  //readMpatFailCnt(reg, simFailCnt + (portNum * 10));


		if (debugPrint() & CLKVERN_DEBUG_CLKVERN) 
		{
		    if (clkVernInfo[m_slot].initFailCnt[portNum] != -1)
		    {
//		    printf(" DEBUG - 5 samples showed %d zeroCnt and %d oneCnt\n", zeroCnt, oneCnt);
			snprintf(dlogMsg, sizeof(dlogMsg),
				 "DEBUG -- Fail count for %s vernier, slot %d, channel %d, group %d = %d at TXCK vernier = 0x%X\n",
				 clkVernName.c_str(),
				 m_slot, m_chan, portNum,
				 failCnt, clkDly);
			DCV::GenericDlog::DLogTestMessage(1, dlogMsg);

		    }
		}

		reg.setResource(*rsrcItr);

		//Adjust clock delay for this port and re-measure
		clkDly++;

 		if (clkDly > 0x3E0)
		{
		    snprintf(dlogMsg, sizeof(dlogMsg), "%s final delay exceeds limit", clkVernName.c_str());
		    DCV::GenericDlog::DLog(testID + 40000,          //const int testID
					   m_slot, m_chan,
					   clkDly,     //value
					   0x300,      //expected
					   0x2F0,        //loLimit
					   0x3E0,      //hiLimit
					   DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_HEX16,
					   dlogMsg, 0);

		    clkVernInfo[m_slot].initFailCnt[portNum] = -1;  //Mark as failing
		}
		else
		{
		    reg.write(clkVernReg, clkDly);
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(5000); }  //5mS
		}

		allDone = false;
	    }
 	    else if (!dlogDone)  //((!dlogDone) && debugPrint()
	    {

		//Back up one step from transition.  This was added to
		//improve results but it was never proven as to exactly
		//why this works
		clkDly--;

		snprintf(dlogMsg, sizeof(dlogMsg), "%s final delay", clkVernName.c_str());
		DCV::GenericDlog::DLog(testID + 40000,          //const int testID
				       m_slot, m_chan,
				       clkDly,     //value
				       0x300,      //expected
				       0x2F0,        //loLimit
				       0x3E0,      //hiLimit
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_HEX16,
				       dlogMsg, 0);
		dlogDone = true;
	    }

	    tryNum++;

	} while ((!allDone) && (tryNum < 500));
    }  //Resource loop

    //Loop on all resources and calculate cal factors
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	reg.setResource(*rsrcItr);

	m_slot = rsrcItr.getSlotId();
	m_chan = rsrcItr.getInstrRelativeId();
	portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	signed int &clkDly = clkVernInfo[m_slot].clkDly[portNum];

	if (clkVernInfo[m_slot].initFailCnt[portNum] == -1)
	{ continue; }

	signed int delayDelta = clkDly - initClkVernVal;
	snprintf(dlogMsg, sizeof(dlogMsg), "%s delay delta", clkVernName.c_str());
	DCV::GenericDlog::DLog(testID + 50000,          //const int testID
			       m_slot, m_chan,
			       delayDelta, //value
			       0x2EE,      //expected  (750 * 5pS) or 3.75nS
			       0x2D0,      //loLimit
			       0x3A0,      //hiLimit
			       DCV::DLOG_SCALE_NONE,
			       DCV::DLOG_UNIT_HEX16,
			       dlogMsg, 0);

	double vernLSB = (!simMode) ? 3.75e-9 / delayDelta : (m_slot * 1e-12) + (vernType * 1e-13) + ((m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1) * 1e-15);
	double vernLsbLlim = (!simMode) ? ckVernCalLsbLowLim : 0;
	double vernLsbUlim = (!simMode) ? ckVernCalLsbHiLim : 50e-12;
	double verLsbExp   = (vernLsbUlim + vernLsbLlim) / 2;
	snprintf(dlogMsg, sizeof(dlogMsg), "%s vernier LSB", clkVernName.c_str());
	DCV::GenericDlog::DLog(testID + 50001,          //const int testID
			       m_slot, m_chan,
			       vernLSB, //value
			       verLsbExp,      //expected
			       vernLsbLlim,     //loLimit
			       vernLsbUlim,     //hiLimit
			       DCV::DLOG_SCALE_PICO,
			       DCV::DLOG_UNIT_SEC,
			       dlogMsg, 3);

//	double t0_LSB = 1.220703125e-12;  //T0 engine LSB
	double t0_VernLSB = 4.8828125e-12;  //Default muliplier LSB (4 * 1.220703125e-12);
	//To calculate muliplier LSB we find difference between default T0 Multiplier LSB and
	//vernier LSB (t0_MultLSB / vernLSB) then we multiply the result by 1024 to convert it
	//into the gain factor for the T0 engine
	double tempMultFact = (t0_VernLSB / vernLSB) * 1024;

	signed int multFact = (!simMode) ? tempMultFact : (m_slot * 10000) + (vernType * 1000) + (m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1);
	signed int multFact_EXP = 1024;
	signed int multFact_LLim = 768;
	signed int multFact_HLim = (simMode) ? 500000 : 1280;

	//Update HW with cal value
	switch (vernType)
	{
	case mptVernTxClk:
	case mptVernAltTxClk:
	    reg.write(TX_PE_CLK_DLY_ADJ, multFact);
	    reg.write(TX_CLK_DIV_OS, 0);  //zero out search reg
	    break;
	case mptVernRxClk:
	    reg.write(RX_PE_CLK_DLY_ADJ, multFact);
	    reg.write(RX_CLK_DIV_OS, 0);  //zero out search reg
	    break;
	}

	snprintf(dlogMsg, sizeof(dlogMsg), "%s delay adjust", clkVernName.c_str());
	DCV::GenericDlog::DLog(testID + 50002,          //const int testID
			       m_slot, m_chan,
			       multFact, //value
			       multFact_EXP,      //expected 
			       multFact_LLim,      //loLimit
			       multFact_HLim,      //hiLimit
			       DCV::DLOG_SCALE_NONE,
			       DCV::DLOG_UNIT_NONE,
			       dlogMsg, 3);

	if (debugPrint() & CLKVERN_DEBUG_CLKVERN)
	{
	    snprintf(dlogMsg, sizeof(dlogMsg), "%s calc delay delta", clkVernName.c_str());
	    DCV::GenericDlog::DLog(testID + 50003,          //const int testID
				   m_slot, m_chan,
				   delayDelta * vernLSB, //value
				   0x2EE * vernLSB,      //expected  (750 * 5pS) or 3.75nS
				   0x2D0 * vernLSB,      //loLimit
				   0x3A0 * vernLSB,      //hiLimit
				   DCV::DLOG_SCALE_NANO,
				   DCV::DLOG_UNIT_SEC,
				   dlogMsg, 3);


	    signed int expDelta = 3.75e-9 / 5.0e-12;
	    double vernGain = (simMode) ? 1 + (m_slot * 0.1) + (portNum * 1e-3) + (vernType * 1e-4)  : (double) delayDelta / expDelta;
	    double vernLimHi = (simMode) ? 10000 : 1.25;
	    double vernLimLo = (simMode) ? 1 : 0.9;
	    snprintf(dlogMsg, sizeof(dlogMsg), "%s gain", clkVernName.c_str());
	    DCV::GenericDlog::DLog(testID + 60000,          //const int testID
				   m_slot, m_chan,
				   vernGain,   //value
				   1.0,    //expected
				   vernLimLo,    //loLimit
				   vernLimHi,   //hiLimit
				   DCV::DLOG_SCALE_NONE,
				   DCV::DLOG_UNIT_NONE,
				   dlogMsg, 3);
	}

	LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(rsrcItr.currInstrInfo())));

	switch (vernType)
	{
	case mptVernTxClk:
	    calData.timing.clockVernier.tx.accessElement()[portNum].setD(multFact, MP1::CK_VERN_CAL_ADJ);
	    calData.timing.clockVernier.tx.accessElement()[portNum].setD(vernLSB, MP1::CK_VERN_CAL_LSB);
	    break;
	case mptVernAltTxClk:
	    calData.timing.clockVernier.atx.accessElement()[portNum].setD(multFact, MP1::CK_VERN_CAL_ADJ);
	    calData.timing.clockVernier.atx.accessElement()[portNum].setD(vernLSB, MP1::CK_VERN_CAL_LSB);
	    break;
	case mptVernRxClk:
	    calData.timing.clockVernier.rx.accessElement()[portNum].setD(multFact, MP1::CK_VERN_CAL_ADJ);
	    calData.timing.clockVernier.rx.accessElement()[portNum].setD(vernLSB, MP1::CK_VERN_CAL_LSB);
	    break;
	}
    }  //Resource loop


    //Clean up 
    reg.setResource(rsrc);  //hwc.getResource());

    //Restore synchronous data path, clear async bits
    reg.write(PE_CH_DA_PATH_CTL, PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
	      PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE | PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE);

    //Restore normal compare path and CMP FD vernier
    reg.write(PE_CH_CMP_PATH_CTL,  PE_CH_CMP_PATH_CTL_SEL_CA_SRC | PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE |
	      PE_CH_CMP_PATH_CTL_SEL_CA | PE_CH_CMP_PATH_CTL_SEL_CA_WE);

    setDdsPhaseOffset(reg, 0);

    return DCVAPI::DIAGSTATUS_FAIL;
}  //MPT_ClkVernCalCoarse::calClockVernCoarse

LTXC::DCVAPI::DiagStatus MPT_ClkVernCalCoarse::Execute(const utl_IPinML& iPins)
{
   using namespace UTL;

   GenericDlog::useRegistry(MPT_cal_Registry);
   GenericDlog::DLogTestTitle("Clock Vernier Cal");  //NOTE: Need to update to use task name

   bool n;
   if (DiagSupportLib::GetCharParameter("ClockVernCalDebug", n ))
      debugEnable = (n == true);
   else
      debugEnable = false;

   unsigned int debugBits;
   if (DiagSupportLib::GetCharParameter("CalDebugBits", debugBits))
      DEBUG_BITS = debugBits;
   else
      DEBUG_BITS = 0;

   double tempLim;
   if (DiagSupportLib::GetCharParameter("CkVernCalLsbLowLim", tempLim))
       ckVernCalLsbLowLim = tempLim;
   else
       ckVernCalLsbLowLim = 4.0527e-12;

   if (DiagSupportLib::GetCharParameter("CkVernCalLsbHiLim", tempLim))
       ckVernCalLsbHiLim = tempLim;
   else
       ckVernCalLsbHiLim = 5.9375e-12;

   bool tempBool;
   if (DiagSupportLib::GetCharParameter("CkVernCalMeasDelta", tempBool))
      ckVernCalMeasDelta  = tempBool;
   else
      ckVernCalMeasDelta  = false;

   if (debugPrint())
      std::cout << "MPT_ClkVernCalCoarse::Execute()" << std::endl;

   //   PinGroupFilter filtGrpBy12(iPins, 12);
   //   utl_IPinML pinInfoGrpBy12(filtGrpBy12.PinMLGroup());

   initPortPinGroups(iPins, true);

   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());  //Used for register access

   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
   Core::HWContext::ResourcePusher pushit(hwc, rsrc);

   //Set period before divider setup
   MP1SetPeriod::instance()->setCalibrationProgram(true);
   MP1DiagPatternLoader::instance()->setPeriod(hwc, 1.25e-9);  //UI of 1.25nS or 800pS sequencer period

   //Loop on all slots - set rate clock dividers
   for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
   {
       Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
       reg.setResource(hwc.getResource());

       //Do the following set-up for all cards:
       selectTRefSource(reg, mptTrefSrc50);  //Select VARX200 clock for TREF

       setClkRateReg(reg, RATE_CLK_RXCK_SEL, 64, 0); //12.5MHz 
       //NOTE: TXCK and ATXCK share the same dividers.  These dividers are
       //split between the ports where divider accessed by RATE_CLK_TXCK1_SEL
       //is for ports 2,3,5, & 6 and RATE_CLK_TXCK2_SEL is for ports 0, 1, & 4
       setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 64, 0);  //12.5MHz
       setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 64, 0);  //12.5MHz

       reg.read(RATE_CLKDIV);  //dummy read to wait for write finish

       reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC | CLKDIV_CTL_VAR200_SYNC_OFFSET);  //Sync rate clock divider outputs
   }


   //Allow time for VCO to settle after clock sync
   if (!simMode)
   { Cosmos::MicroSecDelay::wait(5000); }  //5mS

   //Set period after divider sync
   {
       if (debugPrint() & CLKVERN_DEBUG_SETUP)
         printf("Set period after divider sync\n");
       Core::HWContext::ResourcePusher tmpPush(hwc, rsrc);
       MP1SetPeriod::instance()->setCalibrationProgram(true);
       MP1DiagPatternLoader::instance()->setPeriod(hwc, 1.25e-9);  //UI of 1.25nS or 800pS sequencer period
   }

   int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;
   char dlogMsg[128];

   //Init cal data in calfile structure
   //The ports are the same for TX/ATX/RX so only need to use one set of pins for the init.
   MptInitCalfactors(fpgaPortsTX_Pins, MPT_ClkVern_Cal);

    //Measure initial port-to-port skew
    PinGroupFilter filtGrp(iPins, 12);
    SlotIPinMLMap slotPinGrpBy12Map(filtGrp.SlotPinMLGroupMap());

    snprintf(dlogMsg, sizeof(dlogMsg), "Calibrating TX_CK");
    DCV::GenericDlog::DLogSubtitle(dlogMsg);
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy12Map.begin(); slotItr!= slotPinGrpBy12Map.end(); slotItr++ )
    {
//	int slotNum = (*slotItr).first;
//	printf("calibrating slot %d\n", slotNum);

	utl_IPinML thisSlotIPinMl = ((*slotItr).second);

	calStatus |= calClockVernCoarse(thisSlotIPinMl, mptVernTxClk);
    }

    snprintf(dlogMsg, sizeof(dlogMsg), "Calibrating ATX_CK");
    DCV::GenericDlog::DLogSubtitle(dlogMsg);
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy12Map.begin(); slotItr!= slotPinGrpBy12Map.end(); slotItr++ )
    {
	utl_IPinML thisSlotIPinMl = ((*slotItr).second);

	calStatus |= calClockVernCoarse(thisSlotIPinMl, mptVernAltTxClk);
    }

    snprintf(dlogMsg, sizeof(dlogMsg), "Calibrating RX_CK");
    DCV::GenericDlog::DLogSubtitle(dlogMsg);
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy12Map.begin(); slotItr!= slotPinGrpBy12Map.end(); slotItr++ )
    {
	utl_IPinML thisSlotIPinMl = ((*slotItr).second);

	calStatus |= calClockVernCoarse(thisSlotIPinMl, mptVernRxClk);
    }

//   calStatus |= calClockVernCoarse(fpgaPortsTX_Pins, mptVernTxClk);
//   calStatus |= calClockVernCoarse(fpgaPortsATX_Pins, mptVernAltTxClk);
//   calStatus |= calClockVernCoarse(fpgaPortsRX_Pins, mptVernRxClk);

    if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
       ((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
       ((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
       ((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
       return (DCVAPI::DIAGSTATUS_FAIL);
   else
       return DCVAPI::DIAGSTATUS_PASS;  //Dummy return
}  //MPT_ClkVernCalCoarse::Execute


void MPT_ClkVernCalCoarse::TaskCleanup(const utl_IPinML& iPins)
{
    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    MP1SetPeriod::instance()->setCalibrationProgram(true);
    MP1DiagPatternLoader::instance()->setPeriod(hwc, 1.875e-9);
    MP1SetPeriod::instance()->setCalibrationProgram(false);
    //Loop on all slots - clear rate clock dividers
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());

	setClkRateReg(reg, RATE_CLK_RXCK_SEL, 0, 0);
	//NOTE: TXCK and ATXCK share the same dividers.  These dividers are
	//split between the ports where divider accessed by RATE_CLK_TXCK1_SEL
	//is for ports 2,3,5, & 6 and RATE_CLK_TXCK2_SEL is for ports 0, 1, & 4
	setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 0, 0);
	setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 0, 0);

 	reg.write(PE_CH_DA_PATH_CTL, 0x0D040C04);
 	reg.write(PE_CH_EN_PATH_CTL, 0x0C840C84);
 	reg.write(PE_CH_CMP_PATH_CTL, 0x081A081A);
    }  //slot loop

    //The following duplicate code from  MP1Module::initDDS(hwc);
    //NOTE: At some point we may want to put this in a shared library so both DCV
    //and the MP1Module object can call it.

    // Here are selected Register bit field definitions for the DDS.  The DDS
    // device is the AD9956.  Data sheet available from Analog Devices.  Since
    // the DDS is accessed only via the FPGA, the DDS register definitions do
    // not appear directly in the XDB bit charts.
    unsigned int const DDS_INST_CFR1 = 0x00; // DDS Control Function Register 1
    unsigned int const DDS_INST_CFR2 = 0x01; // DDS Control Function Register 2
    unsigned int const DDS_INST_PCR0 = 0x06; // DDS Profile Control  Register 0
    // DDS CFR1 bit field definitions.
    unsigned int const DDS_DATA_L_CFR1_SDIO_INPUT_ONLY  = 0x4000;
    unsigned int const DDS_DATA_L_CFR1_SYNC_CLK_DISABLE = 0x0010;

    // DDS_INST instruction register masks
    unsigned int const DDS_INST_RW_CTRL_W = PHX_MP1::SEG1::PAT::DDS_INST_INST_RESET;

    //  Core::Register &reg(hwc.getRegister());
    std::string  thisRegSegName("Seg1");

    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr)
    {
	std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
	if (rsrcSegName!=thisRegSegName) // Do it for seg1 only.
	    continue;

	Core::HWContext::ResourcePusher pushit(hwc, *segItr);
	int slot = segItr.getSlotId();
	reg.setResource(hwc.getResource());

	using namespace PHX_MP1::SEG1::PAT;
	unsigned int const dly = 5;
	//	   unsigned int const serdesDly = 100e3;

	int trial =0; //try few times
	int MaxTrials=3;
	bool done =false;
	int xpatSrds, mpatSrds, xpatStatus, mpatStatus;
    
	do {   
	    /// This Sequence is from James 11-14-2013
	    reg.write(MPAT_RST,  MPAT_RST_SER_RST); // set mpat serdes reset
      
	    reg.write(XPAT_RST,  XPAT_RST_DDS_RST | XPAT_RST_SER_RST); // toggle DDS and xpat serdes resets
	    int tmp= reg.read(XPAT_RST); //force delay to extend reset pulse
	    if (tmp) ;
	    reg.write(XPAT_RST,  0); // clear xpat serdes reset
	    reg.write(MPAT_RST,  0); // clear mpat serdes reset
      
	    Cosmos::MicroSecDelay::wait(400e3); // 330 msec delay was marginal. 350mS passed. Making it 400mS to be safe.
      
	    xpatSrds =     reg.read(XPAT_SERDES_CSR);  
	    mpatSrds =     reg.read(MPAT_SERDES_CSR);
	    xpatStatus =     reg.read(XPAT_STATUS);  
	    mpatStatus =     reg.read(MPAT_STATUS);
      
	    if (((xpatSrds&0x7fffc) !=0x7fffc)||((mpatSrds&0x7fffc) !=0x7fffc)||((xpatStatus&0x47) !=0x47)||((mpatStatus&0x1af) !=0x1af)){
		done=false;
		// std::cout <<"^^^^^^^^^^^^^^^^^trial = " <<trial<<std::endl;//REMOVE ME
	    }
	    else
		done=true;
      
	    trial++;
	} while ((trial < MaxTrials)&&(!done));
    
	//TODO Need to recheck the following.
	if ((!hwc.isSimMode())&& (((xpatSrds&0x7fffc) !=0x7fffc)||((mpatSrds&0x7fffc) !=0x7fffc)||((xpatStatus&0x47) !=0x47)||((mpatStatus&0x1af) !=0x1af))){
	    std::cout <<"\n Slot="<<slot<<" mpatSrds = "<<std::hex<<"0x"<< mpatSrds<<std::dec;
	    std::cout <<" xpatStatus = "<<std::hex<<"0x"<< xpatStatus<<std::dec;
	    std::cout <<" mpatStatus = "<<std::hex<<"0x"<< mpatStatus<<std::dec;
	    std::cout <<" xpatSrds = "<<std::hex<<"0x"<< xpatSrds<<std::dec<<std::endl;
	}
      
	// Write ref DDS Control Function Register 1 (CFR1) to 0x4010, sets up
	// proper serial communication.  The DDS device is the AD9956.
	reg.write(DDS_DATA_L, DDS_DATA_L_CFR1_SDIO_INPUT_ONLY | DDS_DATA_L_CFR1_SYNC_CLK_DISABLE);
	reg.write(DDS_DATA_U, DDS_DATA_U_DATA_U_RESET);
	reg.write(DDS_INST, DDS_INST_RW_CTRL_W | DDS_INST_CFR1); // write data to CFR1, a 4-byte transaction
	Cosmos::MicroSecDelay::wait(dly);

	// CFR2:  40 bits, default value = 0x0000780007:
	// bit  39:  DAC power-down
	// bit  33:  Internal band-gap power-down
	// bit  32:  Internal CML driver DRV_RSET
	// bits 29-31:  Clock driver rising edge
	// bits 26-28:  Clock driver falling edge control
	// bit  25:  PLL lock detect enable
	// bit  24:  PLL lock detect mode
	// bit  23:  RF divider power-down
	// bits 21-22:  RF divider ratio
	// bit  20:  clock driver power-down
	// bits 18-19:  Clock driver input select
	// bit  17:  Slew rate control
	// bit  16:  RF div Refclk mux bit
	// bits 12-15 sets the clock divider N control.
	// bits  8-11 sets the clock divider M control.
	// bit   5:  Charge pump polarity
	// bit   4:  Charge pump full power-down
	// bit   3:  Charge pump quick power-down
	// bits 0-2 controls the charge pump output current (0=min, 7=max).
	// New (lower) charge pump value for -01 boards reduces jitter, but
	// increases settling time.  See Dave Harris.
	reg.write(DDS_DATA_L, 0x00313001); // lower 32 bits of CFR2.
	reg.write(DDS_DATA_U, DDS_DATA_U_DATA_U_RESET);
	reg.write(DDS_INST, DDS_INST_RW_CTRL_W | DDS_INST_CFR2); // write data to CFR2, a 5-byte transaction
	// A longer settling delay is required due to lower charge pump value.
	Cosmos::MicroSecDelay::wait(50);

	// Write DDS reg 06 (FTW, Frequency Tuning Word) to 0x80000000000 (2**43),
	// sets reference loop to 133MHz, according to AD9956 equation
	// Fout = (FTW * F[s]) / (2**48), where 0 <= FTW <= 2**47
	reg.write(DDS_DATA_L, DDS_DATA_L_DATA_L_RESET);
	reg.write(DDS_DATA_U, 0x0C00);
	reg.write(DDS_INST, DDS_INST_RW_CTRL_W | DDS_INST_PCR0); // write to PCR0, a 8-byte transaction
	Cosmos::MicroSecDelay::wait(dly);

	unsigned int const dly_200mS = 200000; // 200mS for now
	hwc.usDelay() |= reg.getTag(dly_200mS).get();

	// This is from James 01-27-2014
	reg.write(MPAT_RST,  MPAT_RST_SEQ_RST); // MPAT Sequencer domain software reset; 
	Cosmos::MicroSecDelay::wait(dly); // 5us delay.

	//end initDDS block
    }
}  //MPT_ClkVernCalCoarse::Execute

// =============================================================

MPT_ClkVernCalFreq::MPT_ClkVernCalFreq()
{
}

LTXC::DCVAPI::DiagStatus MPT_ClkVernCalFreq::Execute(const utl_IPinML& iPins)
{
   using namespace UTL;

   initPortPinGroups(iPins, true);
   return DCVAPI::DIAGSTATUS_FAIL;
}
