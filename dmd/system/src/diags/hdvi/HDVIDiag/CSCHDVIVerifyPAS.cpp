//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

/*
 * Jan 15th 2010, RGB: Changed for Write Enable bits (indicated by @@ )
*/

#include <string>
#include "CSCHDVIVerifyPAS.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PhxUtils.h"  //For PhxUtils class

using namespace LTXC;

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)


//version stuff
#define __CSCHDVIVERSION "$Rev: 948 $"

extern DiagRegistry localRegistry[];

CSCHDVIVerifyPAS::CSCHDVIVerifyPAS() :
	m_isQuickCheckEnabled(false),
	m_UseAgilent(false),
	m_Use20TP(false)
{
}

std::string CSCHDVIVerifyPAS::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyPAS::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyPAS::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string CSCHDVIVerifyPAS_QuickCheck::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyPAS_QuickCheck::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyPAS_QuickCheck::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIVerifyPAS::UpdateCharParams()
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

	if(! DiagSupportLib::GetCharParameter((base + ("/PAS/3V")).c_str(), m_arrLimitTable[0][0]))
	{
		m_arrLimitTable[0][0] = 0.0003;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/PAS/6V")).c_str(), m_arrLimitTable[1][0]))
	{
		m_arrLimitTable[1][0] = 0.0004;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/PAS_BASELINE/3V")).c_str(), m_arrLimitTable[0][1]))
	{
		m_arrLimitTable[0][1] = 0.0002;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/PAS_BASELINE/6V")).c_str(), m_arrLimitTable[1][1]))
	{
		m_arrLimitTable[1][1] = 0.0003;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/PAS_BASELINE/Use20TP")).c_str(), m_Use20TP))
	{
		m_Use20TP = false;
	}
}

bool CSCHDVIVerifyPAS::test()
{
	bool bPassFail = keTR_PASSED;
	//bool UseAgilent=false;
	int iCurrentChannel;
	vector<double> iranges;
	vector<double> vranges;
	unsigned int iVRangeCounter;
#ifdef PAS_DIRECT
	signed int iStartTestNumber;
#endif //PAS_DIRECT
	bool reset_pushed;
	const char *testName;
	bool lowerAcc = false;

	if(m_isQuickCheckEnabled)
	{
		testName = "PAS Verification";
	}
	else
	{
		testName = "PAS Factory Verification";
	}

	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	UpdateCharParams();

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

	// init calibration meter
	if(!m_isQuickCheckEnabled)
	{
		m_meter = getDMM();   // initialize cal-meter
		if(m_meter == 0)
		{
			LogMessage("No Agilent Available", keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);
			setAbort();
			return keTR_ABORTED;
		}

		if(getDMM()->getDMMInstanceName() != "HP3458A")
		{ // if the 3458 is not used, assume the 34401 DMM with lower accuracy
			lowerAcc = true;
		}

		if (m_meter)
		{
			//UseAgilent=true;
			// configure agilent meter for measuring voltages.
			//m_meter->reset();
			m_meter->confVoltRng(A3458A_tenVolt, 1);    // configure as voltage -> line now only available for reference purpose.
			m_meter->setNPLC(A3458A_Volt, 1);
			PhxUtils::DmdBus_waitMilliSecDly(slot(),1000);
		}
		else
		{
			//UseAgilent=false;
		}
	}
	else
	{
		m_meter = NULL;
		m_UseAgilent=false;
	}

#ifdef PAS_DIRECT
	//*******************************************************************************************************
	//** Measure the PAS signal that is comming directly out of the PAS
	//*******************************************************************************************************
	if(!m_isQuickCheckEnabled)
	{
		// Connect the PAS to the DMM
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE || CALRELAY_GUARD)); // close K1J and K3J
		WRITE(CSCHDVI_IC_CALLoad, 0x0040);          // Close K6CA (AD_HI).

		for (iCurrentChannel=0; iCurrentChannel<2; iCurrentChannel++)
		{
			if (iCurrentChannel==0)
			{
				WRITE(CSCHDVI_IC_GangRelays, 0x0200);   // EVEN PAS
			}
			else
			{
				WRITE(CSCHDVI_IC_GangRelays, 0x0400);   // Odd PAS
			}

			setChannel(iCurrentChannel);
			inst()->setGroupMode(sig(),HDVI_PAS);
			inst()->getAvailableVRanges(sig(),vranges);
			for (iVRangeCounter = 0 ; iVRangeCounter < vranges.size(); iVRangeCounter++)
			{
				iStartTestNumber = 1000000 * iCurrentChannel + 100000 * iVRangeCounter;//(1000  * iCurrentChannel) + (iVRangeCounter*100);
				// check while Fv is master (whole range of FV is checked)
				bPassFail = VerifyPASDirect(iCurrentChannel,vranges.at(iVRangeCounter),iStartTestNumber);

				// check if user aborts checke    // connect jupiter to calbus
				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed)
				{
					setAbort();
					//setFail();
					if(m_meter !=0)
					{
						// remove connection with meter
						// delete m_meter;
						m_meter=0;
					}
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return bPassFail;  //return UDS::RESET;
				}
			}
		}

		WRITE(CSCHDVI_IC_CALLoad, 0x0000);          //Open All
		WRITE(CSCHDVI_IC_GangRelays, 0x0000);       //Disconnect the pAS from the Calbus
		//Restore Caltables for the CTO
		WRITE(CSCHDVI_PAS_I2C_PageAddress, 0x1);    //Load Cal-Tables from EEPROM
		PhxUtils::DmdBus_waitMilliSecDly(slot(),1000);
	}
#endif //PAS_DIRECT

	//*******************************************************************************************************
	//** Measure the PAS signal that is comming thru the ByPass Buffer
	//*******************************************************************************************************

	// connect Agilent to the Calbus
	if(!m_isQuickCheckEnabled)
	{
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
	}

	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));    //Close Relais

	selectAllChannels();
	inst()->setGroupMode(sig(),HDVI_PAS);
	inst()->turnOn(sig());

	WRITE(REG_FORCE_SENSE_CONN, 0xC000);	// Connect DGS to Ext_GND
	WRITE(REG_MEAS_UNIT, 0xC5); 			// set pas sense to forceB because there is no DIB
	PhxUtils::DmdBus_waitMilliSecDly(slot(),2000);

	for(iCurrentChannel = firstChannel(); iCurrentChannel <= lastChannel();iCurrentChannel++)
	{
		setChannel(iCurrentChannel);

		inst()->getAvailableVRanges(sig(),vranges);
		if(vranges.size() > 2)
		{
			// VRanges added?
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "To many VRanges! VRanges Added?");
			setAbort();
			return 0;
		}
		for ( iVRangeCounter = 0; iVRangeCounter < vranges.size(); iVRangeCounter++)
		{
			// check while Fv is master (whole range of FV is checked)
			if(lowerAcc)
			{ // fixed limits for the lower accuacy measurements
				if(0 == iVRangeCounter)
				{	// set accuracy to 34401A spec for the 3V range (300uV + 150uV = 450uV)
					bPassFail = VerifyPAS(iCurrentChannel,vranges.at(iVRangeCounter),60000,m_arrLimitTable[iVRangeCounter][0] + 150.0e-6);
				}
				else
				{	// set accuracy to 34401A spec for the 6V range (400uV + 250uV = 650uV)
					bPassFail = VerifyPAS(iCurrentChannel,vranges.at(iVRangeCounter),60000,m_arrLimitTable[iVRangeCounter][0] + 250.0e-6);
				}
			}
			else
			{
				bPassFail = VerifyPAS(iCurrentChannel,vranges.at(iVRangeCounter),60000,m_arrLimitTable[iVRangeCounter][0]);
			}

			// check if user aborts checker.
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				if(m_meter !=0)
				{
					// remove connection with meter
					// delete m_meter;
					m_meter=0;
				}
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return bPassFail;  //return UDS::RESET;
			}
		}

		if(!m_isQuickCheckEnabled)
		{
			// perform a baseline calibration once
			inst()->setBaselineCalibration(sig(), -1);
			inst()->turnOn(sig());

			WRITE(REG_FORCE_SENSE_CONN, 0xC000);	// Connect DGS to Ext_GND
			WRITE(REG_MEAS_UNIT, 0xC5); 			// set pas sense to forceB because there is no DIB
			PhxUtils::DmdBus_waitMilliSecDly(slot(),200);

			for ( iVRangeCounter = 0; iVRangeCounter < vranges.size(); iVRangeCounter++)
			{
				// check while Fv is master (whole range of FV is checked)
				if(lowerAcc)
				{ // fixed limits for the lower accuacy measurements
					if(0 == iVRangeCounter)
					{	// set accuracy to 34401A spec for the 3V range (200uV + 150uV = 350uV)
						bPassFail = VerifyPAS(iCurrentChannel,vranges.at(iVRangeCounter),80000,m_arrLimitTable[iVRangeCounter][1] + 150.0e-6);
					}
					else
					{	// set accuracy to 34401A spec for the 6V range (300uV + 250uV = 550uV)
						bPassFail = VerifyPAS(iCurrentChannel,vranges.at(iVRangeCounter),80000,m_arrLimitTable[iVRangeCounter][1] + 250.0e-6);
					}
				}
				else
				{
					bPassFail = VerifyPAS(iCurrentChannel,vranges.at(iVRangeCounter),80000,m_arrLimitTable[iVRangeCounter][1]);
				}

				// check if user aborts checker.
				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					setAbort();
					if(m_meter !=0)
					{    // remove connection with meter
							m_meter=0;
					}
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return bPassFail;  //return UDS::RESET;
				}
			}
		}
	}

	// disconnect calbus to hdvi
	inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_62k_Ohm|CALLOAD_AD_Hi));      // connect when only voltage is checked.

	// reset whole hdvi board
	for(iCurrentChannel = 0; iCurrentChannel <= 71; iCurrentChannel++)
	{
		setChannel(iCurrentChannel);
		inst()->turnOff(sig());
		// set channel to pas mode, we want to calibrate the pas.
		inst()->setGroupMode(sig(),HDVI_VIS);
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
		waitForHdviReady();
	}

	if(m_meter !=0)
	{
		// remove connection with meter
		// delete m_meter;
		m_meter=0;
	}
	return bPassFail;
}

