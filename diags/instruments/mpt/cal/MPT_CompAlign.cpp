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
// Module: MPT_CompAlign.cpp
// Description:
//             Implementation of the class for the MPT board compare strobe alignment
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>  //for fabs
#include "MPT_CompAlign.h"  //class definition.

// These header files include various API's useful for diagnostics.

#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "dcvFindLib.h"

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry

#include "common/MPT_CalfileTask.h"
#include "MPT_CalSupport.h"


#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"

#include "support_lib/port_support/PortRsrcIter.h"

#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"  //for MainStreet access.
#include "config/phx_lbrd_mainstreet/MP1_TcalFB.h"  // for MP1_TcalFB

#include "MPT_TCalCommon.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace PHX_MP1;  //for MP1_TcalFB

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    Core::Instrument *lbMod0 = NULL;
    Core::Instrument *lbMod1 = NULL;
    Core::Instrument *curLB = NULL;

    //Map to store pointers to finger cards, indexed by slot number
    std::map <int, MP1_TcalFB*> fingerMap;

    const signed int PIN_FAIL_MAX = 1024; //(PE_CAL_FAIL_CNT_FAIL_CNT >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET) + 1;  //1024
//    signed int HALF_FAIL = 0;
//    signed int FAIL_CNT_MIN = 0;
//    signed int FAIL_CNT_MAX = 0;

    enum { compFD = 0, compFEA = 1 };

    //test IDs
    const int COMP_FINGER_CHECK_TID = 0;
    const int COMP_ALL_FAILS_TID = 1000;
    const int COMP_INIT_FAILS_TID = 2000;
    const int COMP_PORT_DLY_CM_TID = 3000;
    const int COMP_PORT_DLY_FINAL_TID = 4000;
    const int COMP_PIN_FD_DLY_FINAL_TID = 5000;
    const int COMP_PIN_FEA_DLY_FINAL_TID = 6000;
    const int COMP_CAL_RX_BIT_CEL_CALC_TID = 7000;

    const int COMP_VERIFY_BASE_TID     = 1000000;
    const int COMP_VERIFY_TRANS_TID     = 100000;
    const int COMP_VERIFY_PORT_SKEW_TID = 2000000;
    const int COMP_VERIFY_ALL_SKEW_TID = 3000000;
    const int COMP_DEBUG_TID = 100;
    const int COMP_DEBUG2_TID = 200;

    //char param vars
    unsigned int COMP_PORT_DLY_LO_LIM = 0;
    unsigned int COMP_PORT_DLY_HI_LIM = 0;
    unsigned int COMP_FD_INIT_VAL = 0;
    unsigned int COMP_FD_LO_LIM = 0;
    unsigned int COMP_FD_HI_LIM = 0;
    unsigned int COMP_FEA_INIT_VAL = 0;
    unsigned int COMP_FEA_LO_LIM = 0;
    unsigned int COMP_FEA_HI_LIM = 0;

    unsigned int COMP_ALIGN_RTD = 39;    //39 is for MPAT 123

    bool PORT_CHAR_ENABLE = false;
    unsigned int PORT_CHAR_START = 0;
    unsigned int PORT_CHAR_STOP = 0x2000;  //8192
    unsigned int PORT_CHAR_STEP = 0x4;

    bool _logMoreStdfData = false;
    DCV::DLOG_UNIT_ENUM _dlogUnitType = DCV::DLOG_UNIT_INT;

    //DEBUG_BIT char param settings
    const unsigned int COMP_DEBUG_DUMP_PINS = 0x1;
    const unsigned int COMP_DEBUG_DUMP_PORT_INIT   = 0x2;
    const unsigned int COMP_DEBUG_DUMP_PORT_SEARCH = 0x4;
    const unsigned int COMP_DEBUG_DUMP_PORT_INTER  = 0x8;
    const unsigned int COMP_DEBUG_DUMP_PORT_FINAL = 0x10;  //16
    const unsigned int COMP_DEBUG_DUMP_PIN_INIT   = 0x20;  //32
    const unsigned int COMP_DEBUG_DUMP_PIN_FAIL1  = 0x40;  //64
    const unsigned int COMP_DEBUG_DUMP_PIN_FAIL2  = 0x80;  //128
    const unsigned int COMP_DEBUG_DUMP_PIN_FINAL  = 0x100;  //256
    const unsigned int COMP_DEBUG_INT_CHECK = 0x200;  //512

    const unsigned int COMP_DEBUG_CHAR_BP         = 0x400;  //1024

    const unsigned int COMP_DEBUG_DUMP_PORT_OFFSET = 0x800;  //2048

    const unsigned int COMP_DEBUG_VRF_INFO        = 0x1000;  //4096
    const unsigned int COMP_DEBUG_RX_BITCELL      = 0x2000;  //8192

    const unsigned int COMP_DEBUG_DUMP_FD_FEA = 0x8000;  //32768

   char dlogMsg[128];

   enum
   {
       COARSE_STEP = 0,
       MED_STEP,
       FINE_STEP,
       MAX_STEP
   };

    enum {
	COMP_ALL_0s = 0,
	COMP_NOT_ALL_0s,
	COMP_ALL_1s,
	COMP_NOT_ALL_1s,
	COMP_HALF_FAILS
    };

    const signed int COARSE_DLY_STEP = 0x10;  //19.53125pS
    const signed int MED_DLY_STEP = 0x4;  //4.8838125pS
    const signed int FINE_DLY_STEP = 1;  //1.220703125pS

    const signed int RX_PORT2PORT_DEFAULT = 0x333;  //approx 1nS
    const signed int RX_T0_CM_TEST = 0xA00;
    const signed int RX_T0_CM_START = 0xA00;  //0xA00 for MPAT < 36 0x2000; for MPAT 36+
    const signed int RX_T0_CM_STOP = 0x5000;  //0x2A00 for MPAT < 36, 0x3B00;

    int _compAlignCmTestVal = 0;

    const double COMP_ALIGN_COMP_LEVEL = 1.5;
    const double COMP_ALIGN_VIH_PULSE = 2.75;
    const double COMP_ALIGN_VIH_TERM = COMP_ALIGN_COMP_LEVEL;
    const double COMP_ALIGN_VIL_LEVEL = 0.25;
    const double COMP_ALIGN_VTT_LEVEL = COMP_ALIGN_COMP_LEVEL;

    std::map <int, signed int> searchStepInfo;

    bool lbFound = false;  //at least one loadboard found

    std::map<int, int> pinFailVals;
    typedef std::map<int, int>::iterator pinFailItr;

    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
    MP1SetPeriod *setPerObj(MP1SetPeriod::instance());

    enum  compAlignTasks {
	compAlignDeSkew = 0,
	compAlignVerify,
	compAlignChar
    };

    int _compAlignTaskType = compAlignDeSkew;
    bool _logTidByPin = false;
    bool _logTidByPort = false;

    double timeSysLSBpS = 1.220703125e-12;
    double timeSysLSB = timeSysLSBpS * 1e12;
    double peicFdLSB = 2.5e-12;  //nominal

    typedef struct
    {
	int minVal;
	int minChan;
	int maxVal;
	int maxChan;
    } portData;

    typedef std::map<int, std::map<int, int> > pfPerDly;  //[pin][clkdly][failcnt]
    typedef std::map<int, std::map<int, int> >::iterator pfpdItr;
    pfPerDly failCntsPerDelay;

    int _bumpCnt = 0;
};


MPT_CompAlign::MPT_CompAlign()
{
    debugEnable = false;

    int cnt;
    //Null finger pointers
    for (cnt = 0; cnt < 20; cnt++)
	fingerMap[cnt] = NULL;

    for (cnt = 32; cnt < 42; cnt++)
	fingerMap[cnt] = NULL;

   searchStepInfo[COARSE_STEP] = COARSE_DLY_STEP;
   searchStepInfo[MED_STEP] = MED_DLY_STEP;
   searchStepInfo[FINE_STEP] = FINE_DLY_STEP;
}

void MPT_CompAlign::initPinGroups(const utl_IPinML& iPins)
{
    int chNum, slotNum, grpNum = 0;

    //look for loadboard(s) and finger card(s)
    Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

    for(Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr)
    {
	slotNum = slotItr.getSlotId();
	int modNum = (slotNum < 32) ? 0 : 1;

	if (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PINS))
	    printf("slot = %d, modNum = %d\n", slotNum, modNum);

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
	    lbFound = true;
	    if (fingerMap[slotNum] == NULL)
	    {
		fingerMap[slotNum] = MP1_TcalFB::instance(slotNum);
		if (fingerMap[slotNum] == NULL)
		{
		    if ((!simMode) || (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PINS)))
			DCV::GenericDlog::DLog(COMP_FINGER_CHECK_TID, "Check Finger Board",  false,
					       true , true, U_BOOL, "", slotNum, 0);
		}
	    }
	}
	else
	{
	    if ((!simMode) || (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PINS)))
		DCV::GenericDlog::DLog(COMP_FINGER_CHECK_TID, "No Loadboard Found",  false,
				       true , true, U_BOOL, "", slotNum, 0);
	}
    }

    std::set<int> chSlotSet;
    //Populate rsrc from iPins
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    //Iterate over the IPinML to build a sub-groups
    for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
    {
	slotNum = rsrc.getSlotId();
	chNum = rsrc.getInstrRelativeId();

	//Shift slot to upper 16 bits so our set contains slot | channel in UPPER | LOWER 16 bits
	int slotGrpNum = (slotNum << 16) | (chNum);

	if (chSlotSet.find(slotGrpNum) == chSlotSet.end())
	{
	    // we don't want to add the channel if it has been added before
	    PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
	    if (tempPinM.ValidPin())
	    {
		if ((fingerMap[slotNum] != NULL)  || simMode) //(simMode && (slotNum == 4)))
		{
		    grpNum = (chNum % MAX_CHANNELS_PER_BOARD_MP1) / MAX_CHANNELS_PER_PORT_MP1;
		    pinDelayGroups_PinMl[grpNum] += tempPinM;
		    slotGroups_PinMl[grpNum] += tempPinM;
		}  //if fingerMap[slotNum] != NULL
		else
		{
		    if (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PINS))
			printf("slot %d, excluded from calibration due to lack of finger loadboard / finger card\n",
			       slotNum);
		}
	    }
	}
	chSlotSet.insert(slotGrpNum);
    }  //end pin group setup loop


    //   //Copy pin groups into structures
    for (int grpCnt = 0; grpCnt < MAX_PORT_PER_BOARD_MP1; grpCnt++)
    {
	slotGroups[grpCnt].pinSet = UTL_GetInternalPinML(slotGroups_PinMl[grpCnt]);
	pinDelayData[grpCnt].pinSet = UTL_GetInternalPinML(pinDelayGroups_PinMl[grpCnt]);
    }

    // \/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/
    //Test to see if pin stuffing above worked
    if (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PINS))
    {
	int structCnt = 0;

	for (pinDataItr = pinDelayData.begin();
	     pinDataItr != pinDelayData.end();
	     pinDataItr++)
	{
	    //Populate pinDataRsrc from pinDelayData[group].pinSet
	    const Core::Resource pinDataRsrc(pinDataItr->second.pinSet.GetFilteredTesterBusResource());

	    //iterate using pinDelayData[group].pinSet and display contents
	    for(Core::RsrcItemIter chItr(pinDataRsrc); !chItr.atEnd(); ++chItr)
	    {
		m_slot = chItr.getSlotId();
		m_chan = chItr.getInstrRelativeId();
		int absChan = (m_slot * MPT_MAX_PINS_PER_SLOT) + m_chan;
		printf("Found slot %d, channel %d (%d) in pinDelayData struct #%d\n", m_slot, m_chan, absChan, structCnt);
	    }
	    structCnt++;
	}
    }
    // /\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/

	// ========== End of pin group creation ==========
}  //MPT_CompAlign::initPinGroups


static bool SeqSetup(Core::Resource &rsrc)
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

void MPT_CompAlign::loadPat(const utl_IPinML& iPins)
{
    Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

    std::string fileName;
    if ((_compAlignTaskType == compAlignChar) || (_compAlignTaskType == compAlignVerify))
	fileName = GetPatternFilePath("mpt","compAlignChar.pat");
    else
	fileName = GetPatternFilePath("mpt","compAlign.pat");

    Core::Resource rsrcs;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, slotRsrc);

    SeqSetup(slotRsrc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);
//    loader->load(fileName.c_str(), hwc, true);
}

void MPT_CompAlign::startPat(LTXC::Core::HWContext &hwc, char const *seqName)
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

