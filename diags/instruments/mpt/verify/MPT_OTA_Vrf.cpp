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
//             Implementation of MPT OTA verification.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include <cmath>
#include "instruments/mpt/verify/MPT_OTA_Vrf.h"  //class definition.
#include "include/UDSDiagSupport.h"
#include "include/utl_PinML.h"
//#include "instruments/mpt/cal/MPT_CalSupport.h"


#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

#include "genericDlog.h"              // for GenericDlog::
#include "instruments/mpt/verify/MPT_Verify_TestID_Registry.h"  // for MPT_cal_Registry

#include "instruments/mpt/common/MPT_CalfileTask.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/port_support/PortRsrcIter.h"

#include "dcvFindLib.h"

#include "gsl/gsl_statistics_double.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    int _testSwingNum = -1;  //Run all
    int _testFreqNum = -1;  //Run all
    int _testPortNum = -1;  //Run all

    bool _runSingleSetup = false;
    int _testSwingSingle = 2;  //0->3V
    int _testFreq = 0;   //533MHz
    int _testPort = 0;   //Port 0 drive port 2

    int _curFreq = -1;  //keep track of current frequency

    bool _runSinglePat = false;

    double _testDelay = 0; 
    double _Vil = 0.0;
    double _Vih = 3.0;
    double _Voh = 1.5;
    double _Vtt = 1.5;
    double _dutPeriod = 1.875e-09;
    int _vSwingCnt = 0;

    bool _dumpCapMem = false;
    unsigned int _capMemAddr  = 0;
    unsigned int _capMemDepth = 32;

    bool _verifyDelays = false;
    bool _verifyEyeWidths = false;
    bool _verifyEyeWidthToggle = false;
    bool _verifyEyeWidthPRBS = false;

    bool _doMeasRepeats = false;
    unsigned int _numMeasRepeats = 1;

    bool _useFixtureCal = false;

    int _DA_FD_vern = -1;
    int _EN_FD_vern = -1;
    int _CMP_FD_vern = -1;
    int _pin_state_cmp_en = -1;

    bool _charEyeWidth = false;
    bool _charEyeWidthToggle = false;

    int _rxDlySweepStart = 0;
    int _rxDlySweepStop = 0x300;
    int _rxDlySweepInc = 1;

    int _curTxT0Delay = 0;  //This value is in terms of TX_T0_OFFSET_PE bits
    int _cacheTxPort2Port = 0;  //storage for tx port-to-port offset

    //====================================

    const signed int OTA_DEBUG_INFO = 0x1;
    const signed int OTA_DEBUG_DLYTEST = 0x2;
    const signed int OTA_DEBUG_SEARCH = 0x4;
    const signed int OTA_DEBUG_DISP_PPFCS = 0x8;

    const signed int OTA_DEBUG_PIN_SETUP = 0x10;
    const signed int OTA_DEBUG_SEARCH2 = 0x20;
    const signed int OTA_DEBUG_REPEAT = 0x40;  //64
    const signed int OTA_DEBUG_BP = 0x80;  //128

    const signed int OTA_DEBUG_SCAN_ALL = 0x100;  //256
    const signed int OTA_DEBUG_FIXTURE_CAL = 0x200;  //512
    const signed int OTA_DEBUG_RUN_DLY_VRF = 0x400;  //1024
    const signed int OTA_DEBUG_RUN_EYE_VRF = 0x800;  //2048

    const signed int OTA_DEBUG_LOG_PORTVALS = 0x1000;  //4096

    //base is 740000000
    //         10000000 is clock pins
    //          0000000
    //          9000000 is test base numbers
    //           100000 is test freq
    //             1000 is test swing
    //             (100 * rxport) + patNum is for partial pat

                             //base is 740000000
    const signed int OTA_CLOCK_PIN_TID_BASE = 10000000;  //This is a clock pin test

    const signed int OTA_DLY_MEAS_TID_BASE  = 0;
    const signed int OTA_DLY_VRF_TID_BASE   =  1000000;
    const signed int OTA_EYE_MEAS_TID_BASE  =  2000000;
    const signed int OTA_EYE_VRF_TID_BASE   =  3000000;
    const signed int OTA_EYE_CHAR_TID_BASE  =  4000000;

    const signed int OTA_TEST_FREQ_MULT     =   100000;
    const signed int OTA_TEST_SWING_MULT    =     1000;
    const signed int OTA_TEST_PORT_MULT     =      100;

    //====================================

    enum freqSet {
	freq533 = 0,
	freq582,
	freq640,
	freq711,
	freq800,
	freq914,
	freq1066,
	FREQ_MAX
    };

    enum swngSet {
	swing_3p0 = 0,
	swing_1p8,
	swing_1p0,
	swing_900mv,
	swing_800mv,
	swing_700mv,
	swing_600mv,
	swing_500mv,
	swing_400mv,
	swing_300mv,
	swing_200mv,
	swing_300mvOS,
	swing_200mvOS,
	MAX_SWING
    };

    std::map <int, std::string> swngInfo;

    int _swngSelect = 0;

    enum tType {
	EYE_WIDTH_TEST = 0,
	DELAY_TEST,
	SKEW_MEAS_DRIVE_TEST,
	SKEW_MEAS_IO_TEST,
	EYE_MEAS_TEST,
	EYE_MEAS_TEST_SINGLE,
	EYE_MEAS_TEST_PARTIAL
    };

    enum driveMode {
	DRIVE_HILO = 0,
	DRIVE_VTT_VIH,
	DRIVE_VTT_VIL
    };

    typedef struct
    {
	std::string freqName;
	double perVal;
    } freqDef;

    std::map<int, freqDef> freqInfo;

    typedef struct
    {
	std::string patName;
	double txDly;
    } testVal;

    //Test limits
    double _delayTest_Exp  = 0.0;
    double _delayTest_ULim = 0.0;
    double _delayTest_LLim = 0.0;

    typedef struct {
	double eyeClosure_Exp;
	double eyeClosure_ULim;
	double eyeClosure_LLim;
    } eyeLims;

    std::map <int, eyeLims> _eyeClosureLimits;

    //struct [voltage(3)][freq(7)][port(7)]
    typedef std::map<int, testVal> pNamesFreq;
    typedef pNamesFreq::iterator patItr;

    typedef std::map<int, pNamesFreq> pNamesVolt;
    typedef pNamesVolt::iterator vItr;

    std::map<int, pNamesVolt> allPats;
    std::map<int, pNamesVolt>::iterator allVoltItr;

    const double _aveLbLengths[7] = {214.7, 217.6, 210.7, 241.1, 218.8, 225.65, 225.9};  //Values in pS
    const double _ckLbLengths[7] = {242.75, 242.25, 234.5, 234.75, 0, 0, 0};  //Values in pS

    const double _engineLSB_nS = 0.001220703125;
    const double _engineLSB_pS = 1.220703125;

    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance()); 

    typedef struct {
	int portNum;
	int pinNum;
	bool used;
    } port456_Info;

    const int MAX_RX_PIN_SIZE = MAX_CHANNELS_PER_PORT_MP1;
    port456_Info _port4RxPins[MAX_RX_PIN_SIZE];  //When port 4 is driving these are the RX pins
    port456_Info _port5RxPins[MAX_RX_PIN_SIZE];  //When port 5 is driving these are the RX pins
    port456_Info _port6RxPins[MAX_RX_PIN_SIZE];  //When port 6 is driving these are the RX pins

    bool _transError = false;
    utl_IPinML _slotAllPins;  //all pins in slot;

    bool _runShmoosOnly = false;
    std::string _curPatFile = "";

    bool _headerPrint = false;
    int _numCharDat = -1;

    std::ofstream _datFile;
};

MPT_OTA_Vrf::MPT_OTA_Vrf()
{
}

//NOTE: The following two functions live in MPT_VrfPattern.cpp

//extern void setupCaptureMemory(Core::HWContext &hwc,
//			       unsigned const capStartAddr, unsigned const length);

// Display capture memory contents, for debug purposes.
// This code adapted from MPT_PatternSupport.cpp
// It assumes capture is set up to capture all cycles (data),
// and all channels mapped 1:1 (packed 0-71 in capture memory).
// Args
//   hwc - current testerbus hardware context
//   startAddr - starting location in capture memory
//   length    - number of entries (cycles) to dump
//extern void dumpCaptureMemory(Core::HWContext &hwc,
//	unsigned const startAddr,  unsigned const length);

//NOTE: This function currently lives in MPT_PatternSupport.cpp
extern bool DisplayCounters(const utl_IPinML& iPins);

void MPT_OTA_Vrf::getPortNums(int patNum, int &txPortNum, int &rxPortNum)
{
    switch(patNum)
    {
    case 0:
	txPortNum = 0;
	rxPortNum = 1;
	break;
    case 1:
	txPortNum = 1;
	rxPortNum = 0;
	break;
    case 2:
	txPortNum = 2;
	rxPortNum = 3;
	break;
    case 3:
	txPortNum = 3;
	rxPortNum = 2;
	break;
    case 4:
	txPortNum = 4;
	rxPortNum = 5;  //6 too
	break;
    case 5:
	txPortNum = 5;  //6 too
	rxPortNum = 4;
	break;
    case 6:
	txPortNum = 6;  //special case - actually 4 and 5 are TX for port 6
	rxPortNum = 6;
	break;
    }

    if (debugPrint() & OTA_DEBUG_INFO)
    {
	cout << "TX Port = " << txPortNum << endl;
	cout << "RX Port = " << rxPortNum << endl;
    }
}


void MPT_OTA_Vrf::initSearchVals(int testFreq, searchInfoFreq &info)
{
    for (int tmpCnt = 0; tmpCnt < MAX_CHANNELS_PER_BOARD_MP1; tmpCnt++)
    {
	info[testFreq][tmpCnt].firstNotAllFAIL = -1;
	info[testFreq][tmpCnt].f2p_halfFailPoint = -1;
	info[testFreq][tmpCnt].firstAllPASS = -1;
	info[testFreq][tmpCnt].firstNotAllPASS = -1;
	info[testFreq][tmpCnt].p2f_halfFailPoint = -1;

    }
}

void MPT_OTA_Vrf::buildPortPinGroups(const utl_IPinML &iPins, PinML &allPinsML,
				     PinML &txPinsML, int txPort,
				     PinML &rxPinsML, int rxPort)
{
    //cout<< "MPT_OTA_Vrf::buildPortPinGroups" << endl;

    if (txPort > 3)
    {
	for (int tmpCnt = 0; tmpCnt < MAX_RX_PIN_SIZE; tmpCnt++)
	{
	    switch (txPort)
	    {
	    case 4:
		_port4RxPins[tmpCnt].used = false;
		break;
	    case 5:
		_port5RxPins[tmpCnt].used = false;
		break;
	    case 6:
		_port6RxPins[tmpCnt].used = false;
		break;
	    }
	}
    }


    for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
    {
	//Populate rsrc from iPins
	Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
	int chanNum = rsrc.getInstrRelativeId();
	int portNum = chanNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	int modChan = chanNum % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
	if (tempPinM.ValidPin())
	{
	    if (rxPort < 4)
	    {
		//Build TX and RX pins for ports 0 - 3
		if (portNum == txPort)
		{
		    txPinsML += tempPinM;
		    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
			printf("Adding TX pin  %4d  \n", chanNum);
		    allPinsML += tempPinM;
		}

		if (portNum == rxPort)
		{
		    rxPinsML += tempPinM;
		    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
			printf("Adding RX pin  %4d  \n", chanNum);
		    allPinsML += tempPinM;
		}
	    }  //if  txPort < 4
	    else
	    {
 		if ((txPort == 4) && ((portNum == 5) || (portNum == 6)))
		{
		    //Build RX pins for port 4 where port 4 drives port 5 & 6
		    if (debugPrint() & OTA_DEBUG_DLYTEST)
			printf("Evaluating port %d, channel %d (modChan %d)\n", portNum, chanNum, modChan);
		    for (int tmpCnt = 0; tmpCnt < MAX_RX_PIN_SIZE; tmpCnt++)
		    {
			//__FIX_ME  figure out what to do with clock pins on ports 5 & 6
			if (tmpCnt > 9)
			    continue;

			if ((!_port4RxPins[tmpCnt].used) && (_port4RxPins[tmpCnt].portNum == portNum) && (_port4RxPins[tmpCnt].pinNum == modChan))
			{
			    rxPinsML += tempPinM;
			    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
				printf("Adding RX port %d, pin  %4d  \n", _port4RxPins[tmpCnt].portNum, _port4RxPins[tmpCnt].pinNum);
			    allPinsML += tempPinM;
			    _port4RxPins[tmpCnt].used = true;
			    break;
			}
		    }
		}  //if txPort == 4
 		else if ((txPort == 5) && ((portNum == 4) || (portNum == 6)))
		{
		    //Build RX pins for port 5 where port 5 drives ports 4 & 6
		    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
			printf("Evaluating port %d, channel %d (modChan %d)\n", portNum, chanNum, modChan);
		    for (int tmpCnt = 0; tmpCnt < MAX_RX_PIN_SIZE; tmpCnt++)
		    {
			//__FIX_ME  figure out what to do with clock pins on ports 4 - 6
			if (tmpCnt > 9)
			    continue;

			if ((!_port5RxPins[tmpCnt].used) && (_port5RxPins[tmpCnt].portNum == portNum) && (_port5RxPins[tmpCnt].pinNum == modChan))
			{
			    rxPinsML += tempPinM;
			    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
				printf("Adding RX port %d, pin  %4d  \n", _port5RxPins[tmpCnt].portNum, _port5RxPins[tmpCnt].pinNum);
			    allPinsML += tempPinM;
			    _port5RxPins[tmpCnt].used = true;
			    break;
			}
		    }
		}  //if txPort == 5
 		else if ((txPort == 6) && ((portNum == 4) || (portNum == 5)))
		{
		    //Build RX pins for port 6 where port 6 drives ports 4 & 5
		    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
			printf("Evaluating port %d, channel %d (modChan %d)\n", portNum, chanNum, modChan);
		    for (int tmpCnt = 0; tmpCnt < MAX_RX_PIN_SIZE; tmpCnt++)
		    {
			//__FIX_ME  figure out what to do with clock pins on ports 4 - 6
			if (tmpCnt > 9)
			    continue;

			if ((!_port6RxPins[tmpCnt].used) && (_port6RxPins[tmpCnt].portNum == portNum) && (_port6RxPins[tmpCnt].pinNum == modChan))
			{
			    rxPinsML += tempPinM;
			    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
				printf("Adding RX port %d, pin  %4d  \n", _port6RxPins[tmpCnt].portNum, _port6RxPins[tmpCnt].pinNum);
			    allPinsML += tempPinM;
			    _port6RxPins[tmpCnt].used = true;
			    break;
			}
		    }
		}  //if txPort == 6
	    }  //if  txPort > 3
	}  //if tempPinM.ValidPin()
    }

    //Build RX pins for ports 4 - 6
    if (txPort > 3)
    {
	for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
	    int chanNum = rsrc.getInstrRelativeId();
	    int portNum = chanNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int modChan = chanNum % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
	    if (((txPort == 4) && ((portNum == txPort) && (_port4RxPins[modChan].used))) ||
		((txPort == 5) && ((portNum == txPort) && (_port5RxPins[modChan].used))) ||
		((txPort == 6) && ((portNum == txPort) && (_port6RxPins[modChan].used))))
	    {
		//Build port TX pins
		if (tempPinM.ValidPin())
		{
		    {
			txPinsML += tempPinM;
			if (debugPrint() & OTA_DEBUG_PIN_SETUP)
			    printf("Adding TX pin  %4d  \n", chanNum);
			allPinsML += tempPinM;
		    }
		}
	    }
	}
    }
}  //MPT_OTA_Vrf::buildPortPinGroups


void MPT_OTA_Vrf::setupPinLevels(const utl_IPinML& iPins, const PinML& txPins, const PinML& rxPins, int vSwing, int driveMode)
{
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);

    if (debugPrint() & OTA_DEBUG_INFO)
	cout << "MPT_OTA_Vrf::setupPinLevels" << endl;

    double vihLev, vihLevRX, vilLev, vilLevRX, vohLev, vttLev;
    // Set user-specified levels
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    switch (vSwing)
    {
    case swing_200mv:
	//0->200mV programmed, 0->100mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.2;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_200mvOS:
	//200mV->400mV programmed, 200mV->300mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.4;
	vilLev = (_Vil > -1) ? _Vil : 0.2;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_300mvOS:
	//200mV->500mV programmed, 200mV->350mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.5;
	vilLev = (_Vil > -1) ? _Vil : 0.2;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_300mv:
	//0->300mV programmed, 0->150mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.3;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_400mv:
	//0->400mV programmed, 0->200mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.4;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_500mv:
	//0->500mV programmed, 0->250mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.5;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_600mv:
	//0->600mV programmed, 0->300mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.6;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_700mv:
	//0->700mV programmed, 0->350mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.7;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_800mv:
	//0->800mV programmed, 0->400mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.8;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_900mv:
	//0->900mV programmed, 0->450mV swing
	vihLev = (_Vih > 0) ? _Vih : 0.9;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_1p0:
	//0->1V programmed, 0->500mV swing
	vihLev = (_Vih > 0) ? _Vih : 1.0;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_1p8:
	//0->1.8V programmed, 0->900mV swing
	vihLev = (_Vih > 0) ? _Vih : 1.8;
	vilLev = (_Vil > -1) ? _Vil : 0.0;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev = (_Voh > -0.5) ? _Voh : vilLevRX + ((vihLevRX - vilLevRX) / 2);
	break;
    case swing_3p0:
 	if (driveMode == DRIVE_VTT_VIH)
	{
	    cout << "setting up DRIVE_VTT_VIH" << endl;
	    vihLevRX = vihLev = (_Vih > 0) ? _Vih : 3.0;
	    vilLev = (_Vil > -1) ? _Vil : 0.0;
	    vilLevRX = (_Vtt > -0.5) ? _Vtt : 1.5;
	    vohLev = (_Voh > -0.5) ? _Voh : vihLev - ((vihLev - vilLev) / 4);
 	    vttLev = vohLev;
	}
	else if (driveMode == DRIVE_VTT_VIL)
	{
	    cout << "setting up DRIVE_VTT_VIL" << endl;
	    vihLev = (_Vih > 0) ? _Vih : 3.0;
	    vihLevRX = (_Vtt > -0.5) ? _Vtt : 1.5;
	    vilLev = (_Vil > -1) ? _Vil : 0.0;
	    vilLevRX =  0;
	    vohLev = (_Voh > -0.5) ? _Voh : vilLev + ((vihLev - vilLev) / 4);
 	    vttLev = vohLev;
	}
	else //(driveMode == DRIVE_HILO)
	{
	    //0->3V programmed, 0->1.5V swing
	    vihLev = (_Vih > 0) ? _Vih : 3.0;
	    vilLev = (_Vil > -1) ? _Vil : 0.0;
	    vohLev = (_Voh > -0.5) ? _Voh : 1.5;
	    vihLevRX = vihLev;
	    vilLevRX = vilLev;
 	    vttLev = vohLev;
	}
	break;
    case -1:  //pre-specified
	vihLev = _Vih;
	vilLev = _Vil;
	vohLev = _Voh;
	vihLevRX = vihLev;
	vilLevRX = vilLev;
	vttLev = vohLev;
	break;
    }

    if ((debugPrint() & OTA_DEBUG_INFO) || (vSwing == -1))
    {
	cout << "Setting up levels" << endl;
	cout << "ViL TX = " << vilLev << endl;
	cout << "ViL RX = " << vilLevRX << endl;
	cout << "ViH TX = " << vihLev << endl;
	cout << "ViH RX = " << vihLevRX << endl;
	cout << "Voh    = " << vohLev << endl;
	cout << "Vtt    = " << vttLev << endl;
    }
    DIGITAL.SetVih(txPins, vihLev);   //Drive high
    DIGITAL.SetVih(rxPins, vihLevRX);  //term voltage
    DIGITAL.SetVil(txPins, vilLev);  //Drive low
    DIGITAL.SetVil(rxPins, vilLevRX);  //Drive low
    DIGITAL.SetVoh(pins, vohLev);  //Compa
    DIGITAL.SetVref(pins, vttLev);  //Compare

#if 0
    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
    {
	utl_IPinML locTxPins = UTL_GetInternalPinML(txPins);
	utl_IPinML locRxPins = UTL_GetInternalPinML(rxPins);

	for (utl_IPinMLIter pinIter (locTxPins.Begin()); !pinIter.End(); pinIter++)
	{
	    Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
	    cout << "setting channel " << rsrc.getInstrRelativeId() << " VIH to " << vihLev << "V"<< endl;
	}

	for (utl_IPinMLIter pinIter (locRxPins.Begin()); !pinIter.End(); pinIter++)
	{
	    Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
	    cout << "setting channel " << rsrc.getInstrRelativeId() << " VIH to 1.5V"<< endl;
	}
    }
#endif
}

void MPT_OTA_Vrf::setupPinModes(const utl_IPinML& iPins, const PinML& txPins, const PinML& rxPins, int driveMode)
{
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);

    if (debugPrint() & OTA_DEBUG_INFO)
	cout << "MPT_OTA_Vrf::setupPinModes" << endl;

    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
    {
	utl_IPinML locTxPins = UTL_GetInternalPinML(txPins);
	utl_IPinML locRxPins = UTL_GetInternalPinML(rxPins);

	for (utl_IPinMLIter pinIter (locTxPins.Begin()); !pinIter.End(); pinIter++)
	{
	    Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
	    cout << "setting channel " << rsrc.getInstrRelativeId() << " to PULSE " << endl;
	}

	for (utl_IPinMLIter pinIter (locRxPins.Begin()); !pinIter.End(); pinIter++)
	{
	    Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
	    cout << "setting channel " << rsrc.getInstrRelativeId() << " to TERMINATE " << endl;
	}
    }

    // Set pin modes
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    DIGITAL.SetDriveMode(txPins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode(rxPins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
 
    for (Core::SegmentRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr)
    {
	Core::HWContext::ResourcePusher pushit(hwc, *sItr);
	reg.setResource(*sItr);

	// Program the verniers with the user-specified values.
	if (_DA_FD_vern >= 0)
	    reg.write(PE_CH_DA_DLY,
		      (PE_CH_DA_DLY_D_FD_WE   | ((_DA_FD_vern  << PE_CH_DA_DLY_D_FD_OFFSET)  & PE_CH_DA_DLY_D_FD)));
	if (_EN_FD_vern >= 0)
	    reg.write(PE_CH_EN_DLY,
		      (PE_CH_EN_DLY_EN_FD_WE  | ((_EN_FD_vern  << PE_CH_EN_DLY_EN_FD_OFFSET) & PE_CH_EN_DLY_EN_FD)));
	if (_CMP_FD_vern >= 0)
	    reg.write(PE_CH_CMP_DLY,
		      (PE_CH_CMP_DLY_CA_FD_WE | ((_CMP_FD_vern << PE_CH_CMP_DLY_CA_FD_OFFSET)& PE_CH_CMP_DLY_CA_FD)));
	// Enable or disable pin fail counters for all selected pins, as requested
	// via char param.
	//	    if (pin_state_cmp_en >= 0) {
	//		reg.write(PIN_STATE,
	//			  (PIN_STATE_CMP_EN_WE | ((pin_state_cmp_en << PIN_STATE_CMP_EN_OFFSET) & PIN_STATE_CMP_EN)));
	//	    }
    }  // for sItr

//    if (debugPrint() & OTA_DEBUG_BP)
//    {
//	GenericDlog::DLog(100, rsrc.getSlotId(), 0,
//			  0, 0, 0, 0,   // actual, expect, lower, upper
//			  DCV::DLOG_SCALE_NONE, 
//			  DCV::DLOG_UNIT_INT, "tempBP after driver setups");
//    }
}


void MPT_OTA_Vrf::applyLoopbackFixtureCal(const utl_IPinML& iPins)
{
    if (debugPrint() & OTA_DEBUG_INFO)
	cout << "MPT_OTA_Vrf::applyLoopbackFixtureCal" << endl;
    
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource allClocksRsrcs("MP1_CLOCK");

    double LB_Lengths[84] = {
	237e-12,         // DP_0_D0
	258.25e-12,	 // DP_0_D1
	207.5e-12,	 // DP_0_D2
	226.25e-12,	 // DP_0_D3
	181e-12, 	 // DP_0_D4
	195.75e-12,	 // DP_0_D5
	183.5e-12,	 // DP_0_D6
	193e-12, 	 // DP_0_D7
	213.25e-12,	 // DP_0_D8
	221.75e-12,	 // DP_0_D9
	242.75e-12,	 // DP_0_CP
	252.5e-12,	 // DP_0_CN
	238e-12, 	 // DP_1_D0
	257.5e-12,	 // DP_1_D1
	208.25e-12,	 // DP_1_D2
	226e-12, 	 // DP_1_D3
	180e-12, 	 // DP_1_D4
	196.25e-12,	 // DP_1_D5
	182.75e-12,	 // DP_1_D6
	192.75e-12,	 // DP_1_D7
	212.75e-12,	 // DP_1_D8
	222.75e-12,	 // DP_1_D9
	242.25e-12,	 // DP_1_CP
	252.5e-12,	 // DP_1_CN
	234.25e-12,	 // DP_2_D0
	247e-12, 	 // DP_2_D1
	202.25e-12,	 // DP_2_D2
	216e-12, 	 // DP_2_D3
	172e-12, 	 // DP_2_D4
	187.75e-12,	 // DP_2_D5
	173e-12, 	 // DP_2_D6
	189.5e-12,	 // DP_2_D7
	203.75e-12,	 // DP_2_D8
	218.5e-12,	 // DP_2_D9
	234.5e-12,	 // DP_2_CP
	248.75e-12,	 // DP_2_CN
	233.5e-12,	 // DP_3_D0
	246.75e-12,	 // DP_3_D1
	203.5e-12,	 // DP_3_D2
	217e-12, 	 // DP_3_D3
	172.5e-12,	 // DP_3_D4
	188.5e-12,	 // DP_3_D5
	172.25e-12,	 // DP_3_D6
	189e-12, 	 // DP_3_D7
	204.25e-12,	 // DP_3_D8
	219.25e-12,	 // DP_3_D9
	234.75e-12,	 // DP_3_CP
	249e-12, 	 // DP_3_CN
	245.25e-12,	 // DP_4_D0
	266e-12, 	 // DP_4_D1
	215e-12, 	 // DP_4_D2
	234.25e-12,	 // DP_4_D3
	188e-12, 	 // DP_4_D4
	203e-12, 	 // DP_4_D5
	187.5e-12,	 // DP_4_D6
	201.5e-12,	 // DP_4_D7
	216.25e-12,	 // DP_4_D8
	231e-12, 	 // DP_4_D9
	244.75e-12,	 // DP_4_CP
	265.75e-12,	 // DP_4_CN
	245e-12, 	 // DP_5_D0
	266.25e-12,	 // DP_5_D1
	216e-12, 	 // DP_5_D2
	231.5e-12,	 // DP_5_D3
	187.75e-12,	 // DP_5_D4
	202.25e-12,	 // DP_5_D5
	204e-12, 	 // DP_5_D6
	219.75e-12,	 // DP_5_D7
	234.5e-12,	 // DP_5_D8
	249.5e-12,	 // DP_5_D9
	265.5e-12,	 // DP_5_CP
	290e-12, 	 // DP_5_CN
	246e-12, 	 // DP_6_D0
	265.25e-12,	 // DP_6_D1
	215e-12, 	 // DP_6_D2
	232.5e-12,	 // DP_6_D3
	188.5e-12,	 // DP_6_D4
	203e-12,	 // DP_6_D5
	205e-12,	 // DP_6_D6
	219.75e-12,	 // DP_6_D7
	234.75e-12,	 // DP_6_D8
	249.25e-12,	 // DP_6_D9
	265.25e-12,	 // DP_6_CP
	282e-12,         // DP_6_CN
    };

    //NOTE: This code was copied from the system physical driver
    int slot, chan; //, slotChan;
    const double _Port2Port_RANGE(5.0e-9);
    const double _Port2Port_LSB (_Port2Port_RANGE/(TX_PORT2PORT_DESKEW_VAL+1)); // each LSB is approximately 1.220703125pS (5.0e-9/4096)
 
    // Fixture cal limits.
//   const double _Port2Port_Delta_Max(1.0e-9); // maximum Port2Port trace differences within a board
//   const double _Pin2Pin_Delta_Max(200.0e-12);// maximum Pin2Pin trace differences within a Port
//   const double _TraceLength_Max(3.0e-9);// maximum trace length
    const double _Pin2Pin_HWVal_Max(900.0e-12);// maximum value that can be programmed on the Pin2Pin delay registers(Tx, Rx, Ena).

    Core::HWContext::ResourcePusher pushIt(hwc, rsrc);
    PortRsrcIter pItr(rsrc);
    //Loop on every port and determine the common values for Tx, Atx, Rx ports.
    for (; !pItr.atEnd(); ++pItr) 
    {
	LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference((*pItr).getInstrInfo(), Core::InstrCal::FIELD_CAL));
//	bool WroteTxPortToHW=false, WroteATxPortToHW=false; // to keep track if the Port value got written to HW so we don't rewrite again.
	int portNum ( pItr.getInstrRelativeId());
	int portTxAtxNum=portNum*2;
	int txPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[portTxAtxNum].getD()));
	int aTxPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[portTxAtxNum+1].getD()));
	int rxPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.comparePort.getElement()[portNum].getD()));
	//const Core::CalData::Element *vernSpanCalAccess = &calData.timing.vernierSpan.drive.getElement()[portNum];

	double maxTraceDlyForThisPortTx= -std::numeric_limits<double>::min();
	double maxTraceDlyForThisPortAtx= -std::numeric_limits<double>::min();
	double minTraceDlyForThisPort= std::numeric_limits<double>::max();
	double minTraceDlyForThisPortAtx= std::numeric_limits<double>::max(); // for limits checking only
          
	//
	//find the common values that will go to the port skew.
	// /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Loop on the Tx pins (0..9) and determine the maximum and the minimum pin delay (common delay) for this port.
	Core::Resource txChanRsrcs(*pItr);
	txChanRsrcs -= allClocksRsrcs;  //remove clock resources (pins 10,11, etc.)
	for (Core::RsrcItemIter rItr(txChanRsrcs); !rItr.atEnd(); ++rItr)
	{
	    slot = rItr.getSlotId();
	    chan = rItr.getInstrRelativeId();
//	    slotChan=(slot<<16)|chan;
	    double calTmp = LB_Lengths[chan];  //calValMap[slotChan];

	    if (maxTraceDlyForThisPortTx < calTmp) //calValMap[slotChan])
		maxTraceDlyForThisPortTx = calTmp; //calValMap[slotChan];
	    if (minTraceDlyForThisPort > calTmp) //calValMap[slotChan])
		minTraceDlyForThisPort =  calTmp; //calValMap[slotChan];
	}

