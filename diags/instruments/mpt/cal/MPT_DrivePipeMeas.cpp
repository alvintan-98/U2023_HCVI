//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// File:
//     MPT_DrivePipeMeas.cpp
//
// Description:
//     Implementation of MPT drive pipeline measurement.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>
#include "cal/MPT_DrivePipeMeas.h"  //class definition.
#include "cal/MPT_CalSupport.h"

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h" // For instrument table access.


#include "genericDlog.h"              // for GenericDlog::
#include "instruments/mpt/cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry

#include "common/MPT_CalfileTask.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"

#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"  //for MainStreet access.
#include "config/phx_lbrd_mainstreet/MP1_TcalFB.h"  // for MP1_TcalFB

#include "support_lib/port_support/PortRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"

#include "common/MPT_LevelsUtil.h"
#include "dcvFindLib.h"  //for GetPatternFilePath
#include "MPT_TCalCommon.h"  //for MPT_TCalFreqs

using namespace LTXC;
using namespace DCVAPI;   // for PinGroupFilter
using namespace DCV;      // for DLOG
using namespace PHX_MP1;  // for MP1_TcalFB

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

    Core::Instrument *lbMod0 = NULL;
    Core::Instrument *lbMod1 = NULL;
    Core::Instrument *curLB  = NULL;

    //Map to store pointers to finger cards, indexed by slot number
    std::map <int, MP1_TcalFB*> fingerMap;

    const int TREF_SYNC_TO_CLK_LSB = 1024; // LSB of Tref (5nSLSB) TGEN_CTL to TREF_CLK_DLY (5pS steps)

    const int DRIVE_PIPE_DEBUG_INFO         = 0x1;
    const int DRIVE_PIPE_TREF_SEARCH_DEBUG  = 0x2;
    const int DRIVE_PIPE_TREF_SEARCH_DEBUG2 = 0x4;
    const int DRIVE_PIPE_REG_DUMP           = 0x8;
    const int DRIVE_PIPE_CALCS              = 0x10;  //16
    const int DRIVE_PIPE_SHOW_SEARCH_ROLL   = 0x20;  //32
    const int DRIVE_PIPE_SHOW_SEARCH_RETRIES = 0x40;  //64
    const int DRIVE_PIPE_STOP_START         = 0x80;  //128

    const double tref5psVernTic = 0.0046;  //Approximation of what the LSB of the TREF vernier really is (not 5pS)

    const int FINGER_BOARD_TEST_ID(0);
    const int BINARY_SEARCH_TEST_ID(100);
    const int RAW_SEARCH_TEST_ID(100000);
    const int BIT_SHIFT_TEST_ID(200000);
    const int SEARCH_DIFF_TEST_ID(300000);

    std::map<int, double> rawSearchVals;
//    std::map<int, std::map<int, double>> allRawSearchVals;

//    int const MaxPortTxAtx = MAX_PORT_PER_BOARD_MP1 * 2;

    //---------------------------------------------------------------------------------
    //SeqSetup from PipeAlign
    //---------------------------------------------------------------------------------
    bool SeqSetup(Core::Resource &rsrc)
    {
	bool status = true;

	//----------------------------------------------------
	// Sequencer setup
	//----------------------------------------------------
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
	    reg.setResource(*rItr);

	    reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

	    //Disable force mode if in effect
	    reg.write(PE_TX_FRC_MODE, 0);
	    reg.write(PE_TX_FRC, 0);

	    // Halt the CPU and turn off AUX_MEM, clear the error bits
	    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
	    //   reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
	    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
	    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
		      VGEN_CSR_AUX_MEM_LB_WE |
		      VGEN_CSR_AUX_MEM_LEN_WE);

	    //Set up data capture
	    reg.write(CGEN_INPUT_FILT_CSR,
		      CGEN_INPUT_FILT_CSR_QUAL_WE                |
		      0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
		      2 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC range set by SEQ
		      CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
		      2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
		      1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

	    reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
	    reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);

	    reg.write(CSC_DATA_PTR, 0);
	    reg.write(CGEN_DATA_LEN, 2720);  // limit how many vectors to capture -- data capture
	}

	return status;
    }  //SeqSetup

    //---------------------------------------------------------------------------------
    // checkifchAtx - return true if chNum is Atx chan
    //---------------------------------------------------------------------------------
    bool checkifchAtx(int chNum)
    {
	int atxCh[]={10, 11, 22, 23, 34, 35, 46, 47, 58, 59, 70, 71, 82, 83};
	int arrLength = sizeof(atxCh) / sizeof(atxCh[0]);
	for (int i=0; i< arrLength; i++)
	{
	    if (chNum == atxCh[i])
	    { return true; }
	}
	return false;
    }  //checkifchAtx

    bool readRegs(Core::Resource &rsrc)
    {
	bool status=true;
	unsigned int regArr[]={PE_TX_FRC_MODE,PE_TX_FRC,VGEN_CSR,TX_T0_OFFSET_PE,RX_CLK_DIV_OS,PE_TX_PHASE,PE_RX_PHASE,RX_CLK_DIV_OS,
			       PE_DRV_CTL,STARTUP_DLY,T0_OFFSET_CM,RX_T0_OFFSET_CM,TX_PORT2PORT_DESKEW,RX_PORT2PORT_DESKEW,PE_TX_BIT_SHIFT,
			       PE_RX_BIT_SHIFT,TX_CLK_DIV_OS,RX_CLK_DIV_OS,TX_CLK_DLY_OS,RX_CLK_DLY_OS,TX_PE_PHASE_ADJ,PE_CH_DA_PATH_CTL,
			       PE_CH_CMP_PATH_CTL,PE_CAL_CTL,CLKDIV_CTL,RX_T0_OFFSET_PE,TGEN_MOON_REF50_CNT,CLKDIV_CTL,REPDEC_RATE, RT_DELAY,
			       TGEN_CTL,TGEN_MOON_DDS_CNT,TGEN_MOON_FAIL_CNT,SEQ_CLK_CSR,REPDEC_RATE,TGEN_MOON_REF50_CNT,TGEN_MOON_CAL_CNT,
			       TX_PIN2PIN_DESKEW,PE_CH_EN_DLY,PE_CH_CMP_DLY,PE_CH_DA_DLY,TX_PE_CLK_DLY_ADJ,RX_PE_CLK_DLY_ADJ,RX_PE_PHASE_ADJ,
			       PE_CEN_FN_DLY_DAC_CTL,PE_CH_EN_PATH_CTL};

	unsigned int regMaskArr[] = {
	    PE_TX_FRC_MODE_DISABLE, PE_TX_FRC_DAT, 0xFFFF, TX_T0_OFFSET_PE_VAL, RX_CLK_DIV_OS_VAL, PE_TX_PHASE_VAL, PE_RX_PHASE_VAL, RX_CLK_DIV_OS,
	    PE_DRV_CTL_DBG_MODE, STARTUP_DLY_VAL, T0_OFFSET_CM_VAL, RX_T0_OFFSET_CM_VAL, TX_PORT2PORT_DESKEW_VAL, RX_PORT2PORT_DESKEW_VAL, PE_TX_BIT_SHIFT_VAL | PE_TX_BIT_SHIFT_ACT,
	    PE_RX_BIT_SHIFT_VAL | PE_RX_BIT_SHIFT_ACT, TX_CLK_DIV_OS_VAL, RX_CLK_DIV_OS_VAL, TX_CLK_DLY_OS_VAL, RX_CLK_DLY_OS_VAL, TX_PE_PHASE_ADJ_VAL, 0x0FFFFFFF,
	    0xFFFFFFFF, 0x0FFFFFFF, 0x7, RX_T0_OFFSET_PE_VAL, TGEN_MOON_REF50_CNT_MSYNC_EN | TGEN_MOON_REF50_CNT_CVAL, 0x7, REPDEC_RATE_SEL, RT_DELAY_DEL,
	    0x0FFFFFFF, TGEN_MOON_DDS_CNT_CVAL, TGEN_MOON_FAIL_CNT_FAIL_CNT | TGEN_MOON_FAIL_CNT_BASE_CNT, 0xFFFFFFFF, REPDEC_RATE_SEL, TGEN_MOON_REF50_CNT_MSYNC_EN | TGEN_MOON_REF50_CNT_CVAL, TGEN_MOON_CAL_CNT_CVAL,
	    TX_PIN2PIN_DESKEW_VAL, PE_CH_EN_DLY_EN_FD | PE_CH_EN_DLY_EN_FEA, PE_CH_CMP_DLY_CA_FD | PE_CH_CMP_DLY_CA_FEA, PE_CH_DA_DLY_D_FD | PE_CH_DA_DLY_D_FEA, TX_PE_CLK_DLY_ADJ_VAL, RX_PE_CLK_DLY_ADJ_VAL, RX_PE_PHASE_ADJ_VAL,
	    0xFFFFFFFF, 0x0FFFFFFF };


	string regArrName[]={"PE_TX_FRC_MODE","PE_TX_FRC","VGEN_CSR","TX_T0_OFFSET_PE","RX_CLK_DIV_OS","PE_TX_PHASE","PE_RX_PHASE","RX_CLK_DIV_OS",
			     "PE_DRV_CTL","STARTUP_DLY","T0_OFFSET_CM","RX_T0_OFFSET_CM","TX_PORT2PORT_DESKEW","RX_PORT2PORT_DESKEW","PE_TX_BIT_SHIFT",
			     "PE_RX_BIT_SHIFT","TX_CLK_DIV_OS","RX_CLK_DIV_OS","TX_CLK_DLY_OS","RX_CLK_DLY_OS","TX_PE_PHASE_ADJ","PE_CH_DA_PATH_CTL",
			     "PE_CH_CMP_PATH_CTL","PE_CAL_CTL","CLKDIV_CTL","RX_T0_OFFSET_PE","TGEN_MOON_REF50_CNT","CLKDIV_CTL","REPDEC_RATE", "RT_DELAY",
			     "TGEN_CTL","TGEN_MOON_DDS_CNT","TGEN_MOON_FAIL_CNT","SEQ_CLK_CSR","REPDEC_RATE","TGEN_MOON_REF50_CNT","TGEN_MOON_CAL_CNT",
			     "TX_PIN2PIN_DESKEW","PE_CH_EN_DLY","PE_CH_CMP_DLY","PE_CH_DA_DLY","TX_PE_CLK_DLY_ADJ","RX_PE_CLK_DLY_ADJ","RX_PE_PHASE_ADJ",
			     "PE_CEN_FN_DLY_DAC_CTL","PE_CH_EN_PATH_CTL" };



	int regArrLength = (sizeof( regArr))/(sizeof(regArr[0]));
	std::cout << " regArrLength"<<regArrLength<<std::endl;
	//----------------------------------------------------
	// ReadRegs
	//----------------------------------------------------
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());
	int slot  =0;
	for (Core::RsrcItemIter  rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
	    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	    reg.setResource(hwc.getResource());
	    slot  = rItr.getSlotId();
	    int chNum = rItr.getInstrRelativeId();

	    if ((chNum!=0)&&(chNum!=11))
		continue;

	    std::cout << " Slot ="<< slot<< " chNum  ="<<chNum <<std::endl;

	    for (int i=0; i<regArrLength; i++){
		int rd = reg.read(regArr[i]) & regMaskArr[i];
		std::cout <<regArrName[i]<<" 0x"<<std::hex << regArr[i] <<" = 0x"<< rd  <<std::dec<<std::endl;
	    }

	}

	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(0 /*seg0*/));
	reg.setRegisterBus( regBus  );
	// Clear the previous Msync data before reading it.  Writing anything
	// to the DAT field should clear LAST.
	int rd1= reg.read(LTXC::PHX_MP1::SEG0::CPIN::EMSYNC_OP);

	std::cout <<" Seg0::EMSYNC_OP= 0x"<<std::hex << rd1  <<std::dec<<std::endl;


	return status;
    }

    bool _runAllPorts(false);
    bool _searchRoll(false);
    bool _dumpSearchData(false);
    double _trefSearchMaxVal(0.0);
    int _srchRetryCnt(0);
    int _retryMax(5);

    typedef std::map<int, int> searchStepInfo;  //<searchVal, failCnt>
    std::map<int, searchStepInfo> searchInfo;   //<stepNum, info>

    void DispSearchLog()
    {
	std::cout << "Display of TREF search values" << std::endl;

	std::map<int, searchStepInfo>::iterator sInfoItr(searchInfo.begin());
	std::cout << "         TREF       Fail" << std::endl;
	std::cout << "Step     Value      Count" << std::endl;
	for (; sInfoItr != searchInfo.end(); ++sInfoItr)
	{
	    std::cout << (*sInfoItr).first << "        ";
	    searchStepInfo::iterator stepInfoItr((*sInfoItr).second.begin());
	    for (; stepInfoItr != (*sInfoItr).second.end(); ++stepInfoItr)
	    {
		std::cout << (*stepInfoItr).first << "     ";
		std::cout << (*stepInfoItr).second << std::endl;
	    }
	}
    }
}  //namespace

