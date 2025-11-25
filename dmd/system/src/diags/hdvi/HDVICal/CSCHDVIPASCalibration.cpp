//Linux Style EOL
/***************************************************************************************
 **	 _	_ _______	  _______		_____	  _ _ _			   _   _
 **	| |  | |  __ \ \	/ /_   _|	  / ____|	| (_) |			 | | (_)
 **	| |__| | |  | \ \  / /  | |	   | |	 __ _| |_| |__  _ __ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |   PAS | |	/ _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_	  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|	  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|
 **
 **
 **	FILE:		CSHDVIPASCalibration.h
 **	DESCRIPTION:	Implementation of HDVI PAS Calibration
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 ***************************************************************************************/


/* Revision History
 *
 * July 17nd 2007, NC: Created
 *
 * End revision history */

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVICalibration.h"
#include <cmath>
#include "PhxUtils.h"

#define	WRITE_BOARD(x,y)	inst()->writeReg(slot(),x,y)
#define	WRITE(x,y)			for(int iBoardWrite=0;iBoardWrite<boardCount();iBoardWrite++) {setBoardActive(iBoardWrite);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)			inst()->readReg(slot(),x,y)

#define DMM_NPLC 4
#define WAIT_LSB 250
#define WAIT_MEAS 150

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

/**
 *	Does Pas calibration.
 *	This is the calibration calibrates the PAS channel using the first VIS channel
 *
 *
 *	\return	bool pass/fail flag
 */
int CSHDVIChannelCalibration::DoPASCalibration()
{
	bool iPassFail = keTR_PASSED;

	CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
	m_UseAgilent = true;
	
	selectAllChannels();
	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	
	for(int iBoard = 0; iBoard < boardCount(); ++iBoard)
	{
		setBoardActive(iBoard);	
		for(unsigned int iChannel = firstChannel(); iChannel <= HDVI_NUMBEROFCHANNELS; iChannel++)
		{
			setChannel(iChannel);	// select 1st available channel
			
			// set channel to pas mode, we want to calibrate the pas.
			inst()->select(sig());
			inst()->setGroupMode(sig(),HDVI_PAS);

			WRITE_BOARD(REG_TEMP_ALARM_CTRL, 0x0002);  // Switch Off TempCo in the measurement

			WRITE_BOARD(REG_FORCE_SENSE_CONN, 0xC000);// Connect DGS to Ext_GND
			WRITE_BOARD(REG_SLEW_RATE, 0x20); 		// disable Cext in slew rate
			WRITE_BOARD(REG_FORCING_VOLTAGE, 0x8); 	// Set Sel-Force to Gnd
			WRITE_BOARD(REG_FEEDBACK_CONTROL, 0x200); // Set SEL_FB to 0 (local sense for main opamp)
			WRITE_BOARD(REG_MEAS_UNIT, 0xC5); 		// set pas sense to forceB
			WRITE_BOARD(REG_MODE_CONTROL,0xC000); 	// switch bypass on
			PhxUtils::DmdBus_waitMilliSecDly(slot(),20); 						// wait 20mS
		}
	}
	
	for(int iBoard = 0; iBoard < boardCount(); ++iBoard)
	{
		setBoardActive(iBoard);
		csc::UINT32 siteBits[8] = {0, 0, 0, 0, 0, 0, 0, 0};
		siteBits[iBoard/32]= 1 << (iBoard%32);
		pIManager->setQualifySite(1, siteBits);
		
		//selectAllChannels();
		setChannel(firstChannel());	
		//Connect the Calbus Always Connected during the PAS Calibration
		//inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
		//inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));
		WRITE_BOARD(REG_CAL_BUS,0x5);
		WRITE_BOARD(REG_CAL_LOCAL,0x3);
		
		// SPR 133469 -- when HDVI is installed in a Phoenix tester, the adapter
		// card relays must also be closed.
		PhxUtils::controlPhoenixAdapterRelays(slot(), true);
		PhxUtils::controlDVMRelays(slot(), true);
		
		PhxUtils::DmdBus_waitMilliSecDly(slot(),50); // wait 2S

		for(int iChannel = firstChannel(); iChannel <= lastChannel();iChannel++)
		{
			if(HWREV_3_OR_NEWER)
			{
				if(iChannel<2)
				{
					int optimalPasChannel;

					DoDirectPASOnlyCalibration(iChannel,0); // 3V range
					DoDirectPASOnlyCalibration(iChannel,1); // 6V range

					optimalPasChannel = FindOptimalPasCalChannel(iChannel,0); // 3V range
					DoPASthroughJupiterCalibration(optimalPasChannel);
				}
				DoPASChannelCalibration(iChannel);
			}
			else
			{
				m_dlog->DLogTestMessage(1, "PAS calibration skipped");
			}

			if (DiagSupportLib::DiagUserReset()) {
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				iPassFail = keTR_FAILED;
				break;
			}
		}

		//Disonnect the Calbus after the PAS Calibration
		inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
		inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));
		
		//restore sites
		csc::UINT32 siteBitsR[8] = {0, 0, 0, 0, 0, 0, 0, 0};
		for(int iBoardR = 0; iBoardR < boardCount(); ++iBoardR)
		{
			siteBitsR[iBoardR/32] |= 1 << (iBoardR%32);
		}
		pIManager->setQualifySite(1, siteBitsR);

		m_UseAgilent = false;
	}
	
	// reset board
	for(unsigned int iChannel = firstChannel(); iChannel <= HDVI_NUMBEROFCHANNELS; iChannel++)
	{
		setChannel(iChannel);
		inst()->turnOff(sig());
		inst()->setGroupMode(sig(),HDVI_VIS);
	}
		
	selectAllChannels();
	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return iPassFail;
}

/**
  *	Does Pas calibration.
  *	This is the calibration calibrates the PAS channel using the first VIS channel
  *
  *	\param	iChannel:	Number of the channel which must be calibrated.
  *
  *	\return	bool pass/fail flag
  */