#if 0
	// check the delta between pins within a port:
	if ((maxTraceDlyForThisPortTx -minTraceDlyForThisPort) > _Pin2Pin_Delta_Max){
	    char buff[1024];
	    snprintf(buff, sizeof(buff), 
		     "MP_CAL_FIXTURE:: Delta between Data pins within a port is too large.  "
		     "The MP1 instrument supports a finite variance trace length across the data pins of a port.  "
		     "The MP1 board in slot: %d, port: %d, exceeds the maximum allowed variance of: %ss.  "
		     "Shortest trace length found: %ss, longest trace length found: %ss, variance: %ss.  "
		     "Note the trace length value is a combination of the internal trace length of the "
		     "instrument and user trace length provided by fixture calibration.\n",
		     slot, portNum, feng(_Pin2Pin_Delta_Max),
		     feng(minTraceDlyForThisPort), feng(maxTraceDlyForThisPortTx),
		     feng(maxTraceDlyForThisPortTx -minTraceDlyForThisPort));
	    UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
			     buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
#endif
	// Loop on the ATx pins (10,11 or 22,23..) and determine the maximum and the minimum pin delay (common delay) for this port.
	// The minimum is for the whole port (pins: 0-11,..). It is carried over from the ATx channels.
	Core::Resource aTxChanRsrcs(*pItr);
	aTxChanRsrcs &= allClocksRsrcs;  //remove clock resources (pins 10,11, etc.)
	for (Core::RsrcItemIter rItr(aTxChanRsrcs); !rItr.atEnd(); ++rItr) {
	    slot = rItr.getSlotId();
	    chan = rItr.getInstrRelativeId();
//	    slotChan=(slot<<16)|chan;
	    double calTmp = LB_Lengths[chan];  //calValMap[slotChan];

	    if (maxTraceDlyForThisPortAtx < calTmp) //calValMap[slotChan])
		maxTraceDlyForThisPortAtx = calTmp; //calValMap[slotChan];
	    if (minTraceDlyForThisPort > calTmp) //calValMap[slotChan])
		minTraceDlyForThisPort = calTmp; //calValMap[slotChan];
	    if (minTraceDlyForThisPortAtx > calTmp) //calValMap[slotChan])
		minTraceDlyForThisPortAtx = calTmp; //calValMap[slotChan];
	}

#if 0
	// check the delta between pins within a port:
	if ((maxTraceDlyForThisPortAtx -minTraceDlyForThisPortAtx) > _Pin2Pin_Delta_Max)
	{
	    char buff[1024];
	    snprintf(buff, sizeof(buff), 
		     "MP_CAL_FIXTURE:: Delta between clock pins within a port is too large.  "
		     "The MP1 instrument supports a finite variance trace length across the clock pins of a port.  "
		     "The MP1 board in slot: %d, port: %d, exceeds the maximum allowed variance of: %ss.  "
		     "Shortest trace length found: %ss, longest trace length found: %ss, variance: %ss.  "
		     "Note the trace length value is a combination of the internal trace length of the "
		     "instrument and user trace length provided by fixture calibration.\n",
		     slot, portNum, feng(_Pin2Pin_Delta_Max),
		     feng(minTraceDlyForThisPortAtx), feng(maxTraceDlyForThisPortAtx),
		     feng(maxTraceDlyForThisPortAtx - minTraceDlyForThisPortAtx));

	    UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
			     buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
#endif
	// end find common values////////////////////////////////////////////////////////////////////////////////////////////////////
                     
	// convert to HW value.
	int maxTraceDlyForThisPortHwTx = int ((maxTraceDlyForThisPortTx/_Port2Port_LSB) + 0.5);
	int maxTraceDlyForThisPortHwAtx = int ((maxTraceDlyForThisPortAtx/_Port2Port_LSB) + 0.5);
	int minTraceDlyForThisPortHw = int ((minTraceDlyForThisPort/_Port2Port_LSB) + 0.5); 
           
	int val_TX_PORT2PORT_DESKEW = txPort2PortStoredCalVal - maxTraceDlyForThisPortHwTx;
	int val_ATX_PORT2PORT_DESKEW = aTxPort2PortStoredCalVal - maxTraceDlyForThisPortHwAtx;
	int val_RX_PORT2PORT_DESKEW = rxPort2PortStoredCalVal + minTraceDlyForThisPortHw;
          
	// sanity check the per port value.
	// fail if the value of port2port is not valid.
	if (( (val_TX_PORT2PORT_DESKEW <=TX_PORT2PORT_DESKEW_VAL) && (val_TX_PORT2PORT_DESKEW  >=0x0) )&&
	    ( (val_ATX_PORT2PORT_DESKEW<=TX_PORT2PORT_DESKEW_VAL) && (val_ATX_PORT2PORT_DESKEW >=0x0) )&&
	    ( (val_RX_PORT2PORT_DESKEW <=RX_PORT2PORT_DESKEW_VAL) && (val_RX_PORT2PORT_DESKEW >=0x0) ))
	{ 
	    reg.setResource(txChanRsrcs);
	    reg.write( TX_PORT2PORT_DESKEW,  val_TX_PORT2PORT_DESKEW);
	    reg.write( RX_PORT2PORT_DESKEW,  val_RX_PORT2PORT_DESKEW);

	    reg.setResource(aTxChanRsrcs);
	    reg.write( TX_PORT2PORT_DESKEW,  val_ATX_PORT2PORT_DESKEW);

	    calData.timing.fixtureCalCache.fixtureTxPortToPort.accessElement()[portNum].setI(val_TX_PORT2PORT_DESKEW);
	    calData.timing.fixtureCalCache.fixtureAtxPortToPort.accessElement()[portNum].setI(val_ATX_PORT2PORT_DESKEW);
	    calData.timing.fixtureCalCache.fixtureRxPortToPort.accessElement()[portNum].setI(val_RX_PORT2PORT_DESKEW);

	    if (debugPrint() & OTA_DEBUG_FIXTURE_CAL)
	    {
		std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Caldata Read from Cal File:"
			  <<std::hex <<" txPort2PortStoredCalVal =0x" <<txPort2PortStoredCalVal<<"("<<std::dec<<txPort2PortStoredCalVal
			  <<std::hex <<") aTxPort2PortStoredCalVal =0x" <<aTxPort2PortStoredCalVal<<"("<<std::dec<<aTxPort2PortStoredCalVal
			  <<std::hex <<") rxPort2PortStoredCalVal =0x" <<rxPort2PortStoredCalVal<<"("<<std::dec<<rxPort2PortStoredCalVal<<")"
			  <<std::endl;
		std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Trace Length in Sec Max and Min:"
			  <<" maxTraceDlyForThisPortTx =" <<maxTraceDlyForThisPortTx
			  <<" maxTraceDlyForThisPortAtx =" <<maxTraceDlyForThisPortAtx
			  <<" minTraceDlyForThisPort =" <<minTraceDlyForThisPort
			  <<std::endl;
		std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Trace Length Hw Max and Min:"
			  <<std::hex <<" maxTraceDlyForThisPortHwTx =0x" <<maxTraceDlyForThisPortHwTx<<"("<<std::dec<<maxTraceDlyForThisPortHwTx
			  <<std::hex <<") maxTraceDlyForThisPortHwAtx =0x" <<maxTraceDlyForThisPortHwAtx<<"("<<std::dec<<maxTraceDlyForThisPortHwAtx
			  <<std::hex <<") minTraceDlyForThisPortHw =0x" <<minTraceDlyForThisPortHw<<"("<<std::dec<<minTraceDlyForThisPortHw<<")"
			  <<std::endl;
		std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port saved to HW:"
			  <<std::hex <<"  val_TX_PORT2PORT_DESKEW=0x" <<val_TX_PORT2PORT_DESKEW<<"("<<std::dec<<val_TX_PORT2PORT_DESKEW
			  <<std::hex <<") val_ATX_PORT2PORT_DESKEW =0x" <<val_ATX_PORT2PORT_DESKEW<<"("<<std::dec<<val_ATX_PORT2PORT_DESKEW
			  <<std::hex <<") val_RX_PORT2PORT_DESKEW =0x" <<val_RX_PORT2PORT_DESKEW<<"("<<std::dec<<val_RX_PORT2PORT_DESKEW<<")"
			  <<std::endl;
	    }

	    //loop on the pins on this port again and save the perpin data to the HW.
	    //The data will be the (maxDly - pindly).
	    for (Core::RsrcItemIter rItr(*pItr); !rItr.atEnd(); ++rItr)
	    {
		slot = rItr.getSlotId();
		chan = rItr.getInstrRelativeId();
//		slotChan=(slot<<16)|chan;
		Core::Resource ChanRsrc(*rItr);
		double maxTraceDlyForThisPort(maxTraceDlyForThisPortTx);

		if (aTxChanRsrcs.fullyContains(ChanRsrc))
		    maxTraceDlyForThisPort=maxTraceDlyForThisPortAtx;
		;
		double txValuePerPin = maxTraceDlyForThisPort - LB_Lengths[chan];  //calValMap[slotChan]; // remove the Max port common dly for this pin
		double rxValuePerPin =  LB_Lengths[chan] - minTraceDlyForThisPort; // remove the Min port common dly for this pin

		int txPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drive.getElement()[chan].getD()));
		int txEnaPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.enable.getElement()[chan].getD()));
		int rxPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.compare.getElement()[chan].getD()));

		double txVernSpanVal= calData.timing.vernierSpan.drive.getElement()[chan].getD();
		double enVernSpanVal= calData.timing.vernierSpan.enable.getElement()[chan].getD();
		double rxVernSpanVal= calData.timing.vernierSpan.compare.getElement()[chan].getD();


		int txTraceValuePerPinHw= static_cast<unsigned int>(static_cast<int> ((txValuePerPin/txVernSpanVal) + 0.5)); 
		int rxTraceValuePerPinHw= static_cast<unsigned int>(static_cast<int> ((rxValuePerPin/rxVernSpanVal) + 0.5));
                 
		// Read the current values from the Cal file:
                 
		int txCombinedValuePerPinHw= txPin2PinStoredCalVal + txTraceValuePerPinHw ;
		int txEnaCombinedValuePerPinHw= (txEnaPin2PinStoredCalVal & PE_CH_EN_DLY_EN_FD) + txTraceValuePerPinHw ; // add the trace value to the enable also
		int rxCombinedValuePerPinHw= (rxPin2PinStoredCalVal & PE_CH_CMP_DLY_CA_FD) + rxTraceValuePerPinHw ;
                
		if (debugPrint() & OTA_DEBUG_FIXTURE_CAL)
		{
		    std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin Caldata Read from Cal File:"
			      <<std::hex <<"  txPin2PinStoredCalVal=0x" <<txPin2PinStoredCalVal<<"("<<std::dec<<txPin2PinStoredCalVal
			      <<std::hex <<") txEnaPin2PinStoredCalVal =0x" <<txEnaPin2PinStoredCalVal<<"("<<std::dec<<txEnaPin2PinStoredCalVal
			      <<std::hex <<") rxPin2PinStoredCalVal =0x" <<rxPin2PinStoredCalVal<<"("<<std::dec<<rxPin2PinStoredCalVal<<")"
			      <<std::endl;
		    std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin Trace Length:"
			      <<" txVernSpanVal =" << txVernSpanVal
			      <<" rxVernSpanVal =" << rxVernSpanVal
			      <<" trace length =" <<LB_Lengths[chan]  //calValMap[slotChan]
			      <<" Normalized txValuePerPin =" <<txValuePerPin<<" Normalized rxValuePerPin =" <<rxValuePerPin
			      <<" maxDlyPortTx=" << maxTraceDlyForThisPortTx <<" maxTraceDlyForThisPortAtx=" << maxTraceDlyForThisPortAtx<<" minDlyPort="<< minTraceDlyForThisPort
			      <<" Normalized txTraceValuePerPinHw =0x" <<txTraceValuePerPinHw<<"("<<std::dec<<txTraceValuePerPinHw
			      <<std::hex <<") Normalized rxTraceValuePerPinHw =0x" <<rxTraceValuePerPinHw<<"("<<std::dec<<rxTraceValuePerPinHw<<")"
			      <<std::endl;

		    std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin saved to HW:"
			      <<std::hex <<"  TX_PIN2PIN_DESKEW=0x" <<txCombinedValuePerPinHw<<"("<<std::dec<<txCombinedValuePerPinHw
			      <<std::hex <<") PE_CH_EN_DLY =0x" <<txEnaCombinedValuePerPinHw<<"("<<std::dec<<txEnaCombinedValuePerPinHw
			      <<std::hex <<") PE_CH_CMP_DLY =0x" <<rxCombinedValuePerPinHw<<"("<<std::dec<<rxCombinedValuePerPinHw<<")"
			      <<std::endl;
		}
                 
		// convert the HW values to float to check the limits in seconds.
		double txCombinedValuePerPinSec= (txCombinedValuePerPinHw * txVernSpanVal);
		double txEnaCombinedValuePerPinSec= (txEnaCombinedValuePerPinHw * enVernSpanVal);
		double rxCombinedValuePerPinSec= (rxCombinedValuePerPinHw * rxVernSpanVal);

		if ( ((txCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(txCombinedValuePerPinSec>=0)) &&
		     ((txEnaCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(txEnaCombinedValuePerPinSec>=0)) &&
		     ((rxCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(rxCombinedValuePerPinSec>=0x0)))
		{ 
		    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		    reg.setResource(hwc.getResource());

		    reg.write( TX_PIN2PIN_DESKEW,  txCombinedValuePerPinHw);
		    reg.write( PE_CH_EN_DLY,  txEnaCombinedValuePerPinHw | PE_CH_EN_DLY_EN_FD_WE );
		    reg.write( PE_CH_CMP_DLY,  rxCombinedValuePerPinHw |  PE_CH_CMP_DLY_CA_FD_WE);

		}
		else{
		    char buff[1024];
		    snprintf(buff, sizeof(buff),
			     "MP_CAL_FIXTURE:: Hardware adjustment limits exceeded.  "
			     " Slot=%d Chan=%d limit=%ss"
			     ", requested TX pin-to-pin adjustment=%ss"
			     ", requested Enable pin-to-pin adjustment=%ss"
			     ", requested Compare pin-to-pin adjustment=%ss"
			     ", max trace delay for port=%ss, min trace delay for port=%ss"
			     ", TX per pin=%ss, RX per pin=%ss, TX Vernier span value=%ss"
			     ", EN Vernier span value=%ss, RX Vernier span value=%ss.  \n",
			     slot, chan,
			     feng(_Pin2Pin_HWVal_Max), feng(txCombinedValuePerPinSec),
			     feng(txEnaCombinedValuePerPinSec), feng(rxCombinedValuePerPinSec),
			     feng(maxTraceDlyForThisPort ), feng(minTraceDlyForThisPort),
			     feng(txValuePerPin), feng(rxValuePerPin), feng(txVernSpanVal),
			     feng(enVernSpanVal), feng(rxVernSpanVal)
			     );
		    UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
				     buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		}
	    }
	}// if(( (maxTraceDlyForThisPort<)..
    }  //port loop
}  //MPT_OTA_Vrf::applyLoopbackFixtureCal


//typedef std::map<int, int> failDat;
typedef std::map<int, std::map <int, int> > allPinFailDat;  //[clock delay][channel]
allPinFailDat PFD;

static void getFailCnts(const utl_IPinML& rxPins, signed int clkDelay, signed int &totFailCnt, allPinFailDat &pinFailInfo)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource rxRsrc(rxPins.GetFilteredTesterBusResource());

    totFailCnt = 0;
    int failCnt, chNum;
    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
	reg.setResource(*rsrcItr);
	chNum = (*rsrcItr).getInstrRelativeId();
	failCnt = (reg.read(PFC_FAIL_CNT) & PFC_FAIL_CNT_VAL) >> PFC_FAIL_CNT_VAL_OFFSET;
	pinFailInfo[clkDelay][chNum] = failCnt;
	totFailCnt += failCnt;
	//cout << "    " << failCnt;
    }
    //cout << endl;
}


