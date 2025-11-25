//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//             Implementation of MPT pipe stage calibration.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>
#include "instruments/mpt/cal/MPT_PipeStageAlign.h"  //class definition.

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "genericDlog.h"              // for GenericDlog::
#include "instruments/mpt/cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry

#include "instruments/mpt/common/MPT_CalfileTask.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "dcvFindLib.h"
#include "MPT_TCalCommon.h"  //for MPT_TCalFreqs

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {

    int freqSel_var;
    unsigned int pipePhase_HLimit_var;
    unsigned int pipePhase_LLimit_var;
    unsigned int pipeData_HLimit_var;
    unsigned int pipeData_LLimit_var;
    unsigned int pipePhase_TxSearchStart_var;
    unsigned int pipePhase_RxT0CM_var;

    bool charSearch_var;
    int charSearchType_var;
    unsigned int charSearchTxStart_var;
    unsigned int charSearchTxStop_var;
    unsigned int charSearchTxStep_var;
    unsigned int charSearchRxStart_var;
    unsigned int charSearchRxStop_var;
    unsigned int charSearchRxStep_var;

    const int PIPE_STAGE_PHASE_TID = 0;
    const int PIPE_STAGE_DATA_TID = 10000;

    const int _atxTidInc = 1000;

    const int PHASE_INIT_FAIL_CNT_TID = 0;
    const int PHASE_PORT_SRCH_INIT_FAIL_CNT_TID = 20;
    const int PHASE_RECHECK_INIT_FAIL_TID = 40;
    const int PHASE_PORT_SRCH_RECK_INIT_FAIL_CNT_TID = 60;
    const int PHASE_PORT_SRCH_RECK_FAIL_CNT_TID = 100;
    const int PHASE_PORT_SRCH_CLK_DLY_FINAL_TID = 110;
    const int PHASE_PORT_SRCH_INIT_SPREAD = 120;
    const int PHASE_PORT_SRCH_SPREAD = 130;
    const int PHASE_INIT_CLOCK_DELAY = 200;

    const int PHASE_CHECK_STATE_TID = 300;

    const int PHASE_CLK_DLY_FINAL_TID = 400;

    const int DATA_INIT_FAIL_CNT_TID = 600;
    const int DATA_RECHECK_FAIL_TID = 700;
    const int DATA_CLK_DLY_FINAL_TID = 800;
    const int DATA_FINAL_TID = 900;

    const unsigned PIPE_STAGE_PHASE_DEBUG          = 0x1;
    const unsigned PIPE_STAGE_PHASE_SEARCH_DEBUG   = 0x2;
    const unsigned PIPE_STAGE_PHASE_SEARCH_DEBUG2  = 0x4;

    const unsigned PIPE_STAGE_DATA_DEBUG          = 0x10;
    const unsigned PIPE_STAGE_DATA_SEARCH_DEBUG   = 0x20;
    const unsigned PIPE_STAGE_DATA_SEARCH_DEBUG2  = 0x40;

    const unsigned PIPE_STAGE_PINS = 0x8000;

    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

    utl_IPinML slotAllPins;

    const unsigned MAX_FAIL_CNT = 1024;
    const unsigned HALF_FAIL_CNT = MAX_FAIL_CNT / 2;

    double _halfUI = 0;
    std::map <int, double> _txCkLsbs;
    std::map <int, double> _atxCkLsbs;

    typedef std::map <int, signed int> ckStartVals;
    std::map <int, ckStartVals> _txCkStartVals;  //per port
    std::map <int, ckStartVals> _atxCkStartVals;  //per port
    typedef ckStartVals::iterator ckStartValsItr;

    signed int _init_TX_CLK_DLY_OS;
    int _curFreqNum;

    MP1SetPeriod *setPerObj(MP1SetPeriod::instance());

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
    }

    void loadPat(const utl_IPinML& iPins)
    {
	Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

	std::string fileName = GetPatternFilePath("mpt","pipeAlign.pat");
	Core::Resource rsrcs;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, slotRsrc);

	SeqSetup(slotRsrc);
	MP1SetPeriod::instance()->setCalibrationProgram(true);
//	loader->load(fileName.c_str(), hwc, true);
    }

    void startPat(LTXC::Core::HWContext &hwc, char const *seqName)
    {
	//    printf(" MPT_CompAlign::startPat - starting pattern %s\n", seqName);
	Core::Resource rsrc(hwc.getResource());
	Core::Register  &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
	    reg.setResource(*rItr);

	    reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

	    // Halt the CPU and turn off AUX_MEM, clear the error bits
	    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
	    //	reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
	    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
	    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
		      VGEN_CSR_AUX_MEM_LB_WE |
		      VGEN_CSR_AUX_MEM_LEN_WE);

	    //Set up FAIL capture
	    reg.write(CGEN_INPUT_FILT_CSR,

		      CGEN_INPUT_FILT_CSR_QUAL_WE                |
		      0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // FC disabled
		      2 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC mode set by sequencer
		      CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
		      2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
		      1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

	    reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
	    reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);

	    reg.write(CSC_DATA_PTR, 0);
	    reg.write(CGEN_DATA_LEN, 2720);  // limit how many vectors to capture
	}

	Core::SegmentRsrcIter rItr(rsrc);
	Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	//                          timeout, doStartBurst
	loader->start(seqName, hwc, 0,     true);
    }

};

// ================================================================
MPT_PipeStageAlign::MPT_PipeStageAlign()
{
    debugEnable = false;
}

void MPT_PipeStageAlign::setupFailMask(LTXC::Core::Register &reg, int chNum)
{
    if ((chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1) == 10)
 	setMpatFailCntPins(reg, 0x400);
    else
 	setMpatFailCntPins(reg, 0x1);
}

void MPT_PipeStageAlign::charAllPorts(const Core::Resource rsrc, unsigned int searchReg)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

//    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	printf("MPT_PipeStageAlign::charAllPorts\n");