int CSHDVIChannelCalibration::DoPASChannelCalibration(csc::UINT32 uiChannel)
{
	bool failed = false;

	double dblVPasHi[]={3.0,6.0};
	double FvPasLow, FvPasHigh; //the values set by the software
	double FvPasLowHW, FvPasHighHW; //the values set by in the hardware

	double MeasureLow;
	double MeasureHigh;

	bool PasWithinAccuracy;
	int ActualLoop;
	int MaxLoops = 16;

	int iRangeCounter;
	csc::UINT32 HexCalFactor;
	csc::UINT32 ulHexCalTemperature;
	char szBuf[MaxLen];

	double PasGain, PasOffset;
	double PasGain_save, PasOffset_save;
	//double sumOfGains;

	double offsetLSB = (0.2 / 65535.0);
	double gainLSB = (0.002 / 255.0);
	double loglimit = 0.0;
	double dblAccuracy;

	//	std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	
	// configure the DMM
	getDMM()->confVoltRng(A3458A_tenVolt, 1);
	getDMM()->setNPLC(A3458A_Volt, DMM_NPLC);

	int channel = uiChannel;
	setChannel(channel);	// select channel
	inst()->select(sig());

	WRITE_BOARD(REG_FORCE_SENSE_CONN, 0x0003); //Connect ForceB to the ext_force
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20); // wait 20mS
	WRITE_BOARD(REG_MEAS_UNIT,0x07);			 // set PAS sense to ext sense.

	// for each range:
	for(iRangeCounter=0 ; iRangeCounter <= 1; iRangeCounter++)
	{
		// if(testerType == "PHX")
		// {
				// dblAccuracy = 0.000050 * getLimitSpec();
				// loglimit = dblAccuracy * 4.0 * (iRangeCounter+1);
		// }
		// else
		{
			if(getDMM()->getDMMInstanceName() == "HP3458A")
			{
				dblAccuracy = 0.000025 * getLimitSpec();
				loglimit = dblAccuracy * 8.0 * (iRangeCounter+1);
			}
			else
			{
				dblAccuracy = 0.000050 * getLimitSpec();
				loglimit = dblAccuracy * 4.0 * (iRangeCounter+1);
			}
		}

		// set calibration values
		FvPasLow  = 0.05 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);
		FvPasHigh = 0.95 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);

		//sumOfGains = 0;
		ActualLoop = 0;
		PasGain_save = 1.0;
		PasOffset_save = 0.0;
		PasWithinAccuracy = false;

		WriteJupiterPasHexCalFactor(channel,iRangeCounter, 0x01008000);			 //Default Cal

		while ((ActualLoop < MaxLoops) && (PasWithinAccuracy == false))
		{
			waitForHdviReady();

			// determine LSB for the gain and offset in the Jupiter
			if(ActualLoop == 0)
			{
				// determine the offset LSB
				inst()->setVForce(sig(),dblVPasHi[iRangeCounter],dblVPasHi[iRangeCounter]*0.5/*FvPasLow*/); // set value ..
				inst()->getVForce(sig(),FvPasLow);  // ... and readback to get exact value
				WRITE_BOARD(CSCHDVI_VIS_RTDACForce1Value, 0x0000);   //write offset directly into the Jupiter
				waitForHdviReady();
				PhxUtils::DmdBus_waitMilliSecDly(slot(),WAIT_LSB);
				getDMM()->readMeter(MeasureLow);

				WRITE_BOARD(CSCHDVI_VIS_RTDACForce1Value, 0xFFFF);   //write offset directly into the Jupiter
				waitForHdviReady();
				PhxUtils::DmdBus_waitMilliSecDly(slot(),WAIT_LSB);
				getDMM()->readMeter(MeasureHigh);

				offsetLSB = (MeasureHigh-MeasureLow) / 65535.0;

				// set the offset back to the middle again
				WRITE_BOARD(CSCHDVI_VIS_RTDACForce1Value, 0x8000);

				// determine the LSB for the gain
				double gainLow, gainHigh;

				FvPasLow  = 0.2 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);

				inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasLow);
				inst()->getVForce(sig(),FvPasLow);  // ... and readback to get exact value
				waitForHdviReady();
				WRITE_BOARD(CSCHDVI_VIS_ExtDacGain, 0x100 | 0x7F);   //write gain directly into the Jupiter
				waitForHdviReady();
				PhxUtils::DmdBus_waitMilliSecDly(slot(),WAIT_LSB);
				getDMM()->readMeter(MeasureLow);

				inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasHigh); // set vHigh
				inst()->getVForce(sig(),FvPasHigh);  // ... and readback to get exact value
				WRITE_BOARD(CSCHDVI_VIS_ExtDacGain, 0x100 | 0x7F);   //write gain directly into the Jupiter
				waitForHdviReady();
				PhxUtils::DmdBus_waitMilliSecDly(slot(),WAIT_LSB);
				getDMM()->readMeter(MeasureHigh);

				gainLow = (FvPasHigh - FvPasLow) / (MeasureHigh - MeasureLow);

				inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasLow);
				inst()->getVForce(sig(),FvPasLow);  // readback to get exact value (i think it is not neccessary, but you 'll never know ;-)
				WRITE_BOARD(CSCHDVI_VIS_ExtDacGain, 0x100 | 0xFF);   //write gain directly into the Jupiter
				waitForHdviReady();
				PhxUtils::DmdBus_waitMilliSecDly(slot(),WAIT_LSB);
				getDMM()->readMeter(MeasureLow);

				inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasHigh);
				inst()->getVForce(sig(),FvPasHigh);  // readback to get exact value (i think it is not neccessary, but you 'll never know ;-)
				WRITE_BOARD(CSCHDVI_VIS_ExtDacGain, 0x100 | 0xFF);   //write gain directly into the Jupiter
				waitForHdviReady();
				PhxUtils::DmdBus_waitMilliSecDly(slot(),WAIT_LSB);
				// read temperature
				READ(REG_JUPITER_TEMPERATURE,ulHexCalTemperature);
				getDMM()->readMeter(MeasureHigh);

				gainHigh = (FvPasHigh - FvPasLow) / (MeasureHigh - MeasureLow);
				gainLSB = (fabs(gainHigh - 1) + fabs(gainLow - 1)) / 0xFF;
			}

			HexCalFactor = ulCalculateJupiterPasCalFactor(PasGain_save,PasOffset_save, gainLSB, offsetLSB);
			WriteJupiterPasHexCalFactor(channel,iRangeCounter, HexCalFactor);

			inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasLow);
			inst()->getVForce(sig(),FvPasLowHW);

			WRITE_BOARD(CSCHDVI_VIS_RTDACForce1Value, HexCalFactor & 0xFFFF);   //write offset directly into the Jupiter
			WRITE_BOARD(CSCHDVI_VIS_ExtDacGain, 0x100 | ((HexCalFactor & 0xFF0000) >> 16));   //write gain directly into the Jupiter
			waitForHdviReady();

			PhxUtils::DmdBus_waitMilliSecDly(slot(),WAIT_MEAS);
			getDMM()->readMeter(MeasureLow);

			inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasHigh);
			inst()->getVForce(sig(),FvPasHighHW);
			waitForHdviReady();

			PhxUtils::DmdBus_waitMilliSecDly(slot(),WAIT_MEAS);	// wait 10ms
			getDMM()->readMeter(MeasureHigh);

			PasWithinAccuracy = true;
			if(ActualLoop > 0)
			{
				if(fabs(FvPasHighHW - MeasureHigh) > dblAccuracy)
				{
					PasWithinAccuracy = false;
				}

				if(fabs(FvPasLowHW - MeasureLow) > dblAccuracy)
				{
					PasWithinAccuracy = false;
				}
			}
			else
			{
				PasWithinAccuracy = false;
			}

			if(PasWithinAccuracy==false)
			{
				// Calculate gain
				if (MeasureHigh != MeasureLow)
				{
					PasGain = (FvPasHighHW - FvPasLowHW) / (MeasureHigh - MeasureLow);
				}
				else
				{
					PasGain = 1.0;
				}

				//PasOffset = FvPasHighHW - (PasGain * MeasureHigh);
				PasOffset = FvPasLowHW - MeasureLow;

				PasGain_save *= PasGain;
				PasOffset_save = PasOffset_save + PasOffset;
			}
			++ActualLoop;
		}

		sprintf(szBuf, "20%% Cal point VR%d",iRangeCounter * 3 + 3);	 //error in uV
		int ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_PAS, iRangeCounter * TN_RANGE_OFFSET),
						getCurrentTaskName(),
						U_V,
						//SPR 1334557 - Removed multiplier
						-loglimit, // limits set to 200uV(3V range) and 400uV(6Vrange)
						(FvPasLowHW - MeasureLow),
						loglimit, // limits set to 200uV(3V range) and 400uV(6Vrange)
						szBuf);

		if(ret == keTR_FAILED)
		{
			failed = setCalFail(board());
		}

		sprintf(szBuf, "80%% Cal point VR%d",iRangeCounter * 3 + 3);	//error in uV (temp=0x%lx) ,ulHexCalTemperature
		ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_PAS, iRangeCounter * TN_RANGE_OFFSET + 1),
						getCurrentTaskName(),
						U_V,// 0,
						//SPR 1334557 - Removed multiplier
						-loglimit, // limits set to 200uV(3V range) and 400uV(6Vrange)
						(FvPasHighHW - MeasureHigh),
						loglimit, // limits set to 200uV(3V range) and 400uV(6Vrange)
						szBuf);

		if(ret == keTR_FAILED)
		{
			failed = setCalFail(board());
		}

		// save the hexvalue in the data set
		HexCalFactor = ulCalculateJupiterPasCalFactor(PasGain_save,PasOffset_save, gainLSB, offsetLSB);
		sprintf(szBuf, "PAS Gain Cal factor VR%d",iRangeCounter * 3 + 3);
		ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_PAS, iRangeCounter * TN_RANGE_OFFSET + 2),
						getCurrentTaskName(),
						U_INT,
						0x0,
						((HexCalFactor & 0xFF0000) >> 16),
						0xFF,
						szBuf);

		if(ret == keTR_FAILED)
		{
			failed = setCalFail(board());
		}

		sprintf(szBuf, "PAS Offset Cal factor VR%d",iRangeCounter * 3 + 3);
		ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_PAS, iRangeCounter * TN_RANGE_OFFSET + 3),
						getCurrentTaskName(),
						U_NULL,
						0x0, // limits set to 200uV(3V range) and 400uV(6Vrange)
						(HexCalFactor & 0x00FFFF),
						0xFFFF, // limits set to 200uV(3V range) and 400uV(6Vrange)
						szBuf);

		if(ret == keTR_FAILED)
		{
			failed = setCalFail(board());
		}

		sprintf(szBuf, "Cal temperature VR%d",iRangeCounter * 3 + 3);
		ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_PAS, iRangeCounter * TN_RANGE_OFFSET + 4),
						getCurrentTaskName(),
						U_NULL,
						0x0,
						ulHexCalTemperature,
						0xFFFF,
						szBuf);

		if(ret == keTR_FAILED)
		{
			failed = setCalFail(board());
		}

		sprintf(szBuf, "Iteration Count VR%d",iRangeCounter * 3 + 3);
		ret = ReportMsrmntResultOSI(
						getTestID(HDVI_TN_CAL_PAS, iRangeCounter * TN_RANGE_OFFSET + 5),
						getCurrentTaskName(),
						U_INT,
						0,
						ActualLoop,
						16,
						szBuf);

		if(ret == keTR_FAILED)
		{
			failed = setCalFail(board());
		}

		if(iRangeCounter==0)
		{
			ActualHDVICalDataset[board()]->SetCalValue(channel,HDVI_CF_JUP_PAS_R1_G,0x100 | ((HexCalFactor & 0xFF0000) >> 16)); // include WE bit
			ActualHDVICalDataset[board()]->SetCalValue(channel,HDVI_CF_JUP_PAS_R1_O,(HexCalFactor & 0x00FFFF));
			ActualHDVICalDataset[board()]->SetCalValue(channel,HDVI_CF_PAS_CALTEMP_R1,ulHexCalTemperature);
		}
		else
		{
			ActualHDVICalDataset[board()]->SetCalValue(channel,HDVI_CF_JUP_PAS_R2_G,0x100 | ((HexCalFactor & 0xFF0000) >> 16)); // include WE bit
			ActualHDVICalDataset[board()]->SetCalValue(channel,HDVI_CF_JUP_PAS_R2_O,(HexCalFactor & 0x00FFFF));
			ActualHDVICalDataset[board()]->SetCalValue(channel,HDVI_CF_PAS_CALTEMP_R2,ulHexCalTemperature);
		}
	}

	WRITE_BOARD(REG_MEAS_UNIT,0x05);			 //set PAS sense to ForceB.
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20); // wait 20mS
	WRITE_BOARD(REG_FORCE_SENSE_CONN, 0x0002); //Disconnect ForceB to the ext_force

	return failed;
}


