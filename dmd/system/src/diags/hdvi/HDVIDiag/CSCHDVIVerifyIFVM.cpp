//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyIFVM.cpp
 **	DESCRIPTION:	Implementation of HDVI Force Current Measure Voltage Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 *******************************************************************************************/
/*
 * Jan 15th 2010, RGB: Changed for Write Enable bits (indicated by @@ )
*/

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIVerifyIFVM.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PhxUtils.h"

using namespace LTXC;

namespace {
#if 0
  static bool isDbgRsrc(!!getenv("HDVI_DBG_RSRC"));
#endif
}

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

#define REDUCED_VERIFY_SET  // enable to only combine 1 MV range with 1 FI range -> improve verification speed.
//#define USE_EXTERNAL_METER

//version stuff
#define __CSCHDVIVERSION "$Rev: 878 $"

extern DiagRegistry localRegistry[];

//Constructor
CSCHDVIVerifyIFVM::CSCHDVIVerifyIFVM():
	m_isQuickCheckEnabled(false),
	m_UseAgilent(false),
	m_Use20TP(false)
{
#ifdef USE_EXTERNAL_METER
	CSCHDVITaskBase::disableBoardsParallel();
#else
	CSCHDVITaskBase::enableBoardsParallel();
#endif
}

std::string CSCHDVIVerifyIFVM::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyIFVM::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyIFVM::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string CSCHDVIVerifyIFVM_QuickCheck::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyIFVM_QuickCheck::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyIFVM_QuickCheck::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIVerifyIFVM::UpdateCharParams()
{
	std::string base;
	if(m_isQuickCheckEnabled)
	{
		base = "HDVI/QUICKCHECK";
	}
	else
	{
		base = "HDVI/VERIFICATION";
	}

	m_arrLimitTable[0][0] = 0;
	m_arrLimitTable[1][0] = 0;
	m_arrLimitTable[2][0] = 0;
	if(! DiagSupportLib::GetCharParameter((base + ("/FI/IR3")).c_str(), m_arrLimitTable[3][0]))
	{
		m_arrLimitTable[3][0] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/FI/IR4")).c_str(), m_arrLimitTable[4][0]))
	{
		m_arrLimitTable[4][0] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/FI/IR5")).c_str(), m_arrLimitTable[5][0]))
	{
		m_arrLimitTable[5][0] = 0.0050;
	}

	if(! DiagSupportLib::GetCharParameter((base + ("/MV/VR0")).c_str(), m_arrLimitTable[0][1]))
	{
		m_arrLimitTable[0][1] = 0.0018;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/MV/VR1")).c_str(), m_arrLimitTable[1][1]))
	{
		m_arrLimitTable[1][1] = 0.0018;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/MV/VR2")).c_str(), m_arrLimitTable[2][1]))
	{
		m_arrLimitTable[2][1] = 0.0036;
	}
	m_arrLimitTable[3][1] = 0;
	m_arrLimitTable[4][1] = 0;
	m_arrLimitTable[5][1] = 0;

	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FIMV/Use20TP", m_Use20TP))
	{
		m_Use20TP = false;
	}
}

void CSCHDVIVerifyIFVM::registerTask()
{
}

bool CSCHDVIVerifyIFVM::test()
{
	bool bPassFail = keTR_PASSED;
	bool bGetFailed = false;
	vector<double> iranges;
	vector<double> vranges;
	unsigned int iIRangeCounter,iVRangeCounter;
	int iCurrentChannel;
	int FirstRange = 0;
	const char *testName;

	if(m_isQuickCheckEnabled)
	{
		testName = "IFVM Verification";
	}
	else
	{
		testName = "IFVM Factory Verification";
	}

	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	if(!HWREV_3_OR_NEWER)
	{
		FirstRange = 3;
	}

	UpdateCharParams();  //Stuff limit structure

	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);

	if((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "No slot information provided.");
		setAbort();
		return keTR_ABORTED;
	}

	// check if a dib is present
	if(isDIBPresent()==true)
	{
		// dib is present -> abort
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI IFVM Verification is only possible without DIB.");
		setAbort();
		return keTR_ABORTED;
	}

	// init calibration meter
	if(!m_isQuickCheckEnabled)
	{
#ifdef USE_EXTERNAL_METER
		m_meter = getDMM();   // initialize cal-meter

		if (m_meter)
		{
			m_UseAgilent=true;
		}
		else
		{
			m_UseAgilent=false;
		}
#else
		m_UseAgilent=false;
		m_meter = NULL;
#endif
	}
	else
	{
		m_meter = NULL;
		m_UseAgilent=false;
	}

	// reset whole hdvi board
	selectAllChannels();	// select all channels
	// reset channels
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	// configure agilent meter for measuring voltages.
	if(m_UseAgilent)
	{
		//m_meter->reset();
		if(m_meter)
		{
			m_meter->confVoltRng(A3458A_tenVolt, 1);    // configure as voltage -> line now only available for reference purpose.
			m_meter->setNPLC(A3458A_Volt,1);
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
	}

	if(m_isQuickCheckEnabled)
	{
		bPassFail = ReadResistorValues();	// read from board flash memory
	}

	//Check if resistor values are valid
	for (int iBoard=0; iBoard<boardCount();iBoard++)
	{
		setBoardActive(iBoard);
		if (getResistorValuesValid(slot())==false)
		{
			char szBuf[MaxLen];
			bGetFailed = true;
			sprintf(szBuf, "Resistor values for slot:%d not available",slot());
			m_dlog->DLogTestMessage(1, szBuf);
		}
	}
	if (bGetFailed)
	{
		return keTR_ABORTED;
	}

	// connect load to calbus
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));

	FOR_EACH_SEL_CH(iCurrentChannel)
	{
		inst()->getAvailableVRanges(sig(),vranges);
		for ( iVRangeCounter = 0 ; iVRangeCounter < vranges.size() ; iVRangeCounter++)
		{
			if(vranges.size() > 3)
			{
				// VRanges added?
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "To many VRanges! VRanges Added?");
				setAbort();
				return 0;
			}

			inst()->getAvailableIRanges(sig(),iranges);

			if(iranges.size() > 6)
			{
				// IRanges added?
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "To many IRanges! IRanges Added?");
				setAbort();
				return 0;
			}

			for ( iIRangeCounter = FirstRange ; iIRangeCounter < iranges.size() ; iIRangeCounter++)
			{


#ifdef REDUCED_VERIFY_SET
				if(((iranges.at(iIRangeCounter)==0.008)&&(vranges.at(iVRangeCounter)==1.8))||
					((iranges.at(iIRangeCounter)==0.128)&&(vranges.at(iVRangeCounter)==3.6))||
					((iranges.at(iIRangeCounter)==0.256)&&(vranges.at(iVRangeCounter)==7.0)))
#else
				if(iranges.at(iIRangeCounter)>=0.008)
#endif
				{
					// now verify FVMI over the full FV swing
					bPassFail = VerifyIFVM(iCurrentChannel,
											iranges[iIRangeCounter],
											0,
											vranges[iVRangeCounter],
											0,
											true,
											m_arrLimitTable[iIRangeCounter][0],
											m_arrLimitTable[iVRangeCounter][1]);


					// check if user aborts checker.
					bool reset_pushed = DiagSupportLib::DiagUserReset();
					if (reset_pushed)
					{

						//setFail();
						if(m_meter !=0)
						{
							// remove connection with meter
							//delete m_meter;
							m_meter=0;
						}
						inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));

						setAbort();
						string str = static_cast<string>(DiagSupportLib::GetExternalName());
						str += " Interrupted by User";
						m_dlog->DLogTestMessage(1,  str.c_str());

						return bPassFail;  //return UDS::RESET;
					}
				}
			}
		}
	}
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));

	if(m_meter !=0)
	{
		// remove connection with meter
		//delete m_meter;
		m_meter=0;
	}

	// below the stuff of the dummy checker. Will be removed in future.

	// All measurements have been done
	// Decide what to return Pass or Fail and...

	return bPassFail;
}

