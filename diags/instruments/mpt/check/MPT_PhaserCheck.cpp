//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017-2017 by Xcerra, Milpitas, California.                          //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_PhaserCheck.cpp
// Description: Implementation of the class for the MPT phaser checker
//
// NOTE: A good percentage of the code was copied from MPT_BitCalAlign.cpp
//       and then modified to support specific testing of the MPAT phasers.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "MPT_PhaserCheck.h"  //class definition.
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs

// These header files include various API's useful for diagnostics.
#include "dev/PinGroupFilter.h"

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"

#include "dcvFindLib.h"

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Check_TestID_Registry.h"  // for MPT_ck_Registry

#include "config/phx_mp1/MP1BoardCalData.h"

#include <cmath>  //for modf
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "dev/PinSupport.h"
#include <utl_PinML.h>


using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    bool debugEnable;
    unsigned int DEBUG_BITS;

    // Show additional information in the dataviewer window,
    // if the environment variable is set to non-zero
    unsigned int debugPrint()
    {
	// static causes local variable to be "set on first call".
	// After first call, change this variable in the debugger
	if (debugEnable)
	{
//      printf("DEBUG_BITS = 0x%X\n", DEBUG_BITS);
	    return(DEBUG_BITS);
	}
	return(0);
    }

    int MPAT_FAIL_MAX(0x400);  //1024 fails MAX per port
    int MPAT_HALF_FAIL(MPAT_FAIL_MAX / 2);

    signed int FAIL_MAX_PER_PORT = 1024;
    int TX_BIT_SHIFT_DEFAULT = 7;
    int RX_BIT_SHIFT_DEFAULT = 7;

//    const signed int HALF_FAIL = FAIL_MAX / 2;
//    const signed int FAIL_CNT_MIN = HALF_FAIL - 7;
//    const signed int FAIL_CNT_MAX = HALF_FAIL + 7;

    enum { search_TxClkDly = 0,
	   search_AltClkDly = 1,
	   search_RxClkDly = 2,
	   search_TxPhaser = 3,
	   search_AltPhaser = 4,
	   search_RxPhaser = 5,
	   search_TxClkDlyForRx = 6,
	   search_ClkDlyTxRxPair = 7,
	   search_MAX };

    enum { invalid_SrchRsrc = -1, failCntrNotDone = -2, noEdgeFound = -3, firstIterDone = -4, txVernValWrap = -5 };

    enum { search_All_0s = 0, search_All_1s = 1, search_NOT_All_0s = 2, search_NOT_All_1s = 3, search_Type_MAX };

    const int TX_Vern_Retest     = 0;
    const int TX_Vern_E1_TID     = 100;
    const int TX_Vern_L1_TID     = 200;
    const int TX_Vern_E2_TID     = 300;
    const int TX_Vern_L2_TID     = 400;
    const int TX_Vern0_TID       = 500;
    const int TX_Vern0_WHOLE_TID = 600;
    const int TX_Vern0_PART_TID  = 700;
    const int TX_P1_FirstPin_TID = 800;
    const int TX_P1_TID          = 900;
    const int TX_P2_FirstPin_TID = 1000;
    const int TX_P2_TID          = 1100;
    const int TX_PMod_TID        = 1200;

    const int ATX_BASE_TID       = 10000;

    const int RX_TID_BASE        = 1000000;
    const int TXRX_E1_TID        = 0;
    const int TXRX_L1_TID        = 100;
    const int TXRX_Vern0_TID     = 200;
    const int RX_Vern_E1_TID     = 300;
    const int RX_Vern_L1_TID     = 400;
    const int RX_Vern_E2_TID     = 500;
    const int RX_Vern_L2_TID     = 600;
    const int RX_Vern0_TID       = 700;
    const int RX_Vern0_WHOLE_TID = 800;
    const int RX_Vern0_PART_TID  = 900;
    const int RX_P1_FirstPin_TID = 1000;
    const int RX_P1_TID          = 1100;
    const int RX_P2_FirstPin_TID = 1200;
    const int RX_P2_TID          = 1300;
    const int RX_PMod_TID        = 1400;

    bool runTxCal = true;
    bool runAtxCal = true;
    bool runRxCal = true;

    int freqSel = -1;
    int _debugPin = -1;
    bool _specialSearch = false;
    int _curFreq = 0;

    const signed int SIM_MAX_LIM = 900000;

    double bitCellCalVern0LowLim = 0;
    double bitCellCalVern0HiLim = 0;
    double bitCellCalPhaserModLowLim = 0;
    double bitCellCalPhaserModHiLim = 0;

    const signed int BITCELL_DEBUG_TX_VERN0  = 0x1;
    const signed int BITCELL_DEBUG_TX_PMOD   = 0x2;
    const signed int BITCELL_DEBUG_SHOW_TX_CHAR    = 0x4;
    const signed int BITCELL_DEBUG_TX_CHAR_BP    = 0x8;

    const signed int BITCELL_DEBUG_RX_VERN0  = 0x1;
    const signed int BITCELL_DEBUG_RX_PMOD   = 0x2;
    const signed int BITCELL_DEBUG_RX_PMOD_BUMP    = 0x4;
    const signed int BITCELL_DEBUG_SHOW_RX_CHAR    = 0x8;
    const signed int BITCELL_DEBUG_SHOW_RX_SHMOO   = 0x10;  //16
 
    const signed int BITCELL_DEBUG_PINS    = 0x20;   //32
    const signed int BITCELL_DEBUG_SEARCH  = 0x40;   //64
    const signed int BITCELL_DEBUG_SEARCH2 = 0x80;   //128
    const signed int BITCELL_DEBUG_PHASER  = 0x100;  //256

    const signed int BITCELL_DEBUG_CALCS = 0x1000;   //4096
    const signed int BITCELL_DEBUG_CAL_DUMP = 0x8000;

    utl_IPinML specialRX_Pins;
    bool ctlSpecial = false;  //Special port 5/6 pin?

    const int MAX_TX_CHAR_DAT = 64;  //1024 is max steps of TX_CLK_DIV_OS
    const int MAX_RX_CHAR_DAT = 128;  //was 256;  //TX_PORT2PORT_DESKEW

    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

    bool _logMoreStdfData = false;

    DCV::DLOG_UNIT_ENUM _dlogUnitType = DCV::DLOG_UNIT_INT;

    bool txPhaserWrap[9][4] = {{false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false}};  //FPGA port, frequency

    bool atxPhaserWrap[7][4] = {{false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false},
			       {false, false, false, false}};  //FPGA port, frequency

    bool rxPhaserWrap[14][4] = {{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false},
				{false, false, false, false}};  //FPGA port, frequency

    void clearPhaserWrap()
    {
	int freqNum, portNum;
	for (freqNum = 0; freqNum < 4; freqNum++)
	{
	    for (portNum = 0; portNum < 9; portNum++)
	    {
		txPhaserWrap[portNum][freqNum] = false;
		if (portNum < 7)
		    atxPhaserWrap[portNum][freqNum] = false;
	    }

	    for (portNum = 0; portNum < 14; portNum++)
	    {
		rxPhaserWrap[portNum][freqNum] = false;
	    }
	}
    }

    bool _phaserSpanIssue(false);

    bool simMode;
    PinML fpgaPortsTX_PinMl;
    PinML fpgaPortsATX_PinMl;
    PinML fpgaPortsRX_PinMl;
    utl_IPinML fpgaPortsTX_Pins;
    utl_IPinML fpgaPortsATX_Pins;
    utl_IPinML fpgaPortsRX_Pins;

    PinML allMptPins_PinMl;
    utl_IPinML allMptPins;

    //For the MPAT 'fail' counter functions the 'fail's being counted are really
    //how many '1's are seen by the MPAT in the given window.
    void setMpatFailCntWind(LTXC::Core::Register &reg, int windVal)
    {
	signed int wrVal = PE_CAL_FAIL_CNT_BASE_CNT_WE | ((windVal << PE_CAL_FAIL_CNT_BASE_CNT_OFFSET) & PE_CAL_FAIL_CNT_BASE_CNT);
	reg.write(PE_CAL_FAIL_CNT, wrVal);
    }

    void setMpatFailCntPins(LTXC::Core::Register &reg, int measPins)
    {
	signed int wrVal = (measPins & PE_CAL_CTL_CH_EN) | PE_CAL_CTL_CH_EN_WE;
	reg.write(PE_CAL_CTL, wrVal);
    }

    void startMpatFailCnt(LTXC::Core::Register &reg)
    { reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_CNT_EN); }

    bool mpatFailCntDone(LTXC::Core::Register &reg)
    {
	if (simMode)
	{ return(true); }
	else
	{
	    int tempVal = reg.read(PE_CAL_FAIL_CNT) & PE_CAL_FAIL_CNT_CNT_EN;
	    if (tempVal != 0)
		printf(">>>>>ERROR<<<<< - MPT_TCalBase::mpatFailCntDone - fail counting NOT done!\n");

	    return(tempVal == 0);
	}
    }

    signed int readMpatFailCnt(LTXC::Core::Register &reg, signed int simCnt = 0)
    {
	if (simMode)
	{ return (simCnt); }
	else
	{
	    signed int tempVal = (reg.read(PE_CAL_FAIL_CNT) & PE_CAL_FAIL_CNT_FAIL_CNT) >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET;
	    return(tempVal);
	}
    }
    //getMpatFailCnts
    //  This function uses several of the above functions.
    //  It will give the caller how many samples saw < HALF_FAIL (zeroCnt) and how
    //  many samples saw > HALF_FAIL (oneCnt)
    signed int getMpatFailCnts(LTXC::Core::Register &reg, signed int &numZeros, signed int &numOnes, int numSamp, signed int simCnt)
    {
	signed int failCnt = 0;
	signed int failCntTot = 0;
	signed int prevCnt = -1;

	numZeros = 0;
	numOnes = 0;

	for (int sampNum = 0; sampNum < numSamp; sampNum++)
	{
	    startMpatFailCnt(reg);
	    Cosmos::MicroSecDelay::wait(500);

	    if (!mpatFailCntDone(reg))
		;  //__FIX_ME__  Need fail condition

	    failCnt = readMpatFailCnt(reg, simCnt);
	    failCntTot += failCnt;

	    if ((prevCnt == MPAT_FAIL_MAX) && (failCnt != prevCnt) && (prevCnt != -1))
	    {
		printf("DEBUG - MPT_TCalBase::getMpatFailCnts sample #%d = 0x%X, prevCnt = 0x%X\n", sampNum, failCnt, prevCnt);
		prevCnt = failCnt;
	    }

	    if (failCnt > MPAT_HALF_FAIL)
		numOnes++;
	    else if (failCnt < MPAT_HALF_FAIL)
		numZeros++;
	}
	return (signed int) failCntTot / numSamp;
    }

//================================
//Definitions for rate clock divider/delay LMK03020 and LMK01020
//
    typedef enum
    {
	CLK_DIV_SEL_NONE = 0,  //don't select either delay or divider
	CLK_DIV_DLY_SHFT = 4,  //Shift value for delay setting
	CLK_DIV_DIV_SHFT = 8,  //Shift value for divider setting

	CLK_DIV_CLK_EN = 0x10000,   //Enable clock output
	CLK_DIV_SEL_DIV = 0x20000,  //Enable divider
	CLK_DIV_SEL_DLY = 0x40000,  //Enable delay
	CLK_DIV_SEL_BOTH = 0x60000  //Enable both divider and delay
    } clkDivDefs;

    typedef enum
    {
	clk200VarSel,
	clk200FixSel
    } clk200Type;

    typedef enum
    {
	//Selects which register in the LMK01020 to write to
	RATE_CLK_RXCK_SEL = 0,
	RATE_CLK_TXCK1_SEL = 1,  //TXCK and ALTXCK for 'right side' ports 2, 3, 5 & 6
	RATE_CLK_TXCK2_SEL = 2,  //TXCK and ALTXCK for 'left side' ports 0, 1, & 4
	//The registers 3 through 0x7 are put here for information ONLY.  It is
	//recommended that they NOT be used by DCV
	RATE_CLK_NC1_SEL = 3,
	RATE_CLK_NC2_SEL = 4,
	RATE_CLK_DDS_SEL = 5,
	RATE_CLK_FPGA_SEL = 6,
	RATE_CLK_MOON_SEL = 7
    } rateClkCtlSel;

//
//END - Definitions for rate clock divider/delay LMK03020
//================================

    //setClkRateReg - Used for updating the divider and/or delay on the chosen clock
    void setClkRateReg(LTXC::Core::Register &reg, rateClkCtlSel whichClk, int divVal, int dlyVal)
    {
	if (whichClk > RATE_CLK_NC2_SEL)
	{
	    printf("ERROR - Attempt to program SYSTEM Rate Clock!\n");
	    return;
	}

	int wrDat = +whichClk | CLK_DIV_CLK_EN;

	//NOTE: The devide value is as follows when programmed into
	//the register:
	//0x100 = div 2
	//0x200 = div 4
	//0x400 = div 8
	//etc.
	//Therefore, we need to bit shift the requested divisor by one
	//to convert it to the correct register value
	if (divVal > 0)
	    wrDat |=  CLK_DIV_SEL_DIV | ((divVal >> 1) << CLK_DIV_DIV_SHFT);

	//NOTE: The divide is programmed in number of 150pS steps
	if (dlyVal > 0)
	    wrDat |= CLK_DIV_SEL_DLY |  (dlyVal << CLK_DIV_DLY_SHFT);

	reg.write(RATE_CLKDIV, wrDat);
    }

    void initPortPinGroups(const utl_IPinML& iPins, bool clockVernCal = false)
    {
	// ========== Begin pin group creation ==========

	//The following instrument channels correspond to data phasers that
	//need to be calibrated:
	//   TX      =  0, 12, 24, 36, 48, 60, 69, 72, 81
	//   TX Port =  0,  1,  2,  3,  4,  5,  6,  7,  8
	//
	//   ATX      =  10, 22, 34, 46, 58, 70, 82
	//   ATX Port =   0,  1,  2,  3,  4,  5,  6,
	//
	//   RX      =  0, 10, 12, 22, 24, 34, 36, 46, 48, 58, 60, 68, 72, 80
	//   RX Port =  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13
	//
	//Iterate over the IPinML to build a sub-groups
	std::set<int> chSlotSet;
	int chNum, slot;

	allMptPins_PinMl = NULL;
	fpgaPortsTX_PinMl = NULL;
	fpgaPortsRX_PinMl = NULL;

	for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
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
		    allMptPins_PinMl += tempPinM;

		    if (clockVernCal)
		    {
			if ((chNum % MAX_CHANNELS_PER_PORT_MP1) == 0)
			{
			    fpgaPortsTX_PinMl += tempPinM;
			    fpgaPortsRX_PinMl += tempPinM;
			}
			if ((chNum % MAX_CHANNELS_PER_PORT_MP1) == 10)
			{ fpgaPortsATX_PinMl += tempPinM; }
		    }
		    else
		    {
			if ((chNum % MAX_CHANNELS_PER_PORT_MP1) == 0)
			{
			    fpgaPortsTX_PinMl += tempPinM;
			    fpgaPortsRX_PinMl += tempPinM;
			}
			if ((chNum % MAX_CHANNELS_PER_PORT_MP1) == 10)
			{
			    fpgaPortsTX_PinMl += tempPinM;
			    if (chNum < 60)
			    { fpgaPortsRX_PinMl += tempPinM; }
			}
			if ((chNum == 69) || (chNum == 81))
			{
			    //Special case for TX/RX on ports 5 & 6 in bit cell cal
			    fpgaPortsTX_PinMl += tempPinM;
			    fpgaPortsRX_PinMl += tempPinM;
			}
			if ((chNum == 70) || (chNum == 82))
			{
			    //Special case for RX on ports 5 & 6 in bit cell cal
			    fpgaPortsRX_PinMl += tempPinM;
			}
		    }
		}
	    }
	}  //end pin group setup loop

	allMptPins = UTL_GetInternalPinML(allMptPins_PinMl);
	fpgaPortsTX_Pins = UTL_GetInternalPinML(fpgaPortsTX_PinMl);
	if (clockVernCal)
	{ fpgaPortsATX_Pins = UTL_GetInternalPinML(fpgaPortsATX_PinMl); }
	fpgaPortsRX_Pins = UTL_GetInternalPinML(fpgaPortsRX_PinMl);

	if (debugPrint())
	{
	    for (utl_IPinMLIter tempIter (allMptPins.Begin()); !tempIter.End(); ++tempIter)
	    {
		//Populate rsrc from iPins
		Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
		slot = rsrc.getSlotId();
		chNum = rsrc.getInstrRelativeId();
		printf("MPT_TCalBase::initPortPinGroups -- added allPins slot %d, pin %d\n", slot, chNum);
	    }

	    for (utl_IPinMLIter tempIter (fpgaPortsTX_Pins.Begin()); !tempIter.End(); ++tempIter)
	    {
		//Populate rsrc from iPins
		Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
		slot = rsrc.getSlotId();
		chNum = rsrc.getInstrRelativeId();
		printf("MPT_TCalBase::initPortPinGroups -- added TX pin slot %d, pin %d\n", slot, chNum);
	    }

	    for (utl_IPinMLIter tempIter (fpgaPortsATX_Pins.Begin()); !tempIter.End(); ++tempIter)
	    {
		//Populate rsrc from iPins
		Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
		slot = rsrc.getSlotId();
		chNum = rsrc.getInstrRelativeId();
		printf("MPT_TCalBase::initPortPinGroups -- added ATX pin slot %d, pin %d\n", slot, chNum);
	    }

	    for (utl_IPinMLIter tempIter (fpgaPortsRX_Pins.Begin()); !tempIter.End(); ++tempIter)
	    {
		//Populate rsrc from iPins
		Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
		slot = rsrc.getSlotId();
		chNum = rsrc.getInstrRelativeId();
		printf("MPT_TCalBase::initPortPinGroups -- added RX pin slot %d, pin %d\n", slot, chNum);
	    }
	}
    }  //MPT_TCalBase::initPinGroups

    bool SeqSetup(Core::Resource &rsrc)
    {
	bool status=true;

	//----------------------------------------------------
	// Sequencer setup
	//----------------------------------------------------
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
	    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	    reg.setResource(hwc.getResource());

	    //Disable force mode if in effect
	    reg.write(PE_TX_FRC_MODE, 0);
	    reg.write(PE_TX_FRC, 0);

	    // Halt the CPU and turn off AUX_MEM, clear the error bits
	    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
	    reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
	    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
	    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
		      VGEN_CSR_AUX_MEM_LB_WE |
		      VGEN_CSR_AUX_MEM_LEN_WE);
	}

	return status;
    }

    std::map < int, std::map<int, int> > datMapCoarse; // [pin][searchStep][failCnt]
    std::map < int, std::map<int, int> > datMapMed; // [pin][searchStep][failCnt]
    std::map < int, std::map<int, int> > datMapFine; // [pin][searchStep][failCnt]
    int searchIter = 0;  //0 = coarse, 1 = med, 2 = fine

    int _clkDivAdj(0);

};  //end of anonymous namespace

MPT_PhaserCheck::MPT_PhaserCheck()
{
    debugEnable = false;
}

MPT_PhaserCheck::MPT_TCalFreqs::MPT_TCalFreqs()
{
    // ======================================
    // Initialize cal frequency data
    // ======================================
    //NOTE: For the following
    //FTW = (2^Bits * FOut) / RefClk
    //FTW = (2^48 * 12.5MHz) / RefClk

    //NOTE: User FTW LSB is bit 32 or 4294967296
    //NOTE: RefClk is a Freq / 4
    //533MHz  FTW = (281474976710656 * 12500000) / 133.333333MHz = 26388279066626
    //1066MHz FTW = (281474976710656 * 12500000) / 266.666666MHz = 13194139533312

                           //Freq               UI                  FTW
    _calFreqs[0].freqName = "533MHz";
    _calFreqs[0].freqVal  =  533333333.3333;   //1.875000000e-9    26388279066626

    _calFreqs[1].freqName = "640MHz";
    _calFreqs[1].freqVal  =  640000000.0000;   //1.562500000e-9    21990232555520

    _calFreqs[2].freqName = "800MHz";
    _calFreqs[2].freqVal  =  800000000.0000;   //1.250000000e-9    17592186044416

    _calFreqs[3].freqName = "1066MHz";
    _calFreqs[3].freqVal  =  1066666666.6666;  //0.937500000e-9    13194139533312

    //Populate UI values (periods)
    for (freqList::iterator flItr = _calFreqs.begin(); flItr != _calFreqs.end(); flItr++)
	(*flItr).second.perVal   = 1 / (*flItr).second.freqVal;
}

void MPT_PhaserCheck::loadPat(const utl_IPinML& iPins)
{
    Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

    std::string fileName = GetPatternFilePath("mpt","bitCellCal.pat");
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, slotRsrc);
    SeqSetup(slotRsrc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);
    loader->load(fileName.c_str(), hwc, true);

    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher pushit2(hwc, slotRsrc);
    reg.setResource(hwc.getResource());  //Set reg to current resource
    reg.write(STARTUP_DLY, 0);  //Make sure this is 0
    reg.write(ST_LAT_DLY, 0);  //Make sure this is 0
}

void MPT_PhaserCheck::startPat(LTXC::Core::HWContext &hwc, char const *seqName)
{
//    printf(" MPT_PhaserCheck::startPat - starting pattern %s\n", seqName);

    //                          timeout, doStartBurst
  loader->start(seqName, hwc, 0 /*0=Don't wait for pattern to finish*/,     true);
}

bool MPT_PhaserCheck::stopPat(LTXC::Core::HWContext &hwc)
{
//    printf("MPT_PhaserCheck::stopPat  stopping pattern\n");

    loader->abort(hwc);

#if 0
    bool const isSim(Core::TesterBusIf().isSimMode());
    Core::Register &reg(hwc.getRegister());  //Used for register access
    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
      Core::HWContext::ResourcePusher pushit(hwc, *rtr);
      reg.setResource(hwc.getResource());

//    printf("MPT_PhaserCheck::stopPat  VGEN_CSR before pat abort = %d\n", (reg.read(VGEN_CSR) & 3));
//    printf("<<<<DEBUG before abort>>>> MPAT_FPGA_REV = 0x%X\n", reg.read(MPAT_FPGA_REV));

      Core::HwStatus::ItemPtr patBusy(reg.getStatusItem("PAT_RUN_EN")); // do not rely on transient PAT_BUSY
      Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
      if (!isSim) {
        tag->append(Core::HwStatus::Event(patBusy, Core::HwStatus::IsClear), 20e3); //20ms
      }
      hwc.usDelay() |= tag.get();
    }
    hwc.usDelay().wait(); // wait for clear of run_en bit (pat not busy) on all segments

    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
      Core::HWContext::ResourcePusher pushit(hwc, *rtr);
      reg.setResource(hwc.getResource());
      printf("<<<<DEBUG after abort>>>> MPAT_FPGA_REV = 0x%X\n", reg.read(MPAT_FPGA_REV));
      if (!isSim && reg.getStatusItem("PAT_RUN_EN")->isSet()) {
        printf("MPT_PhaserCheck::stopPat <<<<ERROR>>> never saw sequencer go non-busy!  last read of VGEN_CSR = %d\n", reg.read(VGEN_CSR));
        return false;
      }
    }
#endif
    return true;
}


void MPT_PhaserCheck::printError(int errKey, const char* measName, signed int testID, const char* freqName)
{
    const char* err1 = "Bit Cell Align search ";
    const char* err2 = " ERROR - ";
    char msg1[128], msg2[128];

    snprintf(msg1, sizeof(msg1), "%s %s", err1, measName);

    switch(errKey)
    {
    case invalid_SrchRsrc:
	snprintf(msg2, sizeof(msg2), "%s Invalid search resource!\n", err2);
	break;
    case failCntrNotDone:
	snprintf(msg2, sizeof(msg2), "%s MPAT fail counter still busy!\n", err2);
	break;
    case noEdgeFound:
	snprintf(msg2, sizeof(msg2), "%s Search did not find edge for frequency %s", err2, freqName);
	break;
    case firstIterDone:
	snprintf(msg2, sizeof(msg2), "%s Search exit on first iteration for frequency %s", err2, freqName);
	break;
    case txVernValWrap:
	snprintf(msg2, sizeof(msg2), "%s TX vernier value wrapped for frequency %s", err2, freqName);
	break;
    default:
	snprintf(msg2, sizeof(msg2), "UNKNOWN ERROR!!!!!");
    }

    DCV::GenericDlog::DLogFailMessage(m_slot, m_chan, testID, msg1, msg2);
}