/**
  *	Does Pas calibration through the jupiter.
  *	Here the calibration calibrates the PAS channel using the given VIS channel
  *
  *	\param	iChannel:	Number of the channel which must be calibrated.
  *
  *	\return	bool pass/fail flag
  */
int CSHDVIChannelCalibration::DoPASthroughJupiterCalibration(csc::UINT32 uiChannel)
{
	bool failed = false;
	int iRangeCounter;

	// configure the DMM
	getDMM()->confVoltRng(A3458A_tenVolt, 1);
	getDMM()->setNPLC(A3458A_Volt, 8);

	int channel = uiChannel;

	setChannel(channel);	// select channel
	inst()->select(sig());

	WRITE_BOARD(REG_FORCE_SENSE_CONN, 0x0003); //Connect ForceB to the ext_force
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20); // wait 20mS
	WRITE_BOARD(REG_MEAS_UNIT,0x07);			 // set PAS sense to ext sense.
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20); // wait 20mS

	// Do for each range:
	for(iRangeCounter=0 ; iRangeCounter <= 1; iRangeCounter++)
	{
		WriteJupiterPasHexCalFactor(channel,iRangeCounter, 0x01008000);			 //Default Cal
		DoPASOnlyCalibration((int)channel,(int)iRangeCounter);
	}

	WRITE_BOARD(REG_MEAS_UNIT,0x05);			 	// set PAS sense to ForceB.
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20); // wait 20mS
	WRITE_BOARD(REG_FORCE_SENSE_CONN, 0x0002); 	//Disconnect ForceB to the ext_force
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20); // wait 20mS

	WRITE_BOARD( CSCHDVI_IC_GangRelays, 0x0);	 // incase the PAS was connected directly
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);

	return failed;
}