bool MPT_CompAlign::stopPat(LTXC::Core::HWContext &hwc)
{
//    printf("MPT_CompAlign::stopPat  stopping pattern\n");
//    Core::Register &reg(hwc.getRegister());  //Used for register access
//    printf("MPT_CompAlign::stopPat  VGEN_CSR before pat abort = %d\n", reg.read(VGEN_CSR) & 3);
//    printf("<<<<DEBUG before abort>>>> MPAT_FPGA_REV = 0x%X\n", reg.read(MPAT_FPGA_REV));

    loader->abort(hwc);

    return true;
}


//
//MPT_CompAlign::charPortSkew
//
//Vehicle to examine the TX / RX UI relationship
//

LTXC::DCVAPI::DiagStatus MPT_CompAlign::charPortSkew(const utl_IPinML& iPins)
{
    //Set once here - used for whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());  //Used in resource loop

    PinML  tempPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    //set all pins in all groups to pulse
    DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(tempPinML, DIGITAL_LD_MODE_OFF);

    //Set the first pin in each group to terminate
    PinGroupFilter filtFirstPins(iPins, 12);
    utl_IPinML firstPins(filtFirstPins.PinMLGroup());
    for (utl_IPinMLIter pinIter (firstPins.Begin()); !pinIter.End(); pinIter++)
    {
	int chNum= (*pinIter).GetBoardChannel();
	int slotNum = (*pinIter).GetBoardSlot();
	printf("Seting slot %d pin %d to terminate at VIH\n", slotNum, chNum);

	PinML  groupPinML = UTL_GetPinMLFromPgid((*pinIter).GetPgid());
	//set one pins in each group to terminate to VIH
	DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_TERM);
	DIGITAL.SetDriveState(groupPinML, DIGITAL_DRV_STATE_HIGH);
    }

    Core::Resource allPinRsrc(allMptPins.GetFilteredTesterBusResource());

    //loop over all slots and init
    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
	for (PortRsrcIter portItr(*slotItr); !portItr.atEnd(); ++portItr)
	{
	    m_slot = portItr.getSlotId();
	    Core::Resource firstChan((*portItr).getFirstResourceItem());
	    m_chan = firstChan.getInstrRelativeId();
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    slotGroups[portNum].dlogDone[m_slot] = false;

	    reg.setResource(firstChan);  //Set resource for current port

	    reg.write(RX_PORT2PORT_DESKEW, RX_PORT2PORT_DEFAULT);  //Approx 1nS

	    reg.write(PIN_STATE, PIN_STATE_CMP_EN | PIN_STATE_CMP_EN_WE);  //enable fail counting
	}  //Port Itr

	reg.setResource(*slotItr);  //Set reg to current resource

	reg.write(RX_T0_OFFSET_CM, 0);
//	reg.write(RX_T0_OFFSET_PE, 0);

    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

//	if (!simMode)
//	{
//	    startPat(hwc, "myCompSeq10");
//	    { Cosmos::MicroSecDelay::wait(10000); }  //10mS
//	}
    }  //Slot Itr

//    DCV::GenericDlog::DLog(0,0,0,0,0,0,0,
//			   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
//			   DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
//			   "dummy breakpoint after pattern start",  //const char *comment
//			   0);  //const int numDigits=6,

    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
	signed int cmDly = PORT_CHAR_START, cmInc = PORT_CHAR_STEP, cmMax = PORT_CHAR_STOP;
	signed int failCnt;
	bool /*allDone,*/ headerPrint = false;
	do
	{
	    //allDone = true;
	    reg.setResource(*slotItr);  //hwc.getResource());  //Set resource for current port

	    reg.write(RX_T0_OFFSET_CM, cmDly);
//	    reg.write(RX_T0_OFFSET_PE, cmDly);
	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(100); }  //100mS
    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

	    if (!simMode)
	    {
		Core::HWContext::ResourcePusher patPush(hwc, *slotItr);
		startPat(hwc, "myCompSeq10");
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    //Loop over all ports for the current delay setting and get fail count
	    for (PortRsrcIter portItr(*slotItr); !portItr.atEnd(); ++portItr)
	    {
		m_slot = portItr.getSlotId();
		Core::Resource firstChan((*portItr).getFirstResourceItem());
		m_chan = firstChan.getInstrRelativeId();
//		int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

		reg.setResource(*portItr); //Set resource for current port

		if (simMode && (m_chan > 0) && (cmDly == 0x120))
		{
		    //Terminate search in sim
		    failCnt++;
		}
		else
		    failCnt = reg.read(PFC_FAIL_CNT);

		if (debugPrint())
		{
		    if (!headerPrint)
		    {
			printf("Slot  Chan  Delay   Fails   PE_RX_BIT_SHIFT    PE_RX_PHASE   RX_CLK_DLY_OS\n");
			headerPrint = true;
		    }
		    //m_slot, m_chan, cmDly, (cmDly * 1.220702125), failCnt);
		    printf("%2d   %2d   0x%06X  %3d     0x%-6X            0x%-6X         0x%-6X\n",
			   m_slot, m_chan, cmDly, failCnt, reg.read(PE_RX_BIT_SHIFT), reg.read(PE_RX_PHASE), reg.read(RX_CLK_DLY_OS));
		}

		if (debugPrint() & COMP_DEBUG_CHAR_BP)
		{
		    DCV::GenericDlog::DLog(0,0,0,0,0,0,0,
					   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
					   DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
					   "Breakpoint after char step",  //const char *comment
					   0);  //const int numDigits=6,
		}

	    }  //Port Itr

	    cmDly += cmInc;

	} while (cmDly < cmMax);
    }  //Slot Itr

    //Restore pins to pulse
    for (utl_IPinMLIter pinIter (firstPins.Begin()); !pinIter.End(); pinIter++)
    {
	if (debugPrint())
	{
	    int chNum= (*pinIter).GetBoardChannel();
	    int slotNum = (*pinIter).GetBoardSlot();
	    printf("Found slot %d pin %d in filtered pins\n", slotNum, chNum);
	}

	PinML  groupPinML = UTL_GetPinMLFromPgid((*pinIter).GetPgid());
	DIGITAL.SetVih(groupPinML, 2.25);
	DIGITAL.SetDriveState(groupPinML, DIGITAL_DRV_STATE_OFF);
    }

	return DCVAPI::DIAGSTATUS_FAIL;
}  //MPT_CompAlign::charPortSkew

//
//MPT_CompAlign::measPortSkew
//
//
//
//
//Extenal loop is across all instrument groups (ports)
//    slotGroups is:
//         group 0 (chan  0..11,  84..95, etc. of each slot) on all installed slots
//         group 1 (chan 12..23,  96..107, etc. of each slot) on all installed slots
//         etc.
//       There will only be one set of pins active per board at any one time.
//
//Intenal loop loops across slots and this is where the actual measurements are made.

