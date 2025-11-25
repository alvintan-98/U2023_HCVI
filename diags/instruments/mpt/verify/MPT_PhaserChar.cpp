//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2015 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_TimingChar.h
// Description:
//             Class defintion for MPT phaser characterization.
//
// History:
//           2015/05/11  Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
//#include "verify/MPT_PhaserChar.h"  //class definition.

// These header files include various API's useful for diagnostics.

#include "manager/ThreadInfo.h"

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Verify_TestID_Registry.h"  // for MPT_Verify_Registry

#include "common/MPT_CalfileTask.h"


#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"

#include "testerbus/manager/TesterBusIf.h"                      // for TesterBusIf
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/port_support/PortRsrcIter.h"

#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "verify/MPT_PhaserChar.h"
#include "dcvFindLib.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace PHX_MP1;

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {

    void setupCaptureMemory(Core::HWContext &hwc,
			    unsigned const capStartAddr, unsigned const length)
    {
	unsigned const captureType = 1;   // corresponds with reg CLC_PTR bit 29 (DATA_MD)
	// TODO:  Clear capture memory ?

	//----------------------------------------------------
	// Sequencer setup
	//----------------------------------------------------
	Core::Resource rsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
	    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
	    reg.setResource(*sItr);

	    reg.write(CSC_DATA_PTR, capStartAddr);
	    reg.write(CGEN_DATA_LEN, length);  // limit how many vectors to capture

	    //Clear BUSY bit in CSC_CSR
	    //reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
	    reg.write(CSC_CSR, CSC_CSR_CSC_RST);

	    //Setup triggers/arms to trig always for DC, not FC
	    if (captureType == 1) {
		reg.write(CGEN_INPUT_FILT_CSR,
			  CGEN_INPUT_FILT_CSR_QUAL_WE                |
			  0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
			  1 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC always
			  CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
			  2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
			  1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

		//Setup triggers/arms to trig always for FC, not DC
	    } else {
		reg.write(CGEN_INPUT_FILT_CSR,
			  CGEN_INPUT_FILT_CSR_QUAL_WE                |
			  1 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // FC always
			  0 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // disable DC
			  CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
			  2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
			  1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always
	    }
	}

	return;
    }

    typedef std::map<int, int> pinFailDat;  //fails per pin
    typedef struct
    {
	bool anyFail;
	pinFailDat failDat;
    } pinInfo;

    typedef std::map<int, pinInfo> phaserFailDat;  //per phaser setting

    phaserFailDat dataPinFailDat;
    phaserFailDat clkPinFailDat;

    void findRxFailPin(Core::HWContext &hwc, int curPhaser)
    {
	LTXC::Core::RsrcItemIter rsrcItr(hwc.getResource());
	Core::Register &reg(hwc.getRegister());  //Used for register access

	for (; !rsrcItr.atEnd(); ++rsrcItr)
	{
	    reg.setResource(*rsrcItr);
	    int tmpChan = (*rsrcItr).getInstrRelativeId();
	    int modChan = tmpChan % 12;
	    int failCnt = reg.read(PFC_FAIL_CNT) & PFC_FAIL_CNT_VAL;
	    if (curPhaser != -1)
	    {
		if (failCnt > 0)
		{
//		    printf("Found channel %d fail count of %d, PE_RX_PHASE = %d\n",
//			   modChan, failCnt,
//			   (reg.read(PE_RX_PHASE) & PE_RX_PHASE_VAL) >> PE_RX_PHASE_VAL_OFFSET);
		    if (modChan < 10)
		    {
			dataPinFailDat[curPhaser].anyFail = true;
			dataPinFailDat[curPhaser].failDat[modChan] = failCnt;
		    }
		    else
		    {
			clkPinFailDat[curPhaser].anyFail = true;
			clkPinFailDat[curPhaser].failDat[modChan] = failCnt;
		    }
		}
	    }
	}  //resource loop
    }  //findRxFailPin

    int findTxFailPin(Core::HWContext &hwc, Core::Resource &rxRsrc, int curPhaser)
    {
	LTXC::Core::RsrcItemIter sweepItr(hwc.getResource());
	LTXC::Core::RsrcItemIter rxItr(rxRsrc);  //hwc.getResource());
	Core::Register &reg(hwc.getRegister());  //Used for register access

	int totalFailCnt = 0;
	for (; !rxItr.atEnd(); ++rxItr, ++sweepItr)
	{
	    reg.setResource(*rxItr);
	    int rxChan = (*rxItr).getInstrRelativeId();
	    int modChan = rxChan % 12;
	    if (modChan > 8)
		continue;

	    int failCnt = (reg.read(PFC_FAIL_CNT) & PFC_FAIL_CNT_VAL) >> PFC_FAIL_CNT_VAL_OFFSET;
//	    printf("Channel %d shows %d fails\n", rxChan, failCnt);
	    totalFailCnt += failCnt;
	}  //resource loop

	return(totalFailCnt);
    }  //findTxFailPin

    int _freqSelVar;
    unsigned int _rxPortSelVar, _txPortSelVar;
    unsigned int _RxT0_dly = 500;
    int _phaserStart = -1;
    int _phaserStop = -1;
    unsigned int _phaserInc = 1;
    unsigned int _dumpLen = 32;
    bool _useOffsetPat = false;
    double _periodValue = 1.875e-9;

    bool _perLoop = false;
    double _startPeriod = 937.5e-12;
    double _stopPeriod = 1.875e-9;
    bool _sweepRxPhase = true;

    // Generic exception Handler:  Catches most exceptions, prints the message and
    // iterator context, and does not-rethrow, so diag execution can continue.
    void HANDLE_EXCEPTION(int phaserVal, std::exception e, utl_IPinML iPins)
    {
	char dlogMsg[512];
	snprintf(dlogMsg, sizeof(dlogMsg),
		 "Caught exception for phaser value %d and continuing:  %s",
		 phaserVal, e.what());
	// Since the driver didn't tell us which slot had a problem when it
	// threw an exception, Dlog a fail for every affected slot.
	int previousSlot = -1;
	for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
	    int slot = (*pIter).GetBoardSlot();
	    if (slot == previousSlot) {
		continue;
	    }
	    previousSlot = slot;
	    GenericDlog::DLogFailMessage(slot, TR_NO_INT /*chan*/,
					 0 /*test ID*/,
					 dlogMsg, "");
	}  // for pIter
    }

};