//    char dlogMsg[128];
    //unsigned testID;

    signed int MAX_CLK_DLY_SIZE = charSearchTxStop_var - charSearchTxStart_var;
    signed int MAX_RXCLK_DLY = 780;  //952.1484374pS  just under 1UI at 1066MHz

    //one pin worth of data
    typedef std::vector<signed int> FCnts;
    FCnts failCnts;
    typedef FCnts::iterator FCntsItr;
    failCnts.resize(MAX_CLK_DLY_SIZE);

    //store data per-pin
    typedef std::map<int, std::vector<signed int> > APins;
    APins allPins;
    typedef APins::iterator APinsItr;

    //store fail counts per freq
    typedef std::map<int, FCnts> FCFreqs;
    typedef FCFreqs::iterator FCFreqsItr;

    //store data [pin_num][freq_num][pin_dat]
    typedef std::map<int, std::map<int, FCnts> > AFreqs;
    typedef AFreqs::iterator AFreqsPinItr;
    AFreqs allFreqs;

    //store data [pin_num][RXCK_dly][pin_dat]
    typedef std::map<int, std::map<int, FCnts> > ARXDlys;
    typedef ARXDlys::iterator ARXDlysDatItr;
    ARXDlys allRxDlys;

    if (searchReg == TX_CLK_DIV_OS)
    {
	MPT_TCalFreqs freqObj;
	freqList &calFrqs = freqObj.calFreqs();
	//Loop over specified frequencies, running calibration for all ports at each frequency.
	for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
	{
	    //1.875nS
	    //1.5625nS
	    //1.25nS
	    //937.5pS
	    //      double selPer =  (*freqItr).second.perVal;
	    int freqNum = (*freqItr).first;
	    if (freqNum == 0)
	    {
		PortRsrcIter tmpItr(rsrc);
		printf("Characterizing slot %d\n", tmpItr.getSlotId());
	    }
	    char dlogMsg[128];
	    snprintf(dlogMsg, sizeof(dlogMsg), "Characterizing pipe phase at %s, (%fnS period)", (*freqItr).second.freqName.c_str(), (*freqItr).second.perVal * 1e9);
	    GenericDlog::DLogSubtitle(dlogMsg);

	    Core::HWContext::ResourcePusher freqPush(hwc, rsrc);
	    MP1SetPeriod::instance()->setCalibrationProgram(true);
	    MP1DiagPatternLoader::instance()->setPeriod(hwc, (*freqItr).second.perVal);
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(1000); }  //1mS


	    printf("     ");
	    for (signed int clkDlyVal = charSearchTxStart_var; clkDlyVal < charSearchTxStop_var; clkDlyVal++)
		printf(" %-4d ", clkDlyVal);
	    printf("\n");

	    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	    {
		//	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

		for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		{
		    m_slot = rItr.getSlotId();
		    m_chan = rItr.getInstrRelativeId();

		    if ((m_chan == 69) || (m_chan == 81))
			continue;

		    printf("CH %2d ", m_chan);
		    //	    snprintf(dlogMsg, sizeof(dlogMsg), "Characterizting channel %d", m_chan);
		    //	    GenericDlog::DLogSubtitle(dlogMsg);

		    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		    //	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

		    //Select pins to count transitions on
		    /*if (modChan == 10)
			testID = _atxTidInc;
		    else
			testID = 0;*/

		    reg.setResource(*rItr);  //Set reg to current resource

		    setupFailMask(reg, modChan);

		    failCnts.clear();
		    failCnts.resize(MAX_CLK_DLY_SIZE);
		    allPins[m_chan].resize(MAX_CLK_DLY_SIZE);
		    allFreqs[m_chan][freqNum].resize(MAX_CLK_DLY_SIZE);

		    //get current delay value set by initialFailRead
		    for (signed int clkDlyVal = charSearchTxStart_var; clkDlyVal < charSearchTxStop_var; clkDlyVal++)
		    {
			reg.write(searchReg, (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

			startMpatFailCnt(reg);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

			//signed int initFailCnt;
			failCnts[clkDlyVal] = readMpatFailCnt(reg, 0);
			allPins[m_chan][clkDlyVal] = failCnts[clkDlyVal];
			allFreqs[m_chan][freqNum][clkDlyVal] = failCnts[clkDlyVal];

			/*if (clkDlyVal == 0)
			    initFailCnt = failCnts[clkDlyVal];*/

			if (debugPrint() & PIPE_STAGE_PHASE_SEARCH_DEBUG)
			    ;

			//		printf(" %3d ", failCnts[clkDlyVal]);
		    }
		    //	    printf("\n");

		    for (FCntsItr failsItr(failCnts.begin()); failsItr != failCnts.end(); failsItr++)
		    {
			if ((*failsItr) == 0)
			    printf(" 0    ");
			else if ((*failsItr) == MAX_FAIL_CNT)
			    printf(" X    ");
			else
			    printf(" %-4d ", (*failsItr));
		    }
		    printf("\n");
		}
	    }


	    for (int tmpCnt = charSearchTxStart_var; tmpCnt < charSearchTxStop_var; tmpCnt++)
	    {
		if (tmpCnt == 0)
		    printf("    ");
		if ((tmpCnt == 0) || ((tmpCnt % 10) == 0))
		    printf("|");
		else
		    printf(" ");
	    }
	    printf("\n");

	    for (APinsItr allPinsItr(allPins.begin()); allPinsItr != allPins.end(); allPinsItr++)
	    {
		printf("%2d  ", (*allPinsItr).first);
		for (FCntsItr failsItr((*allPinsItr).second.begin()); failsItr != (*allPinsItr).second.end(); failsItr++)
		{
		    if ((*failsItr) == 0)
			printf(" ");
		    else if ((*failsItr) == MAX_FAIL_CNT)
			printf("X");
		    else if ((*failsItr) > HALF_FAIL_CNT)
			printf("+");
		    else if ((*failsItr) < HALF_FAIL_CNT)
			printf("-");
		}
		printf("\n");
	    }
	    printf("\n");
	}  //freq loop

	//AFreqs data is [pin_num][freq_num][pin_dat]
	for (AFreqsPinItr afPinItr(allFreqs.begin()); afPinItr != allFreqs.end(); afPinItr++)
	{
	    printf("Channel = %d\n", (*afPinItr).first);
	    for (int tmpCnt = charSearchTxStart_var; tmpCnt < charSearchTxStop_var; tmpCnt++)
	    {
		if (tmpCnt == 0)
		    printf("          ");
		if ((tmpCnt == 0) || ((tmpCnt % 10) == 0))
		    printf("|");
		else
		    printf(" ");
	    }
	    printf("\n");

	    for (FCFreqsItr fcFreqsItr((*afPinItr).second.begin()); fcFreqsItr != (*afPinItr).second.end(); fcFreqsItr++)
	    {
		printf("FreqNum %d  ", (*fcFreqsItr).first);
		for (FCntsItr failsItr((*fcFreqsItr).second.begin()); failsItr != (*fcFreqsItr).second.end(); failsItr++)
		{
		    if ((*failsItr) == 0)
			printf(" ");
		    else if ((*failsItr) == MAX_FAIL_CNT)
			printf("X");
		    else if ((*failsItr) > HALF_FAIL_CNT)
			printf("+");
		    else if ((*failsItr) < HALF_FAIL_CNT)
			printf("-");
		}
		printf("\n");
	    }
	    printf("\n");
	}  //AFreqsPinItr loop
    }  //searchReg = TX_CLK_DIV_OS
    else if (searchReg == RX_T0_OFFSET_CM)
    {
	PortRsrcIter tmpItr(rsrc);
	printf("Characterizing slot %d\n", tmpItr.getSlotId());

	char dlogMsg[128];
//	    snprintf(dlogMsg, sizeof(dlogMsg), "Characterizing pipe phase at %s, (%fnS period)", (*freqItr).second.freqName.c_str(), (*freqItr).second.perVal * 1e9);
//	    GenericDlog::DLogSubtitle(dlogMsg);

	Core::HWContext::ResourcePusher freqPush(hwc, rsrc);
	MP1SetPeriod::instance()->setCalibrationProgram(true);
//	MP1DiagPatternLoader::instance()->setPeriod(hwc, 1.875e-9);  //(*freqItr).second.perVal);
	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

	for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	{
	    //	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	    for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	    {
		m_slot = rItr.getSlotId();
		m_chan = rItr.getInstrRelativeId();

		if ((m_chan == 69) || (m_chan == 81))
		    continue;

		printf("CH %2d \n", m_chan);
		//	    snprintf(dlogMsg, sizeof(dlogMsg), "Characterizting channel %d", m_chan);
		//	    GenericDlog::DLogSubtitle(dlogMsg);

		int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		//	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

		//Select pins to count transitions on
		/*if (modChan == 10)
		    testID = _atxTidInc;
		else
		    testID = 0;*/

		reg.setResource(*rItr);  //Set reg to current resource

		setupFailMask(reg, modChan);

		//		    failCnts.clear();
		//		    failCnts.resize(MAX_RX_CLK_DLY);
		//		    allPins[m_chan].resize(MAX_RX_CLK_DLY);
		//		    allFreqs[m_chan][freqNum].resize(MAX_RX_CLK_DLY);

		for (signed int rxClkDlyVal = 0; rxClkDlyVal < MAX_RXCLK_DLY; rxClkDlyVal += 4)
		{
		    printf("RXCK dly %3d:   ", rxClkDlyVal);

		    allRxDlys[m_chan][rxClkDlyVal].resize(MAX_CLK_DLY_SIZE);

		    reg.write(RX_T0_OFFSET_CM, (rxClkDlyVal << RX_T0_OFFSET_CM_VAL_OFFSET) & RX_T0_OFFSET_CM_VAL);
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(1000); }  //1mS
		    for (signed int clkDlyVal = charSearchTxStart_var; clkDlyVal < charSearchTxStop_var; clkDlyVal++)
		    {
			reg.write(TX_CLK_DIV_OS, (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

			startMpatFailCnt(reg);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

			allRxDlys[m_chan][rxClkDlyVal][clkDlyVal] = readMpatFailCnt(reg, 0);

			if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
			{
			    snprintf(dlogMsg, sizeof(dlogMsg), "charAllPorts : Fail count = %d at RX_T0_OFFSET_CM of %d, TX_CLK_DIV_OS of %d", allRxDlys[m_chan][rxClkDlyVal][clkDlyVal], clkDlyVal, MAX_RXCLK_DLY);
			    DCV::GenericDlog::DLog(clkDlyVal,
						   m_slot, m_chan,
						   allRxDlys[m_chan][rxClkDlyVal][clkDlyVal],  //value
						   1024,      //expected
						   0,      //loLimit
						   1024,      //hiLimit
						   DCV::DLOG_SCALE_NONE,
						   DCV::DLOG_UNIT_INT,   //HEX16,
						   dlogMsg, 0);
			}

			printf(" %-4d ", allRxDlys[m_chan][rxClkDlyVal][clkDlyVal]);

		    }  //txck dly loop

		    printf("\n");

		}  //rxck dly loop
	    }  //pin loop
	}  //port loop

	//allRxDlys data is [pin_num][RXCK_dly][pin_dat]

	ARXDlys rxSortDat;
	//copy allRxDlys data into rxSortDat so it is [RXCK_dly][pin_num][pin_dat]

	for (ARXDlysDatItr allRxItr(allRxDlys.begin()); allRxItr != allRxDlys.end(); allRxItr++)
	{
	    for (FCFreqsItr fcFreqsItr((*allRxItr).second.begin()); fcFreqsItr != (*allRxItr).second.end(); fcFreqsItr++)
	    {
//		for (FCntsItr failsItr((*fcFreqsItr).second.begin()); failsItr != (*fcFreqsItr).second.end(); failsItr++)
		{
		    rxSortDat[(*fcFreqsItr).first][(*allRxItr).first] = (*fcFreqsItr).second;
		}
	    }
	}

	for (ARXDlysDatItr allRxItr(rxSortDat.begin()); allRxItr != rxSortDat.end(); allRxItr++)
	{
	    printf("RX DLY = %d\n", (*allRxItr).first);
#if 0
	    for (int tmpCnt = charSearchTxStart_var; tmpCnt < charSearchTxStop_var; tmpCnt++)
	    {
		if (tmpCnt == 0)
		    printf("          ");
		if ((tmpCnt == 0) || ((tmpCnt % 10) == 0))
		    printf("|");
		else
		    printf(" ");
	    }
	    printf("\n");
#endif

	    for (FCFreqsItr fcFreqsItr((*allRxItr).second.begin()); fcFreqsItr != (*allRxItr).second.end(); fcFreqsItr++)
	    {
		printf("CH %2d  ", (*fcFreqsItr).first);
		for (FCntsItr failsItr((*fcFreqsItr).second.begin()); failsItr != (*fcFreqsItr).second.end(); failsItr++)
		{
		    if ((*failsItr) == 0)
			printf(" ");
		    else if ((*failsItr) == MAX_FAIL_CNT)
			printf("X");
		    else if ((*failsItr) > HALF_FAIL_CNT)
			printf("+");
		    else if ((*failsItr) < HALF_FAIL_CNT)
			printf("-");
		}

		printf("\n");

	    }
	}  //AFreqsPinItr loop

    }  //searchReg = RX_T0_OFFSET_PE
}  //MPT_PipeStageAlign::charAllPorts


//MPT_PipeStageAlign::initFailRead
//
//This function assumes that the TX_CLK_DIV_OS registers have
//already been programmed.
//
void MPT_PipeStageAlign::initFailRead(const Core::Resource rsrc,
				      std::map<int, bool> &txStat,
				      std::map<int, bool> &atxStat,
				      bool portSrch)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	printf("MPT_PipeStageAlign::initFailRead\n");

    char dlogMsg[128];

    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