//
//Setup:
//
// 1) Set RX_T0_OFFSET_CM to 0xA00
// 2) Set RX_PORT2PORT_DESKEW to 0x333 (approx 1nS)
// 3) Set up all pins in all ports to pulse from 0.25V to 2.75V.  Since
//    we have the TCAL finger card installed this creates a compound
//    pulse on each port.
// 4) Set the first pin in each port to terminate to a VIH value of 1.5V.
//    This is the pin that will be used to examine the compound pulse.
//
//Cal Steps:
//
// 1) Increase RX_T0_OFFSET_CM until any one pin on any port starts to transition
//    from a ALL_FAILS to NOT ALL_FAILS as seen in PFC_FAIL_COUNT for the first pin
//    of each port.   The number of 1s (fails) is determined by how many repeats are
//    in the pattern.
//
// 2) Now move RX_PORT2PORT_DESKEW until the last pin on each port shows 50% fails
//
//
LTXC::DCVAPI::DiagStatus MPT_CompAlign::measPortSkew(const utl_IPinML& iPins)
{
    int retStatus = DCVAPI::DIAGSTATUS_NO_STATUS;
    unsigned MIN_RX_CM = 7800;

    //Set once here - used for whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());  //Used in resource loop
    Core::Resource firstRsrc =rsrc.getFirstResourceItem();
    LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(firstRsrc.getInstrInfo()));

    PinML  tempPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    //set all pins in all groups to pulse
    DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(tempPinML, DIGITAL_LD_MODE_OFF);

    //loop over all ports and init
    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
	m_slot = portItr.getSlotId();
	Core::Resource firstChan((*portItr).getFirstResourceItem());
	m_chan = firstChan.getInstrRelativeId();
	int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	slotGroups[portNum].dlogDone[m_slot] = false;

	reg.setResource(firstChan);  //Set resource for current port
	reg.write(RX_PORT2PORT_DESKEW, RX_PORT2PORT_DEFAULT);  //Approx 1nS

    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush1(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

	for(Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
	{
	    m_slot = chItr.getSlotId();
	    m_chan = chItr.getInstrRelativeId();

	    reg.setResource(*chItr);  //Set resource for current port

	    reg.write(PIN_STATE, PIN_STATE_CMP_EN | PIN_STATE_CMP_EN_WE);  //enable fail counting
	    pinDelayData[m_slot].pinOK[m_chan] = true;
	    pinDelayData[m_slot].pinDone[m_chan] = false;

	}
    }  //Port Itr

    reg.setResource(rsrc);  //Set reg to current resource
    if (_compAlignTaskType != 0)
    {
	printf(">>>>>DEBUG<<<<< Starting comp align CM search at value %d (0x%X)\n", _compAlignTaskType, _compAlignCmTestVal);
	reg.write(RX_T0_OFFSET_CM, _compAlignCmTestVal);  //Set up for sanity check
    }
    else
	reg.write(RX_T0_OFFSET_CM, _compAlignCmTestVal);  //Set up for sanity check
    //END init

    //Increase RX_T0_OFFSET_CM until any pin on any port shows a change in
    //PFC_FAIL_CNT.  This is currenly set up to expect max fails (20) to start
    //with.  If /we need to start with 0 fails change failExp init value.  To
    //reiterate, we are not looking for a specific fail count, just something
    //other than our original failExp value.
    //
    //Because of the nature of the test, i.e. looking for the first transition
    //over multiple ports on a card, we cannot do a binary search.  Instead
    //we do a multi-phase linear search.  There are three step sizes: 64, 16,
    //and 4.  The final step size is roughly equvilent to 1 clock vernier step.

    bool allDone;
    int tryNum;

    signed int cmDly =  (_compAlignTaskType == compAlignDeSkew) ? _compAlignCmTestVal /*RX_T0_CM_START*/ : calData.timing.deskew.rxT0OffsetCm.accessElement().getD();// - 0x200;

    reg.setResource(rsrc);  //Set resource for current slot
    reg.write(RX_T0_OFFSET_CM, cmDly);
    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

    if (!simMode)
    { Cosmos::MicroSecDelay::wait(10000); } //10mS

    if (_compAlignTaskType == compAlignDeSkew)
    {
 	for (int srchLoop = 0; srchLoop < 3; srchLoop++)
	{
	    signed int cmInc;

	    switch(srchLoop)
	    {
	    case 0: cmInc = 0x100; break;
	    case 1: cmInc = 0x40; break;
	    default: cmInc = 0x4;
	    }

	    tryNum = 0;
	    do
	    {
		m_slot = firstRsrc.getSlotId();
		if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
		    printf("Checking all pins on slot %d for first fail at CM delay of 0x%X, increment = %d\n", m_slot, cmDly, cmInc);

		allDone = false;
		pinFailVals.clear();
		for (int pinSeed = 0; pinSeed < 12; pinSeed++)
		{
		    //Pin 11 has no RX connection from the PEIC to MPAT
		    if (pinSeed == 11)
			continue;

		    if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
			printf("Begin pin setup for seed %d\n", pinSeed);
		    //Set the nth pin in each group to terminate
		    PinGroupFilter filtNthPins(iPins, 12, pinSeed);
		    utl_IPinML nthPins(filtNthPins.PinMLGroup());

		    //If no nth pins, skip this seed
		    if (nthPins.GetNumPins() == 0)
			continue;

		    if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
		    {
			for (utl_IPinMLIter pinIter (nthPins.Begin()); !pinIter.End(); pinIter++)
			    printf("Setting up digital for slot %d channel %d \n", (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel());
		    }

		    PinML  groupPinML = UTL_GetPinMLFromPgid(nthPins.GetPgid());
		    //set nth pin in each group to terminate using VIH
		    DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_TERM);
		    DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_HIGH);

		    if (!simMode)
		    {
			//Wait after setup
			Cosmos::MicroSecDelay::wait(10000);  //10mS

			Core::HWContext::ResourcePusher patPush(hwc, rsrc);
			startPat(hwc, "myCompSeq10");
			Cosmos::MicroSecDelay::wait(10000);  //10mS
			if ((tryNum == 0) && (srchLoop == 0))
			{
			    //__HACK__HACK__  have to re-execute the first time
			    startPat(hwc, "myCompSeq10");
			    Cosmos::MicroSecDelay::wait(10000);  //10mS
			}

		    }

		    //Loop over all ports and check the appropriate pin for max fails
		    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
		    {
			//Iterated over all pins in each port
			for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
			{
			    m_chan = chItr.getInstrRelativeId();
			    m_slot = chItr.getSlotId();
			    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
			    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

			    //For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
			    if ((modChan == pinSeed) && ((pinSeed == 9) && (portNum < 5)))
				continue;

			    if ((modChan == pinSeed) && (pinDelayData[m_slot].pinOK[m_chan]))
			    {
				reg.setResource(*chItr);  //Set resource for current port
				int failCnt = reg.read(PFC_FAIL_CNT);
				pinFailVals[m_chan] = failCnt;
				if (failCnt == 20)
				{
				    if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
				    {
					snprintf(dlogMsg, sizeof(dlogMsg), "DEBUG -- MAX fails found at RX CM delay = 0x%X, increment = %d", cmDly, cmInc);
					DCV::GenericDlog::DLog(COMP_ALL_FAILS_TID,        //const int testID
							       m_slot,        //const int slot
							       m_chan,        //const int channel
							       failCnt,       //value
							       10,        //expected
							       0,      //loLimit
							       20,      //hiLimit
							       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
							       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
							       dlogMsg,  //const char *comment
							       0);  //const int numDigits=6,
				    }
				}
				else
				{
				    if (tryNum == 0)
				    {
					snprintf(dlogMsg, sizeof(dlogMsg), "Found less than  max fails in first iteration: RX CM delay = 0x%X, increment = %d - removing pin from set!", cmDly, cmInc);
					DCV::GenericDlog::DLog(COMP_ALL_FAILS_TID,        //const int testID
							       m_slot,        //const int slot
							       m_chan,        //const int channel
							       failCnt,       //value
							       20,        //expected
							       20,      //loLimit
							       20,      //hiLimit
							       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
							       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
							       dlogMsg,  //const char *comment                                   
							       0);  //const int numDigits=6,
					pinDelayData[m_slot].pinOK[m_chan] = false;
				    }
				    else
				    {
					allDone = true;
					snprintf(dlogMsg, sizeof(dlogMsg), "Check for NOT max fails, RX CM delay = 0x%X, increment = %d", cmDly, cmInc);
					DCV::GenericDlog::DLog(COMP_INIT_FAILS_TID,        //const int testID
							       m_slot,        //const int slot
							       m_chan,        //const int channel
							       failCnt,       //value
							       10,            //expected
							       0,             //loLimit
							       20,            //hiLimit
							       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
							       DCV::DLOG_UNIT_INT,    //const DCV::DLOG_UNIT_ENUM   baseUnit
							       dlogMsg,  //const char *comment
							       0);  //const int numDigits=6,
				    }
				}
			    }

			    if (allDone)
				break;
			}  //rsrc iter
			if (allDone)
			    break;
		    }  //port iter

		    if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
			printf("Setting pins back to pulse\n");

		    //Set the nth pin in this seed back to pulse
		    DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_PULSE);
		    DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_PATTERN);

		    if (allDone)
			break;
		}  //pinseed loop

		if (!allDone)
		{
		    cmDly += cmInc;
		    reg.write(RX_T0_OFFSET_CM, cmDly);
    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(10000);  } //10mS

		    if (reg.read(PFC_FAIL_CNT))
			;  //dummy sync read
		}
		else
		{
		    //back up one step
		    cmDly -= (cmInc * 2);
		    reg.write(RX_T0_OFFSET_CM, cmDly);
    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(10000); } //10mS

		    if (reg.read(PFC_FAIL_CNT))
			;  //dummy sync read

		    if (srchLoop == 2)
		    {
			signed int expVal, measVal;
			if  (_compAlignTaskType == compAlignDeSkew)
			{
			    measVal = cmDly;
			    expVal = 4096;
			}
			else
			{
			    measVal = abs(static_cast<signed int>(calData.timing.deskew.rxT0OffsetCm.accessElement().getD()) - cmDly);
			    expVal = 0;
			}
			signed int loLim =  (_compAlignTaskType == compAlignDeSkew) ? 2560 : 0;
			signed int hiLim =  (_compAlignTaskType == compAlignDeSkew) ? 13840 : 16;  //was 8192 : 16;  //MPAT 36+ needs 1384
			snprintf(dlogMsg, sizeof(dlogMsg), "RX CM value at first NOT max fails");
			DCV::GenericDlog::DLog(COMP_PORT_DLY_CM_TID,        //const int testID
					       m_slot,        //const int slot
					       0,             //const int channel
					       measVal,        //value
					       expVal,         //expected
					       loLim,         //loLimit
					       hiLim,         //hiLimit
					       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
					       DCV::DLOG_UNIT_INT,    //const DCV::DLOG_UNIT_ENUM   baseUnit
					       dlogMsg,  //const char *comment
					       0);  //const int numDigits=6,

			_bumpCnt = 0;
			if (cmDly < MIN_RX_CM)
			{
			    do
			    {
				cmDly += 1536;
				_bumpCnt++;
			    } while (cmDly <= MIN_RX_CM);
			}

			calData.timing.deskew.rxT0OffsetCm.accessElement().setD(cmDly);
		    }
		}

		tryNum++;
	    } while ((!allDone) && (cmDly < RX_T0_CM_STOP));
	}  //search loop

	if (!allDone)
	{
	    snprintf(dlogMsg, sizeof(dlogMsg), "Did not find a transition on any pin - aborting");
	    DCV::GenericDlog::DLog(0,        //const int testID
				   m_slot,        //const int slot
				   m_chan,        //const int channel
				   20,       //value
				   0,        //expected
				   0,      //loLimit
				   0,      //hiLimit
				   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
				   DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
				   dlogMsg,  //const char *comment
				   0);  //const int numDigits=6,
	    return (DCVAPI::DIAGSTATUS_FAIL);
	}
    }  //if _compAlignTaskType == compAlignDeSkew

    //Now that we have the common delay set, do the following:
    //
    //For cal:
    //1) Program RX_PORT2PORT_DESKEW to its defualt value
    //2) Burst the pattern
    //3) Check for fail values on all pins in the port
    //4) Repeat step 3 for all ports
    //5) If any pin shows more than 50% fails then increment RX_PORT2PORT_DESKEW
    //6) Repeat steps 2 - 5 until all pins on all ports show less than
    //   50% fails

    //
    //For verify:
    //1) Program RX_PORT2PORT_DESKEW for each port to its calibrated value
    //2) Burst the pattern
    //3) Check for fail values on all pins in the port
    //4) Repeat step 3 for all ports
    //5) If any pin shows more than 50% fails log an error

    //Loop over all ports for the current delay setting and init
    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
	m_slot = portItr.getSlotId();
	Core::Resource firstChan((*portItr).getFirstResourceItem());
	m_chan = firstChan.getInstrRelativeId();
	int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	slotGroups[portNum].dlogDone[m_slot] = false;
	int wrVal =  (_compAlignTaskType == compAlignDeSkew) ? RX_PORT2PORT_DEFAULT : calData.timing.deskew.comparePort.accessElement()[portNum].getD() - 64;
	slotGroups[portNum].clkDly[m_slot] = wrVal;
	slotGroups[portNum].failCnt[m_slot] = 1;  //used  to keep track of number of failing pins
	slotGroups[portNum].portDone[m_slot] = false;
	slotGroups[portNum].firstTrans[m_slot] = -1;
	slotGroups[portNum].lastTrans[m_slot] = 0;

	//Iterate over all pins in each port
	if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
	{
	    for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
	    {

		m_slot = chItr.getSlotId();
		m_chan = chItr.getInstrRelativeId();

		//Store current RX bit shift value in cal structure
		int modChan = m_chan % MAX_CHANNELS_PER_PORT_MP1;
		int fpgaPort = (m_chan / MAX_CHANNELS_PER_PORT_MP1) * 2;
		if ((modChan == 0) || (modChan == 10))
		{
		    reg.setResource(*chItr);  //Set reg to current resource
		    if (modChan == 10)
			fpgaPort++;
		    int tmpBitCell = reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL;
		    printf("Current FPGA port %d RX bit cell value = %d\n", fpgaPort, tmpBitCell);
		}
	    }  //pin loop
	}
    }  //port loop

    signed int maxClkDly = -1;
    int maxSeed = 12;
    std::map <int, bool> seedDone;
    std::map <int, int> firstTransPins;
    std::map <int, int> lastTransPins;

    for (int cnt = 0; cnt < maxSeed; cnt++)
    {
	seedDone[cnt] = false;
	firstTransPins[cnt] = -1;
	lastTransPins[cnt] = -1;
    }

    int lastTransFound = 0;
    bool outOfRange = false;
    tryNum = 0;

    signed int testId = COMP_PORT_DLY_FINAL_TID;
    if  (_compAlignTaskType == compAlignVerify)
	testId += COMP_VERIFY_BASE_TID;

    do
    {
	allDone = true;
	//Loop over all ports and write the HW with the current delay setting for those not done
	for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	{
	    m_slot = portItr.getSlotId();
	    Core::Resource firstChan((*portItr).getFirstResourceItem());
	    m_chan = firstChan.getInstrRelativeId();
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    signed int &clkDly = slotGroups[portNum].clkDly[m_slot];
	    signed int &failCnt = slotGroups[portNum].failCnt[m_slot];
	    bool &portDone = slotGroups[portNum].portDone[m_slot];

	    if (failCnt != 0)  //(checkPort)
	    {
		reg.setResource(*portItr);  //Set resource for current port

		reg.write(RX_PORT2PORT_DESKEW, clkDly);
		if (!simMode)
		{ Cosmos::MicroSecDelay::wait(100); }  //100uS

		portDone = false;  //reset done flag
		failCnt = 0;  //reset pin counter

		if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
		    printf("Updating port %d RX_PORT2PORT_DESKEW with a value of %d\n", portNum, clkDly);
	    }
	}  //delay setup port loop

	if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
	    printf("Examining all pins for fails\n");

	for (int pinSeed = 0; pinSeed < maxSeed; pinSeed++)
	{
	    //Pin 11 has no RX connection from the PEIC to MPAT
	    if (pinSeed == 11)
		continue;

	    if (seedDone[pinSeed])
		continue;

	    int seedFails = 0;  //keep track of failing pins per seed

	    //Set the nth pin in each group to terminate
	    PinGroupFilter filtNthPins(iPins, 12, pinSeed);
	    utl_IPinML nthPins(filtNthPins.PinMLGroup());

	    //If no nth pins, skip this seed
	    if (nthPins.GetNumPins() == 0)
		continue;

	    PinML  groupPinML = UTL_GetPinMLFromPgid(nthPins.GetPgid());
	    //set nth pin in each group to terminate using VIH
	    DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_TERM);
	    DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_HIGH);

	    if (!simMode)
	    {
		if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
		    printf("Running pattern for pinSeed %d\n", pinSeed);

		Core::HWContext::ResourcePusher patPush(hwc, rsrc);
		startPat(hwc, "myCompSeq10");
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    //Loop over all ports and check the appropriate pin for max fails
	    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	    {
		//Iterated over all pins in each port
		for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
		{
		    m_chan = chItr.getInstrRelativeId();
		    m_slot = chItr.getSlotId();
		    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
		    signed int &clkDly = slotGroups[portNum].clkDly[m_slot];
		    bool &portDone = slotGroups[portNum].portDone[m_slot];
		    signed int &failCnt = slotGroups[portNum].failCnt[m_slot];

		    //For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
		    if ((modChan == pinSeed) && ((pinSeed == 9) && (portNum < 5)))
			continue;

		    if ((modChan == pinSeed) && (!portDone) && (pinDelayData[m_slot].pinOK[m_chan]) && (!pinDelayData[m_slot].pinDone[m_chan]))
		    {
			reg.setResource(*chItr);  //Set resource for current port
			int locFailCnt = reg.read(PFC_FAIL_CNT);
			failCntsPerDelay[m_chan][clkDly] = locFailCnt;

			if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
			{
			    int tmpBitShift = reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL;
			    printf("slot %d chan %d found pin fail value of %d for a clock delay of %d, RX bit shift = %d\n", m_slot, m_chan, locFailCnt, clkDly, tmpBitShift);
			}

			if (locFailCnt > 10)
			{
			    //If we see > 50% fails, mark port as not done and
			    //update overall done as false
			    allDone = false;
			    failCnt++;
			    seedFails++;

			    //If we've had to delay RX by more than 1536 (one UI) we should adjust RX bit shift
			    //to help keep the delay as small as possible
			    if (clkDly > 1536)
			    {
				if ((!slotGroups[portNum].bitCellTweak[m_slot]) && (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER))
				    printf("Port %d is > 1UI delay, setting flag to force change in RX bit shift\n", portNum);
				slotGroups[portNum].bitCellTweak[m_slot] =  true; 
			    }

			    //If we've gone more than 2000 tics beyond the last transition we have a multi-UI jump
			    else if ((clkDly - lastTransFound) > 2000)
			    {
				snprintf(dlogMsg, sizeof(dlogMsg), "Clock delay of %d is > 1000 more than  last transition of %d\n", clkDly, lastTransFound);
				DCV::GenericDlog::DLog(testId,      //const int testID
						       m_slot,      //const int slot
						       m_chan,      //const int channel
						       0,   //value
						       1,        //expected
						       1,         //loLimit
						       1,        //hiLimit
						       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
						       dlogMsg,  //const char *comment
						       0);  //const int numDigits=6,
				outOfRange = true;
 			    }

			    if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
			    {
				snprintf(dlogMsg, sizeof(dlogMsg), "DEBUG --- pin seed %d\n", pinSeed);
				DCV::GenericDlog::DLog(testId,      //const int testID
						       m_slot,      //const int slot
						       m_chan,      //const int channel
						       1,   //value
						       1,        //expected
						       1,         //loLimit
						       1,        //hiLimit
						       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						       DCV::DLOG_UNIT_INT,    //const DCV::DLOG_UNIT_ENUM   baseUnit
						       dlogMsg,  //const char *comment
						       0);  //const int numDigits=6,
			    }
			}
			else
			{
			    if (slotGroups[portNum].firstTrans[m_slot] == -1)
			    {
				if (firstTransPins[portNum] == -1)
				{
				    firstTransPins[portNum] = m_chan;
				    if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
					printf("First transition found on pin %d at a clock delay of 0x%X\n", m_chan, clkDly);
				}
				slotGroups[portNum].firstTrans[m_slot] = clkDly;
			    }
			    if (!portDone)
			    {
				lastTransPins[portNum] = m_chan;
				slotGroups[portNum].lastTrans[m_slot] = clkDly;
			    }

			    pinDelayData[m_slot].pinDone[m_chan] = true;
			}
		    }
		}  //rsrc iter
	    }  //port iter

	    //Set the nth pin in each group back to pulse
	    DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_PULSE);
	    DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_PATTERN);

	    if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
		printf("seedFails for seed %d = %d\n", pinSeed, seedFails);

	    if (seedFails == 0)
		seedDone[pinSeed] = true;
	}  //pinseed loop

	//Loop over all ports and update the delay value for ports not done
	for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	{
	    m_slot = portItr.getSlotId();
	    Core::Resource firstChan((*portItr).getFirstResourceItem());
	    m_chan = firstChan.getInstrRelativeId();
	    int portNum =  m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
 	    signed int &clkDly = slotGroups[portNum].clkDly[m_slot];

	    if (slotGroups[portNum].bitCellTweak[m_slot])
	    {
		clkDly = 500;  //Reset delay for this port
		lastTransFound = 0;  //reset
		slotGroups[portNum].firstTrans[m_slot] = -1;
		slotGroups[portNum].lastTrans[m_slot] = -1;
		int tmpBitShift = 0;

		bool loPortDone = true;
		bool hiPortDone = true;
		//loPort has 0 - 8 on ports 0 - 4, 0 - 7 on ports 5 & 6
		//hiPort has 10 on port 0 - 4, 8 - 10 on ports 5 & 6
		int maxLoPin = (portNum > 4) ? 8 : 9;
		int minHiPin = (portNum > 4) ? 8 : 10;
		//evaluate all pins in current portsss
		for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		{
		    int tmpChan = rItr.getInstrRelativeId();
		    int modChan = tmpChan % MAX_CHANNELS_PER_PORT_MP1;

		    if ((((portNum < 5) && modChan == 9)) || (modChan > 10))
			continue;

		    //check low-order pins
		    if ((modChan < maxLoPin) && (!pinDelayData[m_slot].pinDone[tmpChan]))
		    {
			if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
			    printf("Found pin %d on lower port %d not done!\n", tmpChan, portNum);
			loPortDone = false;
		    }
		    //check pins 8, 9, 10
		    else if ((modChan >= maxLoPin) && (!pinDelayData[m_slot].pinDone[tmpChan]))
		    {
			if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
			    printf("Found pin %d on upper port %d not done!\n", tmpChan, portNum);
			hiPortDone = false;
		    }
		}

		for (Core::RsrcItemIter rItr(*portItr); !rItr.atEnd(); ++rItr)
		{
		    int tmpChan = rItr.getInstrRelativeId();
		    int modChan = tmpChan % LTXC::MAX_CHANNELS_PER_PORT_MP1;

		    if (((modChan == 0) && (!loPortDone)) || ((modChan == minHiPin) && (!hiPortDone)))
		    {
			reg.setResource(*rItr);  //Set resource for current pin
			    
			tmpBitShift = reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL;
			tmpBitShift++;
			if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
			    printf("Updating pin %d RX bit shift to new value of %d\n", tmpChan, tmpBitShift);
			reg.write(PE_RX_BIT_SHIFT, tmpBitShift & PE_RX_BIT_SHIFT_VAL);

			if (debugPrint() & COMP_DEBUG_CHAR_BP)
			{
			    snprintf(dlogMsg, sizeof(dlogMsg), "Updating port %d RX bit shift to new value of %d\n", portNum, tmpBitShift);
			    DCV::GenericDlog::DLog(testId+123,      //const int testID
						   m_slot,      //const int slot
						   m_chan,      //const int channel
						   1,   //value
						   1,        //expected
						   1,         //loLimit
						   1,        //hiLimit
						   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						   DCV::DLOG_UNIT_INT,    //const DCV::DLOG_UNIT_ENUM   baseUnit
						   dlogMsg,  //const char *comment
						   0);  //const int numDigits=6,
			}
		    }
		    //reset all pin flags on current port
		    if (((modChan < minHiPin) && (!loPortDone)) || ((modChan >= minHiPin) && (!hiPortDone)))
			pinDelayData[m_slot].pinDone[tmpChan] = false;  //reset pin flag
		}

		slotGroups[portNum].bitCellTweak[m_slot] = false;
	    }  //if bitcell tweak
	    else if (!slotGroups[portNum].portDone[m_slot])
	    {
		if (slotGroups[portNum].failCnt[m_slot] != 0)
		{
		    if  (_compAlignTaskType == compAlignDeSkew)
			clkDly += 0x10;  //0x40;
		    else
			clkDly += 0x4;
		    if (maxClkDly < clkDly)
			maxClkDly = clkDly;
		}
		else
		{
		    unsigned int &firstTrans = slotGroups[portNum].firstTrans[m_slot];
		    unsigned int &lastTrans = slotGroups[portNum].lastTrans[m_slot];
		    if (debugPrint() & COMP_DEBUG_DUMP_PORT_FINAL)
		    {
			printf("\nPort %d is done!\n", portNum);
			printf("First transition found on channel %d at clock delay of 0x%X (%fpS)\n",  firstTransPins[portNum], firstTrans, firstTrans * timeSysLSB);
			printf("Last transition found on channel %d at clock delay of 0x%X (%fpS)\n", lastTransPins[portNum],  lastTrans, lastTrans * timeSysLSB);
			printf("Delta = 0x%X (%fpS)\n\n", lastTrans - firstTrans, (lastTrans - firstTrans) * timeSysLSB);
		    }
		    if (lastTrans > lastTransFound) 
			lastTransFound = lastTrans;

		    if  (_compAlignTaskType == compAlignDeSkew)
		    {
			snprintf(dlogMsg, sizeof(dlogMsg), "RX port-to-port de-skew\n");
			calData.timing.deskew.comparePort.accessElement()[portNum].setD(lastTrans);

			bool tmpStatus = DCV::GenericDlog::DLog(testId,      //const int testID
					       m_slot,      //const int slot
					       m_chan,      //const int channel
					       lastTrans,   //value
					       1000,        //expected
					       0,   //loLimit
					       3000,        //hiLimit
					       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
					       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
					       dlogMsg,  //const char *comment
					       0);  //const int numDigits=6,

			if ((!tmpStatus) && debugPrint())
			{
			    int modChan = m_chan % MAX_CHANNELS_PER_PORT_MP1;
			    PinGroupFilter filtNthPins(iPins, 12, modChan);
			    utl_IPinML nthPins(filtNthPins.PinMLGroup());

			    PinML  groupPinML = UTL_GetPinMLFromPgid(nthPins.GetPgid());
			    //set nth pin in each group to terminate using VIH
			    DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_TERM);
			    DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_HIGH);

			    DCV::GenericDlog::DLog(4444, m_slot, m_chan,
						   0,0,0,0,
						   DCV::DLOG_SCALE_NONE,
						   DCV::DLOG_UNIT_NONE,
						   "DEBUG BREAKPOINT", 0);
			    //Set the nth pin in each group back to pulse
			    DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_PULSE);
			    DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_PATTERN);
			}
 		    }
		    else
		    {
			snprintf(dlogMsg, sizeof(dlogMsg), "RX port-to-port de-skew verify\n");
			double tempVal = calData.timing.deskew.comparePort.accessElement()[portNum].getD() * timeSysLSBpS;
			double measVal = fabs((lastTrans * timeSysLSBpS) - tempVal);
			double lim = 32 * timeSysLSBpS; //32 * 1.220703125pS = 39.0625pS

			DCV::GenericDlog::DLog(testId,      //const int testID
					       m_slot,      //const int slot
					       m_chan,      //const int channel
					       measVal,     //value
					       0,           //expected
					       -lim,        //loLimit
					       lim,         //hiLimit
					       DCV::DLOG_SCALE_PICO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
					       DCV::DLOG_UNIT_SEC,     //const DCV::DLOG_UNIT_ENUM   baseUnit
					       dlogMsg,  //const char *comment
					       3);  //const int numDigits=6,

			if (debugPrint() & COMP_DEBUG_INT_CHECK)
			{
			    signed int tempVal = static_cast<signed int>(calData.timing.deskew.comparePort.accessElement()[portNum].getD());
			    signed int deltaVal = abs(static_cast<signed int>(lastTrans) - tempVal);
			    DCV::GenericDlog::DLog(testId + COMP_DEBUG_TID,      //const int testID
						   m_slot,      //const int slot
						   m_chan,      //const int channel
						   deltaVal,    //value
						   0,           //expected
						   0,           //loLimit
						   20,          //hiLimit
						   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						   DCV::DLOG_UNIT_INT,    //const DCV::DLOG_UNIT_ENUM   baseUnit
						   "DEBUG - RX pin-to-pin verify integer delta",  //const char *comment
						   0);  //const int numDigits=6,
			}
		    }  //if comp verify

		    slotGroups[portNum].portDone[m_slot] = true;
		}  //if failCnt == 0
	    }  //if !portDone
	}  //port loop

	if (!allDone)
	    tryNum++;

    } while ((!allDone) && (!outOfRange) && (maxClkDly < 0x1000));

    if (debugPrint() & COMP_DEBUG_DUMP_PORT_OFFSET)
    {
	pfpdItr dim1_itr(failCntsPerDelay.begin());
	bool headerPrint = false;
	for (; dim1_itr != failCntsPerDelay.end(); dim1_itr++)
	{
	    std::map<int, int>::iterator dim2_itr((*dim1_itr).second.begin());

	    if (!headerPrint)
	    {
		printf("              ");
		for (; dim2_itr != (*dim1_itr).second.end(); dim2_itr++)
		    printf(" %4d ", (*dim2_itr).first);

		dim2_itr = (*dim1_itr).second.begin();
		printf("\n");
		headerPrint = true;
	    }

	    printf("Channel %2d FC ", (*dim1_itr).first);
	    for (; dim2_itr != (*dim1_itr).second.end(); dim2_itr++)
		printf(" %4d ", (*dim2_itr).second);
	    printf("\n");
	}
    }

    if (maxClkDly >= 0x2000)
    {
	//Loop over all ports and find ports that didn't transition
	for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	{
	    m_slot = portItr.getSlotId();
	    Core::Resource firstChan((*portItr).getFirstResourceItem());
	    m_chan = firstChan.getInstrRelativeId();
	    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	    signed int &clkDly = slotGroups[portNum].clkDly[m_slot];

	    if (!slotGroups[portNum].portDone[m_slot])
	    {
		snprintf(dlogMsg, sizeof(dlogMsg), "RX port-to-port de-skew not found\n");
		DCV::GenericDlog::DLog(COMP_PORT_DLY_FINAL_TID,          //const int testID
				       m_slot,      //const int slot
				       m_chan,      //const int channel
				       clkDly,    //value
				       3000,      //expected
				       768,       //loLimit
				       0x1000,      //hiLimit
				       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
				       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
				       dlogMsg,  //const char *comment
				       0);  //const int numDigits=6,
	    }
	}  //port loop
    }  //if maxClyDly >= 0x1000
 
    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
	//Iterated over all pins in each port
	for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
	{
	    m_slot = chItr.getSlotId();
	    m_chan = chItr.getInstrRelativeId();

	    //Store current RX bit shift value in cal structure
	    int modChan = m_chan % MAX_CHANNELS_PER_PORT_MP1;
	    int fpgaPort = (m_chan / MAX_CHANNELS_PER_PORT_MP1) * 2;
	    if ((modChan == 0) || (modChan == 10))
	    {
		reg.setResource(*chItr);  //Set reg to current resource
		if (modChan == 10)
		    fpgaPort++;
		int tmpBitCell = reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL;
		if (debugPrint() && COMP_DEBUG_RX_BITCELL)
		    printf("Updating cal structure for FPGA port %d with a bit cell value 0f %d\n", fpgaPort, tmpBitCell);
		calData.timing.bitCellVern0.rx.accessElement()[0][fpgaPort].setD(static_cast<double> (tmpBitCell), MP1::BITCELL_VERN0_UI);
	    }
	}  //pin loop
    }

    //Now calculate the RX bit shift values based on the partial UI values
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
	    int fpgaPortNum = portNum * 2;  //used for cal storage index and sim value calculation
	    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    if ((modChan != 0) && (modChan != 10))
		continue;

	    signed int prevPartUI = -1;

	    if (((portNum < 5) && (modChan > 8)) ||
		((portNum > 4) && (modChan > 7)))
		fpgaPortNum++;

	    if (debugPrint() && COMP_DEBUG_RX_BITCELL)
	    { printf("  Calculating RX bit shift for FPGA port %d\n", fpgaPortNum); }

	    int partUiDiffSave = -1;
	    signed int rxBitShiftVal = calData.timing.bitCellVern0.rx.getElement()[0][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI);
	    if (debugPrint() && COMP_DEBUG_RX_BITCELL)
	    { printf("RX starting BIT SHIFT value for FPGA port %d = %d\n", fpgaPortNum, rxBitShiftVal); }	// 32_to_64_porting

	    MPT_TCalFreqs freqObj;
	    freqList &calFrqs = freqObj.calFreqs();
	    for ( freqList::iterator freqItr = calFrqs.begin(); freqItr != calFrqs.end(); freqItr++)
	    {
	       int freqNum = (*freqItr).first;
	       std::string freqName = (*freqItr).second.freqName;
	       double curPer = (*freqItr).second.perVal;
	       signed int tmpPartUI, initPartUI;  //, tmpWholeUI;

	       initPartUI = tmpPartUI = calData.timing.bitCellVern0.rx.getElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_PARTIAL);
	       if (debugPrint() && COMP_DEBUG_RX_BITCELL)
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
		       phaserLLim = 7;  //was 10;
		       phaserHLim = 42;  //was 45;
		       break;
		   case 2:  //800MHz
		       phaserLLim = (1.2 * partUiDiffSave) -15;  
		       phaserHLim = (1.2 * partUiDiffSave) +20;  
		       if (debugPrint() && COMP_DEBUG_RX_BITCELL)
			   printf("channel %d 800MHz partUiDiffSave = %d, phaserLLim = %d, phaserHLim = %d\n", m_chan, partUiDiffSave, phaserLLim, phaserHLim);
		       break;
		   case 3:  //1066MHz
		       phaserLLim = (2.0 * partUiDiffSave) -14;  //was -20;  
		       phaserHLim = (2.0 * partUiDiffSave) +31;  //was +25;  
		       if (debugPrint() && COMP_DEBUG_RX_BITCELL)
			   printf("channel %d 1066MHz partUiDiffSave = %d, phaserLLim = %d, phaserHLim = %d\n", m_chan, partUiDiffSave, phaserLLim, phaserHLim);
		       break;
		   }

		   int bestDiff = 1000;
		   int bestShiftInc = 0;
		   if (debugPrint() && COMP_DEBUG_RX_BITCELL)
		   { printf("    initial tmpPartUI = %d, prevPart UI = %d, partUiDiff = %d, plimhi = %d, plimlo = %d\n",
			    tmpPartUI, prevPartUI, partUiDiff, phaserHLim, phaserLLim); }
		   bool valFound = false;
		   if ((phaserHLim >= partUiDiff) && (partUiDiff >= phaserLLim))
		   {
		       if (debugPrint() && COMP_DEBUG_RX_BITCELL)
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

		       if (debugPrint() && COMP_DEBUG_RX_BITCELL)
		       { printf("    updated tmpPartUI = %d, prevPart UI = %d, partUiDiff = %d, plimhi = %d, plimlo = %d\n",
				tmpPartUI, prevPartUI, partUiDiff, phaserHLim, phaserLLim); }

		       if ((phaserHLim >= partUiDiff) && (partUiDiff >= phaserLLim))
		       {
			   valFound = true;
			   if (debugPrint() && COMP_DEBUG_RX_BITCELL)
			   { printf("    Found bit shift inc of %d for phaser delta value of %d\n", bitShiftInc, partUiDiff); }
		       }
		   } while ((!valFound) && (bitShiftInc < 4));

		   if (!valFound)
		   {
		       if (debugPrint() && COMP_DEBUG_RX_BITCELL)
		       { printf("    didn't find in range, closest was %d out at bit shift inc of %d\n",  bestDiff, bestShiftInc); }
		       bitShiftInc = bestShiftInc;
		   }

		   rxBitShiftVal += bitShiftInc;

		   if (freqNum == 1)  //if 640MHz
		       partUiDiffSave = partUiDiff;

		   if (debugPrint() && COMP_DEBUG_RX_BITCELL)
		   { printf("    Incrementing RX bitshift for FPGA port %d @ %s by %d\n", fpgaPortNum, (*freqItr).second.freqName.c_str(), bitShiftInc); }
	       }
	       else
	       {
		   partUiDiffSave = -1;
	       }

	       if ((_bumpCnt != 0) && (freqNum == 0))  //if 533MHz
	       {
		   rxBitShiftVal -= _bumpCnt;
	       }

	       prevPartUI = initPartUI;

	       const signed int RX_BIT_SHIFT_DEFAULT = 7;
	       const signed int VERN0_WHOLE_EXP     = RX_BIT_SHIFT_DEFAULT;
	       const signed int VERN0_WHOLE_MIN     = simMode ? 0 : 3;
	       const signed int VERN0_WHOLE_MAX     = 20;  //was 15;

	       calData.timing.bitCellVern0.rx.accessElement()[freqNum][fpgaPortNum].setD(rxBitShiftVal, MP1::BITCELL_VERN0_UI);
	       snprintf(dlogMsg, sizeof(dlogMsg), "RX Bit Cell Vernier0 whole UI -- Freq = %s (%fnS per)", (*freqItr).second.freqName.c_str(), curPer * 1e9);
	       DCV::GenericDlog::DLog((freqNum * 100000) + 800,  //RX_Vern0_WHOLE_TID,
				      m_slot, m_chan,
				      calData.timing.bitCellVern0.rx.accessElement()[freqNum][fpgaPortNum].getD(MP1::BITCELL_VERN0_UI),
				      VERN0_WHOLE_EXP, VERN0_WHOLE_MIN, VERN0_WHOLE_MAX,
				      DCV::DLOG_SCALE_NONE, _dlogUnitType,
				      dlogMsg, 0);
	    }  //freq loop
	}  //main resource loop
    }  //port loop

    if ((retStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
	((retStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
	((retStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
	((retStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
	return (DCVAPI::DIAGSTATUS_FAIL);
    else
	return (DCVAPI::DIAGSTATUS_PASS);

}  //MPT_CompAlign::measPortSkew


LTXC::DCVAPI::DiagStatus MPT_CompAlign::calCompPins(const utl_IPinML& iPins, int vernType)
{
    //Set once here - used for whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

//    int retStatus = DCVAPI::DIAGSTATUS_NO_STATUS;

//    const char *vernName = (vernType == compFD) ? "FD" : "FEA";

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());  //Used in resource loop

    //Loop over all ports and init the data structure
    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
	//Iterated over all pins in each port
	for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
	{

	    m_slot = chItr.getSlotId();
	    m_chan = chItr.getInstrRelativeId();

	    pinDelayData[m_slot].pathFD[m_chan] = 0;
	    pinDelayData[m_slot].failCnt[m_chan] = 0;
	    pinDelayData[m_slot].dlogDone[m_chan] = false;

	    reg.setResource(*chItr); //Set resource for current channel

	    reg.write(PE_CH_CMP_DLY, PE_CH_CMP_DLY_CA_FD_WE);  //zero out CMP FD
	}  //pin loop
    }  //port loop

    Core::Resource firstRsrc =rsrc.getFirstResourceItem();
    LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(firstRsrc.getInstrInfo()));

    int maxSeed = 12;
    std::map <int, bool> seedDone;
    for (int pinSeed = 0; pinSeed < maxSeed; pinSeed++)
	seedDone[pinSeed] = false;

    int tryNum = 0;
    bool allDone;
    signed int testId = COMP_PIN_FD_DLY_FINAL_TID;
    if  (_compAlignTaskType == compAlignVerify)
	testId += COMP_VERIFY_BASE_TID;

    do
    {
	allDone = true;

	for (int pinSeed = 0; pinSeed < maxSeed; pinSeed++)
	{

	    //P 11 has no RX connection from the PEIC to MPAT
	    if (pinSeed == 11)
		continue;

	    if (seedDone[pinSeed])
		continue;

	    int seedFails = 0;  //keep track of failing pins per seed

	    //Set the nth pin in each group to terminate
	    PinGroupFilter filtNthPins(iPins, 12, pinSeed);
	    utl_IPinML nthPins(filtNthPins.PinMLGroup());

	    //If no nth pins, skip this seed
	    if (nthPins.GetNumPins() == 0)
		continue;

	    PinML  groupPinML = UTL_GetPinMLFromPgid(nthPins.GetPgid());
	    //set nth pin in each group to terminate using VIH
	    DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_TERM);
	    DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_HIGH);

	    if (!simMode)
	    {
		if (debugPrint() & COMP_DEBUG_DUMP_PIN_FAIL1)
		{
		    printf("Running pattern for pin-to-pin deskew, pinSeed = %d\n", pinSeed);
		}

		Core::HWContext::ResourcePusher patPush(hwc, rsrc);
		startPat(hwc, "myCompSeq10");
		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    //Loop over all ports and check the appropriate pin for max fails
	    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	    {
		//Iterated over all pins in each port
		for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
		{
		    m_chan = chItr.getInstrRelativeId();
		    m_slot = chItr.getSlotId();
		    int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		    int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

		    //For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
		    if ((modChan == pinSeed) && ((pinSeed == 9) && (portNum < 5)))
			continue;

		    if ((modChan == pinSeed) && (pinDelayData[m_slot].pinOK[m_chan]))
		    {
			signed int &pathFD = pinDelayData[m_slot].pathFD[m_chan];
			signed int &failCnt = pinDelayData[m_slot].failCnt[m_chan];
			bool &dlogDone = pinDelayData[m_slot].dlogDone[m_chan];

			if (failCnt < 9)  //need to measure pin?
			{
			    reg.setResource(*chItr);  //Set resource for current port
			    pathFD = reg.read(PE_CH_CMP_DLY) & PE_CH_CMP_DLY_CA_FD;
			    failCnt = reg.read(PFC_FAIL_CNT);
			    allDone = false;
			    seedFails++;

			    pathFD += 1;
			    if (pathFD < PE_CH_CMP_DLY_CA_FD)
			    {
				reg.write(PE_CH_CMP_DLY, (pathFD << PE_CH_CMP_DLY_CA_FD_OFFSET) | PE_CH_CMP_DLY_CA_FD_WE);
				if (debugPrint() & COMP_DEBUG_DUMP_PIN_FAIL1)
				{
				    snprintf(dlogMsg, sizeof(dlogMsg),
					     "channel %d found %d fails at FD value of %d - incrementing FD\n", m_chan, failCnt, pathFD);
				    DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
				}
			    }
			    else
			    {
				failCnt = 100;  //take pin out of loop
				snprintf(dlogMsg, sizeof(dlogMsg), "No transition found");
				DCV::GenericDlog::DLog(testId,      //const int testID
						       m_slot,      //const int slot
						       m_chan,      //const int channel
						       pathFD,      //value
						       0x100,      //expected
						       0x0,       //loLimit
						       0x1E0,      //hiLimit
						       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
						       dlogMsg,  //const char *comment
						       0);  //const int numDigits=6,
			    }
			}  //failCnt < 9
			else if (!dlogDone)
			{
			    if (_compAlignTaskType == compAlignDeSkew)
			    {
				snprintf(dlogMsg, sizeof(dlogMsg), "RX pin-to-pin deskew");
				DCV::GenericDlog::DLog(testId,      //const int testID
						       m_slot,      //const int slot
						       m_chan,      //const int channel
						       pathFD,      //value
						       0x100,       //expected
						       TR_NO_FLOAT, //loLimit
						       0x1E0,       //hiLimit
						       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
						       dlogMsg,  //const char *comment
						       0);  //const int numDigits=6,
			    }
			    else
			    {
				snprintf(dlogMsg, sizeof(dlogMsg), "RX pin-to-pin de-skew retest");
				double lim = 20 * peicFdLSB;  //nominal 2.5pS FD LSB
				double tmpVal = ((static_cast<signed int>(calData.timing.deskew.compare.getElement()[m_chan].getD()) & PE_CH_CMP_DLY_CA_FD) >> PE_CH_CMP_DLY_CA_FD_OFFSET) * peicFdLSB;
				double deltaVal = fabs((pathFD * peicFdLSB) - tmpVal);

				DCV::GenericDlog::DLog(testId,      //const int testID
						       m_slot,      //const int slot
						       m_chan,      //const int channel
						       deltaVal,     //value
						       0,       //expected
						       TR_NO_FLOAT,           //loLimit
						       lim,       //hiLimit
						       DCV::DLOG_SCALE_PICO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
						       DCV::DLOG_UNIT_SEC,    //const DCV::DLOG_UNIT_ENUM   baseUnit
						       dlogMsg,  //const char *comment
						       3);  //const int numDigits=6,

				if (debugPrint() & COMP_DEBUG_INT_CHECK)
				{
				    signed int tmpVal = (static_cast<signed int>(calData.timing.deskew.compare.getElement()[m_chan].getD()) & PE_CH_CMP_DLY_CA_FD) >> PE_CH_CMP_DLY_CA_FD_OFFSET;
				    signed int deltaVal = abs(pathFD - tmpVal);
				    DCV::GenericDlog::DLog(testId + COMP_DEBUG_TID,      //const int testID
							   m_slot,      //const int slot
							   m_chan,      //const int channel
							   deltaVal,    //value
							   0,           //expected
							   0,           //loLimit
							   20,          //hiLimit
							   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
							   DCV::DLOG_UNIT_INT,    //const DCV::DLOG_UNIT_ENUM   baseUnit
							   "DEBUG - RX pin-to-pin verify integer delta",  //const char *comment
							   0);  //const int numDigits=6,
				}
			    }
			    dlogDone = true;

			    if (_compAlignTaskType == compAlignDeSkew)
			    {
			    //Get current FEA val
			    unsigned int feaVal = calData.timing.deskew.compare.getElement()[m_chan].getD();
			    feaVal = (feaVal & PE_CH_CMP_DLY_CA_FEA);
			    pathFD = (pathFD  << PE_CH_CMP_DLY_CA_FD_OFFSET) & PE_CH_CMP_DLY_CA_FD;
			    pathFD += feaVal;
			    if (debugPrint() & COMP_DEBUG_DUMP_PIN_FINAL)
			    {
				printf("Final fail count = %d\n", failCnt);
				printf("Current FEA value = 0x%X (%d)\n", feaVal, feaVal);
				printf("Final combined cal value = 0x%X (%d)\n", pathFD, pathFD);
			    }

			    calData.timing.deskew.compare.accessElement()[m_chan].setD(pathFD);
			    }
			}
		    }  //if modChan == pinSeed
		}  //pin loop
	    }  //port loop

	    //set nth pin in each group to pulse
	    DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_PULSE);
	    DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_PATTERN);

	    if (debugPrint() & COMP_DEBUG_DUMP_PIN_FAIL1)
		printf("seedFails for seed %d = %d\n", pinSeed, seedFails);

	    if (seedFails == 0)
		seedDone[pinSeed] = true;
	}  //pinseed loop

	tryNum++;

    } while ((!allDone) && (tryNum < PE_CH_CMP_DLY_CA_FD));

    //__FIX_ME  is this still needed?
    PinGroupFilter filtFirstPins(iPins, 12);
    utl_IPinML firstPins(filtFirstPins.PinMLGroup());

    //Set all first pins back to pulse
    for (utl_IPinMLIter pinIter (firstPins.Begin()); !pinIter.End(); pinIter++)
    {
	PinML  groupPinML = UTL_GetPinMLFromPgid((*pinIter).GetPgid());
	//set one pins in each group to terminate using VIH
	DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_PULSE);
	DIGITAL.SetDriveState(groupPinML, DIGITAL_DRV_STATE_OFF);
    }

    return DCVAPI::DIAGSTATUS_FAIL;
}  //MPT_CompAlign::calCompPins