// ================================================================

MPT_DrivePipeMeas::MPT_DrivePipeMeas()
{
    int cnt;

    //Init finger pointers to NULL
    for (cnt = 0; cnt < 20; cnt++)
    { fingerMap[cnt] = NULL; }

    for (cnt = 32; cnt < 42; cnt++)
    { fingerMap[cnt] = NULL; }

    debugEnable = false;
}

// ================================================================

MPT_DrivePipeMeas::~MPT_DrivePipeMeas()
{
    int cnt;

    //Init finger pointers to NULL
    for (cnt = 0; cnt < 20; cnt++)
    { fingerMap[cnt] = NULL; }

    for (cnt = 32; cnt < 42; cnt++)
    { fingerMap[cnt] = NULL; }

    debugEnable = false;
}

// ================================================================
void MPT_DrivePipeMeas::getSimVals(int simArr1[], int maxIdx, int chNum, bool isDirectionHi)
{
    if (isDirectionHi)
    {
	for (int i = 0; i< maxIdx; i++)
	{
	    simArr1[i] = 0;

	    if ((i >= (maxIdx / 4) + 4) && (i < ((maxIdx/2) + (chNum&0xf))))
	    { simArr1[i]= (_TCalTermCount / 2) - 4; }

	    if (i == (maxIdx / 2) + (chNum & 0xf))
	    { simArr1[i]=(_TCalTermCount / 2); }

	    if (i > (maxIdx / 2 ) + (chNum & 0xf))
	    {simArr1[i]=(_TCalTermCount/2) + 50; }

	    if (i >= (maxIdx / 2) + (chNum&0xf) + 4)
	    { simArr1[i] = _TCalTermCount; }
	}
    }
    else
    {
	for (int i = 0; i < maxIdx; i++)
	{
	    simArr1[i] = _TCalTermCount;

	    if ((i >= (maxIdx / 4) + 4) && (i < ((maxIdx/2) + (chNum&0xf))))
	    { simArr1[i] = (_TCalTermCount / 2) + 50; }

	    if (i == (maxIdx / 2) + (chNum & 0xf))
	    { simArr1[i] = (_TCalTermCount / 2); }

	    if (i > (maxIdx / 2) + (chNum & 0xf))
	    { simArr1[i] = (_TCalTermCount / 2) -4; }

	    if (i>=(maxIdx / 2 ) + (chNum & 0xf) + 4)
	    { simArr1[i] = 0; }
	}
    }
}  //getSimVals

// ================================================================