signed int MPT_PhaserCheck::bitCellSearch(LTXC::PortRsrcIter &srchPinIter,      //Pin(s) to search
				     int searchRsrc,              //What are we searching with
				     searchDir srchDir,           //Direction of search
				     signed int clkVernStart,           //Starting value for clock delay vernier
				     signed int phaserStart,            //Starting value for data phaser
				     signed int searchStep,             //What is the step in bits
				     signed int failSig,                //What is the expected fail count
				     signed int failMax,                //What is the max expected fail count
				     bool prcntFail,              //Are we looking for a percentage of fails
				     LTXC::Core::Resource &specRsrc)
{
    if (searchRsrc >= search_MAX)
    { return(invalid_SrchRsrc); }

    int loopCnt = 0, maxLoop = (searchStep == 1) ? 512 : 50;  //__FIX_ME__  1024 is for RX cal - why?
    signed int failCnt;
    signed int simFailCnt = failSig;
    //signed int txClkDlyVal = clkVernStart;  //Initial starting value for TXCK Delay
    //signed int phaserVal = phaserStart;
    signed int minVal = 0;
    signed int maxVal = ((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser) || (searchRsrc == search_RxPhaser)) ? 0x3F : 0xFFF;
    unsigned int searchReg, clockReg;
    signed int searchVal;
    bool retryPhaser(true);

    switch (searchRsrc)
    {
    case search_TxClkDly:
	searchReg = TX_CLK_DIV_OS;
	searchVal = clkVernStart;
	clockReg = TX_CLK_DIV_OS;
	break;
    case search_TxClkDlyForRx:
	searchReg = TX_PORT2PORT_DESKEW;
	searchVal = clkVernStart;
	clockReg = TX_PORT2PORT_DESKEW;
	maxLoop = 512;
	break;
    case search_AltClkDly:
	searchReg = TX_CLK_DIV_OS;
	searchVal = clkVernStart;
	clockReg = TX_CLK_DIV_OS;
	break;
    case search_RxClkDly:
	searchReg = RX_CLK_DIV_OS;
	searchVal = clkVernStart;
	clockReg = RX_CLK_DIV_OS;
	break;
    case search_ClkDlyTxRxPair:
	//NOTE: The vars searchReg and clockReg are not used in search_ClkDlyTxRxPair
	searchReg = RX_T0_OFFSET_PE;  //RX_CLK_DIV_OS;
	searchVal = clkVernStart;
	clockReg = RX_T0_OFFSET_PE;  //RRX_CLK_DIV_OS;
	maxLoop = 1024;
	break;
    case search_TxPhaser:
	searchReg = PE_TX_PHASE;
	searchVal = phaserStart;
	clockReg = TX_CLK_DIV_OS;
	break;
    case search_AltPhaser:
	searchReg = PE_TX_PHASE;
	searchVal = phaserStart;
	clockReg = TX_CLK_DIV_OS;
	break;
    case search_RxPhaser:
	searchReg = PE_RX_PHASE;
	searchVal = phaserStart;
	clockReg = RX_CLK_DIV_OS;
	break;
    }

    bool loopDone = false;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    Core::HWContext::ResourcePusher pushFirst(hwc, *srchPinIter);
    reg.setResource(hwc.getResource());  //Set reg to current resource

    switch (searchRsrc)
    {
    case search_ClkDlyTxRxPair:
	{
	    searchVal = clkVernStart;
	    //If the current RXCK delay > 0 then we need to tweak the TXCK by the
	    //same delta between RXCK and the search start
	    if (searchVal > 0)
	    {
		signed int txClkWr = clkVernStart * 4;  //__FIX_ME  need to calc TX dly based on LSB
		signed int rxClkWr = clkVernStart;
		reg.write(TX_T0_OFFSET_PE, txClkWr);
		reg.write(RX_CLK_DIV_OS, rxClkWr);

		if (ctlSpecial)
		{
		    //Update special pin delay
		    Core::HWContext::ResourcePusher tmpPush(hwc, specRsrc);
		    reg.setResource(hwc.getResource());  //Set reg to current resource

		    signed int atxClkWr = clkVernStart * 4;  //__FIX_ME  need to calc TX dly based on LSB
		    reg.write(TX_T0_OFFSET_PE, atxClkWr);

		    //Reset context
		    Core::HWContext::ResourcePusher tmpPush2(hwc, *srchPinIter);
		    reg.setResource(hwc.getResource());  //Set reg to current resource

		}
	    }

	}
	break;
    case search_TxClkDlyForRx:
	reg.write(searchReg, clkVernStart);
	break;
    case search_TxPhaser:
    case search_AltPhaser:
	{
	    reg.write(clockReg, clkVernStart);
	    reg.write(clockReg, clkVernStart);  //__HACK__HACK__HACK  re-write
	    signed int rdVern = reg.read(clockReg) & 0xFFF;
	    if (rdVern != clkVernStart)
		printf("<<<<<ERROR MPT_PhaserCheck::bitCellSearch>>>>> clock vernier reads back 0x%X - was programmed to 0x%X\n", rdVern, clkVernStart);
	    reg.write(searchReg, phaserStart);
	}
	break;
    case search_RxPhaser:
	    reg.write(searchReg, phaserStart);
	break;
    default:
	{
	    reg.write(searchReg, clkVernStart);
	    reg.write(searchReg, clkVernStart);  //__HACK__HACK__HACK  re-write
	    signed int rdVern = reg.read(searchReg) & 0xFFF;
	    if (rdVern != clkVernStart)
		printf("<<<<<ERROR MPT_PhaserCheck::bitCellSearch>>>>> clock vernier reads back 0x%X - was programmed to 0x%X\n", rdVern, clkVernStart);
	    reg.write(PE_TX_PHASE, phaserStart);
	}
    }

    if (!simMode)
    { Cosmos::MicroSecDelay::wait(100); }  //1uS


    LTXC::Core::RsrcItemIter srchRsrc(*srchPinIter);
    int srchChan = srchRsrc.getInstrRelativeId();
    int srchPort = srchChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number;
    //bool rxDebug = false;

    if (debugPrint() & BITCELL_DEBUG_SEARCH)
    {
	if (((_debugPin == -1) || (srchChan == _debugPin)) && (searchRsrc == search_RxClkDly))
	{
	    printf("RX search using pin %d, port %d\n", srchChan, srchPort);

	    /*if (srchPort > 4)
		rxDebug = true;*/
	}
    }

    signed int localTxClkDly = 0;
    signed int localAtxClkDly = 0;
    bool debugHeader = false;

    do
    {
	if (searchRsrc == search_ClkDlyTxRxPair)
	{
	    if ((debugPrint() & BITCELL_DEBUG_SEARCH2) && ((srchChan > 67) && (srchChan < 71)))
	    {
		printf("Searching with channel %d\n", srchChan);

		if (srchChan == 69)
		    DCV::GenericDlog::DLog(23456,
					   m_slot, srchChan,
					   1, 1, 1, 1,
					   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
					   "in search", 0);
	    }
	}

	if (loopCnt > 0)
	{
	    if (searchRsrc == search_ClkDlyTxRxPair)
	    {
		reg.write(TX_T0_OFFSET_PE, localTxClkDly);
		reg.write(RX_CLK_DIV_OS, searchVal);
		if (ctlSpecial)
		{
		    //Update special pin delay
		    Core::HWContext::ResourcePusher tmpPush(hwc, specRsrc);
		    reg.setResource(hwc.getResource());  //Set reg to current resource

		    reg.write(TX_T0_OFFSET_PE, localAtxClkDly);

		    //Reset context
		    Core::HWContext::ResourcePusher tmpPush2(hwc, *srchPinIter);
		    reg.setResource(hwc.getResource());  //Set reg to current resource
		}
	    }
	    else
	    {
		//NOTE: reg is set by localRsrcIter below
		reg.write(searchReg, searchVal);
		reg.write(searchReg, searchVal);  //__HACK__HACK__HACK  re-write
	    }
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(100); }  //was 1uS
	}

	int numSamp = 5;
	//Iterate over all pins
	for (LTXC::Core::RsrcItemIter localRsrcIter(*srchPinIter); !localRsrcIter.atEnd(); ++localRsrcIter)
	{
	    Core::HWContext::ResourcePusher pushit(hwc, *localRsrcIter);
	    reg.setResource(hwc.getResource());  //Set reg to current resource

	    int tempChan = localRsrcIter.getInstrRelativeId();
	    int modChan = tempChan % MAX_CHANNELS_PER_PORT_MP1;
	    if ((searchRsrc == search_TxClkDly) && (modChan > 9))
		break;

	    //Get current value of TXCK for display
	    //and RXCK together
	    if ((loopCnt == 0) && (searchRsrc == search_ClkDlyTxRxPair))
	    {
		localTxClkDly = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;
		if (ctlSpecial)
		{
		    //Get current special pin delay
 		    Core::HWContext::ResourcePusher tmpPush(hwc, specRsrc);
		    reg.setResource(hwc.getResource());  //Set reg to current resource

		    localAtxClkDly = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;

		    //Reset context
		    Core::HWContext::ResourcePusher tmpPush2(hwc, *localRsrcIter);
		    reg.setResource(hwc.getResource());  //Set reg to current resource
		}
	    }

	    //Average 5 fail counts
	    signed int zeroCnt, oneCnt;
	    failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, numSamp, simFailCnt);

	    if (searchIter == 0)
	        datMapCoarse[srchChan][loopCnt] = failCnt;
	    else if (searchIter == 1)
	        datMapMed[srchChan][loopCnt] = failCnt;
	    else if (searchIter == 2)
	        datMapFine[srchChan][loopCnt] = failCnt;

	    if (debugPrint() & BITCELL_DEBUG_SEARCH2)
	    {
		if ((_debugPin == -1) || (srchChan == _debugPin))
		{
		    if ((searchRsrc == search_TxClkDly) || (searchRsrc == search_AltClkDly))
		    {
			if (!debugHeader)
			{
			    printf("<<<<<search_TxClkDly>>>>> pin %d\n", tempChan);
			    printf("    TX_CLK_DIV_OS    fail count\n");
			    debugHeader = true;
			}
			printf("    0x%X            %d",
			       reg.read(TX_CLK_DIV_OS), failCnt);
		    }

		    if ((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser))
		    {
			if (!debugHeader)
			{
			    printf("<<<<<search_TxPhaser>>>>> pin %d\n", tempChan);
			    printf("    PE_TX_PHASE    fail count\n");
			    debugHeader = true;
			}
			printf("    0x%X            %d",
			       reg.read(PE_TX_PHASE), failCnt);
		    }

		    if (searchRsrc == search_TxClkDlyForRx)
		    {
			if (!debugHeader)
			{
			    printf("<<<<<search_TxClkDlyForRx>>>>> pin %d\n", tempChan);
			    printf("    TX_CLK_DLY_OS    TX_PORT2PORT_DESKEW    PE_TX_BIT_SHIFT   PE_TX_PHASE     fail count");
			    debugHeader = true;
			}
			printf("    0x%X          0x%X                  0x%X                   0x%X      %d\n",
			       reg.read(TX_CLK_DLY_OS),  reg.read(TX_PORT2PORT_DESKEW), reg.read(PE_TX_BIT_SHIFT), reg.read(PE_TX_PHASE),
			       failCnt);
		    }

		    if (searchRsrc == search_ClkDlyTxRxPair)
		    {
			if (!debugHeader)
			{
			    printf("<<<<<search_ClkDlyTxRxPair>>>>> pin %d\n", tempChan);
			    printf("    TX_CLK_DLY_OS    RX_CLK_DLY_OS    TX_T0_OFFSET_PE    RX_CLK_DIV_OS    PE_TX_BIT_SHIFT   PE_TX_PHASE     fail count\n");
			    debugHeader = true;
			}
			printf("    0x%X          0x%X          0x%X                  0x%X                 0x%X                   0x%X         %d\n",
			       reg.read(TX_CLK_DLY_OS), reg.read(RX_CLK_DLY_OS),
			       reg.read(TX_T0_OFFSET_PE), reg.read(RX_CLK_DIV_OS),
			       reg.read(PE_TX_BIT_SHIFT), reg.read(PE_TX_PHASE),
			       failCnt);
		    }

		    if (searchRsrc == search_RxPhaser)
		    {
			if (!debugHeader)
			{
			    printf("<<<<<search_RxPhaser>>>>> pin %d\n", tempChan);
			    printf("    TX_CLK_DLY_OS    RX_CLK_DLY_OS    TX_T0_OFFSET_PE    RX_CLK_DIV_OS    PE_RX_BIT_SHIFT   PE_RX_PHASE     fail count\n");
			    debugHeader = true;
			}
			printf("    0x%X          0x%X          0x%X                  0x%X                 0x%X                   0x%X         %d\n",
			       reg.read(TX_CLK_DLY_OS), reg.read(RX_CLK_DLY_OS),
			       reg.read(TX_T0_OFFSET_PE), reg.read(RX_CLK_DIV_OS),
			       reg.read(PE_RX_BIT_SHIFT), reg.read(PE_RX_PHASE),
			       failCnt);
		    }
		}
	    }  //if debug print

	    //If doing phaser search only do first pin in group
	    if ((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser) || (searchRsrc == search_RxPhaser))
		break;
	}  //pin loop

	//Determine if we terminate the search
	if (prcntFail)
	{
	    double failPrcnt = (double)failCnt / failMax;
	    if ((((failSig == search_All_0s) || (failSig == search_NOT_All_1s)) && (failPrcnt <= 0.5)) ||
		(((failSig == search_All_1s)  || (failSig == search_NOT_All_0s)) && (failPrcnt >= 0.5)))
		loopDone = true;
	}
	else
	{
	    switch (failSig)
	    {
	    case search_All_0s:
		if (failCnt == 0)
		    loopDone = true;
		break;
	    case search_All_1s:
		if (failCnt == failMax)
		    loopDone = true;
		break;
	    case search_NOT_All_0s:
		if (failCnt != 0)
		    loopDone = true;
		break;
	    case search_NOT_All_1s:
		if (failCnt != failMax)
		    loopDone = true;
		break;
	    }
	}

	if (loopDone)
	{
	    if (simMode)
	    { return(0);  } //simBase + portNum);   //__FIX_ME__ need better sim val
	    else
	    {
		if (loopCnt == 0)
		{
		    printf("<<<<<DEBUG>>>>> failCnt = 0x%X at error condition.\n", failCnt);
		    printf("<<<<<DEBUG>>>>> PE_CAL_CTL = 0x%X at error condition.\n", reg.read(PE_CAL_CTL));
		    printf("<<<<<DEBUG>>>>> PE_CAL_FAIL_CNT = 0x%X at error condition.\n", reg.read(PE_CAL_FAIL_CNT));
		    //We shouldn't find loopDone condition on first iteration.
		    signed int clkVernVal = 0, phaserVal = 0;
		    if ((searchRsrc == search_TxPhaser) || (searchRsrc == search_TxClkDly) || (searchRsrc == search_TxClkDlyForRx))
		    {
			clkVernVal = reg.read(TX_CLK_DIV_OS) & 0xFFF;
			printf("<<<<<DEBUG>>>>> TX_CLK_DIV_OS = 0x%X at error condition.\n", clkVernVal);
			if (searchRsrc == search_TxPhaser)
			{
			    phaserVal = reg.read(PE_TX_PHASE) & 0xFFF;
			    printf("<<<<<DEBUG>>>>> PE_TX_PHASE = 0x%X at error condition.\n", phaserVal);
			}
		    }
		    else if ((searchRsrc == search_AltPhaser) || (searchRsrc == search_AltClkDly))
		    {
			clkVernVal = reg.read(TX_CLK_DIV_OS) & 0xFFF;
			printf("<<<<<DEBUG>>>>> TX_CLK_DIV_OS = 0x%X at error condition.\n", clkVernVal);
			if (searchRsrc == search_AltPhaser)
			{
			    phaserVal = reg.read(PE_TX_PHASE) & 0xFFF;
			    printf("<<<<<DEBUG>>>>> PE_TX_PHASE = 0x%X at error condition.\n", phaserVal);
			}
		    }
		    else
		    {
			clkVernVal = reg.read(RX_CLK_DIV_OS) & 0xFFF;
			printf("<<<<<DEBUG>>>>> RX_CLK_DIV_OS = 0x%X at error condition.\n", clkVernVal);
			if (searchRsrc == search_RxPhaser)
			{
			    phaserVal = reg.read(PE_RX_PHASE) & 0xFFF;
			    printf("<<<<<DEBUG>>>>> PE_RX_PHASE = 0x%X at error condition.\n", phaserVal);
			}
			if (searchRsrc == search_ClkDlyTxRxPair)
			{
			    clkVernVal = reg.read(TX_CLK_DIV_OS) & 0xFFF;
			    printf("<<<<<DEBUG>>>>> TX_CLK_DIV_OS = 0x%X at error condition.\n", clkVernVal);
			    clkVernVal = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;
			    printf("<<<<<DEBUG>>>>> TX_T0_OFFSE_PE = 0x%X at error condition.\n", clkVernVal);
			}
		    }
		    return(firstIterDone);
		}
		else
		{
		    if (searchRsrc == search_ClkDlyTxRxPair)
		    {
			if ((debugPrint()) && (srchChan == 69) && _specialSearch)
			    DCV::GenericDlog::DLog(34567,
						   m_slot, srchChan,
						   1, 1, 1, 1,
						   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
						   "in search, before return", 0);
		    }
		    return(searchVal);
		}
	    }
	}  //if loop done
	else
	{
	    if (debugPrint() & BITCELL_DEBUG_SEARCH2)
	    {
//		if (searchRsrc == search_ClkDlyTxRxPair)
//		    printf("<<<<<DEBUG>>>>>  Found a fail count of %d at vernier value %d, TX dly value %d, ", failCnt, searchVal, localTxClkDly);
//		else
//		    printf("<<<<<DEBUG>>>>>  Found a fail count of %d at vernier value %d, ", failCnt, searchVal);
	    }

	    if (srchDir == searchFwd)
	    {
		if (searchRsrc == search_ClkDlyTxRxPair)
		{
		    localTxClkDly +=  searchStep * 4;  //each step of RX_CLK_DIV_OS is approx 4 steps of TX_T0_OFFSET_PE
		    localAtxClkDly +=  searchStep * 4;  //
		    if (localTxClkDly > TX_T0_OFFSET_PE_VAL)
			return (txVernValWrap);
		}

		searchVal += searchStep;

		if (debugPrint() & BITCELL_DEBUG_SEARCH2)
		{
		    if ((_debugPin == -1) || (srchChan == _debugPin))
			printf("      incrementing ");
		}
	    }
	    else
	    {
		if (searchRsrc == search_ClkDlyTxRxPair)
		{
		    localTxClkDly -=  searchStep * 4;  //each step of RX_CLK_DIV_OS is approx 4 steps of TX_T0_OFFSET_PE
		    localAtxClkDly -=  searchStep * 4;  //
		    if (localTxClkDly < 0)
			return (txVernValWrap);
		}

		searchVal -= searchStep;

		if (debugPrint() & BITCELL_DEBUG_SEARCH2)
		{
		    if ((_debugPin == -1) || (srchChan == _debugPin))
			printf("      decrementing ");
		}
	    }

	    if (debugPrint() & BITCELL_DEBUG_SEARCH2)
	    {
		if ((_debugPin == -1) || (srchChan == _debugPin))
		{
		    if ((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser) || (searchRsrc == search_RxPhaser))
			printf("phaser\n");
		    else
			printf("vernier\n");
		}
	    }

	    if ((searchVal > maxVal) || (searchVal < minVal))
	    {
		if (searchRsrc == search_ClkDlyTxRxPair)
		    printf("<<<<<DEBUG>>>>>  EXITING SEARCH, last fail count of %d at search value 0x%X, TX dly value 0x%X\n", failCnt, searchVal, localTxClkDly);
		else
		{
		    _clkDivAdj = 0;
		    if ((retryPhaser) && ((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser)))
		    {
			//If we don't find a transition during the phaser search then back up the
			//TX_CLK_DIV_OS and try again.  This is to make up for the fact that some
			// phasers do not have enough span, especially at 533MHz.
			_phaserSpanIssue = true;
			if (debugPrint() & BITCELL_DEBUG_SEARCH2)
			{
			    printf("<<<<<DEBUG>>>>>  phaser transition not found - retrying......\n");
			    unsigned int txDly = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;
			    printf("<<<<<DEBUG>>>>>  oringal value of TX_PORT2PORT_DESKEW = 0x%X\n", reg.read(TX_PORT2PORT_DESKEW) );
			    printf("<<<<<DEBUG>>>>>  oringal value of TX_T0_OFFSET_PE = 0x%X\n", txDly);
			}
			unsigned int txClkDivOs = reg.read(TX_CLK_DIV_OS) & TX_CLK_DIV_OS_VAL;
			if (debugPrint() & BITCELL_DEBUG_SEARCH2)
			{ printf("<<<<<DEBUG>>>>>  oringal value of TX_CLK_DIV_OS = 0x%X\n", txClkDivOs); }

			//Make new starting value dependent on frequency
			switch (_curFreq)
			{
			case 0: _clkDivAdj = 24; break;
			case 1: _clkDivAdj = 20; break;
			case 2: _clkDivAdj = 16; break;
			case 3: _clkDivAdj = 12; break;
			}
			if (debugPrint() & BITCELL_DEBUG_SEARCH2)
			{ printf("<<<<<DEBUG>>>>>  TX/ATX clkDivAdj = %d\n", _clkDivAdj); }
			txClkDivOs -= _clkDivAdj;  //was 16;

			if (debugPrint() & BITCELL_DEBUG_SEARCH2)
			{ printf("<<<<<DEBUG>>>>>  new value of TX_CLK_DIV_OS = 0x%X\n", txClkDivOs); }

			if (txClkDivOs >= 0)
			    reg.write(TX_CLK_DIV_OS, txClkDivOs);
			else
			    reg.write(TX_CLK_DIV_OS, 0);

			loopCnt = 0;
			searchVal = phaserStart;


//    if (((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser) || (searchRsrc == search_RxPhaser)) || (debugPrint() & BITCELL_DEBUG_SEARCH))
    if (debugPrint() & BITCELL_DEBUG_SEARCH)
    {
	printf("\nDumping initial phaser search\n");
	LTXC::Core::RsrcItemIter srchRsrc(*srchPinIter);
	int srchChan = srchRsrc.getInstrRelativeId();
	std::map<int, int>::iterator
	    dMapC_itr(datMapCoarse[srchChan].begin());
	for (; dMapC_itr != datMapCoarse[srchChan].end(); dMapC_itr++)
	{
	    if ((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser) || (searchRsrc == search_RxPhaser))
	    { printf("Channel %d fail count at phaser value of %d = %d\n", srchChan, phaserStart + ((*dMapC_itr).first), (*dMapC_itr).second); }
	    else
	    { printf("Channel %d fail count at step %d = %d\n", srchChan, (*dMapC_itr).first, (*dMapC_itr).second); }
	}
	printf("\nDumping retry phaser search\n");

	datMapCoarse.clear();
    }
			retryPhaser = false;
		    }
		    else
		    {
		    printf("<<<<<DEBUG>>>>>  EXITING SEARCH, last fail count of %d at search value 0x%X\n", failCnt, searchVal);
		return(noEdgeFound);
	    }
		}
	    }

	    loopCnt++;

	    if (loopCnt == maxLoop)
	    { return(noEdgeFound); }
	}
    } while (!loopDone && (loopCnt < maxLoop));

    return(noEdgeFound);
}  //MPT_PhaserCheck::bitCellSearch


//MPT_PhaserCheck::bitCellSearch
//Does the 'zig-zag' search pattern
//signed int MPT_PhaserCheck::bitCellSearch(LTXC::Core::RsrcItemIter &srchPinIter,      //Pin(s) to search
signed int MPT_PhaserCheck::bitCellSearch(LTXC::PortRsrcIter &srchPinIter,      //Pin(s) to search
				     int searchRsrc,              //What are we searching with
				     signed int clkVernSt,              //Starting point for search
				     signed int phaserSt,               //Starting point for search
				     signed int failSig,                //What is the expected fail count
				     signed int failMax,                //What is the maximum fail count
				     bool prcntFail,              //Are we looking for a percentage of fails
				     LTXC::Core::Resource &specRsrc)
{
    if (searchRsrc >= search_MAX)
    { return(invalid_SrchRsrc); }

    int coarseSrch, medSrch, fineSrch = 1;
    switch (searchRsrc)
    {
    case search_TxPhaser:
    case search_AltPhaser:
    case search_RxPhaser:
	coarseSrch =  1;
	medSrch =  1;
	_phaserSpanIssue = false;
	break;
    case search_RxClkDly:
	coarseSrch =  1;  //was 4
	medSrch =  1;
	break;
    case search_TxClkDlyForRx:
	coarseSrch =  16;
	medSrch =  8;
	fineSrch = 4;
	break;
    case search_ClkDlyTxRxPair:
	coarseSrch =  16;
	medSrch =  8;
	fineSrch = 4;
	break;
    default:
	coarseSrch =  32;
	medSrch =  9;
    }

    int phaserVal = phaserSt;
    int clkVernVal = clkVernSt;

    datMapCoarse.clear();
    datMapMed.clear();
    datMapFine.clear();
    searchIter = 0;

    int searchRslt = bitCellSearch(srchPinIter,   //Pin(s) to search
				   searchRsrc,    //What are we searching with
				   searchFwd,     //Direction of search
				   clkVernVal,    //Starting value for clock delay vernier
				   phaserVal,     //Starting value for data phaser
				   coarseSrch,    //Search step size
				   failSig,       //What is the expected fail count
				   failMax,
				   prcntFail,     //Look for percentage of fails?
				   specRsrc);


    if (searchRslt < 0)
	printf("COARSE SEARCH FAIL\n");

    if (debugPrint() & BITCELL_DEBUG_SEARCH)
	printf("Initial coarse search value = %d\n", searchRslt);

//    if (((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser) || (searchRsrc == search_RxPhaser)) || (debugPrint() & BITCELL_DEBUG_SEARCH))
    if (debugPrint() & BITCELL_DEBUG_SEARCH)
    {
	LTXC::Core::RsrcItemIter srchRsrc(*srchPinIter);
	int srchChan = srchRsrc.getInstrRelativeId();
	std::map<int, int>::iterator
	    dMapC_itr(datMapCoarse[srchChan].begin());
	for (; dMapC_itr != datMapCoarse[srchChan].end(); dMapC_itr++)
	{
	    if ((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser) || (searchRsrc == search_RxPhaser))
	    { printf("Channel %d fail count at phaser value of %d = %d\n", srchChan, phaserSt + ((*dMapC_itr).first), (*dMapC_itr).second); }
	    else
	    { printf("Channel %d fail count at step %d = %d\n", srchChan, (*dMapC_itr).first, (*dMapC_itr).second); }
	}
    }

    if ((searchRsrc == search_RxClkDly) || (searchRsrc == search_RxPhaser))  //Only do first search for now
	return(searchRslt);

    signed int newFailSig;
    switch (failSig)
    {
    case search_All_0s:
	newFailSig = search_NOT_All_0s;
	break;
    case search_All_1s:
	newFailSig = search_NOT_All_1s;
	break;
    case search_NOT_All_0s:
	newFailSig = search_All_0s;  //search_NOT_All_1s;
	break;
    case search_NOT_All_1s:
	newFailSig = search_All_1s;  //search_NOT_All_0s;
	break;
    }

    //    bool prcntSrch = false; //((searchRsrc == search_TxPhaser) || (searchRsrc == search_AltPhaser)) ? false : true;
    signed int tmpFailSig = newFailSig;

    if (searchRslt >= 0)
    {

	if (_phaserSpanIssue)
	    return(searchRslt);
//	    return(63);

        searchIter = 1;

	searchDir tmpSrchDir = searchRev;
	switch (searchRsrc)
	{
	case search_TxPhaser:
	case search_AltPhaser:
	case search_RxPhaser:
	    if (searchRslt < 59)
		phaserVal = searchRslt + 3;
	    else if (searchRslt < 63)
		phaserVal = searchRslt + 1;
	    else
		return(63);  //63 is max phaser value
	    break;
	case search_ClkDlyTxRxPair:
 	    clkVernVal = searchRslt + (coarseSrch * 3);
	    break;
	case search_TxClkDlyForRx:
 	    clkVernVal = searchRslt + (coarseSrch * 2);
	    break;
	case search_TxClkDly:
	case search_AltClkDly:
	case search_RxClkDly:
 	    if ((searchRslt + coarseSrch) > 0x400)
	    {
		//We're too close to max to go forward by a coarseSrch value and search backwards
		//so move backwards by coarseSrch and search forwards again
		if (debugPrint() & BITCELL_DEBUG_SEARCH)
		    printf(">>>>> coarse search result of %d is too close to MAX clock vernier value - reversing MED search\n", searchRslt);
		clkVernVal = searchRslt - coarseSrch;
		tmpSrchDir = searchFwd;  //reverse direction
		tmpFailSig = failSig;    //revert to original
	    }
	    else
		clkVernVal = searchRslt + coarseSrch;
	    break;
	default:
 	    clkVernVal = searchRslt + coarseSrch;
	}

	int coarseSrchRslt = searchRslt;

	searchRslt = bitCellSearch(srchPinIter,   //Pin(s) to search
				   searchRsrc,    //What are we searching with
				   tmpSrchDir,     //Direction of search
				   clkVernVal,    //Starting value for clock delay vernier
				   phaserVal,     //Starting value for data phaser
				   medSrch,       //Search step size
				   tmpFailSig,    //What is the expected fail count
				   failMax,
				   prcntFail,     //Look for percentage of fails?
				   specRsrc);

	if (debugPrint() & BITCELL_DEBUG_SEARCH)
	{
	    LTXC::Core::RsrcItemIter srchRsrc(*srchPinIter);
	    int srchChan = srchRsrc.getInstrRelativeId();
	    std::map<int, int>::iterator
	    dMapM_itr(datMapMed[srchChan].begin());
	    for (; dMapM_itr != datMapMed[srchChan].end(); dMapM_itr++)
            {
              printf("Channel %d fail count at step %d = %d\n", srchChan, (*dMapM_itr).first, (*dMapM_itr).second);
            }
	}

	if (searchRslt < 0)
	{
	    printf("MED SEARCH FAIL\n");
	    printf("coarse search = 0x%d\n", coarseSrchRslt);
	    printf("Med search start = %d\n", clkVernVal);
	}
    }

    if ((searchRsrc == search_TxPhaser) ||
	(searchRsrc == search_AltPhaser) ||
	(searchRsrc == search_RxPhaser) ||
	(searchRsrc == search_ClkDlyTxRxPair) ||
	(searchRsrc == search_RxClkDly))
    {
	if (debugPrint() & BITCELL_DEBUG_SEARCH)
	    printf("Fine search value = %d\n", searchRslt);
    }
    else
    {
	if (debugPrint() & BITCELL_DEBUG_SEARCH)
	    printf("Medium search value = %d\n", searchRslt);

	if (searchRslt >= 0)
	{
	    searchDir tmpSrchDir;
	    if (searchRslt <= (medSrch * 2))
	    {
		//We're too close to 0 to back up by a medSrch value and search forward
		//so move forward by medSrch and search backwards again
		if (debugPrint() & BITCELL_DEBUG_SEARCH)
		    printf(">>>>> medSrch value of %d too close to 0 vernier value - reversing FINE search\n", searchRslt);
		clkVernVal = searchRslt + (medSrch * 3);
		tmpSrchDir = searchRev;
		searchRslt = bitCellSearch(srchPinIter,   //Pin(s) to search
					   searchRsrc,    //What are we searching with
					   tmpSrchDir,     //Direction of search
					   clkVernVal,    //Starting value for clock delay vernier
					   phaserVal,     //Starting value for data phaser
					   fineSrch,      //Search step size
					   tmpFailSig,      //What is the expected fail count
					   failMax,
					   prcntFail,        //Look for percentage of fails?
					   specRsrc);
	    }
	    else
	    {
		clkVernVal = searchRslt - (medSrch * 2);
		tmpSrchDir = searchFwd;
		searchRslt = bitCellSearch(srchPinIter,   //Pin(s) to search
					   searchRsrc,    //What are we searching with
					   tmpSrchDir,     //Direction of search
					   clkVernVal,    //Starting value for clock delay vernier
					   phaserVal,     //Starting value for data phaser
					   fineSrch,      //Search step size
					   failSig,      //What is the expected fail count
					   failMax,
					   prcntFail,        //Look for percentage of fails?
					   specRsrc);
	    }

	    if (searchRslt < 0)
		printf("FINE SEARCH FAIL\n");

	}

	if (debugPrint() & BITCELL_DEBUG_SEARCH)
	    printf("Fine search value = %d\n", searchRslt);
    }

    return(searchRslt);
}

void MPT_PhaserCheck::charTxAlign(const utl_IPinML& iPins, freqList::iterator& calFreq)
{
    //Set here and use for the whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Populate allPinRsrc from allMptPins
    const Core::Resource allPinRsrc(allMptPins.GetFilteredTesterBusResource());
    //Populate portRsrc from iPins
    const Core::Resource portRsrc(iPins.GetFilteredTesterBusResource());

//    char dlogMsg[128];
    int freqNum = (*calFreq).first;

//    std::string freqName = (*calFreq).second.freqName;
    double curPer = (*calFreq).second.perVal;

    if (debugPrint())
    {
	printf("curPer = %6.3fnS\n", curPer * 1e9);
    }

    charDataRZ[freqNum][0].firstVal = -1;
    charDataRO[freqNum][0].firstVal = -1;

    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
	m_slot = slotItr.getSlotId();
	if (m_slot == portRsrc.getSlotId())
	{
	    if (debugPrint())
		printf("charTxAlign : Initializing slot %d\n", m_slot);

	    reg.setResource(*slotItr);  //Set reg to current slot resource

	    reg.write(PE_DRV_CTL, PE_DRV_CTL_DIG_CON | PE_DRV_CTL_DIG_CON_WE);  //Enable usage of DA and EN path control.

	    reg.write(STARTUP_DLY, 0);  //Make sure this is 0
	    reg.write(ST_LAT_DLY, 0);  //Make sure this is 0

	    reg.write(T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset
	    reg.write(RX_T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset

	    reg.write(TX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
	    reg.write(RX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
	    reg.write(TX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset
	    reg.write(RX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset

	    reg.write(PE_TX_PHASE, 0);  //Set TX data phaser to initial value
	    reg.write(PE_RX_PHASE, 0);  //Set RX data phaser to initial value
	    reg.write(PE_TX_BIT_SHIFT, 0);  //Set TX bit shift to initial value
	    reg.write(PE_RX_BIT_SHIFT, 0);  //Set RX bit shift to initial value

	    reg.write(TX_CLK_DIV_OS, 0);  //Set TX clock divider offset
	    reg.write(RX_CLK_DIV_OS, 0);  //Set RX clock divider offset
	    reg.write(TX_CLK_DLY_OS, 0);  //
	    reg.write(RX_CLK_DLY_OS, 0);  //

	    reg.write(TX_PE_PHASE_ADJ, 0x100);  //__FIX_ME  correct default???
	    reg.write(RX_PE_PHASE_ADJ, 0x100);  //__FIX_ME  correct default???

	    //Select synchronous data path and DA FB
	    //NOTE: This removes the need to bypass the FD and FEA verniers
	    signed int wrDat = PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE |                    //Select SYNC data
		PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |  //Select SYNC data
		PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE;                                  //Select data FB
	    reg.write(PE_CH_DA_PATH_CTL, wrDat);

	    //Select asynchronous comp data path with internal feedback that by-passes all DA pin verniers
	    wrDat = PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE | PE_CH_CMP_PATH_CTL_SEL_ALT_CA | PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE;
	    reg.write(PE_CH_CMP_PATH_CTL, wrDat);

	    reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL_WE);  //Select 1/0 RX logging mode

	    reg.write(PE_TX_BIT_SHIFT, TX_BIT_SHIFT_DEFAULT);  //Make sure we're at default

	    setMpatFailCntWind(reg, PE_CAL_FAIL_CNT_BASE_CNT >> PE_CAL_FAIL_CNT_BASE_CNT_OFFSET);

//	    DCV::GenericDlog::DLog(0,
//				   m_slot, 0,
//				   0, 0, 0, 0,
//				   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
//				   "AFTER init setup", 0);

	    //Set up pin mask for 1/0 counting
	    for (PortRsrcIter portItr(portRsrc); !portItr.atEnd(); ++portItr)
	    {
		for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		{
		    m_slot = rItr.getSlotId();
		    m_chan = rItr.getInstrRelativeId();  //Core::RsrcItemIter(*portItr).getInstrRelativeId();

		    reg.setResource(*rItr);  //Set resource for current port

		    charDataRZ[freqNum][m_chan].failDat.resize(MAX_TX_CHAR_DAT);
		    charDataRO[freqNum][m_chan].failDat.resize(MAX_TX_CHAR_DAT);

		    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
		    //	    int fpgaPortNum = portNum;  //used for cal storage index and sim value calculation
		    int pin10 = (LTXC::MAX_CHANNELS_PER_PORT_MP1 + (portNum  * LTXC::MAX_CHANNELS_PER_PORT_MP1)) - 2;
		    int calPins = 0;

		    if ((m_chan == 69) || (m_chan == 81))
		    {
			//This is a TX pin, special for ports 5 & 6, with a unique fail mask
			calPins = 0x200;
		    }
		    else if (m_chan == pin10)
		    {
			//		failMax = FAIL_MAX_PER_PORT;  //1 pin per FPGA port
			calPins = 0x400;
		    }
		    else
			calPins = 0x1FF;

		    setMpatFailCntPins(reg, calPins);  //Select pins to count transitions on
		}
	    }

	    //Take 'RZ' data
	    if (!simMode)
	    {
		Core::HWContext::ResourcePusher pushit(hwc, *slotItr);

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

		startPat(hwc, "mySeq0101");  //Start 0101 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
		printf("Aquiring RZ char data.....\n");

	    for (int clkDivVal = 0; clkDivVal < MAX_TX_CHAR_DAT; clkDivVal++)
	    {
		reg.setResource(*slotItr);  //Set reg to current slot resource

		reg.write(TX_CLK_DIV_OS, clkDivVal);  //Write whole card
		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

		for (PortRsrcIter portItr(portRsrc); !portItr.atEnd(); ++portItr)
		{
		    //Now iterate over all pins in portItr
		    for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		    {
			m_slot = rItr.getSlotId();
			m_chan = rItr.getInstrRelativeId();

			reg.setResource(*rItr);  //Set resource for current port

			startMpatFailCnt(reg);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

			//Average 5 fail counts
			signed int zeroCnt, oneCnt;
			charDataRZ[freqNum][m_chan].failDat[clkDivVal] =  getMpatFailCnts(reg, zeroCnt, oneCnt, 5, 0);

			if (debugPrint() & BITCELL_DEBUG_TX_CHAR_BP)
			{
			    DCV::GenericDlog::DLog(0,
						   m_slot, m_chan,
						   charDataRZ[freqNum][m_chan].failDat[clkDivVal], 0, 0, 10000,
						   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
						   "RZ Char", 0);
			}
		    }
		}  //port loop
	    }  //clock delay loop

	    if (!simMode)
	    {
		Core::HWContext::ResourcePusher pushit(hwc, *slotItr);

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

		startPat(hwc, "mySeq1010");  //Start 1010 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }


	    //Take 'RO' data
	    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
		printf("Aquiring RO char data.....\n");

	    for (int clkDivVal = 0; clkDivVal < MAX_TX_CHAR_DAT; clkDivVal++)
	    {
		Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
		reg.setResource(*slotItr);  //Set reg to current slot resource

		reg.write(TX_CLK_DIV_OS, clkDivVal);  //Write whole card
		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

		for (PortRsrcIter portItr(portRsrc); !portItr.atEnd(); ++portItr)
		{
		    //Now iterate over all pins in portItr
		    for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		    {
			m_slot = rItr.getSlotId();
			m_chan = rItr.getInstrRelativeId();

			reg.setResource(*rItr);  //Set resource for current port

			//Average 5 fail counts
			signed int zeroCnt, oneCnt;
			charDataRO[freqNum][m_chan].failDat[clkDivVal] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, 0);
 		    }
		}  //port loop
	    }  //clock delay loop

	    if (!simMode)
	    {
		Core::HWContext::ResourcePusher pushit(hwc, *slotItr);

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
	    }

	    for (PortRsrcIter portItr(portRsrc); !portItr.atEnd(); ++portItr)
	    {
		//Iterate over all pins in portItr
		for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		{
		    reg.setResource(*rItr);  //Set reg to current resource

		    m_slot = rItr.getSlotId();
		    m_chan = rItr.getInstrRelativeId();
		    int modChan = m_chan % MAX_CHANNELS_PER_PORT_MP1;
		    int failMax = 9216;
		    if ((modChan == 10) || (m_chan == 69) || (m_chan == 81))
			failMax = 1024;

		    bool transFoundRZ = false;
		    bool transFoundRO = false;
		    bool datOK = true;

		    //print out full fail counts
 		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
		    {
			printf("CH %d  ", m_chan);
			for (int clkDivVal = 0; clkDivVal < MAX_TX_CHAR_DAT; clkDivVal++)
			    printf("%d ",  charDataRZ[freqNum][m_chan].failDat[clkDivVal]);
			printf("\n");

			printf("          ");
			for (int clkDivVal = 0; clkDivVal < MAX_TX_CHAR_DAT; clkDivVal++)
			{
			    if ((clkDivVal % 10) == 0)
				printf("|                   ");
			}
			printf("\n");
		    }

 		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			printf("CH %2d  RZ ", m_chan);

		    charDataRZ[freqNum][m_chan].first0 = -1;
		    charDataRZ[freqNum][m_chan].last0 = -1;
		    charDataRZ[freqNum][m_chan].first1 = -1;
		    charDataRZ[freqNum][m_chan].last1 = -1;

		    charDataRZ[freqNum][m_chan].firstVal = charDataRZ[freqNum][m_chan].failDat[0];
		    charDataRZ[freqNum][m_chan].lastVal = charDataRZ[freqNum][m_chan].failDat[MAX_TX_CHAR_DAT - 1];
		    for (int clkDivVal = 0; clkDivVal < MAX_TX_CHAR_DAT; clkDivVal++)
		    {
			if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] != charDataRZ[freqNum][m_chan].failDat[0])
			    transFoundRZ = true;

			if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] == 0)
			{
			    if (clkDivVal < 96)
			    {
				if (charDataRZ[freqNum][m_chan].first0 == -1)
				    charDataRZ[freqNum][m_chan].first0 = clkDivVal;
				charDataRZ[freqNum][m_chan].last0 = clkDivVal;
			    }
			    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
				printf("0 ");
			}
			else if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] == failMax)
			{
			    if (clkDivVal < 96)
			    {
				if (charDataRZ[freqNum][m_chan].first1 == -1)
				    charDataRZ[freqNum][m_chan].first1 = clkDivVal;
				charDataRZ[freqNum][m_chan].last1 = clkDivVal;
			    }
			    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
				printf("1 ");
			}
			else if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			{
			    if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] > (failMax / 2))
				printf("> ");
			    else if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] < (failMax / 2))
				printf("< ");
			    else
				printf("+ ");
			}
		    }
 		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			printf("\n");

		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			printf("CH %2d  RO ", m_chan);

		    charDataRO[freqNum][m_chan].first0 = -1;
		    charDataRO[freqNum][m_chan].last0 = -1;
		    charDataRO[freqNum][m_chan].first1 = -1;
		    charDataRO[freqNum][m_chan].last1 = -1;

		    charDataRO[freqNum][m_chan].firstVal = charDataRO[freqNum][m_chan].failDat[0];
		    charDataRO[freqNum][m_chan].lastVal = charDataRO[freqNum][m_chan].failDat[MAX_TX_CHAR_DAT - 1];

		    for (int clkDivVal = 0; clkDivVal < MAX_TX_CHAR_DAT; clkDivVal++)
		    {
			if (charDataRO[freqNum][m_chan].failDat[clkDivVal] != charDataRO[freqNum][m_chan].failDat[0])
			    transFoundRO = true;

			if (charDataRO[freqNum][m_chan].failDat[clkDivVal] == 0)
			{
			    if (clkDivVal < 96)
			    {
				if (charDataRO[freqNum][m_chan].first0 == -1)
				    charDataRO[freqNum][m_chan].first0 = clkDivVal;
				charDataRO[freqNum][m_chan].last0 = clkDivVal;
			    }
			    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
				printf("0 ");
			}
			else if (charDataRO[freqNum][m_chan].failDat[clkDivVal] == failMax)
			{
			    if (clkDivVal < 96)
			    {
				if (charDataRO[freqNum][m_chan].first1 == -1)
				    charDataRO[freqNum][m_chan].first1 = clkDivVal;
				charDataRO[freqNum][m_chan].last1 = clkDivVal;
			    }

			    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
				printf("1 ");
			}
			else  if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			{
			    if (charDataRO[freqNum][m_chan].failDat[clkDivVal] > (failMax / 2))
				printf("> ");
			    else if (charDataRO[freqNum][m_chan].failDat[clkDivVal] < (failMax / 2))
				printf("< ");
			    else
				printf("+ ");
			}
		    }

		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			printf("\n");

		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
		    {
			printf("CH %d RZ  first 0 = %d, last 0 = %d, first 1 = %d, last 1 = %d\n",
			       m_chan,
			       charDataRZ[freqNum][m_chan].first0, charDataRZ[freqNum][m_chan].last0,
			       charDataRZ[freqNum][m_chan].first1, charDataRZ[freqNum][m_chan].last1);

			printf("CH %d RO  first 0 = %d, last 0 = %d, first 1 = %d, last 1 = %d\n",
			       m_chan,
			       charDataRO[freqNum][m_chan].first0, charDataRO[freqNum][m_chan].last0,
			       charDataRO[freqNum][m_chan].first1, charDataRO[freqNum][m_chan].last1);

			printf("\n");
		    }

		    //Check data validity
 		    if ((charDataRZ[freqNum][m_chan].failDat[0] == charDataRO[freqNum][m_chan].failDat[0]) &&
			((!transFoundRZ) && (!transFoundRO)))
			datOK = false;

 		    if ((charDataRZ[freqNum][m_chan].failDat[0] != 0) && (charDataRZ[freqNum][m_chan].failDat[0] != failMax) && (!transFoundRZ))
			datOK = false;

 		    if ((charDataRO[freqNum][m_chan].failDat[0] != 0) && (charDataRO[freqNum][m_chan].failDat[0] != failMax) && (!transFoundRO))
			datOK = false;

		    if (!datOK)
		    {
  			printf("First RZ = %d\n", charDataRZ[freqNum][m_chan].failDat[0]);
  			printf("Last RZ = %d\n", charDataRZ[freqNum][m_chan].failDat[MAX_TX_CHAR_DAT - 1]);
  			printf("First RO = %d\n", charDataRO[freqNum][m_chan].failDat[0]);
			printf("RZ transition  found = %d\n", transFoundRZ);
			printf("RO transition  found = %d\n", transFoundRO);

			DCV::GenericDlog::DLog(0,
					       m_slot, m_chan,
					       1, 0, 0, 0,
					       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
					       "ERROR IN DATA AQUISITION!", 0);
		    }
 		}  //pin loop
	    }  //port loop
	}
    }
}  //MPT_PhaserCheck::charTxAlign