LTXC::DCVAPI::DiagStatus MPT_CompAlign::verifyCompPins(const utl_IPinML& iPins, int vernType)
{
    //Set once here - used for whole function
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());  //Used in resource loop
    Core::Resource firstRsrc =rsrc.getFirstResourceItem();

    PinML  tmpPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    DIGITAL.SetVih(tmpPinML, COMP_ALIGN_VIH_PULSE);
    DIGITAL.SetDriveMode(tmpPinML, DIGITAL_DRV_MODE_PATTERN);

    int txDly = 0;
    int txInc = 1;
    int initRxCm = reg.read(RX_T0_OFFSET_CM);
    int newRxCm = initRxCm + 300;
    reg.write(RX_T0_OFFSET_CM, newRxCm);
    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

    if (!simMode)
    { Cosmos::MicroSecDelay::wait(10000); } //10mS

    if (debugPrint() & COMP_DEBUG_VRF_INFO)
	printf("Original RX_T0_OFFSET_CM = %d, new = %d\n", initRxCm, newRxCm);

    m_slot = firstRsrc.getSlotId();  //slotItr.getSlotId();

    bool allDone = true;  //true;
    std::map<int, int> portTxDlys;
    std::map<int, int> pinTxDlys;
    std::map<int, bool> pinStatus;
    std::map <int, portData> portInfo;
    std::map <int, bool> seedDone;
    int firstTrans = -1;
    int latestTrans = -1;
    int stopTxDly = 1024;

    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
	Core::Resource firstPin(portItr.getFirstResourceItem());
	int portNum = firstPin.getInstrRelativeId() / MAX_CHANNELS_PER_PORT_MP1;
	portInfo[portNum].minVal = 10000;
	portInfo[portNum].minChan = -1;
	portInfo[portNum].maxVal = -1;
	portInfo[portNum].maxChan = -1;
	for(Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
	{
	    int chNum = (*chItr).getInstrRelativeId();
	    pinStatus[chNum] = true;
	}
    }

    for (int srchLoop = 0; srchLoop < 3; srchLoop++)
    {
	switch(srchLoop)
	{
	case 0:
	    txInc = 0x40;
	    txDly = 0;
	    break;
	case 1:
	    txDly = firstTrans - (txInc * 2);
	    txInc = 0x10;
	    stopTxDly = firstTrans + 256;
	    break;
	default:
	    txDly = firstTrans - (txInc * 2);
	    txInc = 0x1;
	    stopTxDly = firstTrans + 128;
	}

 	firstTrans = -1;
	latestTrans = -1;
	reg.setResource(rsrc);  //Set resource for current slot
	reg.write(TX_T0_OFFSET_PE, txDly);
    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

	if (!simMode)
	{ Cosmos::MicroSecDelay::wait(10000); } //10mS

	for (int cnt = 0; cnt < MAX_CHANNELS_PER_PORT_MP1; cnt++)
	    seedDone[cnt] = false;

	int tryNum = 0;
	for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
	{
	    Core::Resource firstPin(portItr.getFirstResourceItem());
	    int portNum = firstPin.getInstrRelativeId() / MAX_CHANNELS_PER_PORT_MP1;
	    portTxDlys[portNum] = -1;
	    for(Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
	    {
		int chNum = (*chItr).getInstrRelativeId();
		pinTxDlys[chNum] = -1;
	    }
	}

	do
	{
	    allDone = true;
	    for (int pinSeed = 0; pinSeed < MAX_CHANNELS_PER_PORT_MP1; pinSeed++)
	    {
		if (seedDone[pinSeed])
		    continue;

		int seedFails = 0;  //keep track of failing pins per seed

		//Pin 11 has no RX connection from the PEIC to MPAT
		if (pinSeed == 11)
		    continue;

		if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
		    printf("Begin pin setup for seed %d, allDone = %d\n", pinSeed , int(allDone));

		//Set the nth pin in each group to terminate
		PinGroupFilter filtNthPins(iPins, 12, pinSeed);
		utl_IPinML nthPins(filtNthPins.PinMLGroup());
		Core::Resource nthRsrc(nthPins.GetFilteredTesterBusResource());
		reg.setResource(nthRsrc);
		reg.write(PIN_STATE, PIN_STATE_CMP_EN | PIN_STATE_CMP_EN_WE);  //enable fail counting

		//If no nth pins, skip this seed
		if (nthPins.GetNumPins() == 0)
		    continue;

		if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
		{
		    for (utl_IPinMLIter pinIter (nthPins.Begin()); !pinIter.End(); pinIter++)
			printf("Setting up digital for slot %d channel %d \n", (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel());
		}

		PinML  groupPinML = UTL_GetPinMLFromPgid(nthPins.GetPgid());
		//set nth pin in each group to terminate using VIH
		DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_TERM);
		DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_HIGH);

		if (!simMode)
		{
		    //Wait after setup
		    Cosmos::MicroSecDelay::wait(10000);  //10mS

		    Core::HWContext::ResourcePusher patPush(hwc, rsrc);
		    startPat(hwc, "myCompSeq10");
		    Cosmos::MicroSecDelay::wait(10000);  //10mS
		    if ((tryNum == 0) )  //&& (srchLoop == 0))
		    {
			//__HACK__HACK__  have to re-execute the first time
			startPat(hwc, "myCompSeq10");
			Cosmos::MicroSecDelay::wait(10000);  //10mS
		    }
		}

		//Loop over all ports and check the appropriate pin for max fails
		for (PortRsrcIter portItr(nthRsrc); !portItr.atEnd(); ++portItr)
		{
		    //Iterated over all pins in each port
		    for (Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
		    {
			m_chan = chItr.getInstrRelativeId();
			m_slot = chItr.getSlotId();
			int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
			int portNum = m_chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

			//For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
			if ((modChan == pinSeed) && (((pinSeed == 9) && (portNum < 5)) || (pinSeed == 11)))
			    continue;

			if (!pinStatus[m_chan])
			    continue;

			if (modChan == pinSeed); //&& (pinDelayData[m_slot].pinOK[m_chan]))
			{
			    if (((srchLoop != 2) && (portTxDlys[portNum] != -1)) ||
				((srchLoop == 2) && (pinTxDlys[m_chan] != -1)))
				continue;  //we already have this port/channel

			    reg.setResource(*chItr);  //Set resource for current port
			    int failCnt = reg.read(PFC_FAIL_CNT);
			    if (failCnt >= 512)
			    {
				if ((srchLoop == 0) && (txDly == 0))
				{
				    DCV::GenericDlog::DLog(COMP_VERIFY_BASE_TID + COMP_VERIFY_TRANS_TID + (srchLoop * 100),        //const int testID
							   m_slot,        //const int slot
							   m_chan,        //const int channel
							   failCnt,       //value
							   0,      //expected
							   0,      //loLimit
							   0,      //hiLimit
							   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
							   DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
							   "MAX FAILS found at first search step!",  //const char *comment
							   0);  //const int numDigits=6,
				    pinStatus[m_chan] = false;
				}
				else
				{
				    if (srchLoop != 2)
					portTxDlys[portNum] = txDly;
				    else
				    {
					pinTxDlys[m_chan] = txDly;
					if (pinTxDlys[m_chan] > portInfo[portNum].maxVal)
					{
					    portInfo[portNum].maxVal = pinTxDlys[m_chan];
					    portInfo[portNum].maxChan = m_chan;
					}
					if (pinTxDlys[m_chan] < portInfo[portNum].minVal)
					{
					    portInfo[portNum].minVal = pinTxDlys[m_chan];
					    portInfo[portNum].minChan = m_chan;
					}
				    
				    }

				    if (firstTrans == -1)
					firstTrans = txDly;
				    if (txDly > latestTrans)
					latestTrans = txDly;

				    if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
				    {
					if (srchLoop != 2)
					{
					    snprintf(dlogMsg, sizeof(dlogMsg), "Found port transition point,  TX delay =  %d, increment = %d", portTxDlys[portNum], txInc);
					}
					else
					    snprintf(dlogMsg, sizeof(dlogMsg), "Found pin transition point,  TX delay =  %d, increment = %d", pinTxDlys[m_chan], txInc);
 					DCV::GenericDlog::DLog(COMP_VERIFY_BASE_TID + COMP_VERIFY_TRANS_TID + (srchLoop * 100),        //const int testID
							       m_slot,        //const int slot
							       m_chan,        //const int channel
							       failCnt,       //value
							       10,        //expected
							       0,      //loLimit
							       2048,      //hiLimit - artificial to show reasonable Cpk in Examinator
							       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
							       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
							       dlogMsg,  //const char *comment
							       0);  //const int numDigits=6,
				    }
				}
			    }  //if failCnt > 512
			    else
			    {
   				if (
				    ((srchLoop == 0) && ((pinStatus[m_chan]) && (((txDly + txInc) >= stopTxDly)))) ||
				    //This is an attempt to speed up processing of defective pins
				    ((srchLoop == 2) && ((pinStatus[m_chan]) && (txDly > stopTxDly) &&
							 (((txDly + 5) >= stopTxDly) ||
							  ((txDly - latestTrans) > 10))))
				    )
				{
				    snprintf(dlogMsg, sizeof(dlogMsg), "Transition NOT found at end of allowed TX delay (%d), increment = %d", txDly, txInc);
				    DCV::GenericDlog::DLog(COMP_VERIFY_BASE_TID + COMP_VERIFY_TRANS_TID,        //const int testID
							   m_slot,        //const int slot
							   m_chan,        //const int channel
							   failCnt,       //value
							   513,        //expected
							   513,      //loLimit
							   513,      //hiLimit
							   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
							   DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
							   dlogMsg,  //const char *comment
							   0);  //const int numDigits=6,
				    pinStatus[m_chan] = false;
				}
				else if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
				{
				    snprintf(dlogMsg, sizeof(dlogMsg), "DEBUG -- Fails found at TX delay = 0x%X, increment = %d", txDly, txInc);
				    DCV::GenericDlog::DLog(COMP_VERIFY_BASE_TID + COMP_DEBUG2_TID + 1000 + (srchLoop * 100),        //const int testID
							   m_slot,        //const int slot
							   m_chan,        //const int channel
							   failCnt,       //value
							   10,        //expected
							   0,      //loLimit
							   2048,      //hiLimit - artificial to show reasonable Cpk in Examinator
							   DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
							   DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
							   dlogMsg,  //const char *comment
							   0);  //const int numDigits=6,
				}

				seedFails++;
				allDone = false;
			    }  //else failCnt < 512
			}  //if modChan == pinSeed
		    }  //rsrc iter
		}  //port iter

		if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
		    printf("Setting pins back to pulse\n");

		//Set the nth pin in this seed back to pulse
		DIGITAL.SetVih(groupPinML, COMP_ALIGN_VIH_PULSE);
		DIGITAL.SetDriveMode(groupPinML, DIGITAL_DRV_MODE_PATTERN);

		reg.setResource(nthRsrc);
		reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);  //disable fail counting

		if (seedFails == 0)
		{
		    if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
			printf("no fails found for pinSeed %d\n", pinSeed);

		    seedDone[pinSeed] = true;
		}

	    }  //pinseed loop

	    tryNum++;

	    txDly += txInc;
	    reg.setResource(rsrc);  //Set resource for current slot
	    reg.write(TX_T0_OFFSET_PE, txDly);

    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

	    if (!simMode)
	    { Cosmos::MicroSecDelay::wait(10000); } //10mS

	} while ((!allDone) && (txDly < stopTxDly));  //2048));  //RX_T0_CM_STOP));
    }  //srchLoop

    double timeEngLSB = 1.220703125e-12;
    signed int testId = COMP_VERIFY_BASE_TID;

    std::map<int, int>::iterator fItr(pinTxDlys.begin());
    for(; fItr != pinTxDlys.end(); ++fItr)
    {
	m_chan = (*fItr).first;
	int modChan = m_chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	if ((modChan == 9) || (modChan == 11))
	    continue;

	if (!pinStatus[m_chan])
	    continue;

	double dlyVal = (*fItr).second * timeEngLSB;
	if ((*fItr).second == -1)
	    snprintf(dlogMsg, sizeof(dlogMsg), "transition not found");
	else
	    snprintf(dlogMsg, sizeof(dlogMsg), "TX Delay value at transition");

	if (_logTidByPin)
	    testId = COMP_VERIFY_BASE_TID + m_chan;
	else if (_logTidByPort)
	{
	    int portNum = m_chan / MAX_CHANNELS_PER_PORT_MP1;
	    testId = COMP_VERIFY_BASE_TID + portNum;
	}
	DCV::GenericDlog::DLog(testId,      //const int testID
			       m_slot,      //const int slot
			       m_chan,      //const int channel
			       dlyVal,
			       0,      //expected
			       0,       //loLimit
			       1e-9,      //hiLimit
			       DCV::DLOG_SCALE_PICO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
			       DCV::DLOG_UNIT_SEC,    //const DCV::DLOG_UNIT_ENUM   baseUnit
			       dlogMsg ,  //const char *comment
			       0);  //const int numDigits=6,
    }

    testId = COMP_VERIFY_PORT_SKEW_TID;
    double overallMin = 1000;
    double overallMax = -1;
    std::map <int, portData>::iterator datItr(portInfo.begin());
    for (; datItr != portInfo.end(); datItr++)
    {
	int portNum = (*datItr).first;
	int baseChan = portNum * MAX_CHANNELS_PER_PORT_MP1;
	double portMin = (*datItr).second.minVal * timeEngLSB;
	double portMax = (*datItr).second.maxVal * timeEngLSB;
	double portSpread = portMax - portMin;

	if (portMin < overallMin)
	    overallMin = portMin;
	if (portMax > overallMax)
	    overallMax = portMax;

	if (debugPrint() & COMP_DEBUG_VRF_INFO)
	{
	    printf("Port %d\n", portNum);
	    printf("   Min = %d (%fpS) on channel %d\n", (*datItr).second.minVal, portMin * 1e12, (*datItr).second.minChan);
	    printf("   Max = %d (%fpS) on channel %d\n", (*datItr).second.maxVal, portMax * 1e12, (*datItr).second.maxChan);
	    printf("   Spread = %d (%fpS)\n", (*datItr).second.maxVal - (*datItr).second.minVal, portSpread * 1e12);
	}

	if (_logTidByPort)
	    testId = COMP_VERIFY_PORT_SKEW_TID + portNum;
	DCV::GenericDlog::DLog(testId,      //const int testID
			       m_slot,      //const int slot
			       baseChan,      //const int channel
			       portSpread,
			       0,      //expected
			       TR_NO_FLOAT,     //loLimit - TR_NO_FLOAT tell dlogger this is a 'one-sided' limit
			       100e-12,      //hiLimit
			       DCV::DLOG_SCALE_PICO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
			       DCV::DLOG_UNIT_SEC,    //const DCV::DLOG_UNIT_ENUM   baseUnit
			       "Port spread" ,  //const char *comment
			       0);  //const int numDigits=6,
    }
    double overallSpread = overallMax - overallMin;

    DCV::GenericDlog::DLog(COMP_VERIFY_ALL_SKEW_TID,      //const int testID
			   m_slot,      //const int slot
			   0,      //const int channel
			   overallSpread,
			   0,      //expected
			   TR_NO_FLOAT,     //loLimit - TR_NO_FLOAT tell dlogger this is a 'one-sided' limit
			   200e-12,      //hiLimit
			   DCV::DLOG_SCALE_PICO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
			   DCV::DLOG_UNIT_SEC,    //const DCV::DLOG_UNIT_ENUM   baseUnit
			   "Overall spread" ,  //const char *comment
			   0);  //const int numDigits=6,


    return DCVAPI::DIAGSTATUS_FAIL;  //This is currently ignored by SMC+
}  //verifyCompPins


