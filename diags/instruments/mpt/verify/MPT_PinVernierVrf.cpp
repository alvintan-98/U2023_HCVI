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
//             Implementation of MPT vernier cal verification.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>
#include "instruments/mpt/verify/MPT_PinVernierVrf.h"  //class definition.

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"

#include "genericDlog.h"              // for GenericDlog::
#include "instruments/mpt/verify/MPT_Verify_TestID_Registry.h"  // for MPT_cal_Registry

#include "instruments/mpt/common/MPT_CalfileTask.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"

#include "DcvFreqCntr.h"

#include "dcvFindLib.h"

#include "instruments/mpt/common/MPT_PinVernFuncs.h"

#include "include/thread_exception.hxx"  //temporary for ResetExecution

using namespace LTXC;
using namespace DCV;  //for DLOG

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    //All of these points will me measured with:
    // Vernier = value
    // Vernier = value - 1
    //and the delta examined.
    //NOTE: Increment of 32
//    int vrfPointsSteps = { 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448, 480 };

    const int PIN_VERN_MAJOR_CARRY_TID = 0;
    const int PIN_VERN_STEP_TID = 500;

    enum selfOscMeasTypes {
	SelfOscMajorCarry = 0,
	SelfOscIncrement = 1
    };

    enum validExternInstr {
	hpFreqCntr = 0,
	tekScope = 1
    };

    int _testType = 0;

    int _vernCarryStart = 32;
    int _vernCarryStop  = 512;
    int _vernCarryIncr  = 32;

    int _vernMeasStart = 7;
    int _vernMeasStop  = 512;
    int _vernMeasIncr  = 7;

    double _LsbStepExp  = 2.5e-12;
    double _LsbStepLLim = 1.5e-12;
    double _LsbStepHLim = 3.5e-12;

    bool _useExternalInstr = false;
    int _externInstType = hpFreqCntr;

    bool _runMajorCarry = false;
    bool _runIncrement = false;
    bool _useTrueLSB = false;

    double _sampleInterval = -1;
    int _numLoops = 1;
    int _numAverages = 1;

    int _vernToTest = -1;  //Default to  ALL

    bool _useRingOsc = true;

    const signed int PIN_VERN_DEBUG1 = 0x1;
    const signed int PIN_VERN_DEBUG2 = 0x2;
    const signed int PIN_VERN_DEBUG3 = 0x4;

    const signed int PIN_VERN_DEBUG_LOG_RPTS = 0x10;
    const signed int PIN_VERN_DEBUG_SPREAD = 0x100;  //256
 
    const signed int PIN_VERN_DEBUG_RO = 0x200;  //512
 
    typedef struct
    {	
	double spread;
	double stdDev;
    } statStruct;

    DcvFreqCntr freqCounter;  // Agilent 53132A driver

    enum dcvAnswer
    {
	dcv_NONE               = 0x0000,
	dcv_YES                = 0x0002,   ///< - the User's choice was "Yes"
	dcv_OK                 = 0x0004,   ///< - the User's choice was "Ok"
	dcv_NO                 = 0x0008,   ///< - the User's choice was "No"
	dcv_CANCEL             = 0x0010    ///< - the User's choice was "Cancel"
    };

    enum dcvAnswerChoice
    {
	dcvAnswerType_OK            = 0x0004,   ///< - no choice is expected from the User (for GUI - only "Ok" button).
	dcvAnswerType_YESNO         = 0x000A,   ///< - the possible choices are "Yes" and "No".
	dcvAnswerType_OKCANCEL      = 0x0014,   ///< - the possible choices are "Ok" and "Cancel". 
	dcvAnswerType_YESNOCANCEL   = 0x001A    ///< - the possible choices are "Yes", "No" and "Cancel"
    };

    dcvAnswer _myAnswer = dcv_CANCEL;

    void read_from_tester(char* buff)
    {
	StringS s;
	try
	{
	    IO.Scan (IO.Stdin, "%s", s);
	    //     printf("input string  %s\n", (const char*) s);
	}
	catch (LTXC::Exception::ResetExecution &e)
	{
	    printf("Error seen!\n");
	};

	if (s.Length() > 255)  // parameter buff has length 256
	    strncpy(buff,(const char*)s,255);
	else    
	    strcpy (buff, (const char*)s);
    }

    dcvAnswer GetAnswer(const char* szQuestion, dcvAnswerChoice type, dcvAnswer defaultAnswer)
    {
	char buffer[256];

	printf(szQuestion);
	switch (type)
	{
	case dcvAnswerType_OK:
	    printf("\n Enter any character to continue:");
	    read_from_tester(buffer);
	    return  dcv_OK;

	case  dcvAnswerType_YESNO:
	    printf("\n Enter y for YES / n for NO:");
	    read_from_tester(buffer);

	    if (buffer != 0)
	    {
		buffer[0] = tolower(buffer[0]);

		if (strncmp(buffer,"n", 1)==0) 
		{ return dcv_NO; }

		return dcv_YES;
	    }

	    return dcv_CANCEL;

	case dcvAnswerType_OKCANCEL:
	    printf("\n Enter o for OK / c for CANCEL:");
	    read_from_tester(buffer);

	    if (buffer != 0)
	    {
		buffer[0] = tolower(buffer[0]);

		if (strncmp(buffer,"c", 1)==0)
		{ return dcv_CANCEL; }

		return dcv_OK;
	    }

	    return dcv_CANCEL;

	case dcvAnswerType_YESNOCANCEL:
	    printf("\n Enter y for YES / n for NO / c for CANCEL:");
	    read_from_tester(buffer);

	    if (buffer != 0)
	    {
		buffer[0] = tolower(buffer[0]);

		if (strncmp(buffer,"n", 1)==0)
		{ return dcv_NO; }

		if (strncmp(buffer,"c", 1)==0)
		{ return dcv_CANCEL; }

		return dcv_YES;
	    }

	    return dcv_CANCEL;
	}

	return defaultAnswer;
    }

};