void MPT_PhaserCheck::measTxEdges(const utl_IPinML& iPins, freqList::iterator& calFreq)
{
    //Initial setup:
    //1) Set TX/ATX clock rate to 1/2 (matches data rate)
    //2) Set data sequencer to output a 0101 clock pattern.
    //3) Set data phaser to 0.
    //4) Set TX/ATX clock vernier to 0
    //Cal:
    // 1) Search using TX_CLK_DIV_OS to find earliest point where MPAT FPGA sees all 1s (TXCK_Vern_E1)
    // 2) Set TX_CLK_DIV_OS to 1UI - 300pS
    // 3) Search using TX_CLK_DIV_OS to find latest point where MPAT FPGA sees all 1s (TXCK_Vern_L1)
    // 4) Set TX_CLK_DIV_OS to 0
    // 5) Set data sequencer to output a 1010 clock pattern.
    // 6) Search using TX_CLK_DIV_OS to find earliest point where MPAT FPGA sees all 0s (TXCK_Vern_E2)
    // 7) Set TX_CLK_DIV_OS to 1UI - 300pS
    // 8) Search using TX_CLK_DIV_OS to find latest point where MPAT FPGA sees all 0s (TXCK_Vern_L1)
    // 9) Set TX_CLK_DIV_OS to TXCK_Start
    //10) Search using TX_CLK_DIV_OS, looking at the results on the first pin in the group,
    //    to find earliest point where MPAT FPGA sees 50% 1s (SinglePin_TXCK_Vern_E1)
    //11) Set TX_CLK_DIV_OS to SinglePin_TXCK_Vern_E1
    //12) Set data sequencer to output a 1010 clock pattern.
    //13) Search using TX data phaser to find earliest point where MPAT FPGA sees 50% 1s (TX_Phaser_P1)
    //14) Search using TX_CLK_DIV_OS, looking at the results on the first pin in the group,
    //    to find earliest point where MPAT FPGA sees 50% 0s (SinglePin_TXCK_Vern_E3)
    //15) Set TX_CLK_DIV_OS to SinglePin_TXCK_Vern_E3
    //16) Set data sequencer to output a 0101 clock pattern.
    //17) Search using TX data phaser to find earliest point where MPAT FPGA sees 50% 0s (TX_Phaser_P2)
    //
    //Values calculated:
    //Vernier 0 = (min(TXCK_Vern_E1, TXCK_Vern_E2) + max(TXCK_Vern_L1, TXCK_Vern_L2)) / 2
    //PhaserMod = (TX_Phaser_P1 + TX_Phaser_P2) / 2
    //PhaserLSB =
    //
    //NOTE: There are actually two or three TX data phasers per PEIC port, sometimes referred to
    //as a phaser per FPGA port.
    //For PEIC ports 0 - 4 there are two TX FPGA ports.  The first port phaser is adjusted against
    //TX CK and the second port phaser is adjusted against ALT TX CK.  This means that there are
    //one set of TX cal data and one set of ALT TX cal data per PEIC port.
    //For PEIC ports 5 & 6 there are three TX FPGA ports.  The first two port's phasers are adjusted
    //against TX CK and the third phaser is adjusted against ALT TX CK.  This means that there
    //are two sets of TX cal data and one set of ALT TX cal data per PEIC port.
    //The phaser breakdown is:
    //Port 0 - 4: TX Phaser for pins 0 - 9
    //            ALT TX Phaser for pin 10
    //Port 5 & 6: TX Phaser for pins 0 - 8
    //            TX Phaser for pin 9
    //            ALT TX Phaser for pin 10
    //The steps where we're adjusting the TX clock mean that, on ports 5 & 6, we still need the
    //first 10 pins in the fail groups whereas in the phaser adjustment we need to treat the
    //two TX phaser groups independently from an alignment perspective.

    char dlogMsg[128];
    int freqNum = (*calFreq).first;
    _curFreq = freqNum;

    std::string freqName = (*calFreq).second.freqName;
    double curPer = (*calFreq).second.perVal;
    //Calculate initial TX clock verner + 1/2 UI
    int perVernTics = int(curPer / 5.0e-12);  //
    signed int ui_M_300pS = (perVernTics - (int(300.0e-12 / 4.6e-12))) - 100;  //subtract more to ensure search won't fail
    if (debugPrint())
    {
	printf("perVernTics = 0x%X\n", perVernTics);
	printf("ui_M_300pS = 0x%X\n", ui_M_300pS);
    }

    //NOTE: Vernier is controlled by TX/RX_CLK_DIV_OS whis is 10 bits at approximately 5pS LSB
    //NOTE: Phaser is 6 bits with 1/64 UI LSB
    //Vernier EARLY value
    const signed int VERN_E_EXP_VAL = 256;
    const signed int VERN_E_MIN_VAL = 0;     //
    const signed int VERN_E_MAX_VAL = simMode ? SIM_MAX_LIM : 768;
//
//    //Vernier LATE value
//    const signed int VERN_L_EXP_VAL = 768;
//    const signed int VERN_L_MIN_VAL = 128;  //256;
//    const signed int VERN_L_MAX_VAL = simMode ? SIM_MAX_LIM : 1020;
//
//    const signed int VERNIER_0_EXP     = (VERN_E_EXP_VAL + VERN_L_EXP_VAL) / 2;
//    const signed int VERNIER_0_MIN     = 64;  //VERNIER_0_EXP - 300;
//    const signed int VERNIER_0_MAX     = simMode ? SIM_MAX_LIM : VERNIER_0_EXP + 350;

    //Set here and use for the whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Populate allPinRsrc from allMptPins
    const Core::Resource allPinRsrc(allMptPins.GetFilteredTesterBusResource());
    //Populate portRsrc from iPins
    const Core::Resource portRsrc(iPins.GetFilteredTesterBusResource());

    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
	m_slot = slotItr.getSlotId();
	if (m_slot == portRsrc.getSlotId())
	{
	    //Init resources for current slot
	    if (debugPrint())
		printf("measTxEdges::Initializing slot %d\n", m_slot);

	    reg.setResource(*slotItr);  //Set reg to current slot resource

	    reg.write(PE_DRV_CTL, PE_DRV_CTL_DIG_CON | PE_DRV_CTL_DIG_CON_WE);  //Enable usage of DA and EN path control.

	    reg.write(STARTUP_DLY, 0);  //Make sure this is 0

	    reg.write(T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset
	    reg.write(RX_T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset

	    reg.write(TX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
	    reg.write(RX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
	    reg.write(TX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset
	    reg.write(RX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset

	    reg.write(PE_TX_PHASE, 0);  //Set TX data phaser to initial value
	    reg.write(PE_RX_PHASE, 0);  //Set RX data phaser to initial value
	    reg.write(PE_TX_BIT_SHIFT, TX_BIT_SHIFT_DEFAULT);  //Set TX bit shift to initial value
	    reg.write(PE_RX_BIT_SHIFT, RX_BIT_SHIFT_DEFAULT);  //Set RX bit shift to initial value

	    reg.write(TX_CLK_DIV_OS, 0);  //Set TX clock divider offset
	    reg.write(RX_CLK_DIV_OS, 0);  //Set RX clock divider offset
	    reg.write(TX_CLK_DLY_OS, 0);  //
	    reg.write(RX_CLK_DLY_OS, 0);  //

	    reg.write(TX_PE_PHASE_ADJ, 0x100);  //__FIX_ME  correct default???
	    reg.write(RX_PE_PHASE_ADJ, 0x100);  //__FIX_ME  correct default???

	    //Select synchronous data path and DA FB
	    //NOTE: This removes the need to bypass the FD and FEA verniers
	    signed int wrDat = PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE |                    //Select SYNC data
		PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |  //Select SYNC data
		PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE;                                  //Select data FB
	    reg.write(PE_CH_DA_PATH_CTL, wrDat);

	    //Select asynchronous comp data path with internal feedback that by-passes all DA pin verniers
	    wrDat = PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE | PE_CH_CMP_PATH_CTL_SEL_ALT_CA | PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE;
	    reg.write(PE_CH_CMP_PATH_CTL, wrDat);

	    reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL_WE);  //Select 1/0 RX logging mode

	    setMpatFailCntWind(reg, PE_CAL_FAIL_CNT_BASE_CNT >> PE_CAL_FAIL_CNT_BASE_CNT_OFFSET);

	    break;
	}  //if m_slot == portRsrc.getSlotId
    }

    //loop on all resources contained in rsrc
    //PortRsrcIter portItr(portRsrc);  //Used to iterate over all ports - has only pins 0, 10, 12, 22, etc
    PortRsrcIter allPinItr(allPinRsrc);  //Used to iterate over all pins in each port
    for (PortRsrcIter portItr(portRsrc); !portItr.atEnd(); ++portItr, ++allPinItr)
    {
	signed int baseTID = freqNum * 100000;

	//TODO enhancement:
	// - do not use slot/chan but Core::Resource, thus perInstrBitCellData would be map<Core::Resource, bitCellData> but need
	//   some rework of port iter first
	// - to make the per Core::Resource storage per port, store the resource portItr.getRsrcId() but masked with current slot
	//   rsrcs (first resource of port)
	//Note: getFirstResourceItem() returns first usr rsrc of port, not 1st rsrc of port; getRsrcId() returns port rsrc across all slots.
	// - function variable utl_IPinML could be replaced by HWContext which contains resource info

	//Now iterate over all pins in portItr
	for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	{
	    _phaserSpanIssue = false;

	    signed int testID = baseTID;
	    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	    Core::Resource curRsrc(hwc.getResource());  //cache current resource
	    reg.setResource(curRsrc);  //Set reg to current resource

//	    MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	    m_slot = rItr.getSlotId();
	    m_chan = rItr.getInstrRelativeId();  //Core::RsrcItemIter(*portItr).getInstrRelativeId();
	    signed int simBase = freqNum * 100000 + (m_slot * 1000);
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    int fpgaPortNum = portNum;  //used for cal storage index and sim value calculation
	    int searchRsrc;
	    int pin10 = (LTXC::MAX_CHANNELS_PER_PORT_MP1 + (portNum  * LTXC::MAX_CHANNELS_PER_PORT_MP1)) - 2;
	    int calPins = 0;
	    int failPinCnt = 0;
	    signed int failMax = 0;
	    std::string vernName;
	    //int calPinsSave;
	    //signed int failMaxSave;

	    int &txBitShiftVal = charDataRZ[freqNum][m_chan].bitCellCalShift;
	    txBitShiftVal = TX_BIT_SHIFT_DEFAULT;

	    if ((m_chan == 69) || (m_chan == 81))
	    {
		//This is a TX pin, special for ports 5 & 6, with a unique fail mask
		calPins = 0x200;
		searchRsrc = search_TxClkDly;
		failMax = FAIL_MAX_PER_PORT;  //1 pin per FPGA port
		vernName = "TX";
		simBase += 10;

		if (m_chan == 69)
		    fpgaPortNum = 6;
		else if (m_chan == 81)
		    fpgaPortNum = 8;

		reg.write(TX_CLK_DIV_OS, 0);  //Make sure this DLY is 0 for first test.
	    }
	    else if (m_chan == pin10)
	    {
		//This is a ATX pin
		vernName = "ALT TX";
		searchRsrc = search_AltClkDly;
		failMax = FAIL_MAX_PER_PORT;  //1 pin per FPGA port
		calPins = 0x400;
		testID += 10000;
		simBase += 10;
	    }
	    else
	    {
		if (portNum == 6)
		    fpgaPortNum = 7;

		vernName = "TX";
		searchRsrc = search_TxClkDly;  //Use primary clock delay

		//Iterate over pins to build fail mask and set max fail count
		for (Core::RsrcItemIter chItr(*allPinItr); !chItr.atEnd(); ++chItr)
		{
		    if (debugPrint() & BITCELL_DEBUG_PINS)
			printf("measTxEdges Found channel %d\n", chItr.getInstrRelativeId());
		    int modChan = chItr.getInstrRelativeId() % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		    if (modChan < 9)
		    {
			calPins |= (1 << modChan);
			failPinCnt++;
		    }
		}
		failMax = FAIL_MAX_PER_PORT * failPinCnt;  //up to 9 pins per FPGA port
	    }

	    if (debugPrint() & BITCELL_DEBUG_TX_VERN0)
	    {
		printf("calPins = 0x%X\n", calPins);
		printf("failMax = 0x%X\n", failMax);
		printf("Writing TX bit shift to %d\n", txBitShiftVal);
	    }

	    reg.write(TX_T0_OFFSET_PE, 0);

	    setMpatFailCntPins(reg, calPins);  //Select pins to count transitions on

	    signed int initFailCnt;
	    signed int txClkDlyVal;
	    signed int txckDlyStart;
	    signed int searchRslt;

	    int firstVal_RZ = charDataRZ[freqNum][m_chan].firstVal;
	    int lastVal_RZ = charDataRZ[freqNum][m_chan].lastVal;

	    int firstVal_RO = charDataRO[freqNum][m_chan].firstVal;
	    //int lastVal_RO = charDataRO[freqNum][m_chan].lastVal;

	    txClkDlyVal = txckDlyStart = 0;

	    int firstStable = -1;
	    int lastStable = -1;
	    int stableCnt = 0;
	    const int REQUIRED_STABILITY_ZONE = 20;
	    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
		printf("Checking TX stability at frequency %d\n", freqNum);
	    //Look for a stable zone
	    for(int tmpCnt = 0; tmpCnt < MAX_TX_CHAR_DAT; tmpCnt++)
	    {
		if ((((charDataRZ[freqNum][m_chan].failDat[tmpCnt] == 0) ||
		      (charDataRZ[freqNum][m_chan].failDat[tmpCnt] == failMax)) &&
		     ((charDataRO[freqNum][m_chan].failDat[tmpCnt] == 0) ||
		      (charDataRO[freqNum][m_chan].failDat[tmpCnt] == failMax))) &&
		    (charDataRZ[freqNum][m_chan].failDat[tmpCnt] != charDataRO[freqNum][m_chan].failDat[tmpCnt]))
		{
		    if (firstStable == -1)
			firstStable = tmpCnt;

		    stableCnt++;

		    lastStable = tmpCnt;
		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			printf(" %d ", tmpCnt);
		}
		else if (firstStable != -1)
		{
		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			printf("Found instability - resetting\n");
		    if (stableCnt < REQUIRED_STABILITY_ZONE)
		    {
			firstStable = -1;
			stableCnt = 0;
		    }
		    else
			break;
		}

		if (stableCnt == REQUIRED_STABILITY_ZONE)
		    break;
	    }

	    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
	    {
		printf("\n");
		printf("firstStable = %d\n", firstStable);
		printf("lastStable = %d\n", lastStable);
	    }

	    charDataRZ[freqNum][m_chan].bitCellTweak = false;

	    firstVal_RZ = charDataRZ[freqNum][m_chan].failDat[firstStable];
	    lastVal_RZ = charDataRZ[freqNum][m_chan].failDat[lastStable];
	    firstVal_RO = charDataRO[freqNum][m_chan].failDat[firstStable];
	    //lastVal_RO = charDataRO[freqNum][m_chan].failDat[lastStable];
	    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
	    {
		printf("firstVal_RZ = %d\n", firstVal_RZ);
		printf("lastVal_RZ = %d\n", lastVal_RZ);
	    }

	    if ((firstVal_RZ == lastVal_RZ) && ((firstVal_RZ == failMax) || (firstVal_RZ == 0)))
	    {
		//    F                  L
		//1a: 1111111111111111111111111>><<00000000000  //RZ
		//3a: 0000000000000000000000000<<>>11111111111  //RO
		if (firstVal_RZ != 0)
		{
		    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
			printf("Found non-zero first RZ value - decrementing TX bit cell\n");

		    charDataRZ[freqNum][m_chan].bitCellTweak = true;
		}
	    }
	    else
	    {
		if (((firstVal_RZ == failMax) || (firstVal_RZ == 0)) &&
		    ((firstVal_RO == 0) || (firstVal_RO == failMax)))
		{
		    //We have a stable starting point - figure if we
		    //have to flip or not
		    if ((firstVal_RZ == failMax) && (lastStable >= 10))
		    {
			//See where our stable zone ends
			//    F                  L
			//1b: 1111111111111111111>><<00000000000000000  RZ last > 50% 1s
			//1c: 1111111111111111>><<00000000000000000000  RZ last < 50% 1s

			charDataRZ[freqNum][m_chan].bitCellTweak = true;
		    }

		    //    F                  L
		    //3b: 0000000000000000000<<>>11111111111111111  RO last < 50% 1s
		    //3c: 0000000000000000<<>>11111111111111111111  RO last > 50% 1s

		}
		else
		{
		    //    F                  L
		    //5a: <<<<<<<><>>>>>11111111111111111111111111
		    //    F                  L
		    //6a: >>>>>>>><<<<<<<000000000000000000000000
		    if (charDataRZ[freqNum][m_chan].failDat[firstStable] == failMax)
		    {

			charDataRZ[freqNum][m_chan].bitCellTweak = true;
		    }
		}
	    }

	    txClkDlyVal = txckDlyStart = firstStable + 5;
	    charDataRZ[freqNum][m_chan].e2SearchStart = firstStable + 5;

	    if (charDataRZ[freqNum][m_chan].bitCellTweak)
	    {
		txBitShiftVal++;
		if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
		    printf(">>>>frequency %d : incrememting channel %d TX bit shift : current value = %d\n", freqNum, m_chan, txBitShiftVal);
	    }

	    if (debugPrint() & BITCELL_DEBUG_SHOW_TX_CHAR)
	    {
		printf("TX bit shift = %d\n", txBitShiftVal);
		printf("TX search start = %d\n", txClkDlyVal);
	    }

	    reg.write(PE_TX_BIT_SHIFT, txBitShiftVal);  //Set TX bit shift to initial value
	    reg.write(TX_CLK_DIV_OS, txClkDlyVal);  //Set TX clock divider offset

	    if (!simMode)
	    {
		startPat(hwc, "mySeq0101");  //Start 0101 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    //Since we can't yet guarentee the clock/data relationship we need to make sure
	    //we start with the same phase of clock to data.  If the initial fail count is
	    //not 0, then offset the 0101 pattern by 1UI to invert it.
	    reg.setResource(curRsrc);  //Set resource for current port
	    signed int zeroCnt, oneCnt;
	    initFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, 0);

	    if (debugPrint() & BITCELL_DEBUG_TX_VERN0)
		printf("Initial fail count 1st = %d\n", initFailCnt);

	    txClkDlyVal = txckDlyStart;

#if 0
	    LTXC::PortRsrcIter tmpPortItr(*rItr);
	    // ==========================================
	    // Step 1:
	    //    Setup:
	    //      1) 0101 clock pattern for the data.
	    //      2) TX data phaser = 0
	    //
	    //    Meas: Use the TX clock verner to find the earliest point
	    //          that ALL 1s are seen in the MPAT FPGA fail counter.
	    //          This finds the leading rising edge of the data
	    //
	    // Value = Vern_E1
	    // ==========================================
	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		searchRslt = bitCellSearch(tmpPortItr,     //Pin(s) to search
					   searchRsrc,     //What are we searching with
					   txClkDlyVal,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_All_1s,  //Signature
					   failMax,        //Max possible fails
					   false,          //percent fails
					   curRsrc);       //special rsrc (dummy)
	    }

	    if (searchRslt < 0)
		printError(searchRslt, "Vern_E1", testID + TX_Vern_E1_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		txBitCellData[freqName].setData(m_slot, m_chan, Vern_E1_Dat, searchRslt);

		snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Vern_E1 search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TX_Vern_E1_TID,
				       m_slot, m_chan,
				       txBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat),  //value
				       VERN_E_EXP_VAL,      //expected
				       VERN_E_MIN_VAL,      //loLimit
				       VERN_E_MAX_VAL,      //hiLimit
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }

	    // ==========================================
	    // Step 2:
	    //    Setup:
	    //      1) 0101 clock pattern for the data.
	    //      2) TX data phaser = 0
	    //      3) TX clock vernier += 1 UI - 300pS
	    //
	    //    Meas: Use the TX clock verner to find the latest point
	    //          that ALL 1s are seen in the MPAT FPGA fail counter.
	    //          This finds the traling falling edge of the data
	    //
	    // Value = Vern_L1
	    // ==========================================

	    txClkDlyVal = txBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat) + ui_M_300pS;

	    if (simMode)
	    { searchRslt = simBase + 100 + fpgaPortNum; }
	    else
	    {
		searchRslt = bitCellSearch(tmpPortItr,       //Pin(s) to search
					   searchRsrc,       //What are we searching with
					   txClkDlyVal,      //Starting value for clock delay vernier
					   0,                   //Starting value for data phaser
					   search_NOT_All_1s,   //Signature
					   failMax,             //Max possible fails
					   false,               //percent fails
					   curRsrc);            //special rsrc (dummy)
	    }

	    txBitCellData[freqName].setData(m_slot, m_chan, Vern_L1_Dat, searchRslt);

	    if (searchRslt < 0)
		printError(searchRslt, "Vern_L1", testID + TX_Vern_L1_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Vern_L1 search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TX_Vern_L1_TID,
				       m_slot, m_chan,
				       txBitCellData[freqName].getData(m_slot, m_chan, Vern_L1_Dat),
				       VERN_L_EXP_VAL,  VERN_L_MIN_VAL,  VERN_L_MAX_VAL,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				       dlogMsg, 0);
	    }

	    // ==========================================
	    // Step 3:
	    //    Setup:
	    //      1) 1010 clock pattern for the data.
	    //      2) TX data phaser = 0
	    //
	    //    Meas: Use the TX clock verner to find the earliest point
	    //          that ALL 0s are seen in the MPAT FPGA fail counter.
	    //          This finds the leading falling edge of the data
	    //
	    // Value = Vern_E2
	    // ==========================================

	    //Need to reset hwc and reg after search call
	    {
		Core::HWContext::ResourcePusher pushit2(hwc, *rItr);
		reg.setResource(hwc.getResource());  //Set reg to current resource

		//invert pattern
		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

		startPat(hwc, "mySeq1010");  //Start 1010 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    reg.setResource(curRsrc);  //Set reg to current resource


	    if (simMode)
	    { searchRslt = simBase + 200 + fpgaPortNum; }
	    else
	    {

		txClkDlyVal = charDataRZ[freqNum][m_chan].e2SearchStart;

		searchRslt = bitCellSearch(tmpPortItr,     //Pin(s) to search
					   searchRsrc,     //What are we searching with
					   txClkDlyVal,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_All_0s,  //Signature
					   failMax,        //Max possible fails
					   false,          //percent fails
					   curRsrc);       //special rsrc (dummy)
	    }

	    txBitCellData[freqName].setData(m_slot, m_chan, Vern_E2_Dat, searchRslt);

	    if (searchRslt < 0)
		printError(searchRslt, "Vern_E2", testID + TX_Vern_E2_TID, freqName.c_str());
	    else  // if (debugPrint())
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Vern_E2 search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TX_Vern_E2_TID,
				       m_slot, m_chan,
				       txBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat),
				       VERN_E_EXP_VAL, VERN_E_MIN_VAL, VERN_E_MAX_VAL,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				       dlogMsg, 0);
	    }

	    // ==========================================
	    // Step 4:
	    //    Setup:
	    //      1) 1010 clock pattern for the data.
	    //      2) TX data phaser = 0
	    //      3) TX clock vernier += 1 UI - 300pS
	    //
	    //    Meas: Use the TX clock verner to find the latest point
	    //          that ALL 0s are seen in the MPAT FPGA fail counter.
	    //          This finds the leading falling edge of the data
	    //
	    // Value = Vern_L2
	    // ==========================================

	    txClkDlyVal = txBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat) + ui_M_300pS;

	    if (simMode)
	    { searchRslt = simBase + 300 + fpgaPortNum; }
	    else
	    {
		searchRslt = bitCellSearch(tmpPortItr,     //Pin(s) to search
					   searchRsrc,     //What are we searching with
					   txClkDlyVal,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_NOT_All_0s,        //Signature
					   failMax,        //Max possible fails
					   false,          //percent fails
					   curRsrc);       //special rsrc (dummy)
	    }

	    txBitCellData[freqName].setData(m_slot, m_chan, Vern_L2_Dat, searchRslt);

	    if (searchRslt < 0)
		printError(searchRslt, "Vern_L2", testID + TX_Vern_L2_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Vern_L2 search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TX_Vern_L2_TID,
				       m_slot, m_chan,
				       txBitCellData[freqName].getData(m_slot, m_chan, Vern_L2_Dat),
				       VERN_L_EXP_VAL, VERN_L_MIN_VAL, VERN_L_MAX_VAL,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				       dlogMsg, 0);
	    }

	    // ==========================================
	    //The average of the latest of Vern_E1 & Vern_E2 and the earliest of Vern_L1 & Vern_L2
	    //i.e. (max(Vern_E1, Vern_E2) + min(Vern_L1, Vern_L2)) / 2
	    // ==========================================
	    signed int vern_E1_Val = txBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat);
	    signed int vern_E2_Val = txBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat);
	    signed int vern_L1_Val = txBitCellData[freqName].getData(m_slot, m_chan, Vern_L1_Dat);
	    signed int vern_L2_Val = txBitCellData[freqName].getData(m_slot, m_chan, Vern_L2_Dat);
	    signed int earlyMax = (vern_E1_Val > vern_E2_Val) ? vern_E1_Val : vern_E2_Val;
	    signed int lateMin = (vern_L1_Val < vern_L2_Val) ? vern_L1_Val : vern_L2_Val;
	    signed int vernier0 = (!simMode) ? (earlyMax + lateMin) / 2 : 512 + (fpgaPortNum * 12);

	    if (simMode && (searchRsrc == search_AltClkDly))
	    { vernier0 += 100; }

	    if (searchRsrc == search_TxClkDly)
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "TX Bit Cell Vernier0   -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);
		calData.timing.bitCellVern0.tx.accessElement()[freqNum][fpgaPortNum].setD(vernier0, Core::InstrCal::COEFF_C0);
	    }
	    else
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "ALT TX Bit Cell Vernier0   -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);
		calData.timing.bitCellVern0.atx.accessElement()[freqNum][fpgaPortNum].setD(vernier0, Core::InstrCal::COEFF_C0);
	    }

	    DCV::GenericDlog::DLog(testID + TX_Vern0_TID,
				   m_slot, m_chan,
				   vernier0,
				   VERNIER_0_EXP, VERNIER_0_MIN, VERNIER_0_MAX,
				   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				   dlogMsg, 0);


	    //
	    //Calculate Vernier0 pieces and datalog
	    //
	    double ckLSB;
	    if (searchRsrc == search_TxClkDly)
		ckLSB = calData.timing.clockVernier.tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB);
	    else
		ckLSB = calData.timing.clockVernier.atx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB);

	    //Convert venier0 to time
            double dblVern0 = vernier0 * ckLSB;

	    //Calculate how much of a UI vernier0 delay is
	    //Result is in UIs, not time
	    double dblUiSpan = dblVern0 / curPer;

	    double tempUI, subUI = modf(dblUiSpan, &tempUI);  //Split UI into whole and part

	    double wholeUI = txBitShiftVal - tempUI;  //Subtract whole UI from default

	    if (debugPrint() & BITCELL_DEBUG_CALCS)
	    {
		printf("ckLSB for port %d = %fpS\n", fpgaPortNum, ckLSB * 1e12);
		printf("vern_E1_Val = %d\n", vern_E1_Val);
		printf("vern_E2_Val = %d\n", vern_E2_Val);
		printf("vern_L1_Val = %d\n", vern_L1_Val);
		printf("vern_L2_Val = %d\n", vern_L2_Val);
		printf("earlyMax    = %d\n", earlyMax);
		printf("lateMin     = %d\n", lateMin);
		printf("vernier0    = %d\n", vernier0);
		printf("dblVern0  = %fnS\n", dblVern0 * 1e9);
		printf("dblUiSpan = %f\n", dblUiSpan);
		printf("wholeUI   = %d\n", (int)wholeUI);
		printf("subUI     = %f\n", subUI);
	    }