// MPT_DrivePipeMeas::locateDrive - Uses 2 registers to search using TREF: TGEN_CTL (10:6, 5nS step) and TREF_CLK_DLY (9:0, 5pS step)
// Copied from clock divider cal locateTref function
int MPT_DrivePipeMeas::locateDrive(int slot, int port, int chan,
				   LTXC::Core::Register & reg,
				   LTXC::Core::HWContext & hwc,
				   int lowEnd, int highEnd, 
				   bool &status,
				   int testId,
				   int simArr[])
{
    int increment = 0;
    int clkDly=0, clk5nSDly=0, clk5pSDly=0;
    int approximation = lowEnd;
    int start = (highEnd - lowEnd);
    // int center = approximation + start;
    short unsigned int detectorCount = 0;
    int linearMidpoint = start / 2;
    int minCount = 9999, maxCount = -9999;

    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout << "MPT_DrivePipeMeas::locateDrive" << std::endl; }

    searchInfo.clear();

    int srchStepNum(0);
    // Perform successive approximation to find the 50% fail count
    for (increment = start; increment > 0; increment /= 2)
    {
	clkDly = approximation + increment; /*offset*/

	if (clkDly > highEnd)  // When this happens it means that we are trying to find the edge past the delay limits.
	{
	    cout<< "***************locateDrive: Can't find the failing region. detectorCount = " << detectorCount
		<< " clkDly = " << clkDly << ", highEnd  =" << highEnd << endl;
	    approximation = -1;
	    break;
	}

	// clkDly is the combination of 5pS steps and 5nS steps. Lets split it up to 2 writes.
	clk5nSDly = clkDly / TREF_SYNC_TO_CLK_LSB;  //Take the 5nS steps
	clk5pSDly = clkDly % TREF_SYNC_TO_CLK_LSB;  //This will take the Left over in 5pS steps
	if ((debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG) && (increment == start))
	{
 	    printf ("  Starting delay values:\n");
 	    printf ("    clkDly = 0x%X\n", clkDly);
 	    printf ("    clk5nSDly = 0x%X\n", clk5nSDly);
 	    printf ("    clk5pSDly = 0x%X\n", clk5pSDly);
	}

	if (debugPrint() & DRIVE_PIPE_STOP_START)
	{
	    Core::HWContext::ResourcePusher pushIt(hwc, hwc.getResource());
	    loader->abort(hwc);  //stop pattern
	    Cosmos::MicroSecDelay::wait(5000);   //5 msSec sec Settling time for the pattern to stop

	    DCV::GenericDlog::DLog(23456, "MPT_DrivePipeMeas::locateDrive : Stopped pattern before moving TREF",
				   0, 0, 0,
				   U_INT, "", slot, 0); // used to pause

	}

	reg.setResource(hwc.getResource());
	reg.write(TGEN_CTL, (clk5nSDly << TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
	reg.write(TREF_CLK_DLY, clk5pSDly & TREF_CLK_DLY_VAL );

	if (debugPrint() & DRIVE_PIPE_STOP_START)
	{
	    loader->start(_patSeqName.c_str(), hwc, 0.0 /* 0=Don't wait for pattern to finish */, true /*doStartBurst*/);
	    Cosmos::MicroSecDelay::wait(5000);   //5 msSec sec Settling time for the pattern to start

	    DCV::GenericDlog::DLog(23456, "MPT_DrivePipeMeas::locateDrive : Pattern restarted after moving TREF",
				   0, 0, 0,
				   U_INT, "", slot, 0); // used to pause
	}

	if (!simMode)
	{
	    fingerMap[slot]->startCounters(hwc, _TCalTermCount); //The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
	    Cosmos::MicroSecDelay::wait(_TCalTermCount + 20);    //Number of counts times the period 1.02uS
	    fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);

	    if (detectorCount > _TCalTermCount)
	    {
		cout << "*****************#######****locateDrive: CounterVal exeeds limits =" << detectorCount << endl;
	    }

	    searchInfo[srchStepNum][clkDly] = detectorCount;

// ===================== TEMP DEBUG CODE ==============================
if ((srchStepNum == 2) && (clkDly > 19000) && (detectorCount == 256))
{
    //test ID 610007890
    DCV::GenericDlog::DLog(7890, "MPT_DrivePipeMeas::locateDrive : Incorrect search val seen",
			   0, 0, 0,
			   U_INT, "", slot, 0); // used to pause
}
// ===================== END TEMP DEBUG CODE ==============================

	    srchStepNum++;
	}
	else
	{ detectorCount = simArr[clkDly]; }

	if (minCount>detectorCount)
	{ minCount=detectorCount; }

	if (maxCount<detectorCount)
	{ maxCount=detectorCount; }

	if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
	{
	    cout << endl
		 << "detectorCount = " << detectorCount << " increment = " << increment
		 << " approximation = " << approximation << " clkDly = " << clkDly
		 << std::hex << " clkDly = 0x" << clkDly << std::dec << std::hex
		 << " clk5nSDly = 0x" << clk5nSDly <<" clk5pSDly = 0x" << clk5pSDly << std::dec << endl;

	    if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
	    {
		DCV::GenericDlog::DLog(12341, "locateDrive in BinarySearch After readSingleCounter",
				       clkDly, 0, 33000,
				       U_INT, "", slot, port);
	    }
	}

	//If < 50% were high include increment in approximation
        if (detectorCount > (_TCalTermCount / 2))
//INVERT : use with 5nS start value of 35
//	//If > 50% were high include increment in approximation
//        if (detectorCount < (_TCalTermCount / 2))
	    { approximation += increment; }

    } // for increment = start;

    // no transition found, force a fail.
    if ((minCount > (_TCalTermCount / 2)) || // minCount should be below 50% otherwise fail it
	(maxCount < (_TCalTermCount / 2)))   // maxCount should be above 50% otherwise fail it
    {
	approximation = -1;
	clkDly = -1;
    }

    status = DCV::GenericDlog::DLog(testId + (_curFreqNum * 10000), "Binary search Combined Coarse and Fine Tref", clkDly,
				    lowEnd, highEnd, U_INT, "", slot, chan);

    // if (!status)//Don't need to do the linear search if the binary failed.
    //  return -1;

    const int maxDat(512);

    // Perform linear search to find 50% edge position
    const int MaxLinearSearch(_linearSearchRange); // the area that the linear search will cover

    int detectedCountArr[maxDat * 2];  //MaxLinearSearch];
    int  startSearch = approximation - (MaxLinearSearch / 2);
    int  stopSearch = approximation + (MaxLinearSearch / 2);

    int startSearch5nS = startSearch  / TREF_SYNC_TO_CLK_LSB;
    int stopSearch5nS = stopSearch  / TREF_SYNC_TO_CLK_LSB;
    int startSearch5pS = startSearch  % TREF_SYNC_TO_CLK_LSB;
    int stopSearch5pS = stopSearch  % TREF_SYNC_TO_CLK_LSB;

    if (startSearch < 0)
    { startSearch = 0; }

    if (stopSearch < 0)
    { stopSearch = 0; }

    if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
    {
 	cout << "startSearch = " << startSearch;
	cout << ", 5nS Delay = " << startSearch5nS << ", 5pS Delay = " << startSearch5pS << endl;

 	cout << "stopSearch = " << stopSearch;
	cout << ", 5nS Delay = " << stopSearch5nS << ", 5pS Delay = " << stopSearch5pS << endl;
    }

    //If our stop search 5nS value is greater than our start search 5nS value this means we expect
    //to roll over the 5pS vernier which we don't want to do due to this vernier's inability to
    //span a full 5nS.  We need to set bit to enable external 2nS delay, reset the search
    //parameters, and try again.
    if ((stopSearch5nS > startSearch5nS) && (stopSearch5pS < startSearch5pS))
    {
	_searchRoll = true;
	reg.setResource(hwc.getResource());
	reg.write(TREF_CTL, TREF_CTL_XDLY | TREF_CTL_XDLY_WE);  //Set external delay bit

	if (debugPrint() && DRIVE_PIPE_SHOW_SEARCH_ROLL)
	{
	    cout << "search roll condition found" << std::endl;
	    cout << "startSearch = " << startSearch;
	    cout << ", 5nS Delay = " << startSearch5nS << ", 5pS Delay = " << startSearch5pS << endl;

	    cout << "stopSearch = " << stopSearch;
	    cout << ", 5nS Delay = " << stopSearch5nS << ", 5pS Delay = " << stopSearch5pS << endl;
	}

	return 0.0;
    }

    int searchStep = 0;
    for(int position = startSearch; position < stopSearch; position++)
    {
	clkDly = position; /*offset*/

	// clkDly is the combination of 5pS steps and 5nS steps. Lets split it up to 2 writes.
	clk5nSDly = clkDly / TREF_SYNC_TO_CLK_LSB;  // take the 5nS steps
	clk5pSDly = clkDly % TREF_SYNC_TO_CLK_LSB;  // This will take the Left over

	reg.setResource(hwc.getResource());
	reg.write(TGEN_CTL, (clk5nSDly <<TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
	reg.write(TREF_CLK_DLY, clk5pSDly & TREF_CLK_DLY_VAL );

	if (!simMode)
	{
	    fingerMap[slot]->startCounters(hwc, _TCalTermCount);

	    Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS

	    fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);
	    if (detectorCount>_TCalTermCount) // this should never happen
	    { cout << "*****************#######**** counterVal exeeds limits =" << detectorCount << endl; }
	}
	else
	{ detectorCount = simArr[clkDly]; }

	detectedCountArr[searchStep] = detectorCount;

	if(debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
	{
	    cout << "detectedCountArr[" << searchStep<<"] = " << detectedCountArr[searchStep] << " position  = " << position << " startSearch = "
		 << startSearch << " stopSearch  = "<<stopSearch<<" clkDly = "<<clkDly <<std::hex<<" clkDly = 0x" << clkDly << std::dec
		 << std::hex << " clk5nSDly = 0x" << clk5nSDly << " clk5pSDly = 0x" << clk5pSDly << std::dec << endl;

	    if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG2)
	    {
		DCV::GenericDlog::DLog(12349, "locateDrive:: in linear search", detectorCount ,
				       0 , _TCalTermCount, U_INT, "", slot, port); // used to pause
	    }
	}
	searchStep++;

	if (searchStep > maxDat)
	{
	    cout << "number of search steps (" << searchStep << ") exceeds MaxLinearSearch value of " << maxDat << endl;
	    searchStep = maxDat;  //back up
	    break;
	}
    }  //position loop

    if (_searchRoll)
    {
	//Make sure we reset the external delay bit. 
	reg.setResource(hwc.getResource());
	reg.write(TREF_CTL, TREF_CTL_XDLY_WE);  //clear external delay
//	int extDlyEn = reg.read(TREF_CTL);
//	cout << "External delay enable after clear = " << extDlyEn << endl;
    }

    if (!status)
    { return -1; }

    int closestTo50Prct = 100000;// some big number
    int stepFound = 0;
    for (int idx = 0; idx < searchStep; idx++) 
    {
//	cout << "Find closest One to 512 detectedCountArr["<< idx <<"] ="
//	     << detectedCountArr[idx] << " closestTo50Prct = " << closestTo50Prct
//	     << " abs detectedArr-MPATHALF =" << ab (detectedCountArr[idx] - (int)(_TCalTermCount / 2)) << endl;

	if (abs(detectedCountArr[idx] - 127) < closestTo50Prct)  //find the closest to 50% fail
//INVERT : use with 5nS start value of 35
//	if (abs(detectedCountArr[idx] + 127) > closestTo50Prct)  //find the closest to 50% fail
	{
	    closestTo50Prct = abs(detectedCountArr[idx] - (int)(_TCalTermCount / 2));
	    stepFound = idx;
	}
    }

    linearMidpoint = stepFound + startSearch;

    return linearMidpoint;
}  //MPT_DrivePipeMeas::locateDrive


// ================================================================

// MPT_DrivePipeMeas::findDrive - Use TREF to find drive edge.
// Copied from clock divider cal findTref function
LTXC::DCVAPI::DiagStatus MPT_DrivePipeMeas::findDrive(const utl_IPinML& iPins,
						      int testId)
{
    bool statusOK(true);
    int chNum, slot, port;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc;

    //The pins passed in already have been filtered to be the first pin per portTx and ATX (total of 14 pins max)
    //loop on every pin and determine the Tref value where it coincide with the Data of that pin.

    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout << "MPT_DrivePipeMeas::findDrive" << std::endl; }

    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
//    utl_IPinMLIter pinIter (iPins.Begin());
    {
	_searchRoll = false;
	bool status = true;
	chNum = (*pinIter).GetBoardChannel();
	slot  = (*pinIter).GetBoardSlot();
	port = chNum / 12;
	Core::Resource thisSlotRsrc((*pinIter).GetTesterBusResourceItem());
	LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(thisSlotRsrc.getInstrInfo()));

	if ((chNum > 0) && (!_runAllPorts))
	    continue;

	int modChan = chNum % 12;
	if ((modChan != 0) && (modChan != 10))
	    continue;  //only need first TX or the ATX pin per-port

	if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
	{ std::cout << "MPT_DrivePipeMeas::findDrive for slot " << slot << ", chNum " << chNum << std::endl; }

	int portTxAtx = (port * 2);  //Tx

	if (checkifchAtx (chNum))
	    portTxAtx += 1;

	int maxIdx = (_trefCombinedHiSearch + 1);
	int simArr1[maxIdx];
	getSimVals(simArr1, maxIdx, (chNum), false /*isDirectionHi*/); // get a sim value per Channel

	rsrc = pinIter->GetTesterBusResourceItem();

	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	reg.setResource(hwc.getResource());

	int trefVal = locateDrive(slot, port, chNum,
				  reg, hwc,
				  _trefCombinedLoSearch, _trefCombinedHiSearch,
				  status, testId, simArr1);

	if (_searchRoll)
	{
	    //If the TREF 5pS vernier was too close to the edge the search enables
	    //an external delay line.  Now try search again.
	    if (debugPrint() && DRIVE_PIPE_SHOW_SEARCH_ROLL)
	    { std::cout << ">>>>>> searchRoll found, retrying search!"  << std::endl; }

	    trefVal = locateDrive(slot, port, chNum,
				  reg, hwc,
				  _trefCombinedLoSearch, _trefCombinedHiSearch,
				  status, testId + 50, simArr1);
	}


	// clkDly is the combination of 5pS steps and 5nS steps. Lets split it up to 2 writes.
	int clk5nSDly = trefVal / TREF_SYNC_TO_CLK_LSB;  // take the 5nS steps
	int clk5pSDly = trefVal % TREF_SYNC_TO_CLK_LSB;  // This will take the Left over

	status &= DCV::GenericDlog::DLog((testId + 100) + (_curFreqNum * 10000), slot, chNum,
					 clk5nSDly, _trefMin, _trefMin, _trefMax,
					 DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT, "Tref 5nS edge found");

	status &= DCV::GenericDlog::DLog((testId + 200) + (_curFreqNum * 10000), slot, chNum,
					 clk5pSDly, _tref5psMin, _tref5psMin, _tref5psMax,
					 DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT, "Tref 5pS edge found");

	// SPR170585:  calculate delay using measured clock vernier span, rather an
	// a nominal value.
	double approxVernSpanLSB = calData.timing.clockVernier.rx.getElement()[6].getD(MP1::CK_VERN_CAL_LSB) * 1.0e+9;
	double delayTot = (clk5nSDly * 5) + (clk5pSDly * approxVernSpanLSB);

	//if our search rolled over the 5nS boundry subtract the external delay + switch delay + etch delay
	if (_searchRoll)
	{ delayTot -= 2.35; }

	if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
	{ printf("%s : Slot %d, chan %d (port %d) delay (in nS) = (%d * 5nS) + (%d * 5pS) : %f\n",
		 _curFreq.c_str(),
		 slot, chNum, portTxAtx,
		 clk5nSDly, clk5pSDly, delayTot); }

	rawSearchVals[_curFreqNum] = delayTot;

//	allRawSearchVals[portTxAtx][_curFreqNum] = delayTot;

	//__HACK__HACK__HACK__
	//If we're within a reasonable range then datalog, otherwise set the return
	//status as failing so we can try again.
	//This is due to the flakey TREF / TX Data relationship in MPAT 132
	if ((delayTot < _trefSearchMaxVal) || (_srchRetryCnt > _retryMax))
	{
	    status &= DCV::GenericDlog::DLog((testId + 300) + (_curFreqNum * 10000), slot, chNum,
					     delayTot, 0.0, 0.0, _trefSearchMaxVal,
					     DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE,
					     "TREF Found Drive (pS)", 3);
	}
	else
	{ status &= DCVAPI::DIAGSTATUS_FAIL; }

	if ((delayTot > _trefSearchMaxVal) || (_dumpSearchData))
	{ DispSearchLog(); }

	statusOK = status;
    }

    if (statusOK)
    { return (DCVAPI::DIAGSTATUS_PASS); }
    else
    { return (DCVAPI::DIAGSTATUS_FAIL); }
}  // findDrive()