MPT_PinVernierVrf::MPT_PinVernierVrf()
{
}

void MPT_PinVernierVrf::SelfOscillateMeas(const utl_IPinML& iPins, int measType)
{
    if (measType == SelfOscMajorCarry)
	GenericDlog::DLogSubtitle("Testing pin vernier major carry");
    else 
	GenericDlog::DLogSubtitle("Testing pin vernier increment");

    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);
    Core::Register &reg(hwc.getRegister());

    Core::Resource prevResource("nullResourceItem");
    Core::ResourceManager& RM(Core::ResourceManager::Reference());
    Core::Resource evenPin(RM.getNullResource());
    Core::Resource const diffNegRsrcs("MP1_IODIFF_NEG"); // pins 9,11,21,23,33,35,45,47,57,59,71,83

    std::map<int, std::map<int, std::map<int, double> > > mcDat;  //[channel][vern][measCnt]

    std::map<int, std::map<int, std::map<int, std::map<int, double> > > > incrDat;  //[channel][loop][vern][measCnt]

    std::map<int, std::map<int, statStruct> > statDat;  //[channel][vern]

    char dlogMsg[128];

    // Set RO (ring oscillator) to positive edge trigger mode.  (Done
    // once, by the caller).

//    reg.setResource(groupRsrc);
    for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr)
    {
	MPT_PinVernFuncs::setLevels(*rItr);
    }

    // For each channel
    for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr)
    {
	Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	reg.setResource(*rItr);

	// For each FD vernier
	bool firstVern = true;
	for (mptPinVerns vern = mptVernDriveFD; vern < NUM_MPT_PIN_VERNS; vern = static_cast<mptPinVerns>(vern+1))
	{
	    // Calibrate FD verniers only, skip FEA
	    if ((vern != mptVernDriveFD) && (vern != mptVernEnableFD) && (vern != mptVernCompA_FD))
	    { continue; }

	    if (debugPrint())
		printf("vern = %d, _vernToTest = %d\n", vern, _vernToTest);

	    if ((_vernToTest != -1) && (vern != _vernToTest))
	    { continue; }

	    std::string vernName = pvernRegs[vern].vernName;
	    signed int testIdBase = vern * 1000;

	    // Set up MUXs for the given vernier to use the ring oscillator.
	    // start the oscillator.
	    if (_testType < 2)
		MPT_PinVernFuncs::setupRingOscPath(hwc, vern);

	    Core::ResourceManager& RM(Core::ResourceManager::Reference());
	    Core::Resource evenPin(RM.getNullResource());
 	    Core::Resource rsrcs;

	    MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(rItr.currInstrInfo())));

//	    m_chan = rItr.getInstrRelativeId();
	    m_slot = rItr.getSlotId();
	    m_chan = rItr.getInstrRelativeId(); // chan modulo 12
//	    int portNum = m_chan  / LTXC::MAX_CHANNELS_PER_PORT_MP1; 
	    if (_useExternalInstr)
	    {
		if (firstVern)
		{
		    char tmpBuf[128];
		    if (_externInstType == hpFreqCntr)
			snprintf(tmpBuf, sizeof(tmpBuf), "Move frequency counter to slot %d, pin %d", m_slot, m_chan);
		    else
			snprintf(tmpBuf, sizeof(tmpBuf), "\n>>>>> Move scope to slot %d, pin %d <<<<<\n", m_slot, m_chan);
		    _myAnswer = GetAnswer(tmpBuf, dcvAnswerType_YESNOCANCEL, dcv_NO);
		    if (_myAnswer == dcv_CANCEL)
			break;
		    firstVern = false;
		}
		else
		    _myAnswer = dcv_YES;
	    }

//	    if (_useExternalInstr)
	    {
		if (vern == mptVernEnableFD)
		{
		    reg.write(PE_CH_DA_PATH_CTL, PE_CH_DA_PATH_CTL_HIZ_MD | PE_CH_DA_PATH_CTL_HIZ_MD_WE);
		}
		else
		{
		    // Don't enable driver when calibrating the enable vernier path.  It
		    // will be enabled dynamically.
		    MPT_PinVernFuncs::enableDriver(reg);
		}
	    }