#endif
	    //
	    //Set up for phaser mod searches
	    //

	    if (m_chan == pin10)
		searchRsrc = search_AltPhaser;
	    else
		searchRsrc = search_TxPhaser;

	    Core::HWContext::ResourcePusher tmpPusher(hwc, *rItr);
	    reg.setResource(hwc.getResource());  //Reset reg to current resource

	    failMax = FAIL_MAX_PER_PORT;

	    if (m_chan == pin10)
		calPins = 0x400;
	    else
	    {
		if (portNum > 4)
		{
		    if ((m_chan == 69) || (m_chan == 81))
			calPins = 0x200;
		}
		else
		    calPins = 0x1;
	    }

	    setMpatFailCntPins(reg, calPins);  //Select pins to count transitions on

	    // ==========================================
	    // Step 5:
	    //    Setup1:
	    //      1) 0101 clock pattern for the data
	    //      2) TX clock vernier = Vern_E1
	    //      3) TX data phaser = 0x1A
	    //      4) Enable transition counting on first pin in port ONLY
	    //
	    //    Meas1: Use the TXCK/ATXCK delay to find the maximum point that
	    //           a distribution of 0s/1s are seen in the MPAT FPGA fail
	    //           counter.  This is the same type of measurement as
	    //           Vernier_E1 excepet it is looking for 50% 0/1 on only
	    //           one pin of the port and also instead of all 1s
	    //           across all pins in the port.
	    //
	    //    Setup2:
	    //      1) 1010 clock pattern for the data
	    //
	    //    Meas2: Use the TX data phaser to find the maximum point
	    //           that 50% 0s/1s are seen in the MPAT FPGA fail counter.
	    //           This finds the rising edge of the data and the phaser
	    //           value represents the span of the UI.
	    //
	    //
	    // Value = Phase_P1
	    // ==========================================

	    const signed int PHASER_EXP_VAL = 50;  //Phaser is 6 bits
	    const signed int PHASER_MIN_VAL = PHASER_EXP_VAL - 20;
	    const signed int PHASER_MAX_VAL = simMode ? SIM_MAX_LIM : 67;  //__FIX_ME__ needs to be in XML

	    int phaserStartVal = 0x1A;  //This value should produce all 1s or all 0s depending on the pattern
	    int remeasSrchRsrc = (m_chan == pin10) ? search_AltClkDly : search_TxClkDly;

	    txClkDlyVal = charDataRZ[freqNum][m_chan].e2SearchStart;

	    if (debugPrint())
		printf("Starting single-pin E1 search at %d\n", txClkDlyVal);

	    if (simMode)
	    { searchRslt = simBase + 500 + fpgaPortNum; }
	    else
	    {
		LTXC::PortRsrcIter tmpPortItr(*rItr);

		//un-invert pattern
		//Need to reset hwc after search call
		{ Core::HWContext::ResourcePusher pushit2(hwc, *rItr); }

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
 		startPat(hwc, "mySeq0101Phaser");  //Start 0101 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS

		//Re-take Vernier_E1 value with first port pin only
		signed int singlePinRslt = bitCellSearch(tmpPortItr,          //HW access
						   remeasSrchRsrc,      //What are we searching with
						   txClkDlyVal,                   //Starting value for clock delay vernier
						   0,                   //Starting value for data phaser
						   search_All_1s,       //Signature
						   failMax,             //Max possible fails
						   true,              //Use 50% fails?
						   curRsrc);       //special rsrc (dummy)

		if (singlePinRslt < 0)
		    printError(singlePinRslt, "Phsr_P1: retake Vernier_E1", testID + TX_Vern_L2_TID, freqName.c_str());
		else
		{
		    snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Phsr_P1: retake Vernier_E1 with first port pin only -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		    DCV::GenericDlog::DLog(testID + TX_P1_FirstPin_TID,
					   m_slot, m_chan,
					   singlePinRslt, //txBitCellData[freqName].getData(m_slot, m_chan, Phsr_P1_Dat),
					   VERN_E_EXP_VAL, VERN_E_MIN_VAL, VERN_E_MAX_VAL,
					   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
					   dlogMsg, 0);
		}

		//re-invert pattern
		//Need to reset hwc after search call
		{ Core::HWContext::ResourcePusher pushit2(hwc, *rItr); }

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
		startPat(hwc, "mySeq1010Phaser");  //Start 1010 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS


		searchRslt = bitCellSearch(tmpPortItr,         //HW access
					   searchRsrc,         //What are we searching with
					   singlePinRslt,      //Starting value for clock delay vernier
					   phaserStartVal,     //Starting value for data phaser
					   search_NOT_All_1s,  //Signature
					   failMax,            //Max possible fails
					   true,               //Use 50% fails?
					   curRsrc);       //special rsrc (dummy)
	    }

	    if (searchRslt < 0)
		printError(searchRslt, "Phaser_P1", testID + TX_P1_TID, freqName.c_str());
	    else
	    {
		int phFinalRZ(searchRslt);
		if (_phaserSpanIssue)
		{
		    double phaserLSB = curPer / 64;
		    double totalPhSpan = (curPer + ((64 - searchRslt) * phaserLSB)) * 1e9;
		    double phTweek = (4.6e-12 * _clkDivAdj);  //we backed off the clock by X tics of TX_CLK_DIV_OS (approx. 4.6pS per tic)
		    double tweekPhLSB = phTweek / phaserLSB;
		    int phTweekInt = round(tweekPhLSB);

		    if (debugPrint() & BITCELL_DEBUG_PHASER)
		    {
			printf("Found phaser span issue on slot %d, channel %d!  _clkDivAdj = %d\n", m_slot, m_chan, _clkDivAdj);
			printf("Phaser tweek = %fpS\n", phTweek * 1e12);
			printf("Phaser LSB = %fpS\n", phaserLSB * 1e12);
			printf("Tweak = %f phaser LSBs (rounded = %d)\n", tweekPhLSB, phTweekInt);
			printf("Original phaser search value = %d\n", phFinalRZ);
		    }

		    phFinalRZ += phTweekInt;

		    if (debugPrint() & BITCELL_DEBUG_PHASER)
		    {
			printf("Effective phaser setting = %d\n", phFinalRZ);
			printf("Phaser LSB = %f, total phaser span = %fnS\n", phaserLSB * 1e12, totalPhSpan);
		    }
		}

		txBitCellData[freqName].setData(m_slot, m_chan, Phsr_P1_Dat, phFinalRZ);

		snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Phsr_P1 search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TX_P1_TID,  m_slot, m_chan,
				       txBitCellData[freqName].getData(m_slot, m_chan, Phsr_P1_Dat),
				       PHASER_EXP_VAL, PHASER_MIN_VAL, PHASER_MAX_VAL,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);

	    }

	    // ==========================================
	    // Step 6:
	    //    Setup1:
	    //      1) 1010 clock pattern for the data.
	    //      2) TX clock vernier = Vern_E2
	    //      3) TX data phaser = 0x1A
	    //      4) Enable transition counting on first pin in port ONLY
	    //
	    //    Meas1: Use the TXCK/ATXCK delay to find the maximum point that
	    //           a distribution of 0s/1s are seen in the MPAT FPGA fail
	    //           counter.  This is the same type of measurement as
	    //           Vernier_E1 excepet it is looking for 50% 0/1 on only
	    //           one pin of the port and also instead of all 1s
	    //           across all pins in the port.
	    //
	    //    Setup2:
	    //      1) 0101 clock pattern for the data
	    //
	    //    Meas2: Use the TX data phaser to find the maximum point
	    //           that 50% 0s/1s are seen in the MPAT FPGA fail counter.
	    //           This finds the rising edge of the data  and the phaser
	    //           value represents the span of the UI.
	    //
	    // Value = Phase_P2
	    // ==========================================

	    txClkDlyVal = charDataRZ[freqNum][m_chan].e2SearchStart;

	    if (debugPrint())
		printf("Starting single-pin E2 search at %d\n", txClkDlyVal);

	    if (simMode)
	    { searchRslt = simBase + 600 + fpgaPortNum; }
	    else
	    {
		_phaserSpanIssue = false;  //reset flag

		LTXC::PortRsrcIter tmpPortItr(*rItr);

		//invert pattern
		//Need to reset hwc after search call
		{ Core::HWContext::ResourcePusher pushit2(hwc, *rItr); }
		Core::Resource tmpRsrc(*rItr);

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
		startPat(hwc, "mySeq1010Phaser");  //Start 1010 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS

		signed int singlePinRslt = bitCellSearch(tmpPortItr,   //HW access
						   remeasSrchRsrc,      //What are we searching with
						   txClkDlyVal,  //Starting value for clock delay vernier
						   0,  //Starting value for data phaser
						   search_All_0s,  //Signature
						   failMax,    //Max possible fails
						   true,       //Use 50% fails?
						   tmpRsrc);   //special rsrc (dummy)

		if (singlePinRslt < 0)
		    printError(singlePinRslt, "Phsr_P2: retake Vernier_E2", testID + TX_P2_FirstPin_TID, freqName.c_str());
		else
		{
		    snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Phsr_P2: retake Vernier_E2 with first port pin only -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		    DCV::GenericDlog::DLog(testID + TX_P2_FirstPin_TID,
					   m_slot, m_chan,
					   singlePinRslt, //txBitCellData[freqName].getData(m_slot, m_chan, Phsr_P2_Dat),
					   VERN_E_EXP_VAL, VERN_E_MIN_VAL, VERN_E_MAX_VAL,
					   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
					   dlogMsg, 0);

		}

		//un-invert pattern
		//Need to reset hwc after search call
		{ Core::HWContext::ResourcePusher pushit2(hwc, *rItr); }

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
		startPat(hwc, "mySeq0101Phaser");  //Start 0101 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS

		searchRslt = bitCellSearch(tmpPortItr,         //HW access
					   searchRsrc,         //What are we searching with
					   singlePinRslt,      //Starting value for clock delay vernier
					   phaserStartVal,     //Starting value for data phaser
					   search_NOT_All_0s,  //Signature
					   failMax,        //Max possible fails
					   true,           //Use 50% fails?
					   tmpRsrc);       //special rsrc (dummy)
	    }

	    if (searchRslt < 0)
		printError(searchRslt, "Phaser_P2", testID + TX_P2_TID, freqName.c_str());
	    else
	    {
		int phFinalRO(searchRslt);
		if (_phaserSpanIssue)
		{
		    double phaserLSB = curPer / 64;
		    double totalPhSpan = (curPer + ((64 - searchRslt) * phaserLSB)) * 1e9;
		    double phTweek = (4.6e-12 * _clkDivAdj);  //we backed off the clock by X tics of TX_CLK_DIV_OS (approx. 4.6pS per tic)
		    double tweekPhLSB = phTweek / phaserLSB;
		    int phTweekInt = round(tweekPhLSB);

		    if (debugPrint() & BITCELL_DEBUG_PHASER)
		    {
			printf("Found phaser span issue on slot %d, channel %d!  _clkDivAdj = %d\n", m_slot, m_chan, _clkDivAdj);
			printf("Phaser tweek = %fpS\n", phTweek * 1e12);
			printf("Phaser LSB = %fpS\n", phaserLSB * 1e12);
			printf("Tweak = %f phaser LSBs (rounded = %d)\n", tweekPhLSB, phTweekInt);
			printf("Original phaser search value = %d\n", phFinalRO);
		    }

		    phFinalRO += phTweekInt;

		    if (debugPrint() & BITCELL_DEBUG_PHASER)
		    {
			printf("Effective phaser setting = %d\n", phFinalRO);
			printf("Phaser LSB = %f, total phaser span = %fnS\n", phaserLSB * 1e12, totalPhSpan);
		    }
		}

		txBitCellData[freqName].setData(m_slot, m_chan, Phsr_P2_Dat, phFinalRO);

		snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Phsr_P2 search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TX_P2_TID,
				       m_slot, m_chan,
				       txBitCellData[freqName].getData(m_slot, m_chan, Phsr_P2_Dat),
				       PHASER_EXP_VAL, PHASER_MIN_VAL, PHASER_MAX_VAL,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				       dlogMsg, 0);
	    }

#if 0
	    // ==========================================
	    //The average of Phaser_P1 & Phaser_P2, i.e. (Phaser_P1 + Phaser_P2) / 2
	    // ==========================================
	    signed int phaser_P1_Val = txBitCellData[freqName].getData(m_slot, m_chan, Phsr_P1_Dat);
	    signed int phaser_P2_Val = txBitCellData[freqName].getData(m_slot, m_chan, Phsr_P2_Dat);
	    signed int phaserSpan = (phaser_P1_Val + phaser_P2_Val) / 2;
	    signed int modPhaser = phaserSpan << 2;  //convert to PHASE_ADJ value

	    //Find out how many phaser bits the subUI spans
	    double dblSubUI = 64 * subUI;

	    //Convert subUI to int and round
	    unsigned int intSubUI = (int) round(dblSubUI);

	    //Prevent rounding errors
	    if (intSubUI == 0)
		intSubUI = 1;
	    else if (intSubUI == 64)
		intSubUI = 63;

	    //Obtain 2s complement of subUI
	    int partUI = ((~intSubUI) + 1) & PE_TX_PHASE_VAL;

	    //SPR 161630 Tweak phaser values
	    if (freqNum > 0)
	    {
		if (debugPrint())
		    printf("Freqnum %d Orig partial UI = %d\n", freqNum, partUI);
		switch (freqNum)
		{
		case 1:  //640MHz
		    partUI -= 3;
		    break;
		case 2:  //800MHz
		case 3:  //1066MHz
		    partUI -= 6;
		    break;

		}
		if (partUI < 0)
		{
		    partUI = 64 + partUI;
		    if (m_chan == pin10)
		    {
			if (debugPrint())
			    printf(">>>>> ATX Phaser wrap freqNum %d, channel %d (FPGA port %d)\n", freqNum, m_chan, fpgaPortNum);
			atxPhaserWrap[fpgaPortNum][freqNum] = true;
		    }
		    else
		    {
			if (debugPrint())
			    printf(">>>>> TX Phaser wrap freqNum %d, channel %d (FPGA port %d)\n", freqNum, m_chan, fpgaPortNum);
			txPhaserWrap[fpgaPortNum][freqNum] = true;
		    }

		}

		if (debugPrint())
		    printf("Freq %d modified partial UI = %d\n", freqNum, partUI);
	    }

	    const signed int VERN0_PART_EXP     = 8;
	    const signed int VERN0_PART_MIN     = 0;
	    const signed int VERN0_PART_MAX     = 63;

	    if (debugPrint() & BITCELL_DEBUG_CALCS)
	    {
		printf("phaser_P1_Val = %d\n", phaser_P1_Val);
		printf("phaser_P2_Val = %d\n", phaser_P2_Val);
		printf("phaserSpan = %d\n", phaserSpan);
		printf("subUI     = %f\n", subUI);
		printf("subUI in terms of period = %fpS\n", (subUI * curPer) * 1e12);
		printf("dblUI     = %f\n", dblSubUI);
		printf("partUI     = %d\n", partUI );
	    }

	    if (searchRsrc == search_TxPhaser)
	    {
		calData.timing.bitCellVern0.tx.accessElement()[freqNum][fpgaPortNum].setD(partUI, MP1::BITCELL_VERN0_PARTIAL);

		snprintf(dlogMsg, sizeof(dlogMsg), "TX Bit Cell Vernier0 partial UI -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TX_Vern0_PART_TID,
				       m_slot, m_chan,
				       calData.timing.bitCellVern0.tx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL),
				       VERN0_PART_EXP, VERN0_PART_MIN, VERN0_PART_MAX,
				       DCV::DLOG_SCALE_NONE, _dlogUnitType,
				       dlogMsg, 0);

	    }
	    else
	    {
		calData.timing.bitCellVern0.atx.accessElement()[freqNum][fpgaPortNum].setD(partUI, MP1::BITCELL_VERN0_PARTIAL);

		snprintf(dlogMsg, sizeof(dlogMsg), "ALT TX Bit Cell Vernier0 partial UI -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TX_Vern0_PART_TID,
				       m_slot, m_chan,
				       calData.timing.bitCellVern0.atx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL),
				       VERN0_PART_EXP, VERN0_PART_MIN, VERN0_PART_MAX,
				       DCV::DLOG_SCALE_NONE, _dlogUnitType,
				       dlogMsg, 0);
	    }

	    if (simMode)
	    {
		phaserSpan = simBase + 700 + fpgaPortNum;
		if (searchRsrc == search_AltClkDly)
		    phaserSpan += 10;
	    }

	    if (debugPrint() && BITCELL_DEBUG_TX_PMOD)
	    {

		if (searchRsrc == search_TxPhaser)
		{
		    snprintf(dlogMsg, sizeof(dlogMsg), "TX Bit Cell PhaserSpan -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);
		}
		else
		{
		    snprintf(dlogMsg, sizeof(dlogMsg), "ALT TX Bit Cell PhaserSpan -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);
		}

		const signed int PHASER_SPAN_EXP  = 60;
		const signed int PHASER_SPAN_MIN  = 35;
		const signed int PHASER_SPAN_MAX  = (simMode) ? SIM_MAX_LIM : 63;

		DCV::GenericDlog::DLog(testID + TX_PMod_TID,
				       m_slot, m_chan,
				       phaserSpan,
				       PHASER_SPAN_EXP, PHASER_SPAN_MIN, PHASER_SPAN_MAX,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				       dlogMsg, 0);
	    }  //if debugPrint


	    const signed int MOD_PHASER_EXP  = 240;
	    const signed int MOD_PHASER_MIN  = 140;
	    const signed int MOD_PHASER_MAX  = (simMode) ? SIM_MAX_LIM : 252;

		if (simMode)
		    modPhaser = simBase + 700 + fpgaPortNum;

	    if (searchRsrc == search_TxPhaser)
	    {
		calData.timing.bitCellPhaserMod.tx.accessElement()[freqNum][fpgaPortNum].setD(modPhaser, Core::InstrCal::COEFF_C0);
		snprintf(dlogMsg, sizeof(dlogMsg), "TX Bit Cell ModPhaser -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);

		DCV::GenericDlog::DLog(testID + TX_PMod_TID,
				       m_slot, m_chan,
				       calData.timing.bitCellPhaserMod.tx.accessElement()[freqNum][fpgaPortNum].getD(Core::InstrCal::COEFF_C0),
				       MOD_PHASER_EXP, MOD_PHASER_MIN, MOD_PHASER_MAX,
				       DCV::DLOG_SCALE_NONE, _dlogUnitType,
				       dlogMsg, 0);
	    }
	    else
	    {
		calData.timing.bitCellPhaserMod.atx.accessElement()[freqNum][fpgaPortNum].setD(modPhaser, Core::InstrCal::COEFF_C0);
		snprintf(dlogMsg, sizeof(dlogMsg), "ALT TX Bit Cell ModPhaser -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);

		DCV::GenericDlog::DLog(testID + TX_PMod_TID,
				       m_slot, m_chan,
				       calData.timing.bitCellPhaserMod.atx.accessElement()[freqNum][fpgaPortNum].getD(Core::InstrCal::COEFF_C0),
				       MOD_PHASER_EXP, MOD_PHASER_MIN, MOD_PHASER_MAX,
				       DCV::DLOG_SCALE_NONE, _dlogUnitType,
				       dlogMsg, 0);
	    }
#endif

	    stopPat(hwc);  //make sure pattern is stopped.

	}  //main resource loop
    }  //port loop

    //Clean up
    m_slot = portRsrc.getSlotId();
    if (debugPrint())
	printf("measTxEdges ::Clean up slot %d\n", m_slot);

    reg.setResource(portRsrc);  //Set reg to current resource

    //Set TX back to full rate
    setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 0, 0);
    setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 0, 0);

    //Restore synchronous comp data path
    reg.write(PE_CH_CMP_PATH_CTL, PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE |
	      PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE);

    for (PortRsrcIter portItr(portRsrc); !portItr.atEnd(); ++portItr)
    {
	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	//Now iterate over all pins in portItr
	for (Core::RsrcItemIter rsrcItr(*portItr); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    reg.setResource(*rsrcItr);  //Set reg to current resource

	    reg.write(TX_T0_OFFSET_PE, 0);

	    m_chan = (*rsrcItr).getInstrRelativeId();
	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    int fpgaPortNum = portNum * 2;
	    if (((portNum < 5) && (modChan > 8)) ||
		((portNum > 4) && (modChan > 7)))
		fpgaPortNum++;

	    //Restore cal value for deskew.drivePort
	    signed int tempVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[fpgaPortNum].getD()));

	    if (debugPrint())
		printf("Restoring channel %d (FPGA port  %d) TX port-to-port deskewtempVal to %d\n",  m_chan, fpgaPortNum, tempVal);

	    reg.write(TX_PORT2PORT_DESKEW,  tempVal);

	    int pin10 = (LTXC::MAX_CHANNELS_PER_PORT_MP1 + (portNum  * LTXC::MAX_CHANNELS_PER_PORT_MP1)) - 2;
	    if (pin10)
		tempVal = static_cast<unsigned int>(static_cast<int>(calData.timing.clockDivOffset.atx.getElement()[portNum].getD()));
	    else
		tempVal = static_cast<unsigned int>(static_cast<int>(calData.timing.clockDivOffset.tx.getElement()[portNum].getD()));
	    if (debugPrint())
		printf("Restoring channel %d (FPGA port  %d) TX clock divider offset to 0x%X\n",  m_chan, fpgaPortNum, tempVal);

	    reg.write(TX_CLK_DIV_OS,  tempVal);
	}  //rsrc loop

    }  //port loop

}  //MPT_PhaserCheck::measTxEdges