//	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	{
	    unsigned testIDBase = _curFreqNum * 100000;
	    unsigned testID;

	    m_slot = rItr.getSlotId();
	    m_chan = rItr.getInstrRelativeId();

	    if ((m_chan == 69) || (m_chan == 81))
		continue;

	    reg.setResource(*rItr);  //Set reg to current resource

	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    signed int clkDlyVal = (reg.read(TX_CLK_DIV_OS) & TX_CLK_DIV_OS_VAL) >> TX_CLK_DIV_OS_VAL_OFFSET;
	    signed int failCnt, initFailCnt;
	    double ckLSB;
	    if (modChan == 10)
		ckLSB = _atxCkLsbs[portNum];
	    else
		ckLSB = _txCkLsbs[portNum];

	    int halfUI_Inc = int(_halfUI / ckLSB);

	    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	    {
		printf("initialFailRead : _halfUI = %fpS, ckLSB = %fpS\n", _halfUI * 1e12, ckLSB* 1e12);
		printf("initialFailRead : halfUI_Inc = %d\n", halfUI_Inc);
	    }

	    if (modChan == 10)
	    {
		testIDBase += _atxTidInc;
		atxStat[portNum] = false;
	    }
	    else
	    {
		txStat[portNum] = false;
	    }

	    bool pinOK = false;

	    setupFailMask(reg, modChan);
	    startMpatFailCnt(reg);
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(1000); }  //1mS

 	    failCnt = initFailCnt = readMpatFailCnt(reg, 0);

	    if (debugPrint() & PIPE_STAGE_PHASE_SEARCH_DEBUG)
	    {
		if (portSrch)
		    testID = PHASE_PORT_SRCH_INIT_FAIL_CNT_TID;
		else
		    testID = PHASE_INIT_FAIL_CNT_TID;

		snprintf(dlogMsg, sizeof(dlogMsg), "initialFailRead : Initial fail count = %d at TXCK delay of %d",initFailCnt, clkDlyVal );
		DCV::GenericDlog::DLog(testIDBase + testID,
				       m_slot, m_chan,
				       initFailCnt,  //value
				       1024,      //expected
				       0,      //loLimit
				       1024,      //hiLimit
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }

	    int tryNum = 0;
	    unsigned wrVal = 0;
	    //if initial count is 0 then mark the pin as good
	    if (initFailCnt == 0)
	    {
		pinOK = true;
	    }  //initial count is 0
	    //if initial count is 1 then
	    //1) Add 1/8 bit cell to the delay until we have a solid 0
	    //2) Add one more 1/8 bit cell to ensure were in a stable 0 zone
	    else if (initFailCnt == MAX_FAIL_CNT)
	    {
		reg.setResource(*rItr);  //Set reg to current resource

		tryNum = 0;
		do
		{
		    clkDlyVal += (halfUI_Inc / 4);
		    wrVal = (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
		    reg.write(TX_CLK_DIV_OS, wrVal);
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(1000); }  //1mS

		    startMpatFailCnt(reg);
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(1000); }  //1mS

		    failCnt = readMpatFailCnt(reg, 0);

		    if (failCnt != 0)
		    {
			tryNum++;
		    }
		} while ((failCnt != 0) && (tryNum < 8));

		if (failCnt == 0)
		{
		    clkDlyVal += (halfUI_Inc / 4);
		    wrVal = (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
		    reg.write(TX_CLK_DIV_OS, wrVal);

		    if (debugPrint() & PIPE_STAGE_PHASE_SEARCH_DEBUG)
		    {
			snprintf(dlogMsg, sizeof(dlogMsg), "initialFailRead : Check for stable 0 after partial %d/8 UI increment (clock delay = %d)", tryNum + 1, clkDlyVal);
			if (portSrch)
			    testID = PHASE_PORT_SRCH_RECK_INIT_FAIL_CNT_TID;
			else
			    testID = PHASE_RECHECK_INIT_FAIL_TID;

			DCV::GenericDlog::DLog(testIDBase + testID,
					       m_slot, m_chan,
					       failCnt,  //value
					       0,      //expected
					       0,      //loLimit
					       0,      //hiLimit
					       DCV::DLOG_SCALE_NONE,
					       DCV::DLOG_UNIT_INT,   //HEX16,
					       dlogMsg, 0);
		    }

 		    pinOK = true;
		}
		else
		{
		    if (portSrch)
			testID = PHASE_PORT_SRCH_RECK_INIT_FAIL_CNT_TID;
		    else
			testID = PHASE_RECHECK_INIT_FAIL_TID;

		    snprintf(dlogMsg, sizeof(dlogMsg), "initialFailRead : Unable to find 0 fail region");
		    DCV::GenericDlog::DLog(testIDBase + testID,
					   m_slot, m_chan,
					   0,  //value
					   1,      //expected
					   1,      //loLimit
					   1,      //hiLimit
					   DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_INT,   //HEX16,
					   dlogMsg, 0);
		    continue;
		}
	    }  //if initFailCnt == MAX_FAIL_CNT
	    else
	    {
		//Meta-stable point found.  Do the following:
		//1)  Add 1/4 UI to clock delay.
		//2)  If a solid 1 is found, we're good

		reg.setResource(*rItr);  //Set reg to current resource

		clkDlyVal += (halfUI_Inc / 2);  //Add 1/4 UI
		wrVal = (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
		reg.write(TX_CLK_DIV_OS, wrVal);
		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

		startMpatFailCnt(reg);
		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

		failCnt = initFailCnt = readMpatFailCnt(reg, 0);

		if ((failCnt == 0) || (failCnt == MAX_FAIL_CNT))
		{ pinOK = true; }

		if (portSrch)
		    testID = PHASE_PORT_SRCH_RECK_INIT_FAIL_CNT_TID;
		else
		    testID = PHASE_RECHECK_INIT_FAIL_TID;

		if (failCnt == MAX_FAIL_CNT)
		{
		    if (debugPrint() & PIPE_STAGE_PHASE_SEARCH_DEBUG)
		    {
			snprintf(dlogMsg, sizeof(dlogMsg), "initialFailRead : Check for stable 1 after 1/4 UI increment");
			DCV::GenericDlog::DLog(testIDBase + testID,
					       m_slot, m_chan,
					       failCnt,  //value
					       MAX_FAIL_CNT,      //expected
					       MAX_FAIL_CNT,      //loLimit
					       MAX_FAIL_CNT,      //hiLimit
					       DCV::DLOG_SCALE_NONE,
					       DCV::DLOG_UNIT_INT,   //HEX16,
					       dlogMsg, 0);
		    }
		}
		else if (failCnt == 0)
		{

		    snprintf(dlogMsg, sizeof(dlogMsg), "initialFailRead : Check for stable 0 after 1/4 UI increment");
		    DCV::GenericDlog::DLog(testIDBase + testID,
					   m_slot, m_chan,
					   failCnt,  //value
					   0,      //expected
					   0,      //loLimit
					   0,      //hiLimit
					   DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_INT,   //HEX16,
					   dlogMsg, 0);
		}

		else
		{
		    snprintf(dlogMsg, sizeof(dlogMsg), "initialFailRead : Didn't find steady state in initial meta-stabililty test");
		    DCV::GenericDlog::DLog(testIDBase + testID,
					   m_slot, m_chan,
					   0,  //value
					   1,      //expected
					   1,      //loLimit
					   1,      //hiLimit
					   DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_INT,   //HEX16,
					   dlogMsg, 0);
		}
	    }  //if metastable found

	    if (modChan == 10)
		atxStat[portNum] = pinOK;
	    else
		txStat[portNum] = pinOK;
	}  //pin loop
    }  //port loop
}  //initialFailRead

void MPT_PipeStageAlign::searchAllPorts(const Core::Resource rsrc, unsigned int searchReg,
					std::map<int, signed int> &txVals,
					std::map<int, signed int> &atxVals)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	printf("MPT_PipeStageAlign::searchAllPorts\n");

    char dlogMsg[128];

    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
//	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	{
	    m_slot = rItr.getSlotId();
	    m_chan = rItr.getInstrRelativeId();

	    if ((m_chan == 69) || (m_chan == 81))
		continue;

	    unsigned testID = _curFreqNum * 100000;

	    reg.setResource(*rItr);  //Set reg to current resource

	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	    //Select pins to count transitions on
	    if (modChan == 10)
		testID += _atxTidInc;

	    setupFailMask(reg, modChan);

	    //get current delay value set by initialFailRead
	    signed int clkDlyVal = (reg.read(TX_CLK_DIV_OS) & TX_CLK_DIV_OS_VAL) >> TX_CLK_DIV_OS_VAL_OFFSET;
 	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(1000); }  //1mS

	    startMpatFailCnt(reg);
 	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(1000); }  //1mS

	    signed int failCnt, initFailCnt;
	    failCnt = initFailCnt = readMpatFailCnt(reg, 0);
	    if (debugPrint() & PIPE_STAGE_PHASE_SEARCH_DEBUG)
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "searchAllPorts : Initial fail count = %d at TXCK delay of %d",initFailCnt, clkDlyVal );
		DCV::GenericDlog::DLog(testID + PHASE_PORT_SRCH_RECK_FAIL_CNT_TID,
				       m_slot, m_chan,
				       initFailCnt,  //value
				       0, //1024,      //expected
				       0,      //loLimit
				       0, //1024,      //hiLimit
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_INT,   //HEX16,
				       dlogMsg, 0);
	    }
	    int tryNum = 0;
	    unsigned wrVal = 0;
	    bool transFound = false;
	    bool outOfRange = false;
//	    int clkDlyInc = (initFailCnt == 0) ? 1 : -1;
	    int clkDlyInc = (initFailCnt <= HALF_FAIL_CNT) ? 1 : -1;
	    //if initial count is 0 then search forward to find the 0->1 meta-stable zone
	    if (initFailCnt == 0)
	    {
		do
		{
		    if (tryNum == 0)
		    {
			clkDlyVal += clkDlyInc;
			wrVal = (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
			reg.write(TX_CLK_DIV_OS, wrVal);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }  //1mS
		    }

		    startMpatFailCnt(reg);
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(1000); }  //1mS

		    failCnt = readMpatFailCnt(reg, 0);
//		    if (((failCnt > HALF_FAIL_CNT) && (initFailCnt == 0)) || ((failCnt < HALF_FAIL_CNT) && (initFailCnt == MAX_FAIL_CNT)))
		    if (((failCnt > HALF_FAIL_CNT) && (initFailCnt < HALF_FAIL_CNT)) || ((failCnt < HALF_FAIL_CNT) && (initFailCnt > HALF_FAIL_CNT)))
		    {
			transFound = true;
			if (initFailCnt == 0)
			{
			    clkDlyVal--;  //back up a step
			    if (debugPrint() & PIPE_STAGE_PHASE_SEARCH_DEBUG)
				printf("searchAllPorts : 0->1 Transition found : Fail count = %d at TXCK delay of %d\n", failCnt, clkDlyVal);
			}
			else
			{
			    clkDlyVal++;  //back up a step
			    if (debugPrint() & PIPE_STAGE_PHASE_SEARCH_DEBUG)
				printf("searchAllPorts : 1->0 Transition found : Fail count = %d at TXCK delay of %d\n", failCnt, clkDlyVal);
			}

			if (modChan == 10)
			    atxVals[portNum] = clkDlyVal;
			else
			    txVals[portNum] = clkDlyVal;
		    }
		    else
		    {
			if (debugPrint() & PIPE_STAGE_PHASE_SEARCH_DEBUG2)
			{
			    printf("searchAllPorts : Channel %d fail count = %d at TXCK delay of %d\n", m_chan, failCnt, clkDlyVal);
			}

			clkDlyVal += clkDlyInc;
			wrVal = (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
			reg.write(TX_CLK_DIV_OS, wrVal);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }  //1mS
		    }

		    tryNum++;

		    if ((clkDlyVal > 0x3e0) ||
			((initFailCnt == MAX_FAIL_CNT) && (clkDlyVal < 0x10)))
			outOfRange = true;

		} while ((!outOfRange) && (!transFound));

		if ((!transFound) || outOfRange)
		{
		    if (!transFound)
		    {
			if (initFailCnt == 0)
			    snprintf(dlogMsg, sizeof(dlogMsg), "searchAllPorts : No transition found from 0 -> 1");
			else
  			    snprintf(dlogMsg, sizeof(dlogMsg), "searchAllPorts : No transition found from 1 -> 0");

			DCV::GenericDlog::DLog(testID + PHASE_PORT_SRCH_CLK_DLY_FINAL_TID,
					       m_slot, m_chan,
					       0,  //value
					       1,      //expected
					       1,      //loLimit
					       1,      //hiLimit
					       DCV::DLOG_SCALE_NONE,
					       DCV::DLOG_UNIT_INT,   //HEX16,
					       dlogMsg, 0);
		    }
		    else
		    {
			snprintf(dlogMsg, sizeof(dlogMsg), "searchAllPorts : Search value out of range");
			DCV::GenericDlog::DLog(testID + PHASE_PORT_SRCH_CLK_DLY_FINAL_TID,
					       m_slot, m_chan,
					       clkDlyVal,  //value
					       128,      //expected
					       0,        //loLimit
					       0x3e0,    //hiLimit
					       DCV::DLOG_SCALE_NONE,
					       DCV::DLOG_UNIT_INT,   //HEX16,
					       dlogMsg, 0);
		    }
		}
		else
		{
		    if (initFailCnt == 0)
			snprintf(dlogMsg, sizeof(dlogMsg), "searchAllPorts : Transition found from 0 -> 1");
		    else
			snprintf(dlogMsg, sizeof(dlogMsg), "searchAllPorts : Transition found from 1 -> 0");
		    DCV::GenericDlog::DLog(testID + PHASE_PORT_SRCH_CLK_DLY_FINAL_TID,
					   m_slot, m_chan,
					   clkDlyVal,  //value
					   256,        //expected
					   16,         //loLimit
					   1000,       //hiLimit
					   DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_INT,   //HEX16,
					   dlogMsg, 0);
		}
	    }  //initial count is 0
	}  //pin loop
    }  //port loop
}  //searchAllPorts