//	    else if (vern != mptVernEnableFD)
//		MPT_PinVernFuncs::disableDriver(reg);

	    // Channels 9 & 11 of ports 0 - 4, as well as channel 11 of ports 5 - 6,
	    // don't have connections between data IN and the MPAT.  Must handle them
	    // specially.
	    // Find the Resource for special pins that do not have comparator
	    // connections to the FPGA.  This will be used in function calls to
	    // connect and disconnect the "auxilliary" signal path (through pin N-1)
	    // for these pins.
	    // That's weird:  operator &= is defined for Resource, but operator &
	    // is not.
	    rsrcs = diffNegRsrcs;
	    rsrcs &= (*rItr);
	    if (rsrcs.any())
	    {
		// Note on getRsrcNum():  while TesterBus resource numbers are
		// assigned arbitrarily, adjacent instrument pins are always assigned
		// adjacent resource numbers.
		int rsrcNum = (*rItr).getFirstResourceItem().getRsrcNum()-1;
		Core::ResourceManager& RM(Core::ResourceManager::Reference());
		Core::Resource tmpRsrc(RM.getResourceItem(rsrcNum));
		evenPin = tmpRsrc;
		MPT_PinVernFuncs::connectPinPair(vern, evenPin, *rItr);
		reg.setResource(evenPin);

		reg.setResource(*rItr);
		if (vern == mptVernEnableFD)
		{
		    MPT_PinVernFuncs::disableDriver(reg);  //disable driver force on this pin
		    reg.write(PE_CH_EN_PATH_CTL, PE_CH_EN_PATH_CTL_SEL_DIAG_EN | PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE);
		}

	    }

	    // Program vernier to minimum delay (e.g. value 0 in PE_CH_EN_DLY.EN_FD)
	    reg.write(pvernRegs[vern].vernReg, 
		      (pvernRegs[vern].vernWE | ((pvernRegs[vern].vernMask & 0) << pvernRegs[vern].vernShft)));

	    double trueLSB = 0;
	    // Enable the vernier (e.g. PE_CH_EN_PATH_CTL bitfield SEL_FD_EN)
	    switch (vern) {
	    case mptVernDriveFD:
		reg.write(PE_CH_DA_PATH_CTL,
			  (PE_CH_DA_PATH_CTL_SEL_FD_DA_WE | (1 << PE_CH_DA_PATH_CTL_SEL_FD_DA_OFFSET)));
		trueLSB = calData.timing.vernierSpan.drive.getElement()[m_chan].getD();

		break;
	    case mptVernEnableFD:
		reg.write(PE_CH_EN_PATH_CTL,
			  (PE_CH_EN_PATH_CTL_SEL_FD_EN_WE | (1 << PE_CH_EN_PATH_CTL_SEL_FD_EN_OFFSET)));
		trueLSB = calData.timing.vernierSpan.enable.getElement()[m_chan].getD();
		break;
	    case mptVernCompA_FD:
		reg.write(PE_CH_CMP_PATH_CTL,
			  (PE_CH_CMP_PATH_CTL_SEL_CA_WE | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_OFFSET)));
		trueLSB = calData.timing.vernierSpan.compare.getElement()[m_chan].getD();
		break;
	    }

 	    if (debugPrint() & PIN_VERN_DEBUG1)
		printf ("Measured %s vernier LSB = %fpS\n", vernName.c_str(), trueLSB * 1e12);

	    // If calibrating pin 9,11, etc., count the edges coming out of pin 8,
	    // 10, etc.
	    double period1 = 0.0;
	    double period2 = 0.0;
	    double startPeriod;
	    double prevPeriod;
	    int vernStart = (measType == SelfOscMajorCarry) ? _vernCarryStart : _vernMeasStart;
	    int vernStop = (measType == SelfOscMajorCarry) ? _vernCarryStop : _vernMeasStop;
	    int vernIncr = (measType == SelfOscMajorCarry) ? _vernCarryIncr : _vernMeasIncr;
	    int incrCnt = 0;


	    if (_useExternalInstr && (debugPrint() & PIN_VERN_DEBUG_RO))
	    {
		if (_myAnswer != dcv_YES)
		    continue;
		else
		{
		    reg.setResource(groupRsrc);

		    reg.write(pvernRegs[vern].vernReg, 
			      (pvernRegs[vern].vernWE | ((pvernRegs[vern].vernMask & vernStart) << pvernRegs[vern].vernShft)));

		    if (_testType < 2)
		    {
			MPT_PinVernFuncs::startRingOsc(hwc);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }
		    }

		    snprintf(dlogMsg, sizeof(dlogMsg), "<<<<DEBUG>>>>  %s vernier - verify RO is visible on paddle card channel %d", vernName.c_str(), m_chan);
		    DCV::GenericDlog::DLog(12345, m_slot, m_chan,
					   0,
					   0,
					   0,
					   0,
					   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
					   dlogMsg, 0);

		    if (_testType < 2)
		    {
			MPT_PinVernFuncs::stopRingOsc(hwc);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }
		    }
		}
	    }  //debug

	    for (int loopCnt = 0; loopCnt < _numLoops; loopCnt++)
	    {
		incrCnt = 0;
		if (_numLoops > 1)
		    printf("LOOP %d\n", loopCnt);
		for (int vernVal = vernStart; vernVal < vernStop; vernVal += vernIncr)
		{
		    reg.setResource(groupRsrc);

		    reg.write(pvernRegs[vern].vernReg, 
			      (pvernRegs[vern].vernWE | ((pvernRegs[vern].vernMask & vernVal) << pvernRegs[vern].vernShft)));

		    //printf("%s vernier set to 0x%X\n", vernName.c_str(), reg.read(pvernRegs[vern].vernReg));
		    if (_testType < 2)
		    {
			MPT_PinVernFuncs::startRingOsc(hwc);
			if (!simMode)
			{ Cosmos::MicroSecDelay::wait(1000); }
		    }

		    //Measure with vernier programed to vernVal
		    if (rsrcs.any())
		    {
			if (_useExternalInstr)
			{
			    if (_externInstType == hpFreqCntr)
				period1 = freqCounter.Per_Meas();
			    else
			    {
				char tmpBuf[128];
				snprintf(tmpBuf, sizeof(tmpBuf), "Use scope to measure delay for vernier value %d", vernVal);
//				_myAnswer = GetAnswer(tmpBuf, dcvAnswerType_YESNOCANCEL, dcv_NO);
				DCV::GenericDlog::DLog(1, m_slot, m_chan,
						       0, 0, 0, 0,
						       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
						       tmpBuf, 0);
			    }
			}
			else
			    period1 = MPT_PinVernFuncs::measAveRO_Period(evenPin, 1.0e-9, _numAverages, debugPrint());

			reg.setResource(*rItr);
		    }
		    else
		    { 
			if (_useExternalInstr)
			{
			    if (_externInstType == hpFreqCntr)
				period1 = freqCounter.Per_Meas();
			    else
			    {
				char tmpBuf[128];
				snprintf(tmpBuf, sizeof(tmpBuf), "Use scope to measure delay for vernier value %d", vernVal);
//				_myAnswer = GetAnswer(tmpBuf, dcvAnswerType_YESNOCANCEL, dcv_NO);
				DCV::GenericDlog::DLog(1, m_slot, m_chan,
						       0, 0, 0, 0,
						       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
						       tmpBuf, 0);
			    }
			}
			else
			    period1 = MPT_PinVernFuncs::measAveRO_Period(*rItr, 1.0e-9, _numAverages, debugPrint());
		    }

		    if (vernVal == vernStart)
		    {
			printf("init meas = %f  ", period1 * 1e12);
			double periodReMeas;
			if (rsrcs.any())
			{
			    if ((_useExternalInstr) &&  (_externInstType == hpFreqCntr))
				    periodReMeas = freqCounter.Per_Meas();
			    else
				periodReMeas = MPT_PinVernFuncs::measAveRO_Period(evenPin, 1.0e-9, _numAverages, debugPrint());
			    reg.setResource(*rItr);
			}
			else
			{
			    if ((_useExternalInstr) &&  (_externInstType == hpFreqCntr))
				periodReMeas = freqCounter.Per_Meas();
			    else
				periodReMeas = MPT_PinVernFuncs::measAveRO_Period(*rItr, 1.0e-9, _numAverages, debugPrint());
			}

			if (debugPrint() & PIN_VERN_DEBUG1)
			{
			    printf("remeas = %f\n", periodReMeas * 1e12);
			    printf("difference = %fpS\n", (period1 - periodReMeas) * 1e12);
			}

			if ((! _useExternalInstr) || ((_useExternalInstr) && (_externInstType == hpFreqCntr)))
			    period1 = periodReMeas;

			//Characterize spread of vernier measurements
			if (debugPrint() & PIN_VERN_DEBUG_SPREAD)
			{
			    const int NUM_MEAS = 16;  //128;
			    double totVal = 0;
			    double minVal = 1e6;
			    double maxVal = -1;
			    double aveVal;
			    printf("Checking measurement repeatability over %d samples\n", NUM_MEAS);

			    for (int measCnt = 0; measCnt < NUM_MEAS; measCnt++)
			    {
				if ((_useExternalInstr) && (_externInstType == hpFreqCntr))
				    periodReMeas = freqCounter.Per_Meas();
				else
				    periodReMeas = MPT_PinVernFuncs::measAveRO_Period(*rItr, 1.0e-9, _numAverages, debugPrint());

				if (debugPrint() & PIN_VERN_DEBUG_LOG_RPTS)
				{
				    snprintf(dlogMsg, sizeof(dlogMsg), "%s repeat measurement %d", vernName.c_str(), measCnt);
				    DCV::GenericDlog::DLog(testIdBase, m_slot, m_chan,
							   periodReMeas,
							   50e-9,
							   40e-9,
							   60e-9,
							   DCV::DLOG_SCALE_NANO, DCV::DLOG_UNIT_SEC,
							   dlogMsg, 6);
				}
				totVal += periodReMeas;
				if (periodReMeas < minVal)
				    minVal = periodReMeas;
				if (periodReMeas > maxVal)
				    maxVal = periodReMeas;
			    }  //Stability meas loop

			    aveVal = totVal / NUM_MEAS;
			    statDat[m_chan][vern].spread = maxVal - minVal;

			    printf("Channel %d\n", m_chan);
			    printf("   Spread = %fpS\n", statDat[m_chan][vern].spread * 1e12);
			    printf("   Average = %fnS\n", aveVal * 1e9);
			    printf("   Min = %fnS\n", minVal * 1e9);
			    printf("   Max = %fnS\n", maxVal * 1e9);

			}  //if PIN_VERN_DEBUG_SPREAD

			//cache starting period measurement
			startPeriod = period1;
			incrDat[m_chan][loopCnt][vern][incrCnt] = 1.2345e-12;
		    }  //if vernVal == vernStart


		    if (debugPrint() & PIN_VERN_DEBUG1)
		    {
			if (measType == SelfOscMajorCarry)
			    snprintf(dlogMsg, sizeof(dlogMsg), "%s major carry, vernier value1 = %d", vernName.c_str(), vernVal);
			else
			{
			    if (vernVal == vernStart)
			    {
				snprintf(dlogMsg, sizeof(dlogMsg), "%s increment, first measurement, vernier value = %d", vernName.c_str(), vernVal);
			    }
			    else
			    {
				snprintf(dlogMsg, sizeof(dlogMsg), "%s increment, vernier value = %d", vernName.c_str(), vernVal);
			    }
			}

			DCV::GenericDlog::DLog(testIdBase, m_slot, m_chan,
					       period1,
					       50e-9,
					       40e-9,
					       60e-9,
					       DCV::DLOG_SCALE_NANO, DCV::DLOG_UNIT_SEC,
					       dlogMsg, 4);
		    }

		    if (measType == SelfOscIncrement)
		    {
			if (_useExternalInstr && (_myAnswer == dcv_CANCEL))
			    break;

			int measCnt;
			if (vernVal == vernStart)
			{
			    measCnt = 0;
			}
			else if (vernVal > vernStart)
			{
			    if (debugPrint() & PIN_VERN_DEBUG2)
			    {
				double initDelta;
 				if (measCnt == 1)
				{
				    //log delta of first step
				    initDelta = period1 - startPeriod;
				    printf("initDelta = %f\n", initDelta * 1e12);
				}
				double totDelta = period1 - startPeriod;
				double expDelta;
				if (measCnt == 1)
				    expDelta = initDelta;
				else
				{
				    double stepLSB = (_useTrueLSB) ? (trueLSB * vernIncr) : (_LsbStepExp * vernIncr);
				    expDelta = initDelta + (stepLSB * (measCnt - 1));
				}

				snprintf(dlogMsg, sizeof(dlogMsg), "%s increment delta from vernier start value of %d, vern = %d", vernName.c_str(), vernStart, vernVal);
				DCV::GenericDlog::DLog(testIdBase + 10000, m_slot, m_chan,
						       totDelta,
						       expDelta,
						       expDelta - 10e-12,
						       expDelta + 10e-12,
						       DCV::DLOG_SCALE_PICO, DCV::DLOG_UNIT_SEC,
						       dlogMsg, 3);
			    }  //debugPrint() & PIN_VERN_DEBUG2

			    double incrDelta = period1 - prevPeriod;
			    incrDat[m_chan][loopCnt][vern][incrCnt] = incrDelta;

			    if (_useTrueLSB)
			    {
				snprintf(dlogMsg, sizeof(dlogMsg), "%s increment delta for %d -> %d vernier value, measured LSB of %fpS",
					 vernName.c_str(), vernVal - vernIncr, vernVal, trueLSB * 1e12);
				double expVal = trueLSB;
				double uLim = expVal + (expVal * 0.1);
				double lLim = expVal - (expVal * 0.1);
				DCV::GenericDlog::DLog(testIdBase, m_slot, m_chan,
						       incrDelta,
						       expVal * vernIncr,
						       uLim * vernIncr,
						       lLim * vernIncr,
						       DCV::DLOG_SCALE_PICO, DCV::DLOG_UNIT_SEC,
						       dlogMsg, 3);
			    }
			    else
			    {
				snprintf(dlogMsg, sizeof(dlogMsg), "%s increment delta for %d -> %d vernier value, nominal LSB of %fpS",
					 vernName.c_str(), vernVal - vernIncr, vernVal, _LsbStepExp * 1e12);
				DCV::GenericDlog::DLog(testIdBase, m_slot, m_chan,
						       incrDelta,
						       _LsbStepExp * vernIncr,
						       _LsbStepLLim * vernIncr,
						       _LsbStepHLim * vernIncr,
						       DCV::DLOG_SCALE_PICO, DCV::DLOG_UNIT_SEC,
						       dlogMsg, 3);
			    }
			}  //vernVal > vernStart

			measCnt++;
			prevPeriod = period1;
		    }  //measType == SelfOscIncrement
		    else if (measType == SelfOscMajorCarry)
		    {
			if (_useExternalInstr && (_myAnswer == dcv_CANCEL))
			    break;

			reg.write(pvernRegs[vern].vernReg, 
				  (pvernRegs[vern].vernWE | ((pvernRegs[vern].vernMask & (vernVal - 1)) << pvernRegs[vern].vernShft)));

			//printf("%s vernier set to 0x%X\n", vernName.c_str(), reg.read(pvernRegs[vern].vernReg));
			//Measure with vernier programed to vernVal - 1
			if (rsrcs.any())
			{
			    if (_useExternalInstr)
			    {
				if (_externInstType == hpFreqCntr)
				    period2 = freqCounter.Per_Meas();
				else
				{
				    char tmpBuf[128];
				    snprintf(tmpBuf, sizeof(tmpBuf), "Use scope to measure delay for vernier value %d", vernVal - 1);
//				    _myAnswer = GetAnswer(tmpBuf, dcvAnswerType_YESNOCANCEL, dcv_NO);
				    DCV::GenericDlog::DLog(1, m_slot, m_chan,
							   0, 0, 0, 0,
							   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
							   tmpBuf, 0);
				}
			    }
			    else
				period2 = MPT_PinVernFuncs::measAveRO_Period(evenPin, 1.0e-9, _numAverages, debugPrint());

			    reg.setResource(*rItr);  //reset resource
			}
			else
			{
			    if (_useExternalInstr)
			    {
				if (_externInstType == hpFreqCntr)
				    period2 = freqCounter.Per_Meas();
				else
				{
				    char tmpBuf[128];
				    snprintf(tmpBuf, sizeof(tmpBuf), "Use scope to measure delay for vernier value %d", vernVal - 1);
//				    _myAnswer = GetAnswer(tmpBuf, dcvAnswerType_YESNOCANCEL, dcv_NO);
				    DCV::GenericDlog::DLog(1, m_slot, m_chan,
							   0, 0, 0, 0,
							   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
							   tmpBuf, 0);
				}
			    }
			    else
				period2 = MPT_PinVernFuncs::measAveRO_Period(*rItr, 1.0e-9, _numAverages, debugPrint());
			}

			if (debugPrint() & PIN_VERN_DEBUG3)
			{
			    snprintf(dlogMsg, sizeof(dlogMsg), "%s major carry measure %d vernier value2", vernName.c_str(), vernVal - 1);
			    DCV::GenericDlog::DLog(testIdBase, m_slot, m_chan,
						   period2,
						   50e-9,
						   40e-9,
						   60e-9,
						   DCV::DLOG_SCALE_NANO, DCV::DLOG_UNIT_SEC,
						   dlogMsg, 4);
			}  //debugPrint() & PIN_VERN_DEBUG3

			if ((! _useExternalInstr) || ((_useExternalInstr) && (_externInstType == hpFreqCntr)))
			{
			    double mcDelta = period1 - period2;
			    mcDat[m_chan][vern][incrCnt] = mcDelta;
			    snprintf(dlogMsg, sizeof(dlogMsg), "%s major carry delta for %d -> %d vernier value", vernName.c_str(), vernVal, vernVal - 1);
			    DCV::GenericDlog::DLog(testIdBase, m_slot, m_chan,
						   mcDelta,
						   _LsbStepExp,
						   _LsbStepLLim,
						   _LsbStepHLim,
						   DCV::DLOG_SCALE_PICO, DCV::DLOG_UNIT_SEC,
						   dlogMsg, 3);
			}
		    }  //measType == SelfOscMajorCarry

		    if (_testType < 2)
		    {
			MPT_PinVernFuncs::stopRingOsc(hwc);
		    }
		    incrCnt++;

		    if ((_testType != 0) && (_myAnswer == dcv_CANCEL))
			break;
		}  //vern value loop

		if (_myAnswer == dcv_CANCEL)
		    break;
	    }  //loop count

	    if (_useExternalInstr)
	    {
		if (vern == mptVernEnableFD)
		{
		    reg.write(PE_CH_DA_PATH_CTL, PE_CH_DA_PATH_CTL_HIZ_MD_WE);
		}
		else
		{
		    reg.setResource(*rItr);
		    MPT_PinVernFuncs::disableDriver(reg);
		}
	    }

	    if (_myAnswer == dcv_CANCEL)
		break;
	}  //vernier loop

	if (_myAnswer == dcv_CANCEL)
	    break;
    }  //Pin iterator