LTXC::DCVAPI::DiagStatus MPT_CompAlign::Execute(const utl_IPinML& iPins)
{
    using namespace UTL;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    GenericDlog::useRegistry(MPT_cal_Registry);
    GenericDlog::DLogTestTitle("Compare Align");  //NOTE: Need to update to use task name

    int RX_BITSHIFT_OFFSET = 9;

    unsigned int tempInt;
    if (DiagSupportLib::GetCharParameter("CompAlignTaskType", tempInt))
	_compAlignTaskType = tempInt;
    else
	_compAlignTaskType = compAlignDeSkew;

    if (DiagSupportLib::GetCharParameter("CompAlignCmTestStart", tempInt))
	_compAlignCmTestVal = tempInt;
    else
	_compAlignCmTestVal = RX_T0_CM_TEST;


    if (DiagSupportLib::GetCharParameter("CompCalPortDlyLoLim", tempInt))
	COMP_PORT_DLY_LO_LIM = tempInt;
    else
	COMP_PORT_DLY_LO_LIM = 0;

    if (DiagSupportLib::GetCharParameter("CompCalPortDlyHiLim", tempInt))
	COMP_PORT_DLY_HI_LIM = tempInt;
    else
	COMP_PORT_DLY_HI_LIM = 0;

    if (DiagSupportLib::GetCharParameter("CompCalFdInitVal", tempInt))
	COMP_FD_INIT_VAL = tempInt;
    else
	COMP_FD_INIT_VAL = 0;

    if (DiagSupportLib::GetCharParameter("CompCalFdLoLim", tempInt))
	COMP_FD_LO_LIM = tempInt;
    else
	COMP_FD_LO_LIM = 0;

    if (DiagSupportLib::GetCharParameter("CompCalFdHiLim", tempInt))
	COMP_FD_HI_LIM = tempInt;
    else
	COMP_FD_HI_LIM = 0;

    if (DiagSupportLib::GetCharParameter("CompCalFeaInitVal", tempInt))
	COMP_FEA_INIT_VAL = tempInt;
    else
	COMP_FEA_INIT_VAL = 0;

    if (DiagSupportLib::GetCharParameter("CompCalFeaLolim", tempInt))
	COMP_FEA_LO_LIM = tempInt;
    else
	COMP_FEA_LO_LIM = 0;

    if (DiagSupportLib::GetCharParameter("CompCalFeaHiLim", tempInt))
	COMP_FEA_HI_LIM = tempInt;
    else
	COMP_FEA_HI_LIM = 0;

    bool tempBool;
    if (DiagSupportLib::GetCharParameter("CompareCalDebug", tempBool))
	debugEnable = (tempBool == true);
    else
	debugEnable = false;

    if (DiagSupportLib::GetCharParameter("CalDebugBits", tempInt))
	DEBUG_BITS = tempInt;
    else
	DEBUG_BITS = 0;

    if (DiagSupportLib::GetCharParameter("LogTestIdByPin", tempBool))
	_logTidByPin = (tempBool == true);
    else
	_logTidByPin = false;

    if (DiagSupportLib::GetCharParameter("LogTestIdByPort", tempBool))
	_logTidByPort = (tempBool == true);
    else
	_logTidByPort = false;

    if (DiagSupportLib::GetCharParameter("CompCalPortChar", tempBool))
	PORT_CHAR_ENABLE = (tempBool == true);
    else
	PORT_CHAR_ENABLE = false;

    if (DiagSupportLib::GetCharParameter("LogMoreStdfData", tempBool))
	_logMoreStdfData = (tempBool == true);
    else
	_logMoreStdfData = false;

    if (_logMoreStdfData)
	_dlogUnitType = DCV::DLOG_UNIT_NONE;
    else
	_dlogUnitType = DCV::DLOG_UNIT_INT;

    if (DiagSupportLib::GetCharParameter("PortCharStart", tempInt))
	PORT_CHAR_START = tempInt;
    else
	PORT_CHAR_START = 0;

    if (DiagSupportLib::GetCharParameter("PortCharStop", tempInt))
	PORT_CHAR_STOP = tempInt;
    else
	PORT_CHAR_STOP = 0x2000;  //8192

    if (DiagSupportLib::GetCharParameter("PortCharIncr", tempInt))
	PORT_CHAR_STEP = tempInt;
    else
	PORT_CHAR_STEP = 4;

    if (DiagSupportLib::GetCharParameter("RTD", tempInt))
	COMP_ALIGN_RTD = tempInt;
    else
	COMP_ALIGN_RTD = 39;   //39 is for MPAT 123

    if (debugPrint())
	std::cout << "MPT_CompAlign::Execute()" << std::endl;

    if  (_compAlignTaskType == compAlignDeSkew)
    {
	//Init cal data in calfile structure
	MptInitCalfactors(iPins, MPT_ComparePinDeskew_Cal);
	MptInitCalfactors(iPins, MPT_ComparePortDeskew_Cal);
    }

    initPinGroups(iPins);
    initPortPinGroups(iPins, false);

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
//    if (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PIN_INIT))
//	printf("Finding initial UI slip state\n");

//    setPerObj->findInitialSlipState(hwc);


    //Populate allPinRsrc from allMptPins
    Core::Resource allPinRsrc(allMptPins.GetFilteredTesterBusResource());

    if (!lbFound)
    { return (DCVAPI::DIAGSTATUS_FAIL); }
    else
    {
	bool fingerFound = false;  //at least one finger card found

	for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
	{
	    int slotNum = slotItr.getSlotId();

	    if ((fingerMap[slotNum] != NULL) || simMode)
	    {
		fingerFound = true;
		break;
	    }
	}

	if (!fingerFound)
	    return (DCVAPI::DIAGSTATUS_FAIL);
    }

   //Loop on all slots -
    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
	reg.setResource(*slotItr);  //Set reg to current resource

	//configure the Drive Data Differential N channels to receive the data from the P channels.
        //For example in PE0, pin channel 9 and 11 will get the data from pin channel 8 and 10.
        // This is needed because there is no MemCh for ch9,11,21,.. With the folling setting we will be able to
        // get the pattern out using the patterns from the channels neighbor.(ie: ch9 will get the pattern from ch8)
        Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
        diffNegRsrcs &= hwc.getResource(); // only select this segment.
        reg.setResource(diffNegRsrcs);
        // Data Path Ctl
	reg.write(PE_CH_DA_PATH_CTL,
                  PE_CH_DA_PATH_CTL_1_2_POL_WE          |
                  PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   | (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET)
                  );
    }

    PinML  tempPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());  //creat PinML for driver calls

    DIGITAL.Connect(tempPinML, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetVih(tempPinML, COMP_ALIGN_VIH_PULSE);
    DIGITAL.SetVil(tempPinML, COMP_ALIGN_VIL_LEVEL);
    DIGITAL.SetVref(tempPinML, COMP_ALIGN_VTT_LEVEL);
    DIGITAL.SetVoh(tempPinML, COMP_ALIGN_COMP_LEVEL);

    //DIGITAL_DRV_MODE_OFF turns the driver off immediately. This mode overrides the driver pattern control.
    DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_OFF );

    //DIGITAL_LD_MODE_VTT - DUT outputs to be terminated to Vref with a 50 Ohm load under pattern control.
    //The termination is on when the pin driver is off, and off when the pin driver is on.
    DIGITAL.SetLoadMode(tempPinML, DIGITAL_LD_MODE_VTT);

    // DIGITAL_DRV_STATE_OFF turns the driver off.
    // DIGITAL_DRV_STATE_LOW sets the driver to the logic low level (Vil).
    // DIGITAL_DRV_STATE_HIGH sets the driver to the logic high level (Vih).
    DIGITAL.SetDriveState(tempPinML, DIGITAL_DRV_STATE_OFF);

    loadPat(iPins);  //NOTE: This calls set period.

    reg.setResource(hwc.getResource());

    MP1SetPeriod::instance()->setCalibrationProgram(true);