void MPT_PipeStageAlign::findSpread(std::map<int, signed int> &inDat, signed int &spread)
{
    signed int minVal = 100000;
    signed int maxVal = -1;

    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	printf("findSpread\n");

    std::map<int, signed int>::iterator mapItr = inDat.begin();
    for (; mapItr != inDat.end(); mapItr++)
    {
    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	printf("   findSpread : port %d = %d\n", (*mapItr).first, (*mapItr).second);
	if ((*mapItr).second < minVal)
	    minVal = (*mapItr).second;

	if ((*mapItr).second > maxVal)
	    maxVal = (*mapItr).second;
    }

    spread = maxVal - minVal;
    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	printf("   findSpread : spread = %d\n", spread);
}

void MPT_PipeStageAlign::findInitialDelay(const Core::Resource rsrc)
{
    DCV::GenericDlog::DLogSubtitle("Find Initial Delay");

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    unsigned clkDlyVal = pipePhase_TxSearchStart_var;  //0;
    signed int txSpread, atxSpread;
    signed int initTxSpread, initAtxSpread;
    std::map<int, signed int> txVals;
    std::map<int, signed int> atxVals;

    std::map<int, bool> txStat;
    std::map<int, bool> atxStat;

    reg.setResource(rsrc);  //Set reg to current resource

    unsigned wrVal = (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
    reg.write(TX_CLK_DIV_OS, wrVal);  //Write initial delay to all ports
    if (!simMode)
    { Cosmos::MicroSecDelay::wait(10000); }  //1mS

    initFailRead(rsrc, txStat, atxStat);

    searchAllPorts(rsrc, TX_CLK_DIV_OS, txVals, atxVals);

    findSpread(txVals, txSpread);
    initTxSpread = txSpread;

    findSpread(atxVals, atxSpread);
    initAtxSpread = atxSpread;

    PortRsrcIter portItr(rsrc);
    m_slot = portItr.getSlotId();
    m_chan = 0;

    DCV::GenericDlog::DLog(PHASE_PORT_SRCH_INIT_SPREAD,
			   m_slot, m_chan,
			   initTxSpread,  //value
			   512,       //expected
			   0,         //loLimit
			   1024,      //hiLimit
			   DCV::DLOG_SCALE_NONE,
			   DCV::DLOG_UNIT_INT,   //HEX16,
			   "findInitialDelay : initial TX spread", 0);

    DCV::GenericDlog::DLog(PHASE_PORT_SRCH_INIT_SPREAD + _atxTidInc,
			   m_slot, m_chan,
			   initAtxSpread,  //value
			   512,       //expected
			   0,         //loLimit
			   1024,      //hiLimit
			   DCV::DLOG_SCALE_NONE,
			   DCV::DLOG_UNIT_INT,   //HEX16,
			   "findInitialDelay : initial ATX spread", 0);

    bool allDone = false;
    if ((initTxSpread < 100) && (initAtxSpread < 100))
	allDone = true;
    else if ((abs (initTxSpread - initAtxSpread))  < 100)
	allDone = true;
    else
    {
	int tryNum = 0;
	int CLK_DLY_INC = 10;
	do
	{
	    reg.setResource(rsrc);  //Set reg to current resource

	    if (tryNum == 0)
	    {
		clkDlyVal += 10;
		wrVal = (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
		reg.write(TX_CLK_DIV_OS, wrVal);
		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(1000); }  //1mS
	    }

	    initFailRead(rsrc, txStat, atxStat);

	    searchAllPorts(rsrc, TX_CLK_DIV_OS, txVals, atxVals);

	    findSpread(txVals, txSpread);
	    findSpread(atxVals, atxSpread);

	    char dlogMsg[128];
	    snprintf(dlogMsg, sizeof(dlogMsg), "TX spread at starting clock delay of %d (init spread = %d)", clkDlyVal, initTxSpread);
	    DCV::GenericDlog::DLog(PHASE_PORT_SRCH_SPREAD,
				   m_slot, m_chan,
				   txSpread,  //value
				   0,      //expected
				   0,      //loLimit
				   500,      //hiLimit
				   DCV::DLOG_SCALE_NONE,
				   DCV::DLOG_UNIT_INT,   //HEX16,
				   dlogMsg, 0);
	    snprintf(dlogMsg, sizeof(dlogMsg), "ATX spread at starting clock delay of %d (init spread = %d)", clkDlyVal, initAtxSpread);
	    DCV::GenericDlog::DLog(PHASE_PORT_SRCH_SPREAD + _atxTidInc,
				   m_slot, m_chan,
				   atxSpread,  //value
				   0,      //expected
				   0,      //loLimit
				   500,      //hiLimit
				   DCV::DLOG_SCALE_NONE,
				   DCV::DLOG_UNIT_INT,   //HEX16,
				   dlogMsg, 0);

	    reg.setResource(rsrc);  //Set reg to current resource

	    //if either spread has changed more than 100, we're done
	    allDone = (((txSpread <= (initTxSpread - 100)) || (txSpread >= (initTxSpread + 100))) ||
		       ((atxSpread <= (initAtxSpread - 100)) || (atxSpread >= (initAtxSpread + 100))));

	    if (!allDone)
	    {
		clkDlyVal += CLK_DLY_INC;
		wrVal = (clkDlyVal << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
		reg.write(TX_CLK_DIV_OS, wrVal);
		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(1000); }  //1mS

		tryNum++;
	    }
	    else
		clkDlyVal -= CLK_DLY_INC;

	} while ((!allDone) && (clkDlyVal < 1000) );

	_init_TX_CLK_DLY_OS = clkDlyVal;
    }

    if (allDone)
    {
	DCV::GenericDlog::DLog(PHASE_INIT_CLOCK_DELAY,
			       m_slot, m_chan,
			       _init_TX_CLK_DLY_OS,  //value
			       100,      //expected
			       0,      //loLimit
			       500,      //hiLimit
			       DCV::DLOG_SCALE_NONE,
			       DCV::DLOG_UNIT_INT,   //HEX16,
			       "Starting point for pipeline phase search", 0);


	reg.setResource(rsrc);  //Set reg to current resource
	//Set current starting delay value to all
	reg.write(TX_CLK_DIV_OS, (_init_TX_CLK_DLY_OS << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL);

 	//copy last set of search values into global container
	std::map<int, signed int>::iterator clkValItr;

	for (clkValItr = txVals.begin(); clkValItr != txVals.end(); clkValItr++)
	{
	    _txCkStartVals[0][(*clkValItr).first] =  (*clkValItr).second;
	    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
		printf("Setting chan %d in _txCkStartVals to %d\n", (*clkValItr).first, _txCkStartVals[0][(*clkValItr).first]);
	}

	for (clkValItr = atxVals.begin(); clkValItr != atxVals.end(); clkValItr++)
	{
	    _atxCkStartVals[0][(*clkValItr).first] =  (*clkValItr).second;
	    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
		printf("Setting chan %d in _atxCkStartVals to %d\n", (*clkValItr).first, _atxCkStartVals[0][(*clkValItr).first]);
	}
    }

}  //findInitialDelay


void MPT_PipeStageAlign::setupForPhase(const Core::Resource rsrc, signed int clkDlySt)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	printf("setupForPhase : phase search start = %d\n", clkDlySt);

    //Write HW to defaults at the start of each freq
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	reg.setResource(*slotItr);  //Set reg to current resource

	unsigned wrVal = (clkDlySt << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
	reg.write(TX_CLK_DIV_OS, wrVal);

	reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL_WE);  //Select 1/0 RX logging mode

    }

    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	{
	    m_slot = rItr.getSlotId();
	    m_chan = rItr.getInstrRelativeId();

	    if ((m_chan == 69) || (m_chan == 81))
		continue;

	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	    if (modChan == 10)
		_atxCkLsbs[portNum] = calData.timing.clockVernier.atx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB);
	    else
		_txCkLsbs[portNum] = calData.timing.clockVernier.tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB);
	}
    }
}  //setupForPhase

LTXC::DCVAPI::DiagStatus MPT_PipeStageAlign::alignPipePhase(const utl_IPinML& iPins, bool run533Only)
{
   //Set here and use for the whole function
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());  //Used for register access
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

   MPT_TCalFreqs freqObj;
   freqList &calFrqs = freqObj.calFreqs();

   for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
   {
       reg.setResource(*slotItr);

       //Route TX internal feedback into RX path
       reg.write(PE_CH_DA_PATH_CTL,
                   PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE   //disengage FEA - this causes problems when in the data path
                 | PE_CH_DA_PATH_CTL_SEL_FD_DA_WE    //disengage FD vernier
                 );

       //Route TXCK back into RX path
       reg.write(PE_CH_CMP_PATH_CTL,
		 PE_CH_CMP_PATH_CTL_SEL_DIAG_CK     | PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE |
		 PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG | PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE |
		 PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE  |
		 PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE   |
		 PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT  | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE |
         // Bypass FEA and FD verniers, SPR 153759
         PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE | 0 |
         PE_CH_CMP_PATH_CTL_SEL_CA_WE | 0
		 );

       setMpatFailCntWind(reg, PE_CAL_FAIL_CNT_BASE_CNT >> PE_CAL_FAIL_CNT_BASE_CNT_OFFSET);

       reg.write(TX_PORT2PORT_DESKEW, 0);  //zero out TX port-to-port.

       reg.write(RX_PORT2PORT_DESKEW, 0);  //zero out RX port-to-port.

       reg.write(TX_T0_OFFSET_PE, 0);  //zero out RX per-port

       reg.write(RX_T0_OFFSET_PE, 0);  //zero out TX per-port

       // zero out per-board timing offsets.
       reg.write(STARTUP_DLY, 0);
       reg.write(T0_OFFSET_CM, 0);

       reg.write(RX_T0_OFFSET_CM, pipePhase_RxT0CM_var);  //init RX common
   }