//    if (_myAnswer == dcv_CANCEL)
//	return;

    typedef std::map<int, std::map<int, double> > ::iterator vernDatItr;
    typedef std::map<int, double>::iterator datItr;

    //Print out gathered data
    if (measType == SelfOscIncrement)
    {
	//std::map<int, std::map<int, statStruct> > statDat;  //[channel][vern]
	typedef std::map<int, std::map<int, statStruct> >::iterator statChanItr;
	typedef std::map<int, statStruct>::iterator statVernItr;

	printf("Increment data\n");
	bool headerPrinted = false;

	if (debugPrint() & PIN_VERN_DEBUG_SPREAD)
	{
	    for (statChanItr chanItr(statDat.begin()); chanItr != statDat.end(); chanItr++)
	    {
		int chNum = (*chanItr).first;
		for (statVernItr vernItr((*chanItr).second.begin());  vernItr != (*chanItr).second.end(); vernItr++)
		{
		    std::string vernName = pvernRegs[static_cast<mptPinVerns>((*vernItr).first)].vernName;
		    printf("CH %2d %6s measurement spread = %fpS\n", chNum, vernName.c_str(), (*vernItr).second.spread * 1e12);
		}
	    }
	}

	typedef std::map<int, std::map<int, std::map<int, std::map<int, double> > > >::iterator loopDatItr;  //[channel][loop][vern][measCnt]
	typedef std::map<int, std::map<int, std::map<int, double> > >::iterator loopItr;  //[loop][vern][measCnt]

	printf("\nDelta from previous vernier setting (in pS)\n\n");
	headerPrinted = false;
	for (loopDatItr chanItr(incrDat.begin()); chanItr != incrDat.end(); chanItr++)
	{
	    int chNum = (*chanItr).first;
	    for (loopItr lpItr((*chanItr).second.begin());  lpItr != (*chanItr).second.end(); lpItr++)
	    {
		for (vernDatItr vernItr((*lpItr).second.begin());  vernItr != (*lpItr).second.end(); vernItr++)
		{
		    if (!headerPrinted)
		    {
			printf("                 ");
			for (datItr incrItr((*vernItr).second.begin()); incrItr != (*vernItr).second.end(); incrItr++)
			{
			    if ((*incrItr).first == 0)
				continue;
			    printf("%3d       ", _vernMeasStart + ((*incrItr).first) * _vernMeasIncr);
			}
			printf("\n");
			headerPrinted = true;
		    }


		    std::string vernName = pvernRegs[static_cast<mptPinVerns>((*vernItr).first)].vernName;
		    printf("CH %2d %6s ", chNum, vernName.c_str());
		    for (datItr incrItr((*vernItr).second.begin()); incrItr != (*vernItr).second.end(); incrItr++)
		    {
			if ((*incrItr).first == 0)
			    continue;
			printf("  %8.3f", (*incrItr).second * 1e12);
		    }
		    printf("\n");
		}
	    }  //loop data
	    printf("\n");
	}
    }
    else if (measType == SelfOscMajorCarry)
    {
	printf("Major carry data\n");
	bool headerPrinted = false;

	//    std::map<int, std::map<int, std::map<int, double> > >mcDat;  //[channel][vern][measCnt]
	typedef std::map<int, std::map<int, std::map<int, double> > >::iterator chanDatItr;

	printf("\nDelta from previous vernier setting (in pS)\n\n");
	headerPrinted = false;
	for (chanDatItr chanItr(mcDat.begin()); chanItr != mcDat.end(); chanItr++)
	{
	    int chNum = (*chanItr).first;
	    for (vernDatItr vernItr((*chanItr).second.begin());  vernItr != (*chanItr).second.end(); vernItr++)
	    {
		if (!headerPrinted)
		{
		    printf("               ");
		    for (datItr mcDatItr((*vernItr).second.begin()); mcDatItr != (*vernItr).second.end(); mcDatItr++)
		    {
			int startVal =  _vernCarryStart + ((*mcDatItr).first) * _vernCarryIncr;
			printf("%3d -> %3d    ", startVal, startVal - 1);
		    }
		    printf("\n");
		    headerPrinted = true;
		}

		std::string vernName = pvernRegs[static_cast<mptPinVerns>((*vernItr).first)].vernName;
		printf("CH %2d %6s ", chNum, vernName.c_str());
		for (datItr mcDatItr((*vernItr).second.begin()); mcDatItr != (*vernItr).second.end(); mcDatItr++)
		{ printf("  %8.3f    ", (*mcDatItr).second * 1e12); }
		printf("\n");
	    }
	}
    }
}