bool CSCHDVIVerifyPAS::VerifyPAS(int iChannel, double FvRange, signed int TestNumber, double dblLimit)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints, iExtraNegPoints, iMeasPointTestNr;
	double dblForceStep,dblForceValue,dblRefValue;
	double dblAccuracy, dblFvExpected;
	char szBuf[MaxLen];
	int ret;

	//csc::UINT32 ulDieId;
	double baseline_QuickCheck;

	// init checker.
	if(m_isQuickCheckEnabled)
	{
		iMaxPoints = 4; // WAS 4
		iExtraNegPoints = 1;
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
		iExtraNegPoints = 2;
	}

	// do specific connections to use Calbus:
	WRITE(REG_FORCE_SENSE_CONN, 0x0003); //Connect ForceB to the ext_force
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20); // wait 20mS
	WRITE(REG_MEAS_UNIT,0x07);    		 // set PAS sense to ext sense.

	dblForceStep = (FvRange)/iMaxPoints;    // determine stepsize regarding forced value
	dblForceValue = 0;
 	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	inst()->setVForce(sig(),FvRange,dblForceValue);
	waitForHdviReady();
 	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);

	WRITE(CSCHDVI_VIS_KelvinClampAlarms, 0x0A00);   // disable all clamps!
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);

	for(iMeasPoint=0;iMeasPoint<=iMaxPoints+iExtraNegPoints;iMeasPoint++)
	{
		if(iMeasPoint > iMaxPoints)
		{
			if(FvRange == PAS_VRANGE_6V)
			{
				dblForceValue = (iMeasPoint-iMaxPoints) * (PAS_VRANGE_6V_MIN / iExtraNegPoints);
			}
			else
			{
				dblForceValue = (iMeasPoint-iMaxPoints) * (PAS_VRANGE_3V_MIN / iExtraNegPoints);
			}
			if (m_Use20TP)
			{
				iMeasPointTestNr = iMeasPoint;
			}
			else
			{
				// in case of 10 test points step by two
				iMeasPointTestNr = 20 + (iMeasPoint - iMaxPoints);
			}
		}
		else
		{
			dblForceValue = dblForceStep*iMeasPoint;
			if (m_Use20TP)
			{
				iMeasPointTestNr = iMeasPoint;
			}
			else
			{
				// in case of 10 test points step by two
				iMeasPointTestNr = iMeasPoint * 2;
			}
		}

		// force meter to the right connection
		inst()->setVForce(sig(),FvRange,dblForceValue);
		inst()->getVForce(sig(),dblFvExpected);
		waitForHdviReady();
		PhxUtils::DmdBus_waitMilliSecDly(slot(),0.5); // wait 0.5 msec

		if(!m_isQuickCheckEnabled && m_meter)
		{
			m_meter->readMeter(dblRefValue);
			if (Core::TesterBusIf().isSimMode())
				dblRefValue = dblFvExpected;
		}
		else
		{
			if(iMeasPoint == 0)
			{
				inst()->getRawADC(sig(), 0, false, 0xA, dblRefValue); // true is connect to calbus.
				baseline_QuickCheck = 0.0 ; //= dblRefValue;
			}
			inst()->getRawADC(sig(), 0, false, 0xA, dblRefValue);
			dblRefValue -= baseline_QuickCheck;
			if (Core::TesterBusIf().isSimMode())
				dblRefValue = dblFvExpected;
		}

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
		if(m_isQuickCheckEnabled)
		{
			// iTestNumber = HDVI_TN_QUICKCHECK_PAS;
			dblAccuracy = 3.5e-3;                //set to 3.5mV (is the accuracy of the MV-7V range which is used for this test)
		}
		else
		{
			//iTestNumber = HDVI_TN_VERI_PAS;
			dblAccuracy = dblLimit;
		}

		if(TestNumber == 80000)
		{
			snprintf(szBuf, sizeof(szBuf), " FV VR %g (Baseline)", FvRange);
		}
		else
		{
			snprintf(szBuf, sizeof(szBuf), " FV VR %g", FvRange);
		}

		ret = ReportMsrmntResultOSI(
			getTestID((int(FvRange/3) - 1) * TN_RANGE_OFFSET + iMeasPointTestNr + TestNumber),
									getCurrentTaskName(),
									U_V,//dblFvExpected,
									dblFvExpected-dblAccuracy,
									dblRefValue,
									dblFvExpected+dblAccuracy,
									szBuf);
		if (ret == keTR_FAILED)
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

		bool reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return bPassFail;  //return UDS::RESET;
		}
	}

	// disconnect the PAS from the Cal-Bus
	WRITE(REG_MEAS_UNIT,0x05);    		 //set PAS sense to ForceB.
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20); // wait 20mS
	WRITE(REG_FORCE_SENSE_CONN, 0x0002); //Disconnect ForceB to the ext_force

	return bPassFail;
}