MP1SetPeriod::instance()->setCalibrationProgram(false);
Core::HWContext::ResourcePusher slipPush(hwc, hwc.getResource());
setPerObj->check4UiSlip(hwc);
MP1SetPeriod::instance()->setCalibrationProgram(true);
//reg.setResource(*portPinItr);

   double selPer = calFrqs[0].perVal;  //533MHz
   _halfUI = selPer / 2;
   _init_TX_CLK_DLY_OS = 0;

   //Set up board for pipeline phase cal
   setupForPhase(rsrc, pipePhase_TxSearchStart_var);
   if (!simMode)
   { Cosmos::MicroSecDelay::wait(100); }  //100uS

   if (!run533Only)
   {
   Core::HWContext::ResourcePusher pushit(hwc, rsrc);
   MP1SetPeriod::instance()->setCalibrationProgram(true);
   MP1DiagPatternLoader::instance()->setPeriod(hwc, selPer);

MP1SetPeriod::instance()->setCalibrationProgram(false);
Core::HWContext::ResourcePusher slipPush(hwc, hwc.getResource());
setPerObj->check4UiSlip(hwc);
MP1SetPeriod::instance()->setCalibrationProgram(true);

   if (!simMode)
   { Cosmos::MicroSecDelay::wait(1000); }  //1mS
   }

   if (charSearch_var)
   {
       bool okToRun(true);
       if (charSearchTxStop_var <= charSearchTxStart_var)
       {
	   printf("CharSearchTxStartp must be >= CharSearchTxStop\n");
	   okToRun = false;
       }
       if (charSearchRxStart_var >= charSearchRxStop_var)
       {
	   printf("CharSearchRxStart must be >= CharSearchRxStop\n");
	   okToRun = false;
       }

       if (okToRun)
       {
	   switch (charSearchType_var)
	   {
	   case 0:
	       charAllPorts(rsrc, TX_CLK_DIV_OS);
	       break;
	   case 1:
	       charAllPorts(rsrc, RX_T0_OFFSET_CM);
	       break;
	   default:
	       printf("Invalied char test of %d selected\n", charSearchType_var);
	       printf("Valid char tests are:\n");
	       printf("   0:  Sweep TX_CLK_DIV_OS\n");
	       printf("   1:  Sweep RX_T0_OFFSET_CM and TX_CLK_DIV_OS\n");
	   }
       }
   }
   else
   {
       //Find initial starting point for all pins
       findInitialDelay(rsrc);

       //At this point all TX_CLK_DIV_OS regs are set to _init_TX_CLK_DLY_OS

       signed int stAdjFact = 30;

       //Loop over specified frequencies, adjusting cal start point for each frequency.
       for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
       {
	   int freqNum = (*freqItr).first;
	   int stepAdj = freqNum + 1;
	   int adjFact = stAdjFact * stepAdj;
	   //Iterate over all ports and update start values
	   for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	   {
	       for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	       {
		   m_slot = rItr.getSlotId();
		   m_chan = rItr.getInstrRelativeId();
		   int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		   int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

		   if ((m_chan == 69) || (m_chan == 81))
		       continue;

		   if (modChan == 10)
		   {
		       _atxCkStartVals[freqNum][portNum] = _atxCkStartVals[0][portNum] -  adjFact;
		       if (_atxCkStartVals[freqNum][portNum] < 0)
			   _atxCkStartVals[freqNum][portNum] = 0;

		       if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
			   printf("ATX start for frequency %d, port %d = %d - %d = %d\n", freqNum, portNum,
				  _atxCkStartVals[0][portNum], adjFact,  _atxCkStartVals[freqNum][portNum]);
		   }
		   else
		   {
		       _txCkStartVals[freqNum][portNum] =  _txCkStartVals[0][portNum] -  adjFact;
		       if (_txCkStartVals[freqNum][portNum] < 0)
			   _txCkStartVals[freqNum][portNum] = 0;

		       if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
			   printf("TX start for frequency %d, port %d = %d - %d = %d\n", freqNum, portNum,
				  _txCkStartVals[0][portNum], adjFact,  _txCkStartVals[freqNum][portNum]);
		   }
	       }  // for rItr
	   }  // for portItr
       }  // for freqItr

       std::map<int, signed int> txVals;
       std::map<int, signed int> atxVals;

       int freqCnt = 0;
//       int minTxCkVal = 10000;
//       int minAtxCkVal = 10000;

       //Loop over specified frequencies, running calibration for all ports at each frequency.
       for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
       {
	   //1.875nS
	   //1.5625nS
	   //1.25nS
	   //937.5pS
	   selPer = 0;

	   if (freqSel_var != -1)
	   {
	       selPer = calFrqs[freqSel_var].perVal;
	       if ((*freqItr).second.perVal != selPer)
		   continue;
	   }
	   else
	       selPer = (*freqItr).second.perVal;

	   int freqNum = (*freqItr).first;
	   if ((freqNum > 0) && run533Only)
	       continue;

	   _curFreqNum = freqNum;

	   _halfUI = selPer / 2;

	   signed int baseTID = _curFreqNum * 100000;

	   char dlogMsg[128];
	   snprintf(dlogMsg, sizeof(dlogMsg), "Calibrating pipe phase at %s, (%fnS period)", (*freqItr).second.freqName.c_str(), (*freqItr).second.perVal * 1e9);
	   GenericDlog::DLogSubtitle(dlogMsg);

	   if (freqNum > 0)
	   {
	   Core::HWContext::ResourcePusher freqPush(hwc, rsrc);
	   MP1SetPeriod::instance()->setCalibrationProgram(true);
	   MP1DiagPatternLoader::instance()->setPeriod(hwc, (*freqItr).second.perVal);
	   if (!simMode)
	   { Cosmos::MicroSecDelay::wait(1000); }  //1mS
	   }

	   if (freqCnt == 0)
	   {
#if 0
	       //no longer need to findmin
	       std::map<int, signed int>::iterator clkValItr;

	       for (clkValItr = _txCkInit.begin(); clkValItr != _txCkInit.end(); clkValItr++)
	       {
		   if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
		       printf("TX port %d = %d\n", (*clkValItr).first, (*clkValItr).second);
		   if ((*clkValItr).second < minTxCkVal)
		       minTxCkVal = (*clkValItr).second;
	       }

	       for (clkValItr = _atxCkInit.begin(); clkValItr != _atxCkInit.end(); clkValItr++)
	       {
		   if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
		       printf("ATX port %d = %d\n", (*clkValItr).first, (*clkValItr).second);
		   if ((*clkValItr).second < minAtxCkVal)
		       minAtxCkVal = (*clkValItr).second;
	       }

	       if (minAtxCkVal > minTxCkVal)
		   _init_TX_CLK_DLY_OS = minAtxCkVal - 30;
	       else
		   _init_TX_CLK_DLY_OS = minTxCkVal - 30;

	       if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
	       {
		   printf("Found min TX of %d, new search start of %d\n", minTxCkVal, minTxCkVal - 30);
		   printf("Found min ATX of %d, new search start of %d\n", minAtxCkVal, minAtxCkVal - 30);
	       }

	       minTxCkVal -= 30;
	       minAtxCkVal -= 30;
#endif
	   }
	   else // (freqCnt > 0)
	   {
	       //Bump initial clock delay setting by 70
	       //Period gaps = 312.5pS / 4.6pS clock vernier LSB = 68
//	       minTxCkVal -= 30;
//	       if (minTxCkVal < 0)
//		   minTxCkVal = 0;

//	       minAtxCkVal -= 30;
//	       if (minAtxCkVal < 0)
//		   minAtxCkVal  = 0;

	       reg.setResource(rsrc);  //Set reg to current resource

	       reg.write(PE_CAL_CTL, PE_CAL_CTL_CMP_SEL_WE);  //Select 1/0 RX logging mode

	       //Iterate over all ports and update TX_CLK_DIV_OS with new search start values
	       for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	       {
		   for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		   {
		       m_slot = rItr.getSlotId();
		       m_chan = rItr.getInstrRelativeId();

		       if ((m_chan == 69) || (m_chan == 81))
			   continue;

		       int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		       int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

		       reg.setResource(*rItr);  //Set reg to current resource

		       unsigned wrVal;

		       if (modChan == 10)
			   wrVal = (_atxCkStartVals[freqCnt][portNum] << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;
		       else
			   wrVal = (_txCkStartVals[freqCnt][portNum] << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL;


		       if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
		       {
			   printf("Writing channel %d TX_CLK_DIV_OS to %d\n", m_chan, wrVal);
		       }
		       reg.write(TX_CLK_DIV_OS, wrVal);  //Write new initial delay to current resource
		   }
	       }
	   }  //freqCnt > 0

	   std::map<int, bool> txStat;
	   std::map<int, bool> atxStat;

	   initFailRead(rsrc, txStat, atxStat);
	   searchAllPorts(rsrc, TX_CLK_DIV_OS, txVals, atxVals);

	   //Iterate over all ports and store cal data
	   for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	   {
	       MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	       for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	       {
		   m_slot = rItr.getSlotId();
		   m_chan = rItr.getInstrRelativeId();

		   if ((m_chan == 69) || (m_chan == 81))
		       continue;

		   reg.setResource(*rItr);
		   int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		   int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
		   unsigned rxClkDlyOs = 0;
		   if (freqNum == 0) {
		     // RX_CLK_DLY_OS is not frequency-dependent, so read it
		     // (and store it) only once.
		     rxClkDlyOs = (reg.read(RX_CLK_DLY_OS) & RX_CLK_DLY_OS_ACT) >> RX_CLK_DLY_OS_ACT_OFFSET;
		   }

		   if (modChan == 10) {
		       calData.timing.pipeStageAlign.atxPhaseAlign.accessElement()[freqNum][portNum].setI(atxVals[portNum]);
		       if (freqNum == 0) {
		           calData.timing.pipeStageAlign.atxRxClkDlyOs.accessElement()[portNum].setI(rxClkDlyOs);
		       }
		   }
		   else {
		       calData.timing.pipeStageAlign.txPhaseAlign.accessElement()[freqNum][portNum].setI(txVals[portNum]);
		       if (freqNum == 0) {
		           // TODO:  RX_CLK_DLY_OS is just one per PE.  Get rid of the aTx
		           // cal data item.
		           calData.timing.pipeStageAlign.txRxClkDlyOs.accessElement()[portNum].setI(rxClkDlyOs);
		       }
		   }
	       }
	   }

	   //Now we attempt to verify our phase cal factors are correct
	   //
	   //1) Set TXCK to div 2
	   //2) Add 1/4 UI to TX_CK_DIV_OS
	   //3) Check to see if polarity of outputs are all the same

	   reg.setResource(rsrc);  // *slotItr);

	   //Set all TX clocks to 1/2 rate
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

	   //Iterate over all ports
	   for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	   {
	       MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	       for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	       {
		   m_slot = rItr.getSlotId();
		   m_chan = rItr.getInstrRelativeId();
		   if ((m_chan == 69) || (m_chan == 81))
		       continue;

		   int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		   int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

		   if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
		       printf("Verify pipe phase for slot %d, channel %d\n", m_slot, m_chan);

		   reg.setResource(*rItr);  //Set reg to current resource

		   reg.write(PE_CAL_CTL, (1 << PE_CAL_CTL_CMP_SEL_OFFSET) | PE_CAL_CTL_CMP_SEL_WE);  //Select A/5 RX logging mode

		   //Select pins to count transitions on
		   if (modChan == 10)
		   {
		       setMpatFailCntPins(reg, 0x400);
		   }
		   else
		       setMpatFailCntPins(reg, 0x1);

		   double ckLSB;
		   if (modChan == 10)
		       ckLSB = _atxCkLsbs[portNum];
		   else
		       ckLSB = _txCkLsbs[portNum];

		   int halfUI_Inc = int(_halfUI / ckLSB);

		   unsigned wrDat;
		   if (modChan == 10)
		       wrDat = calData.timing.pipeStageAlign.atxPhaseAlign.getElement()[freqNum][portNum].getI();
		   else
		       wrDat = calData.timing.pipeStageAlign.txPhaseAlign.getElement()[freqNum][portNum].getI();

		   if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
		       printf("Original clock vern value = %d", wrDat);

		   wrDat += (halfUI_Inc / 2);

		   if (debugPrint() & PIPE_STAGE_PHASE_DEBUG)
		       printf("  clock vern value + 1/4 LSB = %d\n", wrDat);

		   reg.write(TX_CLK_DIV_OS, (wrDat << TX_CLK_DIV_OS_VAL_OFFSET) & TX_CLK_DIV_OS_VAL);

	       }  //pin loop
	   }  //port loop

	   bool firstTest = true;
	   signed int /*failCnt,*/ initFailCnt, clkDlyVal;

	   //Iterate over all ports
	   for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	   {
	       //	       MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	       for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
	       {
		   m_slot = rItr.getSlotId();
		   m_chan = rItr.getInstrRelativeId();
		   if ((m_chan == 69) || (m_chan == 81))
		       continue;

		   int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		   //		   int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
		   signed int testID = baseTID;

		   //Select pins to count transitions on
		   if (modChan == 10)
		   {
		       testID += _atxTidInc;
		   }

		   reg.setResource(*rItr);  //Set reg to current resource

		   clkDlyVal = (reg.read(TX_CLK_DIV_OS) & TX_CLK_DIV_OS_VAL) >> TX_CLK_DIV_OS_VAL_OFFSET;

		   startMpatFailCnt(reg);
		   if (!simMode)
		   { Cosmos::MicroSecDelay::wait(1000); }  //1mS

		   if (firstTest)
		   {
		       initFailCnt = readMpatFailCnt(reg, 0);
		       if (modChan == 10)
			   snprintf(dlogMsg, sizeof(dlogMsg), "Initial fail count = %d at ATXCK delay of %d", initFailCnt, clkDlyVal );
		       else
			   snprintf(dlogMsg, sizeof(dlogMsg), "Initial fail count = %d at TXCK delay of %d", initFailCnt, clkDlyVal );
		       DCV::GenericDlog::DLog(testID + PHASE_CHECK_STATE_TID,
					      m_slot, m_chan,
					      initFailCnt,  //value
					      0,      //expected
					      0,      //loLimit
					      1024,      //hiLimit
					      DCV::DLOG_SCALE_NONE,
					      DCV::DLOG_UNIT_INT,   //HEX16,
					      dlogMsg, 0);
		       firstTest = false;
		   }
		   else
		   {
		       /*failCnt =*/ readMpatFailCnt(reg, 0);
		       if (modChan == 10)
			   snprintf(dlogMsg, sizeof(dlogMsg), "Checking fail count against initial count of %d at ATXCK delay of %d", initFailCnt, clkDlyVal );
		       else
			   snprintf(dlogMsg, sizeof(dlogMsg), "Checking fail count against initial count of %d at TXCK delay of %d", initFailCnt, clkDlyVal );
		       DCV::GenericDlog::DLog(testID + PHASE_CHECK_STATE_TID,
					      m_slot, m_chan,
					      initFailCnt,  //value
					      initFailCnt,      //expected
					      initFailCnt,      //loLimit
					      initFailCnt,      //hiLimit
					      DCV::DLOG_SCALE_NONE,
					      DCV::DLOG_UNIT_INT,   //HEX16,
					      dlogMsg, 0);
		   }
	       }  //pin loop
	   }  //port loop

	   reg.setResource(rsrc);

	   //Set all TX clocks back to FULL rate
	   setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 0, 0);
	   setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 0, 0);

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

	   freqCnt++;
       }  //freq loop

   }
   //Restore cal values
   for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
   {
       MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(slotItr.currInstrInfo())));
       Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
       calData.timing.deskew.drivePort.writeDataToHw(hwc); // save to HW
       calData.timing.deskew.comparePort.writeDataToHw(hwc);
       calData.timing.deskew.rxT0OffsetCm.writeDataToHw(hwc);
       calData.timing.clockDivOffset.tx.writeDataToHw(hwc);
       calData.timing.clockDivOffset.atx.writeDataToHw(hwc);
   }  //slot loop

   return (DCVAPI::DIAGSTATUS_PASS);
}  // MPT_PipeStageAlign::alignPipePhase