void MPT_OTA_Vrf::searchPattern(const utl_IPinML& iPins, const utl_IPinML& portPins,
				const utl_IPinML& txPins, const utl_IPinML& rxPins, 
				std::string &patFile, std::string &seqName,
				searchInfoFreq &searchResults, searchInfoFreq &perPinInfo,
				int testType, int freqNum,
				bool overridePer)
{
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    Core::Resource allPinsRsrc(_slotAllPins.GetFilteredTesterBusResource());

    //If we're not changing period, no need t o call setPeriod aagain.
    if (freqNum != _curFreq)
    {
	_curFreq = freqNum;
	if (overridePer)
	{
	    Core::HWContext::ResourcePusher pushAll(hwc, allPinsRsrc);  //Make sure we're talking to all pins

	    //over-ride pattern frequency (used for toggle patterns)
	    if (debugPrint() & OTA_DEBUG_INFO)
		cout << "Overriding period value with " << freqInfo[freqNum].perVal * 1e9 << "nS (" << freqInfo[freqNum].freqName << ")" << endl;
	    loader-> setPeriod(hwc, freqInfo[freqNum].perVal, 1);
	}

	else if (_dutPeriod >= 0.9375e-9)
	{
	    if (debugPrint() & OTA_DEBUG_INFO)
	    {
		cout << "DUT period from char parameter = " << _dutPeriod << ", freq = " << (1.0/_dutPeriod) << endl;
	    }
	    Core::HWContext::ResourcePusher pushAll(hwc, allPinsRsrc);  //Make sure we're talking to all pins
	    loader-> setPeriod(hwc, _dutPeriod, 1);
	}
    }
    char grpName[128];
    snprintf(grpName, sizeof(grpName), "Slot%dPins", rsrc.getSlotId());
    if (debugPrint() & OTA_DEBUG_INFO)
    {
	cout << "Testing slot " << rsrc.getSlotId() << endl;
	cout << "Testing pins in group " << grpName << endl;
    }

    //Create resource for whole board (slotRsrc)
    PinML tmpPins(grpName);
    utl_IPinML slotPins = UTL_GetInternalPinML(tmpPins);
    Core::Resource slotRsrc(slotPins.GetFilteredTesterBusResource());
    reg.setResource(slotRsrc);
    reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);  //Disable all

    //Create resource for all pins in current port
    Core::Resource portRsrc(portPins.GetFilteredTesterBusResource());

    //Create resource for current port TX
    Core::Resource txRsrc(txPins.GetFilteredTesterBusResource());

    //Create resource for current port RX
    Core::Resource rxRsrc(rxPins.GetFilteredTesterBusResource());
    Core::Resource firstRxPin(rxRsrc.getFirstResourceItem());
    int rxChan = firstRxPin.getInstrRelativeId();
    int rxPortNum = rxChan / MAX_CHANNELS_PER_PORT_MP1;

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    int initFailCnt = -1;
    int halfFailCnt = -1;

    signed int &firstNotAllFAIL = searchResults[freqNum][rxPortNum].firstNotAllFAIL;
    firstNotAllFAIL = -1; 

    signed int &f2p_halfFailPoint = searchResults[freqNum][rxPortNum].f2p_halfFailPoint;
    f2p_halfFailPoint = -1;

    signed int &firstAllPASS = searchResults[freqNum][rxPortNum].firstAllPASS;
    firstAllPASS = -1;
     
    signed int &firstNotAllPASS = searchResults[freqNum][rxPortNum].firstNotAllPASS;
    firstNotAllPASS = -1;    //first delay setting after all PASS seen where NOT all PASS seen

    signed int &p2f_halfFailPoint = searchResults[freqNum][rxPortNum].p2f_halfFailPoint;
    p2f_halfFailPoint = -1;  //first delay setting after all PASS seen where 1/2 PASS / FAIL seen

    int closest_f2p = 1000;
    int closest_p2f = 1000;

    int num0s = 0;
    std::map <int, int> num0sPP;  //per-pin version
    num0sPP.clear();

    int stepCnt = 0;

    char dlogMsg[256];

    signed int cacheRxPort2Port = 0;

    enum {
	leadingCoarse = 0,
	leadingMed,
	leadingFine,
	trailingCoarse,
	trailingMed,
	trailingFine
    };

    Core::Resource firstTxPin(txRsrc.getFirstResourceItem());
    int txChan = firstTxPin.getInstrRelativeId();
    int modTxChan = txChan % MAX_CHANNELS_PER_PORT_MP1;
    int txPortNum = txChan / MAX_CHANNELS_PER_PORT_MP1;

    try 
    {
	Core::HWContext::ResourcePusher pushAll(hwc, allPinsRsrc);  //Make sure we're talking to all pins
//	if (patFile != _curPatFile)
	{
	    if (debugPrint() & OTA_DEBUG_INFO)
		cout << "Loading new pattern " << patFile << endl;
	    loader->load(patFile.c_str(), hwc, true);
	    _curPatFile = patFile;
	}

	if (testType == DELAY_TEST)
	{
	    if (!_useFixtureCal)
	    {
		reg.setResource(txRsrc);

		_cacheTxPort2Port = (reg.read(TX_PORT2PORT_DESKEW) & TX_PORT2PORT_DESKEW_VAL) >> TX_PORT2PORT_DESKEW_VAL_OFFSET;
		if (debugPrint() & OTA_DEBUG_FIXTURE_CAL)  //LB_CORR)
		    cout << "Cached TX_PORT2PORT_DESKEW value of " << _cacheTxPort2Port << endl;

		//NOTE: These writes MUST be done AFTER setPeriod is called.  The setPeriod function
		//restores RX_PORT2PORT_DESKEW and TX_PORT2PORT_DESKEW to their calibrated values
		//before exiting

		//Modify TX_PORT2PORT_DESKEW with TX side LB length
		//__FIX_ME  need more smarts for ports 4 - 6, i.e. average the two TX Ports
		int txLbCorr;
		if (modTxChan < 9)
		    txLbCorr = int(_aveLbLengths[txPortNum] / _engineLSB_pS);  //Convert TX LB length to timing LSBs
		else
		    txLbCorr = int(_ckLbLengths[txPortNum] / _engineLSB_pS);  //Convert TX LB length to timing LSBs
		signed int newTxP2P = _cacheTxPort2Port - txLbCorr;

		if (debugPrint() & OTA_DEBUG_FIXTURE_CAL)  //LB_CORR)
		{
		    cout << "Original TX_PORT2PORT_DESKEW for port " << txPortNum << " = " << _cacheTxPort2Port << endl;
		    cout << "TX LB length for port " << txPortNum << " = ";
		    if (modTxChan < 9)
			cout << _aveLbLengths[txPortNum];
		    else
			cout << _ckLbLengths[txPortNum];
		    cout << "pS ("<< txLbCorr << ")"<< endl;
		    cout << "Modified TX_PORT2PORT_DESKEW for port " << txPortNum << " = " << newTxP2P << endl;
		}

		reg.setResource(txRsrc);
		reg.write(TX_PORT2PORT_DESKEW, (newTxP2P & TX_PORT2PORT_DESKEW_VAL) << TX_PORT2PORT_DESKEW_VAL_OFFSET);
		if (!simMode)
		{
		    Cosmos::MicroSecDelay::wait(1000);  //1mS delay
		}

		//Modify RX_PORT2PORT_DESKEW with RX side LB length
		reg.setResource(rxRsrc);
		Core::Resource firstRxPin(rxRsrc.getFirstResourceItem());
		int rxChan = firstRxPin.getInstrRelativeId();
		int modRxChan = rxChan % MAX_CHANNELS_PER_PORT_MP1;

		cacheRxPort2Port = (reg.read(RX_PORT2PORT_DESKEW) & RX_PORT2PORT_DESKEW_VAL) >> RX_PORT2PORT_DESKEW_VAL_OFFSET;
		//__FIX_ME  need more smarts for ports 4 - 6, i.e. average the two TX Ports
		int rxLbCorr;
		if (modRxChan < 9)
		    rxLbCorr = int(_aveLbLengths[rxPortNum] / _engineLSB_pS);  //Convert RX LB length to timing LSBs
		else
		    rxLbCorr = int(_ckLbLengths[rxPortNum] / _engineLSB_pS);  //Convert RX LB length to timing LSBs
		signed int newRxP2P = cacheRxPort2Port + rxLbCorr;

		if (debugPrint() & OTA_DEBUG_FIXTURE_CAL)  //LB_CORR)
		{
		    cout << "Original RX_PORT2PORT_DESKEW for port " << rxPortNum << " = " << cacheRxPort2Port << endl;
		    cout << "RX LB length for port " << rxPortNum << " = ";
		    if (modRxChan < 9)
			cout << _aveLbLengths[rxPortNum];
		    else
			cout << _ckLbLengths[rxPortNum];
		    cout << "pS ("<< rxLbCorr << ")"<< endl;
		    cout << "Modified RX_PORT2PORT_DESKEW for port " << rxPortNum << " = " << newRxP2P << endl;
		    cout << "Writing TX delay value of " << _curTxT0Delay << endl;
		}

		reg.write(RX_PORT2PORT_DESKEW, (newRxP2P & RX_PORT2PORT_DESKEW_VAL) << RX_PORT2PORT_DESKEW_VAL_OFFSET);
	    }
	    reg.setResource(txRsrc);
	    reg.write(TX_T0_OFFSET_PE, _curTxT0Delay);
	}  //if testType == DELAY_TEST
	else
	{
	    reg.setResource(txRsrc);
	    reg.write(TX_T0_OFFSET_PE, 0);
	}

	reg.setResource(rxRsrc);
	reg.write(RX_T0_OFFSET_PE, 0);

	reg.setResource(rsrc);
	if (_capMemDepth > 0) {
//	    setupCaptureMemory(hwc, _capMemAddr, _capMemDepth);
	}

	//needs to be after pattern load / set_period for now
	reg.setResource(slotRsrc);
	reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);  //Disable all

	for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    int tmpSlot = (*rsrcItr).getSlotId();
	    int tmpChan = (*rsrcItr).getInstrRelativeId();
	    int modChan = tmpChan % MAX_CHANNELS_PER_PORT_MP1;
	    if ((modChan != 9) && (modChan != 11))
	    {
		if (debugPrint() & OTA_DEBUG_PIN_SETUP)
		{
		    cout << "Enabling fails on slot " << tmpSlot << ", channel " << tmpChan << " in iPins" << endl;
		}
		reg.setResource(*rsrcItr);
		reg.write(PIN_STATE, PIN_STATE_CMP_EN | PIN_STATE_CMP_EN_WE);
	    }

	    perPinInfo[freqNum][tmpChan].firstAllPASS = -1;
	    perPinInfo[freqNum][tmpChan].firstNotAllPASS = -1;
	}

	if (debugPrint() & OTA_DEBUG_INFO)
	{
	    GenericDlog::DLog(11111, rsrc.getSlotId(), 0,
			      0, 0, 0, 0,   // actual, expect, lower, upper
			      DCV::DLOG_SCALE_NONE, 
			      DCV::DLOG_UNIT_INT, "tempBP after fail disable, post pattern load");
	}

	signed int rxDelay;
	int maxLoop = 1;
	if (_doMeasRepeats)
	{
	    maxLoop = (_numMeasRepeats > 1024) ? 1 : _numMeasRepeats;
	}

	std::map<int, double> maxFirstAllPASS;  //per pin
	std::map<int, double> minFirstAllPASS;
	std::map<int, double> totFirstAllPASS;
 	std::map<int, double> maxFirstNotAllPASS;
	std::map<int, double> minFirstNotAllPASS;
	std::map<int, double> totFirstNotAllPASS;
 	std::map<int, double> maxEyeWidth;
	std::map<int, double> minEyeWidth;
	std::map<int, double> totEyeWidth;
	signed int pinFirstAllPASS_delay = -1;
	signed int pinFirstNotAllPASS_delay = -1;

	for (int loopCnt = 0; loopCnt < maxLoop; loopCnt++)
	{

	    int tmpSlot;
	    int tmpChan;
	    firstAllPASS = -1;
	    firstNotAllPASS = -1;

	    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
	    {
		tmpSlot = (*rsrcItr).getSlotId();
		tmpChan = (*rsrcItr).getInstrRelativeId();

		perPinInfo[freqNum][tmpChan].firstAllPASS = -1;
		perPinInfo[freqNum][tmpChan].firstNotAllPASS = -1;
		if (loopCnt == 0)
		{
		    maxFirstAllPASS[tmpChan] = -1;
		    minFirstAllPASS[tmpChan] = 1000;
		    totFirstAllPASS[tmpChan] = 0;
		    maxFirstNotAllPASS[tmpChan] = -1;
		    minFirstNotAllPASS[tmpChan] = 1000;
		    totFirstNotAllPASS[tmpChan] = 0;
		    maxEyeWidth[tmpChan] = -1;
		    minEyeWidth[tmpChan] = 1000;
		    totEyeWidth[tmpChan] = 0;
		}
	    }

	    if ((loopCnt > 0) && (rxDelay > 100))
		rxDelay = pinFirstAllPASS_delay - 100;
	    else
		rxDelay = _rxDlySweepStart;

	    if (debugPrint() & OTA_DEBUG_SCAN_ALL && (_rxDlySweepStart == 0))
		_rxDlySweepStop = 0x1FFF;

	    reg.setResource(rxRsrc);
	    reg.write(RX_T0_OFFSET_PE, rxDelay);

	    bool firstExec = true;
	    bool headerPrint = false;
	    pinFirstAllPASS_delay = -1;
	    pinFirstNotAllPASS_delay = -1;
//	    signed int pinLastNotAllPASS_delay = -1;
	    Core::RsrcItemIter rsrcItr(rxRsrc);
	    tmpSlot = (*rsrcItr).getSlotId();
//	    tmpChan = (*rsrcItr).getInstrRelativeId();
	    int eyeTestMode = leadingCoarse;

// =========================================================================================

	    if (_runShmoosOnly)
	    {
		cout << "    Testing port " << txPortNum << " driving ";
		if (txPortNum > 3)
		{
		    cout << "ports";
		    if (txPortNum == 4)
			cout << " 5 & 6";
		    else if (txPortNum == 5)
			cout << " 4 & 6";
		    else if (txPortNum == 6)
			cout << " 4 & 5";
		}
		else
		    cout << "port " << rxPortNum;
		cout << endl;

		int chNum, modChan;
		signed int cmVal = 0;

		if (!_useFixtureCal)
		{
		    reg.setResource(rxRsrc);
		    cmVal = reg.read(RX_T0_OFFSET_CM);
		    cout << " original RX_T0_OFFSET_PE = " << cmVal << endl;
		    reg.write(RX_T0_OFFSET_CM, cmVal - 128);
		    cout << " new RX_T0_OFFSET_PE = " << reg.read(RX_T0_OFFSET_CM) << endl;
		    Cosmos::MicroSecDelay::wait(10000);
		}

		do
		{
		    signed int failCnt = 0;
//		    bool allPinsDone = true;
		    // Start pattern execution, without the usual checking and verbose data
		    // dumps provided by "Start."
		    Core::HWContext::ResourcePusher pushAll(hwc, allPinsRsrc);  //Make sure we're talking to all pins
		    loader->start(seqName.c_str(), hwc, 0.0, true);
		    Cosmos::MicroSecDelay::wait(10000);

		    reg.setResource(rsrc);

		    //          pins    clk dly, total    per-pin fails <int, <int, int>>
		    getFailCnts(rxPins, rxDelay, failCnt, PFD);

		    if (!headerPrint)
		    {
			printf("                                            ");
			for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			{
			    chNum = (*rsrcItr).getInstrRelativeId();
			    modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
			    if ((modChan != 9) && (modChan != 11))
				printf("  %4d  ", chNum);
			}
			printf("\n");
			headerPrint = true;
		    }

		    // Display Cycle counter, fail counter, and capture memory.
		    printf("RX_T0_OFFSET_PE = 0x%04X ", rxDelay);
		    printf("fail count = %6d ",  failCnt);
		    if (failCnt > 0)
		    {
			for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			{
			    chNum = (*rsrcItr).getInstrRelativeId();
			    modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
			    if ((modChan != 9) && (modChan != 11))
				printf("  %4d  ", PFD[rxDelay][chNum]);  //reg.read(PFC_FAIL_CNT));
			}
		    }
		    cout << endl;

		    reg.setResource(rxRsrc);
		    reg.write(RX_T0_OFFSET_PE, rxDelay);  // 1/2 UI @533MHz
		    Cosmos::MicroSecDelay::wait(10000);

		    rxDelay += _rxDlySweepInc;
		}  while ((firstAllPASS == -1) && (rxDelay < _rxDlySweepStop));

		GenericDlog::DLog(22222, 0, 0,
				  1, 1, 1, 1,   // actual, expect, lower, upper
				  DCV::DLOG_SCALE_NONE, 
				  DCV::DLOG_UNIT_INT, "BP after shmoo");


		if (!_useFixtureCal)
		{
		    reg.setResource(rxRsrc);
		    reg.write(RX_T0_OFFSET_CM, cmVal);
		    Cosmos::MicroSecDelay::wait(10000);
		}

		return;
	    }  //if _runShmoosOnly

// =========================================================================================

	    else if (_charEyeWidth)
	    {
		do
		{
		    signed int failCnt = 0;
		    //bool allPinsDone = true;
		    int tmpChan;
		    // Start pattern execution, without the usual checking and verbose data
		    // dumps provided by "Start."
		    loader->start(seqName.c_str(), hwc, 0.0, true);
		    Cosmos::MicroSecDelay::wait(10000);

		    reg.setResource(rsrc);

		    allPinFailDat pinFailDat;
		    pinFailDat.clear();
		    //          pins    clk dly, total    per-pin fails <int, <int, int>>
		    getFailCnts(rxPins, rxDelay, failCnt, pinFailDat);

		    //count the number of AllPASS vectors.  If we see a non-allPASS condition, reset the count
		    if (failCnt == 0)
		    {
			num0s++;
			for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			{
			    tmpChan = (*rsrcItr).getInstrRelativeId();
			    num0sPP[tmpChan]++;
			}
			if ((firstAllPASS == -1) && (num0s == 3))
			{
			    firstAllPASS = rxDelay;
			    if (debugPrint() & OTA_DEBUG_SEARCH)
			    {
				if (debugPrint() & OTA_DEBUG_SEARCH)
				    cout << ">>>>>Found 1st all PASS at " << firstAllPASS << endl;
				GenericDlog::DLog(22222, 0, 0,
						  1, 1, 1, 1,   // actual, expect, lower, upper
						  DCV::DLOG_SCALE_NONE, 
						  DCV::DLOG_UNIT_INT, "BP @ first ALL PASS");
			    }
			}
		    }

		    if (stepCnt == 0)
		    {
			initFailCnt = failCnt;
			halfFailCnt = failCnt / 2;

			if (debugPrint() & OTA_DEBUG_SEARCH)
			{
			    cout << "Initial fail count = " << initFailCnt << endl;
			    cout << "Half fail count    = " << halfFailCnt << endl;
			}

			//allPinsDone = false;
		    }
		    else
		    {
			//check global fail cnt
			if (failCnt == 0)
			{
			    if ((firstAllPASS == -1) && (num0s == 3))
			    {
				firstAllPASS = rxDelay;
				if (debugPrint() & OTA_DEBUG_SEARCH)
				{
				    if (debugPrint() & OTA_DEBUG_SEARCH)
					cout << ">>>>>Found 1st all PASS at " << firstAllPASS << endl;
				    GenericDlog::DLog(22222, 0, 0,
						      1, 1, 1, 1,   // actual, expect, lower, upper
						      DCV::DLOG_SCALE_NONE, 
						      DCV::DLOG_UNIT_INT, "BP @ first ALL PASS");
				}

			    }

			}  //failCnt == 0
			else
			{
			    //Check for first instace of NOT ALL FAIL
			    if ((failCnt < initFailCnt) && (firstNotAllFAIL == -1))
			    {
				firstNotAllFAIL = rxDelay;
				if (debugPrint() & OTA_DEBUG_SEARCH2)
				    cout << "Found 1st NOT ALL FAIL at " << firstNotAllFAIL << endl;
			    }

			    //Check for first instace of global NOT ALL PASS
			    if ((firstAllPASS != -1) && (firstNotAllPASS == -1))
			    {
				//if we've already seen ALL PASS record point of first fail
				firstNotAllPASS = rxDelay;
				if (debugPrint() & OTA_DEBUG_SEARCH)
				    cout << "Found 1st NOT ALL PASS at " << firstNotAllPASS << endl;
			    }

			    if (failCnt < initFailCnt)
			    {
				signed int tmpVal;
				if (firstAllPASS == -1)// && (f2p_halfFailPoint == -1))
				{
				    tmpVal = abs(halfFailCnt - failCnt);
				    if (tmpVal < closest_f2p)
				    {
					f2p_halfFailPoint = rxDelay;
					if (debugPrint() & OTA_DEBUG_SEARCH2)
					    cout << "Updating closest_f2p - diff = " << abs(halfFailCnt - failCnt) << " fail count = " << failCnt << " at " << rxDelay << endl;
					closest_f2p = tmpVal;
				    }
				}

				if (firstAllPASS != -1)// && (p2f_halfFailPoint == -1))
				{
				    tmpVal = abs(halfFailCnt - failCnt);
				    if (tmpVal < closest_p2f)
				    {
					p2f_halfFailPoint = rxDelay;
					if (debugPrint() & OTA_DEBUG_SEARCH2)
					    cout << "Updating closest_p2f - diff = " << abs(halfFailCnt - failCnt) << " fail count = " << failCnt << " at " << rxDelay << endl;
					closest_p2f = tmpVal;
				    }
				}
			    }  //if failCnt < initFailCnt
			}  //failCnt != 0
		    }  //stepCnt != 0;

		    if (((debugPrint() & OTA_DEBUG_INFO)) && firstExec)
		    {
			DisplayCounters(iPins);
			firstExec = false;
		    }

		    if (debugPrint() & OTA_DEBUG_DISP_PPFCS)
		    {
			int chNum;
			if (!headerPrint)
			{
			    printf("                                            ");
			    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			    {
				chNum = (*rsrcItr).getInstrRelativeId();
				int modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
				if ((modChan != 9) && (modChan != 11))
				    printf("  %4d  ", chNum);
			    }
			    printf("\n");
			    headerPrint = true;
			}

			// Display Cycle counter, fail counter, and capture memory.
			printf("RX_T0_OFFSET_PE = 0x%04X ", rxDelay);
			printf("fail count = %6d ",  failCnt);
			if (failCnt > 0)
			{
			    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			    {
				chNum = (*rsrcItr).getInstrRelativeId();
				int modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
				if ((modChan != 9) && (modChan != 11))
				    printf("  %4d  ", pinFailDat[rxDelay][chNum]);  //reg.read(PFC_FAIL_CNT));
			    }
			}
			cout << endl;
		    }

		    int coarseDlyInc;
		    if (testType == EYE_WIDTH_TEST)
		    {
			if ((firstAllPASS == -1) && (eyeTestMode == leadingCoarse))
			{
			    coarseDlyInc = 16;
			    //		    cout << "Coarse search increment" << endl;
			    rxDelay += coarseDlyInc;
			}
			else if ((firstAllPASS != -1) && (eyeTestMode == leadingCoarse))
			{
			    //if we've found firstAllPASS then reset this, back up, and search using fine inc
			    if (debugPrint() & OTA_DEBUG_SEARCH2)
				cout << "firstAllPASS COARSE found - setting up for fine search increment" << endl;

			    rxDelay -= (coarseDlyInc * 4);

			    if (rxDelay <  0)
				rxDelay = 0;

			    firstAllPASS = -1;
			    num0s = 0;
			    eyeTestMode = leadingFine;
			}
			else if ((firstAllPASS != -1) && (eyeTestMode == leadingFine) && (firstNotAllPASS == -1))
			{
			    //we've found firstAllPASS fine, now revert back to coarse until firstNotAllPASS found
			    if (debugPrint() & OTA_DEBUG_SEARCH2)
				cout << "firstAllPASS FINE found - setting up for coarse search increment" << endl;
			    eyeTestMode = trailingCoarse;
			    coarseDlyInc = 128;
			    rxDelay += coarseDlyInc;
			}
			else if ((firstAllPASS != -1) && (eyeTestMode == trailingCoarse) && (firstNotAllPASS == -1))
			    rxDelay += coarseDlyInc;
			else if ((firstNotAllPASS != -1) && (eyeTestMode == trailingCoarse))
			{
			    if (debugPrint() & OTA_DEBUG_SEARCH2)
				cout << "firstNotAllPASS found - setting up for fine search increment" << endl;

			    rxDelay -= (coarseDlyInc * 2);

			    firstNotAllPASS = -1;
			    eyeTestMode = trailingFine;
			}
			else
			    rxDelay += _rxDlySweepInc;
		    }  //if EYE_WIDTH_TEST
		    else
			rxDelay += _rxDlySweepInc;

		    //Update RX offset
		    reg.setResource(rxRsrc);
		    reg.write(RX_T0_OFFSET_PE, rxDelay);  // 1/2 UI @533MHz
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(10000); }

		    stepCnt++;

		    if (testType == DELAY_TEST)
		    {
			//If we're doing a delay test, bail if we've found
			//the first ALLPASS point
			if ((firstAllPASS != -1) && 
			    (!(debugPrint() & OTA_DEBUG_SCAN_ALL)))
			    break;

			if ((firstAllPASS != -1) && (rxDelay > (_rxDlySweepStop)))
			{
			    snprintf(dlogMsg, sizeof(dlogMsg), "All PASS zone NOT found!  Search START = %d, Search STOP = %d", _rxDlySweepStart, _rxDlySweepStop);
			    GenericDlog::DLog(12345, tmpSlot, tmpChan,
					      1, 0, 0, 0,   // actual, expect, lower, upper
					      DCV::DLOG_SCALE_NONE, 
					      DCV::DLOG_UNIT_INT,
					      dlogMsg);
			}
		    }
		    else if (testType == EYE_WIDTH_TEST)
		    {
			//Bail if we've found the first NotAllPASS point
			if (firstNotAllPASS != -1)
			    break;
		    }
		} while (rxDelay < _rxDlySweepStop);
	    }  //if _charEyeWidth

// =========================================================================================

	    else  //normal search
	    {
		cout << "    Testing port " << txPortNum << " driving ";
		if (txPortNum > 3)
		{
		    cout << "ports";
		    if (txPortNum == 4)
			cout << " 5 & 6";
		    else if (txPortNum == 5)
			cout << " 4 & 6";
		    else if (txPortNum == 6)
			cout << " 4 & 5";
		}
		else
		    cout << "port " << rxPortNum;
		if (_doMeasRepeats && (maxLoop > 0))
		    cout << ", loop " << (loopCnt + 1) << " of " << maxLoop;

		cout << endl;

		int stepCnt = 0;
		int dlyInc = 16;
		PFD.clear();

		do
		{
		    signed int failCnt = 0;
//		    bool allPinsDone = true;
		    // Start pattern execution, without the usual checking and verbose data
		    // dumps provided by "Start."
		    Core::HWContext::ResourcePusher pushAll(hwc, allPinsRsrc);  //Make sure we're talking to all pins
		    loader->start(seqName.c_str(), hwc, 0.0, true);
		    Cosmos::MicroSecDelay::wait(10000);

		    reg.setResource(rsrc);

		    //          pins    clk dly, total    per-pin fails <int, <int, int>>
		    getFailCnts(rxPins, rxDelay, failCnt, PFD);
		    //		cout << "rxDelay = " << rxDelay << ", failCnt = " << failCnt << endl;

		    //count the number of AllPASS vectors.  If we see a non-allPASS condition, reset the count
		    if (failCnt == 0)
		    {
			//increment global 0s count
			num0s++;

			//increment per-pin 0s counts
			for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			{
			    int tmpChan = (*rsrcItr).getInstrRelativeId();
			    num0sPP[tmpChan]++;

			    if ((perPinInfo[freqNum][tmpChan].firstAllPASS == -1) && (num0sPP[tmpChan] == 3))
			    {
				perPinInfo[freqNum][tmpChan].firstAllPASS = rxDelay - (dlyInc * 3);
				if (debugPrint() & OTA_DEBUG_SEARCH)
				    cout << "Found per-pin 1st all PASS for pin " << tmpChan << " at " << perPinInfo[freqNum][tmpChan].firstAllPASS << endl;
			    }
			}

			//if global num0s = 3 we've found our firstAllPASS point
			if ((firstAllPASS == -1) && (num0s == 3))
			{
			    firstAllPASS = rxDelay - (dlyInc * 3);
			    if (debugPrint() & OTA_DEBUG_SEARCH)
			    {
				if (debugPrint() & OTA_DEBUG_SEARCH)
 				    cout << ">>>>>Found 1st all PASS at " << firstAllPASS << endl;
				GenericDlog::DLog(22222, 0, 0,
						  1, 1, 1, 1,   // actual, expect, lower, upper
						  DCV::DLOG_SCALE_NONE, 
						  DCV::DLOG_UNIT_INT, "BP @ first ALL PASS");
			    }
			}
		    }
		    else
			num0s = 0;

		    if (firstAllPASS == -1)
		    {
			bool pinAllPASS_found = false;
			//check per-pin fail cnt
			for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			{
			    //increment num0s count on any pin that has 0 fails
			    int tmpChan = (*rsrcItr).getInstrRelativeId();
			    if (PFD[rxDelay][tmpChan] !=0)
			    {
				if (debugPrint() & OTA_DEBUG_SEARCH2)
				    printf("PPFC for channel %d = %d\n", tmpChan, PFD[rxDelay][tmpChan]);
				num0sPP[tmpChan] = 0;
			    }
			    else
			    {
				num0sPP[tmpChan]++;
				if (num0sPP[tmpChan] == 3)
				{
				    pinAllPASS_found =  true;
				    //if this pin hasn't yet seen a pass then record RX DELAY
				    if ((perPinInfo[freqNum][tmpChan].firstAllPASS == -1) && (num0sPP[tmpChan] == 3))
				    {
					perPinInfo[freqNum][tmpChan].firstAllPASS = rxDelay - (dlyInc * 3);
					//if this is the first pin to pass then record  RX DELAY
					if (pinFirstAllPASS_delay == -1)
					{
					    pinFirstAllPASS_delay = perPinInfo[freqNum][tmpChan].firstAllPASS;
					    if (debugPrint() & OTA_DEBUG_SEARCH)
						cout << ">>>>>>> First pin to transition to all PASS is " << tmpChan << " at a value of " << pinFirstAllPASS_delay << endl;
					}
					else if (debugPrint() & OTA_DEBUG_SEARCH)
					{
					    cout << "Found per-pin 1st all PASS for pin " << tmpChan << " at " << perPinInfo[freqNum][tmpChan].firstAllPASS << endl;
					}
				    }
				}
			    }
			}
			if (((debugPrint() & OTA_DEBUG_INFO)) && firstExec)
			{
			    DisplayCounters(iPins);
			    firstExec = false;
			}

			if (debugPrint() & OTA_DEBUG_DISP_PPFCS)
			{
			    int chNum;
			    if (!headerPrint)
			    {
				printf("                                            ");
				for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
				{
				    chNum = (*rsrcItr).getInstrRelativeId();
				    int modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
				    if ((modChan != 9) && (modChan != 11))
					printf("  %4d  ", chNum);
				}
				printf("\n");
				headerPrint = true;
			    }

			    // Display Cycle counter, fail counter, and capture memory.
			    printf("RX_T0_OFFSET_PE = 0x%04X ", rxDelay);
			    printf("fail count = %6d ",  failCnt);
			    if (failCnt > 0)
			    {
				for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
				{
				    chNum = (*rsrcItr).getInstrRelativeId();
				    int modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
				    if ((modChan != 9) && (modChan != 11))
					printf("  %4d  ", PFD[rxDelay][chNum]);  //reg.read(PFC_FAIL_CNT));
				}
			    }
			    cout << endl;
			}

			//If one pin sees all PASS and were NOT doing leadingFine search then
			//up the search level
			if (pinAllPASS_found && ((eyeTestMode == leadingCoarse) || (eyeTestMode == leadingMed)))
			{
			    if (eyeTestMode == leadingCoarse)
			    {
				//if we've found firstAllPASS then reset this, back up, and search using med inc
				if (debugPrint() & OTA_DEBUG_SEARCH)
				{
				    cout << "firstAllPASS COARSE found - setting up for LEADING MEDIUM search" << endl;
				    cout << "   LEADING COARSE search transitioned at " << rxDelay << endl;
				}
				//back up before first pin allPASS
				rxDelay -= (dlyInc * 4);

				if (rxDelay <  0)
				    rxDelay = 0;

				if (debugPrint() & OTA_DEBUG_SEARCH)
				    cout << "   LEADING MEDIUM search begins at " << rxDelay << endl;

				eyeTestMode = leadingMed;
				dlyInc = 4;
			    }
			    else if (eyeTestMode == leadingMed)
			    {
				//if we've found firstAllPASS then reset this, back up, and search using fine inc
				if (debugPrint() & OTA_DEBUG_SEARCH)
				{
				    cout << "firstAllPASS MEDIUM found - setting up for LEADING FINE search" << endl;
				    cout << "   LEADING MEDIUM search transitioned at " << rxDelay << endl;
				}
				//back up before first pin allPASS
				rxDelay -= (dlyInc * 4);

				if (rxDelay <  0)
				    rxDelay = 0;

				if (debugPrint() & OTA_DEBUG_SEARCH)
				    cout << "   LEADING FINE search begins at " << rxDelay << endl;

				eyeTestMode = leadingFine;
				dlyInc = 1;
			    }

			    //reset per-pin info for next stage of search
			    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			    {
				int locChan = (*rsrcItr).getInstrRelativeId();
				num0sPP[locChan] = 0;
				if (perPinInfo[freqNum][locChan].firstAllPASS = -1);
			    }
			}  //if pinAllPASS_found && (eyeTestMode != leadingFine)
			else
			    rxDelay += dlyInc;

			if (pinFirstAllPASS_delay != -1)
			{
			    if (freqNum == freq533)
			    {
				if ((rxDelay > (pinFirstAllPASS_delay + 512)) && (firstAllPASS == -1))
				    return;  //try to speed things up
			    }
			    else if (freqNum == freq1066)
			    {
				if ((rxDelay > 1280) && (firstAllPASS == -1))
				    return;  //try to speed things up
			    }
			}
		    }  //if firstAllPASS == -1

		    reg.setResource(rxRsrc);
		    reg.write(RX_T0_OFFSET_PE, rxDelay);  // 1/2 UI @533MHz
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(10000); }

		    stepCnt++;
		}  while ((firstAllPASS == -1) && (rxDelay < _rxDlySweepStop));

		if (firstAllPASS != -1)
		{
		    dlyInc = 128;
		    rxDelay = firstAllPASS + 256;  //arbitrary offset
		    if (debugPrint() & OTA_DEBUG_SEARCH)
		    {
			cout << "Starting trailing edge search with RX_T0_OFFSET_PE = " << rxDelay << endl;
			cout << "Search will terminate @ " << _rxDlySweepStop << endl;
		    }

		    reg.setResource(rxRsrc);
		    reg.write(RX_T0_OFFSET_PE, rxDelay);
		    if (!simMode)
		    { Cosmos::MicroSecDelay::wait(10000); }

		    int eyeTestMode = trailingCoarse;
		    headerPrint = false;
		    do
		    {
			signed int failCnt = 0;
			bool allPinsDone = true;
			// Start pattern execution, without the usual checking and verbose data
			// dumps provided by "Start."
			Core::HWContext::ResourcePusher pushAll(hwc, allPinsRsrc);  //Make sure we're talking to all pins
			loader->start(seqName.c_str(), hwc, 0.0, true);
			Cosmos::MicroSecDelay::wait(10000);

			reg.setResource(rsrc);

			//          pins    clk dly, total    per-pin fails <int, <int, int>>
			getFailCnts(rxPins, rxDelay, failCnt, PFD);
			//		cout << "rxDelay = " << rxDelay << ", failCnt = " << failCnt << endl;

			if (debugPrint() & OTA_DEBUG_DISP_PPFCS)
			{
			    int chNum;
			    if (!headerPrint)
			    {
				printf("                                            ");
				for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
				{
				    chNum = (*rsrcItr).getInstrRelativeId();
				    int modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
				    if ((modChan != 9) && (modChan != 11))
					printf("  %4d  ", chNum);
				}
				printf("\n");
				headerPrint = true;
			    }

			    // Display Cycle counter, fail counter, and capture memory.
			    printf("RX_T0_OFFSET_PE = 0x%04X ", rxDelay);
			    printf("fail count = %6d ",  failCnt);
//			    if (failCnt > 0)
			    {
				for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
				{
				    chNum = (*rsrcItr).getInstrRelativeId();
				    int modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
				    if ((modChan != 9) && (modChan != 11))
					printf("  %4d  ", PFD[rxDelay][chNum]);  //reg.read(PFC_FAIL_CNT));
				}
			    }
			    cout << endl;
			}

			if (failCnt != 0)
			{
			    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
			    {
				int tmpChan = (*rsrcItr).getInstrRelativeId();
				if (PFD[rxDelay][tmpChan] !=0)
				{
				    if (debugPrint() & OTA_DEBUG_SEARCH2)
					printf("PPFC for channel %d = %d\n", tmpChan, PFD[rxDelay][tmpChan]);

				    if (perPinInfo[freqNum][tmpChan].firstNotAllPASS == -1)
				    {
					perPinInfo[freqNum][tmpChan].firstNotAllPASS = rxDelay;

					if (pinFirstNotAllPASS_delay == -1)
					{
					    pinFirstNotAllPASS_delay = perPinInfo[freqNum][tmpChan].firstNotAllPASS;
					    if (firstNotAllPASS == -1)
						firstNotAllPASS = pinFirstNotAllPASS_delay;
					    if (debugPrint() & OTA_DEBUG_SEARCH)
						cout << ">>>>>>> First pin to transition to NOT all PASS is " << tmpChan << " at a value of " << pinFirstNotAllPASS_delay << endl;
					}
					else if (debugPrint() & OTA_DEBUG_SEARCH)
					{
					    cout << "Found per-pin 1st NOT all PASS for pin " << tmpChan << " at " << perPinInfo[freqNum][tmpChan].firstNotAllPASS << endl;
					}
				    }
				}
				else
				{
				    allPinsDone = false;
				    if (debugPrint() & OTA_DEBUG_SEARCH2)
					cout << "channel " << tmpChan << "not done" << endl;
				}
			    }

			    if ((eyeTestMode == trailingCoarse) || (eyeTestMode == trailingMed))
			    {
				if (eyeTestMode == trailingCoarse)
				{
				    //if we've found firstNotAllPASS then back up, and search using med inc
				    if (debugPrint() & OTA_DEBUG_SEARCH)
				    {
					cout << "firstNotAllPASS COARSE found - setting up for TRAILING MEDIUM search" << endl;
					cout << "   TRAILING COARSE search transitioned at " << rxDelay << endl;
				    }
				    //back up before first pin notAllPASS
				    rxDelay -= dlyInc;  //(dlyInc * 4);

				    if (rxDelay <  0)
					rxDelay = 0;

				    if (debugPrint() & OTA_DEBUG_SEARCH)
					cout << "   TRAILING MEDIUM search begins at " << rxDelay << endl;

				    eyeTestMode = trailingMed;
				    dlyInc = 4;
				}
				else if (eyeTestMode == trailingMed)
				{
				    //if we've found firstNotAllPASS then back up, and search using med inc
				    if (debugPrint() & OTA_DEBUG_SEARCH)
				    {
					cout << "firstNotAllPASS MEDIUM found - setting up for TRAILING FINE search" << endl;
					cout << "   TRAILING MEDIUM search transitioned at " << rxDelay << endl;
				    }
				    //back up before first pin notAllPASS
				    rxDelay -= (dlyInc * 4);

				    if (rxDelay <  0)
					rxDelay = 0;

				    if (debugPrint() & OTA_DEBUG_SEARCH)
					cout << "   TRAILING FINE search begins at " << rxDelay << endl;

				    eyeTestMode = trailingFine;
				    dlyInc = 1;
				}

				//reset per-pin info for next stage of search
				for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
				{
				    int locChan = (*rsrcItr).getInstrRelativeId();
				    if (perPinInfo[freqNum][locChan].firstNotAllPASS = -1);
				}
				pinFirstNotAllPASS_delay = -1;
				firstNotAllPASS = -1;
			    }
//			    else
//				rxDelay += dlyInc;
			}
			else
			    allPinsDone = false;

			if ((firstNotAllPASS != -1) && allPinsDone)
			{
			    break;
			}

			rxDelay += dlyInc;
			reg.setResource(rxRsrc);
			reg.write(RX_T0_OFFSET_PE, rxDelay);  // 1/2 UI @533MHz
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(10000); }

 			if (freqNum == freq533)
			{
			    if ((rxDelay > (pinFirstAllPASS_delay + 512)) && (firstAllPASS == -1))
				break;  //try to speed things up
			}
			else if (freqNum == freq1066)
			{
			    if ((rxDelay > 1280) && (firstAllPASS == -1))
				break;  //try to speed things up
			}
		    }  while (rxDelay < _rxDlySweepStop);
		}  //if firstAllPASS != -1