MPT_PhaserChar::MPT_PhaserChar()
{
}

void MPT_PhaserChar::TaskSetup(const utl_IPinML&)
{};

void MPT_PhaserChar::TaskCleanup(const utl_IPinML&)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();

    loader->abort(hwc);
    loader->unload(hwc);
};


void MPT_PhaserChar::initTest() //const utl_IPinML& iPins)
{
    if (debugPrint()) 
	printf("executing MPT_CompAlignVrf::initTest\n");
    bool n;

    if (DiagSupportLib::GetCharParameter("CharDebug", n ))
	debugEnable = (n == true);
    else
	debugEnable = false;
 
    unsigned int debugBits;
    if (DiagSupportLib::GetCharParameter("CharDebugBits", debugBits))
	DEBUG_BITS = debugBits;
    else
	DEBUG_BITS = 0;

    unsigned int tmpUns;
    if (DiagSupportLib::GetCharParameter("RxPortSelect", tmpUns))
    {
	_rxPortSelVar = tmpUns;
	if (_rxPortSelVar > 3)
	  _rxPortSelVar  = 3;
	if (debugPrint()) 
	    std::cout << "_rxPortSelVar = " << _rxPortSelVar << std::endl;
    }
    else
    {
	_rxPortSelVar = 0;
	std::cout << "char param RxPortSelect  not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("TxPortSelect", tmpUns))
    {
	_txPortSelVar = tmpUns;
	if (_txPortSelVar > 3)
	  _txPortSelVar  = 3;
	if (debugPrint()) 
	    std::cout << "_txPortSelVar = " << _txPortSelVar << std::endl;
    }
    else
    {
	_txPortSelVar = 0;
	std::cout << "char param TxPortSelect  not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("RxT0", tmpUns))
    {
	_RxT0_dly = tmpUns;
	if (debugPrint()) 
	    std::cout << "_RxT0_dly = " << _RxT0_dly << std::endl;
    }
    else
    {
	_freqSelVar = 0;
	std::cout << "char param RxT0 not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("DumpLength", tmpUns))
    {
	_dumpLen = tmpUns;
	if (debugPrint()) 
	    std::cout << "_dumpLen = " << _dumpLen << std::endl;
    }
    else
    {
	_dumpLen = 0;
	std::cout << "char param DumpLength  not found" << std::endl;
    }

    int tmpInt;
    if (DiagSupportLib::GetCharParameter("FrequencySelect", tmpInt))
    {
	_freqSelVar = tmpInt;
	if (debugPrint()) 
	    std::cout << "_freqSelVar = " << _freqSelVar << std::endl;
    }
    else
    {
	_freqSelVar = 0;
	std::cout << "char param FrequencySelect  not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("PhaserStart", tmpInt))
    {
	_phaserStart = tmpInt;
	if (debugPrint()) 
	    std::cout << "_phaserStart = " << _phaserStart << std::endl;
    }
    else
    {
	_phaserStart = -1;
	std::cout << "char param PhaserStart not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("PhaserStop", tmpInt))
    {
	_phaserStop = tmpInt + 1;
	if (debugPrint()) 
	    std::cout << "_phaserStop = " << _phaserStop << std::endl;
    }
    else
    {
	_phaserStop = -1;
	std::cout << "char param PhaserStop not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("PhaserInc", tmpUns))
    {
	_phaserInc = tmpUns;
	if (debugPrint()) 
	    std::cout << "_phaserInc = " << _phaserInc << std::endl;
    }
    else
    {
	_phaserInc = 1;
	std::cout << "char param PhaserInc not found" << std::endl;
    }

    bool tmpBool;
    if (DiagSupportLib::GetCharParameter("UseOffsetPat", tmpBool))
    {
	_useOffsetPat = tmpBool;
	if (debugPrint()) 
	    std::cout << "_useOffsetPat = " << _useOffsetPat << std::endl;
    }
    else
    {
	_useOffsetPat = false;
	std::cout << "char param UseOffsetPat not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("PeriodLoop", tmpBool))
    {
	_perLoop = tmpBool;
	if (debugPrint()) 
	    std::cout << "_perLoop = " << _perLoop << std::endl;
    }
    else
    {
	_perLoop = false;
	std::cout << "char param PeriodLoop not found" << std::endl;
    }

    double tmpDbl;
    if (DiagSupportLib::GetCharParameter("TestPeriod", tmpDbl))
    {
	_periodValue = tmpDbl;
	if (debugPrint()) 
	    std::cout << "_periodValue = " << _periodValue << std::endl;
    }
    else
    {
	_periodValue = 1.875e-9;
	std::cout << "char param TestPeriod not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("StartPeriod", tmpDbl))
    {
	_startPeriod = tmpDbl;
	if (debugPrint()) 
	    std::cout << "_startPeriod = " << _startPeriod << std::endl;
    }
    else
    {
	_startPeriod = 937.5e-12;
	std::cout << "char param StartPeriod not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("StopPeriod", tmpDbl))
    {
	_stopPeriod = tmpDbl;
	if (debugPrint()) 
	    std::cout << "_stopPeriod = " << _stopPeriod << std::endl;
    }
    else
    {
	_stopPeriod = 1.875e-9;
	std::cout << "char param StopPeriod not found" << std::endl;
    }

    if (DiagSupportLib::GetCharParameter("SweepRxPhase", tmpBool))
    {
	_sweepRxPhase = tmpBool;
	if (debugPrint()) 
	    std::cout << "_sweepRxPhase = " << _sweepRxPhase << std::endl;
    }
    else
    {
	_sweepRxPhase = true;
	std::cout << "char param SweepRxPhase not found" << std::endl;
    }
}

LTXC::DCVAPI::DiagStatus MPT_PhaserChar::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(MPT_vrf_Registry);

    int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    initTest(); // Get the Characterization parameters from the xml file.

    unsigned regAddr        = PE_RX_PHASE;
    unsigned bitfieldMask   = PE_RX_PHASE_VAL;
    unsigned bitfieldOffset = PE_RX_PHASE_VAL_OFFSET;
    std::string regName     = "PE_RX_PHASE";
    if (! _sweepRxPhase) {
      regAddr        = PE_TX_PHASE;
      bitfieldMask   = PE_TX_PHASE_VAL;
      bitfieldOffset = PE_TX_PHASE_VAL_OFFSET;
      regName        = "PE_TX_PHASE";
    }
    printf("regAddr = %d\n", regAddr);

    double perVal = 1.875e-9;
    if (_freqSelVar == -1)
    {
	perVal = _periodValue;
	printf("Running at %5.3fnS period\n", perVal * 1e9);
    }
    else
    {
	printf("\n<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>\n");
	printf("<<<<<<< NOTE: Using FrequencySelect >>>>>\n");
	printf("<<<<<<< PeriodValue is over-ridden! >>>>>\n");
	printf("<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>\n\n");
	switch (_freqSelVar)
	{
	case 0:
	    perVal = 1.875e-9;  //533MHz
	    printf("Running at 533MHz (1.875nS)\n");
	    break;
	case 1:
	    perVal = 1.5625e-9;  //640MHz
	    printf("Running at 640MHz (1.5625nS)\n");
	    break;
	case 2:
	    perVal = 1.25e-9;  //800MHz
	    printf("Running at 800MHz (1.25nS)\n");
	    break;
	case 3:
	    perVal = 0.9375e-9;  //1066MHz
	    printf("Running at 1066MHz (0.9375nS)\n");
	    break;
	case 4:
	    perVal = 1.71875e-9;  //582MHz
	    printf("Running at 582MHz (1.71875nS)\n");
	    break;
	case 5:
	    perVal = 1.40625e-9;  //711MHz
	    printf("Running at 711MHz (1.40625nS)\n");
	    break;
	case 6:
	    perVal = 1.09375e-9;  //911MHz
	    printf("Running at 911MHz (1.09375nS)\n");
	    break;
	default:
	    perVal = 1.875e-9;  //533MHz
	    break;
	}
    }

    MP1SetPeriod *setPerObj = MP1SetPeriod::instance();
    setPerObj->setCalibrationProgram(false);
//    MP1SetPeriod::instance()->setCalibrationProgram(true);

    MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();

    //dummy pat load
    std::string tempFilePath = GetPatternFilePath("mpt","align_check.pat");
    loader->load(tempFilePath.c_str(), hwc, true);
    loader->abort(hwc);
    loader->unload(hwc);

//    loader->setPeriod(hwc, perVal);  //try moving after pat load

    std::string patName = GetPatternFilePath("mpt");

    switch(_rxPortSelVar)
    {
    case 0:
	if (_useOffsetPat)
	    patName += "phaser_prbs9_offset40_port0.pat";
	else
	    patName += "phaser_prbs9_port0.pat";
	break;
    case 1:
	if (_useOffsetPat)
	    patName += "phaser_prbs9_offset40_port1.pat";
	else
	    patName += "phaser_prbs9_port1.pat";
	break;
    case 2:
	if (_useOffsetPat)
	    patName += "phaser_prbs9_offset40_port2.pat";
	else
	    patName += "phaser_prbs9_port2.pat";
	break;
    case 3:
	if (_useOffsetPat)
	    patName += "phaser_prbs9_offset40_port3.pat";
	else
	    patName += "phaser_prbs9_port3.pat";
	break;
    case 4:
	if (_useOffsetPat)
	    patName += "phaser_prbs9_offset_port4.pat";
	else
	    patName += "phaser_prbs9_port4.pat";
	break;
    case 5:
	if (_useOffsetPat)
	    patName += "phaser_prbs9_offset_port5.pat";
	else
	    patName += "phaser_prbs9_port5.pat";
	break;
    case 6:
	if (_useOffsetPat)
	    patName += "phaser_prbs9_offset_port6.pat";
	else
	    patName += "phaser_prbs9_port6.pat";
	break;
    default:
	patName = "noPat";
    }

    printf("Using pattern %s\n", patName.c_str());
    //NOTE: having 'false' in the load command results in
    //duplicate lable errors.
    loader->load(patName.c_str(), hwc, true);  //false = don't over-write existing patterns

    loader->setPeriod(hwc, perVal);

    // Set user-specified levels
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    DIGITAL.SetVih (pins, 3.0);  //Drive high
    DIGITAL.SetVil (pins, 0.0);  //Drive low
    DIGITAL.SetVoh (pins, 1.5);  //Compare
    DIGITAL.SetVref (pins, 1.5);  //Vtt / Vref
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    reg.setResource(rsrc);
    reg.write(MPAT_CSR, 0x3);
    printf("MPAT_CSR = 0x%X\n", reg.read(MPAT_CSR));

    if ((_phaserStart != -1) && (_phaserStop != -1))
    {
	for (int phaserVal(_phaserStart); phaserVal < _phaserStop; phaserVal++)
	{
	    dataPinFailDat[phaserVal].anyFail = false;
	    clkPinFailDat[phaserVal].anyFail = false;
	}
    }

    Core::Resource rxPortRsrc("Core::NullResourceGroup");
    Core::Resource rxPinRsrc("Core::NullResourceGroup");
    Core::Resource txPortRsrc("Core::NullResourceGroup");
    Core::Resource txPinRsrc("Core::NullResourceGroup");
    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
	Core::Resource tmpRsrc((*portItr).getFirstResourceItem());
	int tmpChan = tmpRsrc.getInstrRelativeId();
	int tmpPort = tmpChan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
	if (tmpPort == _rxPortSelVar)
	{
	  rxPortRsrc = *portItr;
 	  for(Core::RsrcItemIter rsrcItr(*portItr); !rsrcItr.atEnd(); ++rsrcItr)
	  {
	      rxPinRsrc += (*rsrcItr);
	      printf("Adding RX pin %d\n", (*rsrcItr).getInstrRelativeId());
	  }
	}
	if (tmpPort == _txPortSelVar)
	{
	  txPortRsrc = *portItr;
 	  for(Core::RsrcItemIter rsrcItr(*portItr); !rsrcItr.atEnd(); ++rsrcItr)
	  {
	      txPinRsrc += (*rsrcItr);
	      printf("Adding TX pin %d\n", (*rsrcItr).getInstrRelativeId());
	  }
	}
	printf("Phaser to sweep = %s, RX port = %d, TX port = %d\n",
	    regName.c_str(), _rxPortSelVar, _txPortSelVar);
    }

    for (PortRsrcIter portItr(rxPortRsrc); !portItr.atEnd(); ++portItr)
    {
	Core::Resource tmpRsrc((*portItr).getFirstResourceItem());
	int tmpChan = tmpRsrc.getInstrRelativeId();
	printf("Found RX channel %d in rxPortRsrc\n", tmpChan);
    }

    for (PortRsrcIter portItr(txPortRsrc); !portItr.atEnd(); ++portItr)
    {
	Core::Resource tmpRsrc((*portItr).getFirstResourceItem());
	int tmpChan = tmpRsrc.getInstrRelativeId();
	printf("Found TX channel %d in txPortRsrc\n", tmpChan);
    }


    int initDaPh(-1);
    //int initCkPh(-1);

    reg.setResource(rxPortRsrc);  //Set resource for current port
    // This compensates (roughly) for the trace length in the loopback card.
    reg.write(RX_T0_OFFSET_PE, (_RxT0_dly << RX_T0_OFFSET_PE_VAL_OFFSET )& RX_T0_OFFSET_PE_VAL);

    // Read the current phaser value for the phaser to be swept.
    Core::Resource sweepPort("Core::NullResourceGroup");
    if (_sweepRxPhase)
	sweepPort = rxPortRsrc;
    else
	sweepPort = txPortRsrc;
    for(Core::RsrcItemIter rsrcItr(sweepPort); !rsrcItr.atEnd(); ++rsrcItr)
    {
	reg.setResource(*rsrcItr);
	int chNum = (*rsrcItr).getInstrRelativeId();
	int modChan = chNum % 12;

	if ((modChan == 0) || (modChan == 10))
	{
	    int curPhaser = (reg.read(regAddr) & bitfieldMask) >> bitfieldOffset;
	    printf("Channel %d %s set to initial value of %d\n",
		   chNum, regName.c_str(), curPhaser);
	    if (modChan == 0)
		initDaPh =curPhaser; 
	    /*else
		initCkPh =curPhaser; */

	    int curRxBitShift = (reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL) >> PE_RX_BIT_SHIFT_VAL_OFFSET;
	    int curTxBitShift = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET;
	    printf("   RX bit shift = %d\n", curRxBitShift);
	    printf("   TX bit shift = %d\n", curTxBitShift);
	}
    }

    setupCaptureMemory(hwc, 0, 1000);  //capMemAddr, capMemDepth);

    {
	Core::HWContext::ResourcePusher push2(hwc, sweepPort);
	loader->start("mySeq1", hwc, 0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
    }

    if (!simMode)
    { Cosmos::MicroSecDelay::wait(1000); }  //was 1mS

    // Read the fail counter on the RX port, regardless of which
    // phaser is being swept.
    reg.setResource(rxPortRsrc);
    int gfailCnt = reg.read(GFC_FAIL_CNT) & GFC_FAIL_CNT_VAL;
    if (gfailCnt != 0)
    {
	printf("initial global fail count = %d\n", gfailCnt);
    }

    LTXC::Core::RsrcItemIter rsrcItr(rxPortRsrc);
    int tmpSlot = (*rsrcItr).getSlotId();
    int tmpChan = (*rsrcItr).getInstrRelativeId();

    DCV::GenericDlog::DLog(0, "Initial pattern run after loader->start", 1, 0, 2, U_INT, "", tmpSlot, 0);

    if (! _sweepRxPhase)
	setPerObj->check4UiSlip(hwc);  // check for 4 UI slip only when changing TX timing.
    else 
	setPerObj->check2UiSlip(hwc);

    double perST, perSP;
    bool incr = (_startPeriod < _stopPeriod) ? true : false;
    if (_perLoop)
    {
	perST = _startPeriod;
	perSP = _stopPeriod;
    }
    else
    {
	perST = perSP = perVal;
    }

    double per(perST);
    bool allDone(false);

    //Loop over periods
    do
//    for (double per = perST; per <= perSP; per += 4.8828125e-12)
    {
	allDone = false;
	for (int phaserVal(_phaserStart); phaserVal < _phaserStop; phaserVal++)
	{
	    dataPinFailDat[phaserVal].anyFail = false;
	    clkPinFailDat[phaserVal].anyFail = false;
	}

	bool spExceptSeen(false);
	try
	{
	    loader->setPeriod(hwc, per);
	}
	catch (std::exception& e)  // not quite as general as (...), but it does provide the 'what' message text
	{
	    HANDLE_EXCEPTION(0, e, iPins);
	    printf("Exception at period of %fnS\n", per * 1e9);
	    spExceptSeen = true;
	}

	if (!spExceptSeen)
	{
	    DCV::GenericDlog::DLog(0,
				   tmpSlot, tmpChan,
				   1, 1, 1, 1,
				   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
				   "after set period in loop", 0);

	    Core::Resource pinRsrc(sweepPort.getFirstResourceItem());
	    reg.setResource(pinRsrc);
	    int chNum = pinRsrc.getInstrRelativeId();
	    int modChan = chNum % 12;

	    // Read the current phaser value for the phaser to be swept.
	    if ((modChan == 0) || (modChan == 10))
	    {
		int curPhaser = (reg.read(regAddr) & bitfieldMask) >> bitfieldOffset;
//printf("Trying channel %d with %s set to %d\n",
//       chNum, regName.c_str(), curPhaser);
		if (modChan == 0)
		    initDaPh =curPhaser; 
		/*else
		    initCkPh =curPhaser; */
	    }

	    if ((_phaserStart != -1) && (_phaserStop != -1))
	    {
		//Loop over all specified phaser values
		for (int phaserVal(_phaserStart); phaserVal < _phaserStop; phaserVal++)
		{
		    // Vary the TX or RX phaser value on the port to be swept.
		    Core::RsrcItemIter sweepRsrcItr(sweepPort);
		    for(; !sweepRsrcItr.atEnd(); ++sweepRsrcItr)
		    {
			int chNum = sweepRsrcItr.getInstrRelativeId();
			int modChan = chNum % 12;

			if ((modChan == 0) || (modChan == 10))
			{
			    if (debugPrint())
				printf("Writing %s for channel %d to %d\n",
			       regName.c_str(), chNum, phaserVal);
			    reg.setResource(*sweepRsrcItr);
			    reg.write(regAddr, (phaserVal & bitfieldMask) << bitfieldOffset);

//			printf("channel %d %s = %d\n", chNum, regName.c_str(), (reg.read(regAddr) & bitfieldMask) << bitfieldOffset);
			}
		    }

		    Core::HWContext::ResourcePusher puushme(hwc, sweepPort);
		    try
		    {
			if ( ! _sweepRxPhase)
			    setPerObj->check4UiSlip(hwc);
			else
			    setPerObj->check2UiSlip(hwc);
		    }
		    catch (std::exception& e) {  // not quite as general as (...), but it does provide the 'what' message text
			HANDLE_EXCEPTION(phaserVal, e, iPins);
		    }

		    std::map <int, int> origTxBitShiftVals;
		    origTxBitShiftVals.clear();
		    if ( ! _sweepRxPhase)
		    {
			Core::RsrcItemIter sweepRsrcItr(sweepPort);
			for(; !sweepRsrcItr.atEnd(); ++sweepRsrcItr)
			{
			    reg.setResource(*sweepRsrcItr);
			    int chNum = sweepRsrcItr.getInstrRelativeId();
			    int modChan = chNum % 12;

			    if ((modChan == 0) || (modChan == 10))
			    {
				origTxBitShiftVals[chNum] = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET;
				if (debugPrint())
				    printf("Channel %d original TX BIT SHIFT = %d\n", chNum, origTxBitShiftVals[chNum]);
			    }
			}
		    }

		    if (_sweepRxPhase)
		    {
			try
			{
			    Core::HWContext::ResourcePusher pushme2(hwc, sweepPort);
			    loader->start("mySeq1", hwc, 0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
			    if (!simMode)
			    { Cosmos::MicroSecDelay::wait(1000); }  //was 1mS

			    if (debugPrint())
				DCV::GenericDlog::DLog(0, "Pattern run after loader->start", 1, 0, 2, U_INT, "", tmpSlot, 0);

			    findRxFailPin(hwc, phaserVal);
			}
			catch (std::exception& e)  // not quite as general as (...), but it does provide the 'what' message text
			{
			    HANDLE_EXCEPTION(phaserVal, e, iPins);
			    loader->abort(hwc);
			}
		    }
		    else
		    {
			//For TX we need to find a place where we see no fails.  This is
			//a multi-step process:
			//1) Execute the patten
			//2) If we se no fails then we're done, otherwise increment TX BIT SHIFT
			//   and re-run the pattern.
			//3) If we see no fails, then we're done.  If we still see fails then
			//   decrement TX BIT SHIFT by one from its original value and re-run the pattern.
			//4) If we see still see fails then note this in the pin fail data map.
			//5) Restore TX BIT SHIFT to its original value
			try
			{
//			    Core::Resource rxRsrc(rxPortRsrc.getFirstResourceItem());

			    loader->start("mySeq1", hwc, 0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
			    if (!simMode)
			    { Cosmos::MicroSecDelay::wait(1000); }  //was 1mS

			    if (debugPrint())
				DCV::GenericDlog::DLog(0, "After loader->start, orig TX BIT SHIFT", 1, 0, 2, U_INT, "", tmpSlot, 0);

			    reg.setResource(hwc.getResource());
			    Core::Resource txRsrc(hwc.getResource().getFirstResourceItem());
			    int chNum = txRsrc.getInstrRelativeId();
			    int failCnt = findTxFailPin(hwc, rxPinRsrc, phaserVal);
			    int origTxBitShift = origTxBitShiftVals[chNum];  //(reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET;
//printf("Channel %d origTxBitShift = %d\n", chNum, origTxBitShift);
			    int curTxBitShift = origTxBitShift;

			    if (failCnt > 0)
			    {
				if (debugPrint())
				    printf("Channel %d fail count for original TxBitShift of %d = %d\n", chNum, curTxBitShift, failCnt);
				//if we find fails, try incrementing TX BIT SHIFT and look again

				curTxBitShift = origTxBitShift + 1;
//printf("Found channel %d fail count of %d, PE_TX_PHASE = %d, trying TX BIT SHIFT of %d\n",
//       tmpChan, failCnt, phaserVal, curTxBitShift);

				reg.setResource(txRsrc);
				reg.write(PE_TX_BIT_SHIFT, (curTxBitShift << PE_TX_BIT_SHIFT_VAL_OFFSET) & PE_TX_BIT_SHIFT_VAL);

				loader->start("mySeq1", hwc, 0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
				if (!simMode)
				{ Cosmos::MicroSecDelay::wait(1000); }  //was 1mS

				reg.setResource(hwc.getResource());
				failCnt = findTxFailPin(hwc, rxPinRsrc, phaserVal);

				if (debugPrint())
				    DCV::GenericDlog::DLog(0, "After loader->start TX BIT SHIFT + 1", 1, 0, 2, U_INT, "", tmpSlot, 0);

				if (failCnt > 0)
				{
				    //if we find fails, try decrementing TX BIT SHIFT and look again
				    if (debugPrint())
					printf("Channel %d fail count for original TxBitShift + 1 (%d) = %d\n", chNum, curTxBitShift, failCnt);
				    curTxBitShift = origTxBitShift - 1;

				    reg.setResource(txRsrc);
				    reg.write(PE_TX_BIT_SHIFT, (curTxBitShift << PE_TX_BIT_SHIFT_VAL_OFFSET) & PE_TX_BIT_SHIFT_VAL);

				    loader->start("mySeq1", hwc, 0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
				    if (!simMode)
				    { Cosmos::MicroSecDelay::wait(1000); }  //was 1mS

				    reg.setResource(hwc.getResource());
				    failCnt = findTxFailPin(hwc, rxPinRsrc, phaserVal);

				    if (debugPrint())
					DCV::GenericDlog::DLog(0, "After loader->start TX BIT SHIFT - 1", 1, 0, 2, U_INT, "", tmpSlot, 0);

				    if (failCnt == 0)
				    {
//				    printf("No fails found with channel %d PE_TX_PHASE of %d and TX BIT SHIFT of %d\n",
//					   tmpChan, phaserVal, curTxBitShift);
				    }
				    if (debugPrint())
					printf("Channel %d fail count for original TxBitShift - 1 (%d) = %d\n", chNum, curTxBitShift, failCnt);
				}
				else
				{
//				printf("No fails found with channel %d PE_TX_PHASE of %d and TX BIT SHIFT of %d\n",
//				       tmpChan, phaserVal, curTxBitShift);
				}
			    }  //if fails found
			    else
			    {
//			    printf("No fails found on channel %d with channel %d PE_TX_PHASE of %d and TX BIT SHIFT of %d\n",
//				   rxChan, txChan, curTxPhase, curTxBitShift);
//printf("No fails found with channel %d PE_TX_PHASE of %d and TX BIT SHIFT of %d\n",
//	   tmpChan, phaserVal, curTxBitShift);
			    }

			    //Restore TX_BIT_SHIFT
			    reg.setResource(hwc.getResource());
			    reg.write(PE_TX_BIT_SHIFT, (origTxBitShift << PE_TX_BIT_SHIFT_VAL_OFFSET) & PE_TX_BIT_SHIFT_VAL);

			    //if fails found, update pin fail data map
			    if (failCnt > 0)
			    {
				if (modChan < 10)
				{
				    dataPinFailDat[phaserVal].anyFail = true;
				    dataPinFailDat[phaserVal].failDat[modChan] = failCnt;
				}
				else
				{
				    clkPinFailDat[phaserVal].anyFail = true;
				    clkPinFailDat[phaserVal].failDat[modChan] = failCnt;
				}
			    }
			}

			catch (std::exception& e) {  // not quite as general as (...), but it does provide the 'what' message text
			    HANDLE_EXCEPTION(phaserVal, e, iPins);
			    loader->abort(hwc);
			}
		    }  //TX
		}  //phaser loop

		printf("\n");

		for (phaserFailDat::iterator infoItr(dataPinFailDat.begin()); infoItr != dataPinFailDat.end(); infoItr++)
		{
		    if ((*infoItr).second.anyFail) //(dataPinFailDat[curPhaser].failDat[srchChan].anyFails)
		    {
			printf("F");
		    }
		    else
		    {
			printf(".");
		    }
		}
		printf("%7.4fnS\n", per * 1e9);

		for (phaserFailDat::iterator infoItr(dataPinFailDat.begin()); infoItr != dataPinFailDat.end(); infoItr++)
		{
		    int phVal = (*infoItr).first;
		    if (phVal == initDaPh)
			printf("|");
		    else
		    {
			if ((phVal > 0) && ((phVal % 10) == 0))
			    printf("^");
			else
			    printf(" ");
		    }
		}
		printf("\n");

		for (phaserFailDat::iterator infoItr(dataPinFailDat.begin()); infoItr != dataPinFailDat.end(); infoItr++)
		{
		    int phVal = (*infoItr).first;
		    if (phVal == initDaPh)
			printf("|");
		    else
		    {
			if ((phVal > 0) && ((phVal % 10) == 0))
			    printf("%d", phVal / 10);
			else
			    printf(" ");
		    }
		}
		printf("\n");
		printf("\n");

#if 0
		printf("Clock pins\n");
		for (std::map<int, pinInfo>::iterator infoItr(clkPinFailDat.begin()); infoItr != clkPinFailDat.end(); infoItr++)
		{
		    //		    printf("Looking at results for phaser value %d\n", (*infoItr).first);
		    if ((*infoItr).second.anyFail) //(dataPinFailDat[curPhaser].failDat[srchChan].anyFails)
		    {
			printf("F");
		    }
		    else
		    {
			printf(".");
		    }
		}
		printf("\n");
		for (std::map<int, pinInfo>::iterator infoItr(clkPinFailDat.begin()); infoItr != clkPinFailDat.end(); infoItr++)
		{
		    int phVal = (*infoItr).first;
		    if (phVal == initCkPh)
			printf("|");
		    else
		    {
			if ((phVal > 0) && ((phVal % 10) == 0))
			    printf("^");
			else
			    printf(" ");
		    }
		}
		printf("\n");
		for (std::map<int, pinInfo>::iterator infoItr(clkPinFailDat.begin()); infoItr != clkPinFailDat.end(); infoItr++)
		{
		    int phVal = (*infoItr).first;
		    if (phVal == initCkPh)
			printf("|");
		    else
		    {
			if ((phVal > 0) && ((phVal % 10) == 0))
			    printf("%d", phVal / 10);
			else
			    printf(" ");
		    }
		}
		printf("\n");
		printf("\n");
#endif
	    }  //if _phaserStart != -1 && _phaserStop != -1
	}  //if no set period exception.

	if ( ! _perLoop)
	{
	    allDone = true;
	}
	else
	{
	    if (incr)
	    {
		per += 4.8828125e-12;
		if (per > perSP)
		    allDone = true;
	    }
	    else
	    {
		per -= 4.8828125e-12;
		if (per < perSP)
		    allDone = true;
	    }
	}
    }  //period loop
    while (!allDone);

    reg.setResource(rsrc);
    reg.write(MPAT_CSR, 0x2);

    loader->abort(hwc);
    loader->unload(hwc);

    if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
	((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
	((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
	((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
	return (DCVAPI::DIAGSTATUS_FAIL);
    else
	return (DCVAPI::DIAGSTATUS_PASS);
}