LTXC::DCVAPI::DiagStatus MPT_PhaserCheck::bitCellAlignTX(const utl_IPinML& iPins)
{
   GenericDlog::DLogSubtitle("TX Phaser Span Check");

   //Set here and use for the whole function
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());  //Used for register access
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

   if (debugPrint())
      std::cout << "MPT_PhaserCheck::bitCellAlignTX()" << std::endl;

   clearPhaserWrap();

   MPT_TCalFreqs freqObj;
   freqList &calFrqs = freqObj.calFreqs();
   //Loop over specified frequencies, running calibration for all ports at each frequency.
   for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
   {
       //1.875nS
       //1.5625nS
       //1.25nS
       //937.5pS
       double selPer = 0;

       if (freqSel != -1)
       {
	   selPer = calFrqs[freqSel].perVal;
	   if ((*freqItr).second.perVal != selPer)
	       continue;
       }

       char dlogMsg[128];
       snprintf(dlogMsg, sizeof(dlogMsg), "    Measuring at %s, (%fnS period)", (*freqItr).second.freqName.c_str(), (*freqItr).second.perVal * 1e9);
       GenericDlog::DLogSubtitle(dlogMsg);

       for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
       {
	   reg.setResource(*slotItr);

	   //Set all clocks to 1/2 rate
	   setClkRateReg(reg, RATE_CLK_RXCK_SEL, 2, 0);
	   setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 2, 0);
	   setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 2, 0);

	   //Dummy read to flush R/W pipeline. This is to ensure
	   //serial write to clock divider is finished before
	   //writing to the sync bit.
	   if (reg.read(RATE_CLKDIV))
	       ;

	   reg.write(CLKDIV_CTL, 1);  //Force LMK SYNC
	   if (!simMode)
	   {
	       //1mS delay to allow VCO to settle after clock sync
	       Cosmos::MicroSecDelay::wait(1000);
	   }
       }  //slot loop

       Core::HWContext::ResourcePusher pushit(hwc, rsrc);
       MP1SetPeriod::instance()->setCalibrationProgram(true);
       MP1DiagPatternLoader::instance()->setPeriod(hwc, (*freqItr).second.perVal);

       Core::HWContext::ResourcePusher pushit2(hwc, rsrc);  //Populate hwc with slotItr contents
       reg.setResource(hwc.getResource());  //Set reg to current resource
       reg.write(STARTUP_DLY, 0);  //Make sure this is 0
       reg.write(ST_LAT_DLY, 0);  //Make sure this is 0

       charTxAlign(iPins, freqItr);

       measTxEdges(iPins, freqItr);

   }  //freq loop

   char dlogMsg[128];

   //Now calculate the TX bit shift values based on the partial UI values
   //Iterate over all ports - portRsrc has only pins 0, 10, 12, 22, etc
   for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
   {
       //Now iterate over all pins in portItr
       for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
       {
	   reg.setResource(*rItr);  //Set reg to current resource

	   MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	   m_slot = rItr.getSlotId();
	   m_chan = rItr.getInstrRelativeId();  //Core::RsrcItemIter(*portItr).getInstrRelativeId();
	   //	    signed int simBase = freqNum * 100000 + (m_slot * 1000);
	   int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	   int fpgaPortNum = portNum;  //used for cal storage index and sim value calculation
	   int pin10 = (LTXC::MAX_CHANNELS_PER_PORT_MP1 + (portNum  * LTXC::MAX_CHANNELS_PER_PORT_MP1)) - 2;
	   int searchRsrc = (m_chan == pin10) ? search_AltClkDly : search_TxClkDly;
	   signed int prevPartUI = -1;

	   if ((m_chan == 69) || (m_chan == 81))
	   {
	       if (m_chan == 69)
		   fpgaPortNum = 6;
	       else if (m_chan == 81)
		   fpgaPortNum = 8;
	   }
	   else if (m_chan != pin10)
	   {
	       if (portNum == 6)
		   fpgaPortNum = 7;
	   }

	   if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
	   {
	       if (searchRsrc == search_TxClkDly)
 		   printf("  Calculating TX bit shift for FPGA port %d\n", fpgaPortNum);
	       else
 		   printf("  Calculating ALT TX bit shift for FPGA port %d\n", fpgaPortNum);
	   }

	   for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
	   {
	       int freqNum = (*freqItr).first;
	       std::string freqName = (*freqItr).second.freqName;
	       double curPer = (*freqItr).second.perVal;
	       signed int tmpPartUI;  //, tmpWholeUI;
	       if (searchRsrc == search_TxClkDly)
	       {
 		   tmpPartUI = calData.timing.bitCellVern0.tx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
		   if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
		   {
		       printf("TX partial UI for FPGA port %d @ %s = %d\n", fpgaPortNum, (*freqItr).second.freqName.c_str(), tmpPartUI);
		   }
	       }  //if TX
	       else
	       {
		   tmpPartUI = calData.timing.bitCellVern0.atx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
		   if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
		   {
		       printf("ALT TX partial UI for FPGA port %d = %d\n", fpgaPortNum, tmpPartUI);
		   }
	       }  //if ATX

	       int &txBitShiftVal = charDataRZ[0][m_chan].bitCellCalShift;;
 	       //Special for pins 69 & 81.  If the whole UI portion of 60 & 69 or 80 & 81 differs
	       //then we need to adjust the bit shift of 69 or 81 to make sure the data stays aligned.
	       //This only needs to be done at 533MHz because the whole UIs for all other frequencies
	       //are calculated.
	       if ((freqNum == 0) &&  ((m_chan == 69) || (m_chan == 81)))
	       {
		   double ckLSB  = calData.timing.clockVernier.tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB);

		   signed int vern_E1_Val = txBitCellData[freqName].getData(m_slot, m_chan - 9, Vern_E1_Dat);
		   signed int vern_E2_Val = txBitCellData[freqName].getData(m_slot, m_chan - 9, Vern_E2_Dat);
		   signed int vern_L1_Val = txBitCellData[freqName].getData(m_slot, m_chan - 9, Vern_L1_Dat);
		   signed int vern_L2_Val = txBitCellData[freqName].getData(m_slot, m_chan - 9, Vern_L2_Dat);
		   signed int earlyMax = (vern_E1_Val > vern_E2_Val) ? vern_E1_Val : vern_E2_Val;
		   signed int lateMin = (vern_L1_Val < vern_L2_Val) ? vern_L1_Val : vern_L2_Val;
		   signed int vernier0 = (!simMode) ? (earlyMax + lateMin) / 2 : 512 + (fpgaPortNum * 12);

		   //Convert venier0 of 60 / 72 to time
		   double dblVern0 = vernier0 * ckLSB;
		   double dblUiSpan = dblVern0 / curPer;
		   double wholeUI;
		   modf(dblUiSpan, &wholeUI);  //Split UI into whole and part

		   vern_E1_Val = txBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat);
		   vern_E2_Val = txBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat);
		   vern_L1_Val = txBitCellData[freqName].getData(m_slot, m_chan, Vern_L1_Dat);
		   vern_L2_Val = txBitCellData[freqName].getData(m_slot, m_chan, Vern_L2_Dat);
		   earlyMax = (vern_E1_Val > vern_E2_Val) ? vern_E1_Val : vern_E2_Val;
		   lateMin = (vern_L1_Val < vern_L2_Val) ? vern_L1_Val : vern_L2_Val;
		   signed int vernier0_2 = (!simMode) ? (earlyMax + lateMin) / 2 : 512 + (fpgaPortNum * 12);

		   //Convert venier0 of 69 / 81 to time
		   double dblVern0_2 = vernier0_2 * ckLSB;
		   double dblUiSpan_2 = dblVern0_2 / curPer;
		   double wholeUI_2;
		   modf(dblUiSpan_2, &wholeUI_2);  //Split UI into whole and part
		   int intWholeUI(wholeUI);
		   int intWholeUI_2(wholeUI_2);

		   if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
		   {
		       printf("vernier0 = %d\n", vernier0);
		       printf("dblVern0 = %fnS\n", dblVern0 * 1e9);
		       printf("dblUiSpan = %f UI\n", dblUiSpan);
		       printf("wholeUI = %g\n", wholeUI);
		       printf("intWholeUI = %d\n", intWholeUI);
		       printf("\n");
		       printf("vernier0_2 = %d\n", vernier0_2);
		       printf("dblVern0_2 = %fnS\n", dblVern0_2 * 1e9);
		       printf("dblUiSpan_2 = %f UI\n", dblUiSpan_2);
		       printf("wholeUI_2 = %g\n", wholeUI_2);
		       printf("intWholeUI_2 = %d\n", intWholeUI_2);
		       printf("\n");
		   }

		   if (intWholeUI_2 != intWholeUI)
		   {
		       if (intWholeUI_2 < intWholeUI)
			   txBitShiftVal++;
		       else
			   txBitShiftVal--;

		       if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
		       {
			   printf("dblUiSpan for pin %d        = %f\n", m_chan - 9, dblUiSpan);
			   printf("whole part of UI for pin %d = %d (%e)\n", m_chan - 9, intWholeUI, wholeUI);

			   printf("dblUiSpan_2 for pin %d      = %f\n", m_chan, dblUiSpan_2);
			   printf("whole part of UI for pin %d = %d (%e)\n", m_chan, intWholeUI_2, wholeUI_2);

			   printf("Modified TX bit shift for pin %d = %d\n", m_chan, txBitShiftVal);
		       }
		   }
	       }

	       if (prevPartUI != -1)
	       {
		   if (freqNum < 3)  //less than 1066MHz
		   {
		       if (tmpPartUI > prevPartUI)
		       {
			   txBitShiftVal--;
			   if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
			   {
			       if (searchRsrc == search_TxClkDly)
				   printf("Decrementing TX bitshift for FPGA port %d @ %s \n", fpgaPortNum, (*freqItr).second.freqName.c_str());
			       else
				   printf("Decrementing ALT TX bitshift for FPGA port %d @ %s \n", fpgaPortNum, (*freqItr).second.freqName.c_str());
			   }
		       }
		   }
		   else  //1066MHz
		   {
		   }
	       }

	       prevPartUI = tmpPartUI;

	       const signed int VERN0_WHOLE_EXP     = TX_BIT_SHIFT_DEFAULT;
	       const signed int VERN0_WHOLE_MIN     = simMode ? 0 : TX_BIT_SHIFT_DEFAULT - 3;
	       const signed int VERN0_WHOLE_MAX     = TX_BIT_SHIFT_DEFAULT + 2;

	       if (searchRsrc == search_TxClkDly)
	       {
		   //SPR 161631 - if TX phaser wrapped when modified decrement TX bit shift
		   if (txPhaserWrap[fpgaPortNum][freqNum])
		   {
		       if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
			   printf(">>>>> Found TX phaser wrap for freqNum %d, channel %d (FPGA port %d) so decrementing TX bit shift\n", freqNum, m_chan, fpgaPortNum);
		       txBitShiftVal--;
		   }

		   if (((fpgaPortNum == 6) || (fpgaPortNum == 8)) && (txPhaserWrap[fpgaPortNum - 1][freqNum]))
		   {
		       if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
			   printf(">>>>> SPECIAL - Found TX phaser wrap for freqNum %d, channel %d (companion FPGA port %d) so decrementing TX bit shift\n", freqNum, m_chan, fpgaPortNum - 1);
		       txBitShiftVal--;
		   }

		   calData.timing.bitCellVern0.tx.accessElement()[freqNum][fpgaPortNum].setD(txBitShiftVal, MP1::BITCELL_VERN0_UI);
		   snprintf(dlogMsg, sizeof(dlogMsg), "TX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", (*freqItr).second.freqName.c_str(), curPer * 1e9);
		   DCV::GenericDlog::DLog((freqNum * 100000) + TX_Vern0_WHOLE_TID,
					  m_slot, m_chan,
					  calData.timing.bitCellVern0.tx.accessElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI),
					  VERN0_WHOLE_EXP, VERN0_WHOLE_MIN, VERN0_WHOLE_MAX,
					  DCV::DLOG_SCALE_NONE, _dlogUnitType,
					  dlogMsg, 0);
	       }
	       else
	       {
		   if (atxPhaserWrap[fpgaPortNum][freqNum])
		   {	
		       if (debugPrint() && BITCELL_DEBUG_TX_VERN0)
			   printf(">>>>> Found AXT phaser wrap for freqNum %d, channel %d (FPGA port %d) so decrementing TX bit shift\n", freqNum, m_chan, fpgaPortNum);
		       txBitShiftVal--;
		   }

		   calData.timing.bitCellVern0.atx.accessElement()[freqNum][fpgaPortNum].setD(txBitShiftVal, MP1::BITCELL_VERN0_UI);
		   snprintf(dlogMsg, sizeof(dlogMsg), "ALT TX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", (*freqItr).second.freqName.c_str(), curPer * 1e9);
		   DCV::GenericDlog::DLog((freqNum * 100000) + TX_Vern0_WHOLE_TID + ATX_BASE_TID,
					  m_slot, m_chan,
					  calData.timing.bitCellVern0.atx.accessElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI),
					  VERN0_WHOLE_EXP, VERN0_WHOLE_MIN, VERN0_WHOLE_MAX,
					  DCV::DLOG_SCALE_NONE, _dlogUnitType,
					  dlogMsg, 0);
	       }
	   }  //freq loop
       }  //main resource loop
   }  //port loop

   //Now update the HW with the TX bit cell values for 533MHz
   //Iterate over all ports - portRsrc has only pins 0, 10, 12, 22, etc
   for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
   {
       //Now iterate over all pins in portItr
       for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
       {
	   reg.setResource(*rItr);  //Set reg to current resource

	   MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	   m_slot = rItr.getSlotId();
	   m_chan = rItr.getInstrRelativeId();  //Core::RsrcItemIter(*portItr).getInstrRelativeId();

	   int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	   int fpgaPortNum = portNum;  //used for cal storage index and sim value calculation
	   int pin10 = (LTXC::MAX_CHANNELS_PER_PORT_MP1 + (portNum  * LTXC::MAX_CHANNELS_PER_PORT_MP1)) - 2;
	   int searchRsrc = (m_chan == pin10) ? search_AltClkDly : search_TxClkDly;

	   if ((m_chan == 69) || (m_chan == 81))
	   {
	       if (m_chan == 69)
		   fpgaPortNum = 6;
	       else if (m_chan == 81)
		   fpgaPortNum = 8;
	   }
	   else if (m_chan != pin10)
	   {
	       if (portNum == 6)
		   fpgaPortNum = 7;
	   }

	   signed int tmpPartUI, tmpWholeUI, tmpModPhaser;
	   if (searchRsrc == search_TxClkDly)
	   {
	       tmpWholeUI = calData.timing.bitCellVern0.tx.getElement()[0][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI);
	       tmpPartUI = calData.timing.bitCellVern0.tx.getElement()[0][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
	       tmpModPhaser = calData.timing.bitCellPhaserMod.tx.getElement()[0][fpgaPortNum].getD(Core::InstrCal::COEFF_C0);
	       if (debugPrint() & BITCELL_DEBUG_PINS)
	       {
		   printf("TX whole UI for FPGA port %d @ 533MHz = %d\n", fpgaPortNum, tmpWholeUI);
		   printf("TX partial UI for FPGA port %d @ 533MHz = %d\n", fpgaPortNum, tmpPartUI);
		   printf("TX mod Phaser for FPGA port %d @ 533MHz = %d\n", fpgaPortNum, tmpModPhaser);
	       }
	   }  //if TX
	   else
	   {
	       tmpWholeUI = calData.timing.bitCellVern0.atx.getElement()[0][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI);
	       tmpPartUI = calData.timing.bitCellVern0.atx.getElement()[0][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
	       tmpModPhaser = calData.timing.bitCellPhaserMod.atx.getElement()[0][fpgaPortNum].getD(Core::InstrCal::COEFF_C0);
	       if (debugPrint() & BITCELL_DEBUG_PINS)
	       {
		   printf("ALT TX whole UI for FPGA port %d @ 533Mhz = %d\n", fpgaPortNum, tmpWholeUI);
		   printf("ALT TX partial UI for FPGA port %d @ 533Mhz = %d\n", fpgaPortNum, tmpPartUI);
		   printf("ALT TX mod Phaser for FPGA port %d @ 533Mhz = %d\n", fpgaPortNum, tmpModPhaser);
	       }
	   }  //if ATX

	   reg.write(PE_TX_BIT_SHIFT, tmpWholeUI);
	   reg.write(PE_TX_PHASE, tmpPartUI);
	   reg.write(TX_PE_PHASE_ADJ, tmpModPhaser);

       }  //main resource loop
   }  //port loop

    return DCVAPI::DIAGSTATUS_FAIL;
}  //MPT_PhaserCheck::bitCellAlignTX


void MPT_PhaserCheck::measRxEdges(const utl_IPinML& iPins, freqList::iterator& calFreq)
{
    //Setup1:
    //1) Set RXCK to 1/2 rate and TXCK to full rate
    //2) Set RX data phaser to 0.
    //3) Set RXCK vernier to 0
    //4) Set TXCK vernier to 0
    //5) Set data sequencer to output a 0101 clock pattern.
    //6) Set MPAT sampler to RX 1/0 mode.
    //
    //Cal1:
    //1) Search using TX_PORT2PORT_DESKEW to find the earliest point where the MPAT FPGA
    //   sees solid 1s on all pins in the current port.  This value is Vern_TXRX_E1.
    //2) Search using TX_PORT2PORT_DESKEW, starting at Vern_TXRX_E1 + 0x10, to find the
    //   latest point where the MPAT FPGA sees solid 1s on all pins in the current port.
    //   This value is Vern_TXRX_L1.
    //3) Vern_TXRX_0 = (Vern_TXRX_E1 + Vern_TXRX_L1) / 2 and will be used for the
    //   subsequent searches.  This is the data mid-point when RX delay = 0.

    //Setup2:
    //1) Set MPAT sampler to RX A/5 mode.
    //2) Set RXCK to full rate.
    //3) Set TX_PORT2PORT_DESKEW to Vern_TXRX_0
    //4) Set TX_T0_OFFSET_PE and RX_T0_OFFSET_PE to 0
    //5) Set data sequencer to output a 0101 clock pattern.
    //
    //Cal2:
    //1) Search using TX_T0_OFFSET_PE AND RX_CLK_DIV_OS (move together) to find the earliest point
    //   where the MPAT FPGA sees solid 1s on all pins in the current port.  This value is Vernier_E1.
    //2) Search using TX_T0_OFFSET_PE AND RX_CLK_DIV_OS (move together) to find the latest point
    //   where the MPAT FPGA sees solid 1s on all pins in the current port.  This value is Vernier_L1.

    //Setup3:
    //1) Set data sequencer to output a 0101 clock pattern.
    //2) Set RX phaser = 0.
    //3) Set TX_CLK_DIV_OS = TXRX_V0.
    //
    //Cal3:
    //1) Search using TX_T0_OFFSET_PE AND RX_CLK_DIV_OS (move together) to find the earliest point
    //   where the MPAT FPGA sees solid 1s on all pins in the current port.  This value is Vernier_E2.
    //2) Search using TX_T0_OFFSET_PE AND RX_CLK_DIV_OS (move together) to find the latest point
    //   where the MPAT FPGA sees solid 1s on all pins in the current port.  This value is Vernier_L2.

    //Calculate RX Vernier0  (max(Vernier_E1, Vernier_E2) + min(Vernier_L1, Vernier_L2)) / 2)

    //Setup4:
    //1) Set data sequencer to output a 0101 clock pattern.
    //2) Select only the first pin on the port to count fails
    //
    //Cal4:
    //1) Search using TX_T0_OFFSET_PE AND RX_CLK_DIV_OS (move together) to find the earliest point
    //   where the MPAT FPGA sees solid 1s on all pins in the current port.  These values are

    //Setup5:
    //1) Set data sequencer to output a 1010 clock pattern.
    //2) Select only the first pin on the port to count fails
    //
    //Cal5:
    //1) Search using TX_T0_OFFSET_PE AND RX_CLK_DIV_OS (move together) to find the earliest point
    //   where the MPAT FPGA sees solid 1s on all pins in the current port.  These values are
    //   singlePin_E2 and singlePinTx_E2.

    //Setup5:
    //1) Set RX data phaser to about 1/2 FS
    //2) Set TX_T0_OFFSET_PE AND RX_T0_OFFSET_PE to Vern_Single0
    //
    //Cal5:
    //1) Search using the RX data phaser until the MPAT FPGA no longer sees solid 1s on
    //   all pins.  This value is RX_Phaser_P1

    //Setup6:
    //1) Set RX data phaser to about 1/2 FS
    //2) Set data sequencer to output a 0101 clock pattern.
    //
    //Cal6:
    //1) Search using the RX data phaser until the MPAT FPGA no longer sees solid 1s on
    //   all pins.  This value is RX_Phaser_P2

    //Values calculated:
    //PhaserMod = (RX_Phaser_P1 + RX_Phaser_P2) / 2
    //PhaserLSB =

    //
    //NOTE: There are actually two RX data phasers per PEIC port, sometimes referred to
    //as a phaser per FPGA port.  This means we need a Vernier0 and phaser mod per FPGA port.
    //The phaser breakdown is:
    //Port 0 - 4: RX Phaser for pins 0 - 8
    //            RX Phaser for pin 10
    //Port 5 & 6: Rx Phaser for pins 0 -  7
    //            RX Phaser for pins 8 - 10

    char dlogMsg[128];
    int freqNum = (*calFreq).first;
    signed int baseTID = RX_TID_BASE + (freqNum * 100000);
    std::string vernName = "RX";
    std::string freqName = (*calFreq).second.freqName;
//       double curFreq = (*calFreq).second.freqVal;
    double curPer = (*calFreq).second.perVal;
    _curFreq = freqNum;

    signed int TXRX_E_EXP_VAL = 768;
    signed int TXRX_E_MIN_VAL = 512;
    signed int TXRX_E_MAX_VAL = simMode ? SIM_MAX_LIM : 1536;

    signed int TXRX_L_EXP_VAL = 1536;
    signed int TXRX_L_MIN_VAL = simMode ? 500 : 1280;
    signed int TXRX_L_MAX_VAL = simMode ? SIM_MAX_LIM : 3328;


    switch (freqNum)
    {
    case 0:  //533MHz
	TXRX_E_EXP_VAL = 768;
	TXRX_E_MIN_VAL = 512;
	TXRX_E_MAX_VAL = simMode ? SIM_MAX_LIM : 1536;

	TXRX_L_EXP_VAL = 1536;
	TXRX_L_MIN_VAL = simMode ? 500 : 1280;
	TXRX_L_MAX_VAL = simMode ? SIM_MAX_LIM : 3328;
	break;
    case 1:  //640MHz
	TXRX_E_EXP_VAL = 512;
	TXRX_E_MIN_VAL = 320;  //384;
	TXRX_E_MAX_VAL = simMode ? SIM_MAX_LIM : 1408;

	TXRX_L_EXP_VAL = 1280;
	TXRX_L_MIN_VAL = simMode ? 500 : 1024;
	TXRX_L_MAX_VAL = simMode ? SIM_MAX_LIM : 3072;
	break;
    case 2:  //800MHz
	TXRX_E_EXP_VAL = 384;
	TXRX_E_MIN_VAL = 64;  //256;
	TXRX_E_MAX_VAL = simMode ? SIM_MAX_LIM : 1024;

	TXRX_L_EXP_VAL = 1024;
	TXRX_L_MIN_VAL = simMode ? 500 : 768;
	TXRX_L_MAX_VAL = simMode ? SIM_MAX_LIM : 2994;
	break;
    case 3:  //1066MHz
	TXRX_E_EXP_VAL = 256;
	TXRX_E_MIN_VAL = 16;  //128;
	TXRX_E_MAX_VAL = simMode ? SIM_MAX_LIM : 1024;

	TXRX_L_EXP_VAL = 768;
	TXRX_L_MIN_VAL = simMode ? 500 : 512;
	TXRX_L_MAX_VAL = simMode ? SIM_MAX_LIM : 2048;
	break;
    }

    signed int TXRX_VERN0_EXP     = (TXRX_E_EXP_VAL + TXRX_L_EXP_VAL) / 2;
    signed int TXRX_VERN0_MIN     = TXRX_VERN0_EXP - 512;
    signed int TXRX_VERN0_MAX     = simMode ? SIM_MAX_LIM : (TXRX_VERN0_EXP + 1280);

    const signed int VERN_E_EXP_VAL = 0x150;
    const signed int VERN_E_MIN_VAL = 0;     //
    const signed int VERN_E_MAX_VAL = simMode ? SIM_MAX_LIM : 0x200;

    //Vernier LATE value
    const signed int VERN_L_EXP_VAL = (signed int) (curPer / 5.0e-12);  // @ 533MHz
    const signed int VERN_L_MIN_VAL = VERN_L_EXP_VAL - 100;
    const signed int VERN_L_MAX_VAL = simMode ? SIM_MAX_LIM : VERN_L_EXP_VAL + 512;

    const signed int VERNIER_0_EXP     = (VERN_E_EXP_VAL + VERN_L_EXP_VAL) / 2;
    const signed int VERNIER_0_MIN     = VERNIER_0_EXP - 200;
    const signed int VERNIER_0_MAX     = simMode ? SIM_MAX_LIM : VERNIER_0_EXP + 350;

    //Set here and use for the whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Populate allPinRsrc from allMptPins
    const Core::Resource allPinRsrc(allMptPins.GetFilteredTesterBusResource());
    //Populate portRsrc from iPins
    const Core::Resource portRsrc(iPins.GetFilteredTesterBusResource());

    Core::Resource specialRsrc(specialRX_Pins.GetFilteredTesterBusResource());

    //Loop on all slots for setup for RX
    Core::SlotRsrcIter allPinSlotItr(allPinRsrc);

    Core::SlotRsrcIter specPinSlotItr(specialRsrc);

    if (!simMode)
    {
	Core::HWContext::ResourcePusher pushit(hwc, portRsrc);

	stopPat(hwc);
	{ Cosmos::MicroSecDelay::wait(100); }  //100uS
    }

    for(; (!allPinSlotItr.atEnd()); ++allPinSlotItr, ++specPinSlotItr)
    {
	m_slot = allPinSlotItr.getSlotId();
	if (m_slot == portRsrc.getSlotId())
	{
	    if (debugPrint())
		printf("measRxEdges::Initializing slot %d\n", m_slot);

	    reg.setResource(*allPinSlotItr);  //Set reg to current resource

	    reg.write(STARTUP_DLY, 0);  //Make sure this is 0

	    reg.write(PE_DRV_CTL, PE_DRV_CTL_DIG_CON | PE_DRV_CTL_DIG_CON_WE);  //Enable usage of DA and EN path control.

	    reg.write(T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset
	    reg.write(RX_T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset

	    reg.write(TX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
	    reg.write(RX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
	    reg.write(TX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset
	    reg.write(RX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset

	    reg.write(PE_RX_PHASE, 0);  //Set RX data phaser to initial value
	    reg.write(PE_RX_BIT_SHIFT, 0);  //Make sure we're at default
	    reg.write(RX_PE_PHASE_ADJ, 0x100);

	    reg.write(RX_CLK_DIV_OS, 0);
	    reg.write(TX_CLK_DLY_OS, 0);
	    reg.write(RX_CLK_DLY_OS, 0);

	    setMpatFailCntWind(reg, PE_CAL_FAIL_CNT_BASE_CNT >> PE_CAL_FAIL_CNT_BASE_CNT_OFFSET);

	    reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL_WE);  //Set up 1/0 counter mode

	    //Select synchronous data path with BOTH FD and FEA verniers bypassed
	    reg.write(PE_CH_DA_PATH_CTL,  PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
		      PE_CH_DA_PATH_CTL_SEL_FD_DA_WE | PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE |
		      PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE);

	    //Select synchronous compare from diag path with BOTH FD and FEA verniers bypassed
	    reg.write(PE_CH_CMP_PATH_CTL,  PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE |
		      PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE |
		      PE_CH_CMP_PATH_CTL_SEL_CA_DIAG | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE  |
		      PE_CH_CMP_PATH_CTL_SEL_CA_WE |
		      PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE);

	    break;
	}
    }  //Slot loop for RX setup

    charDataRZ[freqNum][0].firstVal = -1;
    charDataRZSpec1[freqNum][0].firstVal = -1;
    charDataRZSpec2[freqNum][0].firstVal = -1;
    charDataRO[freqNum][0].firstVal = -1;
    charDataROSpec1[freqNum][0].firstVal = -1;
    charDataROSpec2[freqNum][0].firstVal = -1;

    //There are some quirks regarding the RX data; as previously mentioned, the RX data is spread across
    //2 phasers per port but the same RXCK goes to both phasers.  This means that:
    //1) For the RXCK searches we need to have both segments feeding fails into the MPAT, i.e. pins 0-8 & 10,
    //   pins 12-20 & 22, etc.
    //2) For the RX phaser searches we need to treat the pin groups independantly.
    //
    //There is an added complication;  the fail count masking and readback is in separate registers, i.e. one
    //for each pin group: 0-8, 10, 12-20, 22, etc.  This makes the search interesting.
    //
    //Iterate over all ports - has only pins 0, 10, 12, 22, etc

    signed int prevTxBitShift = TX_BIT_SHIFT_DEFAULT;  //keep track of pin 60 / 72 TX BIT SHIFT

    for (PortRsrcIter portItr(portRsrc), allPinItr(*allPinSlotItr), specialItr(*specPinSlotItr);
	 !portItr.atEnd(); ++portItr)
    {
	Core::Resource tmpRsrc((*portItr).getFirstResourceItem());
	int tmpChan = tmpRsrc.getInstrRelativeId();
	int curPort = tmpChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	Core::Resource specRsrc((*specialItr).getFirstResourceItem());
	Core::Resource prevRsrc;
	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	signed int rxBitShiftVal = RX_BIT_SHIFT_DEFAULT;
	signed int txClkDlyVal = 0;

	//Iterate over all pins in each port
	for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
	{
	    Core::HWContext::ResourcePusher pushit(hwc, *chItr);
	    Core::Resource curRsrc(hwc.getResource());  //cache current resource
	    reg.setResource(hwc.getResource());  //Set resource for current port

	    m_chan = chItr.getInstrRelativeId();
	    m_slot = chItr.getSlotId();
	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int fpgaPortNum = portNum * 2;
	    int fpgaPortTX;
            if (portNum < 5)
	    { fpgaPortTX = portNum; }
	    else
	    {
		switch(m_chan)
		{
		case 60:
		    fpgaPortTX = 5;
		    break;
		case 69:
		    fpgaPortTX = 6;
		    break;
		case 72:
		    fpgaPortTX = 7;
		    break;
		case 81:
		    fpgaPortTX = 8;
		    break;
		}
	    }

	    charDataRZ[freqNum][m_chan].failDat.resize(MAX_RX_CHAR_DAT);
	    charDataRZSpec1[freqNum][m_chan].failDat.resize(MAX_RX_CHAR_DAT);
	    charDataRZSpec2[freqNum][m_chan].failDat.resize(MAX_RX_CHAR_DAT);
	    charDataRO[freqNum][m_chan].failDat.resize(MAX_RX_CHAR_DAT);
	    charDataROSpec1[freqNum][m_chan].failDat.resize(MAX_RX_CHAR_DAT);
	    charDataROSpec2[freqNum][m_chan].failDat.resize(MAX_RX_CHAR_DAT);

	    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
	    {
		printf("----- Channel %d-----\n", m_chan);
		printf("Starting value of PE_TX_BIT_SHIFT = %d\n", (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET);
	    }

	    if ((m_chan == 60) || (m_chan == 72))
	    {
		prevRsrc = hwc.getResource();  //Set resource to pin 60 or 72

		//Get value of PE_TX_BIT_SHIFT for base channel
		prevTxBitShift = calData.timing.bitCellVern0.tx.getElement()[freqNum][fpgaPortTX].getD(MP1::BITCELL_VERN0_UI);

  		if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
		{
		    printf("Storing resource for pin %d\n", prevRsrc.getInstrRelativeId());
		    printf("Storing TX_BIT_SHIFT of %d\n", prevTxBitShift);
		}
	    }

	    txClkDlyVal = 0;
	    ctlSpecial = false;  //Special port 5/6 pin?

	    if (((portNum < 5) && (modChan > 8)) ||
		((portNum > 4) && (modChan > 7)))
		fpgaPortNum++;

	    if (debugPrint() & BITCELL_DEBUG_PINS)
		printf("measRxEdges Found channel %d in portItr, FPGA port = %d\n", m_chan, fpgaPortNum);

	    int calPins = 0;
	    int failPinCnt = 0;
	    signed int failMax = 0;
	    signed int testID = baseTID;

	    //Iterate over all port pins to build fail mask and set max fail count
	    for (Core::RsrcItemIter tmpChItr(*allPinItr); !tmpChItr.atEnd(); ++tmpChItr)
	    {
		int tempSlot = tmpChItr.getSlotId();
		int tempChan = tmpChItr.getInstrRelativeId();
		int tempPort = tempChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
		int tempModChan = tempChan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		int tempFpgaPort = tempPort * 2;
		if (((tempPort < 5) && (tempModChan > 8)) ||
		    ((tempPort > 4) && (tempModChan > 7)))
		    tempFpgaPort++;
		if (tempFpgaPort == fpgaPortNum)
		{
		    if (((tempPort < 5) && (tempModChan < 9)) || (((tempPort > 4) && (tempModChan < 8))))
		    {
			calPins |= (1 << tempModChan);
			failPinCnt++;
			if (debugPrint() & BITCELL_DEBUG_PINS)
			    printf("measRxEdges - Found slot %d, channel %d in allPinItr, fpgaPort = %d\n", tempSlot, tempChan, tempFpgaPort);
		    }
		    else if ((tempModChan < 11) &&
			     ((tempPort > 4) ||
			      ((tempPort < 5) && (tempModChan == 10))))
		    {
			calPins |= (1 << tempModChan);
			failPinCnt++;
			if (debugPrint() & BITCELL_DEBUG_PINS)
			    printf("measRxEdges - Found slot %d, channel %d in allPinItr, fpgaPort = %d\n", tempSlot, tempChan, tempFpgaPort);
		    }
		}
	    }

	    failMax = FAIL_MAX_PER_PORT * failPinCnt;  //up to 10 pins per FPGA ports 0 - 4, 11 on ports 5 & 6

	    if (portNum > 4)
	    {
		//Exclude pin 10 from port 5 & 6 for channel 69 and 81
 		if (modChan == 9)
		{
		    calPins = 0x300;
		    failMax = FAIL_MAX_PER_PORT * 2;
		    ctlSpecial = true;
		}

		//Use ONLY pin 10 from port 5 & 6 for channel 70 and 82
 		if (modChan == 10)
		{
		    calPins = 0x400;
		    failMax = FAIL_MAX_PER_PORT;
		}
	    }

	    rxBitCellData[freqName].setData(m_slot, m_chan, FailMax_Dat, failMax);
	    rxBitCellData[freqName].setData(m_slot, m_chan, CalPins_Dat, calPins);

	    if (debugPrint() & BITCELL_DEBUG_RX_VERN0)
	    {
		printf("calPins = 0x%X\n", calPins);
		printf("failMax for slot %d, channel %d = 0x%X\n",
		       m_slot, m_chan, rxBitCellData[freqName].getData(m_slot, m_chan, FailMax_Dat));
		printf("Writing RX bit shift to %d\n", rxBitShiftVal);
	    }

	    reg.write(PE_RX_BIT_SHIFT, rxBitShiftVal);  //Make sure we're at default

 	    if ((m_chan == 69) || (m_chan == 81))
	    {
		reg.setResource(prevRsrc);    //Set resource to pin 60 or 72
		int prevChan =  prevRsrc.getInstrRelativeId();

		if (charDataRZ[freqNum][ prevRsrc.getInstrRelativeId()].bitCellTweak)
		{
		    //Base pin TX bit cell was previously decremented to align data so do it here also.
		    prevTxBitShift--;
		    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
			printf("Applying base pin TX bit cell tweak\n");
		}

		if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
		{
		    printf("Restoring RX bit shift for pin %d to %d\n", prevChan, rxBitShiftVal);
		    printf("Restoring TX bit shift for pin %d to %d\n", prevChan, prevTxBitShift);
		}

		reg.write(PE_RX_BIT_SHIFT, rxBitShiftVal);  //Make sure we're at default

		reg.write(PE_TX_BIT_SHIFT, prevTxBitShift);  //Restore original TX bit shift

		reg.setResource(curRsrc);  //Set resource for current port
	    }

	    //These special pins share TX_PORT2PORT_DESKEW with 0 - 8 so we need
	    //to make sure search starts at init point for these pins
	    reg.write(TX_PORT2PORT_DESKEW, txClkDlyVal);

	    setMpatFailCntPins(reg, calPins);  //Select pins to count transitions on

	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(100); }  //100uS

	    signed int searchRslt = 0;

	    if (!simMode)
	    {
		startPat(hwc, "mySeq0101");  //Start 0101 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    reg.setResource(curRsrc);  //Set resource for current port
	    reg.write(TX_PORT2PORT_DESKEW, 0);

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		printf("Aquiring channel %d RZ char data for RX.....\n", m_chan);

	    for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
	    {
		if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		{
		    if ((clkDivVal == 0) && ((m_chan == 69) || (m_chan == 81)))
		    {
			reg.setResource(prevRsrc);    //Set resource to pin 60 or 72
			printf("Pin %d \n", m_chan - 9);
			printf("   PE_TX_BIT_SHIFT = %d\n", reg.read(PE_TX_BIT_SHIFT) & 0x3F);
			reg.setResource(curRsrc);  //Set resource for current port
			printf("Pin %d \n", m_chan);
			printf("   PE_TX_BIT_SHIFT = %d\n", reg.read(PE_TX_BIT_SHIFT) & 0x3F);
			printf("   TX_PORT2PORT_DESKEW = %d\n", reg.read(TX_PORT2PORT_DESKEW));
			printf("   PE_CAL_CTL = %d\n", reg.read(PE_CAL_CTL));
			printf("   PE_CAL_FAIL_CNT = 0x%X\n", reg.read(PE_CAL_FAIL_CNT));
		    }
		}

		reg.write(TX_PORT2PORT_DESKEW, clkDivVal);

		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

  		//Average 5 fail counts
		signed int zeroCnt, oneCnt;

		if ((m_chan == 69) || (m_chan == 81))
		{
		    //Special for port 5 & 6 - need to gather pins 8 and 9
		    //seperately so we can determine which bit shift to tweak
		    //gather data for previous channel
		    reg.setResource(prevRsrc);    //Set resource to pin 68 (60) or 80 (72)
		    reg.write(PE_CAL_CTL, PE_CAL_CTL_CH_EN_WE | 0x100);  //

 		    charDataRZSpec2[freqNum][m_chan - 9].failDat[clkDivVal] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, 0);
		    reg.setResource(curRsrc);  //Set resource for current port
		}

		if ((m_chan == 69) || (m_chan == 81))
		{
		    reg.write(PE_CAL_CTL, PE_CAL_CTL_CH_EN_WE | 0x200);  //
		}

		charDataRZ[freqNum][m_chan].failDat[clkDivVal] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, 0);
if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
{
    printf("charDataRZ for delay of %d on channel %d = %d\n", clkDivVal, m_chan, charDataRZ[freqNum][m_chan].failDat[clkDivVal]);
}

		if ((m_chan == 69) || (m_chan == 81))
		{
		    charDataRZSpec1[freqNum][m_chan].failDat[clkDivVal] = charDataRZ[freqNum][m_chan].failDat[clkDivVal];

		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			{
			    printf("charDataRZSpec1 for delay of %d on channel %d = %d\n", clkDivVal, m_chan, charDataRZSpec1[freqNum][m_chan].failDat[clkDivVal]);
			    printf("charDataRZSpec2 for delay of %d on channel %d = %d\n", clkDivVal, m_chan - 9, charDataRZSpec2[freqNum][m_chan-9].failDat[clkDivVal]);
			}

		    charDataRZ[freqNum][m_chan].failDat[clkDivVal] =
			charDataRZSpec1[freqNum][m_chan].failDat[clkDivVal] +
			charDataRZSpec2[freqNum][m_chan - 9].failDat[clkDivVal];
		}

	    }  //clock delay loop

	    if (!simMode)
	    {
		Core::HWContext::ResourcePusher pushit(hwc, portRsrc);

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

		startPat(hwc, "mySeq1010");  //Start 1010 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    //Take 'RO' data
	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		printf("Aquiring channel %d RO char data for RX.....\n", m_chan);

	    reg.setResource(curRsrc);  //Set resource for current port
	    for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
	    {
		reg.write(TX_PORT2PORT_DESKEW, clkDivVal);  //Write whole card
		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

  		//Average 5 fail counts
		signed int zeroCnt, oneCnt;

		if ((m_chan == 69) || (m_chan == 81))
		{
		    //Special for port 5 & 6 - need to gather pins 8 and 9
		    //seperately so we can determine which bit shift to tweak
		    //gather data for previous channel
		    reg.setResource(prevRsrc);    //Set resource to pin 68 (60) or 80 (72)
		    reg.write(PE_CAL_CTL, PE_CAL_CTL_CH_EN_WE | 0x100);  //

 		    charDataROSpec2[freqNum][m_chan - 9].failDat[clkDivVal] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, 0);
		    reg.setResource(curRsrc);  //Set resource for current port
		}

		if ((m_chan == 69) || (m_chan == 81))
		{
		    reg.write(PE_CAL_CTL, PE_CAL_CTL_CH_EN_WE | 0x200);  //
		}

		charDataRO[freqNum][m_chan].failDat[clkDivVal] = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, 0);
if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
{
    printf("charDataRO for delay of %d on channel %d = %d\n", clkDivVal, m_chan, charDataRO[freqNum][m_chan].failDat[clkDivVal]);
}

		if ((m_chan == 69) || (m_chan == 81))
		{
		    charDataROSpec1[freqNum][m_chan].failDat[clkDivVal] = charDataRO[freqNum][m_chan].failDat[clkDivVal];
			if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			{
			    printf("charDataROSpec1 for delay of %d on channel %d = %d\n", clkDivVal, m_chan, charDataROSpec1[freqNum][m_chan].failDat[clkDivVal]);
			    printf("charDataROSpec2 for delay of %d on channel %d = %d\n", clkDivVal, m_chan - 9, charDataROSpec2[freqNum][m_chan-9].failDat[clkDivVal]);
			}

		    charDataRO[freqNum][m_chan].failDat[clkDivVal] =
			charDataROSpec1[freqNum][m_chan].failDat[clkDivVal] +
			charDataROSpec2[freqNum][m_chan - 9].failDat[clkDivVal];
		}
	    }  //clock delay loop


	    bool transFoundRZ = false;
	    bool transFoundRO = false;
	    bool datOK = true;

	    //print out full fail counts
		if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
	    {
		printf("CH %d  ", m_chan);
		for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
		{ printf("%d ",  charDataRZ[freqNum][m_chan].failDat[clkDivVal]); }
		
		printf("\n");
		printf("CH %d  ", m_chan);

		for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
		{ printf("%d ",  charDataRO[freqNum][m_chan].failDat[clkDivVal]); }

		printf("\n");

	    }

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
	    {
 		int num10s = 0;
 		int num100s = 0;
		printf("          ");
		for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
		{
		    if ((clkDivVal % 100) == 0)
		    {
//			printf("clkDivVal = %d, clkDivVal mod 100 = %d\n", clkDivVal, clkDivVal % 100);
			printf("%d                   ",  num100s % 10);
			num100s++;
		    }
		    else if ((clkDivVal % 10) == 0)
			printf("                    ");

		}
		printf("\n");

		printf("          ");
		for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
		{
		    if ((clkDivVal % 10) == 0)
		    {
			printf("%d                   ",  num10s % 10);
			num10s++;
		    }
		}
		printf("\n");

		printf("          ");
		for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
		{
		    if ((clkDivVal % 10) == 0)
			printf("|                   ");
		}
		printf("\n");
	    }

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		printf("CH %2d  RZ ", m_chan);

	    const int MAX_RX_DISP = MAX_RX_CHAR_DAT;

	    charDataRZ[freqNum][m_chan].first0 = -1;
	    charDataRZ[freqNum][m_chan].last0 = -1;
	    charDataRZ[freqNum][m_chan].first1 = -1;
	    charDataRZ[freqNum][m_chan].last1 = -1;

	    //Print out RZ data
	    charDataRZ[freqNum][m_chan].firstVal = charDataRZ[freqNum][m_chan].failDat[0];
	    charDataRZ[freqNum][m_chan].lastVal = charDataRZ[freqNum][m_chan].failDat[MAX_RX_CHAR_DAT - 1];
	    for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
	    {
		if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] != charDataRZ[freqNum][m_chan].failDat[0])
		{
//		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
//			printf("Found RZ transiton on channel %d at delay of %d\n", m_chan, clkDivVal);
		    transFoundRZ = true;
		}

		if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] == 0)
		{
		    if (clkDivVal < MAX_TX_CHAR_DAT)
		    {
			if (charDataRZ[freqNum][m_chan].first0 == -1)
			    charDataRZ[freqNum][m_chan].first0 = clkDivVal;
			charDataRZ[freqNum][m_chan].last0 = clkDivVal;
		    }
		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			printf("0 ");
		}
		else if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] == failMax)
		{
		    if (clkDivVal < MAX_RX_CHAR_DAT)
		    {
			if (charDataRZ[freqNum][m_chan].first1 == -1)
			    charDataRZ[freqNum][m_chan].first1 = clkDivVal;
			charDataRZ[freqNum][m_chan].last1 = clkDivVal;
		    }
		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			printf("1 ");
		}
		else if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		{
		    if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] > (failMax / 2))
			printf("> ");
		    else if (charDataRZ[freqNum][m_chan].failDat[clkDivVal] < (failMax / 2))
			printf("< ");
		    else
			printf("+ ");
		}
	    }

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		printf("\n");

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		printf("CH %2d  RO ", m_chan);

	    charDataRO[freqNum][m_chan].first0 = -1;
	    charDataRO[freqNum][m_chan].last0 = -1;
	    charDataRO[freqNum][m_chan].first1 = -1;
	    charDataRO[freqNum][m_chan].last1 = -1;

	    charDataRO[freqNum][m_chan].firstVal = charDataRO[freqNum][m_chan].failDat[0];
	    charDataRO[freqNum][m_chan].lastVal = charDataRO[freqNum][m_chan].failDat[MAX_RX_CHAR_DAT - 1];

	    //Print out RO data
	    for (int clkDivVal = 0; clkDivVal < MAX_RX_CHAR_DAT; clkDivVal++)
	    {
		if (charDataRO[freqNum][m_chan].failDat[clkDivVal] != charDataRO[freqNum][m_chan].failDat[0])
		{
//		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
//			printf("Found RO transiton on channel %d at delay of %d\n", m_chan, clkDivVal);
		    transFoundRO = true;
		}

		if (charDataRO[freqNum][m_chan].failDat[clkDivVal] == 0)
		{
		    if (clkDivVal < MAX_RX_DISP)
		    {
			if (charDataRO[freqNum][m_chan].first0 == -1)
			    charDataRO[freqNum][m_chan].first0 = clkDivVal;
			charDataRO[freqNum][m_chan].last0 = clkDivVal;
		    }
		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			printf("0 ");
		}
		else if (charDataRO[freqNum][m_chan].failDat[clkDivVal] == failMax)
		{
		    if (clkDivVal < MAX_RX_DISP)
		    {
			if (charDataRO[freqNum][m_chan].first1 == -1)
			    charDataRO[freqNum][m_chan].first1 = clkDivVal;
			charDataRO[freqNum][m_chan].last1 = clkDivVal;
		    }

		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			printf("1 ");
		}
		else  if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		{
		    if (charDataRO[freqNum][m_chan].failDat[clkDivVal] > (failMax / 2))
			printf("> ");
		    else if (charDataRO[freqNum][m_chan].failDat[clkDivVal] < (failMax / 2))
			printf("< ");
		    else
			printf("+ ");
		}
	    }

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		printf("\n");

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
	    {
		printf("CH %d RZ  first 0 = %d, last 0 = %d, first 1 = %d, last 1 = %d\n",
		       m_chan,
		       charDataRZ[freqNum][m_chan].first0, charDataRZ[freqNum][m_chan].last0,
		       charDataRZ[freqNum][m_chan].first1, charDataRZ[freqNum][m_chan].last1);

		printf("CH %d RO  first 0 = %d, last 0 = %d, first 1 = %d, last 1 = %d\n",
		       m_chan,
		       charDataRO[freqNum][m_chan].first0, charDataRO[freqNum][m_chan].last0,
		       charDataRO[freqNum][m_chan].first1, charDataRO[freqNum][m_chan].last1);

		printf("\n");
	    }

	    //Check data validity

	    int firstVal_RZ = charDataRZ[freqNum][m_chan].firstVal;
	    //int firstVal_RZ_Spec = 2048;
	    //int firstVal_RO_Spec = 2048;
	    /*if ((m_chan == 69) || (m_chan == 81))
	    {
		firstVal_RZ_Spec = charDataRZSpec1[freqNum][m_chan - 9].failDat[0];
		firstVal_RO_Spec = charDataROSpec1[freqNum][m_chan - 9].failDat[0];
	    }*/

	    int lastVal_RZ = charDataRZ[freqNum][m_chan].lastVal;

	    int firstVal_RO = charDataRO[freqNum][m_chan].firstVal;
	    //int lastVal_RO = charDataRO[freqNum][m_chan].lastVal;

	    int firstStable = -1;
	    int lastStable = -1;
	    int stableCnt = 0;
	    const int REQUIRED_STABILITY_ZONE = 15;
	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		printf("Checking RX stability at frequency %d\n", freqNum);

	    //Look for a stable zone
	    bool stablePoint(false);
	    for(int tmpCnt = 0; tmpCnt < MAX_RX_CHAR_DAT; tmpCnt++)
	    {
		stablePoint = false;
		if ((m_chan == 69) || (m_chan == 81))
		{
		    //IF we have opposite data for BOTH RZ AND RO between the 'special' channel and its base
		    if ((
			 (
			  ((charDataRZSpec1[freqNum][m_chan].failDat[tmpCnt] == 0) &&          //if we have opposite data
			   (charDataRZSpec2[freqNum][m_chan - 9].failDat[tmpCnt] == 1024)) ||

			  ((charDataRZSpec1[freqNum][m_chan].failDat[tmpCnt] == 1024) &&
			   (charDataRZSpec2[freqNum][m_chan - 9].failDat[tmpCnt] == 0))
			  ) &&

			 (
			  ((charDataROSpec1[freqNum][m_chan].failDat[tmpCnt] == 0) &&
			   (charDataROSpec2[freqNum][m_chan - 9].failDat[tmpCnt] == 1024)) ||

			  ((charDataROSpec1[freqNum][m_chan].failDat[tmpCnt] == 1024) &&
			   (charDataROSpec2[freqNum][m_chan - 9].failDat[tmpCnt] == 0))
			  )
			 ) ||
			//OR IF we have either NO fails OR ALL fails AND the RZ data is != RO data
			(
			 (((charDataRZ[freqNum][m_chan].failDat[tmpCnt] == 0) ||
			   (charDataRZ[freqNum][m_chan].failDat[tmpCnt] == failMax)) &&
			  ((charDataRO[freqNum][m_chan].failDat[tmpCnt] == 0) ||
			   (charDataRO[freqNum][m_chan].failDat[tmpCnt] == failMax))) &&
			 (charDataRZ[freqNum][m_chan].failDat[tmpCnt] != charDataRO[freqNum][m_chan].failDat[tmpCnt])
			)
			)
			stablePoint = true;
		}
		else
		{
		    //IF we have either ALL pass or ALL fail and opposite data between RZ AND RO
		    if (
			(((charDataRZ[freqNum][m_chan].failDat[tmpCnt] == 0) ||
			  (charDataRZ[freqNum][m_chan].failDat[tmpCnt] == failMax)) &&
			 ((charDataRO[freqNum][m_chan].failDat[tmpCnt] == 0) ||
			  (charDataRO[freqNum][m_chan].failDat[tmpCnt] == failMax))) &&
			(charDataRZ[freqNum][m_chan].failDat[tmpCnt] != charDataRO[freqNum][m_chan].failDat[tmpCnt])
			)
			stablePoint = true;
		}

		if (stablePoint)
		{
		    if (firstStable == -1)
			firstStable = tmpCnt;

		    stableCnt++;

		    lastStable = tmpCnt;
		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			printf(" %d ", tmpCnt);
		}
		else if (firstStable != -1)
		{
		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			printf("Found instability - resetting\n");
		    if (stableCnt < REQUIRED_STABILITY_ZONE)
		    {
			firstStable = -1;
			stableCnt = 0;
		    }
		    else
			break;
		}

		if (stableCnt == REQUIRED_STABILITY_ZONE)
		    break;
	    }  //data loop

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
	    {
		printf("\n");
		printf("firstStable = %d\n", firstStable);
		printf("lastStable = %d\n", lastStable);
	    }

	    charDataRZ[freqNum][m_chan].bitCellTweak = false;

	    firstVal_RZ = charDataRZ[freqNum][m_chan].failDat[firstStable];
	    lastVal_RZ = charDataRZ[freqNum][m_chan].failDat[lastStable];
	    firstVal_RO = charDataRO[freqNum][m_chan].failDat[firstStable];
	    //lastVal_RO = charDataRO[freqNum][m_chan].failDat[lastStable];
	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
	    {
 		printf("firstVal_RZ = %d\n", firstVal_RZ);
		printf("lastVal_RZ = %d\n", lastVal_RZ);
		if ((m_chan == 69) || (m_chan == 81))
		{
		    printf("first RZ_Spec1 = %d\n", charDataRZSpec1[freqNum][m_chan].failDat[firstStable]);
		    printf("first RZ_Spec2 = %d\n", charDataRZSpec2[freqNum][m_chan - 9].failDat[firstStable]);
		    printf("first RO_Spec1 = %d\n", charDataROSpec1[freqNum][m_chan].failDat[firstStable]);
		    printf("first RO_Spec2 = %d\n", charDataROSpec2[freqNum][m_chan - 9].failDat[firstStable]);
		}
	    }

	    
	    if ((m_chan == 69) || (m_chan == 81))
	    {
		//IF first stable on BOTH special channel AND base is NO fails
		//OR data is opposite between special channel AND base
		//then the TX bit cell needs to be tweaked.
 		if (((charDataRZSpec1[freqNum][m_chan].failDat[firstStable] == 0) && (charDataRZSpec2[freqNum][m_chan - 9].failDat[firstStable] == 0)) ||
 		    ((charDataRZSpec1[freqNum][m_chan].failDat[firstStable] == 1024) && (charDataRZSpec2[freqNum][m_chan - 9].failDat[firstStable] == 0)) ||
		    ((charDataRZSpec1[freqNum][m_chan].failDat[firstStable] == 0) && (charDataRZSpec2[freqNum][m_chan - 9].failDat[firstStable] == 1024)))
		{
		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		    {
			printf("Found condition\n");
			printf("channel %d charDataRZ shows %d fails\n", m_chan, charDataRZ[freqNum][m_chan].failDat[firstStable]);
			printf("channel %d charDataRZSpec1 shows %d fails\n", m_chan, charDataRZSpec1[freqNum][m_chan].failDat[firstStable]);
			printf("channel %d charDataRZSpec2 shows %d fails\n", m_chan - 9, charDataRZSpec2[freqNum][m_chan - 9].failDat[firstStable]);
		    }
		    charDataRZ[freqNum][m_chan].bitCellTweak = true;
		}
	    }
	    else
	    {
	    if ((firstVal_RZ == lastVal_RZ) && ((firstVal_RZ == failMax) || (firstVal_RZ == 0)))
	    {
		//    F                  L
		//1a: 1111111111111111111111111>><<00000000000  //RZ
		//3a: 0000000000000000000000000<<>>11111111111  //RO
		if (firstVal_RZ == 0)
		{
		    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			printf("Found zero first RZ value - decrementing channel %d TX bit cell\n", m_chan);

		    charDataRZ[freqNum][m_chan].bitCellTweak = true;
		}
	    }
	    else
	    {
		if (((firstVal_RZ == failMax) || (firstVal_RZ == 0)) &&
		    ((firstVal_RO == 0) || (firstVal_RO == failMax)))
		{
		    //We have a stable starting point - figure if we
		    //have to flip or not
		    if ((firstVal_RZ == 0) && (lastStable >= 10))
		    {
			//See where our stable zone ends
			//    F                  L
			//1b: 1111111111111111111>><<00000000000000000  RZ last > 50% 1s
			//1c: 1111111111111111>><<00000000000000000000  RZ last < 50% 1s

			    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
				printf("Found (firstVal_RZ == 0) && (lastStable >= 10) - setting channel %d bitCellTweak\n", m_chan);
			charDataRZ[freqNum][m_chan].bitCellTweak = true;
		    }

		    //    F                  L
		    //3b: 0000000000000000000<<>>11111111111111111  RO last < 50% 1s
		    //3c: 0000000000000000<<>>11111111111111111111  RO last > 50% 1s

		}
		else
		{
		    //    F                  L
		    //5a: <<<<<<<><>>>>>11111111111111111111111111
		    //    F                  L
		    //6a: >>>>>>>><<<<<<<000000000000000000000000
		    if (charDataRZ[freqNum][m_chan].failDat[firstStable] == 0)
		    {

			    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
				printf("Found charDataRZ[freqNum][m_chan].failDat[firstStable] == 0 - setting channel %d bitCellTweak\n", m_chan);
			charDataRZ[freqNum][m_chan].bitCellTweak = true;
		    }
		}
	    }
	    }  // m_chan != 69 && m_chan != 81

	    int txClkDlyVal = firstStable + 5;
	    int txBitShiftVal = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
	    charDataRZ[freqNum][m_chan].e2SearchStart = firstStable + 5;

	    if (charDataRZ[freqNum][m_chan].bitCellTweak)
	    {
		if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
		    printf("Decrementing TX Bit Shift\n");

		if ((m_chan == 69) || (m_chan == 81))
		{
		    int prevChan = prevRsrc.getInstrRelativeId();
		    //if base channel (60 or 72) starts with 0s decrement TX bit shift of that channel
		    if (charDataRZSpec2[freqNum][prevChan].failDat[firstStable] == 0)
		    {
			reg.setResource(prevRsrc);    //Set resource to pin 60 or 72
			int curTX_BitShift = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET;
			curTX_BitShift--;

			if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
			    printf("Writing TX bit shift for pin %d to %d\n", prevChan, curTX_BitShift);

			reg.write(PE_TX_BIT_SHIFT, curTX_BitShift);

			reg.setResource(curRsrc);  //Set resource for current port
		    }

		    //if the channel being calibrated starts with 0s decrement TX bit shift of that channel
		    if (charDataRZSpec1[freqNum][m_chan].failDat[firstStable] == 0)
		    {
			txBitShiftVal--;
			if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
			    printf("Writing TX bit shift for pin %d to %d\n", m_chan, txBitShiftVal);
			reg.write(PE_TX_BIT_SHIFT, txBitShiftVal);
		    }
		}
		else
		{
		    txBitShiftVal--;
		    reg.write(PE_TX_BIT_SHIFT, txBitShiftVal);
		}

	    }  //if bitCellTweak

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
	    {
		printf("TX bit shift = %d\n", txBitShiftVal);
		printf("TX search start = %d\n", txClkDlyVal);
	    }

	    //Check data validity
	    if ((m_chan == 69) || (m_chan == 81))
	    {
		if ((charDataRZSpec1[freqNum][m_chan].failDat[0] != 0) && (charDataRZSpec2[freqNum][m_chan - 9].failDat[0] < 1024) && (!transFoundRZ))
		    datOK = false;

		if ((charDataROSpec1[freqNum][m_chan].failDat[0] < 1024) && (charDataROSpec2[freqNum][m_chan - 9].failDat[0] != 0) && (!transFoundRO))
		    datOK = false;
	    }
	    else
	    {
		if ((charDataRZ[freqNum][m_chan].failDat[0] == charDataRO[freqNum][m_chan].failDat[0]) &&
		    ((!transFoundRZ) && (!transFoundRO)))
		    datOK = false;

		if ((charDataRZ[freqNum][m_chan].failDat[0] != 0) && (charDataRZ[freqNum][m_chan].failDat[0] != failMax) && (!transFoundRZ))
		    datOK = false;

		if ((charDataRO[freqNum][m_chan].failDat[0] != 0) && (charDataRO[freqNum][m_chan].failDat[0] != failMax) && (!transFoundRO))
		    datOK = false;
	    }

	    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
	    {
		printf("First RZ = %d\n", charDataRZ[freqNum][m_chan].failDat[0]);
		printf("Last RZ = %d\n", charDataRZ[freqNum][m_chan].failDat[MAX_TX_CHAR_DAT - 1]);
		printf("First RO = %d\n", charDataRO[freqNum][m_chan].failDat[0]);
		printf("RZ transition  found = %d\n", transFoundRZ);
		printf("RO transition  found = %d\n", transFoundRO);
	    }

	    if (!datOK)
	    {
		DCV::GenericDlog::DLog(0,
				       m_slot, m_chan,
				       1, 0, 0, 0,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				       "ERROR IN DATA AQUISITION! CANNOT FIND VALID DATA", 0);
	    }

	    // ==================================================
	    // Initial alignment of RXCK to TXCK
	    // ==================================================

	    signed int simBase = freqNum * 100000 + (m_slot * 1000);

	    // ==========================================
	    // Step 1:
	    //    Setup:
	    //      1) TX clock vernier = 0
	    //      2) RX clock vernier = 0
	    //      3) RX data phaser = 0
	    //
	    //    Meas: Use the TX_PORT2PORT_DESKEW register to find the earliest point
	    //          that ALL 0s are seen in the MPAT FPGA fail counter.
	    //          This finds the leading edge of the data
	    //
	    // Value = RX_TXMeas
	    // ==========================================
	    PortRsrcIter tmpPortItr(*chItr);
	    Core::Resource tmpRsrc(*chItr);

	    if (!simMode)
	    {
		Core::HWContext::ResourcePusher pushit(hwc, portRsrc);

		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

		startPat(hwc, "mySeq0101");  //Start 0101 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }


	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		searchRslt = bitCellSearch(tmpPortItr,   //HW access
					   search_TxClkDlyForRx,     //What are we searching with
					   txClkDlyVal,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_All_0s,  //Signature
					   failMax,        //Max possible fails
					   false,          //Look for 50%
					   tmpRsrc);       //special rsrc (dummy)
	    }

	    rxBitCellData[freqName].setData(m_slot, m_chan, Vern_TXRX_E1_Dat, searchRslt);

	    if (searchRslt < 0)
		printError(searchRslt, "TXRX_E1_Meas", testID + TXRX_E1_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell TXRX_E1_Meas search result -- Frequency = %s (%fnS period)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TXRX_E1_TID,
				       m_slot, m_chan,
				       rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_E1_Dat),
				       TXRX_E_EXP_VAL, TXRX_E_MIN_VAL, TXRX_E_MAX_VAL,
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }

	    // ==========================================
	    // Step 2:
	    //    Setup:
	    //      1) TX clock vernier = 0
	    //      2) RX clock vernier = 0
	    //      3) RX data phaser = 0
	    //
	    //    Meas: Use the TX_PORT2PORT_DESKEW register to find the latest point
	    //          that NOT ALL 0s are seen in the MPAT FPGA fail counter.
	    //          This finds the trailing edge of the data
	    //
	    //	  Value = Vern_TXRX_L1
	    //
	    // ==========================================

	    txClkDlyVal = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_E1_Dat) + 0x10;

	    simBase += 100;
	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		searchRslt = bitCellSearch(tmpPortItr,   //HW access
					   search_TxClkDlyForRx,     //What are we searching with
					   txClkDlyVal,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_NOT_All_0s,  //Signature
					   failMax,        //Max possible fails
					   false,          //Look for 50%
					   tmpRsrc);       //special rsrc (dummy)
	    }

	    rxBitCellData[freqName].setData(m_slot, m_chan, Vern_TXRX_L1_Dat, searchRslt);

	    if (searchRslt < 0)
		printError(searchRslt, "TXRX_L1_Meas", testID + TXRX_L1_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell TXRX_L1_Meas search result -- Frequency = %s (%fnS period)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + TXRX_L1_TID,
				       m_slot, m_chan,
				       rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_L1_Dat),
				       TXRX_L_EXP_VAL, TXRX_L_MIN_VAL, TXRX_L_MAX_VAL,
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }

	    snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell TXRX_Vern0 -- Frequency = %s (%fnS period)", freqName.c_str(), curPer * 1e9);
	    DCV::GenericDlog::DLog(testID + TXRX_Vern0_TID,
				   m_slot, m_chan,
				   (rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_E1_Dat) + rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_L1_Dat)) / 2,
				   TXRX_VERN0_EXP, TXRX_VERN0_MIN, TXRX_VERN0_MAX,
				   DCV::DLOG_SCALE_NONE,
				   DCV::DLOG_UNIT_INT,   //HEX16,
				   dlogMsg, 0);

	    setMpatFailCntPins(reg, 0);  //De-select all pins

	}  //per-port rsrc iterator

	++allPinItr;  //Increment allPin group iterator

	if (curPort == 5)
	    ++specialItr;  //bump special iterator to port 6
    }  //port loop

    //
    //Set up for RX Vernier0
    //

    //Setup current slot
    m_slot = portRsrc.getSlotId();