//		return;
	    }  //normal search

	    if (maxLoop > 1)
	    {
		for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
		{
		    tmpSlot = (*rsrcItr).getSlotId();
		    tmpChan = (*rsrcItr).getInstrRelativeId();
		    //
		    //double srchVal1 = firstAllPASS * _engineLSB_nS;  //per-port
		    double srchVal1 = perPinInfo[freqNum][tmpChan].firstAllPASS * _engineLSB_nS;
		    cout << "Channel " << tmpChan << endl;
		    cout << "  loop " << (loopCnt + 1) << "  First all PASS seen = " << perPinInfo[freqNum][tmpChan].firstAllPASS << " or " << srchVal1 << "nS" << endl;
		    totFirstAllPASS[tmpChan] += srchVal1;
		    if (srchVal1 > maxFirstAllPASS[tmpChan])
			maxFirstAllPASS[tmpChan] = srchVal1;
		    if (srchVal1 < minFirstAllPASS[tmpChan])
			minFirstAllPASS[tmpChan] = srchVal1;

		    double srchVal2 = perPinInfo[freqNum][tmpChan].firstNotAllPASS * _engineLSB_nS;
		    cout << "  loop " << (loopCnt + 1) << "  First NOT all PASS seen = " << firstNotAllPASS << " or " << srchVal2 << "nS" << endl;
		    totFirstNotAllPASS[tmpChan] += srchVal2;
		    if (srchVal2 > maxFirstNotAllPASS[tmpChan])
			maxFirstNotAllPASS[tmpChan] = srchVal2;
		    if (srchVal2 < minFirstNotAllPASS[tmpChan])
			minFirstNotAllPASS[tmpChan] = srchVal2;

		    double eyeWidth = srchVal2 - srchVal1;
		    cout << "  loop " << (loopCnt + 1) << "  Eye width = " << firstNotAllPASS << " or " << eyeWidth << "nS" << endl;
		    totEyeWidth[tmpChan] += eyeWidth;
		    if (eyeWidth > maxEyeWidth[tmpChan])
			maxEyeWidth[tmpChan] = eyeWidth;
		    if (eyeWidth < minEyeWidth[tmpChan])
			minEyeWidth[tmpChan]  = eyeWidth;
		}
	    }

	}  //end of loop

	if (maxLoop > 1)
	{
	    int tmpChan;
	    double aveMeas;

	    cout << "  Stats for" << maxLoop << " loops:  "<< endl;
 	    cout << "  Leading  Eye Edge" << endl;
	    cout << "         Ave            Min            Max            Spread           StdDev" << endl;

 	    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
	    {
		tmpChan = (*rsrcItr).getInstrRelativeId();
		aveMeas = totFirstAllPASS[tmpChan] / maxLoop;
		cout << "  " << tmpChan << "    ";
		cout << aveMeas  << "nS";
		cout << "      " << minFirstAllPASS[tmpChan] << "nS";
		cout << "      " << maxFirstAllPASS[tmpChan] << "nS";
		cout << "      " << (maxFirstAllPASS[tmpChan] - minFirstAllPASS[tmpChan]) * 1000 << "pS" << endl;
	    }

 	    cout << endl << "  Trailing  Eye Edge" << endl;
	    cout << "         Ave            Min            Max            Spread           StdDev" << endl;
 	    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
	    {
		tmpChan = (*rsrcItr).getInstrRelativeId();
		aveMeas = totFirstNotAllPASS[tmpChan] / maxLoop;
		cout << "  " << tmpChan << "    ";
		cout << aveMeas  << "nS";
		cout << "      " << minFirstNotAllPASS[tmpChan] << "nS";
		cout << "      " << maxFirstNotAllPASS[tmpChan] << "nS";
		cout << "      " << (maxFirstNotAllPASS[tmpChan] - minFirstNotAllPASS[tmpChan]) * 1000 << "pS" << endl;
	    }

	    double curPer = freqInfo[freqNum].perVal * 1e9;
 	    cout << endl << "  Raw Eye Width" << endl;
	    cout << "         Ave            Min            Max            Spread           StdDev" << endl;
 	    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
	    {
		tmpChan = (*rsrcItr).getInstrRelativeId();
		aveMeas =  totEyeWidth[tmpChan] / maxLoop;
		cout << "  " << tmpChan << "    ";
		cout << aveMeas  << "nS";
		cout << "      " << minEyeWidth[tmpChan] << "nS";
		cout << "      " << maxEyeWidth[tmpChan] << "nS";
		cout << "      " << (maxEyeWidth[tmpChan] - minEyeWidth[tmpChan]) * 1000 << "pS" << endl;
	    }

 	    cout << endl << "  Eye Width Percent of " << curPer << "nS Period" << endl;
	    cout << "         Ave            Min            Max            Spread           StdDev" << endl;
 	    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
	    {
		tmpChan = (*rsrcItr).getInstrRelativeId();
		aveMeas =  totEyeWidth[tmpChan] / maxLoop;
		cout << "  " << tmpChan << "    ";
		cout << (aveMeas / curPer) * 100  << "%";
		double prcntPerMin = (minEyeWidth[tmpChan] / curPer) * 100;
		cout <<  "      " << prcntPerMin << "%";
		double prcntPerMax = (maxEyeWidth[tmpChan] / curPer) * 100;
		cout <<  "      " << prcntPerMax << "%";
		cout <<  "      " << (prcntPerMax - prcntPerMin) << "%" << endl;
	    }
	}

	reg.setResource(slotRsrc);
	if ((_dumpCapMem) && (_capMemDepth > 0))
	{ 
//	    dumpCaptureMemory(hwc, _capMemAddr, _capMemDepth);
	}

	// Datalog a message indicating pattern exec done.  This makes the diag
	// summary behave correctly (i.e. it will show a pass), and it allows the
	// use of DCV breakpoints.
	if (debugPrint() & OTA_DEBUG_SEARCH)
	{
	    snprintf(dlogMsg, sizeof(dlogMsg), "User pattern %s", patFile.c_str());
	    int previousSlot = -1;
	    int slot;
	    for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter) {
		slot = (*pIter).GetBoardSlot();
		if (slot == previousSlot) {
		    continue;
		}
		previousSlot = slot;
		GenericDlog::DLog(54321, slot, 0,
				  0, 0, 0, 0,   // actual, expect, lower, upper
				  DCV::DLOG_SCALE_NONE, 
				  DCV::DLOG_UNIT_INT, dlogMsg);
	    }
	}

	rxDelay = 0;
	//Update RX offset
	reg.setResource(rxRsrc);
	reg.write(RX_T0_OFFSET_PE, rxDelay);

	if ((testType == DELAY_TEST) && (!_useFixtureCal))
	{
	    reg.write(RX_PORT2PORT_DESKEW, (cacheRxPort2Port & RX_PORT2PORT_DESKEW_VAL) << RX_PORT2PORT_DESKEW_VAL_OFFSET);
	}
    }
    catch (...) {
	loader->abort(hwc);
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	throw;
    }

    if (debugPrint() & OTA_DEBUG_SEARCH)
    {
	cout << "RX delay where:" << endl;
//	cout << "  First not all FAILS seen        = " << firstNotAllFAIL << endl;
//	cout << "  50% FAIL->PASS transition point = " << f2p_halfFailPoint << " or " << f2p_halfFailPoint * _engineLSB_pS << "pS" << endl;
	cout << "  First all PASS seen             = " << firstAllPASS << " or " << firstAllPASS * _engineLSB_pS << "pS" << endl;
	cout << "  First not all PASS seen         = " << firstNotAllPASS << " or " << firstNotAllPASS * _engineLSB_pS << "pS" << endl;
//	cout << "  50% PASS->FAIL transition point = " << p2f_halfFailPoint << endl;
	if (testType == DELAY_TEST)
	{
	    cout << "  Delta from programmed TX delay  = " << (_curTxT0Delay * _engineLSB_pS) - (firstAllPASS * _engineLSB_pS) << "pS" << endl;
	}
    }

//    searchResults[freqNum][portNum].firstAllPASS = firstAllPass  * (_engineLSB_nS * 1e-9);

//    bool togglePat = false;
//    std::size_t tPat = patFile.find("toggle");
//    if (tPat != -1)  //std::string::npos)
//	togglePat = true;

    if (debugPrint() & OTA_DEBUG_SEARCH)
    {
	GenericDlog::DLog(2222, 0, 0,
			  (firstAllPASS * _engineLSB_nS) * 1e-9,
			  0, 0, 10e-9,
			  DCV::DLOG_SCALE_NANO, 
			  DCV::DLOG_UNIT_SEC,
			  "Time value for firstAllPASS");
    }

    loader->abort(hwc);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    loader->unload(hwc);

    if (!_useFixtureCal)
    {
	//Restore TX_PORT2PORT_DESKEW
	reg.setResource(txRsrc);
	reg.write(TX_PORT2PORT_DESKEW, (_cacheTxPort2Port & TX_PORT2PORT_DESKEW_VAL) << TX_PORT2PORT_DESKEW_VAL_OFFSET);
    }

    reg.write(TX_T0_OFFSET_PE, 0);

    reg.setResource(rxRsrc);
    reg.write(RX_T0_OFFSET_PE, 0);
}  //searchPattern


void MPT_OTA_Vrf::dumpCharInfo(const utl_IPinML& iPins, searchInfoFreq &perPortInfo, searchInfoFreq &perPinInfo, testParams &dumpParams, bool writeToFile)
{

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    if (dumpParams.dumpRaw)
    {
	allPinFailDat::iterator fpdItr(PFD.begin());
	for (; fpdItr!= PFD.end(); fpdItr++)
	{
	    cout << "RXDLY = " << (*fpdItr).first;
	    std::map <int, int>::iterator datItr((*fpdItr).second.begin());
	    for (; datItr != (*fpdItr).second.end(); datItr++)
		cout << "   " << setw(4) << (*datItr).second;;
	    cout << endl;
	}
    }
    else
    {
	signed int delta;
	int locChan;
//	int portNum;
	int modChan;

#if 0
 	for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	{
	    Core::RsrcItemIter rsrcItr(*pItr);
	    locChan = (*rsrcItr).getInstrRelativeId();
	    portNum = locChan / MAX_CHANNELS_PER_PORT_MP1;
	    if (perPortInfo[_testFreq][portNum].firstAllPASS != -1)
	    {
		if (!headPrint)
		{
		    cout << "Channel  ";
		    headPrint = true;
		}
		cout << "          " << setw(2) << locChan;
	    }
	}

	if (headPrint)
	{
	    cout << endl;

	    cout << "1st AP   ";
	    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	    {
		Core::RsrcItemIter rsrcItr(*pItr);
		locChan = (*rsrcItr).getInstrRelativeId();
		portNum = locChan / MAX_CHANNELS_PER_PORT_MP1;
		if (perPortInfo[_testFreq][portNum].firstAllPASS != -1)
		{
		    printf(" %7.3f pS  ", perPortInfo[_testFreq][portNum].firstAllPASS * 1.220703124);  //( " <<  perPortInfo[_testFreq][portNum].firstAllPASS << " )";
		}
	    }
	    printf("\n");

	    cout << "1st NAP  ";
	    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	    {
		Core::RsrcItemIter rsrcItr(*pItr);
		locChan = (*rsrcItr).getInstrRelativeId();
		portNum = locChan / MAX_CHANNELS_PER_PORT_MP1;
		if (perPortInfo[_testFreq][portNum].firstAllPASS != -1)
		{
		    printf(" %7.3f pS  ", perPortInfo[_testFreq][portNum].firstNotAllPASS * 1.220703124);
		}
	    }
	    printf("\n");

	    cout << "Delta    ";
	    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	    {
		Core::RsrcItemIter rsrcItr(*pItr);
		locChan = (*rsrcItr).getInstrRelativeId();
		portNum = locChan / MAX_CHANNELS_PER_PORT_MP1;

		if (perPortInfo[_testFreq][portNum].firstAllPASS != -1)
		{
		    delta = perPortInfo[_testFreq][portNum].firstNotAllPASS - perPortInfo[_testFreq][portNum].firstAllPASS;
		    printf(" %7.3f nS  ",  delta * _engineLSB_nS);
		}
	    }
	    printf("\n");
	}

	if (dumpParams.testType == EYE_WIDTH_TEST)
	{
	    cout << "Per-channel eye-width data" << endl;
	}
	else if (dumpParams.testType == SKEW_MEAS_DRIVE_TEST)
	{
	    cout << "Per-channel data" << endl;
	}

	else if (dumpParams.testType == SKEW_MEAS_IO_TEST)
	{
	    cout << "Per-channel I/O" << endl;
	}
#endif
	std::ostream *strSel = (writeToFile) ? &_datFile : &std::cout;

	if (!_headerPrint)
	{
	    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	    {
		for (Core::RsrcItemIter rsrcItr(*pItr); !rsrcItr.atEnd(); ++rsrcItr)
		{
		    locChan = (*rsrcItr).getInstrRelativeId();
		    modChan = locChan % MAX_CHANNELS_PER_PORT_MP1;
		    if ((perPinInfo[dumpParams.testFreq][locChan].firstAllPASS != -1) && ((modChan != 9) && (modChan != 11)))
		    {
			if (!_headerPrint)
			{
			    if (_numCharDat == 0)
				*strSel << "Eye Open " << endl;
			    *strSel << "Channel                ";
			    _headerPrint = true;
			}
			*strSel << "      " << setw(2) << locChan;
		    }
		}
	    }
	    cout << endl;
	}
	if (_headerPrint)
	{
	    //we found at least one pin
	    if (_numCharDat == 0)
		*strSel << endl;

#if 0
	    printf("1st AP   ");
	    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	    {
		for (Core::RsrcItemIter rsrcItr(*pItr); !rsrcItr.atEnd(); ++rsrcItr)
		{
		    locChan = (*rsrcItr).getInstrRelativeId();
		    modChan = locChan % MAX_CHANNELS_PER_PORT_MP1;
		    if ((perPinInfo[_testFreq][locChan].firstAllPASS != -1) && ((modChan != 9) && (modChan != 11)))
		    {
			printf("    %7.3f pS", perPinInfo[_testFreq][locChan].firstAllPASS * _engineLSB_pS); //( " << perPinInfo[_testFreq][locChan].firstAllPASS << " )";
		    }
		}
	    }
	    printf("\n");

	    printf("1st NAP  ");
	    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	    {
		for (Core::RsrcItemIter rsrcItr(*pItr); !rsrcItr.atEnd(); ++rsrcItr)
		{
		    locChan = (*rsrcItr).getInstrRelativeId();
		    modChan = locChan % MAX_CHANNELS_PER_PORT_MP1;
		    if ((perPinInfo[_testFreq][locChan].firstAllPASS != -1) && ((modChan != 9) && (modChan != 11)))
		    {
			printf("    %7.3f pS", perPinInfo[_testFreq][locChan].firstNotAllPASS * _engineLSB_pS);
		    }
		}
	    }
	    printf("\n");

	    printf("Delta    ");
	    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	    {
		for (Core::RsrcItemIter rsrcItr(*pItr); !rsrcItr.atEnd(); ++rsrcItr)
		{
		    locChan = (*rsrcItr).getInstrRelativeId();
		    modChan = locChan % MAX_CHANNELS_PER_PORT_MP1;

		    if ((perPinInfo[_testFreq][locChan].firstAllPASS != -1) && ((modChan != 9) && (modChan != 11)))
		    {
			delta = perPinInfo[_testFreq][locChan].firstNotAllPASS - perPinInfo[_testFreq][locChan].firstAllPASS;
			printf("    %7.3f nS",  delta * _engineLSB_nS);
		    }
		}
	    }
	    printf("\n");
#endif

	    *strSel << "  " <<  freqInfo[dumpParams.testFreq].freqName << "  " << swngInfo[dumpParams.testSwing];

	    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
	    {
		for (Core::RsrcItemIter rsrcItr(*pItr); !rsrcItr.atEnd(); ++rsrcItr)
		{
		    locChan = (*rsrcItr).getInstrRelativeId();
		    modChan = locChan % MAX_CHANNELS_PER_PORT_MP1;

		    if ((perPinInfo[dumpParams.testFreq][locChan].firstAllPASS != -1) && ((modChan != 9) && (modChan != 11)))
		    {
			delta = perPinInfo[dumpParams.testFreq][locChan].firstNotAllPASS - perPinInfo[dumpParams.testFreq][locChan].firstAllPASS;
			*strSel << "   " << std::setprecision(4) <<  (((delta  * _engineLSB_nS) / (freqInfo[dumpParams.testFreq].perVal * 1e9)) * 100);
		    }
		}
	    }  //portIter

	    *strSel << endl;
	}  //if _headerPrint
    }
}  //MPT_OTA_Vrf::dumpCharInfo


void MPT_OTA_Vrf::calcStatsSingle(const utl_IPinML& iPins, searchInfoFreq &perPortInfo, searchInfoFreq &perPinInfo, testParams &dumpParams)
{
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    if ((dumpParams.testFreq < 0) || (dumpParams.testFreq > freq1066))
    {
	printf("MPT_OTA_Vrf::calcStatsSingle -- ERROR! -- specified frequency selection of %d is out of range!\n", dumpParams.testFreq);
	return;
    }

//    double perVal = freqInfo[dumpParams.testFreq].perVal * 1e9; 
    double LSL_pct = getEyeClosureLimit(dumpParams.testSwing ,dumpParams.testFreq);  //((perVal - 0.376) / perVal) * 100;  //__FIX_ME 0.376 is 100mV spec
    char dlogMsg[512];

    if (!_headerPrint)
    {
//	printf("Stats for  %s  %s  \n", freqInfo[dumpParams.testFreq].freqName.c_str(), swngInfo[dumpParams.testSwing].c_str());
	snprintf(dlogMsg, sizeof(dlogMsg), "\nLower Limit =  %5.2f", LSL_pct);
	GenericDlog::DLogTestMessage(1, dlogMsg);
	GenericDlog::DLogTestMessage(1, "                              Mean eye open    Min eye open    Max eye open      Std Dev     Cp     Cpk\n");
	_headerPrint = true;
    }

    double pinMinEye;
    double pinMaxEye;
    double pinMeanVal;
    double pinStdDev;
    double eyeWidth = 0;
    double percentEye = 0;

    std::vector<double> allPinVals;
    std::map<int, std::vector<double> > allPortVals;
    std::map<int, double> portMins;
    std::map<int, double> portMaxs;
    std::map<int, double> portMeans;
    std::map<int, double> portStdDevs;

    int locChan, modChan, portNum;

    pinMinEye = 1000;
    pinMaxEye = -1000;
    for (int tmpCnt(0); tmpCnt < MAX_PORT_PER_BOARD_MP1; tmpCnt++)
    {
	portMins[tmpCnt] = 1000;
	portMaxs[tmpCnt] = -1000;
	portMeans[tmpCnt] = -1;
    }

    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
    {
	for (Core::RsrcItemIter rsrcItr(*pItr); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    locChan = (*rsrcItr).getInstrRelativeId();
	    portNum = locChan / MAX_CHANNELS_PER_PORT_MP1;
	    modChan = locChan % MAX_CHANNELS_PER_PORT_MP1;

	    if ((perPinInfo[dumpParams.testFreq][locChan].firstAllPASS != -1) && ((modChan != 9) && (modChan != 11)))
	    {
		eyeWidth = (perPinInfo[dumpParams.testFreq][locChan].firstNotAllPASS - perPinInfo[dumpParams.testFreq][locChan].firstAllPASS);
		percentEye = ((eyeWidth  * _engineLSB_nS) / (freqInfo[dumpParams.testFreq].perVal * 1e9)) * 100;
		allPortVals[portNum].push_back(percentEye);
		allPinVals.push_back(percentEye);

		if (percentEye <pinMinEye)
		    pinMinEye = percentEye;
		if (percentEye > pinMaxEye)
		    pinMaxEye = percentEye;

		if (percentEye < portMins[portNum])
		    portMins[portNum] = percentEye;
		if (percentEye > portMaxs[portNum])
		    portMaxs[portNum] = percentEye;
	    }
	}
    }

    double CpVal, CpkVal;
    if (dumpParams.statsType == statsPerPin)
    {
	if (debugPrint() & OTA_DEBUG_INFO)
	{
//	    printf("Pin data size = %d\n", allPinVals.size());
//	    std::vector<double>::iterator tmpItr(allPinVals.begin());
//	    for (; tmpItr != allPinVals.end(); tmpItr++)
//	    {
//		printf("found a pin value of %f\n",  *tmpItr);
//	    }
	}

	pinMeanVal = gsl_stats_mean(&allPinVals[0], 1, allPinVals.size());
	pinStdDev  = gsl_stats_sd_m(&allPinVals[0], 1, allPinVals.size(), pinMeanVal);

	CpVal = LSL_pct / (6 * pinStdDev);
//	CpkVal = (fabs(CpVal - pinMeanVal)) / (3 * pinStdDev);
	CpkVal = (pinMeanVal - LSL_pct) / (3 * pinStdDev);

	snprintf(dlogMsg, sizeof(dlogMsg), "       %s  %s    %5.2f           %5.2f           %5.2f           %4.3f     %4.3f     %4.3f  ",
		 freqInfo[dumpParams.testFreq].freqName.c_str(), swngInfo[dumpParams.testSwing].c_str(),
		 pinMeanVal, pinMinEye, pinMaxEye, pinStdDev, CpVal, CpkVal);
	GenericDlog::DLogTestMessage(1, dlogMsg);
    }

    else
    {
	std::map<int, std::vector<double> >::iterator  portValItr(allPortVals.begin());
	for (; portValItr != allPortVals.end(); portValItr++)
	{
	    int tmpPort = (*portValItr).first;
	    //testID for logging each port seperately - debug feature to examine per-port
	    //stats in examinator.
	    signed int testIdBase = OTA_EYE_CHAR_TID_BASE + (dumpParams.testFreq * OTA_TEST_FREQ_MULT) + (dumpParams.testSwing * OTA_TEST_SWING_MULT) + (tmpPort * OTA_TEST_PORT_MULT);

	    if (debugPrint() & OTA_DEBUG_LOG_PORTVALS)
	    {
		printf("Port data size = %zd\n", (*portValItr).second.size());
		std::vector<double>::iterator tmpItr((*portValItr).second.begin());
		for (; tmpItr != (*portValItr).second.end(); tmpItr++)
		{
//		    printf("found port %d pin value of %f\n", tmpPort, *tmpItr);
		    snprintf(dlogMsg, sizeof(dlogMsg), "debug data for port %d, %s, %s", tmpPort, freqInfo[dumpParams.testFreq].freqName.c_str(), swngInfo[dumpParams.testSwing].c_str());
		    GenericDlog::DLog(testIdBase, 0, 0,
				  *tmpItr,
				  100, LSL_pct, 100,
				  DCV::DLOG_SCALE_NONE, 
				  DCV::DLOG_UNIT_NONE,
				  dlogMsg);
		}
	    }

	    portMeans[tmpPort] = gsl_stats_mean(&(*portValItr).second[0], 1, (*portValItr).second.size());
	    portStdDevs[tmpPort]  = gsl_stats_sd_m(&(*portValItr).second[0], 1, (*portValItr).second.size(), portMeans[tmpPort]);

	    CpVal = LSL_pct / (6 * portStdDevs[tmpPort]);
	    CpkVal = (portMeans[tmpPort] - LSL_pct) / (3 * portStdDevs[tmpPort]);

	    snprintf(dlogMsg, sizeof(dlogMsg), "Port %d  %s  %s    %5.2f           %5.2f           %5.2f           %4.3f     %4.3f     %4.3f  ",
		     tmpPort,
		     freqInfo[dumpParams.testFreq].freqName.c_str(), swngInfo[dumpParams.testSwing].c_str(),
		     portMeans[tmpPort], portMins[tmpPort], portMaxs[tmpPort], portStdDevs[tmpPort],
		     CpVal, CpkVal);

	    GenericDlog::DLogTestMessage(1, dlogMsg);
	}
    }
}  //MPT_OTA_Vrf::calcStatsSingle


void MPT_OTA_Vrf::calcStats(const utl_IPinML& iPins, searchInfoFreq &perPortInfo, searchInfoFreq &perPinInfo, testParams &dumpParams)
{

    _numCharDat = 0;
    portDatItr = perVSwngPortInfo.begin();
    pinDatItr = perVSwngPinInfo.begin();
    for (;
	 pinDatItr != perVSwngPinInfo.end();
	 portDatItr++, pinDatItr++)
    {
	_swngSelect = (*portDatItr).first;
	dumpParams.testSwing = (*pinDatItr).first;

	calcStatsSingle(iPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);
	_numCharDat++;
    }
}


void MPT_OTA_Vrf::measItem(const utl_IPinML& iPins, int measType, int testSwing, int testFreq, bool clockPins, int driveMode, int partialPatNum)
{
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);

    _transError = false;  //reset error flag

    std::string subTitle;
    signed int testIdBase;

    if (measType == SKEW_MEAS_DRIVE_TEST)
    {
	testIdBase = OTA_DLY_MEAS_TID_BASE;
	subTitle = "Measuring pin skew using toggle pattern at ";
    }
    else if (measType == SKEW_MEAS_IO_TEST)
    {
	testIdBase = OTA_DLY_MEAS_TID_BASE;  //__FIX_ME
	subTitle = "Measuring I/O pin skew using toggle pattern at ";
    }
    else if ((measType == EYE_MEAS_TEST) || (measType == EYE_MEAS_TEST_SINGLE) || (measType == EYE_MEAS_TEST_PARTIAL))
    {
	testIdBase = OTA_EYE_MEAS_TID_BASE;  //__FIX_ME
	subTitle = "Measuring pin eye using PRBS pattern at ";
    }

    testIdBase += (testFreq * OTA_TEST_FREQ_MULT) + (testSwing * OTA_TEST_SWING_MULT);
    if (clockPins)
	testIdBase += OTA_CLOCK_PIN_TID_BASE;

    subTitle += freqInfo[testFreq].freqName;
    if (testSwing != -1)
    {
	subTitle += ", ";
	subTitle += swngInfo[testSwing];
	subTitle += " swing";
    }

    GenericDlog::DLogSubtitle(subTitle.c_str());

