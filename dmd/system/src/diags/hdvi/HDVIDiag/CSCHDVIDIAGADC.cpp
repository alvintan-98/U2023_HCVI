//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include <math.h>
#include "CSCHDVIDIAGADC.h"
#include "PhxUtils.h"

/*
 * Jan 15th 2010, RGB: Changed for Write Enable bits (indicated by @@ )
*/

//version stuff
#define __CSCHDVIVERSION "$Rev: 877 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagADC::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagADC::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagADC::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void HDVIDiagADC::UpdateCharParams()
{
}

bool HDVIDiagADC::test()
{
	/* For all channels:
	 * - set the channel in VFVM mode
	 * - set a VForce of 1V, 7V range
	 * - set the multiplier to 1
	 * - measure and judge the result
	 * - set the multiplier to 2
	 * - measure and judge the result
	 * - set the multiplier to 4
	 * - measure and judge the result
	 * - set the multiplier to 8
	 * - measure and judge the result
	 * - Do the same for a VForce of -1V, 7V range
	 * - set the diagnostics of the jupiter to ground
	 * - measure the noise floor over 1k samples (avg, abs max)
	 */
	double result;
	int ret;
	bool Passed;
	char szbuffer[100];
	vector<double> measBuffer;
	Passed = true;
	int channel;
	bool reset_pushed;
	double min, max, Accuracy;

	const char *testName = "ADC Checker";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	//Init whole hdvi board
	selectAllChannels();
	inst()->select(sig());

	inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config, 0x4510);    // @@ Connect all to Cal-Bus and MUL=0
	inst()->writeReg(slot(), CSCHDVI_IC_CALRelays, 0x000000);		//Disconnect the Cal-Bus
	inst()->writeReg(slot(), CSCHDVI_IC_CALLoad, 0x200040);		//Short input of ADC circuit
	inst()->writeReg(slot(), CSCHDVI_IC_GangRelays, 0x0);
	waitForHdviReady();

	Accuracy = 0.005;
	for(channel = firstChannel(); channel <= lastChannel(); channel+=8)
	{
		for(int multiplier = 0; multiplier < 4; ++multiplier)
		{
			setChannel(channel);
			inst()->select(sig());
			// force multiplier to 1x in the driv    //Init whole hdvi board
			inst()->setForceMode(sig(), CSC::DMD::VFVM); // multiplier 1 or 2
			inst()->setVForce(sig(),7,0);                // multiplier 1

			min = 1000;
			max = -1000;
			sprintf(szbuffer, "Stability ADC; %d; M; %d; Short ADC", channel/8, multiplier);

			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
			for(int i = 0; i < 1000; ++i)
			{
				inst()->getRawADC(sig(), multiplier, true, 2, result);

				if(result < min) 
				{
					min = result;
				}
				if(result > max)
				{
					max = result;
				}
			}
			//SPR 134299 - NOTE: The limits have been changed from one-sided
			//i.e. 0 -> VALUE to -VALUE -> +VALUE.  These tests were getting
			//very low Cpk values (1.0 to 1.5) due to most measurements clustering
			//around 0.0.
			ret = ReportMsrmntResultOSI(
			getTestID(TN_SUBTESTNR_OFFSET + multiplier),
							getCurrentTaskName(),
							U_NULL, //0,
							-Accuracy,
							(max - min),
							Accuracy,
							szbuffer);

			if (ret == keTR_FAILED)
			{
				Passed = false;
			}

			if (m_iAction == keCMD_REPEAT_MEASUREMENT)
			{
				m_dlog->DLogTestMessage(1, "Repeating the measurement");
				continue;
			}

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return Passed;  //return UDS::RESET;
			}
		}
	}

	inst()->writeReg(slot(), CSCHDVI_IC_CALLoad, 0x0);

	//Init whole hdvi board
	selectAllChannels();
	inst()->select(sig());

	inst()->reset(sig(), RESET_ALL);
	inst()->writeReg(slot(), 0x80101C, 0x20); //Set DPS on Fast
	inst()->setForceMode(sig(), CSC::DMD::VFVM);        // multiplier 1 or 2
	inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x2000);
	inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback, 0xC07);
	inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0xC000);
	inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config, 0x5000);  // @@  Connect ADC single ended
	waitForHdviReady();

	for(channel = firstChannel(); channel <= lastChannel(); channel+=1)
	{
		for(int multiplier = 0; multiplier < 4; ++multiplier)
		{
			setChannel(channel);
			inst()->select(sig());

			min = 1000;
			max = -1000;
			sprintf(szbuffer, "Stability ADC; %d; M; %d; Diag GND", channel/8, multiplier);
			waitForHdviReady();

			for(int i = 0; i < 1000; ++i)
			{
				inst()->getRawADC(sig(), multiplier+0x0, false, 2, result);
				if(result < min)
				{
					min = result;
				}
				if(result > max)
				{
					max = result;
				}
			}
			//SPR 134299 - NOTE: The limits have been changed from one-sided
			//i.e. 0 -> VALUE to -VALUE -> +VALUE.  These tests were getting
			//very low Cpk values (1.0 to 1.5) due to most measurements clustering
			//around 0.0.
			ret = ReportMsrmntResultOSI(
								getTestID((5 * TN_SUBTESTNR_OFFSET) + multiplier),
								getCurrentTaskName(),
								U_NULL, //0,
								-Accuracy,
								(max - min),
								Accuracy,
								szbuffer);

			if (ret == keTR_FAILED)
			{
				Passed = false;
			}

			if (m_iAction == keCMD_REPEAT_MEASUREMENT)
			{
				m_dlog->DLogTestMessage(1, "Repeating the measurement");
				continue;
			}

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return Passed;  //return UDS::RESET;
			}
		}
	}

	inst()->writeReg(slot(), CSCHDVI_IC_CALLoad, 0x0);

	//Reset whole hdvi board
	selectAllChannels();
	inst()->select(sig());

	//inst()->reset(sig(), RESET_ALL);
	inst()->writeReg(slot(), CSCHDVI_VIS_SlewRateOptions, 0x20); //Set DPS on Fast
	inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config, 0x5000);  // @@  Connect ADC single ended
	waitForHdviReady();

	//Check TJ ADC
	csc::UINT32 lval,hval;
	double VaTj,VbTj;
	signed int reshex;
	double V_Temp,TJ_Temp;

	FOR_EACH_SEL_CH(channel)
	{
		setChannel(channel);
		inst()->select(sig());

		sprintf(szbuffer, "Check TJ-ADC for Channel; %d;", channel);

		// force multiplier to 1x in the driver
		inst()->setForceMode(sig(), CSC::DMD::VFVM); // multiplier 1 or 2

		inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0xC000); 			//Connect C-Bit
		inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback, 0x7);			//Monitor pin on diagnostics

		// *********************** Read VTemp ******************************************
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x0A00 | 0x2000);       //set diagnostic to vtemp
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config, 0x01A0);		// @@ Measure Average=1024
		inst()->writeReg(slot(), CSCHDVI_VIS_StartMeasurement,   0x0001);		// @@ Start Measure
		waitForHdviReady();

		inst()->readReg(slot(),CSCHDVI_VIS_MeasuredValueLow, lval);
		inst()->readReg(slot(),CSCHDVI_VIS_MeasuredValueHigh, hval);
		reshex = ((lval | (hval << 16)) >> 2);
		// create a signed long
		reshex = (reshex & 0x20000) ? 0xFFFC0000 | reshex : reshex & 0x0003FFFF;

		V_Temp = ((double)reshex) * ((20/65535.0) / 4.0);

		// *********************** Read Va-Tj ******************************************
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000);       //set diagnostic to vtemp
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config, 0x01A0);		// @@ Measure Average=1024
		inst()->writeReg(slot(), CSCHDVI_VIS_StartMeasurement,   0x0001);		// @@ Start Measure
		waitForHdviReady();

		inst()->readReg(slot(),CSCHDVI_VIS_MeasuredValueLow, lval);
		inst()->readReg(slot(),CSCHDVI_VIS_MeasuredValueHigh, hval);
		reshex = ((lval | (hval << 16)) >> 2);
		// create a signed long
		reshex = (reshex & 0x20000) ? 0xFFFC0000 | reshex : reshex & 0x0003FFFF;

		VaTj = ((double)reshex) * ((20/65535.0) / 4.0);

		//*********************** Read Vb-Tj ******************************************
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000);       //set diagnostic to vtemp
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config, 0x01A0);		// @@ Measure Average=1024
		inst()->writeReg(slot(), CSCHDVI_VIS_StartMeasurement,   0x0001);		// @@ Start Measure
		waitForHdviReady();

		inst()->readReg(slot(),CSCHDVI_VIS_MeasuredValueLow, lval);
		inst()->readReg(slot(),CSCHDVI_VIS_MeasuredValueHigh, hval);
		reshex = ((lval | (hval << 16)) >> 2);
		// create a signed long
		reshex = (reshex & 0x20000) ? 0xFFFC0000 | reshex : reshex & 0x0003FFFF;

		VbTj = ((double)reshex) * ((20/65535.0) / 4.0);

		//******************************************************************************

		V_Temp = (VaTj-VbTj)*10;

		//SPR 134299 - We can't have limits chaging with temperature
		//as this gives us incorrect Cpk values.  Picked high and low
		//limits based on emperical data (observed mean of 1.5).
		double V_Temp_LO = 0.5;
		double V_Temp_HI = 2.5;

		if(!HWREV_3_OR_NEWER)
		{
			if (channel%2 == 0)
			{
				V_Temp=V_Temp * -1;
			}
		}

		inst()->readReg(slot(),0x801104, lval);
		lval = lval >> 5;   // from 3.17 and higher more samples are taken and returned back.

		TJ_Temp = lval*(3.3/1024);

		ret = ReportMsrmntResultOSI(
									getTestID(10 * TN_SUBTESTNR_OFFSET),
									getCurrentTaskName(),
									U_NULL, //0,
									V_Temp_LO,
									TJ_Temp,
									V_Temp_HI,
									szbuffer);

		if (ret == keTR_FAILED)
		{
			Passed = false;
		}

		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			m_dlog->DLogTestMessage(1, "Repeating the measurement");
			continue;
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed) 
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return Passed;  //return UDS::RESET;
		}
	}
	//Reset whole hdvi board
	selectAllChannels();
	inst()->select(sig());
	inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x2000);    //Disable diagnostics pin
	inst()->writeReg(slot(), CSCHDVI_VIS_SlewRateOptions, 0x20);      //Set DPS on Fast
	waitForHdviReady();
	FOR_EACH_SEL_CH(channel)
	{
		setChannel(channel);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		inst()->setForceMode(sig(), CSC::DMD::VFVM);
		inst()->setVForce(sig(), 7.0,0);
		inst()->setSampleAverageCount(sig(), 1);
		inst()->turnOn(sig());
		inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback, 0x280);                 //Set Sense to ForceB
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x5);                   //Set MV to ForceB ipcv Sense
		inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0xC000);                     //CBit
		waitForHdviReady();

		int multiplier = 0;
		for(double vforce = 7; vforce >= -7; vforce -= 14) // multiplier 8 * 1.25V = 10V = max ADC => keep some reserve so use 1
		{
			inst()->setVForce(sig(), 7.0, vforce);

			sprintf(szbuffer, "ADC Function Jupiter; %d;", channel);
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
			inst()->measure(sig(), result);
			result /= (1 << multiplier);
			if(vforce >=0)
			{
				ret = ReportMsrmntResultOSI(
							getTestID( 20 * TN_SUBTESTNR_OFFSET),
							getCurrentTaskName(),
							U_NULL,//vforce,
							vforce * 0.75,
							result,
							vforce * 1.25,
							szbuffer);

				if(ret == keTR_FAILED)
				{
					Passed = false;
				}
			}
			else
			{
				ret = ReportMsrmntResultOSI(
							getTestID( 25 * TN_SUBTESTNR_OFFSET),
							getCurrentTaskName(),
							U_NULL,//vforce,
							vforce * 1.25,
							result,
							vforce * 0.75,
							szbuffer);

				if(ret == keTR_FAILED)
				{
					Passed = false;
				}
			}

			if (m_iAction == keCMD_REPEAT_MEASUREMENT)
			{
				m_dlog->DLogTestMessage(1, "Repeating the measurement");
				vforce+=1;
				continue;
			}

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return Passed;  //return UDS::RESET;
			}
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		}
	}

	//ADC Stability
	//SPR 134299 - NOTE: The limits have been changed from one-sided
	//i.e. 0 -> VALUE to -VALUE -> +VALUE.  These tests were getting
	//very low Cpk values (1.0 to 1.5) due to most measurements clustering
	//around 0.0.
	FOR_EACH_SEL_CH(channel)
	{
		setChannel(channel);
		inst()->setVForce(sig(), 7.0, 1.0);
		inst()->setSampleAverageCount(sig(), 128);

		inst()->writeReg(slot(),CSCHDVI_VIS_MeasBufPointer, 0x0);                   // set Start Pointer to 0
		waitForHdviReady();
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

		// measure the noise of the ADC
		measBuffer.clear();
		for(int i = 0; i < 128; ++i)
		{
			inst()->measure(sig(), result);
		}

		inst()->acquire(sig());
		inst()->getCapturedDataBySite(sig(), 0, measBuffer);

		// determine average and abs max
		double _max = -1000;
		double _min = 1000;
		for(unsigned int i = 0; i < measBuffer.size(); ++i)
		{
			_max = fmax(_max, (measBuffer[i]));
			_min = fmin(_min, (measBuffer[i]));
		}
		cout.flush();
		sprintf(szbuffer, "ADC Stability VRange 7V  Jupiter; %d;", channel);
		ret = ReportMsrmntResultOSI(
						getTestID( 30 * TN_SUBTESTNR_OFFSET + TN_RANGE_OFFSET),
						getCurrentTaskName(),
						U_NULL,//0,
						-0.0036,
						(_max - _min),
						0.0036,
						szbuffer);

		if (ret == keTR_FAILED)
		{
			Passed = false;
		}

		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Unable to repeating the measurement");
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return Passed;  //return UDS::RESET;
		}

		inst()->setVForce(sig(), 3.6, 1.0);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

		// measure the noise of the ADC
		measBuffer.clear();
		for(int i = 0; i < 128; ++i)
		{
			inst()->measure(sig(), result);
		}

		inst()->acquire(sig());
		inst()->getCapturedDataBySite(sig(), 0, measBuffer);

		// determine average and abs max
		_max = -1000;
		_min = 1000;
		for(unsigned int i = 0; i < measBuffer.size(); ++i)
		{
			_max = fmax(_max, (measBuffer[i]));
			_min = fmin(_min, (measBuffer[i]));
		}
		cout.flush();
		sprintf(szbuffer, "ADC Stability VRange 3V6 Jupiter; %d;", channel);
		ret = ReportMsrmntResultOSI(
						getTestID(31 * TN_SUBTESTNR_OFFSET + TN_RANGE_OFFSET),
						getCurrentTaskName(),
						U_NULL,//0,
						-0.0018,
						(_max - _min),
						0.0018,
						szbuffer);

		if (ret == keTR_FAILED)
		{
			Passed = false;
		}

		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Unable to repeating the measurement");
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed) 
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return Passed;  //return UDS::RESET;
		}

		inst()->setVForce(sig(), 1.8, 1.0);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

		// measure the noise of the ADC
		measBuffer.clear();
		for(int i = 0; i < 128; ++i)
		{
			inst()->measure(sig(), result);
		}

		inst()->acquire(sig());
		inst()->getCapturedDataBySite(sig(), 0, measBuffer);

		// determine average and abs max
		_max = -1000;
		_min = 1000;
		for(unsigned int i = 0; i < measBuffer.size(); ++i)
		{
			_max = fmax(_max, (measBuffer[i]));
			_min = fmin(_min, (measBuffer[i]));
		}

		cout.flush();
		sprintf(szbuffer, "ADC Stability VRange 1V8 Jupiter; %d;", channel);
		ret = ReportMsrmntResultOSI(
						(32 * TN_SUBTESTNR_OFFSET),
						getCurrentTaskName(),
						U_NULL,//0,
						-0.001,
						(_max - _min),
						0.001,
						szbuffer);
		if (ret == keTR_FAILED)
		{
			Passed = false;
		}

		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Unable to repeating the measurement");
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed) 
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return Passed;  //return UDS::RESET;
		}
	}

	if(!Passed)
	{
		setFail();
	}

	return Passed;
}