// ============================================================================================

//alignPipeData
//
//This function measures one TX and one ATX in each port.
//
LTXC::DCVAPI::DiagStatus MPT_PipeStageAlign::alignPipeData(const utl_IPinML& iPins)
{
   //Set here and use for the whole function
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());  //Used for register access
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
   const Core::Resource allPinRsrc(slotAllPins.GetFilteredTesterBusResource());

   loadPat(iPins);

   MPT_TCalFreqs freqObj;
   freqList &calFrqs = freqObj.calFreqs();

//   for(Core::SlotRsrcIter allPinSlotItr(allPinRsrc); !allPinSlotItr.atEnd(); ++allPinSlotItr)
   {
       reg.setResource(allPinRsrc);

       //Route TX internal feedback into RX path
       reg.write(PE_CH_DA_PATH_CTL,
                 PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
                 PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE
                 | PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE   //disengage FEA - this causes problems when in the data path
                 | PE_CH_DA_PATH_CTL_SEL_FD_DA_WE    //disengage FD vernier
                 );


       reg.write(PE_CH_CMP_PATH_CTL,
                 PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE |
                 PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE |
                 PE_CH_CMP_PATH_CTL_SEL_CA_DIAG  | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE  |
                 PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE |
                 PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE |
                 // Bypass FEA and FD verniers, SPR 153759
                 PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE | 0 |
                 PE_CH_CMP_PATH_CTL_SEL_CA_WE | 0
                 );

//       reg.write(PE_CAL_CTL, (1 << PE_CAL_CTL_CMP_SEL_OFFSET) | PE_CAL_CTL_CMP_SEL_WE);  //Select A/5 RX logging mode

//       setMpatFailCntWind(reg, PE_CAL_FAIL_CNT_BASE_CNT >> PE_CAL_FAIL_CNT_BASE_CNT_OFFSET);
   }

   const unsigned MAX_FAIL_CNT = 64;  //number of vectors in the pattern.
   const unsigned HALF_FAIL_CNT = MAX_FAIL_CNT / 2;

   unsigned int searchReg = TX_T0_OFFSET_PE;
   unsigned int sRegMask = TX_T0_OFFSET_PE_VAL;
   unsigned int sRegOffs = TX_T0_OFFSET_PE_VAL_OFFSET;
   std::string sRegName = "TX_T0_OFFSET_PE";

   //Loop over specified frequencies, running calibration for all ports at each frequency.