//    searchInfoFreq perPortInfo;    //per freq / port
//    searchInfoFreq perPinInfo;     //per freq / pin

    int maxPort = -1;
    for(Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr)
    {
	int tmpChan = (*chItr).getInstrRelativeId();
	int portNum = tmpChan / MAX_CHANNELS_PER_PORT_MP1;
	if (portNum > maxPort)
	    maxPort = portNum;
    }

    searchInfoFreq &perPort = (testSwing == -1) ? perVSwngPortInfo[_vSwingCnt] : perVSwngPortInfo[testSwing]; // perPortInfo;
    searchInfoFreq &perPin = (testSwing == -1) ? perVSwngPinInfo[_vSwingCnt] : perVSwngPinInfo[testSwing];  //perPinInfo;
    if (debugPrint() & OTA_DEBUG_INFO)
    {
	cout << "Setting data pointer for vSwing of ";
	if (testSwing == -1)
	    cout << _vSwingCnt << endl;
	else
	    cout << testSwing << endl;
    }

    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr)
    {
	Core::RsrcItemIter rsrcItr(*pItr);
	int tmpChan = (*rsrcItr).getInstrRelativeId();
	int portNum = tmpChan / MAX_CHANNELS_PER_PORT_MP1;
//	perPortInfo[testFreq][portNum].firstAllPASS = -1;
	perPort[testFreq][portNum].firstAllPASS = -1;
	for (Core::RsrcItemIter rsrcItr(*pItr); !rsrcItr.atEnd(); ++rsrcItr)
	{
	    tmpChan = (*rsrcItr).getInstrRelativeId();

//	    perPinInfo[testFreq][tmpChan].firstAllPASS = -1;
//	    perPinInfo[testFreq][tmpChan].firstNotAllPASS = -1;
	    perPin[testFreq][tmpChan].firstAllPASS = -1;
	    perPin[testFreq][tmpChan].firstNotAllPASS = -1;
	}
    }


    for (PortRsrcIter pItr(rsrc); !pItr.atEnd(); ++pItr) 
    {
	int portNum = pItr.getInstrRelativeId();

	if ((_testPortNum != -1) && (portNum != _testPortNum))
	    continue;

	//__FIX_ME  figure out what to do with clock pins on ports 4 - 6
	if ((clockPins) && (portNum > 3))
	{
	    if (debugPrint() & OTA_DEBUG_INFO)
		cout << "Skipping testing of clock pins on port " << portNum << endl;
	    continue;
	}

	int txPort, rxPort;
	getPortNums(portNum, txPort, rxPort);

	PinML txPinsML, rxPinsML, portPinsML;
	buildPortPinGroups(iPins, portPinsML, txPinsML, txPort, rxPinsML, rxPort);

	utl_IPinML portPins = UTL_GetInternalPinML(portPinsML);
	utl_IPinML txPins = UTL_GetInternalPinML(txPinsML);	
	utl_IPinML rxPins = UTL_GetInternalPinML(rxPinsML);

	setupPinLevels(portPins, txPinsML, rxPinsML, testSwing, driveMode);
	setupPinModes(portPins, txPinsML, rxPinsML, driveMode);

	Core::Resource portRsrc(portPins.GetFilteredTesterBusResource());

	Core::Resource txRsrc(txPins.GetFilteredTesterBusResource());
	Core::Resource firstTxPin(txRsrc.getFirstResourceItem());

	reg.setResource(txRsrc);
	reg.write(TX_T0_OFFSET_PE, 0);

	int txChan = firstTxPin.getInstrRelativeId();
	int txPortNum = txChan / MAX_CHANNELS_PER_PORT_MP1;

	Core::Resource rxRsrc(rxPins.GetFilteredTesterBusResource());
	Core::Resource firstRxPin(rxRsrc.getFirstResourceItem());

	reg.setResource(rxRsrc);
	reg.write(RX_T0_OFFSET_PE, 0);

	int  rxChan = firstRxPin.getInstrRelativeId();
	int rxPortNum = rxChan / MAX_CHANNELS_PER_PORT_MP1;

	if (debugPrint() & OTA_DEBUG_INFO)
	    cout << "TX port " << txPortNum << ", RX port " << rxPortNum << endl;
			
	_curTxT0Delay = 0x100;  //256pS

	if (!_runShmoosOnly)
	{
	    _rxDlySweepStart = 0;
	    switch(testFreq)
	    {
	    case freq533:
		_rxDlySweepStop = 3584;
		break;
	    case freq640:
		_rxDlySweepStop = 2048;
		break;
	    case freq800:
		_rxDlySweepStop = 2048;
		break;
	    case freq1066:
		_rxDlySweepStop = 2048;
		break;
	    default:
		_rxDlySweepStop = 4096;
	    }
	}

	std::string fileName = GetPatternFilePath("mpt") + "/TVer/";
	std::string seqName = "mySeq1";
	if (measType == SKEW_MEAS_DRIVE_TEST)
	{
	    fileName += "toggle_1_4_allports.pat";
	    switch (rxPort)
	    {
	    case 0:
		seqName = "port1_Seq";
		break;
	    case 1:
		seqName = "port0_Seq";
		break;
	    case 2:
		seqName = "port3_Seq";
		break;
	    case 3:
		seqName = "port2_Seq";
		break;
	    case 4:
		seqName = "port5_Seq";
		break;
	    case 5:
		seqName = "port4_Seq";
		break;
	    case 6:
		seqName = "port6_Seq";
		break;
	    }
	}
	else if (measType == SKEW_MEAS_IO_TEST)
	{
	    //Run toggle pattern
	    switch (rxPort)
	    {
	    case 0:
		if (driveMode == DRIVE_VTT_VIH)
		    fileName += "toggle_1_4_enable_VTT_VIH_port1.pat";
		else
		    fileName += "toggle_1_4_enable_VTT_VIL_port1.pat";
		break;
	    case 1:
		if (driveMode == DRIVE_VTT_VIH)
		    fileName += "toggle_1_4_enable_VTT_VIH_port0.pat";
		else
		    fileName += "toggle_1_4_enable_VTT_VIL_port0.pat";
		break;
	    case 2:
		if (driveMode == DRIVE_VTT_VIH)
		    fileName += "toggle_1_4_enable_VTT_VIH_port3.pat";
		else
		    fileName += "toggle_1_4_enable_VTT_VIL_port3.pat";
		break;
	    case 3:
		if (driveMode == DRIVE_VTT_VIH)
		    fileName += "toggle_1_4_enable_VTT_VIH_port2.pat";
		else
		    fileName += "toggle_1_4_enable_VTT_VIL_port2.pat";
		break;
	    case 4:
		if (driveMode == DRIVE_VTT_VIH)
		    fileName += "toggle_1_4_enable_VTT_VIH_port5.pat";
		else
		    fileName += "toggle_1_4_enable_VTT_VIL_port5.pat";
		break;
	    case 5:
		if (driveMode == DRIVE_VTT_VIH)
		    fileName += "toggle_1_4_enable_VTT_VIH_port4.pat";
		else
		    fileName += "toggle_1_4_enable_VTT_VIL_port4.pat";
		break;
	    case 6:
		if (driveMode == DRIVE_VTT_VIH)
		    fileName += "toggle_1_4_enable_VTT_VIH_port6.pat";
		else
		    fileName += "toggle_1_4_enable_VTT_VIL_port6.pat";
		break;
	    }
	}
	else if (measType == EYE_MEAS_TEST)
	{
	    switch (rxPort)
	    {
	    case 0:
		fileName += "prbs9_port1.pat";
		break;
	    case 1:
		fileName += "prbs9_port0.pat";
		break;
	    case 2:
		fileName += "prbs9_port3.pat";
		break;
	    case 3:
		fileName += "prbs9_port2.pat";
		break;
	    case 4:
		fileName += "prbs9_port5.pat";
		break;
	    case 5:
		fileName += "prbs9_port4.pat";
		break;
	    case 6:
		fileName += "prbs9_port6.pat";
		break;
	    }
	}
	else if (measType == EYE_MEAS_TEST_SINGLE)
	{
	    int measPin = firstRxPin.getInstrRelativeId() % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    switch (rxPort)
	    {
	    case 0:
	    case 2:
		switch(measPin)
		{
		case 0:
		    fileName += "prbs9_port1_pin0.pat";
		    break;
		case 1:
		    fileName += "prbs9_port1_pin1.pat";
		    break;
		case 2:
		    fileName += "prbs9_port1_pin2.pat";
		    break;
		case 3:
		    fileName += "prbs9_port1_pin3.pat";
		    break;
		case 4:
		    fileName += "prbs9_port1_pin4.pat";
		    break;
		case 5:
		    fileName += "prbs9_port1_pin5.pat";
		    break;
		case 6:
		    fileName += "prbs9_port1_pin6.pat";
		    break;
		case 7:
		    fileName += "prbs9_port1_pin7.pat";
		    break;
		case 8:
		    fileName += "prbs9_port1_pin8.pat";
		    break;
		}
		break;
	    case 1:
	    case 3:
		switch(measPin)
		{
 		case 0:
		    fileName += "prbs9_port0_pin0.pat";
		    break;
 		case 1:
		    fileName += "prbs9_port0_pin1.pat";
		    break;
 		case 2:
		    fileName += "prbs9_port0_pin2.pat";
		    break;
 		case 3:
		    fileName += "prbs9_port0_pin3.pat";
		    break;
 		case 4:
		    fileName += "prbs9_port0_pin4.pat";
		    break;
 		case 5:
		    fileName += "prbs9_port0_pin5.pat";
		    break;
 		case 6:
		    fileName += "prbs9_port0_pin6.pat";
		    break;
 		case 7:
		    fileName += "prbs9_port0_pin7.pat";
		    break;
 		case 8:
		    fileName += "prbs9_port0_pin8.pat";
		    break;
		}
	    }
	}
	else if (measType == EYE_MEAS_TEST_PARTIAL)
	{

	    testIdBase += (rxPort * OTA_TEST_PORT_MULT);
	    testIdBase += partialPatNum;

	    switch (rxPort)
	    {
	    case 0:
	    case 2:
		switch (partialPatNum)
		{
		case 0:
		    fileName += "prbs9_port1_pin0_plus1.pat";
		    break;
 		case 1:
		    fileName += "prbs9_port1_pin0_plus2.pat";
		    break;
 		case 2:
		    fileName += "prbs9_port1_pin0_plus3.pat";
		    break;
 		case 3:
		    fileName += "prbs9_port1_pin0_plus4.pat";
		    break;
 		case 4:
		    fileName += "prbs9_port1_pin0_plus5.pat";
		    break;
 		case 5:
		    fileName += "prbs9_port1_pin0_plus6.pat";
		    break;
 		case 6:
		    fileName += "prbs9_port1_pin0_plus7.pat";
		    break;
 		case 7:
		    fileName += "prbs9_port1_pin0_plus8.pat";
		    break;
		case 10:
		    fileName += "prbs9_port1_pin0_1.pat";
		    break;
 		case 11:
		    fileName += "prbs9_port1_pin0_2.pat";
		    break;
 		case 12:
		    fileName += "prbs9_port1_pin0_3.pat";
		    break;
 		case 13:
		    fileName += "prbs9_port1_pin0_4.pat";
		    break;
 		case 14:
		    fileName += "prbs9_port1_pin0_5.pat";
		    break;
 		case 15:
		    fileName += "prbs9_port1_pin0_6.pat";
		    break;
 		case 16:
		    fileName += "prbs9_port1_pin0_7.pat";
		    break;
 		case 17:
		    fileName += "prbs9_port1_pin0_8.pat";
		    break;
		}
		break;
	    case 1:
	    case 3:
		switch (partialPatNum)
		{
		case 0:
		    fileName += "prbs9_port0_pin0_plus1.pat";
		    break;
 		case 1:
		    fileName += "prbs9_port0_pin0_plus2.pat";
		    break;
 		case 2:
		    fileName += "prbs9_port0_pin0_plus3.pat";
		    break;
 		case 3:
		    fileName += "prbs9_port0_pin0_plus4.pat";
		    break;
 		case 4:
		    fileName += "prbs9_port0_pin0_plus5.pat";
		    break;
 		case 5:
		    fileName += "prbs9_port0_pin0_plus6.pat";
		    break;
 		case 6:
		    fileName += "prbs9_port0_pin0_plus7.pat";
		    break;
 		case 7:
		    fileName += "prbs9_port0_pin0_plus8.pat";
		    break;
		case 10:
		    fileName += "prbs9_port0_pin0_1.pat";
		    break;
 		case 11:
		    fileName += "prbs9_port0_pin0_2.pat";
		    break;
 		case 12:
		    fileName += "prbs9_port0_pin0_3.pat";
		    break;
 		case 13:
		    fileName += "prbs9_port0_pin0_4.pat";
		    break;
 		case 14:
		    fileName += "prbs9_port0_pin0_5.pat";
		    break;
 		case 15:
		    fileName += "prbs9_port0_pin0_6.pat";
		    break;
 		case 16:
		    fileName += "prbs9_port0_pin0_7.pat";
		    break;
 		case 17:
		    fileName += "prbs9_port0_pin0_8.pat";
		    break;
		}
		break;
	    }
	}

	if ((debugPrint() & OTA_DEBUG_INFO) ||  (measType == EYE_MEAS_TEST_SINGLE) ||  (measType == EYE_MEAS_TEST_PARTIAL))
	{
	    cout << "Working with pattern file:  " << fileName ;
	    cout << " and sequence name:  " << seqName << endl;
	}

	reg.setResource(portRsrc);
	searchPattern(iPins, portPins, txPins, rxPins,
		      fileName, seqName,
		      perPort, perPin,
		      DELAY_TEST, testFreq, true);

	int tmpSlot = firstRxPin.getSlotId();
	int tmpChan = firstRxPin.getInstrRelativeId();
	std::string dlogMsg;

	if (perPort[testFreq][rxPortNum].firstAllPASS == -1)  //search failed to find all PASS region
	{
	    dlogMsg = "All PASS zone NOT found at ";
	    dlogMsg += freqInfo[testFreq].freqName;
	    dlogMsg += swngInfo[testSwing];
	    GenericDlog::DLog(testIdBase, tmpSlot, tmpChan,
			      perPort[testFreq][rxPortNum].firstAllPASS,
			      1000, 0, 10000,
			      DCV::DLOG_SCALE_NONE, 
			      DCV::DLOG_UNIT_INT,
			      dlogMsg.c_str()); //tmpBuf);
	}
	else if (perPort[testFreq][rxPortNum].firstNotAllPASS == -1)  //search failed to find NOT all PASS region
	{
	    dlogMsg = "Not All PASS zone NOT found at ";
	    dlogMsg += freqInfo[testFreq].freqName;
	    dlogMsg += swngInfo[testSwing];
	    GenericDlog::DLog(testIdBase, tmpSlot, tmpChan,
			      perPort[testFreq][rxPortNum].firstNotAllPASS,
			      1000, 0, 10000,
			      DCV::DLOG_SCALE_NONE, 
			      DCV::DLOG_UNIT_INT,
			      dlogMsg.c_str()); //tmpBuf);
	}
	else
	{
	    dlogMsg = "Percent eye open @ " + freqInfo[testFreq].freqName + ", " + swngInfo[testSwing] + " swing";

	    bool dumpDone = false;
	    bool doDump = false;
	    for (Core::RsrcItemIter rsrcItr(rxRsrc); !rsrcItr.atEnd(); ++rsrcItr)
	    {
		tmpChan = (*rsrcItr).getInstrRelativeId();
		signed int fnap = perPin[testFreq][tmpChan].firstNotAllPASS;
		signed int fap = perPin[testFreq][tmpChan].firstAllPASS;
		double eyeWidth = ((fnap - fap) * _engineLSB_pS) * 1e-12;

		if (fnap < fap)
		{
		    cout << "Doh! firstNotAllPASS found before firstAllPASS!?!?!" << endl;
		    doDump = true;
		}

		if (eyeWidth < 100e-12)
		{
		    cout << "Doh! VERY small eye of " << eyeWidth * 1e9 << "nS found!?!?!" << endl;
		    doDump = true;
		}

		if (doDump && (!dumpDone))
		{
		    testParams dumpParams;
		    dumpParams.dumpRaw = true;
		    dumpParams.testFreq = testFreq;
		    dumpParams.testType = DELAY_TEST;

		    dumpCharInfo(rxPins, perPort, perPin, dumpParams); //dump raw info
		    dumpDone = true;
		    GenericDlog::DLog(44444, tmpSlot, tmpChan,
				      1, 1, 1, 1,
				      DCV::DLOG_SCALE_NONE, 
				      DCV::DLOG_UNIT_NONE,
				      "Found measurement problem");
		}

//		if (eyeWidth > uLim)
//		{
//		    cout << "Channel " << tmpChan << " FAP = " << fap << " FNAP = " << fnap << endl;
//		}
		if (debugPrint() & OTA_DEBUG_INFO)
		{
		    double expWid = freqInfo[testFreq].perVal;
		    double uLimWid = expWid + 500e-12;  //184e-12;  __FIX_ME
		    double lLimWid = expWid - 500e-12;  //184e-12;
		    GenericDlog::DLog(testIdBase, tmpSlot, tmpChan,
				      eyeWidth,
				      expWid, lLimWid, uLimWid,
				      DCV::DLOG_SCALE_NANO, 
				      DCV::DLOG_UNIT_SEC,
				      dlogMsg.c_str());
		}

		double expPct  = 100;
		double uLimPct = 100;
		double lLimPct = getEyeClosureLimit(testSwing, testFreq);
#if 0
		double curPer = freqInfo[testFreq].perVal * 1e9;
		double lLimPct;
		if (testSwing <= swing_1p0)
		{
		    //(1.875-0.282) / 1.875 = %84.96
		    //(0.9375-0.282) / 0.9375 = %69.92
		    double tmpVal = _eyeClosureLimits[swing_3p0].eyeClosure_LLim * 1e9;
		    lLimPct = (curPer - tmpVal) / curPer;
		}
		else
		{
		    //(1.875-0.376) / 1.875 = %79.95
		    //(0.9375-0.376) / 0.9375 = %59.89s
		    double tmpVal = _eyeClosureLimits[swing_200mv].eyeClosure_LLim * 1e9;
		    lLimPct = (curPer - tmpVal) / curPer;
		}
		lLimPct *= 100;  //convert to percent
#endif
		double pctOpen = (eyeWidth / freqInfo[testFreq].perVal) * 100;
		GenericDlog::DLog(testIdBase, tmpSlot, tmpChan,
				  pctOpen,
				  expPct, lLimPct, uLimPct,
				  DCV::DLOG_SCALE_NONE, 
				  DCV::DLOG_UNIT_NONE,
				  dlogMsg.c_str());

	    }
	}
    }  //port loop

    if (_transError || (debugPrint() & OTA_DEBUG_INFO))
    {
	testParams dumpParams;
	dumpParams.testType = DELAY_TEST;
	dumpParams.testFreq = testFreq;
	cout << "Summary of " << freqInfo[testFreq].freqName << endl;
	dumpCharInfo(iPins, perPort, perPin, dumpParams);
    }

}  //MPT_OTA_Vrf::measItem


void MPT_OTA_Vrf::verifyEyeWidths(const utl_IPinML& iPins)
{
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);

    int maxPort = -1;
    for(Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr)
    {
	int tmpChan = (*chItr).getInstrRelativeId();
	int portNum = tmpChan / MAX_CHANNELS_PER_PORT_MP1;
	if (portNum > maxPort)
	    maxPort = portNum;

	if (_charEyeWidthToggle)
	{
	    initSearchVals(_testFreq, firstPassToggle);
	    initSearchVals(_testFreq, perPinInfoToggle);
	}
	initSearchVals(_testFreq, firstPassPrbs);
	initSearchVals(_testFreq, perPinInfoPrbs);

    }

    for (allVoltItr = allPats.begin(); allVoltItr !=  allPats.end(); allVoltItr++)
    {
	//[testSwing] loop
	int vSwingNum = (*allVoltItr).first;
	if ((_testSwingNum != -1) && (vSwingNum != _testSwingNum))
	    continue;

	std::string subTitle = "Verify Data Eye Width at " + swngInfo[vSwingNum];
	GenericDlog::DLogSubtitle(subTitle.c_str());  //"Verify Data Eye Width at ");

	for (vItr voltItr((*allVoltItr).second.begin()); voltItr != (*allVoltItr).second.end(); voltItr++)
	{
	    //[freq] loop
	    _testFreq = (*voltItr).first;
	    if ((_testFreqNum != -1) && (_testFreq != _testFreqNum))
		continue;

	    if (!_charEyeWidth)
	    {
		if (_charEyeWidthToggle)
		{
		    initSearchVals(_testFreq, firstPassToggle);
		    initSearchVals(_testFreq, perPinInfoToggle);
		}
		initSearchVals(_testFreq, firstPassPrbs);
		initSearchVals(_testFreq, perPinInfoPrbs);
	    }

	    for (patItr patFileItr((*voltItr).second.begin()); patFileItr != (*voltItr).second.end(); patFileItr++)
	    {
		//[port] loop
		int patNum = (*patFileItr).first;
		if ((_testPortNum != -1) && (patNum != _testPortNum))
		    continue;

		if (patNum > maxPort)
		    continue;

		bool levelsSet = false;

		int txPort, rxPort;
		getPortNums(patNum, txPort, rxPort);

		PinML txPinsML, rxPinsML, portPinsML;
		buildPortPinGroups(iPins, portPinsML, txPinsML, txPort, rxPinsML, rxPort);

		utl_IPinML portPins = UTL_GetInternalPinML(portPinsML);
		utl_IPinML txPins = UTL_GetInternalPinML(txPinsML);	
		utl_IPinML rxPins = UTL_GetInternalPinML(rxPinsML);

		if (!levelsSet)
		{
		    setupPinLevels(portPins, txPinsML, rxPinsML, vSwingNum, DRIVE_HILO);
		    levelsSet = true;
		}
		setupPinModes(portPins, txPinsML, rxPinsML, DRIVE_HILO);

		Core::Resource portRsrc(portPins.GetFilteredTesterBusResource());

		Core::Resource txRsrc(txPins.GetFilteredTesterBusResource());
//		Core::Resource firstTxPin(txRsrc.getFirstResourceItem());

//		int txChan = firstTxPin.getInstrRelativeId();
//		int txPortNum = txChan / MAX_CHANNELS_PER_PORT_MP1;

 		reg.setResource(txRsrc);
		reg.write(TX_T0_OFFSET_PE, 0);

		Core::Resource rxRsrc(rxPins.GetFilteredTesterBusResource());
		Core::Resource firstRxPin(rxRsrc.getFirstResourceItem());
		int rxChan = firstRxPin.getInstrRelativeId();
		int rxPortNum = rxChan / MAX_CHANNELS_PER_PORT_MP1;

 		reg.setResource(rxRsrc);
		reg.write(RX_T0_OFFSET_PE, 0);

		_curTxT0Delay = 0;
		_rxDlySweepStart = 0;
		_rxDlySweepStop = 2048;  //4096;  //5nS

		//Run toggle pattern
        std::string fileName = GetPatternFilePath("mpt") + "/TVer/";

		std::string seqName = "mySeq1";
		switch (rxPort)
		{
		case 0:
		    fileName += "toggle_port1.pat";
		    break;
		case 1:
		    fileName += "toggle_port0.pat";
		    break;
		case 2:
		    fileName += "toggle_port3.pat";
		    break;
		case 3:
		    fileName += "toggle_port2.pat";
		    break;
		case 4:
		    fileName += "toggle_port5.pat";
		    break;
		case 5:
		    fileName += "toggle_port4.pat";
		    break;
		case 6:
		    fileName += "toggle_port6.pat";
		    break;
		}
		if (debugPrint() & OTA_DEBUG_INFO)
		{
		    cout << "Working with pattern file:  " << fileName ;
		    cout << " and sequence name:  " << seqName << endl;
		}

		reg.setResource(portRsrc);

		//Measure eye width using toggle pattern
   		if (( _charEyeWidth) || (! _charEyeWidth && _charEyeWidthToggle))
		{
		    searchPattern(iPins, portPins, txPins, rxPins,
				  fileName, seqName,
				  firstPassToggle, perPinInfoToggle,
				  EYE_WIDTH_TEST, _testFreq, true);
		}
 
		signed int testIdBase = OTA_EYE_VRF_TID_BASE + (_swngSelect * OTA_TEST_SWING_MULT) + (_testFreq * OTA_TEST_FREQ_MULT);
		//Get diff, multiply by RX_T0_OFFSET_PE vernier
		double eyeWidth = ((firstPassToggle[_testFreq][rxPortNum].firstNotAllPASS - firstPassToggle[_testFreq][rxPortNum].firstAllPASS) * (_engineLSB_pS * 1e-12));

		std::string dlogMsg = "Eye width at " + freqInfo[_testFreq].freqName + " using TOGGLE Pattern, "  + swngInfo[_swngSelect];

		int tmpSlot = firstRxPin.getSlotId();
		int tmpChan = firstRxPin.getInstrRelativeId();

		//__FIX_ME
		double expEW = freqInfo[_testFreq].perVal;
		double ewHLim = expEW + _eyeClosureLimits[_swngSelect].eyeClosure_ULim;
		double ewLLim = expEW - _eyeClosureLimits[_swngSelect].eyeClosure_LLim;

   		if ( _charEyeWidth)
 		{

		    GenericDlog::DLog(testIdBase, tmpSlot, tmpChan,
				      eyeWidth,
				      expEW, ewLLim,  ewHLim,
				      DCV::DLOG_SCALE_NANO, 
				      DCV::DLOG_UNIT_SEC,
				      dlogMsg.c_str());
		}
		//====================================================================
		setupPinModes(portPins, txPinsML, rxPinsML, DRIVE_HILO);

		//Run PRBS pattern
        fileName = GetPatternFilePath("mpt") + "/TVer/" + (*patFileItr).second.patName;

		if (debugPrint() & OTA_DEBUG_INFO)
		{
		    cout << "Working with pattern file:  " << fileName ;
		    cout << " and sequence name:  " << seqName << endl;
		}

		searchPattern(iPins, portPins, txPins, rxPins, 
			      fileName, seqName,
			      firstPassPrbs, perPinInfoPrbs,
			      EYE_WIDTH_TEST, _testFreq);

   		if ( _charEyeWidth)
 		{
		    eyeWidth = ((firstPassPrbs[_testFreq][rxPortNum].firstNotAllPASS - firstPassPrbs[_testFreq][rxPortNum].firstAllPASS) * (_engineLSB_pS * 1e-12));
		    dlogMsg = "Eye width at " + freqInfo[_testFreq].freqName + " using PRBS Pattern, "  + swngInfo[_swngSelect];

		    GenericDlog::DLog(testIdBase + 10, tmpSlot, tmpChan,
				      eyeWidth,
				      expEW, ewLLim,  ewHLim,
				      DCV::DLOG_SCALE_NANO, 
				      DCV::DLOG_UNIT_SEC,
				      dlogMsg.c_str());
		}

	    }  //port loop

	    if (!_charEyeWidth)
	    {
		testParams dumpParams;
		dumpParams.dumpRaw = false;
		dumpParams.dumpStats = false;
		dumpParams.testType = EYE_WIDTH_TEST;

		if (_charEyeWidthToggle)
		{
		    cout << "Per-port eye-width data using toggle pattern" << endl;
		    dumpCharInfo(iPins, firstPassToggle, perPinInfoToggle, dumpParams);
		}  //toggle data

		cout << "Per-port eye-width data using PRBS pattern" << endl;
		dumpCharInfo(iPins, firstPassPrbs, perPinInfoPrbs, dumpParams);
	    }
	}  //freq loop
    }  //allVolt loop
}  //MPT_OTA_Vrf::verifyEyeWidths