/********************************************************************************************************/
/* Calibrate the PAS before doing the single DPS's													 */
/********************************************************************************************************/
int CSHDVIChannelCalibration::DoPASOnlyCalibration(int iPasChannel, int iRangeCounter)
{
	bool failed = false;

	double dblVPasHi[]={3.0,6.0};
	double MeasurePAS[6];
	double Gain1,Gain2,Gain_Resolution;
	int Pas_Gain,Pas_Offset;
	int iTestNumber;
	csc::UINT32 Range_Address; //,hexval;
	char szBuf[MaxLen];
	double FvPasLow, FvPasHigh; //the values set by the software
	//double dblAccuracy;

	//Init PAS Cal Values
	if ( (iPasChannel & 1)==0)
	{
		if (iRangeCounter==0)
		{   WRITE_BOARD(CSCHDVI_PAS_A_OffsetCourse_3V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_A_OffsetFine_3V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_A_GainFine_3V , 0x200);
		}
		else
		{   WRITE_BOARD(CSCHDVI_PAS_A_OffsetCourse_6V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_A_OffsetFine_6V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V  , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_A_GainFine_6V , 0x200);
		}
		iTestNumber = iRangeCounter * TN_RANGE_OFFSET+1000;
	}
	else
	{
		if (iRangeCounter==0)
		{   WRITE_BOARD(CSCHDVI_PAS_B_OffsetCourse_3V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_B_OffsetFine_3V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_B_GainFine_3V , 0x200);
		}
		else
		{   WRITE_BOARD(CSCHDVI_PAS_B_OffsetCourse_6V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_B_OffsetFine_6V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V , 0x200);
			WRITE_BOARD(CSCHDVI_PAS_B_GainFine_6V , 0x200);
		}
		iTestNumber = iRangeCounter * TN_RANGE_OFFSET+2000;
	}

	Range_Address = CSCHDVI_PAS_Range + CSCHDVI_PAS_CHANNEL_B_OFFSET * (iPasChannel & 1);
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);

	WriteJupiterPasHexCalFactor(iPasChannel,iRangeCounter, 0x01008000);			 //Default Cal
	//dblAccuracy = 0.00005;

	// set calibration values
	FvPasLow  = 0.2 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);
	FvPasHigh = 0.8 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);

	//Measure Low Point
	inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasLow);
	inst()->getVForce(sig(),FvPasLow);  // ... and readback to get exact value

	WriteJupiterPasHexCalFactor(iPasChannel,iRangeCounter, 0x01008000);//Default Cal

	//Write minimum gain
	if((iPasChannel&1)==1)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V , 0x000);
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , 0x000);
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V , 0x000);
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x000);
		}
	}
	WRITE_BOARD(Range_Address, iRangeCounter);   //write Range to load Cal-Tables

	//Default PAS Calibration in Jupiter
	WRITE_BOARD(REG_CAL_STDAC_U,0x1040); // upper dac bits
	WRITE_BOARD(REG_CAL_STDAC_M,0x910); // middle dac bits
	WRITE_BOARD(REG_OFFSET_FI,0x7FFF); // fi gain
	WRITE_BOARD(REG_GAIN_FI,0x7FFF); // fi offset
	WRITE_BOARD(REG_LEVEL_FI,0x8000); // write PAS offset value (in jupiter FI level )
	WRITE_BOARD(REG_EXT_DAC_GAIN,0x100); // write Pas Gain to initial value.
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[0]); // measure FVlow with minimium gain

	if((iPasChannel&1)==1)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V, 0x3FF);   //write gain max
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V, 0x3FF);   //write gain max
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V , 0x3FF);   //write gain max
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x3FF);   //write gain max
		}
	}
	WRITE_BOARD(Range_Address , iRangeCounter);   //write Range to load Cal-Tables
	//Default PAS Calibration in Jupiter
	WRITE_BOARD(REG_CAL_STDAC_U,0x1040); // upper dac bits
	WRITE_BOARD(REG_CAL_STDAC_M,0x910); // middle dac bits
	WRITE_BOARD(REG_OFFSET_FI,0x7FFF); // fi gain
	WRITE_BOARD(REG_GAIN_FI,0x7FFF); // fi offset
	WRITE_BOARD(REG_LEVEL_FI,0x8000); // write PAS offset value (in jupiter FI level )
	WRITE_BOARD(REG_EXT_DAC_GAIN,0x100); // write Pas Gain to initial value.
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[1]); // measure FVlow with max gain

	//Measure High Point
	inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasHigh);
	inst()->getVForce(sig(),FvPasHigh);  // ... and readback to get exact value

	WriteJupiterPasHexCalFactor(iPasChannel,iRangeCounter, 0x01008000);//Default Cal

	if((iPasChannel&1)==1)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V , 0x000);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , 0x000);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V , 0x000);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x000);   //write gain min
		}
	}
	WRITE_BOARD(Range_Address , iRangeCounter);   //write Range to load Cal-Tables
	//Default PAS Calibration in Jupiter
	WRITE_BOARD(REG_CAL_STDAC_U,0x1040); // upper dac bits
	WRITE_BOARD(REG_CAL_STDAC_M,0x910); // middle dac bits
	WRITE_BOARD(REG_OFFSET_FI,0x7FFF); // fi gain
	WRITE_BOARD(REG_GAIN_FI,0x7FFF); // fi offset
	WRITE_BOARD(REG_LEVEL_FI,0x8000); // write PAS offset value (in jupiter FI level )
	WRITE_BOARD(REG_EXT_DAC_GAIN,0x100); // write Pas Gain to initial value.
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[2]); // measure FVhigh with minimium gain
	if((iPasChannel&1)==1)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V ,0x3FF);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , 0x3FF);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V , 0x3FF);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x3FF);   //write gain min
		}
	}
	WRITE_BOARD(Range_Address , iRangeCounter);   //write Range to laod Cal-Tables
	//Default PAS Calibration in Jupiter
	WRITE_BOARD(REG_CAL_STDAC_U,0x1040); // upper dac bits
	WRITE_BOARD(REG_CAL_STDAC_M,0x910); // middle dac bits
	WRITE_BOARD(REG_OFFSET_FI,0x7FFF); // fi gain
	WRITE_BOARD(REG_GAIN_FI,0x7FFF); // fi offset
	WRITE_BOARD(REG_LEVEL_FI,0x8000); // write PAS offset value (in jupiter FI level )
	WRITE_BOARD(REG_EXT_DAC_GAIN,0x100); // write Pas Gain to initial value.
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[3]); // measure FVhigh with max gain

	//Calculate Gain in the PAS
	Gain2 = (FvPasHigh-FvPasLow)/(MeasurePAS[2]-MeasurePAS[0]); // this is the minimum gain (0x000)
	Gain1 = (FvPasHigh-FvPasLow)/(MeasurePAS[3]-MeasurePAS[1]); // this is the maximum gain (0x3ff)
	Gain_Resolution = (Gain2-Gain1)/0x3FF;
	Pas_Gain = 0x3FF - (((int)((1-Gain1)/Gain_Resolution)) & 0x3FF);
	//Write Gain In the PAS
	if((iPasChannel&1)==1)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V , Pas_Gain);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , Pas_Gain);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V ,Pas_Gain);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , Pas_Gain);   //write gain min
		}
	}


	int iSaveChannel=0;
	if((iPasChannel&1)==1)
		iSaveChannel=1;
	//The offset of the PAS can only shift approximatly 2mV sometimes the error os >4mV
	//So default we put the offset in the middle.
	Pas_Offset = 512; //!!!!!!!

	sprintf(szBuf, "Used PAS Channel for Direct Calibration");
	int ret = ReportMsrmntResultOSI(
					getTestID(HDVI_TN_CAL_PAS, iTestNumber),
					getCurrentTaskName(),
					U_INT,
					0,
					iPasChannel,
					71,
					szBuf);

	if(ret == keTR_FAILED)
	{
		failed = setCalFail(board());
	}

	sprintf(szBuf, "PAS Gain factor range %d",iRangeCounter);
	ret = ReportMsrmntResultOSI(
					getTestID(HDVI_TN_CAL_PAS, iTestNumber + 1),
					getCurrentTaskName(),
					U_NULL,
					0x0,
					Pas_Gain,
					0x3FF,
					szBuf);

	if(ret == keTR_FAILED)
	{
		failed = setCalFail(board());
	}

	//NOTE: The variable Pas_Offset is initialized to 512 above and NEVER set to
	//anything else.  Why are we datalogging this???
	sprintf(szBuf, "PAS Offset factor range %d",iRangeCounter);
	ret = ReportMsrmntResultOSI(
					getTestID(HDVI_TN_CAL_PAS, iTestNumber + 2),
					getCurrentTaskName(),
					U_NULL,
					0x0,
					Pas_Offset,
					0x3FF,
					szBuf);

	if(ret == keTR_FAILED)
	{
		failed = setCalFail(board());
	}

	if(iRangeCounter==0)
	{
		ActualHDVICalDataset[board()]->SetCalValue(iSaveChannel,HDVI_CF_PAS_R1_GC,(double)Pas_Gain);//PasGain);
		ActualHDVICalDataset[board()]->SetCalValue(iSaveChannel,HDVI_CF_PAS_R1_GF,(double)0x200);
		ActualHDVICalDataset[board()]->SetCalValue(iSaveChannel,HDVI_CF_PAS_R1_OC,(double)Pas_Offset);
		ActualHDVICalDataset[board()]->SetCalValue(iSaveChannel,HDVI_CF_PAS_R1_OF,(double)0x200);
		WritePASHexCalFactor(board(), iSaveChannel, PAS_VR0);
	}
	else
	{
		ActualHDVICalDataset[board()]->SetCalValue(iSaveChannel,HDVI_CF_PAS_R2_GC,(double)Pas_Gain);//PasGain);
		ActualHDVICalDataset[board()]->SetCalValue(iSaveChannel,HDVI_CF_PAS_R2_GF,(double)0x200);
		ActualHDVICalDataset[board()]->SetCalValue(iSaveChannel,HDVI_CF_PAS_R2_OC,(double)Pas_Offset);
		ActualHDVICalDataset[board()]->SetCalValue(iSaveChannel,HDVI_CF_PAS_R2_OF,(double)0x200);
		WritePASHexCalFactor(board(), iSaveChannel, PAS_VR1);
	}
	return failed;
}