//   for (freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
   freqList::iterator freqItr = calFrqs.begin();
   {
       //1.875nS
       //1.5625nS
       //1.25nS
       //937.5pS
       double selPer = 0;

#if 0
       if (freqSel_var != -1)
       {
	   selPer = calFreqs[freqSel_var].perVal;
	   if ((*freqItr).second.perVal != selPer)
	       continue;
       }
       else
	   selPer = (*freqItr).second.perVal;
#endif

       selPer = calFrqs[0].perVal;
       int freqNum = 0;

       double halfUI = selPer / 2;
       double ckLSB = 1.220703125e-12;
       int UI_Inc = int(selPer / ckLSB);
       int halfUI_Inc = int(halfUI / ckLSB);
       if (debugPrint()  & PIPE_STAGE_DATA_DEBUG)
       {
	   printf("halfUI = %fpS, ckLSB = %fpS\n", halfUI * 1e12, ckLSB* 1e12);
	   printf("int halfUI_Inc = %d\n", halfUI_Inc);
       }

       signed int baseTID = freqNum * 100000;
       signed int testID = baseTID + PIPE_STAGE_DATA_TID;

       char dlogMsg[128];
       snprintf(dlogMsg, sizeof(dlogMsg), "Calibrating pipe data at %s, (%fnS period)", (*freqItr).second.freqName.c_str(), (*freqItr).second.perVal * 1e9);
       GenericDlog::DLogSubtitle(dlogMsg);

       Core::HWContext::ResourcePusher pushit(hwc, rsrc);
       MP1SetPeriod::instance()->setCalibrationProgram(true);
       MP1DiagPatternLoader::instance()->setPeriod(hwc, (*freqItr).second.perVal);

       std::map <int, unsigned> calDataResults;
       calDataResults.clear();

       for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
       {
	   m_slot = slotItr.getSlotId();
	   //Iterate over all ports - groupRsrc has only pins 0, 10, 12, 22, etc
	   for (PortRsrcIter portItr(*slotItr); !portItr.atEnd(); ++portItr)
	   {
	       MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));

	       //loop over all pins in portItr
 	       for (Core::RsrcItemIter portPinItr(*portItr); !portPinItr.atEnd(); ++portPinItr)
	       {
 		   int portChan = (*portPinItr).getInstrRelativeId();

		   if ((portChan == 69) || (portChan == 81))
		       continue;

		   int portNum = portChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
		   if (debugPrint() & PIPE_STAGE_DATA_DEBUG)
		       printf("portChan = %d\n", portChan);

		   m_chan = portChan;

		   if (debugPrint() & PIPE_STAGE_DATA_DEBUG)
		       printf("Calibrating pipe data for slot %d, channel %d (port %d)\n", m_slot, m_chan, portNum);

		   reg.setResource(*portPinItr);  //Set reg to current resourc
		   reg.write(PIN_STATE, PIN_STATE_CMP_EN | PIN_STATE_CMP_EN_WE);  //enable fail counting

		   for (int loopCnt = 0; loopCnt < 2; loopCnt++)
		   {
		       int searchInc = (loopCnt == 0) ? 64 : 4;
		       signed int clkDlyVal = (loopCnt == 0) ? 0 : calDataResults[portChan];

		       if (debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG)
			   printf("loop %d starting search at %d\n", loopCnt, clkDlyVal);

		       reg.setResource(*portPinItr);  //Set reg to current resource
		       reg.write(searchReg, clkDlyVal);

MP1SetPeriod::instance()->setCalibrationProgram(false);
Core::HWContext::ResourcePusher slipPush(hwc, hwc.getResource());
setPerObj->check4UiSlip(hwc);
MP1SetPeriod::instance()->setCalibrationProgram(true);
reg.setResource(*portPinItr);

		       signed int failCnt = 0, initFailCnt = -1;

		       if (!simMode)
		       {
			   Core::HWContext::ResourcePusher patPush(hwc, *slotItr);
			   startPat(hwc, "myPipeSeq");
			   { Cosmos::MicroSecDelay::wait(100); }  //100uS
		       }

		       //Get fail count
		       reg.setResource(*portPinItr);  //Set reg to current resource
		       m_chan = portPinItr.getInstrRelativeId();

		       failCnt = reg.read(PFC_FAIL_CNT) & PFC_FAIL_CNT_VAL;
		       if (debugPrint() & PIPE_STAGE_DATA_DEBUG)
			   printf("Fail count for slot %d, channel %d (port %d) = %d\n", m_slot, m_chan, portNum, failCnt);

		       if (initFailCnt == -1)
			   initFailCnt = failCnt;

		       if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) ||
			   (debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))
		       {
			   unsigned tmpTID = testID + DATA_INIT_FAIL_CNT_TID;
			   if (loopCnt == 0)
			       snprintf(dlogMsg, sizeof(dlogMsg), "Coarse search initial fail count 1st = %d at TXCK delay of %d", initFailCnt, clkDlyVal );
			   else
			   {
			       snprintf(dlogMsg, sizeof(dlogMsg), "Fine search Initial fail count 1st = %d at TXCK delay of %d", initFailCnt, clkDlyVal );
			       tmpTID += 10;
			   }
			   DCV::GenericDlog::DLog(tmpTID,
						  m_slot, portChan,
						  initFailCnt,  //value
						  1024,      //expected
						  0,      //loLimit
						  2048,      //hiLimit
						  DCV::DLOG_SCALE_NONE,
						  DCV::DLOG_UNIT_INT,   //HEX16,
						  dlogMsg, 0);
		       }

		       int tryNum = 0;
		       unsigned wrVal = 0;
//		       unsigned charTransVal = 0;
		       bool transFound = false;
//		       bool charTransFound = false;
		       bool all1sFound = false;
		       bool boggleFound = false;
		       bool all0sFound = false;
		       bool firstNot0Found = false;
		       //unsigned firstNot0Delay = 0;

		       if (initFailCnt != 0)
		       {
			   do
			   {
			       if (tryNum == 0)
			       {
				   clkDlyVal += searchInc;
				   wrVal = (clkDlyVal << sRegOffs) & sRegMask;
				   reg.write(searchReg, wrVal);
				   if (!simMode)
				   { Cosmos::MicroSecDelay::wait(100); }  //100uS
MP1SetPeriod::instance()->setCalibrationProgram(false);
Core::HWContext::ResourcePusher slipPush(hwc, hwc.getResource());
setPerObj->check4UiSlip(hwc);
MP1SetPeriod::instance()->setCalibrationProgram(true);
reg.setResource(*portPinItr);

			       }

			       if (!simMode)
			       {
				   Core::HWContext::ResourcePusher patPush(hwc, *slotItr);
				   startPat(hwc, "myPipeSeq");
				   { Cosmos::MicroSecDelay::wait(100); }  //100uS
			       }

			       //Get fail count
			       reg.setResource(*portPinItr);  //Set reg to current resource
  			       m_chan = portPinItr.getInstrRelativeId();

			       failCnt = reg.read(PFC_FAIL_CNT) & PFC_FAIL_CNT_VAL;

			       if ((loopCnt == 0) && (!firstNot0Found) && (failCnt != 0))
			       {
				   firstNot0Found = true;
				   //firstNot0Delay = clkDlyVal;
			       }

			       if (failCnt == 0)  //< HALF_FAIL_CNT)
			       {
				   transFound = true;
				   if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) ||
				       (debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))
				   {
				       if (loopCnt == 0)
					   printf("Coarse search ");
				       else
					   printf("Fine search ");
				       printf("transition found : Fail count = %d at a %s delay of %d\n", failCnt, sRegName.c_str(), clkDlyVal);

			       snprintf(dlogMsg, sizeof(dlogMsg), "TEMPORARY BP");
			       DCV::GenericDlog::DLog(testID + 12345,
						      m_slot, portChan,
						      0, 1, 1, 1, 
						      DCV::DLOG_SCALE_NONE,
						      DCV::DLOG_UNIT_INT,   //HEX16,
						      dlogMsg, 0);
				   }

				   if (loopCnt == 0)  //if coarse search
				   {
				       if (clkDlyVal > (searchInc * 2))
					   clkDlyVal -= (searchInc * 2);  //back up 2 steps
				       else
					   clkDlyVal -= - searchInc;  //back up a step

				       if (debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG)
					   printf("Next search should start at %d\n", clkDlyVal);
				   }
				   else
				       clkDlyVal -= searchInc;  //back up a step
			       }  //if transition found
			       else
			       {
				   if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) ||
				       (debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))
				   {
				       if (debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2)
					   printf("Channel %d fail count = %d at a %s value of %d", portChan, failCnt, sRegName.c_str(), clkDlyVal);

				       if ((failCnt == MAX_FAIL_CNT) && (!all1sFound))
				       {
					   if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) && (!((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))))
					       printf("Channel %d fail count = %d at a %s value of %d", portChan, failCnt, sRegName.c_str(), clkDlyVal);

					   printf(" <<< First all 1s point");

					   if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) && (!((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))))
					       printf ("\n");

					   all1sFound = true;
				       }
				       //__FIX_ME__  shouldn't look for absolute 1/2 fail count
				       else if ((failCnt == HALF_FAIL_CNT) && (!boggleFound))
				       {
					   if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) && (!((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))))
					       printf("Channel %d fail count = %d at a %s value of %d", portChan, failCnt, sRegName.c_str(), clkDlyVal);

					   printf(" <<< First boggle point");

					   if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) && (!((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))))
					       printf ("\n");

					   boggleFound = true;
				       }
				       else if ((failCnt == 0) && (!all0sFound))
				       {
					   if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) && (!((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))))
					       printf("Channel %d fail count = %d at a %s value of %d", portChan, failCnt, sRegName.c_str(), clkDlyVal);

					   printf(" <<< First all 0s point");

					   if ((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG) && (!((debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2))))
					       printf ("\n");

					   all0sFound = true;
				       }

				       if (debugPrint() & PIPE_STAGE_DATA_SEARCH_DEBUG2)
					   printf ("\n");
				   }

				   reg.setResource(*portPinItr);  //Set reg to current port
				   clkDlyVal += searchInc;
				   wrVal = (clkDlyVal << sRegOffs) & sRegMask;
				   reg.write(searchReg, wrVal);
				   if (!simMode)
				   { Cosmos::MicroSecDelay::wait(1000); }  //1mS

MP1SetPeriod::instance()->setCalibrationProgram(false);
Core::HWContext::ResourcePusher slipPush(hwc, hwc.getResource());
setPerObj->check4UiSlip(hwc);
MP1SetPeriod::instance()->setCalibrationProgram(true);
reg.setResource(*portPinItr);

			       }  // no transition found

			       tryNum++;

			   } while ((clkDlyVal < (UI_Inc * 4)) && (!transFound));
		       }  //if initFailCnt != 0

		       unsigned finalCalVal = 0;
		       if (transFound)
//		       if (((!charSearch_var) && transFound) || (charSearch_var && (charTransFound)))
		       {
//			   if (charSearch_var)
//			       clkDlyVal = charTransVal;

			   if (loopCnt == 1)
			   {
			       finalCalVal = clkDlyVal;  // + halfUI_Inc;

			       snprintf(dlogMsg, sizeof(dlogMsg), "Pipeline data cal value");
			       DCV::GenericDlog::DLog(testID + DATA_FINAL_TID,
						      m_slot, portChan,
						      finalCalVal,  //value
						      (pipeData_LLimit_var + pipeData_HLimit_var) / 2,      //expected
						      pipeData_LLimit_var,      //loLimit
						      pipeData_HLimit_var,      //hiLimit
						      DCV::DLOG_SCALE_NONE,
						      DCV::DLOG_UNIT_INT,   //HEX16,
						      dlogMsg, 0);

			       int portNum = portChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
			       int modChan = portChan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
			       // 312.5 is the interval between "on quantum" periods.  1.2207 is
			       // the LSB bit weight for the timing register, and 1.0 is an
			       // empirically derived constant.
			       double const freqAdjustment = 1.0*(312.5 / 1.220703125);
			       if (modChan == 10) {
				   // SPR 153759:  The cal value for 533 MHz is computed based on
				   // measured values.  For higher frequencies, the cal values are
				   // extrapolated based on empirical data.
				   calData.timing.pipeStageAlign.atxDataAlign.accessElement()[freqNum][portNum].setI(finalCalVal);
				   calData.timing.pipeStageAlign.atxDataAlign.accessElement()[1][portNum].setI(finalCalVal + (1 * freqAdjustment));
				   calData.timing.pipeStageAlign.atxDataAlign.accessElement()[2][portNum].setI(finalCalVal + (2 * freqAdjustment));
				   calData.timing.pipeStageAlign.atxDataAlign.accessElement()[3][portNum].setI(finalCalVal + (3 * freqAdjustment));
			       }
			       else {
				   calData.timing.pipeStageAlign.txDataAlign.accessElement()[freqNum][portNum].setI(finalCalVal);
				   calData.timing.pipeStageAlign.txDataAlign.accessElement()[1][portNum].setI(finalCalVal + (1 * freqAdjustment));
				   calData.timing.pipeStageAlign.txDataAlign.accessElement()[2][portNum].setI(finalCalVal + (2 * freqAdjustment));
				   calData.timing.pipeStageAlign.txDataAlign.accessElement()[3][portNum].setI(finalCalVal + (3 * freqAdjustment));
			       }
			   }
			   else
			       calDataResults[portChan] = clkDlyVal;
		       }
		       else
		       {
			   if (initFailCnt == MAX_FAIL_CNT)
			       snprintf(dlogMsg, sizeof(dlogMsg), "No transition found from 1 -> 0");
			   else
			       snprintf(dlogMsg, sizeof(dlogMsg), "No transition found from 0 -> 1");
			   DCV::GenericDlog::DLog(testID + DATA_CLK_DLY_FINAL_TID,
						  m_slot, portChan,
						  0,  //value
						  1,      //expected
						  1,      //loLimit
						  1,      //hiLimit
						  DCV::DLOG_SCALE_NONE,
						  DCV::DLOG_UNIT_INT,   //HEX16,
						  dlogMsg, 0);

			   int modChan = portChan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
			   calDataResults[modChan] = -1;
		       }
		   }  //search loop

		   reg.setResource(*portPinItr);  //Set reg to current resourc
		   reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);  //disable fail counting
	       } // pin loop
	   }  //port loop
       }  //slot loop
   }  //freq loop

    return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_PipeStageAlign::alignPipeData