void MPT_OTA_Vrf::verifyDelays(const utl_IPinML& iPins, bool clockPins)
{
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);

    int maxPort = -1;
    for(Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr)
    {
	int tmpChan = (*chItr).getInstrRelativeId();
	int portNum = tmpChan / MAX_CHANNELS_PER_PORT_MP1;
	if (portNum > maxPort)
	    maxPort = portNum;
//	printf("verifyDelays found channel %d in iPins\n", tmpChan);
    }

    for (allVoltItr = allPats.begin(); allVoltItr !=  allPats.end(); allVoltItr++)  //[vswing] loop
    {
	int vSwingNum = (*allVoltItr).first;
	if ((_testSwingNum != -1) && (vSwingNum != _testSwingNum))
	    continue;

	_swngSelect = vSwingNum;

//	if (vSwingNum < swing_3p0)  //only 3V for now
//	    continue;

	std::string subTitle = "Verify Data Delay at " + swngInfo[vSwingNum];  //[_swngSelect];
	GenericDlog::DLogSubtitle(subTitle.c_str());

	for (vItr voltItr((*allVoltItr).second.begin()); voltItr != (*allVoltItr).second.end(); voltItr++)  //[freq] loop
	{
	    _testFreq = (*voltItr).first;
	    if ((_testFreqNum != -1) && (_testFreq != _testFreqNum))
		continue;

//	    if (_testFreq > 3)  //temporary - restrict to < 800MHz
//		continue;

	    std::map <int, double> fpPerPort;  //Store first pass per port

	    for (int tmpCnt = 0; tmpCnt < maxPort; tmpCnt++)
		fpPerPort[tmpCnt] = -1;

	    for (patItr patFileItr((*voltItr).second.begin()); patFileItr != (*voltItr).second.end(); patFileItr++)  //[port] loop
	    {
		int patNum = (*patFileItr).first;
		if ((_testPortNum != -1) && (patNum != _testPortNum))
		    continue;

		if (patNum > maxPort)
		    continue;

		bool levelsSet = false;

		//__FIX_ME  figure out what to do with clock pins on ports 4 - 6
		if ((clockPins) && (patNum > 3))
		{
		    if (debugPrint() & OTA_DEBUG_INFO)
			cout << "Skipping testing of clock pins on port " << patNum << endl;
		    continue;
		}

//		if (patNum > 3)  //temporary - restrict to port0-3

		signed int testIdBase = OTA_DLY_VRF_TID_BASE + (vSwingNum * 10000) + (_testFreq * 1000);

		int txPort, rxPort;
		getPortNums(patNum, txPort, rxPort);

		PinML txPinsML, rxPinsML, portPinsML;
		buildPortPinGroups(iPins, portPinsML, txPinsML, txPort, rxPinsML, rxPort);

		utl_IPinML portPins = UTL_GetInternalPinML(portPinsML);
		utl_IPinML txPins = UTL_GetInternalPinML(txPinsML);	
		utl_IPinML rxPins = UTL_GetInternalPinML(rxPinsML);
		if (!levelsSet)
		{
		    setupPinLevels(portPins, txPinsML, rxPinsML, vSwingNum, DRIVE_HILO);
		    levelsSet = true;
		}
		setupPinModes(portPins, txPinsML, rxPinsML, DRIVE_HILO);

		Core::Resource portRsrc(portPins.GetFilteredTesterBusResource());

		Core::Resource txRsrc(txPins.GetFilteredTesterBusResource());
		Core::Resource firstTxPin(txRsrc.getFirstResourceItem());

 		reg.setResource(txRsrc);
		reg.write(TX_T0_OFFSET_PE, 0);

		int txChan = firstTxPin.getInstrRelativeId();
		int txPortNum = txChan / MAX_CHANNELS_PER_PORT_MP1;

		Core::Resource rxRsrc(rxPins.GetFilteredTesterBusResource());
		Core::Resource firstRxPin(rxRsrc.getFirstResourceItem());

 		reg.setResource(rxRsrc);
		reg.write(RX_T0_OFFSET_PE, 0);

		int  rxChan = firstRxPin.getInstrRelativeId();
		int rxPortNum = rxChan / MAX_CHANNELS_PER_PORT_MP1;

		if (debugPrint() & OTA_DEBUG_INFO)
		    cout << "TX port " << txPortNum << ", RX port " << rxPortNum << endl;
			
		_curTxT0Delay = 0;
		_rxDlySweepStart = 0;

		//Run toggle pattern
        std::string fileName = GetPatternFilePath("mpt") + "/TVer/";
		std::string seqName = "mySeq1";
		switch (rxPort)
		{
		case 0:
		    fileName += "toggle_port1.pat";
		    break;
		case 1:
		    fileName += "toggle_port0.pat";
		    break;
		case 2:
		    fileName += "toggle_port3.pat";
		    break;
		case 3:
		    fileName += "toggle_port2.pat";
		    break;
		case 4:
		    fileName += "toggle_port5.pat";
		    break;
		case 5:
		    fileName += "toggle_port4.pat";
		    break;
		case 6:
		    fileName += "toggle_port6.pat";
		    break;
		}

		if (debugPrint() & OTA_DEBUG_INFO)
		{
		    cout << "Working with pattern file:  " << fileName ;
		    cout << " and sequence name:  " << seqName << endl;
		}

		reg.setResource(portRsrc);

		if (fpPerPort[rxPortNum] == -1)
		{
		    if (debugPrint() & OTA_DEBUG_SEARCH)
			cout << "========================= Running search with TXDLY @0 =========================" << endl;
		    //Take zero point
		    searchPattern(iPins, portPins, txPins, rxPins,
				  fileName, seqName,
				  firstPassToggle, perPinInfoToggle,
				  DELAY_TEST, _testFreq, true);

		    fpPerPort[rxPortNum] = firstPassToggle[_testFreq][rxPortNum].firstAllPASS * (_engineLSB_nS * 1e-9);
		    if (debugPrint() & OTA_DEBUG_SEARCH)
			cout << "RX port " << rxPortNum << " first ALL_PASS with TXDLY @0 = " << fpPerPort[rxPortNum] * 1e9 << endl;
		}

		int tmpSlot = firstRxPin.getSlotId();
		int tmpChan = firstRxPin.getInstrRelativeId();
		std::string dlogMsg;

		if (firstPassToggle[_testFreq][rxPortNum].firstAllPASS == -1)  //search failed to find all PASS region
		{
		    dlogMsg = "All PASS zone NOT found at ";
			dlogMsg += freqInfo[_testFreq].freqName;
			dlogMsg += swngInfo[vSwingNum];
			GenericDlog::DLog(testIdBase + 10, tmpSlot, tmpChan,
					  firstPassToggle[_testFreq][rxPortNum].firstAllPASS,
					  1000, 0, 10000,
					  DCV::DLOG_SCALE_NONE, 
					  DCV::DLOG_UNIT_INT,
					  dlogMsg.c_str()); //tmpBuf);
		}
		else
		{
  		    _testDelay = (*patFileItr).second.txDly;
		    double tmpDly =  _testDelay / (_engineLSB_nS * 1e-9);
		    if (debugPrint() & OTA_DEBUG_DLYTEST)
		    {
			cout << "raw TX delay = " << _testDelay * 1e9 << "nS" << endl;
			cout << "converted TX delay = " << tmpDly << endl;
		    }
		    _curTxT0Delay = round(tmpDly);  //gets written in searchPattern after pattern load


		    _rxDlySweepStart = _curTxT0Delay - 400;
		    if (_rxDlySweepStart < 0)
			_rxDlySweepStart = 0;
		    _rxDlySweepStop = _curTxT0Delay + 800;

		    reg.setResource(portRsrc);
		    setupPinModes(portPins, txPinsML, rxPinsML, DRIVE_HILO);  //why does this need to be called again?

		    if (debugPrint() & OTA_DEBUG_SEARCH)
			cout << "========================= Running search with TXDLY @ " << _testDelay * 1e9 << " =========================" << endl;
		    //Search with new TX delay
		    searchPattern(iPins, portPins, txPins, rxPins,
				  fileName, seqName,
				  firstPassToggleDly, perPinInfoToggle,
				  DELAY_TEST, _testFreq, true);

		    double fpToggleDly = firstPassToggleDly[_testFreq][rxPortNum].firstAllPASS * (_engineLSB_nS * 1e-9);
		    double measDelta = fpToggleDly - fpPerPort[rxPortNum];  //measured delta due to programmed TX delay

		    if (debugPrint() & OTA_DEBUG_DLYTEST)
		    {
			cout << "First ALL_PASS with delay @ 0 = " << dec << firstPassToggle[_testFreq][rxPort].firstAllPASS << endl; //fpToggle * 1e9 << "nS" << endl;
			cout << "First ALL_PASS with delay @ " << dec << _testDelay* 1e9 << " = "  <<  firstPassToggleDly[_testFreq][rxPort].firstAllPASS << endl;  //fpToggleDly * 1e9 << "nS" << endl;
			cout << "First ALL_PASS delta (toggleDly - toggle) = " << measDelta * 1e9 << "nS" << endl;
		    }

		    if (debugPrint() & OTA_DEBUG_DLYTEST)
		    {
			dlogMsg = "Measured delay at ";
			dlogMsg += freqInfo[_testFreq].freqName;
			dlogMsg += swngInfo[vSwingNum];
			GenericDlog::DLog(testIdBase + 10, tmpSlot, tmpChan,
					  measDelta,
					  _testDelay, _testDelay - _delayTest_ULim,  _testDelay + _delayTest_ULim,
					  DCV::DLOG_SCALE_NANO, 
					  DCV::DLOG_UNIT_SEC,
					  dlogMsg.c_str()); //tmpBuf);
		    }

		    char tmpBuf[32];
		    snprintf(tmpBuf, sizeof(tmpBuf), "Delta from %fnS", _testDelay * 1e9);
		    dlogMsg = tmpBuf;
		    dlogMsg += " ";
		    dlogMsg += freqInfo[_testFreq].freqName;
		    dlogMsg += swngInfo[vSwingNum];
		    GenericDlog::DLog(testIdBase, tmpSlot, tmpChan,
				      _testDelay - measDelta,
				      0, _delayTest_LLim,  _delayTest_ULim,
				      DCV::DLOG_SCALE_PICO, 
				      DCV::DLOG_UNIT_SEC,
				      dlogMsg.c_str());  //tmpBuf);
		}  //initial search found all PASS zone
	    }  //pNamesFreq loop
	}  //pNamesVolt loop
    }  //allVolt loop
}  //MPT_OTA_Vrf::verifyDelays

//
//getEyeClosureLimits
//
//Returns lower limit in percent.  Upper limit is always 100%
double MPT_OTA_Vrf::getEyeClosureLimit(int vSwngSelect, int testFreq)
{
    double perVal = freqInfo[testFreq].perVal;
    switch (vSwngSelect)
    {
    case  swing_3p0:
    case  swing_1p8:
    case  swing_1p0:
	return( ((perVal - _eyeClosureLimits[vSwngSelect].eyeClosure_LLim) / perVal) * 100);
	break;
    default:
	if (vSwngSelect <= swing_500mv)
	    return( ((perVal - _eyeClosureLimits[swing_200mv].eyeClosure_ULim) / perVal) * 100);
	else //if ((vSwngSelect > swing_500mv) && (vSwngSelect <= swing_1p0))
	    return( ((perVal - _eyeClosureLimits[swing_1p0].eyeClosure_LLim) / perVal) * 100);
    }
}


LTXC::DCVAPI::DiagStatus MPT_OTA_Vrf::Execute(const utl_IPinML& iPins)
{
    using namespace UTL;

    GenericDlog::useRegistry(MPT_vrf_Registry);
    GenericDlog::DLogTestTitle("OTA Measurements");

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);

    bool testDataPins, testClockPins;

    //Get debug parameters for TX
    bool tempBool;
    if (DiagSupportLib::GetCharParameter("OTA_VrfDebug", tempBool ))
	debugEnable = (tempBool == true);
    else
	debugEnable = false;

    if (DiagSupportLib::GetCharParameter("RunSinglePat", tempBool ))
	_runSinglePat = (tempBool == true);
    else
        _runSinglePat = false;

    if (DiagSupportLib::GetCharParameter("RunSingleSetup", tempBool ))
	_runSingleSetup = (tempBool == true);
    else
        _runSingleSetup = false;

    if (DiagSupportLib::GetCharParameter("VerifyEyeWidthToggle", tempBool ))
	_verifyEyeWidthToggle = (tempBool == true);
    else
	_verifyEyeWidthToggle = false;

    if (DiagSupportLib::GetCharParameter("VerifyEyeWidthPRBS", tempBool ))
	_verifyEyeWidthPRBS = (tempBool == true);
    else
	_verifyEyeWidthPRBS = false;

    if (DiagSupportLib::GetCharParameter("VerifyDelays", tempBool ))
	_verifyDelays = (tempBool == true);
    else
	_verifyDelays = false;

    if (DiagSupportLib::GetCharParameter("VerifyEyeWidths", tempBool ))
	_verifyEyeWidths = (tempBool == true);
    else
	_verifyEyeWidths = false;

    if (DiagSupportLib::GetCharParameter("DoMeasRepeats", tempBool ))
	_doMeasRepeats = (tempBool == true);
    else
	_doMeasRepeats = false;

    if (DiagSupportLib::GetCharParameter("TestDataPins", tempBool ))
	testDataPins = (tempBool == true);
    else
	testDataPins = false;

    if (DiagSupportLib::GetCharParameter("TestClockPins", tempBool ))
	testClockPins = (tempBool == true);
    else
	testClockPins = false;

    if (DiagSupportLib::GetCharParameter("UseFixtureCal", tempBool ))
	_useFixtureCal = (tempBool == true);
    else
	_useFixtureCal = false;

    if (DiagSupportLib::GetCharParameter("CharEyeWidth", tempBool ))
	_charEyeWidth = (tempBool == true);
    else
	_charEyeWidth =false;

    if (DiagSupportLib::GetCharParameter("ShmoosOnly", tempBool ))
	_runShmoosOnly = (tempBool == true);
    else
	_runShmoosOnly =false;


    unsigned int tempUnsigned;
    if (DiagSupportLib::GetCharParameter("VrfDebugBits", tempUnsigned))
	DEBUG_BITS = tempUnsigned;
    else
	DEBUG_BITS = 0;

    if (debugEnable)
	printf("VrfDebugBits = 0x%X\n", DEBUG_BITS);

    if (DiagSupportLib::GetCharParameter("NumMeasRepeats", tempUnsigned))
	_numMeasRepeats = tempUnsigned;
    else
	 _numMeasRepeats = 1;

    int tempInt;
    int testSelect = -1;
    if (DiagSupportLib::GetCharParameter("TestSelect", tempInt))
	testSelect = tempInt;
    else
       testSelect  = -1;

    if (DiagSupportLib::GetCharParameter("RX_DelaySweep_Start", tempInt))
	_rxDlySweepStart = tempInt;
    else
	_rxDlySweepStart = 0;

    if (DiagSupportLib::GetCharParameter("RX_DelaySweep_Stop", tempInt))
	_rxDlySweepStop = tempInt;
    else
	_rxDlySweepStop	= 0x300;

    if (DiagSupportLib::GetCharParameter("RX_DelaySweep_Incr", tempInt))
	_rxDlySweepInc = tempInt;
    else
        _rxDlySweepInc = 1;

    if (DiagSupportLib::GetCharParameter("TestSwingSingle", tempInt))
	_testSwingSingle = tempInt;
    else
        _testSwingSingle = 2;  //0-3V default

    if (DiagSupportLib::GetCharParameter("TestFreqSingle", tempInt))
	_testFreq = tempInt;
    else
        _testFreq = 0;  //533MHz

    if (DiagSupportLib::GetCharParameter("TestPortSingle", tempInt))
	_testPort = tempInt;
    else
        _testPort = 0;   //Port 0 drive port 2

    if (DiagSupportLib::GetCharParameter("TestSwingNum", tempInt))
	_testSwingNum = tempInt;
    else
        _testSwingNum = 0;

    if (DiagSupportLib::GetCharParameter("TestFreqNum", tempInt))
	_testFreqNum = tempInt;
    else
        _testFreqNum = 0;

    if (DiagSupportLib::GetCharParameter("TestPortNum", tempInt))
	_testPortNum = tempInt;
    else
        _testPortNum = 0;

    const char *fileName(0);
    const char *sequenceName(0);