// ================================================================

LTXC::DCVAPI::DiagStatus MPT_DrivePipeMeas::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(MPT_cal_Registry);
    GenericDlog::DLogTestTitle("Drive Pipe Meas");

    bool tempBool;

    if (DiagSupportLib::GetCharParameter("DrivePipeDebug", tempBool))
    { debugEnable = (tempBool == true); }
    else
    { debugEnable = false; }

    if (DiagSupportLib::GetCharParameter("RunAllPorts", tempBool))
    { _runAllPorts = (tempBool == true); }
    else
    { _runAllPorts = false; }

    if (DiagSupportLib::GetCharParameter("DumpSearchData", tempBool))
    { _dumpSearchData = (tempBool == true); }
    else
    { _dumpSearchData = false; }

    unsigned int debugBits;
    if (DiagSupportLib::GetCharParameter("CalDebugBits", debugBits))
    { DEBUG_BITS = debugBits; }
    else
    { DEBUG_BITS = 0; }

    unsigned int tmpUns = 0; 
    //Initial fine TREF vernier setting
    if (DiagSupportLib::GetCharParameter("TREFVal", tmpUns))
	_trefSetting = tmpUns;
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
	std::cout << "_trefSetting = "<< _trefSetting << std::endl;

    //Initial coarse TREF vernier setting
    if (DiagSupportLib::GetCharParameter("TREFVal5nS", tmpUns))
    { _trefSetting5nS = tmpUns; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout << "_trefSetting5nS = " << _trefSetting5nS << std::endl; }

    int tmpInt = 0; 
    //cal frequency selection
    if (DiagSupportLib::GetCharParameter("FreqSel", tmpInt))
    { _freqSel = tmpInt; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout << "_freqSel = " << _freqSel << std::endl; }

    //terminal count value for finger card counter
    if (DiagSupportLib::GetCharParameter("TCalTermCount", tmpUns))
    { _TCalTermCount = tmpUns; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout<<"_TCalTermCount = "<< _TCalTermCount << std::endl; }

    double tmpFlt(0);
    if (DiagSupportLib::GetCharParameter("TrefSearchMaxVal", tmpFlt))
    { _trefSearchMaxVal = tmpFlt; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout<<"_trefSearchMaxVal = "<< _trefSearchMaxVal << std::endl; }
    

    DiagSupportLib::GetTaskLimits("TrefLimit", tmpUns, _trefMin, _trefMax, 0, 0, 0);
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    {
	std::cout<< " Tref tmpUns = " << tmpUns
		 << " _trefMin  = " << _trefMin
		 << " _trefMax  = " << _trefMax << std::endl;
    }

    DiagSupportLib::GetTaskLimits("Tref5psLimit", tmpUns, _tref5psMin, _tref5psMax, 0, 0, 0);
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    {
	std::cout << " Tref5ps tmpUns = " << tmpUns
		  << " _tref5psMin  = " << _tref5psMin
		  << " _tref5psMax  = " << _tref5psMax << std::endl;
     }

    DiagSupportLib::GetTaskLimits("TrefCombinedDeltaLimit", tmpUns, _trefCombinedDeltaMin, _trefCombinedDeltaMax, 0, 0, 0);
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { 
	std::cout << " TrefCombinedDelta tmpUns = " << tmpUns
		  << " _trefCombinedDeltaMin  = " << _trefCombinedDeltaMin
		  << " _trefCombinedDeltaMax  = " << _trefCombinedDeltaMax << std::endl;
    }

    DiagSupportLib::GetTaskLimits("ClkDivLimit", tmpUns, _clkDivMin, _clkDivMax, 0, 0, 0);
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { 
	std::cout << "CLKDIV tmpUns = " << tmpUns
		  << " _clkDivMin  = " << _clkDivMin
		  << " _clkDivMax  = " << _clkDivMax << std::endl;
    }

    DiagSupportLib::GetTaskLimits("ClkDivDeltaLimit", tmpUns, _clkDivDeltaMin, _clkDivDeltaMax, 0, 0, 0);
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    {
	std::cout << "CLKDIVDelta tmpUns = " << tmpUns
		  << " _clkDivDeltaMin  = " << _clkDivDeltaMin
		  << " _clkDivDeltaMax  = " << _clkDivDeltaMax << std::endl; }

    unsigned int exp = 0;
    unsigned int trefLoSearch = 0, trefHiSearch = 0;
    unsigned int tref5psLoSearch = 0, tref5psHiSearch = 0;

    if (DiagSupportLib::GetCharParameter("TrefLoSearch", exp))
    { trefLoSearch = exp; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)  //CLKDIV_CHAR_PARAMS_DEBUG)
    { std::cout << "trefLoSearch = " << trefLoSearch << std::endl; }

    if (DiagSupportLib::GetCharParameter("TrefHiSearch", exp))
    { trefHiSearch = exp; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout << "trefHiSearch= " << trefHiSearch << std::endl; }

    if (DiagSupportLib::GetCharParameter("Tref5psLoSearch", exp))
    { tref5psLoSearch =  exp; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout << "tref5psLoSearch = " << tref5psLoSearch << std::endl; }

    if (DiagSupportLib::GetCharParameter("Tref5psHiSearch", exp))
    { tref5psHiSearch = exp; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout << "tref5psHiSearch = " << tref5psHiSearch << std::endl; }

    if (DiagSupportLib::GetCharParameter("LinearSearchRange", exp))
    { _linearSearchRange= exp; }
    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout<<" _linearSearchRange= "<<_linearSearchRange<<std::endl; }

    _trefCombinedLoSearch= (trefLoSearch * TREF_SYNC_TO_CLK_LSB)  + tref5psLoSearch;
    _trefCombinedHiSearch= (trefHiSearch * TREF_SYNC_TO_CLK_LSB)  + tref5psHiSearch;

    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    {
	std::cout << "_trefCombinedLoSearch = " << _trefCombinedLoSearch << std::endl;
	std::cout << "_trefCombinedHiSearch = " << _trefCombinedHiSearch << std::endl;
    }

    //Set finger card reference
    MPTLevelsUtil::getInstance()->SetDriverLevels(iPins, MPTLevelsUtil::AN_IN, 1.5);

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //look for loadboard(s) and finger card(s)
    fingerMap.clear();
    const Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());
    for(Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr)
    {
	int slot = slotItr.getSlotId();
	int modNum = (slot < 32) ? 0 : 1;
	switch (modNum)
	{
	case 0:
	    if (lbMod0 == NULL)
		lbMod0 = Phx_digitalUtils::getMainStreet(0);

	    curLB = lbMod0;
	    break;
	case 1:
	    if (lbMod1 == NULL)
		lbMod1 = Phx_digitalUtils::getMainStreet(1);

	    curLB = lbMod1;
	    break;
	}

	if (curLB != NULL)
	{
	    if (fingerMap[slot] == NULL)
	    {
		fingerMap[slot] = MP1_TcalFB::instance(slot);
		if (fingerMap[slot] == NULL)
		{
		    printf ("Cannot find proper finger card for slot %d\n", slot);
		}
	    }
	}
	else
	{
	    printf("Cannot find LB for slot %d\n", slot);
	    return (DCVAPI::DIAGSTATUS_PASS);
	}
    }

    Cosmos::MicroSecDelay::wait(300000);   //0.3sec dly for the I2c communication to settle.

    //
    //Loop on all slots - setup HW
    //
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
 	int slot = slotItr.getSlotId();
 
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());  //Set reg to current resource

        if (fingerMap[slot] != NULL)
	{ reg.write(CAL_FB_CTL, CAL_FB_CTL_CON_FB3V3); } // turn on the finger card power

        selectTRefSource(reg, mptTrefSrc50);  //Select clkref50 var200  clock for TREF

        //Set coarse delay for Tref (5nS step)
        writeTrefVern(reg, mptVernTRefInt50, _trefSetting5nS);

        reg.write(CAL_LOAD_CTL, CAL_LOAD_CTL_CON_TCAL_LVL  |CAL_LOAD_CTL_CON_TCAL_LVL_WE);  //Connect External Dac to Tcal Lvl

        reg.write(CLKDIV_CTL, CLKDIV_CTL_VAR200_SYNC);  //Sync Tref

        //Set fine delay for Tref (5pS step)
        writeTrefVern(reg, mptVernTRefExt50, _trefSetting);

    }  //setup slot loop

    PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());

    DIGITAL.Connect(pins_Ml, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVref(pins_Ml, 1.5);
    DIGITAL.SetVih(pins_Ml, 3.0);
    DIGITAL.SetVil(pins_Ml, 0.0);
    DIGITAL.SetVoh(pins_Ml, 1.5);
    DIGITAL.SetVol(pins_Ml, 1.5);

    DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_PATTERN);

    std::string fileName = GetPatternFilePath("mpt","drivePipeMeas.pat");
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    SeqSetup(rsrc);

    PinGroupFilter filtGrpBy1(iPins, 1 );
    SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());

    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ )
    {
	if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
	{ std::cout << "init cal factors for slot " << (*slotItr).first << std::endl; }
	MptInitCalfactors((*slotItr).second, MPT_DriveCreep_Cal);
    }

    if (debugPrint() & DRIVE_PIPE_DEBUG_INFO)
    { std::cout << "loading pattern " << fileName << std::endl; }

    MP1SetPeriod::instance()->setCalibrationProgram(false);  //we WANT pipe align to run
    loader->load(fileName.c_str(), hwc, true);

    //
    //Loop on all slots - 
    //
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ )
    {
	rawSearchVals.clear();
//	allRawSearchVals.clear();

	int slot = (*slotItr).first;
	utl_IPinML thisSlotIPinMl =((*slotItr).second);
	utl_IPinMLIter pinIter(thisSlotIPinMl.Begin());
	int chNum = (*pinIter).GetBoardChannel();

	Core::Resource thisSlotRsrc(thisSlotIPinMl.GetFilteredTesterBusResource());
	Core::HWContext::ResourcePusher pushitForThisSlot(hwc, thisSlotRsrc);
	reg.setResource(hwc.getResource());

	bool fingerStat(false);
	if ((fingerMap[slot] != NULL) || simMode)
	{ fingerStat = true; }

	DCV::GenericDlog::DLog(FINGER_BOARD_TEST_ID, "Check Finger Board",  fingerStat,
			       TRUE , TRUE, U_BOOL, "", slot, 0);

	if (fingerStat)
	{
	    MPT_TCalFreqs freqObj;
	    freqList &calFrqs = freqObj.calFreqs();
	    LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(thisSlotRsrc.getInstrInfo()));
//	    calData.timing.driveCreepFactor.accessElement().setD(static_cast<double>(mp_START_EDGE_CREEP_FACTOR));  //init creep factor

	    int modChan, portNum;
	    unsigned pipeAlignData;

//BEGIN PIPELINE CAL INIT BLOCK
	    //loop through all ports for frequencies 1 - 3 and add 256 (the current
	    //default increment) to the pipeline cal value of the previous frequency.
	    //DO NOT TOUCH the 533MHz values!
	    //This is to allow for re-running of this section of cal
//NOTE: If we remove the code block below labled PIPELINE CAL ADJUST BLOCK
//we might be able to get rid of this block as well.

	    for (int tempFnum(1); tempFnum < 4; tempFnum++)
	    {
		for (PortRsrcIter portItr(thisSlotRsrc); !portItr.atEnd(); ++portItr)
		{
		    for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		    {
			m_slot = rItr.getSlotId();
			m_chan = rItr.getInstrRelativeId();

			if ((m_chan == 69) || (m_chan == 81))
			    continue;

			modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
			portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

			if (modChan == 10)
			{
			    pipeAlignData = calData.timing.pipeStageAlign.atxDataAlign.getElement()[tempFnum - 1][portNum].getI();
			    pipeAlignData += 256;
			    calData.timing.pipeStageAlign.atxDataAlign.accessElement()[tempFnum][portNum].setI(pipeAlignData);
			}
			else if (modChan == 0)
			{
			    pipeAlignData = calData.timing.pipeStageAlign.txDataAlign.getElement()[tempFnum - 1][portNum].getI();
			    pipeAlignData += 256;
			    calData.timing.pipeStageAlign.txDataAlign.accessElement()[tempFnum][portNum].setI(pipeAlignData);
			}
		    }  //resource iterator
		}  //port iterator
	    }  //frequency loop
//END PIPELINE CAL INIT BLOCK

            int file533BitShift(0);
            int file640BitShift(0);
            int hw533BitShift(0);
            int hw640BitShift(0);
            int bitShift533Diff(0);
            int bitShift640Diff(0);

	    //Loop over specified frequencies, running calibration for all ports at each frequency.
	    for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
	    {
		//1.875nS
		//1.5625nS
		//1.25nS
		//937.5pS
		double selPer = 0.0;

		if (_freqSel >= 0)
		{
		    if (_freqSel < 4)
		    {
			selPer = calFrqs[_freqSel].perVal;
			if ((*freqItr).second.perVal != selPer)
			{ continue; }
		    }
		}
		else
		    selPer = (*freqItr).second.perVal;

		_curFreqNum = (*freqItr).first;

		if (((_freqSel == -2) && (_curFreqNum > 3)) ||  //-2 = do all 4 frequencies
		    ((_freqSel == -1) && (_curFreqNum > 1)))    //-1 = do 533MHz & 640MHz ONLY
		    continue;

		if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
		{
		    cout << "selPer = " << selPer << endl;
		    cout << "Measuring driver pipeline for frequency " << _curFreqNum << endl;
		}

		int tryNum(0);
		_srchRetryCnt = tryNum;
		//LTXC::DCVAPI::DiagStatus srchStat(DCVAPI::DIAGSTATUS_PASS);

//		do
		{
		MP1SetPeriod::instance()->setCalibrationProgram(false);  //we WANT pipe align
		Core::HWContext::ResourcePusher pushIt(hwc, thisSlotRsrc);
		loader->abort(hwc);  //stop pattern
		Cosmos::MicroSecDelay::wait(5000);   //5 msSec sec Settling time for the pattern to stop
		
		if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
 		{
		    DCV::GenericDlog::DLog(12345, "Execute : halt after pattern abort.....",
					   0, 0, 0,
					   U_INT, "", slot, 0); // used to pause
		}

		Core::HWContext::ResourcePusher pushIt2(hwc, thisSlotRsrc);
		MP1DiagPatternLoader::instance()->setPeriod(hwc, (*freqItr).second.perVal);
		Cosmos::MicroSecDelay::wait(5000);   //5 mSec
reg.read(TGEN_MOON_TREF_CNT);  //synchronising read

		reg.write(TGEN_MOON_TREF_CNT, 0x1001D);  //300nS  __FIX_ME__ substitute 0x10000 with bit chart constant TGEN_MOON_TREF_CNT_ALT_SEL
//		reg.write(TGEN_MOON_TREF_CNT, 0x1000E);  //150nS
		Cosmos::MicroSecDelay::wait(5000);   //5 mSec
reg.read(TGEN_MOON_TREF_CNT);  //synchronising read

		if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
 		{
		    cout << "TGEN_MOON_REF50_CNT = 0x" << std::hex 
			 << ((reg.read(TGEN_MOON_REF50_CNT) & TGEN_MOON_REF50_CNT_CVAL) >> TGEN_MOON_REF50_CNT_CVAL_OFFSET)
			 << std::dec << endl;
		}

		reg.write(TGEN_CTL, (trefHiSearch << TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
		reg.write(TREF_CLK_DLY, tref5psHiSearch & TREF_CLK_DLY_VAL );
reg.read(TGEN_MOON_TREF_CNT);  //synchronising read

		if(debugPrint() & DRIVE_PIPE_REG_DUMP)
		{ readRegs(thisSlotRsrc); }

		if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
		{
		    DCV::GenericDlog::DLog(12345, "Execute : halt after setPeriod, before pattern start.....",
					   0, 0, 0,
					   U_INT, "", slot, 0); // used to pause
		}

		switch (_curFreqNum)
		{
		case 0:
		    _patSeqName = "pipeMeasSeq533";
 		    _curFreq = "533MHz";
		    break;
		case 1:
		    _patSeqName = "pipeMeasSeq640";
 		    _curFreq = "640MHz";
		    break;
		case 2:
		    _patSeqName = "pipeMeasSeq800";
 		    _curFreq = "800MHz";
		    break;
		case 3:
		    _patSeqName = "pipeMeasSeq1066";
 		    _curFreq = "1066MHz";
		    break;
		default:
		    _patSeqName = "NoPattern";
 		    _curFreq = "N/A MHz";
		}

		if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
		{ cout << "Running pattern sequence " << _patSeqName << endl; }

		loader->start(_patSeqName.c_str(), hwc, 0.0 /* 0=Don't wait for pattern to finish */, true /*doStartBurst*/);
		Cosmos::MicroSecDelay::wait(5000);   //5 msSec sec Settling time for the pattern to start

		if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
		{
		    DCV::GenericDlog::DLog(12345, "Execute : halt after pattern start.....",
					   0, 0, 0,
					   U_INT, "", slot, 0); // used to pause
		}

		if (tryNum == 0)
		{
		std::string dlogMsg = "Find drive with TREF @ " + _curFreq;
		DCV::GenericDlog::DLogSubtitle(dlogMsg.c_str());
		}

		//
		//Do the actual measurement
		//
		/*srchStat =*/ findDrive(thisSlotIPinMl, BINARY_SEARCH_TEST_ID);  //use TREF to find drive edge.
//		measDrivePipe(thisSlotIPinMl);

#if 0
		if ((srchStat != DCVAPI::DIAGSTATUS_PASS) &&  (debugPrint() & DRIVE_PIPE_SHOW_SEARCH_RETRIES))
		{
		    char tmpChar[1];
		    sprintf(tmpChar, "%d", tryNum);
		    std::string dlogMsg = ">>>>>Found bad TREF search value on try #";
		    dlogMsg += tmpChar;
		    dlogMsg += ", retrying....";
		    DCV::GenericDlog::DLogTestMessage(1, dlogMsg.c_str());  //">>>>>Found bad value on try #%d, retrying\n");
		}
#endif
		tryNum++;
		_srchRetryCnt++;
		}// while ((tryNum < 5) && (srchStat != DCVAPI::DIAGSTATUS_PASS));

		Core::HWContext::ResourcePusher pushitAfterMeas(hwc, thisSlotRsrc);
		reg.setResource(hwc.getResource());

                if (_curFreqNum == 0)
                {
                    //NOTE: The following line gets the calfile TX bit shift for channel 0 only.
                    //If we want to look at other pins then the this needs to be changed.
                    file533BitShift = calData.timing.bitCellVern0.tx.getElement()[0][0].getD(MP1::BITCELL_VERN0_UI);
		    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID, slot, chNum,
					   file533BitShift, 0, 0, 32,
					   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT, "533MHz TX bit shift from file");

                    hw533BitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
		    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 100, slot, chNum,
					   hw533BitShift, 0, 0, 32,
					   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT, "current 533MHz TX bit shift from HW");

                    //Compare the 640MHz TX bit shift stored in the file with the current TX bit shift
                    //in the HW (which is the result of the SetPeriod pipeline cal run at 640MHz).
                    //We want the mod4 difference so if the difference is > 4 simply do a mod4 on
                    //the value.  If the difference is < 0 we need to add 4 until it is >= 0.
                    bitShift533Diff = hw533BitShift - file533BitShift;
		    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 200, slot, chNum,
					   bitShift533Diff, 0, -32, 32,
					   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
					   "Original bitShift533Diff");

                    if (bitShift533Diff < 0)
                    {
                        do
                        {
                            bitShift533Diff += 4;
                        } while (bitShift533Diff < 0);
                    }
                    else
                    { bitShift533Diff = bitShift533Diff % 4; }

		    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 300, slot, chNum,
					   bitShift533Diff, 0, -3, 3,
					   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
					   "Modified bitShift533Diff");
                } //if _curFreqNum == 0, i.e. 533MHz
                else if (_curFreqNum == 1)
                {
                    //NOTE: The following line gets the calfile TX bit shift for channel 0 only.
                    //If we want to look at other pins then the this needs to be changed.
                    file640BitShift = calData.timing.bitCellVern0.tx.getElement()[1][0].getD(MP1::BITCELL_VERN0_UI);
		    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10000, slot, chNum,
					   file640BitShift, 0, 0, 32,
					   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
					   "640MHz TX bit shift from file");

                    hw640BitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
		    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10100, slot, chNum,
					   hw640BitShift, 0, 0, 32,
					   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
					   "current 640MHz TX bit shift from HW");

                    //Compare the 640MHz TX bit shift stored in the file with the current TX bit shift
                    //in the HW (which is the result of the SetPeriod pipeline cal run at 640MHz).
                    //We want the mod4 difference so if the difference is > 4 simply do a mod4 on
                    //the value.  If the difference is < 0 we need to add 4 until it is >= 0.
                    bitShift640Diff = hw640BitShift - file640BitShift;
		    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10200, slot, chNum,
					   bitShift640Diff, 0, -32, 32,
					   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
					   "Original bitShift640Diff");

                    if (bitShift640Diff < 0)
                    {
                        do
                        {
                            bitShift640Diff += 4;
                        } while (bitShift640Diff < 0);
                    }
                    else
                    { bitShift640Diff = bitShift640Diff % 4; }

		    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10300, slot, chNum,
					   bitShift640Diff, 0, -3, 3,
					   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
					   "Modified bitShift640Diff");
                }  //if _curFreqNum == 1, i.e. 640MHz
	    }  //frequency loop

	    //loop over all frequencies and compare TREF search results.
	    if (_freqSel < 0)
	    {
		double prevVal(0.0);
		double curVal(0.0);
		double diffPrev(0.0);
		int fNum(0);
		std::map<int, double>::iterator searchValsIter(rawSearchVals.begin());
		for (; searchValsIter != rawSearchVals.end(); ++searchValsIter)
		{
		    fNum = (*searchValsIter).first;
		    curVal = (*searchValsIter).second;

		    if ((_freqSel == -1) && (fNum > 1))
			continue;

		    if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
		    {
			cout << "Freq #" << fNum << " = " << curVal << "nS";
			if (fNum == 0)
			{ cout << endl; }
		    }

		    if (fNum == 1)  //if 640MHz
                    {
                        int bitShiftFreqDiff(bitShift640Diff - bitShift533Diff);
			DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10400, slot, chNum,
					       bitShiftFreqDiff, 0, -3, 3,
					       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
					       "Bit Shift Freq Diff");

                        //Mulitiply the bit shift difference by 1.5625 (bit cell width at 640MHz)
                        double bitShiftTweek(bitShiftFreqDiff * 1562.5);  //in pS
			DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10500, slot, chNum, 
					       bitShiftTweek, 0, 0, 6000.0,
					       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE,
					       "Bit Shift Freq Diff in pS", 3);

                        //NOTE: The 2.5nS is an empirically derived number of the default
			//offset between TREF and the TX data.  It is believed to be the
			//result of a multi-stage pipeline offset in the MPAT
			double const fudgeFactor = 2.5;
			diffPrev = ((prevVal - curVal) - fudgeFactor) * 1e3;  //difference in pS
			if (debugPrint() & DRIVE_PIPE_CALCS)
			{ cout << " Diff from previous (less " << fudgeFactor << " nS offset) = " << diffPrev << "pS" << endl; }
			DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10600, slot, chNum,
					       diffPrev, 0.0, -6000.0, 6000.0,
					       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE,
					       "Search difference 533MHz -> 640MHz in pS", 3);

			// SPR170585:  bit shift tweek moved outside of the if stmt, it should
			// be unconditional.
			diffPrev += bitShiftTweek;
			if (debugPrint() & DRIVE_PIPE_CALCS)
			{ cout << "modified diffPrev = " << diffPrev << endl; }
			DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10700, slot, chNum,
					       diffPrev, 0.0, -6000.0, 6000.0,
					       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE,
					       "Modified search difference 533MHz -> 640MHz in pS", 3);

			//obtain absolute difference
                        double absDiff(fabs(diffPrev));

			//if 640MHz and absolute difference > 150
			if ((fNum == 1) && (absDiff > 150))
			{
			    if (debugPrint() & DRIVE_PIPE_TREF_SEARCH_DEBUG)
			    { cout << "Updating drive creep factor and pipeline cal factors" << endl; }

                            //Find the number of 312.5pS steps we can exctract from the difference
                            //value and transfer this number to the TX creep factor.
                            double tmpVal(diffPrev);
                            double creepTic(312.5);   //312.5 is the 1.220703125pS LSB * 256
                            int ticCnt(0);
														// SPR170585:  handle both positive and negative
														// diffs.
                            while (fabs(tmpVal) > 150)  // 150 psec
                            {
                              if (tmpVal >= 0)
                                tmpVal -= creepTic;
                              else
                                tmpVal += creepTic;
                              ticCnt++;
                            };

 			    if (debugPrint() & DRIVE_PIPE_CALCS)
                            { cout << "Had to adjust drive creep " << ticCnt << " tics of " << creepTic << endl; }
			    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10800, slot, chNum,
						   ticCnt, 0, 0, 6,
						   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
						   "Drive creep tic count");

			    //Calculate drive creep factor and save to cal structure
			    unsigned int creepy (mp_START_EDGE_CREEP_FACTOR);

                            if (diffPrev > 0)
                            { creepy += ticCnt; }
                            else
                            { creepy -= ticCnt; }

			    calData.timing.driveCreepFactor.accessElement().setD(static_cast<double>(creepy));
			    if (debugPrint() & DRIVE_PIPE_CALCS)
			    { cout << "New drive creep factor = " << calData.timing.driveCreepFactor.getElement().getD() << endl; }
			    DCV::GenericDlog::DLog(BIT_SHIFT_TEST_ID + 10900,  slot, chNum,
						   calData.timing.driveCreepFactor.getElement().getD(),
						   0, mp_START_EDGE_CREEP_FACTOR - 8, mp_START_EDGE_CREEP_FACTOR + 8,
						   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT,
						   "Modified drive creep");