//    MP1DiagPatternLoader::instance()->setPeriod(hwc, 1.875e-9);

    Core::HWContext::ResourcePusher pushit2(hwc, rsrc);  //Populate hwc with slotItr contents
    reg.setResource(hwc.getResource());  //Set reg to current resource

    reg.write(STARTUP_DLY, 0);  //Make sure this is 0
    reg.write(ST_LAT_DLY, 0);  //Make sure this is 0

    //Loop on all slots - setup clock delays
    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
	reg.setResource(*slotItr);  //Set reg to current resource

	if ((_compAlignTaskType == compAlignDeSkew)) // || (_compAlignTaskType == compAlignVerify))
	{
	    reg.write(T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset
	    reg.write(RX_T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset

	    reg.write(RX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
	    reg.write(RX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset

	    reg.write(PE_CH_CMP_DLY, PE_CH_CMP_DLY_CA_FD_WE);  //Set FD to 0

	    //is this still needed?
	    reg.write(RT_DELAY, COMP_ALIGN_RTD);
	}

	//Disable CMP FEA for now, make sure FD is engaged.
	unsigned int wrDat = PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE;

	wrDat |= (PE_CH_CMP_PATH_CTL_SEL_CA | PE_CH_CMP_PATH_CTL_SEL_CA_WE);
	wrDat |= (PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE);
	wrDat |= (PE_CH_CMP_PATH_CTL_SEL_CA_SRC | PE_CH_CMP_PATH_CTL_SEL_CA_SRC);

	reg.write(PE_CH_CMP_PATH_CTL, wrDat);
    }  //slot loop

    int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;

    //
    //Step 1: Adjust board-wide RX DLY for all ports
    //

    if (PORT_CHAR_ENABLE)
    {
	calStatus |= charPortSkew(iPins);
	if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
	    ((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
	    ((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
	    ((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
	    return (DCVAPI::DIAGSTATUS_FAIL);
	else
	    return (DCVAPI::DIAGSTATUS_PASS);
    }

    switch (_compAlignTaskType)
    {
    case compAlignDeSkew:
	DCV::GenericDlog::DLogSubtitle("De-skew RX port-to-port delay");
	break;
//    case compAlignVerify:
//	DCV::GenericDlog::DLogSubtitle("Verify RX port-to-port de-skew repeatability");
//	break;
    case compAlignChar:
	DCV::GenericDlog::DLogSubtitle("Char RX port-to-port de-skew");
	break;
    }

    if (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PIN_INIT))
	printf("Checking UI slip state before port-to-port de-skew\n");

    MP1SetPeriod::instance()->setCalibrationProgram(false);
    Core::HWContext::ResourcePusher pushit4(hwc, rsrc);  //Populate hwc with slotItr contents
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

    //Measure initial port-to-port skew
    PinGroupFilter filtGrp(iPins, 1);
    SlotIPinMLMap slotPinGrpBy1Map(filtGrp.SlotPinMLGroupMap());
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ )
    {
	int slotNum = (*slotItr).first;
//	printf("calibrating slot %d\n", slotNum);

	utl_IPinML thisSlotIPinMl = ((*slotItr).second);

	Core::Resource thisSlotRsrc(thisSlotIPinMl.GetFilteredTesterBusResource());
	Core::HWContext::ResourcePusher pushitForThisSlot(hwc, thisSlotRsrc);
//	if (_txBitShiftOffset != 0)
	{
	    for (PortRsrcIter portItr(thisSlotRsrc); !portItr.atEnd(); ++portItr)
	    {
		Core::RsrcItemIter rItr(*portItr);

		int m_slot = rItr.getSlotId();
		int m_chan = rItr.getInstrRelativeId();
		Core::HWContext::ResourcePusher slotPush(hwc, *rItr);  //Populate hwc with slotItr contents
		reg.setResource(hwc.getResource());  //Set reg to current resource

		if (debugEnable)
		    printf("Initializing slot %d, channel %d\n", m_slot, m_chan);
		int initRXbitshift = reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL;
		if (debugEnable)
		    printf("    Initial PE_RX_BIT_SHIFT = %d\n", initRXbitshift);
		reg.write(PE_RX_BIT_SHIFT, initRXbitshift + RX_BITSHIFT_OFFSET);  //txBitShiftOffset);
		if (debugEnable)
		    printf("    New PE_RX_BIT_SHIFT = %d\n", initRXbitshift + RX_BITSHIFT_OFFSET);  //_txBitShiftOffset);
	    }
	}

	if (debugEnable)
	    printf("_compAlignTaskType = %d\n", _compAlignTaskType);

	if ((fingerMap[slotNum] != NULL) || simMode)
	{ 
	    if ((_compAlignTaskType == compAlignDeSkew)) // || (_compAlignTaskType == compAlignVerify))
	    { calStatus |= measPortSkew(thisSlotIPinMl); }
// 	    else if (_compAlignTaskType == compAlignVerify)
//	    { calStatus |= verifyPortSkew(thisSlotIPinMl); }
	}
	else
	{
	  if (fingerMap[slotNum] == NULL)
	      printf("No finger found for slot %d!!!!!!!!\n", slotNum);
	}
    }

    switch (_compAlignTaskType)
    {
    case compAlignDeSkew:
	snprintf(dlogMsg, sizeof(dlogMsg), "De-skew RX pin-to-pin delay");
	break;
    case compAlignVerify:
	snprintf(dlogMsg, sizeof(dlogMsg), "Verify RX pin-to-pin de-skew");
	break;
    case compAlignChar:
	snprintf(dlogMsg, sizeof(dlogMsg), "Verify RX pin-to-pin delay");
	break;
    }

    DCV::GenericDlog::DLogSubtitle(dlogMsg);

    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ )
    {
	int slotNum = (*slotItr).first;
//	printf("calibrating slot %d\n", slotNum);

	utl_IPinML thisSlotIPinMl = ((*slotItr).second);

	if ((fingerMap[slotNum] != NULL) || simMode)
	{
	    if ((_compAlignTaskType == compAlignDeSkew))  // || (_compAlignTaskType == compAlignVerify))
	    {
		calStatus |= calCompPins(thisSlotIPinMl, compFD);  //Calibrate FD
//		calStatus |= calCompPins(thisSlotIPinMl, compFEA);  //Calibrate FEA
	    }
 	    else if (_compAlignTaskType == compAlignVerify)
	    { calStatus |= verifyCompPins(thisSlotIPinMl, compFD); }
	}
    }

    if ((debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_FD_FEA)) && (_compAlignTaskType == compAlignDeSkew))
    {
	for(pinDataItr = pinDelayData.begin();
	    pinDataItr != pinDelayData.end();
	    pinDataItr++)
	{
	    //Populate groupPinsRsrc from pinDelayData[group].pinSet
	    Core::Resource pinDataRsrc(pinDataItr->second.pinSet.GetFilteredTesterBusResource());

	    for(Core::RsrcItemIter chItr(pinDataRsrc); !chItr.atEnd(); ++chItr)
	    {
		m_slot = chItr.getSlotId();
		m_chan = chItr.getInstrRelativeId();
		int tChan = (m_slot * MAX_CHANNELS_PER_BOARD_MP1) + m_chan;
		printf("DEBUG - Stored value for slot %d, channel %d (%d), FD = %d (0x%X), FEA = %d (0x%X)\n",
		       m_slot, m_chan, tChan,
		       pinDataItr->second.pathFD[tChan],
		       pinDataItr->second.pathFD[tChan],
		       pinDataItr->second.pathFEA[tChan],
		       pinDataItr->second.pathFEA[tChan]);
	    }
	}
    }

    if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
	((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
	((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
	((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
 	return (DCVAPI::DIAGSTATUS_FAIL);
    else
	return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_CompAlign::Execute

void MPT_CompAlign::TaskCleanup(const utl_IPinML& iPins)
{
    if (debugPrint())
	printf("Executing MPT_BitCellAlign::TaskCleanup\n");

    MP1SetPeriod::instance()->setCalibrationProgram(false);
    //Populate groupRsrc from iPins
    Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);

//   stopPat(hwc);
}