LTXC::DCVAPI::DiagStatus MPT_PinVernierVrf::Execute(const utl_IPinML& iPins)
{
    using namespace UTL;

    //Get debug parameters
    bool tempBool;
    if (DiagSupportLib::GetCharParameter("PinVernierVrfDebug", tempBool ))
	debugEnable = (tempBool == true);
    else
	debugEnable = false;

    if (DiagSupportLib::GetCharParameter("UseRingOsct", tempBool ))
	_useRingOsc = (tempBool == true);
    else
        _useRingOsc = false;

//    if (DiagSupportLib::GetCharParameter("UseExternalCounter", tempBool ))
//	_useExternalCounter = (tempBool == true);
//    else
//	_useExternalCounter = false;

    if (DiagSupportLib::GetCharParameter("RunMajorCarry", tempBool ))
	_runMajorCarry = (tempBool == true);
    else
	_runMajorCarry = false;

    if (DiagSupportLib::GetCharParameter("RunIncrement", tempBool ))
	_runIncrement = (tempBool == true);
    else
	_runIncrement = false;

    if (DiagSupportLib::GetCharParameter("UseTrueLSB", tempBool ))
	_useTrueLSB = (tempBool == true);
    else
	_useTrueLSB = false;

    unsigned int tempUnsigned;
    if (DiagSupportLib::GetCharParameter("VrfDebugBits", tempUnsigned))
	DEBUG_BITS = tempUnsigned;
    else
	DEBUG_BITS = 0;

    int tempInt;
    if (DiagSupportLib::GetCharParameter("TestType", tempInt))
	_testType = tempInt;
    else
	_testType= -1;

    if (debugPrint())
	printf("Char param TestType = %d\n", _testType);

    if (DiagSupportLib::GetCharParameter("VernierToTest", tempInt))
	_vernToTest = tempInt;
    else
	_vernToTest = -1;

    if (debugPrint())
	printf("Char param VernierToTest = %d\n", _vernToTest);

    if (DiagSupportLib::GetCharParameter("VernCarryStart", tempInt))
	_vernCarryStart = tempInt;
    else
	_vernCarryStart = 32;

    if (DiagSupportLib::GetCharParameter("VernCarryStop", tempInt))
	_vernCarryStop = tempInt;
    else
	_vernCarryStop = 512;

    if (DiagSupportLib::GetCharParameter("VernCarryIncr", tempInt))
	_vernCarryIncr = tempInt;
    else
	_vernCarryIncr = 32;

    if (DiagSupportLib::GetCharParameter("VernMeasStart", tempInt))
	_vernMeasStart = tempInt;
    else
	_vernMeasStart = 7;

    if (DiagSupportLib::GetCharParameter("VernMeasStop", tempInt))
	_vernMeasStop = tempInt;
    else
	_vernMeasStop = 512;

    if (DiagSupportLib::GetCharParameter("VernMeasIncr", tempInt))
	_vernMeasIncr = tempInt;
    else
	_vernMeasIncr = 7;

    if (DiagSupportLib::GetCharParameter("NumberOfLoops", tempInt))
	_numLoops = tempInt;
    else
	_numLoops = 1;

    if (DiagSupportLib::GetCharParameter("NumberOfAverages", tempInt))
	_numAverages = tempInt;
    else
	_numAverages = 1;

    double tmpDouble;
    if (DiagSupportLib::GetCharParameter("SampleInterval", tmpDouble))
	_sampleInterval = tmpDouble;
    else
	_sampleInterval = -1;

    if (_sampleInterval > 0)
	MPT_PinVernFuncs::setSampleInterval(_sampleInterval);

    DiagSupportLib::GetTaskLimits("CarryLsbLimit", _LsbStepExp, _LsbStepLLim, _LsbStepHLim, 0, 0, 0);
    if (debugPrint()) 
	std::cout<<"CarryLsbLimitt exp ="<< _LsbStepExp << " _LsbStepLLim = " << _LsbStepLLim << " _LsbStepHLim = " << _LsbStepHLim << std::endl;

    GenericDlog::useRegistry(MPT_vrf_Registry);
    switch (_testType)
    {
    case 1:
	GenericDlog::DLogTestTitle("PE Vernier Verify Using Ring Osc And Freq Counter");
	break;
    case 2:
	GenericDlog::DLogTestTitle("PE Vernier Verify Using Ring Osc And Oscilloscope");
	break;
    default:
	GenericDlog::DLogTestTitle("PE Vernier Verify Using Ring Osc And MPAT");
    }

    //Populate groupRsrc from iPins
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(groupRsrc);

    if (_testType < 2)
    {
	//We need to set the rate clock to max frequency to ensure the maximum
	//sampling rate of the ring oscillator output.
	// This has a secondary effect on measurement accuracy.  Sampling is done
	// at 100 MHz, regardless of DDS freq, and the ring osc is likewise
	// independent of DDS.  However, data transport between PE and FPGA is
	// affected by the DDS freq.
	//
	// call the MP1DiagPatternLoader::setPeriod() instead of UTL DIGITAL_DIAG
	// to avoid utl_IPinML->PinML->utl_IPinML->Resource conversion.
	// OK to use MP1DiagPatternLoader since this code is for MP1 only.
	// MP1DiagPatternLoader::setPeriod() handles all the digital events registration.
	MP1SetPeriod::instance()->setCalibrationProgram(true);
	MP1DiagPatternLoader::instance()->setPeriod(hwc, 0.937500000e-9);  //Set rate clock to 1066MHz
	MP1SetPeriod::instance()->setCalibrationProgram(false);

	{
	    Core::HWContext::ResourcePusher pushit1(hwc, groupRsrc);
	    MPT_PinVernFuncs::setupRingOsc(hwc, RingOsc::RO_DELAY_36NS, RingOsc::RO_PW_10NS, RingOsc::RO_POLARITY_RISING);
	    reg.setResource(groupRsrc);
	}

	// Program sample interval in DLY_CNT_CTL.WINDOW for an approx window
	// of 5.242 msec.  If the oscillator period is 24 nsec, this will allow
	// sampling of 218,417 periods.
	unsigned windowVal = static_cast<unsigned int>(static_cast<int>(MPT_PinVernFuncs::getSampleRate() * MPT_PinVernFuncs::getSampleInterval()));
	if (_testType == 0)
	{
	    printf("sampleInterval = %f\n", MPT_PinVernFuncs::getSampleInterval());
	    printf("RO sample rate = %f, (%d)\n", MPT_PinVernFuncs::getSampleRate(), int(MPT_PinVernFuncs::getSampleRate()));
	    printf("RO count window = %d\n", windowVal);
	}

	//    reg.write(DLY_CNT_CTL, DLY_CNT_CTL_WINDOW & (static_cast<unsigned>(MPT_PinVernFuncs::getSampleRate() * MPT_PinVernFuncs::getSampleInterval()) << DLY_CNT_CTL_WINDOW_OFFSET));
	reg.write(DLY_CNT_CTL, DLY_CNT_CTL_WINDOW & (windowVal << DLY_CNT_CTL_WINDOW_OFFSET));
    }
    else
    {
    std::string tempFilePath = GetPatternFilePath("mpt","Toggle_533MHz.pat");
	MP1DiagPatternLoader::instance()->load(tempFilePath.c_str(), hwc, true);
	MP1DiagPatternLoader::instance()->start("mySeq1", hwc, 0.0, true);
	Cosmos::MicroSecDelay::wait(10000);
    }

    if (_testType > 0)
    {
	_useExternalInstr = true;

	switch (_testType)
	{
	case 1:
	    _externInstType = hpFreqCntr;
	    printf("Initializing frequency counter\n");
	    if (!freqCounter.Init())
	    {
		DCV::GenericDlog::DLog(0, 0, 0,
				       0, 0, 0, 0,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				       "ERROR in frequency counter init!", 0);

		return (DCVAPI::DIAGSTATUS_FAIL);
	    }
	    break;
	case 2:
	    _externInstType = tekScope;
	    break;
	default:
		DCV::GenericDlog::DLog(0, 0, 0,
				       0, 0, 0, 0,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
				       "Invalid test number selected!", 0);

		return (DCVAPI::DIAGSTATUS_FAIL);
	}
    }

    if (_runMajorCarry)
	SelfOscillateMeas(iPins, SelfOscMajorCarry);

//    if (_myAnswer == dcv_CANCEL)
//	return (DCVAPI::DIAGSTATUS_FAIL);

    if (_runIncrement)
	SelfOscillateMeas(iPins, SelfOscIncrement);

    // The real determination of status is done in class DCVBase.  The value
    // returned here can be either pass or fail (but, not abort or incomplete).
    return (DCVAPI::DIAGSTATUS_PASS);
}