#if 0
//PIPELINE CAL ADJUST BLOCK
//NOTE: This code block was part of the original fix that was trying to make the 193 period test
//run properly (SPR 164809) by adjusting the TX creep and TX pipeline values.  It was found that
//doing this causes issues with running the timing smasher BUT.  Removed for now but keeping the
//code around for a bit in case we want to use this solution at a later date.

			    //loop through all ports for frequencies 1 - 3 and add 512 to the
			    //pipeline cal value of the previous frequency.  DO NOT TOUCH
			    //the 533MHz values!
			    for (int tempFnum(1); tempFnum < 4; tempFnum++)
			    {
				for (PortRsrcIter portItr(thisSlotRsrc); !portItr.atEnd(); ++portItr)
				{
				    for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
				    {
					m_slot = rItr.getSlotId();
					m_chan = rItr.getInstrRelativeId();

					if ((m_chan == 69) || (m_chan == 81))
					    continue;

					modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
					portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

					if (modChan == 10)
					{
					    //Update ATX values
					    pipeAlignData = calData.timing.pipeStageAlign.atxDataAlign.getElement()[tempFnum - 1][portNum].getI();
					    pipeAlignData += 512;
					    calData.timing.pipeStageAlign.atxDataAlign.accessElement()[tempFnum][portNum].setI(pipeAlignData);
					}
					else if (modChan == 0)
					{
					    //Update TX values
					    pipeAlignData = calData.timing.pipeStageAlign.txDataAlign.getElement()[tempFnum - 1][portNum].getI();
					    pipeAlignData += 512;
					    calData.timing.pipeStageAlign.txDataAlign.accessElement()[tempFnum][portNum].setI(pipeAlignData);
					}
				    }  //resource iterator
				}  //port iterator
			    }  //frequency loop