//    DiagSupportLib::GetCharParameter("Verbose", _verbose);
    double tmpFloat;
    if (DiagSupportLib::GetCharParameter("TestDelaySingle", tmpFloat))
	_testDelay = tmpFloat;
    else
	_testDelay = -1.0;

    DiagSupportLib::GetCharParameter("Vil", _Vil);
    DiagSupportLib::GetCharParameter("Vih", _Vih);
    DiagSupportLib::GetCharParameter("Voh", _Voh);
    DiagSupportLib::GetCharParameter("Vtt", _Vtt);
    DiagSupportLib::GetCharParameter("DUT_Period", _dutPeriod);
    DiagSupportLib::GetCharParameter("Dump_Capture_Memory",   _dumpCapMem);
    DiagSupportLib::GetCharParameter("Capture_Memory_Addr",   _capMemAddr);
    DiagSupportLib::GetCharParameter("Capture_Memory_Length", _capMemDepth);  // # of SEQ cycles
    DiagSupportLib::GetCharParameter("DA_FD_Vernier",  _DA_FD_vern);
    DiagSupportLib::GetCharParameter("EN_FD_Vernier",  _EN_FD_vern);
    DiagSupportLib::GetCharParameter("CMP_FD_Vernier", _CMP_FD_vern);
    DiagSupportLib::GetCharParameter("PIN_STATE_CMP_EN", _pin_state_cmp_en);

    DiagSupportLib::GetTaskLimits("DelayLimit", _delayTest_Exp, _delayTest_LLim, _delayTest_ULim, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("EyeClosureLimit3V", _eyeClosureLimits[swing_3p0].eyeClosure_Exp, _eyeClosureLimits[swing_3p0].eyeClosure_LLim, _eyeClosureLimits[swing_3p0].eyeClosure_ULim, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("EyeClosureLimit1p8V", _eyeClosureLimits[swing_1p8].eyeClosure_Exp, _eyeClosureLimits[swing_1p8].eyeClosure_LLim, _eyeClosureLimits[swing_1p8].eyeClosure_ULim, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("EyeClosureLimit1p0V", _eyeClosureLimits[swing_1p0].eyeClosure_Exp, _eyeClosureLimits[swing_1p0].eyeClosure_LLim, _eyeClosureLimits[swing_1p0].eyeClosure_ULim, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("EyeClosureLimit200mV", _eyeClosureLimits[swing_200mv].eyeClosure_Exp, _eyeClosureLimits[swing_200mv].eyeClosure_LLim, _eyeClosureLimits[swing_200mv].eyeClosure_ULim, 0, 0, 0);

    if (debugPrint() & OTA_DEBUG_INFO)
    {
	std::cout<<"Delay test exp ="<< _delayTest_Exp << ", lower limit = " << _delayTest_LLim << ", upper limit = " << _delayTest_ULim << std::endl;
	std::cout<<"Eye width test 200mV swing exp ="<< _eyeClosureLimits[swing_200mv].eyeClosure_Exp << ", lower limit = " << _eyeClosureLimits[swing_200mv].eyeClosure_LLim << ", upper limit = " << _eyeClosureLimits[swing_200mv].eyeClosure_ULim << std::endl;
	std::cout<<"Eye width test 1.0V swing exp ="<< _eyeClosureLimits[swing_1p0].eyeClosure_Exp << ", lower limit = " << _eyeClosureLimits[swing_1p0].eyeClosure_LLim << ", upper limit = " << _eyeClosureLimits[swing_1p0].eyeClosure_ULim << std::endl;
	std::cout<<"Eye width test 1.8V swing exp ="<< _eyeClosureLimits[swing_1p8].eyeClosure_Exp << ", lower limit = " << _eyeClosureLimits[swing_1p8].eyeClosure_LLim << ", upper limit = " << _eyeClosureLimits[swing_1p8].eyeClosure_ULim << std::endl;
	std::cout<<"Eye width test 3V swing exp ="<< _eyeClosureLimits[swing_3p0].eyeClosure_Exp << ", lower limit = " << _eyeClosureLimits[swing_3p0].eyeClosure_LLim << ", upper limit = " << _eyeClosureLimits[swing_3p0].eyeClosure_ULim << std::endl;
    }
 
    // Copy char const * string to a local buffer
    DiagSupportLib::GetCharParameter("Pattern_File_Name", fileName);
    std::string fileName2 = fileName;

    DiagSupportLib::GetCharParameter("Sequence_Name", sequenceName);
    std::string sequenceName2 = sequenceName;


    swngInfo[swing_200mvOS] = " 200mV -> 400mV";
    swngInfo[swing_200mv] =   "    0V -> 200mV";
    swngInfo[swing_300mvOS] = " 200mV -> 500mV";
    swngInfo[swing_300mv] =   "    0V -> 300mV";
    swngInfo[swing_400mv] =   "    0V -> 400mV";
    swngInfo[swing_500mv] =   "    0V -> 500mV";
    swngInfo[swing_600mv] =   "    0V -> 600mV";
    swngInfo[swing_700mv] =   "    0V -> 700mV";
    swngInfo[swing_800mv] =   "    0V -> 800mV";
    swngInfo[swing_900mv] =   "    0V -> 900mV";
    swngInfo[swing_1p0] =     "    0V -> 1V   ";
    swngInfo[swing_1p8] =     "    0V -> 1.8V ";
    swngInfo[swing_3p0] =     "    0V -> 3V   ";

//    firstPassToggle.clear();
//    firstPassPrbs.clear();
//    firstPassPrbsOffs.clear();


//NOTE: Put in XML???

    //sequence
    //3V swing
    //   533MHz
    //      port 0 toggle
    //      port 1 PRBS
    //      .
    //      .
    //      .
    //   582MHz
    //      port 0 toggle
    //      port 1 PRBS
    //      .
    //      .
    //      .
    //   .
    //   .
    //   .
    //   .
    //1.8V swing
    //   533MHz
    //   582MHz
    //   .
    //   .
    //   .
    //1V swing
    //   533MHz
    //   582MHz
    //   .
    //   .
    //   .
    //struct [voltage(3)][freq(7)][port(7)]
    //do we really need the volage in the pat name?
    allPats[swing_1p0][freq533][0].patName = "prbs9_port0_533MHz_seed221.pat";  //port 0 TX
    allPats[swing_1p0][freq533][1].patName = "prbs9_port1_533MHz_seed28.pat";   //port 1 TX
    allPats[swing_1p0][freq533][2].patName = "prbs9_port2_533MHz_seed37.pat";   //port 2 TX
    allPats[swing_1p0][freq533][3].patName = "prbs9_port3_533MHz_seed58.pat";   //port 3 TX
    allPats[swing_1p0][freq533][4].patName = "prbs9_port4_533MHz_seed199.pat";
    allPats[swing_1p0][freq533][5].patName = "prbs9_port5_533MHz_seed134.pat";
    allPats[swing_1p0][freq533][6].patName = "prbs9_port6_533MHz_seed33.pat";
    allPats[swing_1p0][freq533][0].txDly = 2.531e-9;
    allPats[swing_1p0][freq533][1].txDly = 4.354e-9;
    allPats[swing_1p0][freq533][2].txDly = 2.091e-9;
    allPats[swing_1p0][freq533][3].txDly = 0.559e-9;
    allPats[swing_1p0][freq533][4].txDly = 4.983e-9;
    allPats[swing_1p0][freq533][5].txDly = 6.0e-9;  
    allPats[swing_1p0][freq533][6].txDly = 2.913e-9;

    allPats[swing_1p0][freq582][0].patName = "prbs9_port0_582MHz_seed109.pat";  //port 0 TX
    allPats[swing_1p0][freq582][1].patName = "prbs9_port1_582MHz_seed213.pat";   //port 1 TX
    allPats[swing_1p0][freq582][2].patName = "prbs9_port2_582MHz_seed2.pat";   //port 2 TX
    allPats[swing_1p0][freq582][3].patName = "prbs9_port3_582MHz_seed243.pat";   //port 3 TX
    allPats[swing_1p0][freq582][4].patName = "prbs9_port4_582MHz_seed8.pat";
    allPats[swing_1p0][freq582][5].patName = "prbs9_port5_582MHz_seed180.pat";
    allPats[swing_1p0][freq582][6].patName = "prbs9_port6_582MHz_seed213.pat";

    allPats[swing_1p0][freq582][0].txDly = 5.187e-9;
    allPats[swing_1p0][freq582][1].txDly = 8.818e-9;
    allPats[swing_1p0][freq582][2].txDly = 8.575e-9;
    allPats[swing_1p0][freq582][3].txDly = 9.092e-9;
    allPats[swing_1p0][freq582][4].txDly = 1.654e-9;
    allPats[swing_1p0][freq582][5].txDly = 7.842e-9;
    allPats[swing_1p0][freq582][6].txDly = 9.211e-9;

    allPats[swing_1p0][freq640][0].patName = "prbs9_port0_640MHz_seed104.pat";  //port 0 TX
    allPats[swing_1p0][freq640][1].patName = "prbs9_port1_640MHz_seed76.pat";   //port 1 TX
    allPats[swing_1p0][freq640][2].patName = "prbs9_port2_640MHz_seed248.pat";   //port 2 TX
    allPats[swing_1p0][freq640][3].patName = "prbs9_port3_640MHz_seed120.pat";   //port 3 TX
    allPats[swing_1p0][freq640][4].patName = "prbs9_port4_640MHz_seed111.pat";
    allPats[swing_1p0][freq640][5].patName = "prbs9_port5_640MHz_seed65.pat";
    allPats[swing_1p0][freq640][6].patName = "prbs9_port6_640MHz_seed17.pat";

    allPats[swing_1p0][freq640][0].txDly = 4.608e-9;
    allPats[swing_1p0][freq640][1].txDly = 2.512e-9;
    allPats[swing_1p0][freq640][2].txDly = 5.522e-9;
    allPats[swing_1p0][freq640][3].txDly = 3.776e-9;
    allPats[swing_1p0][freq640][4].txDly = 5.87e-9; 
    allPats[swing_1p0][freq640][5].txDly = 1.852e-9;
    allPats[swing_1p0][freq640][6].txDly = 1.422e-9;

    allPats[swing_1p0][freq711][0].patName = "prbs9_port0_711MHz_seed209.pat";   //port 0 TX
    allPats[swing_1p0][freq711][1].patName = "prbs9_port1_711MHz_seed179.pat";   //port 1 TX
    allPats[swing_1p0][freq711][2].patName = "prbs9_port2_711MHz_seed121.pat";   //port 2 TX
    allPats[swing_1p0][freq711][3].patName = "prbs9_port3_711MHz_seed136.pat";   //port 3 TX
    allPats[swing_1p0][freq711][4].patName = "prbs9_port4_711MHz_seed248.pat";
    allPats[swing_1p0][freq711][5].patName = "prbs9_port5_711MHz_seed40.pat";
    allPats[swing_1p0][freq711][6].patName = "prbs9_port6_711MHz_seed187.pat";

    allPats[swing_1p0][freq711][0].txDly = 8.806e-9;
    allPats[swing_1p0][freq711][1].txDly = 1.417e-9;
    allPats[swing_1p0][freq711][2].txDly = 3.36e-9; 
    allPats[swing_1p0][freq711][3].txDly = 5.47e-9; 
    allPats[swing_1p0][freq711][4].txDly = 2.385e-9;
    allPats[swing_1p0][freq711][5].txDly = 4.608e-9;
    allPats[swing_1p0][freq711][6].txDly = 8.06e-9; 

    allPats[swing_1p0][freq800][0].patName = "prbs9_port0_800MHz_seed229.pat";   //port 0 TX
    allPats[swing_1p0][freq800][1].patName = "prbs9_port1_800MHz_seed160.pat";   //port 1 TX
    allPats[swing_1p0][freq800][2].patName = "prbs9_port2_800MHz_seed30.pat";   //port 2 TX
    allPats[swing_1p0][freq800][3].patName = "prbs9_port3_800MHz_seed117.pat";   //port 3 TX
    allPats[swing_1p0][freq800][4].patName = "prbs9_port4_800MHz_seed42.pat";
    allPats[swing_1p0][freq800][5].patName = "prbs9_port5_800MHz_seed157.pat";
    allPats[swing_1p0][freq800][6].patName = "prbs9_port6_800MHz_seed110.pat";

    allPats[swing_1p0][freq800][0].txDly = 8.69e-9; 
    allPats[swing_1p0][freq800][1].txDly = 0.757e-9;
    allPats[swing_1p0][freq800][2].txDly = 1.683e-9;
    allPats[swing_1p0][freq800][3].txDly = 0.508e-9;
    allPats[swing_1p0][freq800][4].txDly = 2.431e-9;
    allPats[swing_1p0][freq800][5].txDly = 2.247e-9;
    allPats[swing_1p0][freq800][6].txDly = 2.552e-9;

    allPats[swing_1p0][freq914][0].patName = "prbs9_port0_914MHz_seed254.pat";   //port 0 TX
    allPats[swing_1p0][freq914][1].patName = "prbs9_port1_914MHz_seed225.pat";   //port 1 TX
    allPats[swing_1p0][freq914][2].patName = "prbs9_port2_914MHz_seed170.pat";   //port 2 TX
    allPats[swing_1p0][freq914][3].patName = "prbs9_port3_914MHz_seed9.pat";     //port 3 TX
    allPats[swing_1p0][freq914][4].patName = "prbs9_port4_914MHz_seed138.pat";
    allPats[swing_1p0][freq914][5].patName = "prbs9_port5_914MHz_seed222.pat";
    allPats[swing_1p0][freq914][6].patName = "prbs9_port6_914MHz_seed92.pat";

    allPats[swing_1p0][freq914][0].txDly = 5.872e-9;
    allPats[swing_1p0][freq914][1].txDly = 0.242e-9;
    allPats[swing_1p0][freq914][2].txDly = 4.196e-9;
    allPats[swing_1p0][freq914][3].txDly = 2.283e-9;
    allPats[swing_1p0][freq914][4].txDly = 1.0e-9;  
    allPats[swing_1p0][freq914][5].txDly = 5.531e-9;
    allPats[swing_1p0][freq914][6].txDly = 8.283e-9;

    allPats[swing_1p0][freq1066][0].patName = "prbs9_port0_1066MHz_seed97.pat";   //port 0 TX
    allPats[swing_1p0][freq1066][1].patName = "prbs9_port1_1066MHz_seed84.pat";   //port 1 TX
    allPats[swing_1p0][freq1066][2].patName = "prbs9_port2_1066MHz_seed204.pat";  //port 2 TX
    allPats[swing_1p0][freq1066][3].patName = "prbs9_port3_1066MHz_seed91.pat";   //port 3 TX
    allPats[swing_1p0][freq1066][4].patName = "prbs9_port4_1066MHz_seed246.pat";
    allPats[swing_1p0][freq1066][5].patName = "prbs9_port5_1066MHz_seed42.pat";
    allPats[swing_1p0][freq1066][6].patName = "prbs9_port6_1066MHz_seed86.pat";

    allPats[swing_1p0][freq1066][0].txDly = 0.652e-9;
    allPats[swing_1p0][freq1066][1].txDly = 9.532e-9;
    allPats[swing_1p0][freq1066][2].txDly = 9.023e-9;
    allPats[swing_1p0][freq1066][3].txDly = 2.414e-9;
    allPats[swing_1p0][freq1066][4].txDly = 2.522e-9;
    allPats[swing_1p0][freq1066][5].txDly = 0.109e-9;
    allPats[swing_1p0][freq1066][6].txDly = 1.531e-9;

    //=========================

    allPats[swing_1p8][freq533][0].patName = "prbs9_port0_533MHz_seed174.pat";   //port 0 TX
    allPats[swing_1p8][freq533][1].patName = "prbs9_port1_533MHz_seed222.pat";   //port 1 TX
    allPats[swing_1p8][freq533][2].patName = "prbs9_port2_533MHz_seed23.pat";   //port 2 TX
    allPats[swing_1p8][freq533][3].patName = "prbs9_port3_533MHz_seed228.pat";   //port 3 TX
    allPats[swing_1p8][freq533][4].patName = "prbs9_port4_533MHz_seed137.pat";
    allPats[swing_1p8][freq533][5].patName = "prbs9_port5_533MHz_seed28.pat";
    allPats[swing_1p8][freq533][6].patName = "prbs9_port6_533MHz_seed117.pat";

    allPats[swing_1p8][freq533][0].txDly = 4.664e-9;
    allPats[swing_1p8][freq533][1].txDly = 4.724e-9;
    allPats[swing_1p8][freq533][2].txDly = 9.353e-9;
    allPats[swing_1p8][freq533][3].txDly = 2.107e-9;
    allPats[swing_1p8][freq533][4].txDly = 9.147e-9;
    allPats[swing_1p8][freq533][5].txDly = 2.451e-9;
    allPats[swing_1p8][freq533][6].txDly = 3.819e-9;

    allPats[swing_1p8][freq582][0].patName = "prbs9_port0_582MHz_seed135.pat";   //port 0 TX
    allPats[swing_1p8][freq582][1].patName = "prbs9_port1_582MHz_seed223.pat";   //port 1 TX
    allPats[swing_1p8][freq582][2].patName = "prbs9_port2_582MHz_seed12.pat";   //port 2 TX
    allPats[swing_1p8][freq582][3].patName = "prbs9_port3_582MHz_seed234.pat";   //port 3 TX
    allPats[swing_1p8][freq582][4].patName = "prbs9_port4_582MHz_seed166.pat";
    allPats[swing_1p8][freq582][5].patName = "prbs9_port5_582MHz_seed42.pat";
    allPats[swing_1p8][freq582][6].patName = "prbs9_port6_582MHz_seed228.pat";

    allPats[swing_1p8][freq582][0].txDly = 0.175e-9;
    allPats[swing_1p8][freq582][1].txDly = 7.028e-9;
    allPats[swing_1p8][freq582][2].txDly = 9.648e-9;
    allPats[swing_1p8][freq582][3].txDly = 1.385e-9;
    allPats[swing_1p8][freq582][4].txDly = 8.958e-9;
    allPats[swing_1p8][freq582][5].txDly = 3.312e-9;
    allPats[swing_1p8][freq582][6].txDly = 7.74e-9; 

    allPats[swing_1p8][freq640][0].patName = "prbs9_port0_640MHz_seed138.pat";   //port 0 TX
    allPats[swing_1p8][freq640][1].patName = "prbs9_port1_640MHz_seed66.pat";   //port 1 TX
    allPats[swing_1p8][freq640][2].patName = "prbs9_port2_640MHz_seed18.pat";   //port 2 TX
    allPats[swing_1p8][freq640][3].patName = "prbs9_port3_640MHz_seed109.pat";   //port 3 TX
    allPats[swing_1p8][freq640][4].patName = "prbs9_port4_640MHz_seed189.pat";
    allPats[swing_1p8][freq640][5].patName = "prbs9_port5_640MHz_seed158.pat";
    allPats[swing_1p8][freq640][6].patName = "prbs9_port6_640MHz_seed198.pat";

    allPats[swing_1p8][freq640][0].txDly = 5.392e-9;
    allPats[swing_1p8][freq640][1].txDly = 8.492e-9;
    allPats[swing_1p8][freq640][2].txDly = 3.668e-9;
    allPats[swing_1p8][freq640][3].txDly = 8.979e-9;
    allPats[swing_1p8][freq640][4].txDly = 6.109e-9;
    allPats[swing_1p8][freq640][5].txDly = 3.0e-9;  
    allPats[swing_1p8][freq640][6].txDly = 1.074e-9;

    allPats[swing_1p8][freq711][0].patName = "prbs9_port0_711MHz_seed210.pat";   //port 0 TX
    allPats[swing_1p8][freq711][1].patName = "prbs9_port1_711MHz_seed94.pat";   //port 1 TX
    allPats[swing_1p8][freq711][2].patName = "prbs9_port2_711MHz_seed220.pat";   //port 2 TX
    allPats[swing_1p8][freq711][3].patName = "prbs9_port3_711MHz_seed215.pat";   //port 3 TX
    allPats[swing_1p8][freq711][4].patName = "prbs9_port4_711MHz_seed29.pat";
    allPats[swing_1p8][freq711][5].patName = "prbs9_port5_711MHz_seed6.pat";
    allPats[swing_1p8][freq711][6].patName = "prbs9_port6_711MHz_seed197.pat";

    allPats[swing_1p8][freq711][0].txDly = 7.435e-9;
    allPats[swing_1p8][freq711][1].txDly = 6.795e-9;
    allPats[swing_1p8][freq711][2].txDly = 0.534e-9;
    allPats[swing_1p8][freq711][3].txDly = 3.593e-9;
    allPats[swing_1p8][freq711][4].txDly = 0.224e-9;
    allPats[swing_1p8][freq711][5].txDly = 2.227e-9;
    allPats[swing_1p8][freq711][6].txDly = 6.609e-9;

    allPats[swing_1p8][freq800][0].patName = "prbs9_port0_800MHz_seed51.pat";   //port 0 TX
    allPats[swing_1p8][freq800][1].patName = "prbs9_port1_800MHz_seed214.pat";   //port 1 TX
    allPats[swing_1p8][freq800][2].patName = "prbs9_port2_800MHz_seed110.pat";   //port 2 TX
    allPats[swing_1p8][freq800][3].patName = "prbs9_port3_800MHz_seed237.pat";   //port 3 TX
    allPats[swing_1p8][freq800][4].patName = "prbs9_port4_800MHz_seed120.pat";
    allPats[swing_1p8][freq800][5].patName = "prbs9_port5_800MHz_seed249.pat";
    allPats[swing_1p8][freq800][6].patName = "prbs9_port6_800MHz_seed17.pat";

    allPats[swing_1p8][freq800][0].txDly = 0.616e-9;
    allPats[swing_1p8][freq800][1].txDly = 0.222e-9;
    allPats[swing_1p8][freq800][2].txDly = 6.256e-9;
    allPats[swing_1p8][freq800][3].txDly = 9.653e-9;
    allPats[swing_1p8][freq800][4].txDly = 7.996e-9;
    allPats[swing_1p8][freq800][5].txDly = 2.867e-9;
    allPats[swing_1p8][freq800][6].txDly = 5.729e-9;

    allPats[swing_1p8][freq914][0].patName = "prbs9_port0_914MHz_seed84.pat";   //port 0 TX
    allPats[swing_1p8][freq914][1].patName = "prbs9_port1_914MHz_seed139.pat";   //port 1 TX
    allPats[swing_1p8][freq914][2].patName = "prbs9_port2_914MHz_seed143.pat";   //port 2 TX
    allPats[swing_1p8][freq914][3].patName = "prbs9_port3_914MHz_seed149.pat";   //port 3 TX
    allPats[swing_1p8][freq914][4].patName = "prbs9_port4_914MHz_seed173.pat";
    allPats[swing_1p8][freq914][5].patName = "prbs9_port5_914MHz_seed39.pat";
    allPats[swing_1p8][freq914][6].patName = "prbs9_port6_914MHz_seed176.pat";

    allPats[swing_1p8][freq914][0].txDly = 6.815e-9;
    allPats[swing_1p8][freq914][1].txDly = 6.799e-9;
    allPats[swing_1p8][freq914][2].txDly = 1.355e-9;
    allPats[swing_1p8][freq914][3].txDly = 4.679e-9;
    allPats[swing_1p8][freq914][4].txDly = 4.895e-9;
    allPats[swing_1p8][freq914][5].txDly = 1.972e-9;
    allPats[swing_1p8][freq914][6].txDly = 1.157e-9;

    allPats[swing_1p8][freq1066][0].patName = "prbs9_port0_1066MHz_seed210.pat";   //port 0 TX
    allPats[swing_1p8][freq1066][1].patName = "prbs9_port1_1066MHz_seed69.pat";   //port 1 TX
    allPats[swing_1p8][freq1066][2].patName = "prbs9_port2_1066MHz_seed2.pat";   //port 2 TX
    allPats[swing_1p8][freq1066][3].patName = "prbs9_port3_1066MHz_seed122.pat";   //port 3 TX
    allPats[swing_1p8][freq1066][4].patName = "prbs9_port4_1066MHz_seed14.pat";
    allPats[swing_1p8][freq1066][5].patName = "prbs9_port5_1066MHz_seed102.pat";
    allPats[swing_1p8][freq1066][6].patName = "prbs9_port6_1066MHz_seed195.pat";

    allPats[swing_1p8][freq1066][0].txDly = 4.102e-9;
    allPats[swing_1p8][freq1066][1].txDly = 7.997e-9;
    allPats[swing_1p8][freq1066][2].txDly = 6.138e-9;
    allPats[swing_1p8][freq1066][3].txDly = 8.899e-9;
    allPats[swing_1p8][freq1066][4].txDly = 6.844e-9;
    allPats[swing_1p8][freq1066][5].txDly = 3.226e-9;
    allPats[swing_1p8][freq1066][6].txDly = 7.0e-9;  

    //=========================

    allPats[swing_3p0][freq533][0].patName = "prbs9_port0_533MHz_seed127.pat";   //port 0 TX
    allPats[swing_3p0][freq533][1].patName = "prbs9_port1_533MHz_seed139.pat";   //port 1 TX
    allPats[swing_3p0][freq533][2].patName = "prbs9_port2_533MHz_seed206.pat";   //port 2 TX
    allPats[swing_3p0][freq533][3].patName = "prbs9_port3_533MHz_seed139.pat";   //port 3 TX
    allPats[swing_3p0][freq533][4].patName = "prbs9_port4_533MHz_seed83.pat";
    allPats[swing_3p0][freq533][5].patName = "prbs9_port5_533MHz_seed43.pat";
    allPats[swing_3p0][freq533][6].patName = "prbs9_port6_533MHz_seed10.pat";

    allPats[swing_3p0][freq533][0].txDly = 2.219e-9;
    allPats[swing_3p0][freq533][1].txDly = 5.235e-9;
    allPats[swing_3p0][freq533][2].txDly = 9.646e-9;
    allPats[swing_3p0][freq533][3].txDly = 9.615e-9;
    allPats[swing_3p0][freq533][4].txDly = 9.654e-9;
    allPats[swing_3p0][freq533][5].txDly = 0.613e-9;
    allPats[swing_3p0][freq533][6].txDly = 9.628e-9;

    allPats[swing_3p0][freq582][0].patName = "prbs9_port0_582MHz_seed116.pat";   //port 0 TX
    allPats[swing_3p0][freq582][1].patName = "prbs9_port1_582MHz_seed156.pat";   //port 1 TX
    allPats[swing_3p0][freq582][2].patName = "prbs9_port2_582MHz_seed152.pat";   //port 2 TX
    allPats[swing_3p0][freq582][3].patName = "prbs9_port3_582MHz_seed211.pat";   //port 3 TX
    allPats[swing_3p0][freq582][4].patName = "prbs9_port4_582MHz_seed118.pat";
    allPats[swing_3p0][freq582][5].patName = "prbs9_port5_582MHz_seed32.pat";
    allPats[swing_3p0][freq582][6].patName = "prbs9_port6_582MHz_seed226.pat";

    allPats[swing_3p0][freq582][0].txDly = 2.506e-9;
    allPats[swing_3p0][freq582][1].txDly = 8.118e-9;
    allPats[swing_3p0][freq582][2].txDly = 3.826e-9;
    allPats[swing_3p0][freq582][3].txDly = 9.438e-9;
    allPats[swing_3p0][freq582][4].txDly = 5.265e-9;
    allPats[swing_3p0][freq582][5].txDly = 5.088e-9;
    allPats[swing_3p0][freq582][6].txDly = 3.978e-9;

    allPats[swing_3p0][freq640][0].patName = "prbs9_port0_640MHz_seed72.pat";   //port 0 TX
    allPats[swing_3p0][freq640][1].patName = "prbs9_port1_640MHz_seed29.pat";   //port 1 TX
    allPats[swing_3p0][freq640][2].patName = "prbs9_port2_640MHz_seed109.pat";   //port 2 TX
    allPats[swing_3p0][freq640][3].patName = "prbs9_port3_640MHz_seed240.pat";   //port 3 TX
    allPats[swing_3p0][freq640][4].patName = "prbs9_port4_640MHz_seed143.pat";
    allPats[swing_3p0][freq640][5].patName = "prbs9_port5_640MHz_seed240.pat";
    allPats[swing_3p0][freq640][6].patName = "prbs9_port6_640MHz_seed205.pat";

    allPats[swing_3p0][freq640][0].txDly = 4.017e-9;
    allPats[swing_3p0][freq640][1].txDly = 7.602e-9;
    allPats[swing_3p0][freq640][2].txDly = 0.563e-9;
    allPats[swing_3p0][freq640][3].txDly = 7.096e-9;
    allPats[swing_3p0][freq640][4].txDly = 5.518e-9;
    allPats[swing_3p0][freq640][5].txDly = 9.045e-9;
    allPats[swing_3p0][freq640][6].txDly = 5.359e-9;

    allPats[swing_3p0][freq711][0].patName = "prbs9_port0_711MHz_seed104.pat";   //port 0 TX
    allPats[swing_3p0][freq711][1].patName = "prbs9_port1_711MHz_seed173.pat";   //port 1 TX
    allPats[swing_3p0][freq711][2].patName = "prbs9_port2_711MHz_seed206.pat";   //port 2 TX
    allPats[swing_3p0][freq711][3].patName = "prbs9_port3_711MHz_seed68.pat";   //port 3 TX
    allPats[swing_3p0][freq711][4].patName = "prbs9_port4_711MHz_seed8.pat";
    allPats[swing_3p0][freq711][5].patName = "prbs9_port5_711MHz_seed201.pat";
    allPats[swing_3p0][freq711][6].patName = "prbs9_port6_711MHz_seed126.pat";

    allPats[swing_3p0][freq711][0].txDly = 9.641e-9;
    allPats[swing_3p0][freq711][1].txDly = 2.44e-9; 
    allPats[swing_3p0][freq711][2].txDly = 7.284e-9;
    allPats[swing_3p0][freq711][3].txDly = 0.606e-9;
    allPats[swing_3p0][freq711][4].txDly = 2.85e-9; 
    allPats[swing_3p0][freq711][5].txDly = 8.442e-9;
    allPats[swing_3p0][freq711][6].txDly = 5.685e-9;

    allPats[swing_3p0][freq800][0].patName = "prbs9_port0_800MHz_seed181.pat";   //port 0 TX
    allPats[swing_3p0][freq800][1].patName = "prbs9_port1_800MHz_seed192.pat";   //port 1 TX
    allPats[swing_3p0][freq800][2].patName = "prbs9_port2_800MHz_seed37.pat";   //port 2 TX
    allPats[swing_3p0][freq800][3].patName = "prbs9_port3_800MHz_seed244.pat";   //port 3 TX
    allPats[swing_3p0][freq800][4].patName = "prbs9_port4_800MHz_seed67.pat";
    allPats[swing_3p0][freq800][5].patName = "prbs9_port5_800MHz_seed153.pat";
    allPats[swing_3p0][freq800][6].patName = "prbs9_port6_800MHz_seed97.pat";

    allPats[swing_3p0][freq800][0].txDly = 8.451e-9;
    allPats[swing_3p0][freq800][1].txDly = 7.848e-9;
    allPats[swing_3p0][freq800][2].txDly = 7.106e-9;
    allPats[swing_3p0][freq800][3].txDly = 4.573e-9;
    allPats[swing_3p0][freq800][4].txDly = 0.737e-9;
    allPats[swing_3p0][freq800][5].txDly = 3.31e-9; 
    allPats[swing_3p0][freq800][6].txDly = 3.191e-9;

    allPats[swing_3p0][freq914][0].patName = "prbs9_port0_914MHz_seed23.pat";   //port 0 TX
    allPats[swing_3p0][freq914][1].patName = "prbs9_port1_914MHz_seed166.pat";   //port 1 TX
    allPats[swing_3p0][freq914][2].patName = "prbs9_port2_914MHz_seed106.pat";   //port 2 TX
    allPats[swing_3p0][freq914][3].patName = "prbs9_port3_914MHz_seed8.pat";   //port 3 TX
    allPats[swing_3p0][freq914][4].patName = "prbs9_port4_914MHz_seed192.pat";
    allPats[swing_3p0][freq914][5].patName = "prbs9_port5_914MHz_seed13.pat";
    allPats[swing_3p0][freq914][6].patName = "prbs9_port6_914MHz_seed211.pat";

    allPats[swing_3p0][freq914][0].txDly = 3.964e-9;
    allPats[swing_3p0][freq914][1].txDly = 4.303e-9;
    allPats[swing_3p0][freq914][2].txDly = 4.086e-9;
    allPats[swing_3p0][freq914][3].txDly = 2.921e-9;
    allPats[swing_3p0][freq914][4].txDly = 2.995e-9;
    allPats[swing_3p0][freq914][5].txDly = 6.128e-9;
    allPats[swing_3p0][freq914][6].txDly = 9.555e-9;

    allPats[swing_3p0][freq1066][0].patName = "prbs9_port0_1066MHz_seed215.pat";   //port 0 TX
    allPats[swing_3p0][freq1066][1].patName = "prbs9_port1_1066MHz_seed45.pat";   //port 1 TX
    allPats[swing_3p0][freq1066][2].patName = "prbs9_port2_1066MHz_seed115.pat";   //port 2 TX
    allPats[swing_3p0][freq1066][3].patName = "prbs9_port3_1066MHz_seed125.pat";   //port 3 TX
    allPats[swing_3p0][freq1066][4].patName = "prbs9_port4_1066MHz_seed10.pat";
    allPats[swing_3p0][freq1066][5].patName = "prbs9_port5_1066MHz_seed195.pat";
    allPats[swing_3p0][freq1066][6].patName = "prbs9_port6_1066MHz_seed200.pat";

    allPats[swing_3p0][freq1066][0].txDly = 6.33e-9; 
    allPats[swing_3p0][freq1066][1].txDly = 5.868e-9;
    allPats[swing_3p0][freq1066][2].txDly = 5.791e-9;
    allPats[swing_3p0][freq1066][3].txDly = 7.281e-9;
    allPats[swing_3p0][freq1066][4].txDly = 6.781e-9;
    allPats[swing_3p0][freq1066][5].txDly = 6.627e-9;
    allPats[swing_3p0][freq1066][6].txDly = 8.837e-9;

    //Stuff cross-reference for ports 4 - 6
    _port4RxPins[0].portNum = 6;   //4-D0 / 6-D0
    _port4RxPins[0].pinNum = 0;
    _port4RxPins[0].used = false;
    _port4RxPins[1].portNum = 6;   //4-D1 / 6-D1
    _port4RxPins[1].pinNum =  1;
    _port4RxPins[1].used = false;
    _port4RxPins[2].portNum = 6;   //4-D2 / 6-D2
    _port4RxPins[2].pinNum = 2;
    _port4RxPins[2].used = false;
    _port4RxPins[3].portNum = 6;   //4-D3 / 6-D3
    _port4RxPins[3].pinNum = 3;
    _port4RxPins[3].used = false;
    _port4RxPins[4].portNum = 6;   //4-D4 / 6-D4
    _port4RxPins[4].pinNum = 4;
    _port4RxPins[4].used = false;
    _port4RxPins[5].portNum = 6;   //4-D5 / 6-D5
    _port4RxPins[5].pinNum = 5;
    _port4RxPins[5].used = false;
    _port4RxPins[6].portNum = 5;   //4-D6 / 5-D4
    _port4RxPins[6].pinNum = 4;
    _port4RxPins[6].used = false;
    _port4RxPins[7].portNum = 5;   //4-D7 / 5-D5
    _port4RxPins[7].pinNum = 5;
    _port4RxPins[7].used = false;
    _port4RxPins[8].portNum = 5;   //4-D8 / 5-D2
    _port4RxPins[8].pinNum = 2;
    _port4RxPins[8].used = false;
    _port4RxPins[9].portNum = -1;  //4-D9 / 5-D3
    _port4RxPins[9].pinNum = -1;
    _port4RxPins[9].used = false;
    _port4RxPins[10].portNum = 5;  //4-CP / 5-D0
    _port4RxPins[10].pinNum = 0;
    _port4RxPins[10].used = false;

    _port5RxPins[0].portNum = 4;   //5-D0 / 4-CP
    _port5RxPins[0].pinNum = 10;
    _port5RxPins[0].used = false;
    _port5RxPins[1].portNum = -1;  //5-D1 / 4-CN
    _port5RxPins[1].pinNum = -1;
    _port5RxPins[1].used = false;
    _port5RxPins[2].portNum = 4;   //5-D2 / 4-D8
    _port5RxPins[2].pinNum = 8;
    _port5RxPins[2].used = false;
    _port5RxPins[3].portNum = -1;  //5-D3 / 4-D9
    _port5RxPins[3].pinNum = -1;
    _port5RxPins[3].used = false;
    _port5RxPins[4].portNum = 4;   //5-D4 / 4-D6
    _port5RxPins[4].pinNum = 6;
    _port5RxPins[4].used = false;
    _port5RxPins[5].portNum = 4;   //5-D5 / 4-D7
    _port5RxPins[5].pinNum = 7;
    _port5RxPins[5].used = false;
    _port5RxPins[6].portNum = 6;   //5-D6 / 6-D6
    _port5RxPins[6].pinNum = 6;
    _port5RxPins[6].used = false;
    _port5RxPins[7].portNum = 6;   //5-D7 / 6-D7
    _port5RxPins[7].pinNum = 7;
    _port5RxPins[7].used = false;
    //Don't use 'special' pins on ports 5 & 6 for now
    _port5RxPins[8].portNum = -1;  //6;   //5-D8 / 6-D8
    _port5RxPins[8].pinNum = -1;  //8;
    _port5RxPins[8].used = false;
    //Don't use 'special' pins on ports 5 & 6 for now
    _port5RxPins[9].portNum = -1;  //6;   //5-D9 / 6-D9
    _port5RxPins[9].pinNum = -1;  //9;
    _port5RxPins[9].used = false;
    _port5RxPins[10].portNum = 6;  //5-CP / 6-CP
    _port5RxPins[10].pinNum = 10;
    _port5RxPins[10].used = false;

    _port6RxPins[0].portNum = 4;   //6-D0 / 4-D0
    _port6RxPins[0].pinNum = 0;
    _port6RxPins[0].used = false;
    _port6RxPins[1].portNum = 4;   //6-D1 / 4-D1
    _port6RxPins[1].pinNum =  1;
    _port6RxPins[1].used = false;
    _port6RxPins[2].portNum = 4;   //6-D2 / 4-D2
    _port6RxPins[2].pinNum = 2;
    _port6RxPins[2].used = false;
    _port6RxPins[3].portNum = 4;   //6-D3 / 4-D3
    _port6RxPins[3].pinNum = 3;
    _port6RxPins[3].used = false;
    _port6RxPins[4].portNum = 4;   //6-D4 / 4-D4
    _port6RxPins[4].pinNum = 4;
    _port6RxPins[4].used = false;
    _port6RxPins[5].portNum = 4;   //6-D5 / 4-D5
    _port6RxPins[5].pinNum = 5;
    _port6RxPins[5].used = false;
    _port6RxPins[6].portNum = 5;   //6-D6 / 5-D6
    _port6RxPins[6].pinNum = 6;
    _port6RxPins[6].used = false;
    _port6RxPins[7].portNum = 5;   //6-D7 / 5-D7
    _port6RxPins[7].pinNum = 7;
    _port6RxPins[7].used = false;
    _port6RxPins[8].portNum = 5;   //6-D8 / 5-D8
    _port6RxPins[8].pinNum = 8;
    _port6RxPins[8].used = false;
    _port6RxPins[9].portNum = -1;  //6-D9 / 5-D9
    _port6RxPins[9].pinNum = -1;
    _port6RxPins[9].used = false;
    _port6RxPins[10].portNum = 7;  //6-CP / 5-CP
    _port6RxPins[10].pinNum = 10;
    _port6RxPins[10].used = false;

    freqInfo[freq533].freqName  = "533MHz ";
    freqInfo[freq533].perVal = 1.875e-9;
    freqInfo[freq582].freqName  = "582MHz ";
    freqInfo[freq582].perVal = 1.71875e-9;
    freqInfo[freq640].freqName  = "640MHz ";
    freqInfo[freq640].perVal = 1.5625e-9;
    freqInfo[freq711].freqName  = "711MHz ";
    freqInfo[freq711].perVal = 1.40625e-9;
    freqInfo[freq800].freqName  = "800MHz ";
    freqInfo[freq800].perVal = 1.25e-9;
    freqInfo[freq914].freqName  = "914MHz ";
    freqInfo[freq914].perVal = 1.09375e-9;
    freqInfo[freq1066].freqName = "1066MHz";
    freqInfo[freq1066].perVal = 0.9375e-9;


#if 0
    if (_runSinglePat)
    {
	int patNum = 0;  //__FIX_ME

	int txPort, rxPort;
	getPortNums(patNum, txPort, rxPort);

	PinML txPinsML, rxPinsML, portPinsML;
	buildPortPinGroups(iPins, portPinsML, txPinsML, txPort, rxPinsML, rxPort);

 	utl_IPinML portPins = UTL_GetInternalPinML(portPinsML);	

	_swngSelect = swing_3p0;
	setupPinLevels(portPins, txPinsML, rxPinsML, vSwingNum, DRIVE_HILO);

	if (debugPrint() & OTA_DEBUG_INFO)
	{
	    cout << "Working with single pattern file:  " << fileName2 ;
	    cout << " and sequence name:  " << sequenceName2 << endl;
	}

//	int dir = 0;
//	std::size_t tDir = fileName2.find("dir1");
//	if (tDir != -1)  //std::string::npos)
//	    dir = 1;

	_curTxT0Delay = 0;
 	utl_IPinML txPins = UTL_GetInternalPinML(txPinsML);	
 	utl_IPinML rxPins = UTL_GetInternalPinML(rxPinsML);	
	searchPattern(iPins, portPins, txPins, rxPins,
		      fileName2, sequenceName2,
		      firstPassToggle,  perPinInfoToggle,
		      EYE_WIDTH_TEST, 0);
    }
    else if (_runSingleSetup)
    {
	cout << "Testing single setup with a period of " << freqInfo[_testFreq].perVal * 1e9 << "nS (" << freqInfo[_testFreq].freqName << ")" << endl;
	reg.setResource(rsrc);
	loader-> setPeriod(hwc, freqInfo[_testFreq].perVal, 1);

	int patNum = _testPort;

	int txPort, rxPort;
	getPortNums(patNum, txPort, rxPort);

	PinML txPinsML, rxPinsML, portPinsML;
	buildPortPinGroups(iPins, portPinsML, txPinsML, txPort, rxPinsML, rxPort);

 	utl_IPinML portPins = UTL_GetInternalPinML(portPinsML);	
 	utl_IPinML txPins = UTL_GetInternalPinML(txPinsML);	
 	utl_IPinML rxPins = UTL_GetInternalPinML(rxPinsML);	

	_swngSelect = _testSwing;
	setupPinLevels(portPins, txPinsML, rxPinsML, vSwingNum, DRIVE_HILO);

	_curTxT0Delay = 0x400;  //approx 1.2nS

//	fileName2 = "/ltx/unison/dcv/patterns/mpt/TVer/" + allPats[_testSwing][_testFreq][_testPort].patName;
	fileName2 = "/ltx/unison/dcv/patterns/mpt/TVer/";
	switch (rxPort)
	{
	case 0:
	    fileName2 += "toggle_port1.pat";
	    break;
	case 1:
	    fileName2 += "toggle_port0.pat";
	    break;
	case 2:
	    fileName2 += "toggle_port3.pat";
	    break;
	case 3:
	    fileName2 += "toggle_port2.pat";
	    break;
	}
//	if (debugPrint() & OTA_DEBUG_INFO)
	{
	    cout << "Working with pattern file:  " << fileName2 ;
	    cout << " and sequence name:  " << sequenceName2 << endl;
	}

	_curTxT0Delay = 0;

	searchPattern(iPins, portPins, txPins, rxPins,
		      fileName2, sequenceName2,
		      firstPassToggle, perPinInfoToggle,
		      _testType, _testFreq);

//	setupPinLevels(portPins, txPinsML, rxPinsML);
//
//	searchPattern(iPins, portPins, txPins, rxPins,
//		      fileName2, sequenceName2,
//		      firstPassToggle, _testType, _testFreq);

	//Convert search results into time
	double fpToggle = firstPassToggle[_testFreq][rxPort].firstAllPASS * (_engineLSB_nS * 1e-9);

	if (_testType == DELAY_TEST)
	{
	    double tmpDly;
	    if (_testDelay != -1.0)
	    {
		//Test a specific delay
		tmpDly = _testDelay  / (_engineLSB_nS * 1e-9);
		cout << "TX delay = " << _testDelay << "nS" << endl;
		_curTxT0Delay = round(tmpDly);

		_rxDlySweepStart = _curTxT0Delay / 2;

		setupPinLevels(portPins, txPinsML, rxPinsML, vSwingNum, DRIVE_HILO);

		//Search with new TX delay
		searchPattern(iPins, portPins, txPins, rxPins,
			      fileName2, sequenceName2,
			      firstPassToggleDly,  perPinInfoToggle,
			      DELAY_TEST, _testFreq);

		double fpToggleDly = firstPassToggleDly[_testFreq][rxPort].firstAllPASS * (_engineLSB_nS * 1e-9);
		double measDelta = fpToggleDly - fpToggle;

		if (debugPrint() & OTA_DEBUG_DLYTEST)
		{
		    cout << "First ALL_PASS with delay @ 0 = " << dec << firstPassToggle[_testFreq][rxPort].firstAllPASS << endl; //fpToggle * 1e9 << "nS" << endl;
		    cout << "First ALL_PASS with delay @ " << dec << _testDelay* 1e9 << " = "  <<  firstPassToggleDly[_testFreq][rxPort].firstAllPASS << endl;  //fpToggleDly * 1e9 << "nS" << endl;
		    cout << "First ALL_PASS delta (toggleDly - toggle) = " << measDelta * 1e9 << "nS" << endl;
		}

		char tmpBuf[256];
		Core::Resource rxRsrc(rxPins.GetFilteredTesterBusResource());
		Core::Resource firstRxPin(rxRsrc.getFirstResourceItem());
		int tmpSlot = firstRxPin.getSlotId();
		int tmpChan = firstRxPin.getInstrRelativeId();
		snprintf(tmpBuf, sizeof(tmpBuf), "Delta from programed delay of %fnS", _testDelay * 1e9);
		GenericDlog::DLog(0, tmpSlot, tmpChan,
				  _testDelay - measDelta,
				  0, -50e-12, 50e-12,
				  DCV::DLOG_SCALE_NANO, 
				  DCV::DLOG_UNIT_SEC,
				  tmpBuf);
	    }
	    else
	    {
		//Sweep delay
		int loopCnt = 0;
		int maxDlyStep = 30;  //NOTE: 5nS max delay setting on TX_T0_OFFSET_PE and RX_T0_OFFSET_PE
		double dlyIncr = 100e-12;

		_testDelay = 500e-12;

		cout << "Testing delay settings on port " << _testPort << " at frequency " << _testFreq << " and ";
		switch(_swngSelect)
		{
		case swing_1p0:
		    cout << " 0 -> 1V swing";
		    break;
		case swing_1p8:
		    cout << " 0 -> 1.8V swing";
		    break;
		case swing_3p0:
		    cout << " 0 -> 3V swing";
		    break;
		}
		cout << endl;

		do
		{
		    tmpDly = _testDelay / (_engineLSB_nS * 1e-9);
		    _curTxT0Delay = round(tmpDly);

		    if (debugPrint() & OTA_DEBUG_DLYTEST)
		    {
			cout << "TX delay in timing engine bits = " << tmpDly << endl;
			cout << "converted TX delay = " << _curTxT0Delay << endl;
		    }

		    setupPinLevels(portPins, txPinsML, rxPinsML, _swngSelect, DRIVE_HILO);

		    //Search with new TX delay
		    searchPattern(iPins, portPins, txPins, rxPins,
				  fileName2, sequenceName2,
				  firstPassToggleDly,  perPinInfoToggle,
				  DELAY_TEST, _testFreq, true);

		    double firstPassDly = firstPassToggleDly[_testFreq][rxPort].firstAllPASS * (_engineLSB_nS * 1e-9);
		    if (debugPrint() & OTA_DEBUG_DLYTEST)
			cout << "First ALL_PASS with TXDLY @ " << tmpDly << "nS = " << firstPassDly * 1e9 << endl;

		    double fpToggleDly = firstPassToggleDly[_testFreq][rxPort].firstAllPASS * (_engineLSB_nS * 1e-9);
		    double measDelta = fpToggleDly - fpToggle;

		    if (debugPrint() & OTA_DEBUG_DLYTEST)
		    {
			cout << "First ALL_PASS with delay @ 0 = " << dec << firstPassToggle[_testFreq][rxPort].firstAllPASS << endl; //fpToggle * 1e9 << "nS" << endl;
			cout << "First ALL_PASS with delay @ " << dec << _testDelay* 1e9 << " = "  <<  firstPassToggleDly[_testFreq][rxPort].firstAllPASS << endl;  //fpToggleDly * 1e9 << "nS" << endl;
			cout << "First ALL_PASS delta (toggleDly - toggle) = " << measDelta * 1e9 << "nS" << endl;
		    }

		    char tmpBuf[256];
		    Core::Resource rxRsrc(rxPins.GetFilteredTesterBusResource());
		    Core::Resource firstRxPin(rxRsrc.getFirstResourceItem());
		    int tmpSlot = firstRxPin.getSlotId();
		    int tmpChan = firstRxPin.getInstrRelativeId();

		    if (debugPrint() & OTA_DEBUG_DLYTEST)
		    {
			snprintf(tmpBuf, sizeof(tmpBuf), "Measured delay");
			GenericDlog::DLog(10, tmpSlot, tmpChan,
					  measDelta,
					  _testDelay, _testDelay - 50e-12,  _testDelay + 50e-12,
					  DCV::DLOG_SCALE_NANO, 
					  DCV::DLOG_UNIT_SEC,
					  tmpBuf);
		    }

		    snprintf(tmpBuf, sizeof(tmpBuf), "Delta from programed delay of %fnS", _testDelay * 1e9);
		    GenericDlog::DLog(0, tmpSlot, tmpChan,
				      _testDelay - measDelta,
				      0, -50e-12, 50e-12,
				      DCV::DLOG_SCALE_NANO, 
				      DCV::DLOG_UNIT_SEC,
				      tmpBuf);

		    _testDelay += dlyIncr;

		    if (loopCnt == 0)
			_rxDlySweepStart = _curTxT0Delay / 2;
		    else
			_rxDlySweepStart =  firstPassToggleDly[_testFreq][rxPort].firstAllPASS - 100;

		    loopCnt++;
		    
		} while (loopCnt < maxDlyStep);
	    }
	}
    }  //if _runSingleSetup
#endif

    _curPatFile = "";
    PinGroupFilter filtGrp(iPins, 1);
    SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
    {
	utl_IPinML thisSlotIPinMl = ((*slotItr).second);
	_slotAllPins =  ((*slotItr).second);

	Core::Resource const allRsrc(thisSlotIPinMl.GetFilteredTesterBusResource());

	Core::Resource const allClocksRsrcs("MP1_CLOCK");
	Core::Resource const diffNegRsrcs("MP1_IODIFF_NEG"); // pins 9,11,21,23,33,35,45,47,57,59,71,83

	Core::Resource nonClockRsrcs(allRsrc);
	nonClockRsrcs -= allClocksRsrcs;

	Core::Resource clockRsrcs(allRsrc);
	clockRsrcs &= allClocksRsrcs;
	clockRsrcs -= diffNegRsrcs;

	PinML allNCPs;
	PinML allCPs;

	for (utl_IPinMLIter tempIter (thisSlotIPinMl.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
	    int portNum = rsrc.getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    int modChan = rsrc.getInstrRelativeId() % LTXC::MAX_CHANNELS_PER_PORT_MP1;
	    if (((portNum < 5) && ((modChan < 9) || (modChan == 10))) || ((portNum > 4 && (modChan < 11))))
	    {
		PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
		if (tempPinM.ValidPin())
		{
		    //		if (((portNum < 5) && (modChan < 9)) || ((portNum > 4) && (modChan < 10)))
		    //Don't support 'special' pins on ports 5 & 6 for now
		    if (((portNum < 5) && (modChan < 9)) || ((portNum > 4) && (modChan < 8)))
		    {
			allNCPs += tempPinM;
			if (debugPrint() & OTA_DEBUG_PIN_SETUP)
			    cout << "Adding non-clock channel " << rsrc.getInstrRelativeId() << endl;
		    }
		    else if (modChan == 10)
		    {
			allCPs += tempPinM;
			if (debugPrint() & OTA_DEBUG_PIN_SETUP)
			    cout << "Adding clock channel " << rsrc.getInstrRelativeId() << endl;
		    }
		}
	    }
	}

	Core::HWContext::ResourcePusher pushit(hwc, allRsrc);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());  //Set reg to current resource
	reg.write(TX_T0_OFFSET_PE, 0);  //Make sure this is 0


	if (_useFixtureCal)
	    applyLoopbackFixtureCal(thisSlotIPinMl);

	utl_IPinML allNonClockPins = UTL_GetInternalPinML(allNCPs);
	utl_IPinML allClockPins = UTL_GetInternalPinML(allCPs);
	_curFreq = -1;

	if (_verifyEyeWidthToggle)
	{
	    if (testSelect == -1)  //run all std tests
	    {
		if (testDataPins)
		{
		    measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_3p0, freq533, false, DRIVE_HILO);
		    measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_3p0, freq1066, false, DRIVE_HILO);
		    measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_400mv, freq533, false, DRIVE_HILO);
		    measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_400mv, freq1066, false, DRIVE_HILO);
		    measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_200mv, freq533, false, DRIVE_HILO);
		    measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_200mv, freq1066, false, DRIVE_HILO);
		    measItem(allNonClockPins, SKEW_MEAS_IO_TEST, swing_3p0, freq533, false, DRIVE_VTT_VIH);
		    measItem(allNonClockPins, SKEW_MEAS_IO_TEST, swing_3p0, freq533, false, DRIVE_VTT_VIL);
		}
		if (testClockPins)
		{
		    measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_3p0, freq533, true, DRIVE_HILO);
		    measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_3p0, freq1066, true, DRIVE_HILO);
		    measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_400mv, freq533, true, DRIVE_HILO);
		    measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_400mv, freq1066, true, DRIVE_HILO);
		    measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_200mv, freq533, true, DRIVE_HILO);
		    measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_200mv, freq1066, true, DRIVE_HILO);
		    measItem(allClockPins, SKEW_MEAS_IO_TEST, swing_3p0, freq533, false, DRIVE_VTT_VIH);
		    measItem(allClockPins, SKEW_MEAS_IO_TEST, swing_3p0, freq533, false, DRIVE_VTT_VIL);
		}
	    }
	    else if (testSelect == 200)
	    {
		for (_vSwingCnt = 0; _vSwingCnt < 28; _vSwingCnt++)
		{
		    _Vih = 200e-3 + (_vSwingCnt * 100e-3);
		    _Vil = 0.0;
		    _Voh = _Vtt = (_Vih - _Vil) / 2;
		    measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, -1, freq533, false, DRIVE_HILO);
		}

		testParams dumpParams;
		dumpParams.dumpRaw = true;
		dumpParams.testType = DELAY_TEST;

		for (_vSwingCnt = 0; _vSwingCnt < 28; _vSwingCnt++)
		{

		    dumpCharInfo(allNonClockPins, perVSwngPortInfo[_vSwingCnt], perVSwngPinInfo[_vSwingCnt],dumpParams );
		}
	    }
	    else
	    {
		if (testDataPins)
		{
		    switch (testSelect)
		    {
		    case 0:
			measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_3p0, freq533, false, DRIVE_HILO);
			break;
		    case 1:
			measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_3p0, freq1066, false, DRIVE_HILO);
			break;
		    case 2:
			measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_200mv, freq533, false, DRIVE_HILO);
			break;
		    case 3:
			measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_200mv, freq1066, false, DRIVE_HILO);
			break;
		    case 4:
			measItem(allNonClockPins, SKEW_MEAS_IO_TEST, swing_3p0, freq533, false, DRIVE_VTT_VIH);
			break;
		    case 5:
			measItem(allNonClockPins, SKEW_MEAS_IO_TEST, swing_3p0, freq533, false, DRIVE_VTT_VIL);
			break;
		    case 10:
			measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_1p8, freq533, false, DRIVE_HILO);
			break;
		    case 11:
			measItem(allNonClockPins, SKEW_MEAS_DRIVE_TEST, swing_1p0, freq533, false, DRIVE_HILO);
			break;
		    }
		}
		if (testClockPins)
		{
		    switch (testSelect)
		    {
		    case 0:
			measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_3p0, freq533, true, DRIVE_HILO);
			break;
		    case 1:
			measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_3p0, freq1066, true, DRIVE_HILO);
			break;
		    case 2:
			measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_200mv, freq533, true, DRIVE_HILO);
			break;
		    case 3:
			measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_200mv, freq1066, true, DRIVE_HILO);
			break;
		    case 10:
			measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_1p8, freq533, true, DRIVE_HILO);
			break;
		    case 11:
			measItem(allClockPins, SKEW_MEAS_DRIVE_TEST, swing_1p0, freq533, true, DRIVE_HILO);
			break;
		    }
		}
	    }
	}  //if _verifyEyeWidthToggle

	if (_verifyEyeWidthPRBS)
	{
	    int tFreq;
	    testParams dumpParams;
	    dumpParams.testType = EYE_WIDTH_TEST;

	    if (((testSelect >= 100) && (testSelect < 104)) || ((testSelect >= 200) && (testSelect < 204)))
	    {
		for (int pinSel = 0; pinSel < 9; pinSel++)
		{
		    PinML allSingle_PML(NULL);
//		    allSingle_PML.reset();
		    for (utl_IPinMLIter tempIter (thisSlotIPinMl.Begin()); !tempIter.End(); ++tempIter)
		    {
			//Populate rsrc from iPins
			Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
			int portNum = rsrc.getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
			int modChan = rsrc.getInstrRelativeId() % LTXC::MAX_CHANNELS_PER_PORT_MP1;

			if (portNum > 3)
			    continue;

			if (((testSelect >= 200) || (testSelect < 204)) && (modChan > 3))
			    continue;

			if (modChan == pinSel)
			{
			    PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
			    if (tempPinM.ValidPin())
			    {
				allSingle_PML += tempPinM;
				    if (debugPrint() & OTA_DEBUG_PIN_SETUP)
					cout << "Adding data channel " << rsrc.getInstrRelativeId() << endl;
			    }
			}
		    }
		    utl_IPinML allSingle = UTL_GetInternalPinML(allSingle_PML);

		    if ((testSelect >= 100) && (testSelect <200))
		    {
			switch (testSelect)
			{
			case 100:
			    measItem(allSingle, EYE_MEAS_TEST_SINGLE, swing_3p0, freq533, false, DRIVE_HILO);
			    break;
			case 101:
			    measItem(allSingle, EYE_MEAS_TEST_SINGLE, swing_3p0, freq1066, false, DRIVE_HILO);
			    break;
			case 102:
			    measItem(allSingle, EYE_MEAS_TEST_SINGLE, swing_200mv, freq533, false, DRIVE_HILO);
			    break;
			case 103:
			    measItem(allSingle, EYE_MEAS_TEST_SINGLE, swing_200mv, freq1066, false, DRIVE_HILO);
			    break;
			}
		    }
		    else if ((testSelect >= 200) && (testSelect < 600))
		    {
			if (pinSel > 0)
			    continue;

			int patNum = 0;
			if ((testSelect >= 200) && (testSelect < 300))
			    patNum = testSelect - 200;
			else if ((testSelect >= 300) && (testSelect < 400))
			    patNum = testSelect - 300;
			else if ((testSelect >= 400) && (testSelect < 500))
			    patNum = testSelect - 400;
			else if ((testSelect >= 500) && (testSelect < 600))
			    patNum = testSelect - 500;

			for (int patCnt = 0; patCnt < 8; patCnt++, patNum++)
			{
			    switch (testSelect)
			    {
			    case 200:
			    case 210:
				measItem(allSingle, EYE_MEAS_TEST_PARTIAL, swing_3p0, freq533, false, DRIVE_HILO, patNum);
				break;
			    case 300:
			    case 310:
				measItem(allSingle, EYE_MEAS_TEST_PARTIAL, swing_3p0, freq1066, false, DRIVE_HILO, patNum);
				break;
			    case 400:
			    case 410:
				measItem(allSingle, EYE_MEAS_TEST_PARTIAL, swing_200mv, freq533, false, DRIVE_HILO, patNum);
				break;
			    case 500:
			    case 510:
				measItem(allSingle, EYE_MEAS_TEST_PARTIAL, swing_200mv, freq1066, false, DRIVE_HILO, patNum);
				break;
			    }
			}
		    }
#if 0
		    measItem(allSingle, EYE_MEAS_TEST, swing_900mv, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_800mv, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_700mv, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_600mv, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_500mv, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_400mv, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_300mv, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_300mvOS, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_200mv, freq1066, false, DRIVE_HILO);
		    measItem(allSingle, EYE_MEAS_TEST, swing_200mvOS, freq1066, false, DRIVE_HILO);
#endif
		}
	    }
	    else if ((testSelect < -1) && (testSelect > -9))  //run all low-voltage char tests
	    {
		//-2 thorugh -9 runs a set of different voltage swings for a given frequency
		//-2 = 533MHz
		//-3 = 582MHz
		//.
		//.
		//-9 = 1066MHz
		tFreq = ((-testSelect) - 2);
		if (testDataPins)
		{
		    std::string fName = "/opt/ltx_nic/checker_dlog/eye_width_data_";
		    fName += freqInfo[tFreq].freqName;

		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_3p0,     tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_1p0,     tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_900mv,   tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_800mv,   tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_700mv,   tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_600mv,   tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_500mv,   tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_400mv,   tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_300mv,   tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_300mvOS, tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_200mv,   tFreq, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_200mvOS, tFreq, false, DRIVE_HILO);
		    _headerPrint = false;
		    _numCharDat = 0;
		    _datFile.open(fName);

//		    std::map<int, searchInfoFreq>::iterator portDatItr(perVSwngPortInfo.begin());
//		    std::map<int, searchInfoFreq>::iterator pinDatItr(perVSwngPinInfo.begin());
		    portDatItr = perVSwngPortInfo.begin();
		    pinDatItr = perVSwngPinInfo.begin();

		    for (; pinDatItr != perVSwngPinInfo.end(); portDatItr++, pinDatItr++)
		    {
			_swngSelect = (*portDatItr).first;
			dumpParams.testFreq = tFreq;
			dumpParams.testSwing = (*pinDatItr).first;
			dumpCharInfo(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams, true);
			_numCharDat++;
		    }

		    GenericDlog::DLogTestMessage(1, "\nStatistics across data pins -- percentage eye open\n");
		    _headerPrint = false;
		    dumpParams.statsType = statsPerPin;
		    dumpParams.testSwing = (*portDatItr).first;
		    _swngSelect = dumpParams.testSwing;
		    dumpParams.testFreq = tFreq;
		    calcStats(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);

		    portDatItr = perVSwngPortInfo.begin();
		    pinDatItr = perVSwngPinInfo.begin();

		    GenericDlog::DLogTestMessage(1, "\nStatistics per-port -- percentage eye open\n");
		    _headerPrint = false;
		    dumpParams.statsType = statsPerPort;
		    dumpParams.testSwing = (*portDatItr).first;
		    _swngSelect = dumpParams.testSwing;
		    dumpParams.testFreq = tFreq;
		    calcStats(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);

		    _datFile.close();
		}
		if (testClockPins)
		{
		    measItem(allClockPins, EYE_MEAS_TEST, swing_1p0,     tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_900mv,   tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_800mv,   tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_700mv,   tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_600mv,   tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_500mv,   tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_400mv,   tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_300mv,   tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_300mvOS, tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_200mv,   tFreq, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_200mvOS, tFreq, true, DRIVE_HILO);

		    portDatItr = perVSwngPortInfo.begin();
		    pinDatItr = perVSwngPinInfo.begin();

		    for (; pinDatItr != perVSwngPinInfo.end(); portDatItr++, pinDatItr++)
		    {
			_swngSelect = (*portDatItr).first;
			dumpParams.testFreq = tFreq;
			dumpParams.testSwing = (*pinDatItr).first;
			dumpCharInfo(allClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams, true);
			_numCharDat++;
		    }

		    GenericDlog::DLogTestMessage(1, "\nStatistics across clock pins -- percentage eye open\n");
		    _headerPrint = false;
		    dumpParams.statsType = statsPerPin;
		    dumpParams.testSwing = (*portDatItr).first;
		    _swngSelect = dumpParams.testSwing;
		    dumpParams.testFreq = tFreq;
		    calcStats(allClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);
		}
	    }
	    else if (testSelect == -1)  //run all standard tests
	    {
		if (testDataPins)
		{
 		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_3p0, freq533, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_3p0, freq1066, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_400mv, freq533, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_400mv, freq1066, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_200mv, freq533, false, DRIVE_HILO);
		    measItem(allNonClockPins, EYE_MEAS_TEST, swing_200mv, freq1066, false, DRIVE_HILO);

		    GenericDlog::DLogTestMessage(1, "\nStatistics across data pins -- percentage eye open\n");
		    _headerPrint = false;
		    dumpParams.statsType = statsPerPin;
		    dumpParams.testFreq = freq533;
		    calcStats(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);

		    dumpParams.testFreq = freq1066;
		    calcStats(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);

		    GenericDlog::DLogTestMessage(1, "\nStatistics per-port -- percentage eye open\n");
		    _headerPrint = false;
		    dumpParams.statsType = statsPerPort;
		    dumpParams.testFreq = freq533;
		    calcStats(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);

		    dumpParams.testFreq = freq1066;
		    calcStats(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);
		}

		if (testClockPins)
		{
		    measItem(allClockPins, EYE_MEAS_TEST, swing_3p0, freq533, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_3p0, freq1066, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_400mv, freq533, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_400mv, freq1066, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_200mv, freq533, true, DRIVE_HILO);
		    measItem(allClockPins, EYE_MEAS_TEST, swing_200mv, freq1066, true, DRIVE_HILO);

		    GenericDlog::DLogTestMessage(1, "Statistics across clock pinss -- percentage eye open\n");
		    _headerPrint = false;
		    dumpParams.statsType = statsPerPin;
		    dumpParams.testFreq = freq533;
		    calcStats(allClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);

		    dumpParams.testFreq = freq1066;
		    calcStats(allClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);

		}
	    }
	    else
	    {
		if (testDataPins)
		{
		    switch (testSelect)
		    {
		    case 0:
			dumpParams.testSwing = swing_3p0;
			dumpParams.testFreq = freq533;
			measItem(allNonClockPins, EYE_MEAS_TEST, swing_3p0, freq533, false, DRIVE_HILO);
			break;
		    case 1:
			dumpParams.testSwing = swing_3p0;
			dumpParams.testFreq = freq1066;
			measItem(allNonClockPins, EYE_MEAS_TEST, swing_3p0, freq1066, false, DRIVE_HILO);
			break;
		    case 2:
			dumpParams.testSwing = swing_400mv;
			dumpParams.testFreq = freq533;
			measItem(allNonClockPins, EYE_MEAS_TEST, swing_400mv, freq533, false, DRIVE_HILO);
			break;
		    case 3:
			dumpParams.testSwing = swing_400mv;
			dumpParams.testFreq = freq1066;
			measItem(allNonClockPins, EYE_MEAS_TEST, swing_400mv, freq1066, false, DRIVE_HILO);
			break;
		    case 4:
			dumpParams.testSwing = swing_200mv;
			dumpParams.testFreq = freq533;
			measItem(allNonClockPins, EYE_MEAS_TEST, swing_200mv, freq533, false, DRIVE_HILO);
			break;
		    case 5:
			dumpParams.testSwing = swing_200mv;
			dumpParams.testFreq = freq1066;
			measItem(allNonClockPins, EYE_MEAS_TEST, swing_200mv, freq1066, false, DRIVE_HILO);
			break;
		    }

		    _headerPrint = false;
		    _numCharDat = 0;
		    portDatItr = perVSwngPortInfo.begin();
		    pinDatItr = perVSwngPinInfo.begin();
		    _swngSelect = dumpParams.testSwing; //(*portDatItr).first;
		    dumpParams.statsType = statsPerPin;
		    calcStatsSingle(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);

		    dumpParams.statsType = statsPerPort;
		    calcStatsSingle(allNonClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);
		}

		if (testClockPins)
		{
		    switch (testSelect)
		    {
		    case 0:
			measItem(allClockPins, EYE_MEAS_TEST, swing_3p0, freq533, true, DRIVE_HILO);
			break;
		    case 1:
			measItem(allClockPins, EYE_MEAS_TEST, swing_3p0, freq1066, true, DRIVE_HILO);
			break;
		    case 2:
			measItem(allClockPins, EYE_MEAS_TEST, swing_400mv, freq533, true, DRIVE_HILO);
			break;
		    case 3:
			measItem(allClockPins, EYE_MEAS_TEST, swing_400mv, freq1066, true, DRIVE_HILO);
			break;
		    case 4:
			measItem(allClockPins, EYE_MEAS_TEST, swing_400mv, freq533, true, DRIVE_HILO);
			break;
		    case 5:
			measItem(allClockPins, EYE_MEAS_TEST, swing_200mv, freq1066, true, DRIVE_HILO);
			break;
		    }
		    _headerPrint = false;
		    _numCharDat = 0;
		    portDatItr = perVSwngPortInfo.begin();
		    pinDatItr = perVSwngPinInfo.begin();
		    _swngSelect = dumpParams.testSwing; //(*portDatItr).first;
		    dumpParams.statsType = statsPerPin;
		    calcStatsSingle(allClockPins, (*portDatItr).second, (*pinDatItr).second, dumpParams);
		}
	    }
	}  //if _verifyEyeWidthPRBS

	//This tests all of the delay setups specified in the timing verify doc.
	if (_verifyDelays)
	{
	    _charEyeWidth = true;
	    if (testDataPins)
	    {
		verifyDelays(allNonClockPins, false);
	    }
	    if (testClockPins)
	    {
		verifyDelays(allClockPins, true);
	    }
	}

	//This tests all of the eye setups specified in the timing verify doc.
	if (_verifyEyeWidths)
	{
	    _charEyeWidth = true;
	    if (testDataPins)
	    {
		verifyEyeWidths(allNonClockPins);
	    }
	    if (testClockPins)
	    {
		verifyEyeWidths(allClockPins);
	    }
	}
    }  //slot loop

    // The real determination of status is done in class DCVBase.  The value
    // returned here can be either pass or fail (but, not abort or incomplete).
    return (DCVAPI::DIAGSTATUS_PASS);
}

void MPT_OTA_Vrf::TaskSetup(const utl_IPinML& iPins)
{
    printf("Executing MPT_OTA_Vrf::TaskSetup\n");
}

void MPT_OTA_Vrf::TaskCleanup(const utl_IPinML& iPins)
{
    printf("Executing MPT_OTA_Vrf::TaskCleanup\n");

    // Set fixture cal values to zero (restore what was changed during timing
    // verify).
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushIt(hwc, rsrc);
    PortRsrcIter pItr(rsrc);
    for (; !pItr.atEnd(); ++pItr)  {
      LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference((*pItr).getInstrInfo(), Core::InstrCal::FIELD_CAL));
      int portNum(pItr.getInstrRelativeId());
      calData.timing.fixtureCalCache.fixtureTxPortToPort.accessElement()[portNum].setI(0);
      calData.timing.fixtureCalCache.fixtureAtxPortToPort.accessElement()[portNum].setI(0);
      calData.timing.fixtureCalCache.fixtureRxPortToPort.accessElement()[portNum].setI(0);
      calData.timing.fixtureCalCache.writeFixtureDataToHw(hwc);
    }
}