//	printf("Initializing slot %d\n", m_slot);

    reg.setResource(portRsrc);  //hwc.getResource());  //Set reg to current resource

    setClkRateReg(reg, RATE_CLK_RXCK_SEL, 0, 0);  //Full rate RXCK

    reg.write(RX_CLK_DIV_OS, 0);
    reg.write(TX_PORT2PORT_DESKEW, 0);
    reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL | PE_CAL_CTL_CMP_SEL_WE);  //Select A/5 mode

    //
    //Take measurements to calculate RX Vernier0
    //

    for (PortRsrcIter portItr(portRsrc), specialItr(*specPinSlotItr);
	 !portItr.atEnd(); ++portItr)
    {
	Core::Resource tmpRsrc((*portItr).getFirstResourceItem());
	int tmpChan = tmpRsrc.getInstrRelativeId();
	int curPort = tmpChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	Core::Resource specRsrc((*specialItr).getFirstResourceItem());
	Core::Resource prevRsrc;

	//Iterate over channels in port
	for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
	{
	    Core::HWContext::ResourcePusher pushit(hwc, *chItr);
	    Core::Resource curRsrc(hwc.getResource());  //cache current resource
	    reg.setResource(curRsrc);  //Set resource for current port

	    Core::Resource specRsrc((*specialItr).getFirstResourceItem());

	    m_slot = chItr.getSlotId();
	    m_chan = chItr.getInstrRelativeId();
	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    int fpgaPortNum = portNum * 2;
 	    bool keepDefaultRxBitShift = false;

	    if ((m_chan == 60) || (m_chan == 72))
		prevRsrc = hwc.getResource();  //Set resource to pin 60 or 72

	    ctlSpecial = false;  //Special port 5/6 pin?
	    int specChan = 0;

	    //Don't search pin 10s on ports 5 & 6
	    if ((portNum > 4) && (modChan == 10))
		continue;

	    if (((portNum < 5) && (modChan > 8)) ||
		((portNum > 4) && (modChan > 7)))
		fpgaPortNum++;

	    signed int simBase = freqNum * 100000 + (m_slot * 1000) + 200;

	    int calPins = rxBitCellData[freqName].getData(m_slot, m_chan, CalPins_Dat);
	    signed int failMax = rxBitCellData[freqName].getData(m_slot, m_chan, FailMax_Dat);

	    if ((portNum > 4) && (modChan == 9))
	    {
		ctlSpecial = true;
		specChan = specRsrc.getInstrRelativeId();
		if (debugPrint() & BITCELL_DEBUG_RX_VERN0)
		    printf("Special channel = %d\n", specChan);
//		calPins |= 0x400;
//		failMax += FAIL_MAX_PER_PORT;
	    }

	    if (debugPrint() & BITCELL_DEBUG_RX_VERN0)
	    {
		printf("measRxEdges Vern0 - calPins = 0x%X\n", calPins);
		printf("measRxEdges Vern0 - failMax for slot %d, channel %d = 0x%X\n",  m_slot, m_chan, failMax);
	    }

	    setMpatFailCntPins(reg, calPins);  //Select pins to count transitions on

//signed int txRxPairStart = 0;
////signed int atxRxPairStart = 0;
//signed int testID = baseTID;
//signed int txrx_Vern0 = (rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_E1_Dat) +
//			 rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_L1_Dat)) / 2;
//signed int searchRslt = 0;
//bool port56TxBitShift = false;
//signed int saveTxBitShift = 0;  //Save channel 60/72 TX bit shift

//#if 0
	    if (!simMode)
	    {
		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
		startPat(hwc, "mySeq0101");  //Start 0101 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    // ==========================================
	    // Step 3:
	    //    Setup:
	    //      1) 0101 clock pattern for the data.
	    //      2) RX data phaser = 0
	    //      3) TX_CLK_DIV_OS = TXRX_V0
	    //
	    //    Meas: Use the TX and RX clock verniers (move in tandem) to find
	    //          the earliest point that ALL 1s are seen in the MPAT FPGA fail
	    //          counter.  This finds the leading rising edge of the data
 	    //
 	    //    Special for ports 5 & 6:  Need to move ATX for pin 10 along with TX for pin 8/9
 	    //
 	    //
	    // Value = Vern_E1
	    // ==========================================
	    signed int txrx_Vern0 = (rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_E1_Dat) +
			       rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_L1_Dat)) / 2;

	    signed int atxrx_Vern0 = 0;

	    if (ctlSpecial)
	    {
		atxrx_Vern0 = (rxBitCellData[freqName].getData(m_slot, specChan, Vern_TXRX_E1_Dat) +
			       rxBitCellData[freqName].getData(m_slot, specChan, Vern_TXRX_L1_Dat)) / 2;
		reg.setResource(specRsrc);  //Set resource to special pin in current port
		reg.write(TX_PORT2PORT_DESKEW, atxrx_Vern0);  //Set port-to-port deskew register to ATXRX_Vern0
		reg.write(RX_CLK_DIV_OS, 0);
		reg.setResource(curRsrc);  //Set resource to first pin in current port
	    }

	    if (debugPrint() & BITCELL_DEBUG_RX_VERN0)
	    {
		printf("measRxEdges - TXRX_Vern0_E1 = 0x%X\n", rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_E1_Dat));
		printf("measRxEdges - TXRX_Vern0_L1 = 0x%X\n", rxBitCellData[freqName].getData(m_slot, m_chan, Vern_TXRX_L1_Dat));
		printf("measRxEdges - TXRX_Vern0 = 0x%X\n", txrx_Vern0);
		if (ctlSpecial)
		    printf("measRxEdges - ATXRX_Vern0 = 0x%X\n", atxrx_Vern0);
	    }
	    signed int searchRslt = 0;
	    signed int testID = baseTID;
	    signed int txRxPairStart = 0;
	    signed int atxRxPairStart = 0;
	    signed int saveTxBitShift = 0;  //Save channel 60/72 TX bit shift
	    bool port56TxBitShift = false;

	    reg.setResource(curRsrc);  //Set resource to first pin in current port
	    reg.write(TX_PORT2PORT_DESKEW, txrx_Vern0);  //Set port-to-port deskew register to TXRX_Vern0
	    reg.write(TX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
	    reg.write(RX_CLK_DIV_OS, 0);

	    if (ctlSpecial)
	    {
		//Init ATX clock offset - for ports 5 & 6 only
		reg.setResource(specRsrc);  //Set resource to special pin in current port
		reg.write(TX_T0_OFFSET_PE, 0);
		reg.setResource(curRsrc);  //Set resource to first pin in current port
	    }

	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(10000); }  //10mS

	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		//Check fail count at initial delay settings
		signed int zeroCnt, oneCnt;
		signed int failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);

		if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
		    printf("Slot %d, channel %d found an initial fail count of %d\n", m_slot, m_chan, failCnt);

		if (ctlSpecial)
		{
		    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
		    {
			reg.setResource(curRsrc);  //Set resource to first pin in current port
			signed int saveCtl = reg.read(PE_CAL_CTL) & 0x700;
			printf("PE_CAL_CTL = 0x%X\n", saveCtl);

			reg.setResource(prevRsrc);
			printf("Channel %d pin TX_BIT_SHIFT = %d\n", prevRsrc.getInstrRelativeId(), reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL);
			reg.write(PE_CAL_CTL, 0x1100);
			signed int tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
			printf("Channel %d init failCnt = %d\n", prevRsrc.getInstrRelativeId(), tmpFailCnt);

			reg.setResource(curRsrc);  //Set resource to first pin in current port
			printf("Channel %d pin TX_BIT_SHIFT = %d\n",  curRsrc.getInstrRelativeId(), reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL);
			reg.write(PE_CAL_CTL, 0x1200);
			tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
			printf("Channel %d init failCnt = %d\n", curRsrc.getInstrRelativeId(), tmpFailCnt);

			reg.setResource(specRsrc);  //Set resource to special pin in current port
			printf("Channel %d pin TX_BIT_SHIFT = %d\n", specRsrc.getInstrRelativeId(), reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL);
			reg.write(PE_CAL_CTL, 0x1400);
			tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
			printf("Channel %d init failCnt = %d\n", specRsrc.getInstrRelativeId(), tmpFailCnt);

			reg.setResource(curRsrc);  //Set resource to first pin in current port
			reg.write(PE_CAL_CTL, 0x1000 | saveCtl);

			if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
			    DCV::GenericDlog::DLog(12345,
						   m_slot, m_chan,
						   0, 0, 0, 0,
						   DCV::DLOG_SCALE_NONE,
						   DCV::DLOG_UNIT_INT,   //HEX16,
						   "temp BP in RX BitCell", 0);

		    }
		}