void MPT_PinVernierVrf::TaskSetup(const utl_IPinML& iPins)
{
    printf("Executing PinVernierVrf::TaskSetup\n");
}

void MPT_PinVernierVrf::TaskCleanup(const utl_IPinML& iPins)
{
    printf("Executing PinVernierVrf::TaskCleanup\n");
    
   //Populate groupRsrc from iPins
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access
    Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);
    reg.setResource(groupRsrc);  //Set reg to current resource

    for (Core::RsrcItemIter rsrcItr(groupRsrc); !rsrcItr.atEnd(); ++rsrcItr)
//	printf("Cleaning up pin %d\n", (*rsrcItr).getInstrRelativeId());

    //Restore DA FD and FEA vernier
    reg.write(PE_CH_DA_PATH_CTL,
	      PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
	      PE_CH_DA_PATH_CTL_SEL_FD_DA  | PE_CH_DA_PATH_CTL_SEL_FD_DA_WE |
	      PE_CH_DA_PATH_CTL_SEL_FEA_DA | PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE |
	      PE_CH_DA_PATH_CTL_HIZ_MD_WE |
	      PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE);

    //Restore normal compare path and CMP FD vernier
    reg.write(PE_CH_CMP_PATH_CTL,
	      PE_CH_CMP_PATH_CTL_SEL_CA_SRC | PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE |  //Select single-ended comp
	      PE_CH_CMP_PATH_CTL_SEL_CA | PE_CH_CMP_PATH_CTL_SEL_CA_WE         |  //enable FD
	      PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE |                                  //Reset FB path
	      PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE |
	      PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE |
	      PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE);  //Select clocked comp data

    reg.write(PE_CH_RNG_OSC,
	      PE_CH_RNG_OSC_RO_ST_WE |
	      PE_CH_RNG_OSC_RO_EN_WE |
	      PE_CH_RNG_OSC_RO_WD_WE |
	      PE_CH_RNG_OSC_RO_DLY_WE);

    if (_testType == 2)
	MP1DiagPatternLoader::instance()->abort(hwc);
}