#endif
			}  //if 640MHz && diffPrev > 150e-12
		    }  //if fNum == 1, i.e. 640MHz

		    prevVal = curVal;

		}  //iterate over search vals

#if 0
//
//OLDE DEBUG code - delete?
//
		if (_freqSel < 0)
		{

//		    DCV::GenericDlog::DLog(RAW_SEARCH_TEST_ID + (_curFreqNum * 10000), dlogMsg,
//					   clk5nSDly, _trefMin, _trefMax,
//					   U_INT, "", slot, chNum);

                    //__FIX_ME__ Convert to use datalogger
		    printf("              533MHz    640MHz");
		    if (_freqSel == -2)
                    { printf("    800MHz    1066MHZ\n"); }
		    printf("\nPort  ");

		    std::map<int, std::map<int, double>>::iterator allRawSearchValsIter(allRawSearchVals.begin());
		    for (; allRawSearchValsIter != allRawSearchVals.end(); ++allRawSearchValsIter)
		    {
			int portNum((*allRawSearchValsIter).first);
			if (portNum > 0)
                        { printf("      "); }
			printf("%2d      ", (*allRawSearchValsIter).first);
			std::map<int, double>::iterator searchValsIter((*allRawSearchValsIter).second.begin());

			for (; searchValsIter != (*allRawSearchValsIter).second.end(); ++searchValsIter)
			{
			    if ((_freqSel == -1) && ((*searchValsIter).first > 1))
                                continue;
			    printf("%7.4f   ", (*searchValsIter).second);
			}
			printf("\n");
		    }
		    printf("\n");

                    //__FIX_ME__ Convert to use datalogger and / or make debug prints
		    printf("              533MHz      640MHz");
		    if (_freqSel == -2)
                    { printf("      800MHz      1066MHZ\n"); }
		    printf("\nPort  ");

		    allRawSearchValsIter = allRawSearchVals.begin();
		    for (; allRawSearchValsIter != allRawSearchVals.end(); ++allRawSearchValsIter)
		    {
			int portNum((*allRawSearchValsIter).first);
			if (portNum > 0)
			    printf("      ");
			printf("%2d      ", (*allRawSearchValsIter).first);

			std::map<int, double>::iterator searchValsIter((*allRawSearchValsIter).second.begin());

			double prevVal(0);
			for (; searchValsIter != (*allRawSearchValsIter).second.end(); ++searchValsIter)
			{
			    if ((_freqSel == -1) && ((*searchValsIter).first > 1))
				 continue;

                            //__FIX_ME__ Convert to use datalogger
			    if ((*searchValsIter).first == 0)  //freqNum
			    { printf("%7.4fnS   ", (*searchValsIter).second); }
			    else
                              { printf("%6.2fpS   ", ((prevVal - (*searchValsIter).second) - 2.5) * 1000); }

			    prevVal = (*searchValsIter).second;
			}
			printf("\n");
		    }
		} //if _freqSel < 0
#endif
	    }  //if _freqSel == -1

	}  //if fingerStat

    }  //slot iterator

    // The real determination of status is done in class DCVBase.  The value
    // returned here can be either pass or fail (but, not abort or incomplete).
    return (DCVAPI::DIAGSTATUS_PASS);

}  //MPT_DrivePipeMeas::Execute

void MPT_DrivePipeMeas::TaskCleanup(const utl_IPinML& iPins)
{
    MP1SetPeriod::instance()->setCalibrationProgram(false);

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    //Loop on all slots - turn off fingerboard power
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());  //Set reg to current resource
	reg.write(CAL_FB_CTL, CAL_FB_CTL_CON_FB3V3_RESET); // turn Off the finger card power
    }

    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    loader->abort(hwc);
    loader->unload(hwc);

    PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
    DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);
    DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_OFF);
    DIGITAL.Disconnect(pins_Ml, DIGITAL_DCL_TO_DUT);

}  //MPT_DrivePipeMeas::TaskCleanup