if ((ctlSpecial) && ((debugPrint() & BITCELL_DEBUG_SHOW_RX_SHMOO)))
{
    int tmp_txRxPairStart = 0;
    int tmp_atxRxPairStart = 0;
    do
    {

	//Update per-port T0 offsets
	reg.write(RX_CLK_DIV_OS, tmp_txRxPairStart);  //This is shared between pins 8 - 10 on ports 5 & 6
	reg.write(TX_T0_OFFSET_PE, (tmp_txRxPairStart * 4));

	if (ctlSpecial)
	{
	    reg.setResource(specRsrc);  //Set resource to special pin in current port
	    reg.write(TX_T0_OFFSET_PE, (tmp_atxRxPairStart * 4));
	    reg.setResource(curRsrc);  //Set resource to first pin in current port
	}

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(10000); }  //10mS

	failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);

	if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
	{
	    printf("Slot %d, channel %d found fail count of %d at RX_CLK_DIV_OS of %d, TX_T0_OFFSET_PE of %d ",
		   m_slot, m_chan, failCnt, tmp_txRxPairStart, tmp_txRxPairStart * 4);
	    if (ctlSpecial)
		printf("(ATX TX_T0_OFFSET_PE of %d)", tmp_atxRxPairStart * 4);
	    printf("\n");
	}

	reg.setResource(curRsrc);  //Set resource to first pin in current port
	signed int saveCtl = reg.read(PE_CAL_CTL) & 0x700;

	reg.setResource(prevRsrc);
	reg.write(PE_CAL_CTL, 0x1100);
	signed int tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
	printf("Channel %d failCnt = %d\n", prevRsrc.getInstrRelativeId(), tmpFailCnt);

	reg.setResource(curRsrc);  //Set resource to first pin in current port
	reg.write(PE_CAL_CTL, 0x1200);
	tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
	printf("Channel %d failCnt = %d\n", curRsrc.getInstrRelativeId(), tmpFailCnt);

	reg.setResource(specRsrc);  //Set resource to special pin in current port
	reg.write(PE_CAL_CTL, 0x1400);
	tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
	printf("Channel %d failCnt = %d\n", specRsrc.getInstrRelativeId(), tmpFailCnt);

	reg.setResource(curRsrc);  //Set resource to first pin in current port
	reg.write(PE_CAL_CTL, 0x1000 | saveCtl);

	tmp_txRxPairStart++;
	tmp_atxRxPairStart++;

    } while (tmp_txRxPairStart < 0x1FF);

    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_SHMOO)
	DCV::GenericDlog::DLog(12345,
			       m_slot, m_chan,
			       0, 0, 0, 0,
			       DCV::DLOG_SCALE_NONE,
			       DCV::DLOG_UNIT_INT,   //HEX16,
			       "temp BP after RX shmoo", 0);
}
		//if fail count is not 0 then increase the delay until a fail count of 0 is found.
		if (failCnt != 0)
		{
		    do
		    {
			txRxPairStart += 1;

			//Update per-port T0 offsets
			reg.write(RX_CLK_DIV_OS, txRxPairStart);  //This is shared between pins 8 - 10 on ports 5 & 6
			reg.write(TX_T0_OFFSET_PE, (txRxPairStart * 4));

			if (ctlSpecial)
			{
			    atxRxPairStart += 1;
			    reg.setResource(specRsrc);  //Set resource to special pin in current port
			    reg.write(TX_T0_OFFSET_PE, (atxRxPairStart * 4));
			    reg.setResource(curRsrc);  //Set resource to first pin in current port
			}

			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(10000); }  //10mS

			failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);

			if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
			{
			    printf("Slot %d, channel %d found fail count of %d at RX_CLK_DIV_OS of %d, TX_T0_OFFSET_PE of %d ", m_slot, m_chan, failCnt, txRxPairStart, txRxPairStart * 4);
			    if (ctlSpecial)
				printf("(ATX TX_T0_OFFSET_PE of %d)", atxRxPairStart * 4);
			    printf("\n");
			}

		    } while ((txRxPairStart < 0x20) && (failCnt != 0));

 		    if (failCnt != 0)
		    {
			//if we're still getting more than 1/2 fails at 32 we're close to a
			//transition so just start at 0
//			if (failCnt > (failMax / 2))
//			{
//			    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
//				printf("Slot %d, channel %d - resetting RX_CLK_DIV_OS and TX_T0_OFFSET_PE to 0 for search start\n", m_slot, m_chan);
//			    txRxPairStart = 0;
//			    atxRxPairStart = 0;
//			}
//			else
			{
			    //if fail count is not 0 then decrement the TX bit shift by 1, reset the
			    //port delays to 0, and try again
			    if (failCnt != 0)
			    {
				txRxPairStart = 0;
				atxRxPairStart = 0;

				//Zero out per-port T0 offsets
				reg.write(RX_CLK_DIV_OS, txRxPairStart);
				reg.write(TX_T0_OFFSET_PE, (txRxPairStart * 4));
				if (ctlSpecial)
				{
				    reg.setResource(specRsrc);  //Set resource to special pin in current port
				    reg.write(TX_T0_OFFSET_PE, (atxRxPairStart * 4));
				    reg.setResource(curRsrc);  //Set resource to first pin in current port
				}

				int tmpTxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
				saveTxBitShift = tmpTxBitShift;
				tmpTxBitShift--;
				reg.write(PE_TX_BIT_SHIFT, tmpTxBitShift);
				if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
				    printf("Slot %d, channel %d found an initial non-zero fail count of %d - changing TX bit shift to %d\n", m_slot, m_chan, failCnt, tmpTxBitShift);

				if (ctlSpecial)
				{
				    //For ports 5 and 6 we have to write to the base pin TX bit shift as the 'special'
				    //pin TX bit shift.  This is because the RX phaser tied to the upper three pins
				    //that span the three different TX bit shifts.
				    reg.setResource(prevRsrc);
				    int tmpTxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
				    tmpTxBitShift--;
				    reg.write(PE_TX_BIT_SHIFT, tmpTxBitShift);
				    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
					printf("Setting previous pin (%d) bit shift to %d\n", prevRsrc.getInstrRelativeId(), tmpTxBitShift);

				    reg.setResource(specRsrc);  //Set resource to special pin in current port
				    tmpTxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
				    tmpTxBitShift--;
				    reg.write(PE_TX_BIT_SHIFT, tmpTxBitShift);
				    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
					printf("Setting special pin (%d) bit shift to %d\n", specRsrc.getInstrRelativeId(), tmpTxBitShift);

				    reg.setResource(curRsrc);  //Set resource to first pin in current port
				}

				failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
				if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
				    printf("Slot %d, channel %d fail count after TX bit shift change = %d\n", m_slot, m_chan, failCnt);


				if ((portNum > 4) && ((m_chan == 60) || (m_chan == 72)))
				    port56TxBitShift = true;
			    }

			    //if failCnt is still not 0, bump up the search delays
			    if (failCnt != 0)
			    {
				do
				{
				    failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);

				    if (failCnt != 0)
				    {
					txRxPairStart += 1;
					reg.write(RX_CLK_DIV_OS, txRxPairStart);

					reg.write(TX_T0_OFFSET_PE, (txRxPairStart * 4));  //Zero out per-port T0 offset

					if (ctlSpecial)
					{
					    atxRxPairStart += 1;
					    reg.setResource(specRsrc);  //Set resource to special pin in current port
					    reg.write(TX_T0_OFFSET_PE, (atxRxPairStart * 4));
					    reg.setResource(curRsrc);  //Set resource to first pin in current port
					}

					if (!simMode)
					{ Cosmos::MicroSecDelay::wait(10000); }  //10mS

					failCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);

					if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
					    printf("Slot %d, channel %d found fail count of %d at RX_CLK_DIV_OS of %d, TX_T0_OFFSET_PE of %d\n", m_slot, m_chan, failCnt, txRxPairStart, txRxPairStart * 4);

					if ((ctlSpecial) && ((debugPrint() & BITCELL_DEBUG_RX_VERN0)))
					{
					    reg.setResource(curRsrc);  //Set resource to first pin in current port
					    signed int saveCtl = reg.read(PE_CAL_CTL) & 0x700;

					    reg.setResource(prevRsrc);
					    reg.write(PE_CAL_CTL, 0x1100);
					    signed int tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
					    printf("Channel %d failCnt = %d\n", prevRsrc.getInstrRelativeId(), tmpFailCnt);

					    reg.setResource(curRsrc);  //Set resource to first pin in current port
					    reg.write(PE_CAL_CTL, 0x1200);
					    tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
					    printf("Channel %d failCnt = %d\n", curRsrc.getInstrRelativeId(), tmpFailCnt);

					    reg.setResource(specRsrc);  //Set resource to special pin in current port
					    reg.write(PE_CAL_CTL, 0x1400);
					    tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
					    printf("Channel %d failCnt = %d\n", specRsrc.getInstrRelativeId(), tmpFailCnt);

					    reg.setResource(curRsrc);  //Set resource to first pin in current port
					    reg.write(PE_CAL_CTL, 0x1000 | saveCtl);

					    if (debugPrint() & BITCELL_DEBUG_SHOW_RX_CHAR)
						DCV::GenericDlog::DLog(12345,
								       m_slot, m_chan,
								       0, 0, 0, 0,
								       DCV::DLOG_SCALE_NONE,
								       DCV::DLOG_UNIT_INT,   //HEX16,
								       "temp BP after RO INV data gather", 0);
					}
				    }
				} while ((txRxPairStart < 0x20) && (failCnt != 0));
			    }

			    //if we're still getting over 1/2 fails at 32, put TX bit shift back to orig value
			    if (failCnt > (failMax / 2))
			    {
 				keepDefaultRxBitShift = true;
				int tmpTxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
				tmpTxBitShift++;
				reg.write(PE_TX_BIT_SHIFT, tmpTxBitShift);
				if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
				    printf("Slot %d, channel %d restting TX bit shift to %d\n", m_slot, m_chan, tmpTxBitShift);

				if (ctlSpecial)
				{
				    //For ports 5 and 6 we have to write to the base pin TX bit shift as the 'special'
				    //pin TX bit shift.  This is because the RX phaser tied to the upper three pins
				    //that span the three different TX bit shifts.
				    reg.setResource(prevRsrc);
				    int tmpTxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
				    tmpTxBitShift++;
				    reg.write(PE_TX_BIT_SHIFT, tmpTxBitShift);
				    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
					printf("Setting previous pin (%d) bit shift to %d\n", prevRsrc.getInstrRelativeId(), tmpTxBitShift);

				    reg.setResource(specRsrc);  //Set resource to special pin in current port
				    tmpTxBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
				    tmpTxBitShift++;
				    reg.write(PE_TX_BIT_SHIFT, tmpTxBitShift);
				    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
					printf("Setting special pin (%d) bit shift to %d\n", specRsrc.getInstrRelativeId(), tmpTxBitShift);

				    reg.setResource(curRsrc);  //Set resource to first pin in current port
				}
			    }
			}  //if we're not seening less than 1/2 fails
		    }  //if fail count after pushing vernier out is still != 0
		    else
		    {
			if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
			    printf("flagging default RX bit shift\n");
			keepDefaultRxBitShift = true;
		    }
		}  //if initial fail count != 0
 		else
 	 	{
		    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
			printf("flagging default RX bit shift\n");
		    keepDefaultRxBitShift = true;
		}

		if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
		{
		    printf("txRxPairStart = %d\n", txRxPairStart);
		    if (ctlSpecial)
			printf("atxRxPairStart = %d\n", atxRxPairStart);
		}

		LTXC::PortRsrcIter tmpPortItr(*chItr);
		searchRslt = bitCellSearch(tmpPortItr,   //HW access
					   search_ClkDlyTxRxPair,     //Searching with RX_CLK_DIV_OS and TX_T0_OFFSET_PE
					   txRxPairStart,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_All_1s,  //Signature
					   failMax,        //Max possible fails
					   false,         //Look for 50%?
					   specRsrc);      //special rsrc
	    }

	    if (searchRslt < 0)
		printError(searchRslt, "Vern_E1", testID + RX_Vern_E1_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		rxBitCellData[freqName].setData(m_slot, m_chan, Vern_E1_Dat, searchRslt);
		snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vern_E1 search result -- Frequency = %s (%fnS period)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + RX_Vern_E1_TID,
				       m_slot, m_chan,
				       rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat),
				       VERN_E_EXP_VAL, VERN_E_MIN_VAL, VERN_E_MAX_VAL,
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }

	    // ==========================================
	    // Step 4:
	    //    Setup:
	    //      1) 0101 clock pattern for the data.
	    //
	    //    Meas: Use the TX and RX clock verniers (move in tandem) to find
	    //          the latest point that ALL 1s are seen in the MPAT FPGA fail
	    //          counter.  This finds the leading rising edge of the data
	    //
	    // Value = Vern_L1
	    // ==========================================

	    reg.setResource(curRsrc);  //Set resource for current port

	    signed int rxClkDlyVal = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat);
	    signed int txClkDlyVal = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;

	    rxClkDlyVal += 0x10;
	    txClkDlyVal += 0x40;
	    reg.write(RX_CLK_DIV_OS, rxClkDlyVal);
	    reg.write(TX_T0_OFFSET_PE, txClkDlyVal);

	    if (ctlSpecial)
	    {
		reg.setResource(specRsrc);  //Set resource to special pin in current port
		signed int atxClkDlyVal = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;
		atxClkDlyVal += 0x40;
		reg.write(TX_T0_OFFSET_PE, atxClkDlyVal);
		reg.setResource(curRsrc);  //Set resource to first pin in current port
	    }

	    simBase += 100;
	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		LTXC::PortRsrcIter tmpPortItr(*chItr);
		searchRslt = bitCellSearch(tmpPortItr,   //HW access
					   search_ClkDlyTxRxPair,     //Searching with RX_CLK_DIV_OS and TX_T0_OFFSET_PE
					   rxClkDlyVal,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_NOT_All_1s,  //Signature
					   failMax,        //Max possible fails
					   false,          //Look for 50%?
					   specRsrc);      //special rsrc
	    }

	    if (searchRslt < 0)
		printError(searchRslt, "Vern_L1", testID + RX_Vern_L1_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		rxBitCellData[freqName].setData(m_slot, m_chan, Vern_L1_Dat, searchRslt);
		snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vern_L1 search result -- Frequency = %s (%fnS period)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + RX_Vern_L1_TID,
				       m_slot, m_chan,
				       rxBitCellData[freqName].getData(m_slot, m_chan, Vern_L1_Dat),
				       VERN_L_EXP_VAL, VERN_L_MIN_VAL, VERN_L_MAX_VAL,
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }


	    // ==========================================
	    // Step 5:
	    //    Setup:
	    //      1) 1010 clock pattern for the data.
	    //      2) RX data phaser = 0
	    //      3) TX_CLK_DIV_OS = TXRX_V0
	    //
	    //    Meas: Use the TX and RX clock verniers (move in tandem) to find
	    //          the earliest point that ALL 1s are seen in the MPAT FPGA fail
	    //          counter.  This finds the leading rising edge of the data
 	    //
 	    //    Special for ports 5 & 6:  Need to move ATX for pin 10 along with TX for pin 8/9
 	    //
 	    //
	    // Value = Vern_E2
	    // ==========================================

	    reg.setResource(curRsrc);  //Set resource to first pin in current port
	    //invert pattern
	    if (!simMode)
	    {
		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
	    }

	    reg.setResource(curRsrc);  //Set resource to first pin in current port
	    reg.write(TX_PORT2PORT_DESKEW, txrx_Vern0);  //Set port-to-port deskew register to TXRX_Vern0
	    reg.write(RX_CLK_DIV_OS, txRxPairStart);
	    reg.write(TX_T0_OFFSET_PE, txRxPairStart * 4);  //Zero out per-port T0 offset

	    if (ctlSpecial)
	    {
		atxrx_Vern0 = (rxBitCellData[freqName].getData(m_slot, specChan, Vern_TXRX_E1_Dat) +
			       rxBitCellData[freqName].getData(m_slot, specChan, Vern_TXRX_L1_Dat)) / 2;
		reg.setResource(specRsrc);  //Set resource to special pin in current port
		reg.write(TX_PORT2PORT_DESKEW, atxrx_Vern0);  //Set port-to-port deskew register to TXRX_Vern0
		reg.write(TX_T0_OFFSET_PE, atxRxPairStart);
		reg.setResource(curRsrc);  //Set resource to first pin in current port
	    }


	    if (!simMode)
	    {
		startPat(hwc, "mySeq1010");  //Start 1010 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    reg.setResource(curRsrc);  //Set resource to first pin in current port

	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		LTXC::PortRsrcIter tmpPortItr(*chItr);
		searchRslt = bitCellSearch(tmpPortItr,   //HW access
					   search_ClkDlyTxRxPair,     //Searching with RX_CLK_DIV_OS and TX_T0_OFFSET_PE
					   txRxPairStart,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_All_0s,  //Signature
					   failMax,        //Max possible fails
					   false,         //Look for 50%?
					   specRsrc);      //special rsrc
	    }

	    if (searchRslt < 0)
		printError(searchRslt, "Vern_E2", testID + RX_Vern_E2_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		rxBitCellData[freqName].setData(m_slot, m_chan, Vern_E2_Dat, searchRslt);
		snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vern_E2 search result -- Frequency = %s (%fnS period)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + RX_Vern_E2_TID,
				       m_slot, m_chan,
				       rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat),
				       VERN_E_EXP_VAL, VERN_E_MIN_VAL, VERN_E_MAX_VAL,
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }

	    // ==========================================
	    // Step 6:
	    //    Setup:
	    //      1) 1010 clock pattern for the data.
	    //      2) RX data phaser = 0
	    //      3) TX_CLK_DIV_OS = TXRX_V0
	    //
	    //    Meas: Use the TX and RX clock verniers (move in tandem) to find
	    //          the earliest point that ALL 1s are seen in the MPAT FPGA fail
	    //          counter.  This finds the leading rising edge of the data
 	    //
 	    //    Special for ports 5 & 6:  Need to move ATX for pin 10 along with TX for pin 8/9
 	    //
 	    //
	    // Value = Vern_L2
	    // ==========================================

	    reg.setResource(curRsrc);  //Set resource for current port

	    rxClkDlyVal = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat);
	    txClkDlyVal = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;
	    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
	    {
		printf("initial slot %d, chan %d RX_CLK_DIV_OS = %d\n", m_slot, m_chan, rxClkDlyVal);
		printf("initial slot %d, chan %d TX_T0_OFFSET_PE = %d\n", m_slot, m_chan, txClkDlyVal);
	    }
	    rxClkDlyVal += 0x10;
	    txClkDlyVal += 0x40;
	    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
	    {
		printf("modified slot %d, chan %d RX_CLK_DIV_OS = %d\n", m_slot, m_chan, rxClkDlyVal);
		printf("modified slot %d, chan %d TX_T0_OFFSET_PE = %d\n", m_slot, m_chan, txClkDlyVal);
	    }
	    reg.write(RX_CLK_DIV_OS, rxClkDlyVal);
	    reg.write(TX_T0_OFFSET_PE, txClkDlyVal);

	    if (ctlSpecial)
	    {
		reg.setResource(specRsrc);  //Set resource to special pin in current port
		signed int atxClkDlyVal = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;
		atxClkDlyVal += 0x40;
		reg.write(TX_T0_OFFSET_PE, atxClkDlyVal);
		reg.setResource(curRsrc);  //Set resource to first pin in current port
	    }

	    simBase += 100;
	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		LTXC::PortRsrcIter tmpPortItr(*chItr);
		searchRslt = bitCellSearch(tmpPortItr,   //HW access
					   search_ClkDlyTxRxPair,     //Searching with RX_CLK_DIV_OS and TX_T0_OFFSET_PE
					   rxClkDlyVal,    //Starting value for clock delay vernier
					   0,              //Starting value for data phaser
					   search_NOT_All_0s,  //Signature
					   failMax,        //Max possible fails
					   false,          //Look for 50%?
					   specRsrc);      //special rsrc
	    }

	    if (searchRslt < 0)
	    {
		printError(searchRslt, "Vern_L2", testID + RX_Vern_L2_TID, freqName.c_str());
		if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
		{
		    for (int tmpCnt = 0; tmpCnt < 100; tmpCnt++)
		    {
			LTXC::PortRsrcIter tmpPortItr(*chItr);
			int tmpSrchRslt = bitCellSearch(tmpPortItr,   //HW access
							search_ClkDlyTxRxPair,     //Searching with RX_CLK_DIV_OS and TX_T0_OFFSET_PE
							rxClkDlyVal,    //Starting value for clock delay vernier
							0,              //Starting value for data phaser
							search_NOT_All_0s,  //Signature
							failMax,        //Max possible fails
							false,          //Look for 50%?
							specRsrc);      //special rsrc
			snprintf(dlogMsg, sizeof(dlogMsg), "[[[Retry %d]]] -- RX Bit Cell Vern_L2 search result -- Frequency = %s (%fnS period)",
				 tmpCnt, freqName.c_str(), curPer * 1e9);
			DCV::GenericDlog::DLog(testID + RX_Vern_L2_TID + 1000,
					       m_slot, m_chan,
					       tmpSrchRslt,
					       VERN_L_EXP_VAL, VERN_L_MIN_VAL, VERN_L_MAX_VAL,
					       DCV::DLOG_SCALE_NONE,
					       DCV::DLOG_UNIT_INT,   //HEX16,
					       dlogMsg, 0);
		    }
		}
	    }
	    else //if (debugPrint())
	    {
		rxBitCellData[freqName].setData(m_slot, m_chan, Vern_L2_Dat, searchRslt);
		snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vern_L2 search result -- Frequency = %s (%fnS period)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + RX_Vern_L2_TID,
				       m_slot, m_chan,
				       rxBitCellData[freqName].getData(m_slot, m_chan, Vern_L2_Dat),
				       VERN_L_EXP_VAL, VERN_L_MIN_VAL, VERN_L_MAX_VAL,
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }


	    //============================================

	    simBase += 100;
	    signed int vern_E1_Val = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat);
	    signed int vern_E2_Val = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat);
	    signed int vern_L1_Val = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_L1_Dat);
	    signed int vern_L2_Val = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_L2_Dat);
	    signed int earlyMax = (vern_E1_Val > vern_E2_Val) ? vern_E1_Val : vern_E2_Val;
	    signed int lateMin = (vern_L1_Val < vern_L2_Val) ? vern_L1_Val : vern_L2_Val;
	    signed int vernier0 = (!simMode) ? (earlyMax + lateMin) / 2 : 512 + (fpgaPortNum * 12);

	    snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vernier0   -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);


	    DCV::GenericDlog::DLog(testID + RX_Vern0_TID,
				   m_slot, m_chan,
				   vernier0,
				   VERNIER_0_EXP, VERNIER_0_MIN, VERNIER_0_MAX,
				   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				   dlogMsg, 0);

	    //
	    //Calculate Vernier0 pieces and datalog
	    //
	    MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	    double rxckLSB = calData.timing.clockVernier.rx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB);
            double dblVern0 = vernier0 * rxckLSB;
	    double dblUiSpan = dblVern0 / curPer;
	    double wholeUI, subUI = modf(dblUiSpan, &wholeUI);

	    reg.setResource(curRsrc);  //Set resource for current port
	    int rxBitShiftVal = reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL;

	    //__FIX_ME  Need to calculate bit shift like TX - leave default for now
	    double newRxBitShift = (keepDefaultRxBitShift) ? rxBitShiftVal : rxBitShiftVal - wholeUI;

	    if (debugPrint() & BITCELL_DEBUG_CALCS)
	    {
		printf("rxckLSB for port %d (FPGA port %d) = %fpS\n", portNum, fpgaPortNum, rxckLSB * 1e12);
		printf("vern_E1_Val = %d\n", vern_E1_Val);
		printf("vern_E2_Val = %d\n", vern_E2_Val);
		printf("vern_L1_Val = %d\n", vern_L1_Val);
		printf("vern_L2_Val = %d\n", vern_L2_Val);
		printf("earlyMax    = %d\n", earlyMax);
		printf("lateMin     = %d\n", lateMin);
		printf("vernier0    = %d\n", vernier0);
		printf("dblVern0  = %fnS\n", dblVern0 * 1e9);  //convert to nS
		printf("dblUiSpan = %f\n", dblUiSpan);
		printf("wholeUI = %f\n", wholeUI);
		printf("subUI     = %f\n", subUI);
		printf("rxBitShiftVal = %d\n", rxBitShiftVal);
		printf("newRxBitShiftVal = %f\n", newRxBitShift);
	    }

	    if (simMode)
		wholeUI = fpgaPortNum;

	    calData.timing.bitCellVern0.rx.accessElement()[freqNum][fpgaPortNum].setD(newRxBitShift, MP1::BITCELL_VERN0_UI);

	    snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);

	    const signed int VERN0_WHOLE_EXP     = 1;
	    const signed int VERN0_WHOLE_MIN     = 0;
	    const signed int VERN0_WHOLE_MAX     = 15;

	    DCV::GenericDlog::DLog(testID + RX_Vern0_WHOLE_TID,
				   m_slot, m_chan,
				   calData.timing.bitCellVern0.rx.accessElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI),
				   VERN0_WHOLE_EXP, VERN0_WHOLE_MIN, VERN0_WHOLE_MAX,
				   DCV::DLOG_SCALE_NONE, _dlogUnitType,
				   dlogMsg, 0);


//#endif
	    //
	    //Now iterate over all pins in the current port to and re-measure
	    //using TXCK on an inidividual pin
	    //
	    signed int singlePin_E1 = 0;
	    signed int singlePin_E2 = 0;
	    signed int singlePinTx_E1 = 0;
	    signed int singlePinTx_E2 = 0;

	    reg.setResource(curRsrc);  //Set resource for current port
	    //	int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int tempPort = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int phaserPortNum = tempPort * 2;

	    calPins = 0;
	    failMax = FAIL_MAX_PER_PORT;

	    if (tempPort < 5)
	    {
		if (modChan == 0)
		{
		    calPins = 0x1;  //choose first pin in set
		}
		else
		{
		    calPins = 0x400;  //choose pin 10 in set
		    phaserPortNum++;
		}
	    }
	    else
	    {
		switch (m_chan)
		{
		case 60:
		case 72:
		    {
			calPins = 0x1;  //choose first pin in set
		    }
		    break;
		case 69:
		case 81:
		    {
			calPins = 0x200;  //choose pin 69/81
			phaserPortNum++;
		    }
		    break;
		}
	    }

	    reg.setResource(curRsrc);  //Set resource to first pin in current port
	    setMpatFailCntPins(reg, calPins);  //Select pins to count transitions on

#if 0
	    int pin10 = (LTXC::MAX_CHANNELS_PER_PORT_MP1 + (tempPort  * LTXC::MAX_CHANNELS_PER_PORT_MP1)) - 2;
	    //This was an attempted shortcut.  The problem is that the searches
	    //Vern_E1_Dat and Vern_E2_Dat only search to !All_1s, not the 50% 0/1 point.
	    //This causes the phaser search to sometimes fail
	    if (m_chan == pin10)
	    {
		if (simMode)
		{ singlePin_E1 = simBase + phaserPortNum; }
		else
		{
		    singlePin_E1 = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat);
		    singlePinTx_E1 = singlePin_E1 * 4;
		    singlePin_E2 = rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat);
		    singlePinTx_E2 = singlePin_E2 * 4;
		    if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
		    {
			printf("Channel %d singlePin_E1 = %d\n", m_chan, singlePin_E1);
			printf("Channel %d singlePin_E2 = %d\n", m_chan, singlePin_E2);
		    }
		}
	    }
	    else
#endif
	    {
		// ==========================================
		// Step 7:
		//    Use the TX and RX clock verniers (move in tandem) to find
		//    the Lo -> Hi transtion zone looking at a single pin.
		//
		//    Setup:
		//      1) 0101 clock pattern for the data.
		//      2) Select first pin on FPGA port for reading fails.
		//      3) Set pin to A/5 counter mode
		//
		//    Meas: Find transition point of 50% 0/1
		//
		// Value = singlePin_E1
		// ==========================================
		//
		if (debugPrint() & BITCELL_DEBUG_RX_PMOD)
		{
		    printf("\n<<<<<DEBUG>>>>>\n");
		    printf("m_chan   = %d\n", m_chan);
		    printf("calPins  = 0x%X\n", calPins);
		    printf("failMax  = 0x%X\n", failMax);
		    printf("phaserPortNum = %d\n", phaserPortNum);
		    printf("<<<<<DEBUG>>>>>\n\n");
		}

		if (!simMode)
		{
		    stopPat(hwc);
		    { Cosmos::MicroSecDelay::wait(100); }  //100uS
		}

		reg.setResource(curRsrc);  //Set resource to first pin in current port

		signed int stVal = min(rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E1_Dat), rxBitCellData[freqName].getData(m_slot, m_chan, Vern_E2_Dat));
		if (debugPrint() & BITCELL_DEBUG_RX_PMOD)
		    printf("Initial Vern (MIN E1, E2) = %d\n", stVal);
		if ((stVal - 0xA0) >= 0)
		    txRxPairStart = stVal - 0xA0;
		else
		    txRxPairStart = 0;

		if (debugPrint() & BITCELL_DEBUG_RX_PMOD)
		    printf("Single pin E1 txRxPairStart = %d\n", txRxPairStart);

		//Start search with TX_PORT2PORT_DESKEW set to TXRX Vern0
		reg.write(TX_PORT2PORT_DESKEW, txrx_Vern0);
		reg.write(TX_T0_OFFSET_PE, txRxPairStart * 4);
		reg.write(RX_T0_OFFSET_PE, 0);   //is this needed??
		reg.write(RX_CLK_DIV_OS, txRxPairStart);


		if (!simMode)
		{
		    startPat(hwc, "mySeq0101");  //Start 0101 pattern
		    { Cosmos::MicroSecDelay::wait(10000); }  //10mS
		}

		reg.setResource(curRsrc);  //Set resource to first pin in current port

		simBase += 100;
		if (simMode)
		{ singlePin_E1 = simBase + phaserPortNum; }
		else
		{
		    LTXC::PortRsrcIter tmpPortItr(*chItr);
		    singlePin_E1 = bitCellSearch(tmpPortItr,   //HW access
						 search_ClkDlyTxRxPair,      //Searching with RX_CLK_DIV_OS and TX_T0_OFFSET_PE
						 txRxPairStart,     //Starting value for clock delay vernier
						 0,  //Starting value for data phaser
						 search_All_1s,  //Signature
						 failMax,        //Max possible fails
						 true,          //look for 50% fails
						 specRsrc);      //special rsrc

		    singlePinTx_E1 = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;
		}

		signed int SINGLE_PIN_LIMH = (simMode) ? SIM_MAX_LIM : 512;
		//	    rxBitCellData[freqName].setData(m_slot, m_chan, Vern_Meas_Dat, singlePin_E1);

		if (singlePin_E1 < 0)
		    printError(singlePin_E1, "singlePin_E1", testID + RX_P1_FirstPin_TID, freqName.c_str());
		else
		{
		    snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell singlePin_E1 search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		    DCV::GenericDlog::DLog(testID + RX_P1_FirstPin_TID,
					   m_slot, m_chan,
					   singlePin_E1, //rxBitCellData[freqName].getData(m_slot, m_chan, Vern_Meas_Dat),
					   256, 0, SINGLE_PIN_LIMH,
					   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
					   dlogMsg, 0);
		}

		// ==========================================
		// Step 8:
		//    Use the TX and RX clock verniers (move in tandem) to find
		//    the Hi -> Lo transtion zone looking at a single pin.
		//
		//    Setup:
		//      1) 1010 clock pattern for the data.
		//      2) Select first pin on FPGA port for reading fails.
		//      3) Set pin to A/5 counter mode
		//
		//    Meas: Find transition point of 50% 0s/1s
		//
		// Value = singlePin_E2
		// ==========================================
		//
		if (!simMode)
		{
		    stopPat(hwc);
		    { Cosmos::MicroSecDelay::wait(100); }  //100uS
		}

		reg.setResource(curRsrc);  //Set resource to first pin in current port

		//Start search with TX_PORT2PORT_DESKEW set to TXRX Vern0
		reg.write(TX_PORT2PORT_DESKEW, txrx_Vern0);

		//back up from E1 edge for search start
		if (singlePin_E1 > 0x30)
		    txRxPairStart = singlePin_E1 - 0x30;