/********************************************************************************************************/
/* Calibrate the PAS without the use of jupiters														*/
/********************************************************************************************************/
int CSHDVIChannelCalibration::DoDirectPASOnlyCalibration(int iPasChannel, int iRangeCounter)
{
	bool failed = false;

	double dblVPasHi[]={3.0,6.0};
	double MeasurePAS[6];
	double Gain1,Gain2,Gain_Resolution,Offset_Resolution;
	int Pas_Gain,Pas_Offset;
	csc::UINT32 Range_Address;
	csc::UINT32 Backup_CALLoad;
	//char szBuf[MaxLen];
	double FvPasLow, FvPasHigh; //the values set by the software
	//double dblAccuracy;

	Range_Address = CSCHDVI_PAS_Range + CSCHDVI_PAS_CHANNEL_B_OFFSET*iPasChannel;
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);

	//dblAccuracy = 0.00005;

	// configure the DMM
	getDMM()->confVoltRng(A3458A_tenVolt, 1);
	getDMM()->setNPLC(A3458A_Volt, 8);

	setChannel(iPasChannel);	// select channel
	inst()->select(sig());

	// set calibration values
	FvPasLow  = 0.2 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);
	FvPasHigh = 0.8 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);

	READ(REG_CAL_LOCAL,Backup_CALLoad);
	WRITE_BOARD(REG_CAL_LOCAL,0);
	PhxUtils::DmdBus_waitMilliSecDly(slot(),10);

	// connect pas direct to calbus.
	if (iPasChannel==0)
	{
		WRITE_BOARD(CSCHDVI_IC_GangRelays, 0x0200);   // EVEN PAS
	}
	else
	{
		WRITE_BOARD(CSCHDVI_IC_GangRelays, 0x0400);   // Odd PAS
	}

	//Measure Low Point
	inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasLow);
	inst()->getVForce(sig(),FvPasLow);  // ... and readback to get exact value

	//Write minimum gain
	if (iPasChannel)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V , 0x000);
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , 0x000);
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V , 0x000);
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x000);
		}
	}
	WRITE_BOARD(Range_Address, iRangeCounter);   //write Range to load Cal-Tables
	//Default PAS Calibration in Jupiter
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[0]); // measure FVlow with minimium gain

	if (iPasChannel)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V, 0x3FF);   //write gain max
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V, 0x3FF);   //write gain max
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V , 0x3FF);   //write gain max
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x3FF);   //write gain max
		}
	}
	WRITE_BOARD(Range_Address , iRangeCounter);   //write Range to load Cal-Tables
	//Default PAS Calibration in Jupiter
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[1]); // measure FVlow with max gain

	//Measure High Point
	inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasHigh);
	inst()->getVForce(sig(),FvPasHigh);  // ... and readback to get exact value

	if (iPasChannel)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V , 0x000);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , 0x000);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V , 0x000);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x000);   //write gain min
		}
	}
	WRITE_BOARD(Range_Address , iRangeCounter);   //write Range to load Cal-Tables
	//Default PAS Calibration in Jupiter
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[2]); // measure FVhigh with minimium gain
	if (iPasChannel)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V ,0x3FF);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , 0x3FF);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V , 0x3FF);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , 0x3FF);   //write gain min
		}
	}
	WRITE_BOARD(Range_Address , iRangeCounter);   //write Range to laod Cal-Tables
	//Default PAS Calibration in Jupiter
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[3]); // measure FVhigh with max gain

	//Calculate Gain in the PAS
	Gain2 = (FvPasHigh-FvPasLow)/(MeasurePAS[2]-MeasurePAS[0]); // this is the minimum gain (0x000)
	Gain1 = (FvPasHigh-FvPasLow)/(MeasurePAS[3]-MeasurePAS[1]); // this is the maximum gain (0x3ff)
	Gain_Resolution = (Gain2-Gain1)/1023.0;
	Pas_Gain = 0x3FF - (((int)((1-Gain1)/Gain_Resolution)) & 0x3FF);
	//Write Gain In the PAS
	if (iPasChannel)
	{   //Pas_Gain = Pas_Gain + 4;
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V , Pas_Gain);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , Pas_Gain);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V ,Pas_Gain);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , Pas_Gain);   //write gain min
		}
	}

	//Calculate Offset Course (Calculate on 0 point
	FvPasLow = 0;
	inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasLow);
	inst()->getVForce(sig(),FvPasLow);  // ... and readback to get exact value

	//Minimum Offset
	if (iPasChannel)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_OffsetCourse_6V , 0x000);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_OffsetCourse_3V , 0x000);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_OffsetCourse_6V ,0x000);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_OffsetCourse_3V , 0x000);   //write gain min
		}
	}
	WRITE_BOARD(Range_Address , iRangeCounter);   //write Range to load Cal-Tables
	//Default PAS Calibration in Jupiter
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[4]); // measure FVlow with minimium offset

	//Maximum OffsetWriteJupiterPasHexCalFactor(channel,iRangeCounter, 0x01008000);			 //Default Cal
	if (iPasChannel)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_OffsetCourse_6V , 0x3FF);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_OffsetCourse_3V , 0x3FF);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_OffsetCourse_6V ,0x3FF);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_OffsetCourse_3V , 0x3FF);   //write gain min
		}
	}
	WRITE_BOARD(Range_Address , iRangeCounter);   //write Range to load Cal-Tables
	//Default PAS Calibration in Jupiter
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);
	getDMM()->readMeter(MeasurePAS[5]); // measure FVlow with maximium offset

	Offset_Resolution = (MeasurePAS[5]-MeasurePAS[4])/1023.0;
	Pas_Offset = (((int)((FvPasLow - MeasurePAS[4])/Offset_Resolution)) & 0x3FF);

	// save correction factors on channelnumber +2 (directly after actual channel numbers
	if(iRangeCounter==0)
	{
		ActualHDVICalDataset[board()]->SetCalValue(iPasChannel+2,HDVI_CF_PAS_R1_GC,(double)Pas_Gain);//PasGain);
		ActualHDVICalDataset[board()]->SetCalValue(iPasChannel+2,HDVI_CF_PAS_R1_GF,(double)0x200);
		ActualHDVICalDataset[board()]->SetCalValue(iPasChannel+2,HDVI_CF_PAS_R1_OC,(double)Pas_Offset);
		ActualHDVICalDataset[board()]->SetCalValue(iPasChannel+2,HDVI_CF_PAS_R1_OF,(double)0x200);
	}
	else
	{
		ActualHDVICalDataset[board()]->SetCalValue(iPasChannel+2,HDVI_CF_PAS_R2_GC,(double)Pas_Gain);//PasGain);
		ActualHDVICalDataset[board()]->SetCalValue(iPasChannel+2,HDVI_CF_PAS_R2_GF,(double)0x200);
		ActualHDVICalDataset[board()]->SetCalValue(iPasChannel+2,HDVI_CF_PAS_R2_OC,(double)Pas_Offset);
		ActualHDVICalDataset[board()]->SetCalValue(iPasChannel+2,HDVI_CF_PAS_R2_OF,(double)0x200);
	}

	// disconnect pas from calbus
	WRITE_BOARD(CSCHDVI_IC_GangRelays, 0x0);
	// reconnect some stuff
	WRITE_BOARD(REG_CAL_LOCAL,Backup_CALLoad);
	//inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_62k_Ohm));	// djs: adapted for RevE.
	//inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));	//
	PhxUtils::DmdBus_waitMilliSecDly(slot(),10);

	return failed;
}