#ifdef PAS_DIRECT
bool CSCHDVIVerifyPAS::VerifyPASDirect(int iPASChannel, double FvRange, signed int TestNumber)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints, iExtraNegPoints, iMeasPointTestNr;
	double dblForceStep,dblForceValue,dblRefValue;
	double dblAccuracy, dblFvExpected;
	signed int iTestNumber;
	char szBuf[MaxLen];
	int ret;
	csc::UINT32 Pas_Gain,Pas_Offset;
	int iRangeCounter;
	int t, AdcMulFactor, noAdcSamples=1000;
	double dblAdcMeas, dblAdcCorrect;

	if (FvRange < 4.0)
	{
		iRangeCounter=0;
	}
	else
	{
		iRangeCounter=1;
	}

	// init checker.
	if(m_isQuickCheckEnabled)
	{
		iMaxPoints = 4;
		iExtraNegPoints = 1;
	}
	else
	{
		iMaxPoints = 20;    // was 100
		iExtraNegPoints = 2;
	}

	setChannel(iPASChannel);
	inst()->setGroupMode(sig(),HDVI_PAS);
	waitForHdviReady();

	dblForceStep = (FvRange)/iMaxPoints;    // determine stepsize regarding forced value
	dblForceValue = 0;

	inst()->setVForce(sig(),FvRange,dblForceValue);
	waitForHdviReady();
	inst()->getVForce(sig(),dblFvExpected);
	waitForHdviReady();

	//Get stored PAS Cal Values and write in PAS
	Pas_Gain = getJupiterPasDirectCalFactor(iPASChannel, iRangeCounter, false);
	Pas_Offset = getJupiterPasDirectCalFactor(iPASChannel, iRangeCounter, true);

	snprintf(szBuf, sizeof(szBuf), "PAS%d range %d Gain; 0x%lx, Offset 0x%lx",iPASChannel,iRangeCounter,Pas_Gain,Pas_Offset);
	m_dlog->DLogTestMessage(1, szBuf);

	if (iPASChannel==0)
	{
		if (iRangeCounter==0)
		{
			WRITE(CSCHDVI_PAS_A_OffsetCourse_3V , Pas_Offset);
			WRITE(CSCHDVI_PAS_A_OffsetFine_3V , 0x200);
			WRITE(CSCHDVI_PAS_A_GainCourse_3V , Pas_Gain);
			WRITE(CSCHDVI_PAS_A_GainFine_3V , 0x200);
		}
		else
		{
			WRITE(CSCHDVI_PAS_A_OffsetCourse_6V , Pas_Offset);
			WRITE(CSCHDVI_PAS_A_OffsetFine_6V , 0x200);
			WRITE(CSCHDVI_PAS_A_GainCourse_6V , Pas_Gain);
			WRITE(CSCHDVI_PAS_A_GainFine_6V, 0x200);
		}
	}
	else
	{
		if (iRangeCounter==0)
		{
			WRITE(CSCHDVI_PAS_B_OffsetCourse_3V , Pas_Offset);
			WRITE(CSCHDVI_PAS_B_OffsetFine_3V , 0x200);
			WRITE(CSCHDVI_PAS_B_GainCourse_3V , Pas_Gain);
			WRITE(CSCHDVI_PAS_B_GainFine_3V , 0x200);
		}
		else
		{
			WRITE(CSCHDVI_PAS_B_OffsetCourse_6V , Pas_Offset);
			WRITE(CSCHDVI_PAS_B_OffsetFine_6V , 0x200);
			WRITE(CSCHDVI_PAS_B_GainCourse_6V , Pas_Gain);
			WRITE(CSCHDVI_PAS_B_GainFine_6V , 0x200);
		}
	}

	for(iMeasPoint=0;iMeasPoint<=iMaxPoints+iExtraNegPoints;iMeasPoint++)
	{
		if(iMeasPoint > iMaxPoints)
		{
			if(FvRange == PAS_VRANGE_6V)
			{
				dblForceValue = (iMeasPoint-iMaxPoints) * (PAS_VRANGE_6V_MIN / iExtraNegPoints);
			}
			else
			{
				dblForceValue = (iMeasPoint-iMaxPoints) * (PAS_VRANGE_3V_MIN / iExtraNegPoints);
			}
			if (m_Use20TP)
			{
				iMeasPointTestNr = iMeasPoint;
			}
			else
			{
				// in case of 10 test points step by two
				iMeasPointTestNr = 20 + (iMeasPoint - iMaxPoints);
			}
		}
		else
		{
			dblForceValue = dblForceStep*iMeasPoint;
			if (m_Use20TP)
			{
				iMeasPointTestNr = iMeasPoint;
			}
			else
			{
				// in case of 10 test points step by two
				iMeasPointTestNr = iMeasPoint * 2;
			}
		}

		// force meter to the right connection
		inst()->setVForce(sig(),FvRange,dblForceValue);
		waitForHdviReady();
		inst()->getVForce(sig(),dblFvExpected);
		waitForHdviReady();

		// uncomment for dummy measurements
		PhxUtils::DmdBus_waitMilliSecDly(slot(),10);

		// do measurement with the ADC only on the 1st point.
		if(iMeasPoint==0)
		{
			dblAdcMeas=0;
			for(t=1;t<=noAdcSamples;t++)
			{
				// measure with ADC on calbus, 2^7 samples.
				AdcMulFactor = 3;
				if(dblFvExpected>1.2)
				{
					AdcMulFactor = 2;
				}
				if(dblFvExpected>2.4)
				{
					AdcMulFactor = 1;
				}
				if(dblFvExpected>4.8)
				{
					AdcMulFactor = 0;
				}
				inst()->getRawADC(sig(), AdcMulFactor, true, 0x7, dblAdcCorrect);
				dblAdcMeas += dblAdcCorrect;
			}
			dblAdcMeas = dblAdcMeas / noAdcSamples;
		}

		// read out Agilent
		if(m_meter)
		{
			m_meter->readMeter(dblRefValue);
			if (Core::TesterBusIf().isSimMode())
				dblRefValue = dblFvExpected;
		}

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
		iTestNumber = TestNumber + iMeasPoint;
		if (FvRange == 6.0)
		{
			dblAccuracy = 3e-4; //300uV
		}
		else
		{
			dblAccuracy = 2e-4;                //200uV
		}

		if (iPASChannel== 0)
		{
			snprintf(szBuf, sizeof(szBuf), "PAS Even FV VR %g (d=%g uV)", FvRange,(dblFvExpected-dblRefValue)*1e6);
		}
		else
		{
			snprintf(szBuf, sizeof(szBuf), "PAS Odd FV VR %g (d=%g uV)", FvRange,(dblFvExpected-dblRefValue)*1e6);
		}
		ret = ReportMsrmntResultOSI(
									getTestID(TestNumber+ ((int(FvRange/3) - 1) * TN_RANGE_OFFSET + iMeasPointTestNr)),
									getCurrentTaskName(),
									U_V,//dblFvExpected,
									dblFvExpected-dblAccuracy,
									dblRefValue,
									dblFvExpected+dblAccuracy,
									szBuf);
		if (ret == keTR_FAILED)
		{
			setFail();
			bPassFail = keTR_FAILED;
		}

		if(iMeasPoint==0)
		{
			if (iPASChannel== 0)
			{
				snprintf(szBuf, sizeof(szBuf), "ADC measures PAS Even VR %g (d=%g uV)", FvRange,(dblFvExpected-dblAdcMeas)*1e6);
			}
			else
			{
				snprintf(szBuf, sizeof(szBuf), "ADC measures PAS Odd VR %g (d=%g uV)", FvRange,(dblFvExpected-dblAdcMeas)*1e6);
			}
			ret = ReportMsrmntResultOSI(
										getTestID(TestNumber + (int(FvRange/3) - 1) * TN_RANGE_OFFSET + iMeasPointTestNr + 1000),
										getCurrentTaskName(),
										U_V,//dblFvExpected,
										dblFvExpected-0.01,
										dblAdcMeas,
										dblFvExpected+0.01,
										szBuf);
		}

		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			m_dlog->DLogTestMessage(1, "Repeating the measurement");
			--iMeasPoint;
			continue;
		}

		bool reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return bPassFail;  //return UDS::RESET;
		}
	}

	return bPassFail;
}
#endif