//		else if (singlePin_E1 > 0x2A)
//		    txRxPairStart = singlePin_E1 - 0x20;
		else
		    txRxPairStart = 0;

		reg.write(TX_T0_OFFSET_PE, txRxPairStart * 4);
		if (debugPrint() & BITCELL_DEBUG_RX_PMOD)
		    printf("Single pin L1 txRxPairStart = %d\n", txRxPairStart);

		reg.write(RX_T0_OFFSET_PE, 0);  //is this needed?
		reg.write(RX_CLK_DIV_OS, txRxPairStart);

		if (!simMode)
		{
		    startPat(hwc, "mySeq1010");  //Start 1010 pattern
		    { Cosmos::MicroSecDelay::wait(10000); }  //10mS

		}

		reg.setResource(curRsrc);  //Set resource to first pin in current port

		simBase += 100;
		if (simMode)
		{ singlePin_E2  = simBase + phaserPortNum; }
		else
		{
		    if (m_chan == 69)
			_specialSearch = true;

		    LTXC::PortRsrcIter tmpPortItr(*chItr);
		    singlePin_E2 = bitCellSearch(tmpPortItr,   //HW access
						 search_ClkDlyTxRxPair,      //Searching with RX_CLK_DIV_OS and TX_T0_OFFSET_PE
						 txRxPairStart,    //Starting value for clock delay vernier
						 0,  //Starting value for data phaser
						 search_All_0s,  //Signature
						 failMax,        //Max possible fails
						 true,           //look for 50% fails
						 specRsrc);      //special rsrc

		    singlePinTx_E2 = reg.read(TX_T0_OFFSET_PE) & TX_T0_OFFSET_PE_VAL;
		}

		SINGLE_PIN_LIMH = (simMode) ? SIM_MAX_LIM : 768;
		//	    rxBitCellData[freqName].setData(m_slot, m_chan, Vern_Meas_Dat, singlePin_L1);

		if (singlePin_E2 < 0)
		    printError(singlePin_E2, "singlePin_E2", testID + RX_P2_FirstPin_TID, freqName.c_str());
		else //if (debugPrint())
		{
		    snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell singlePin_E2 search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
		    DCV::GenericDlog::DLog(testID + RX_P2_FirstPin_TID,
					   m_slot, m_chan,
					   singlePin_E2,  //rxBitCellData[freqName].getData(m_slot, m_chan, Vern_Meas_Dat),
					   256, 0, SINGLE_PIN_LIMH,
					   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
					   dlogMsg, 0);
		}
	    }

	    simBase += 100;

	    // ==========================================
	    // Phaser measurements
	    // ==========================================

	    // ==========================================
	    // Step 9:
	    //    Use the RX phaser to find the Hi -> Lo
	    //    transtion zone looking at a single pin.
	    //
	    //    Setup:
	    //      1) 0101 clock pattern for the data.
	    //      2) Select first pin on FPGA port for reading fails.
	    //      3) Set pin to A/5 counter mode
	    //      4) Set RX_CLK_DIV_OS to an average of where the first pin saw a transition.
	    //      5) Set TX_T0_OFFSET_PE to an average of where the first pin saw a transition.
	    //
	    //    Meas: Find transition point of 50% 0s/1s
	    //
	    // Value = RX_P1
	    // ==========================================
	    //

	    const signed int PHASER_MIN_VAL = bitCellCalPhaserModLowLim;
	    const signed int PHASER_MAX_VAL = simMode ? SIM_MAX_LIM : 67;    //__FIX_ME__ needs to be in XML
	    const signed int PHASER_EXP_VAL = (bitCellCalPhaserModLowLim + bitCellCalPhaserModHiLim) / 2;

	    if (!simMode)
	    {
		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
	    }

	    reg.setResource(curRsrc);  //Set resource to first pin in current port

	    //Set RXCK delay to value where single pin found first transition
	    reg.write(RX_CLK_DIV_OS, singlePin_E1);

	    //Set TXCK delay to where the single pin found the transition
	    reg.write(TX_T0_OFFSET_PE, singlePinTx_E1);

	    fpgaPortNum = portNum * 2;

	    calPins = 0;
	    if (portNum < 5)
	    {
		if (modChan == 0)
		{
		    calPins = 0x1;
		}
		else
		{
		    calPins = 0x400;
		    fpgaPortNum++;
		}
	    }
	    else
	    {
		switch (m_chan)
		{
		case 60:
		case 72:
		    {
			calPins = 0x1;  //choose first pin in set
		    }
		    break;
		case 69:
		case 81:
		    {
 			calPins = 0x200;  //choose pin 69/81
			fpgaPortNum++;
		    }
		    break;
		}
	    }

	    setMpatFailCntPins(reg, calPins);  //Select pins to count transitions on

	    if (!simMode)
	    {
		startPat(hwc, "mySeq0101");  //Start 0101 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    reg.setResource(curRsrc);  //Set resource to first pin in current port


	    //
	    signed int zeroCnt, oneCnt;
	    signed int tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
	    if (debugPrint() & BITCELL_DEBUG_RX_PMOD_BUMP)
	    {
		printf("with phaser at 0, RX_CLK_DIV_OS set to %d and TX_T0_OFFSET_PE set to %d, channel %d failCnt = %d\n",
		       singlePin_E1, singlePinTx_E1, m_chan, tmpFailCnt);
//		if (m_chan == 69)
//		    DCV::GenericDlog::DLog(testID + 23456,
//					   m_slot, m_chan,
//					   1, 1, 1, 1,
//					   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
//					   "init phaser retest", 0);
	    }
	    _specialSearch = false;

	    if (tmpFailCnt > 512)
	    {
		bool transFound = false;
		do
		{ 
		    if (tmpFailCnt > 512)
		    {
			singlePin_E1--;
			//Set RXCK delay to value where single pin found first transition
			reg.write(RX_CLK_DIV_OS, singlePin_E1);

			//Set TXCK delay to where the single pin found the transition
			singlePinTx_E1 -= 4;
			reg.write(TX_T0_OFFSET_PE, singlePinTx_E1);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(100); }  //was 1uS

			tmpFailCnt = getMpatFailCnts(reg, zeroCnt, oneCnt, 5, failMax);
			if (debugPrint() & BITCELL_DEBUG_RX_PMOD_BUMP)
			    printf("channel %d with phaser at 0, RX_CLK_DIV_OS at %d, and TX_T0_OFFSET_PE at %d, failCnt = %d\n",
				   m_chan, singlePin_E1,singlePinTx_E1, tmpFailCnt);
			if (m_chan == 69)
			    DCV::GenericDlog::DLog(testID + 23456,
						   m_slot, m_chan,
						   1, 1, 1, 1,
						   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
						   "phaser re-test loop", 0);
		    }
		    else
			transFound = true;

		} while ((!transFound) && (singlePin_E1 > 0));
	    }

	    simBase += 100;

	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		//Create portIter with current pin
		LTXC::PortRsrcIter tmpPortItr(*chItr);

		searchRslt = bitCellSearch(tmpPortItr,   //HW access
					   search_RxPhaser,      //What are we searching with
					   0,    //Starting value for clock delay vernier
					   0x10,              //Starting value for data phaser
					   search_All_1s,  //Signature
					   failMax,        //Max possible fails
					   true,           //look for 50%
					   specRsrc);      //special rsrc
	    }

	    int phFinalRZ(searchRslt);
            if (_phaserSpanIssue)
	    {
		double phaserLSB = curPer / 64;
		double totalPhSpan = (curPer + ((64 - searchRslt) * phaserLSB)) * 1e9;
		double phTweek = (4.6e-12 * _clkDivAdj);  //we backed off the clock by X tics of RX_CLK_DIV_OS (approx. 4.6pS per tic)
		double tweekPhLSB = phTweek / phaserLSB;
		int phTweekInt = round(tweekPhLSB);

		if (debugPrint() & BITCELL_DEBUG_PHASER)
		{
		    printf("Found phaser span issue on slot %d, channel %d!  _clkDivAdj = %d\n", m_slot, m_chan, _clkDivAdj);
		    printf("Phaser tweek = %fpS\n", phTweek * 1e12);
		    printf("Phaser LSB = %fpS\n", phaserLSB * 1e12);
		    printf("Tweak = %f phaser LSBs (rounded = %d)\n", tweekPhLSB, phTweekInt);
		    printf("Original phaser search value = %d\n", phFinalRZ);
		}

		phFinalRZ += phTweekInt;

		if (debugPrint() & BITCELL_DEBUG_PHASER)
		{
		    printf("Effective phaser setting = %d\n", phFinalRZ);
		    printf("Phaser LSB = %f, total phaser span = %fnS\n", phaserLSB * 1e12, totalPhSpan);
		}
	    }

	    rxBitCellData[freqName].setData(m_slot, m_chan, Phsr_P1_Dat, phFinalRZ);

	    snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Phaser P1 Search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
	    DCV::GenericDlog::DLog(testID + RX_P1_TID,
				   m_slot, m_chan,
				   rxBitCellData[freqName].getData(m_slot, m_chan, Phsr_P1_Dat),
				   PHASER_EXP_VAL, PHASER_MIN_VAL, PHASER_MAX_VAL,
				   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
				   dlogMsg, 0);


	    // ==========================================
	    // Step 10:
	    //    Use the RX phaser to find the Hi -> Lo
	    //    transtion zone looking at a single pin.
	    //
	    //    Setup:
	    //      1) 1010 clock pattern for the data.
	    //      2) Select first pin on FPGA port for reading fails.
	    //      3) Set pin to A/5 counter mode
	    //      4) Set RX_CLK_DIV_OS to an average of where the first pin saw a transition.
	    //      5) Set TX_T0_OFFSET_PE to an average of where the first pin saw a transition.
	    //
	    //    Meas: Find transition point of 50% 0s/1s
	    //
	    // Value = RX_P2
	    // ==========================================
	    //

	    if (!simMode)
	    {
		stopPat(hwc);
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS
	    }

	    reg.setResource(curRsrc);  //Set resource to first pin in current port

	    //Set RXCK delay to the value where the single pin found first transition
	    reg.write(RX_CLK_DIV_OS, singlePin_E2);

	    //Set TXCK delay to the value where the single search found the transition
	    reg.write(TX_T0_OFFSET_PE, singlePinTx_E2);
	    simBase += 100;

	    if (!simMode)
	    {
		startPat(hwc, "mySeq1010");  //Start 1010 pattern
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    reg.setResource(curRsrc);  //Set resource to first pin in current port

	    if (simMode)
	    { searchRslt = simBase + fpgaPortNum; }
	    else
	    {
		_phaserSpanIssue = false;  //reset flag

		//Create portIter with current pin
		LTXC::PortRsrcIter tmpPortItr(*chItr);

		searchRslt = bitCellSearch(tmpPortItr,   //HW access
					   search_RxPhaser,      //What are we searching with
					   0,    //Starting value for clock delay vernier
					   0x10,              //Starting value for data phaser
					   search_All_0s,  //Signature
					   failMax,        //Max possible fails
					   true,           //look for 50%
					   specRsrc);      //special rsrc
	    }


	    int phFinalRO(searchRslt);
            if (_phaserSpanIssue)
	    {
		double phaserLSB = curPer / 64;
		double totalPhSpan = (curPer + ((64 - searchRslt) * phaserLSB)) * 1e9;
		double phTweek = (4.6e-12 * _clkDivAdj);  //we backed off the clock by X tics of RX_CLK_DIV_OS (approx. 4.6pS per tic)
		double tweekPhLSB = phTweek / phaserLSB;
		int phTweekInt = round(tweekPhLSB);

		if (debugPrint() & BITCELL_DEBUG_PHASER)
		{
		    printf("Found phaser span issue on slot %d, channel %d!  _clkDivAdj = %d\n", m_slot, m_chan, _clkDivAdj);
		    printf("Phaser tweek = %fpS\n", phTweek * 1e12);
		    printf("Phaser LSB = %fpS\n", phaserLSB * 1e12);
		    printf("Tweak = %f phaser LSBs (rounded = %d)\n", tweekPhLSB, phTweekInt);
		    printf("Original phaser search value = %d\n", phFinalRO);
		}


		phFinalRO += phTweekInt;

		if (debugPrint() & BITCELL_DEBUG_PHASER)
		{
		    printf("Effective phaser setting = %d\n", phFinalRO);
		    printf("Phaser LSB = %f, total phaser span = %fnS\n", phaserLSB * 1e12, totalPhSpan);
		}
	    }

	    rxBitCellData[freqName].setData(m_slot, m_chan, Phsr_P2_Dat, phFinalRO);

	    snprintf(dlogMsg, sizeof(dlogMsg), "%s Bit Cell Phaser P2 Search -- Freq = %s (%fnS per)", vernName.c_str(), freqName.c_str(), curPer * 1e9);
	    DCV::GenericDlog::DLog(testID + RX_P2_TID,
				   m_slot, m_chan,
				   rxBitCellData[freqName].getData(m_slot, m_chan, Phsr_P2_Dat),
				   PHASER_EXP_VAL, PHASER_MIN_VAL, PHASER_MAX_VAL,
				   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
				   dlogMsg, 0);
#if 0
	    //==========
	    //Calculate phaser cal factors
	    //==========

	    signed int phaser_P1_Val = rxBitCellData[freqName].getData(m_slot, m_chan, Phsr_P1_Dat);
	    signed int phaser_P2_Val = rxBitCellData[freqName].getData(m_slot, m_chan, Phsr_P2_Dat);
	    signed int phaserSpan = (phaser_P1_Val + phaser_P2_Val) / 2;
	    signed int modPhaser = phaserSpan << 2;  //convert to PHASE_ADJ value

	    //Find out how far the subUi will span at max phaser setting
	    double dblSubUI = 64 * subUI;

	    //Convert dblSubUI to int and round
	    unsigned int intSubUI = (int) round(dblSubUI);

	    //Prevent rounding errors
	    if (intSubUI == 0)
		intSubUI = 1;
	    else if (intSubUI == 64)
		intSubUI = 63;

	    //Obtain 2s complement of subUI
	    int partUI = ((~intSubUI) + 1) & PE_RX_PHASE_VAL;

	    //SPR 161630 Tweak phaser values
	    if (freqNum > 0)
	    {
		if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
		    printf("Freqnum %d Orig RX partial UI = %d\n", freqNum, partUI);
		switch (freqNum)
		{
		case 1:  //640MHz
		    partUI -= 3;
		    break;
		case 2:  //800MHz
		case 3:  //1066MHz
		    partUI -= 6;
		    break;

		}
		if (partUI < 0)
		{
		    partUI = 64 + partUI;
		    if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
			printf(">>>>> RX Phaser wrap freqNum %d, channel %d (FPGA port %d)\n", freqNum, m_chan, fpgaPortNum);
		    rxPhaserWrap[fpgaPortNum][freqNum] = true;
		}

		if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
		    printf("Freq %d modified RX partial UI = %d\n", freqNum, partUI);
	    }

	    if (debugPrint() & BITCELL_DEBUG_CALCS)
	    {
		printf("phaser_P1_Val = %d\n", phaser_P1_Val);
		printf("phaser_P2_Val = %d\n", phaser_P2_Val);
		printf("phaserSpan = %d\n", phaserSpan);
		printf("subUI     = %f\n", subUI);
		printf("subUI percent of period = %fpS\n", (subUI * curPer) * 1e12);
		printf("subUI * 64     = %f\n", dblSubUI);
		printf("intSubUI     = %d\n", intSubUI);
		printf("partUI     = %d\n", partUI );
	    }

	    if (searchRslt < 0)
		printError(searchRslt, "Phaser_Search", testID + RX_P1_TID, freqName.c_str());
	    else //if (debugPrint())
	    {
		calData.timing.bitCellVern0.rx.accessElement()[freqNum][fpgaPortNum].setD(partUI, MP1::BITCELL_VERN0_PARTIAL);

		const signed int VERN0_PART_EXP     = 8;
		const signed int VERN0_PART_MIN     = 0;
		const signed int VERN0_PART_MAX     = 63;

		snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vernier0 partial UI -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);
		DCV::GenericDlog::DLog(testID + RX_Vern0_PART_TID,
				       m_slot, m_chan,
				       calData.timing.bitCellVern0.rx.accessElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL),
				       VERN0_PART_EXP, VERN0_PART_MIN, VERN0_PART_MAX,
				       DCV::DLOG_SCALE_NONE, _dlogUnitType,
				       dlogMsg, 0);

		if (simMode)
		    modPhaser = simBase + 700 + fpgaPortNum;

		calData.timing.bitCellPhaserMod.rx.accessElement()[freqNum][fpgaPortNum].setD(modPhaser, Core::InstrCal::COEFF_C0);

		const signed int MOD_PHASER_EXP  = 240;
		const signed int MOD_PHASER_MIN  = 140;
		const signed int MOD_PHASER_MAX  = (simMode) ? SIM_MAX_LIM : 252;

		calData.timing.bitCellPhaserMod.rx.accessElement()[freqNum][fpgaPortNum].setD(modPhaser, Core::InstrCal::COEFF_C0);
		snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell ModPhaser -- Freq = %s (%fnS per)", freqName.c_str(), curPer * 1e9);

		DCV::GenericDlog::DLog(testID + RX_PMod_TID,
				       m_slot, m_chan,
				       calData.timing.bitCellPhaserMod.rx.accessElement()[freqNum][fpgaPortNum].getD(Core::InstrCal::COEFF_C0),
				       MOD_PHASER_EXP, MOD_PHASER_MIN, MOD_PHASER_MAX,
				       DCV::DLOG_SCALE_NONE, _dlogUnitType,
				       dlogMsg, 0);

	    }
#endif
	    setMpatFailCntPins(reg, 0);  //De-select all pins

	    stopPat(hwc);

	    //Update HW with cal values
	    reg.setResource(curRsrc);  //Set resource to first pin in current port

	    //Special for ports 5 and 6. Restore initial TX bit shift to ensure
	    //pins 68 & 80 have correct polarity for 'special' RX pin sets.
	    if ((portNum > 4) && (port56TxBitShift))
	    {
		int tmpPortNum = (m_chan == 72) ? 7 : 5;
//		int tmpTxBitShift = calData.timing.bitCellVern0.tx.getElement()[freqNum][tmpPortNum].getD(MP1::BITCELL_VERN0_UI);
		if ((debugPrint() & BITCELL_DEBUG_RX_VERN0))
		    printf("Slot %d, channel %d (FPGA port num %d) - restoring TX bit shift to %d\n", m_slot, m_chan, tmpPortNum, saveTxBitShift);
		reg.write(PE_TX_BIT_SHIFT, saveTxBitShift);
	    }
 	}  //per-port rsrc iterator

	if (curPort == 5)
	    ++specialItr;  //bump special iterator to port 6
    }  //port loop


    //Clean up current slot
    m_slot = allPinSlotItr.getSlotId();
    if (debugPrint())
	printf("measRxEdges::Clean up slot %d\n", m_slot);

    reg.setResource(*allPinSlotItr);  //Set reg to current resource

    //Restore DA FD and FEA vernier
    reg.write(PE_CH_DA_PATH_CTL,
	      PE_CH_DA_PATH_CTL_SEL_FD_DA  | PE_CH_DA_PATH_CTL_SEL_FD_DA_WE |
	      PE_CH_DA_PATH_CTL_SEL_FEA_DA | PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE);

    //Restore normal compare path and CMP FD vernier
    reg.write(PE_CH_CMP_PATH_CTL,  PE_CH_CMP_PATH_CTL_SEL_CA_SRC | PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE |
	      PE_CH_CMP_PATH_CTL_SEL_CA | PE_CH_CMP_PATH_CTL_SEL_CA_WE);

    reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL_WE);  //Select 1/0 mode

    reg.write(RX_CLK_DIV_OS, 0);  //

    for (PortRsrcIter portItr(iPins.GetFilteredTesterBusResource()); !portItr.atEnd(); ++portItr)
    {
	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	//Now iterate over all pins in portItr
	for (Core::RsrcItemIter rsrcItr(*portItr); !rsrcItr.atEnd(); ++rsrcItr)
	{
 	    reg.setResource(*rsrcItr);  //hwc.getResource());  //Set reg to current resource

	    reg.write(TX_T0_OFFSET_PE, 0);

	    m_chan = (*rsrcItr).getInstrRelativeId();
	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    int fpgaPortNum = portNum * 2;
	    if (((portNum < 5) && (modChan > 8)) ||
		((portNum > 4) && (modChan > 7)))
		fpgaPortNum++;

	    //Restore cal value for deskew.drivePort
	    signed int tempVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[fpgaPortNum].getD()));

	    if (debugPrint())
		printf("Restoring channel %d (FPGA port  %d) TX port-to-port deskewtempVal to %d\n",  m_chan, fpgaPortNum, tempVal);

	    reg.write(TX_PORT2PORT_DESKEW,  tempVal);
	}  //rsrc loop

	Core::Resource firstChan((*portItr).getFirstResourceItem());
	reg.setResource(firstChan);  //Set reg to current resource
	m_chan = firstChan.getInstrRelativeId();
	int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	signed int tempVal = static_cast<unsigned int>(static_cast<int>(calData.timing.clockDivOffset.rx.getElement()[portNum].getD()));

	if (debugPrint())
	    printf("Restoring port %d RX clock divider offset to 0x%X\n", portNum, tempVal);

	reg.write(RX_CLK_DIV_OS,  tempVal);
    }  //port loop

}  //MPT_PhaserCheck::measRxEdges


LTXC::DCVAPI::DiagStatus MPT_PhaserCheck::bitCellAlignRX(const utl_IPinML& iPins)
{
   GenericDlog::DLogSubtitle("RX Bit Cell Alignment");

   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());  //Used for register access

   if (debugPrint())
      std::cout << "MPT_PhaserCheck::bitCellAlignRX()" << std::endl;

   clearPhaserWrap();

   MPT_TCalFreqs freqObj;
   freqList &calFrqs = freqObj.calFreqs();
   //Loop over specified frequencies, running calibration for all ports at each frequency.
   for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
   {
       //1.875nS
       //1.5625nS
       //1.25nS
       //937.5pS
       double selPer = 0;

       if (freqSel != -1)
       {
	   selPer = calFrqs[freqSel].perVal;
	   if ((*freqItr).second.perVal != selPer)
	       continue;
       }

       char dlogMsg[128];
       snprintf(dlogMsg, sizeof(dlogMsg), "    Measuring at %s, (%fnS period)", (*freqItr).second.freqName.c_str(), (*freqItr).second.perVal * 1e9);
       DCV::GenericDlog::DLogSubtitle(dlogMsg);

       const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
       reg.setResource(rsrc);

       //Set all TX clocks to full rate
       setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 0, 0);
       setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 0, 0);
       //Set all RX clocks to 1/2 rate
       setClkRateReg(reg, RATE_CLK_RXCK_SEL, 2, 0);

       //Dummy read to flush R/W pipeline. This is to ensure
       //serial write to clock divider is finished before
       //writing to the sync bit.
       if (reg.read(RATE_CLKDIV))
	   ;

       reg.write(CLKDIV_CTL, 1);  //Force LMK SYNC
       if (!simMode)
       {
	   //1mS delay to allow VCO to settle after clock sync
	   Cosmos::MicroSecDelay::wait(1000);
       }

       Core::HWContext::ResourcePusher pushit(hwc, rsrc);
       MP1SetPeriod::instance()->setCalibrationProgram(true);
       MP1DiagPatternLoader::instance()->setPeriod(hwc, (*freqItr).second.perVal);

       Core::HWContext::ResourcePusher pushit2(hwc, rsrc);  //Populate hwc with slotItr contents
       reg.setResource(hwc.getResource());  //Set reg to current resource
       reg.write(STARTUP_DLY, 0);  //Make sure this is 0
       reg.write(ST_LAT_DLY, 0);  //Make sure this is 0
       reg.write(TX_T0_OFFSET_PE, 0);  //Make sure this is 0

       measRxEdges(iPins, freqItr);

   }  //freq loop

#if 0
   //Don't need to do bit shift calcs
   char dlogMsg[128];
   //Now calculate the RX bit shift values based on the partial UI values
   //Iterate over all ports - portRsrc has only pins 0, 10, 12, 22, etc
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
   for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
   {
       //Now iterate over all pins in portItr
       for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
       {
	   reg.setResource(*rItr);  //Set reg to current resource

	   MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	   m_slot = rItr.getSlotId();
	   m_chan = rItr.getInstrRelativeId();  //Core::RsrcItemIter(*portItr).getInstrRelativeId();
	   int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	   int fpgaPortNum = portNum * 2;  //used for cal storage index and sim value calculation
	   int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	   signed int prevPartUI = -1;

	   if (((portNum < 5) && (modChan > 8)) ||
	       ((portNum > 4) && (modChan > 7)))
	       fpgaPortNum++;

	   if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
	   { printf("  Calculating RX bit shift for FPGA port %d\n", fpgaPortNum); }

	   int partUiDiffSave = -1;
	   signed int rxBitShiftVal = calData.timing.bitCellVern0.rx.getElement()[0][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI);
	   if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
	   { printf("RX starting BIT SHIFT value for FPGA port %d = %d\n", fpgaPortNum, rxBitShiftVal); }	// 32_to_64_porting

	   MPT_TCalFreqs freqObj;
	   freqList &calFrqs = freqObj.calFreqs();
	   for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
	   {
	       int freqNum = (*freqItr).first;
	       std::string freqName = (*freqItr).second.freqName;
	       double curPer = (*freqItr).second.perVal;
	       signed int tmpPartUI, initPartUI;  //, tmpWholeUI;


	       initPartUI = tmpPartUI = calData.timing.bitCellVern0.rx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
	       if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
	       { printf("RX partial UI for FPGA port %d @ %s = %d\n", fpgaPortNum, (*freqItr).second.freqName.c_str(), tmpPartUI); }

	       int bitShiftInc = 0;
	       const int phaserTweak = 64;
	       int phaserLLim, phaserHLim;
	       if (prevPartUI != -1)
	       {
		   int partUiDiff = tmpPartUI - prevPartUI;
		   switch (freqNum)
		   {
		   case 1:  //640MHz
		       phaserLLim = 10;  //was 30
		       phaserHLim = 45;  //was 70
		       break;
		   case 2:  //800MHz
		       phaserLLim = (1.2 * partUiDiffSave) - 15;  //was 1.4 - 20;
		       phaserHLim = (1.2 * partUiDiffSave) + 20;  //was 1.4 + 20;
		       if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
			   printf("channel %d 800MHz partUiDiffSave = %d, phaserLLim = %d, phaserHLim = %d\n", m_chan, partUiDiffSave, phaserLLim, phaserHLim);
		       break;
		   case 3:  //1066MHz
		       phaserLLim = (2.0 * partUiDiffSave) -20;  //was 2.3;
		       phaserHLim = (2.0 * partUiDiffSave) +25;  //was 2.3;
		       if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
			   printf("channel %d 1066MHz partUiDiffSave = %d, phaserLLim = %d, phaserHLim = %d\n", m_chan, partUiDiffSave, phaserLLim, phaserHLim);
		       break;
		   }

		   int bestDiff = 1000;
		   int bestShiftInc = 0;
		   if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
		   { printf("    initial tmpPartUI = %d, prevPart UI = %d, partUiDiff = %d, plimhi = %d, plimlo = %d\n",
			    tmpPartUI, prevPartUI, partUiDiff, phaserHLim, phaserLLim); }
		   bool valFound = false;
		   if ((phaserHLim >= partUiDiff) && (partUiDiff >= phaserLLim))
		   {
		       if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
		       { printf("    No bit shift incr needed for pin %d\n", m_chan); }
		   }
		   else do
		   {
		       tmpPartUI += phaserTweak;
		       bitShiftInc++;
		       partUiDiff = tmpPartUI - prevPartUI;
		       int tmpDiff = 0;
		       if (partUiDiff < phaserLLim)
			   tmpDiff = phaserLLim - partUiDiff;
		       else
			   tmpDiff = partUiDiff - phaserHLim;

		       if (tmpDiff < bestDiff)
		       {
			   bestDiff = tmpDiff;
			   bestShiftInc = bitShiftInc;
		       }

		       if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
		       { printf("    updated tmpPartUI = %d, prevPart UI = %d, partUiDiff = %d, plimhi = %d, plimlo = %d\n",
				tmpPartUI, prevPartUI, partUiDiff, phaserHLim, phaserLLim); }

		       if ((phaserHLim >= partUiDiff) && (partUiDiff >= phaserLLim))
		       {
			   valFound = true;
			   if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
			   { printf("    Found bit shift inc of %d for phaser delta value of %d\n", bitShiftInc, partUiDiff); }
		       }
		   } while ((!valFound) && (bitShiftInc < 4));

		   if (!valFound)
		   {
		       if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
		       { printf("    didn't find in range, closest was %d out at bit shift inc of %d\n",  bestDiff, bestShiftInc); }
		       bitShiftInc = bestShiftInc;
		   }

		   rxBitShiftVal += bitShiftInc;
		   if (freqNum == 1)  //if 640MHz
		       partUiDiffSave = partUiDiff;

		   if (debugPrint() && BITCELL_DEBUG_RX_VERN0)
		   { printf("    Incrementing RX bitshift for FPGA port %d @ %s by %d\n", fpgaPortNum, (*freqItr).second.freqName.c_str(), bitShiftInc); }
	       }  //if prevPartUI != -1
	       else
	       {
		   partUiDiffSave = -1;
	       }

	       prevPartUI = initPartUI;

	       const signed int VERN0_WHOLE_EXP     = RX_BIT_SHIFT_DEFAULT;
	       const signed int VERN0_WHOLE_MIN     = simMode ? 0 : RX_BIT_SHIFT_DEFAULT - 3;
	       const signed int VERN0_WHOLE_MAX     = RX_BIT_SHIFT_DEFAULT + 5;

	       calData.timing.bitCellVern0.rx.accessElement()[freqNum][fpgaPortNum].setD(rxBitShiftVal, MP1::BITCELL_VERN0_UI);
	       snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", (*freqItr).second.freqName.c_str(), curPer * 1e9);
	       DCV::GenericDlog::DLog((freqNum * 100000) + RX_Vern0_WHOLE_TID,
				      m_slot, m_chan,
				      calData.timing.bitCellVern0.rx.accessElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI),
				      VERN0_WHOLE_EXP, VERN0_WHOLE_MIN, VERN0_WHOLE_MAX,
				      DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				      dlogMsg, 0);
	   }  //freq loop
       }  //main resource loop
   }  //port loop

   //Now update the HW with the RX bit cell values for 533MHz
   //Iterate over all ports - groupRsrc has only pins 0, 10, 12, 22, etc
   for (PortRsrcIter portItr(iPins.GetFilteredTesterBusResource()); !portItr.atEnd(); ++portItr)
   {
       //Now iterate over all pins in portItr
       for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
       {
	   //	    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	   //	    Core::Resource curRsrc(hwc.getResource());  //cache current resource
	   reg.setResource(*rItr);  //Set reg to current resource

	   MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	   m_slot = rItr.getSlotId();
	   m_chan = rItr.getInstrRelativeId();  //Core::RsrcItemIter(*portItr).getInstrRelativeId();
	   //	    signed int simBase = freqNum * 100000 + (m_slot * 1000);
	   int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	   int fpgaPortNum = portNum;  //used for cal storage index and sim value calculation
	   int pin10 = (LTXC::MAX_CHANNELS_PER_PORT_MP1 + (portNum  * LTXC::MAX_CHANNELS_PER_PORT_MP1)) - 2;

	   if ((m_chan == 69) || (m_chan == 81))
	   {
	       if (m_chan == 69)
		   fpgaPortNum = 6;
	       else if (m_chan == 81)
		   fpgaPortNum = 8;
	   }
	   else if (m_chan != pin10)
	   {
	       if (portNum == 6)
		   fpgaPortNum = 7;
	   }

	   signed int tmpPartUI, tmpWholeUI, tmpPhaseAdj;
	    tmpWholeUI = calData.timing.bitCellVern0.rx.getElement()[0][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI);
	    tmpPartUI = calData.timing.bitCellVern0.rx.getElement()[0][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
	    tmpPhaseAdj = calData.timing.bitCellPhaserMod.rx.getElement()[0][fpgaPortNum].getD(Core::InstrCal::COEFF_C0);
	    if (debugPrint())
	    {
		printf("Updating HW with 533MHz RX values for FPGA port %d\n", fpgaPortNum);
		printf("   RX whole UI     = %d\n", tmpWholeUI);
		printf("   RX partial UI   = %d\n", tmpPartUI);
		printf("   RX phase adjust = %d\n", tmpPhaseAdj);
	    }

	    reg.write(PE_RX_BIT_SHIFT, tmpWholeUI);
	    reg.write(PE_RX_PHASE, tmpPartUI);
	    reg.write(RX_PE_PHASE_ADJ, tmpPhaseAdj);

       }  //main resource loop
   }  //port loop
#endif

  return DCVAPI::DIAGSTATUS_FAIL;
}  //MPT_PhaserCheck::bitCellAlignRX


DCVAPI::DiagStatus MPT_PhaserCheck::Execute(const utl_IPinML& iPins)
{
   using namespace UTL;

   //Get debug parameters for TX
   bool n;
   if (DiagSupportLib::GetCharParameter("PhaserTxDebug", n ))
      debugEnable = (n == true);
   else
      debugEnable = false;

   unsigned int debugBits;
   if (DiagSupportLib::GetCharParameter("CalDebugBits", debugBits))
      DEBUG_BITS = debugBits;
   else
      DEBUG_BITS = 0;

   if (debugEnable)
   { printf("DEBUG_BITS = 0x%X\n", DEBUG_BITS); }

   double tempLim;
   if (DiagSupportLib::GetCharParameter("CkVernCalVern0LowLim", tempLim))
       bitCellCalVern0LowLim = tempLim;
   else
       bitCellCalVern0LowLim = 0.0;

   if (DiagSupportLib::GetCharParameter("CkVernCalVern0HiLim", tempLim))
       bitCellCalVern0HiLim = tempLim;
   else
       bitCellCalVern0HiLim = 0.99999;

   int tempInt;
   if (DiagSupportLib::GetCharParameter("DefaultTxBitShift", tempInt))
       TX_BIT_SHIFT_DEFAULT = tempInt;
   else
       TX_BIT_SHIFT_DEFAULT = 7;

   if (DiagSupportLib::GetCharParameter("DefaultRxBitShift", tempInt))
       RX_BIT_SHIFT_DEFAULT = tempInt;
   else
       RX_BIT_SHIFT_DEFAULT = 7;

   if (DiagSupportLib::GetCharParameter("DebugPin", tempInt))
       _debugPin = tempInt;
   else
       _debugPin = -1;

   if (DiagSupportLib::GetCharParameter("CkVernCalPhaserModLowLim", tempInt))
       bitCellCalPhaserModLowLim = tempInt;
   else
       bitCellCalPhaserModLowLim = 35;

   if (DiagSupportLib::GetCharParameter("CkVernCalPhaserModHiLim", tempInt))
       bitCellCalPhaserModHiLim = tempInt;
   else
       bitCellCalPhaserModHiLim = 63;

   bool tempBool;
   if (DiagSupportLib::GetCharParameter("RunTX", tempBool))
       runTxCal = tempBool;
   else
       runTxCal = false;

   if (DiagSupportLib::GetCharParameter("RunATX", tempBool))
       runAtxCal = tempBool;
   else
       runAtxCal = false;

   if (DiagSupportLib::GetCharParameter("RunRX", tempBool))
       runRxCal = tempBool;
   else
       runRxCal = false;

  if (DiagSupportLib::GetCharParameter("LogMoreStdfData", tempBool))
      _logMoreStdfData = (tempBool == true);
  else
      _logMoreStdfData = false;

  if (_logMoreStdfData)
      _dlogUnitType = DCV::DLOG_UNIT_NONE;
  else
      _dlogUnitType = DCV::DLOG_UNIT_INT;

   int tempFreqNum;
   if (DiagSupportLib::GetCharParameter("FreqSel", tempFreqNum))
       freqSel = tempFreqNum;
   else
       freqSel = -1;

   GenericDlog::useRegistry(MPT_ck_Registry);
   GenericDlog::DLogTestTitle("Phaser Span Chk");

   loadPat(iPins);

   initPortPinGroups(iPins);

   int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;

   if ((freqSel < -1) && (freqSel > 3))
   {
       printf("Invalid frequency selected!\n");
       printf("Please select one of:\n");
       printf("    -1 = run all\n");
       printf("     0 = run 533MHz  (1.8750nS  period)\n");
       printf("     1 = run 640MHz  (1.5625nS  period\n");
       printf("     2 = run 800MHz  (1.2500nS  period\n");
       printf("     3 = run 1066MHz (937.50pS  period\n");

       return (DCVAPI::DIAGSTATUS_FAIL);
   }


//   if (runTxPhaser | runAtxPhaser)
   {
       PinGroupFilter filtGrp(fpgaPortsTX_Pins, 1);
       SlotIPinMLMap slotPinGrpBy12Map(filtGrp.SlotPinMLGroupMap());

       for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy12Map.begin(); slotItr!= slotPinGrpBy12Map.end(); slotItr++ )
       {
//	   int slotNum = (*slotItr).first;
	   utl_IPinML thisSlotIPinMl = ((*slotItr).second);

#if 0
	   //Init cal data in calfile structure
	   switch(freqSel)
	   {
	   case 0:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxVern0_533MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxPhaserMod_533MHz_Cal);
	       break;
	   case 1:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxVern0_640MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxPhaserMod_640MHz_Cal);
	       break;
	   case 2:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxVern0_800MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxPhaserMod_800MHz_Cal);
	       break;
	   case 3:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxVern0_1066MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxPhaserMod_1066MHz_Cal);
	       break;
	   case -1:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxVern0_533MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxPhaserMod_533MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxVern0_640MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxPhaserMod_640MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxVern0_800MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxPhaserMod_800MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxVern0_1066MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellTxPhaserMod_1066MHz_Cal);
	       break;
	   }
#endif
	   calStatus |= bitCellAlignTX(thisSlotIPinMl);
       }
//       calStatus |= bitCellAlignTX(fpgaPortsTX_Pins);
   }


   //Get debug parameters for RX
   if (DiagSupportLib::GetCharParameter("PhaserRxDebug", n ))
      debugEnable = (n == true);
   else
      debugEnable = false;

//   if (runRxPhaser)
   {
       //Create unique pin list for ports 5 & 6
       std::set<int> chSlotSet;
       int chNum, slot;
       PinML specialRX_PinMl;
       for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
       {
	   //Populate rsrc from iPins
	   Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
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
		   if ((chNum == 70) || (chNum == 82))
		   {
		       specialRX_PinMl += tempPinM;
		       if (debugPrint())
			   printf("Adding special pin %d\n", chNum);
		   }
	       }
	   }
       }

       specialRX_Pins = UTL_GetInternalPinML(specialRX_PinMl);

       PinGroupFilter filtGrp(fpgaPortsRX_Pins, 1);
       SlotIPinMLMap slotPinGrpBy12Map(filtGrp.SlotPinMLGroupMap());

       for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy12Map.begin(); slotItr!= slotPinGrpBy12Map.end(); slotItr++ )
       {
//	   int slotNum = (*slotItr).first;
	   utl_IPinML thisSlotIPinMl = ((*slotItr).second);

#if 0
	   //Init cal data in calfile structure
	   switch(freqSel)
	   {
	   case 0:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxVern0_533MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxPhaserMod_533MHz_Cal);
	       break;
	   case 1:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxVern0_640MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxPhaserMod_640MHz_Cal);
	       break;
	   case 2:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxVern0_800MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxPhaserMod_800MHz_Cal);
	       break;
	   case 3:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxVern0_1066MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxPhaserMod_1066MHz_Cal);
	       break;
	   case -1:
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxVern0_533MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxPhaserMod_533MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxVern0_640MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxPhaserMod_640MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxVern0_800MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxPhaserMod_800MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxVern0_1066MHz_Cal);
	       MptInitCalfactors(thisSlotIPinMl, MPT_BitCellRxPhaserMod_1066MHz_Cal);
	       break;
	   }
#endif

	   calStatus |= bitCellAlignRX(thisSlotIPinMl);
       }
//       calStatus |= bitCellAlignRX(fpgaPortsRX_Pins);
   }

   if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
       ((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
       ((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
       ((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
      return (DCVAPI::DIAGSTATUS_FAIL);
   else
      return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_PhaserCheck::Execute

void MPT_PhaserCheck::TaskCleanup(const utl_IPinML& iPins)
{
    if (debugPrint())
	printf("Executing MPT_PhaserCheck::TaskCleanup\n");

   MP1SetPeriod::instance()->setCalibrationProgram(false);
   //Populate groupRsrc from iPins
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);

   stopPat(hwc);
}