LTXC::DCVAPI::DiagStatus MPT_PipeStageAlign::Execute(const utl_IPinML& iPins)
{
//    using namespace UTL;

    GenericDlog::useRegistry(MPT_cal_Registry);
    GenericDlog::DLogTestTitle("Pipe Stage Align");

    bool tempBool;
    bool runPhaseCal, runDataCal;

    if (DiagSupportLib::GetCharParameter("PipeStageDebug", tempBool))
	debugEnable = (tempBool == true);
    else
	debugEnable = false;

    if (DiagSupportLib::GetCharParameter("RunPipePhaseCal", tempBool))
	runPhaseCal = (tempBool == true);
    else
	runPhaseCal = false;

    if (DiagSupportLib::GetCharParameter("RunPipeDataCal", tempBool))
	runDataCal = (tempBool == true);
    else
	runDataCal = false;

    if (DiagSupportLib::GetCharParameter("CharSearch", tempBool))
	charSearch_var = (tempBool == true);
    else
	charSearch_var = false;

    unsigned int tempUns;
    if (DiagSupportLib::GetCharParameter("CalDebugBits",tempUns ))
	DEBUG_BITS = tempUns;
    else
	DEBUG_BITS = 0;

    if (DiagSupportLib::GetCharParameter("PipePhaseTxStart",tempUns ))
	pipePhase_TxSearchStart_var = tempUns;
    else
	pipePhase_TxSearchStart_var = 0;

    // SPR 153759:  The value for pipePhase_RxT0CM_var must match the value
    // used during runtime pipe alignment (set period), so use the const from
    // the header file in normal operation, not a char parameter.
#if 0
    if (DiagSupportLib::GetCharParameter("PipePhaseRxT0CM", tempUns ))
	pipePhase_RxT0CM_var = tempUns;
    else
	pipePhase_RxT0CM_var = 0;
#else
	pipePhase_RxT0CM_var = MP1SetPeriod::RxT0_OffsetCm::RxT0_OffsetCmDefault;
#endif

    if (DiagSupportLib::GetCharParameter("CharSearchTxStart",tempUns ))
	charSearchTxStart_var = tempUns;
    else
	charSearchTxStart_var = 0;

    if (DiagSupportLib::GetCharParameter("CharSearchTxStop",tempUns ))
	charSearchTxStop_var = tempUns;
    else
	charSearchTxStop_var = 0;

    if (DiagSupportLib::GetCharParameter("CharSearchTxStep",tempUns ))
	charSearchTxStep_var = tempUns;
    else
	charSearchTxStep_var = 0;

    if (DiagSupportLib::GetCharParameter("CharSearchRxStart",tempUns ))
	charSearchRxStart_var = tempUns;
    else
	charSearchRxStart_var = 0;

    if (DiagSupportLib::GetCharParameter("CharSearchRxStop",tempUns ))
	charSearchRxStop_var = tempUns;
    else
	charSearchRxStop_var = 0;

    if (DiagSupportLib::GetCharParameter("CharSearchRxStep",tempUns ))
	charSearchRxStep_var = tempUns;
    else
	charSearchRxStep_var = 0;

    int tempInt;
    if (DiagSupportLib::GetCharParameter("FreqSel", tempInt))
    {
	freqSel_var = tempInt;
	if (debugPrint())
	    printf("FreqSel char arg = %d\n", freqSel_var);
    }
    else
    {
	freqSel_var = -1;
	printf("FreqSel char arg not found - using default of %d\n", freqSel_var);
    }

    if (DiagSupportLib::GetCharParameter("CharSearchType", tempInt))
    {
	charSearchType_var = tempInt;
	if (debugPrint())
	    printf(" char arg = %d\n", charSearchType_var);
    }
    else
    {
	charSearchType_var = -1;
	printf(" char arg not found - using default of %d\n", charSearchType_var);
    }


    unsigned int exp=0;//, min, max;

    DiagSupportLib::GetTaskLimits("PipePhaseLimit", exp, pipePhase_LLimit_var, pipePhase_HLimit_var, 0, 0, 0);
    if (debugPrint())
	std::cout<<"PipePhaseLimit exp ="<< exp << " pipePhase_LLimit_var = " << pipePhase_LLimit_var << " pipePhase_HLimit_var = " << pipePhase_HLimit_var << std::endl;

    DiagSupportLib::GetTaskLimits("PipeDataLimit", exp, pipeData_LLimit_var, pipeData_HLimit_var, 0, 0, 0);
    if (debugPrint())
	std::cout<<"PipePhaseLimit exp = "<< exp << " pipeData_LLimit_var = " << pipeData_LLimit_var << " pipeData_HLimit_var = " << pipeData_HLimit_var << std::endl;


    initPortPinGroups(iPins);

//    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
//    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
//    Core::Register &reg(hwc.getRegister());  //Used for register access
//
//    Core::HWContext::ResourcePusher slipPush(hwc, rsrc);
//    if (debugPrint())  // && (DEBUG_BITS & DRIVE_ALIGN_DEBUG_INFO))
//	printf("Finding initial UI slip state\n");
//
//    setPerObj->findInitialSlipState(hwc);

    int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;

    if ((freqSel_var < -1) && (freqSel_var > 3))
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

    PinGroupFilter filtGrp(fpgaPortsTX_Pins, 1);
    SlotIPinMLMap slotPinGrpBy12Map(filtGrp.SlotPinMLGroupMap());

    PinGroupFilter allFiltGrp(allMptPins, 1);
    SlotIPinMLMap slotPinGrpAllMap(allFiltGrp.SlotPinMLGroupMap());

    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy12Map.begin(), allPinItr = slotPinGrpAllMap.begin();
	 slotItr!= slotPinGrpBy12Map.end(); slotItr++, allPinItr++)
    {
	//	   int slotNum = (*slotItr).first;
	if (debugPrint())
	    printf("Calibrating slot %d\n", (*slotItr).first);
	utl_IPinML thisSlotIPinMl = ((*slotItr).second);

	slotAllPins = ((*allPinItr).second);
#if 0
	//Init cal data in calfile structure
	switch(freqSel_var)
	{
	case 0:
	    MptInitCalfactors(thisSlotIPinMl, MPT_Pipeline_533MHz_Cal);
	    break;
	case 1:
	    MptInitCalfactors(thisSlotIPinMl, MPT_Pipeline_640MHz_Cal);
	    break;
	case 2:
	    MptInitCalfactors(thisSlotIPinMl, MPT_Pipeline_800MHz_Cal);
	    break;
	case 3:
	    MptInitCalfactors(thisSlotIPinMl, MPT_Pipeline_1066MHz_Cal);
	    break;
	case -1:
	    MptInitCalfactors(thisSlotIPinMl, MPT_Pipeline_533MHz_Cal);
	    MptInitCalfactors(thisSlotIPinMl, MPT_Pipeline_640MHz_Cal);
	    MptInitCalfactors(thisSlotIPinMl, MPT_Pipeline_800MHz_Cal);
	    MptInitCalfactors(thisSlotIPinMl, MPT_Pipeline_1066MHz_Cal);
	    break;
	}
#endif
      	if (runPhaseCal)
	    calStatus |= alignPipePhase(thisSlotIPinMl, true);  //phase cal @533MHz only

      	if (runDataCal)
	    calStatus |= alignPipeData(thisSlotIPinMl);

      	if (runPhaseCal)
	    calStatus |= alignPipePhase(thisSlotIPinMl, false);  //phase cal @640, 800, 1066
    }  //slot loop

    // The real determination of status is done in class DCVBase.  The value
    // returned here can be either pass or fail (but, not abort or incomplete).
    return (DCVAPI::DIAGSTATUS_PASS);

}  //MPT_PipeStageAlign::Execute


void MPT_PipeStageAlign::TaskCleanup(const utl_IPinML& iPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    MP1SetPeriod::instance()->setCalibrationProgram(false);
    PinGroupFilter allFiltGrp(allMptPins, 1);
    SlotIPinMLMap slotPinGrpAllMap(allFiltGrp.SlotPinMLGroupMap());

    for (SlotIPinMLMap::iterator allSlotItr = slotPinGrpAllMap.begin(); allSlotItr!= slotPinGrpAllMap.end(); allSlotItr++)
    {
	if (debugPrint())
	    printf("Clean up slot %d\n", (*allSlotItr).first);

	const Core::Resource rsrc(((*allSlotItr).second).GetFilteredTesterBusResource());
	reg.setResource(rsrc);  //Set reg to current resource

	reg.write(TX_T0_OFFSET_PE, 0);

	reg.write(PE_CH_CMP_PATH_CTL,

		  PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE |
		  PE_CH_CMP_PATH_CTL_SEL_CA_WE | PE_CH_CMP_PATH_CTL_SEL_CA |
		  PE_CH_CMP_PATH_CTL_SEL_CA_SRC  | PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE
		  );

	// Re-enable driver FEA and FD verniers
	reg.write(PE_CH_DA_PATH_CTL,
		PE_CH_DA_PATH_CTL_SEL_FEA_DA | PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE |
		PE_CH_DA_PATH_CTL_SEL_FD_DA  | PE_CH_DA_PATH_CTL_SEL_FD_DA_WE
		);

	//Set all TX clocks back to FULL rate
	setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 0, 0);
	setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 0, 0);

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

	PortRsrcIter portItr(rsrc);
	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(portItr.currInstrInfo())));
        Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	calData.timing.deskew.drivePort.writeDataToHw(hwc); // save to HW
	calData.timing.deskew.comparePort.writeDataToHw(hwc);
	calData.timing.deskew.rxT0OffsetCm.writeDataToHw(hwc);
	calData.timing.deskewSlotOffset.writeDataToHw(hwc);
	calData.timing.clockDivOffset.tx.writeDataToHw(hwc);
	calData.timing.clockDivOffset.atx.writeDataToHw(hwc);

    }  // slot loop
}