int CSHDVIChannelCalibration::FindOptimalPasCalChannel(int iPasChannel, int iRangeCounter)
{
  // measures all channels to find the optimal jupiter which can be used for calibrating the pas itself.
  // criteria: the channel most nearby the average gain
  // iPasCHannel is the 1st channel which is measured.

	double dblVPasHi[]={3.0,6.0};
	double FvPasLow, FvPasHigh; //the values set by the software

	// array for storing high and low measurement values.
	double dblMeasPasLow[HDVI_NUMBEROFCHANNELS];
	double dblMeasPasHigh[HDVI_NUMBEROFCHANNELS];
	double dblCalcPasGain[HDVI_NUMBEROFCHANNELS];
	double dblAvgGain;
	double Pas_Gain,Pas_Offset;

	int iLowestGainCh = -1, iHighestGainCh = -1;
	int iMostNearbyCh;

	int iActChannel = iPasChannel;

	//initalize dblCalcPasGain
	for(int i = 0 ; i < HDVI_NUMBEROFCHANNELS ; ++i)
		dblCalcPasGain[i] = 0.0;
	
	
	// configure the DMM
	getDMM()->confVoltRng(A3458A_tenVolt, 1);
	getDMM()->setNPLC(A3458A_Volt, DMM_NPLC);

	setChannel(iPasChannel);	// select 1st  even or odd channel
	inst()->select(sig());

	// read pas correction values and set them into pas memory.
	// save correction factors on channelnumber +2 (directly after actual channel numbers
	if(iRangeCounter==0)
	{
		ActualHDVICalDataset[board()]->GetCalValue((iPasChannel&1)+2,HDVI_CF_PAS_R1_GC,Pas_Gain);
		ActualHDVICalDataset[board()]->GetCalValue((iPasChannel&1)+2,HDVI_CF_PAS_R1_OC,Pas_Offset);
	}
	else
	{
		ActualHDVICalDataset[board()]->GetCalValue((iPasChannel&1)+2,HDVI_CF_PAS_R2_GC,Pas_Gain);
		ActualHDVICalDataset[board()]->GetCalValue((iPasChannel&1)+2,HDVI_CF_PAS_R2_OC,Pas_Offset);
	}

	if (iPasChannel)
	{   //Pas_Gain = Pas_Gain + 4;
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_6V , (int)Pas_Gain);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_GainCourse_3V , (int)Pas_Gain);   //write gain min
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_6V ,(int)Pas_Gain);   //write gain min
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_GainCourse_3V , (int)Pas_Gain);   //write gain min
		}
	}

	//Minimum Offset
	if (iPasChannel)
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_B_OffsetCourse_6V , (int)Pas_Offset);
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_B_OffsetCourse_3V , (int)Pas_Offset);
		}
	}
	else
	{
		if (iRangeCounter)
		{
			WRITE_BOARD(CSCHDVI_PAS_A_OffsetCourse_6V ,(int)Pas_Offset);
		}
		else
		{
			WRITE_BOARD(CSCHDVI_PAS_A_OffsetCourse_3V , (int)Pas_Offset);
		}
	}

	//Initialize All Channels
	for(iActChannel=iPasChannel;iActChannel<(signed)HDVI_NUMBEROFCHANNELS;iActChannel+=2)
	{
		setChannel(iActChannel);	// select channel
		inst()->select(sig());

		inst()->setVForce(sig(),dblVPasHi[iRangeCounter],0.0);

		WRITE_BOARD(REG_FORCE_SENSE_CONN, 0x0002); // open EF-FB
		waitForHdviReady();
		WRITE_BOARD(REG_MEAS_UNIT,0xC5);	// set PAS sense to Force B.
		waitForHdviReady();
	}

	// set calibration values
	FvPasLow  = 0.05 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);
	FvPasHigh = 0.95 * (dblVPasHi[iRangeCounter] + 0.01 + (iRangeCounter * 0.01)) - 0.01 - (iRangeCounter * 0.01);

	setChannel(iPasChannel);	// select 1st channel
	inst()->select(sig());

	inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasHigh); // set pas to lowest value
	inst()->getVForce(sig(),FvPasHigh);  // ... and readback to get exact value

	// all jupiters are configured, now we must set up the lowest voltage, and then connect each jupiter to the calbus, to measure the value
	for(iActChannel=iPasChannel;iActChannel<(signed)HDVI_NUMBEROFCHANNELS;iActChannel+=2)
	{
		setChannel(iActChannel);	// select channel
		inst()->select(sig());
		// set default calfactor
		// set initial gain and offset values in jupiter
		WRITE_BOARD(REG_CAL_STDAC_U,0x1040); // upper dac bits
		WRITE_BOARD(REG_CAL_STDAC_M,0x910); // middle dac bits
		WRITE_BOARD(REG_OFFSET_FI,0x7FFF); // fi gain
		WRITE_BOARD(REG_GAIN_FI,0x7FFF); // fi offset
		WRITE_BOARD(REG_LEVEL_FI,0x8000); // write PAS offset value (in jupiter FI level )
		WRITE_BOARD(REG_EXT_DAC_GAIN,0x100); // write Pas Gain to initial value.
		WriteJupiterPasHexCalFactor(iActChannel,iRangeCounter, 0x01008000);//Default Cal
		WRITE_BOARD(REG_FORCE_SENSE_CONN, 0xC003); // close EF-FB
		WRITE_BOARD(REG_MEAS_UNIT,0xC7);	// set PAS sense to ext sense.
		waitForHdviReady();
		PhxUtils::DmdBus_waitMilliSecDly(slot(),10); // wait until stable
		// do a measurement with the agilent
		getDMM()->readMeter(dblMeasPasHigh[iActChannel]);
		WRITE_BOARD(REG_MEAS_UNIT,0xC5);	// set PAS sense to ForceB.
		WRITE_BOARD(REG_FORCE_SENSE_CONN, 0xC002); // open EF-FB
		waitForHdviReady();
	}

	setChannel(iPasChannel);	// select 1st channel
	inst()->select(sig());
	inst()->setVForce(sig(),dblVPasHi[iRangeCounter],FvPasLow); // set pas to lowest value
	inst()->getVForce(sig(),FvPasLow);  // ... and readback to get exact value
	WRITE_BOARD(REG_CAL_STDAC_U,0x1040); // upper dac bits
	WRITE_BOARD(REG_CAL_STDAC_M,0x910); // middle dac bits
	WRITE_BOARD(REG_OFFSET_FI,0x7FFF); // fi gain
	WRITE_BOARD(REG_GAIN_FI,0x7FFF); // fi offset
	WriteJupiterPasHexCalFactor(iActChannel,iRangeCounter, 0x01008000);//Default Cal
	WRITE_BOARD(REG_LEVEL_FI,0x8000); // write PAS offset value (in jupiter FI level )
	WRITE_BOARD(REG_EXT_DAC_GAIN,0x100); // write Pas Gain to initial value.
	waitForHdviReady();
	// all jupiters are configured, now we must set up the lowest voltage, and then connect each jupiter to the calbus, to measure the value
	for(iActChannel=iPasChannel;iActChannel<(signed)HDVI_NUMBEROFCHANNELS;iActChannel+=2)
	{
		setChannel(iActChannel);	// select channel
		inst()->select(sig());
		// set default calfactor
		// set initial gain and offset values in jupiter
		WRITE_BOARD(REG_CAL_STDAC_U,0x1040); // upper dac bits
		WRITE_BOARD(REG_CAL_STDAC_M,0x910); // middle dac bits
		WRITE_BOARD(REG_OFFSET_FI,0x7FFF); // fi gain
		WRITE_BOARD(REG_GAIN_FI,0x7FFF); // fi offset
		WriteJupiterPasHexCalFactor(iActChannel,iRangeCounter, 0x01008000);//Default Cal
		WRITE_BOARD(REG_LEVEL_FI,0x8000); // write PAS offset value (in jupiter FI level )
		WRITE_BOARD(REG_EXT_DAC_GAIN,0x100); // write Pas Gain to initial value.
		WRITE_BOARD(REG_FORCE_SENSE_CONN, 0xC003); // close EF-FB
		WRITE_BOARD(REG_MEAS_UNIT,0xC7);	// set PAS sense to ext sense.
		waitForHdviReady();
		PhxUtils::DmdBus_waitMilliSecDly(slot(),10); // wait until stable
		// do a measurement with the agilent
		getDMM()->readMeter(dblMeasPasLow[iActChannel]);
		WRITE_BOARD(REG_MEAS_UNIT,0xC5);	// set PAS sense to ForceB.
		WRITE_BOARD(REG_FORCE_SENSE_CONN, 0xC002); // open EF-FB

		// calculate gain and save this
		if(dblMeasPasHigh[iActChannel] != dblMeasPasLow[iActChannel])
		{
			dblCalcPasGain[iActChannel] = (FvPasHigh - FvPasLow) / (dblMeasPasHigh[iActChannel] - dblMeasPasLow[iActChannel]);
		}

		// find out if this is the lowest or the highest gain we have.
		if(iActChannel==iPasChannel)
		{
			// the first channel, so just save gain values.
			iLowestGainCh = iPasChannel;
			iHighestGainCh = iPasChannel;
		}
		else
		{
			// check if the actual gain is smaller than the stored channel
			if(dblCalcPasGain[iActChannel]<dblCalcPasGain[iLowestGainCh])
			{
				iLowestGainCh = iActChannel;
			}
			if(dblCalcPasGain[iActChannel]>dblCalcPasGain[iHighestGainCh])
			{
				iHighestGainCh = iActChannel;
			}
		}

	}

	// we now know which channel has the lowest and which one has the highest gain, so we can calculate the average
	dblAvgGain = (dblCalcPasGain[iLowestGainCh] + dblCalcPasGain[iHighestGainCh])/2.0;
	// now find the channel which is most nearby
	for(iActChannel=iPasChannel;iActChannel<(signed)HDVI_NUMBEROFCHANNELS;iActChannel+=2)
	{
		if(iActChannel==iPasChannel)
		{
			iMostNearbyCh = iPasChannel;
		}
		else
		{
			if( fabs(dblAvgGain - dblCalcPasGain[iActChannel]) < fabs(dblAvgGain - dblCalcPasGain[iMostNearbyCh]) )
			{
				iMostNearbyCh = iActChannel;
			}
		}
	}
	// we now know which channel is the best one.

	WRITE_BOARD( CSCHDVI_IC_GangRelays, 0x0);	 // incase the PAS was connected directly
	PhxUtils::DmdBus_waitMilliSecDly(slot(),20);

	return iMostNearbyCh;
}