bool CSCHDVIVerifyIFVM::VerifyIFVM(int iChannel,
									double FiRange,
									signed int FiTestNumber,
									double MvRange,
									signed int MvTestNumber,
									bool ForceIsMaster,
									double dblFILimit,
									double dblMVLimit)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints, iResistorBankSize, iUsedBankResistor;
	double dblForceStep,dblForceValue,dblMeasureValue,dblRefValue;
	double dblAccuracy, dblFiExpected;
	const int iAvgCount = 128;
	bool NoCurrentCheck = false;
	bool NoVoltageCheck = false;
	char szBuf[MaxLen];
	bool reset_pushed;
	csc::UINT32 samplecount;
	signed int subtestnrFI, subtestnrMV;

	// init checker.
	iResistorBankSize = 7;
	if(m_isQuickCheckEnabled)
	{
		iMaxPoints = 4;
	}
	else
	{
		if(m_Use20TP)
		{
			iMaxPoints = 20;
		}
		else
		{
			iMaxPoints = 10;
		}
	}
	dblForceStep = (FiRange*2.0)/iMaxPoints;

	setChannel(iChannel);
	double dblForceMaxRangeError = dblFILimit;
	double dblForceMaxValueError = dblFILimit;

	double dblMeasureMaxRangeError = dblMVLimit;

	if ((MvRange==1.8) && (FiRange==0.256))   // more space due to instability of this combination
	{
		dblMeasureMaxRangeError = 0.001;
	}

	if(ForceIsMaster)
	{
		// we want to check the whole force current range, so we look if we can find a fitting resistor regarding the MV voltage range
		iUsedBankResistor = 0;
		while(iUsedBankResistor<iResistorBankSize)
		{
			if(((FiRange * FiRange * getResistorValue(slot(),iUsedBankResistor)) < 0.275 )&&( (FiRange * getResistorValue(slot(),iUsedBankResistor)) < MvRange))
			{
				break; // we found working combination.
			}
			else
			{
				iUsedBankResistor++;
			}
		}

		if(iUsedBankResistor>=iResistorBankSize)       // no resistor combination possible -> we only do a FI check without MV.
		{
		   NoVoltageCheck = true;
		}
	}
	else
	{
		// we want to check the whole voltage range, so we look if we can find a fitting resistor regarding the FI current range.
		while(iUsedBankResistor<iResistorBankSize)
		{
			if(((FiRange * FiRange *getResistorValue(slot(),iUsedBankResistor)) < 0.275 )&&( FiRange < (MvRange/getResistorValue(slot(),iUsedBankResistor)) ) )
			{
				break; // we found working combination.
			}
			else
			{
				iUsedBankResistor++;
			}
		}

		if(iUsedBankResistor>=iResistorBankSize)       // no resistor combination possible
		{
			NoCurrentCheck = true;	// this is a special situation because we cannot verify Voltage only.
		}
	}

	if(NoCurrentCheck == true)
	{
		// we must return, because this is a non-working combination. (TODO: verify!!)
		return bPassFail;
	}


	// configure agilent meter for measuring voltages.
	if(m_UseAgilent && m_meter)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 1);    // configure as voltage -> line now only available for reference purpose.
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5); // was 50

	// connect load to calbus
	if(m_UseAgilent)
	{
		// connect calbus to hdvi
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
		inst()->connectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]));      // only connect when current is checked.
	}
	else
	{
		inst()->connectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]| CALLOAD_AD_Hi));
	}

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);

	// set Measure Voltage range.
	inst()->setVLimitHi(sig(),MvRange,MvRange);
	inst()->setVLimitLo(sig(),-MvRange,MvRange);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	// double lowlevel connections to connect jupiter to calbus.
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x380);   // set monitor feedback to ext sense.

	if ((MvRange==1.8)&&(FiRange==0.256))   // more space due to instability of this combination
	{
		WRITE(REG_MEAS_UNIT,0x38);  // connect CapA and CapB to stabilize current measurement
	}

	if(FiRange <= 0.008)
	{
		WRITE(REG_MEAS_UNIT,0x37);   // set monitor feedback to ext sense -> feeds MV;connect capB.
	}
	else
	{
		WRITE(REG_MEAS_UNIT,0x7);   // set monitor feedback to ext sense
	}

	int extra_point = 0;
	if(FiRange == VIS_IRANGE_8mA)
	{
		extra_point = 2;
	}
	
	for(iMeasPoint=0;iMeasPoint<=(iMaxPoints+extra_point);iMeasPoint++)
	{
		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), samplecount);
		if (samplecount > 0)
		{
			inst()->acquire(sig());
		}

		// set to IFVM mode,
		inst()->setForceMode(sig(),IFVM);

		if(iMeasPoint<=iMaxPoints)
		{
			dblForceValue = (dblForceStep*iMeasPoint)-FiRange;
		}
		else
		{
			if(iMeasPoint == (1+iMaxPoints))
			{
				dblForceValue = -1 * IR3_SPEC_CHANGE_VALUE;
			}
			else if(iMeasPoint == (2+iMaxPoints))
			{
				dblForceValue = IR3_SPEC_CHANGE_VALUE;
			}
			else
			{
				continue;
			}
		}
			
		if (dblForceValue < -FiRange)
		{
			dblForceValue = -FiRange;
		}
		if (dblForceValue > FiRange)
		{
			dblForceValue = FiRange;
		}

		// force meter to the right connection
		inst()->setIForce(sig(),FiRange,dblForceValue);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 150); //This delay is mostly implemented to cool down

		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5); //was 50

		// read voltage drop over resistor
		if(m_UseAgilent && m_meter)
		{
			m_meter->readMeter(dblRefValue);
		}
		else
		{
			// Do measurement on Calbus so switch temp to Calbus
			WRITE(CSCHDVI_VIS_Measurement_Config, 0x4000);             // measure on CALbus
			waitForHdviReady();

			inst()->startMeasure(sig());
			waitForHdviReady();

			WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);             // measure on Single ended
			waitForHdviReady();
		}

		// read current into dblMeasureValue
		inst()->startMeasure(sig());
		waitForHdviReady();

		// set to VFVM mode to avoid VClamps
		inst()->setForceMode(sig(),VFVM);
		// gate off
		inst()->turnOff(sig());

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
		dblFiExpected = dblForceValue;

		if(FiRange == VIS_IRANGE_15uA)
		{
			subtestnrFI = iMeasPoint;
		}
		else if(FiRange == VIS_IRANGE_125uA)
		{
			subtestnrFI = TN_RANGE_OFFSET + iMeasPoint;
		}
		else if(FiRange == VIS_IRANGE_1mA)
		{
			subtestnrFI = 2 * TN_RANGE_OFFSET + iMeasPoint;
		}
		else if(FiRange == VIS_IRANGE_8mA)
		{
			subtestnrFI = 3 * TN_RANGE_OFFSET + iMeasPoint;
		}
		else if(FiRange == VIS_IRANGE_128mA)
		{
			subtestnrFI = 4 * TN_RANGE_OFFSET + iMeasPoint;
		}
		else
		{
			subtestnrFI = 5 * TN_RANGE_OFFSET + iMeasPoint;
		}

		// if we are only doing 10tp make sure the testnumber stays lined up with the 20tp variant
		if(!m_Use20TP  && !m_isQuickCheckEnabled)
		{
			subtestnrFI += iMeasPoint;
		}

		if(MvRange == 1.8)
		{
			subtestnrFI += 0;
		}
		else if(MvRange == 3.6)
		{
			subtestnrFI += TN_SUBTESTNR_OFFSET;
		}
		else
		{
			subtestnrFI += 2 * TN_SUBTESTNR_OFFSET;
		}

		subtestnrMV = subtestnrFI + (10 * TN_SUBTESTNR_OFFSET);

		inst()->getCapturedSampleCount(sig(), samplecount);
		if(m_UseAgilent)
		{
			if (Core::TesterBusIf().isSimMode())
				samplecount = 1;
                        
			if (1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
		}
		else
		{
			if (Core::TesterBusIf().isSimMode())
				samplecount = 2;

			if(2 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
		}

		inst()->acquire(sig());
		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			inst()->getCapturedDataBySite(sig(), iBoard, results);
			double const resistor(getResistorValue(slot(),iUsedBankResistor));
			if (m_UseAgilent)
			{
				if (Core::TesterBusIf().isSimMode())
					results.push_back(dblFiExpected * resistor);

				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}

				//External meter measurement so only one from capture
				dblMeasureValue = results[0];
			}
			else
			{
				
				if (Core::TesterBusIf().isSimMode()) {
					results.push_back(dblFiExpected * resistor);
					double const dblResistorIdealVal(dblExpectedResistorValue[iUsedBankResistor] + dblExpectedSwitchResistance);
					results.push_back(dblFiExpected * dblResistorIdealVal);
				}

				if(2 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}
				//2 measurements available from capture
				dblRefValue = results[0];
				dblMeasureValue = results[1];
			}

			if((FiRange == VIS_IRANGE_8mA) && (IR3_SPEC_CHANGE_VALUE < fabs(dblFiExpected)))
			{
				dblAccuracy = (FiRange * dblForceMaxRangeError * 2.0 + fabs(dblFiExpected) * dblForceMaxValueError) * getLimitSpec();
			}
			else
			{
				dblAccuracy = (FiRange * dblForceMaxRangeError + fabs(dblFiExpected) * dblForceMaxValueError) * getLimitSpec();
			}

			sprintf(szBuf," FI %g",FiRange);
#if 0
			if (isDbgRsrc)
				std::cout << "Call ReportMsrmntResultOSI dbg1" << std::endl;
#endif
			int ret = ReportMsrmntResultOSI(
								getTestID( (int)subtestnrFI),
								getCurrentTaskName(),
								U_A,//dblFiExpected,
								dblFiExpected-dblAccuracy,
								dblRefValue/getResistorValue(slot(),iUsedBankResistor),
								dblFiExpected+dblAccuracy,
								szBuf);

			if(ret == keTR_FAILED)
			{
				setFail();
				bPassFail = keTR_FAILED;
			}
			if (m_iAction == keCMD_REPEAT_MEASUREMENT)
			{
				 m_dlog->DLogTestMessage(1, "Repeating the measurement");
				 --iMeasPoint;
				 continue;
			}

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return keTR_FAILED;  //return UDS::RESET;
			}

			// b.  compare (dblMeasureValue*dblResistorBankValues[iUsedBankResistor]) with dblRefValue -> is MV within accuracy?

			if(!NoVoltageCheck)
			{
				//Factor in switch resistance into ideal resistor value
				double dblResistorIdealVal = dblExpectedResistorValue[iUsedBankResistor] + dblExpectedSwitchResistance;

				//Ideal expected MV value
				double dblMvExpected = dblFiExpected * dblResistorIdealVal;

				//Get difference between ideal voltage and voltage measured by the DMM
				double dblMvDelta = dblMvExpected - dblRefValue;

				//Apply the above difference to our voltage measured by the HDVI
				if (!Core::TesterBusIf().isSimMode())
					dblMeasureValue += dblMvDelta;

				dblAccuracy = dblMeasureMaxRangeError * getLimitSpec();

				sprintf(szBuf," MV %g",MvRange);
#if 0
				if (isDbgRsrc)
					std::cout << "Call ReportMsrmntResultOSI dbg2" << std::endl;
#endif
				int ret = ReportMsrmntResultOSI(
									getTestID( (int)subtestnrMV),
									getCurrentTaskName(),
									U_V,//dblRefValue,
									dblMvExpected - dblAccuracy,
									dblMeasureValue, //Adjusted voltage measured by HDVI
									dblMvExpected + dblAccuracy,
									szBuf);

				if(ret == keTR_FAILED)
				{
					setFail();
					bPassFail = keTR_FAILED;
				}

				if (m_iAction == keCMD_REPEAT_MEASUREMENT)
				{
					 m_dlog->DLogTestMessage(1, "Repeating the measurement");
					 --iMeasPoint;
					 continue;
				}

				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed)
				{
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return keTR_FAILED;  //return UDS::RESET;
				}
			}
		}
		// next point.
	}

	inst()->setIForce(sig(),FiRange,0.0);
	// disconnect output from calbus
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect EF_FB and dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x200);   // reset monitor feedback to ext sense.
	WRITE(REG_MEAS_UNIT,0x24);   // reset monitor feedback and reset capA and CapB connections.

	// disconnect calbus to hdvi
	if (m_UseAgilent)
	{
		inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
	}
	// disconnect load to calbus
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]| CALLOAD_AD_Hi));      // only connect when current is checked.
	// reset this channel
	return bPassFail;
}
