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
#include "CSCHDVIDiagAlarmCheck.h"
#include "PhxUtils.h"

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];


std::string Alarm_Check_Diagnostics::getBuildDate()
{
	return __DATE__;
}

std::string Alarm_Check_Diagnostics::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 Alarm_Check_Diagnostics::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void Alarm_Check_Diagnostics::UpdateCharParams()
{
}

bool Alarm_Check_Diagnostics::test()
{
	int index = 0;

	bool result,isBusy;
	int Kelvin_Check,OTemp_Check,VClamp_Check,IClamp_Check;
	int DPS_No;
	csc::UINT32 iTimeoutCounter;
	csc::UINT32 Status_Reg,Alarm_Reg;
	char errmsg[500];
	csc::UINT32 baseaddr,caladdr;
	bool reset_pushed;

	const char *testName = "Check alarms";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	result = true;
	int ret;

	//load default-Cal
	 //Fill Measurement Cal-Memory with unique offset data and Gain=0
	inst()->writeReg(slot(),0x800008,0x88);
	FOR_EACH_SEL_CH(DPS_No)
	{
		baseaddr = 0xA00000 | (DPS_No << 10);

		inst()->writeReg(slot(), baseaddr | 0x1B0, 0x7FFF);               //I-Clamp Offset (3V)
		inst()->writeReg(slot(), baseaddr | 0x1B4, 0x7FFF);               //I-Clamp Gain (3V)
		inst()->writeReg(slot(), baseaddr | 0x1B8, 0x7FFF);               //I-Clamp Offset (6V)
		inst()->writeReg(slot(), baseaddr | 0x1BC, 0x7FFF);               //I-Clamp Gain (6V)

		for(caladdr = 0x0100; caladdr <= 0x011C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, 0x7FFF);
		}

		for(caladdr = 0x0140; caladdr <= 0x015C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, 0x7FFF);
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	}
	inst()->writeReg(slot(),CSCHDVI_VIS_TestCommand,        0x0008);   // @@ Load static Cal
	inst()->writeReg(slot(),CSCHDVI_VIS_Measurement_Config, 0x5000);   // @@ Connect ADC single ended
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

	//Select All DPS's
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
	inst()->reset(sig(), RESET_ALL);
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
	inst()->writeReg(slot(),  CSCHDVI_VIS_TestCommand, 0x50);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
	//Check if one of the DPS's generate an Alarm
	if (Status_Reg & 0x20)
	{
		inst()->writeReg(slot(),  CSCHDVI_VIS_TestCommand,    0x5000);    // @@ Connect ADC single ended
		inst()->writeReg(slot(),  CSCHDVI_Temp_Alarm_Control, 0x0003);    // @@ Temperature compensation
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		FOR_EACH_SEL_CH(DPS_No)
		{
			//Select Channel
			setChannel(DPS_No);
			inst()->select(sig());

			inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
			sprintf(errmsg,"DPS%2d Illegal Alarm Present (Reg CSCHDVI_VIS_AlarmStatus = %4.4x)", DPS_No, (int)Alarm_Reg);
			m_dlog->DLogFailMessage(slot(), 0, 0, errmsg, "");
			if (Alarm_Reg)
			{
				ReportMsrmntResult(keTR_FAILED);
			}
			else
			{
				ReportMsrmntResult(keTR_PASSED);
			}
		}
		result = false;
		return 0;  //Exit the test!!!!
	}

	//Connect the external-Sense to GND thru a 1k Load
	inst()->writeReg(slot(),CSCHDVI_IC_CALLoad,CALLOAD_1k_Ohm | CALLOAD_VIHiS | CALLOAD_VIHiF);
	FOR_EACH_SEL_CH(DPS_No)
	{
		index=0;
		//Select Channel
		setChannel(DPS_No);
		inst()->select(sig());
		inst()->writeReg(slot(),  CSCHDVI_VIS_ForceSence, 0xC000);   //Connect DGS to GND

		//================== Check Temperature Alarm ==========================
		OTemp_Check = 0x00;
		inst()->writeReg(slot(),  CSCHDVI_VIS_TemperatureAlarm, 0x1F);	//Force Temperature Alarm

		//Check if alarm is in status Register.
		iTimeoutCounter = 20;
		inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		while(((Status_Reg & 0x20)!=0x20)&&(iTimeoutCounter>0))
		{
			iTimeoutCounter--;
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
			inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		}
		if (iTimeoutCounter==0)
		{
			OTemp_Check = OTemp_Check | 0x01;
		}

		//Check latched status
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x04) != 0x4)
		{
			OTemp_Check = OTemp_Check | 0x02;
		}

		//Check if register in Jupiter is correct
		inst()->writeReg(slot(),  CSCHDVI_VIS_TestCommand, 0x0800);

		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmControl, Alarm_Reg);
		if ((Alarm_Reg & 0xF800) != 0xA000)
		{
			OTemp_Check = OTemp_Check | 0x04;
		}

		//Remove Alarm
		inst()->writeReg(slot(),  CSCHDVI_VIS_TemperatureAlarm, 0x10);	//Remove Force Temperature Alarm

		//Check latched status
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x14) != 0x14)
		{
			OTemp_Check = OTemp_Check | 0x08;
		}

		//Remove Alarm
		inst()->writeReg(slot(),  CSCHDVI_VIS_TestCommand, 0x40);	//Clear Alarm

		//Check latched status
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x1F) != 0x0)
		{
			OTemp_Check = OTemp_Check | 0x10;
		}

		//Check status register
		inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		if ((Status_Reg & 0x20) != 0x0)
		{
			OTemp_Check = OTemp_Check | 0x20;
		}

		ret = ReportMsrmntResultOSI(
					getTestID(index),
					getCurrentTaskName(),
					U_HEX32,
					0x00,
					OTemp_Check,
					0x00,
					"Check Temperature Alarm");
		++index;
		if(ret == keTR_FAILED)
		{
			result = false;
		}
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return 0;  //return UDS::RESET;
		}


		//================== Check Kelvin Alarm ==========================
			Kelvin_Check = 0x00;
		//Connect external-Sense to V-FB
		inst()->writeReg(slot(),  CSCHDVI_IC_ICStatus2, 0xC);      //Do not Local Sense
		inst()->writeReg(slot(),  CSCHDVI_VIS_MonitorFeedback, 0x380);

			inst()->setForceMode(sig(), CSC::DMD::VFIM);
		inst()->setVForce(sig(),3.6,1.2);
		inst()->setILimitHi(sig(),0.100,0.128);
		inst()->setILimitLo(sig(),-0.100,0.128);
		inst()->turnOn(sig());

		inst()->enableAlarm(sig(),CSC::DMD::HDVI_KELVIN);

		//Check if alarm is in status Register.
		iTimeoutCounter = 20;
		inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		while(((Status_Reg & 0x20)!=0x20)&&(iTimeoutCounter>0))
		{
			iTimeoutCounter--;
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
			inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		}
		if (iTimeoutCounter==0)
		{
			Kelvin_Check = Kelvin_Check | 0x01;
		}

		//Check latched status
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x8) != 0x8)
		{
			Kelvin_Check = Kelvin_Check | 0x02;
		}

		//Remove Alarm
		inst()->writeReg(slot(),  CSCHDVI_VIS_MonitorFeedback, 0x200);	//Remove Kelvin Alarm

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x8) != 0x8)
		{
			Kelvin_Check = Kelvin_Check | 0x04;
		}

		//Remove Alarm
		inst()->writeReg(slot(),  CSCHDVI_VIS_TestCommand, 0x40);	//Clear Alarm

		//Check latched status
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x1F) != 0x0)
		{
			Kelvin_Check = Kelvin_Check | 0x08;
		}

		//Check status register
		inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		if ((Status_Reg & 0x20) != 0x0)
		{
			Kelvin_Check = Kelvin_Check | 0x10;
		}

		inst()->disableAlarm(sig(),CSC::DMD::HDVI_KELVIN);

		ret = ReportMsrmntResultOSI(
					getTestID(index),
					getCurrentTaskName(),
					U_HEX32,
					0x00,
					Kelvin_Check,
					0x00,
					"Check Kelvin Alarm");
		++index;
		if(ret == keTR_FAILED)
		{
			result = false;
		}
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return 0;  //return UDS::RESET;
		}


		//================== Check VClamp Alarm ==========================
		VClamp_Check = 0x00;
			inst()->setForceMode(sig(), CSC::DMD::IFVM);
		inst()->setIForce(sig(),0.008,VIS_IRANGE_8mA);
		inst()->setVClampHi(sig(),VIS_VRANGE_3V6, 1.0);
		inst()->setVClampLo(sig(),VIS_VRANGE_3V6, -1.0);
		inst()->turnOn(sig());

		//Check if alarm is in status Register.
		iTimeoutCounter = 20;
		inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		while(((Status_Reg & 0x20)!=0x20)&&(iTimeoutCounter>0))
		{
			iTimeoutCounter--;
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
			inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		}
		if (iTimeoutCounter==0)
		{
			VClamp_Check = VClamp_Check | 0x01;
		}

		//Check latched status
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x1F) != 0x1)
		{
			VClamp_Check = VClamp_Check | 0x02;
		}

		//Remove Alarm
		inst()->turnOff(sig());					//Remove VClamp Alarm
		inst()->setForceMode(sig(), CSC::DMD::VFVM);

		//Check latched status
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x1F) != 0x1)
		{
			VClamp_Check = VClamp_Check | 0x04;
		}

		//Remove Alarm
		inst()->writeReg(slot(),  CSCHDVI_VIS_TestCommand, 0x40);	//Clear Alarm

		//Check latched status
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x1F) != 0x0)
		{
			VClamp_Check = VClamp_Check | 0x08;
		}

		//Check status register
		inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		if ((Status_Reg & 0x20) != 0x0)
		{
			VClamp_Check = VClamp_Check | 0x10;
		}

		ret = ReportMsrmntResultOSI(
					getTestID(index),
					getCurrentTaskName(),
					U_HEX32,
					0x00,
					VClamp_Check,
					0x00,
					"Check VClamp Alarm");
		++index;
		if(ret == keTR_FAILED)
		{
			result = false;
		}
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return 0;  //return UDS::RESET;
		}

		//================== Check IClamp Alarm ==========================
		IClamp_Check = 0x00;
		inst()->setForceMode(sig(), CSC::DMD::VFIM);
		inst()->setVForce(sig(),VIS_VRANGE_7V, 4.0);
		inst()->setIClampSrc(sig(),0.1,0.008);
		inst()->setIClampSink(sig(),0.1,0.008);

		inst()->turnOn(sig());

		//Connect 1k Ohm on the external bus
		inst()->writeReg(slot(),  CSCHDVI_VIS_ForceSence, 0x3);
		//Connect external-Sense to V-FB
		inst()->writeReg(slot(),CSCHDVI_VIS_MonitorFeedback, 0x380);
		inst()->writeReg(slot(),CSCHDVI_IC_CALLoad,CALLOAD_4_Ohm | CALLOAD_AD_Hi | CALLOAD_VIHiS | CALLOAD_VIHiF);	//Connect 4 Ohm


		//Check if alarm is in status Register.
		iTimeoutCounter = 20;
		inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		while(((Status_Reg & 0x20)!=0x20)&&(iTimeoutCounter>0))
		{
			iTimeoutCounter--;
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
			inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		}
		if (iTimeoutCounter==0)
		{
			IClamp_Check = IClamp_Check | 0x01;
		}

		//Check latched status
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x1F) != 0x2)
		{
				IClamp_Check = IClamp_Check | 0x02;
		}

		//Remove Alarm by disconnect the load
		//Connect 1k Ohm on the external bus
		inst()->writeReg(slot(),CSCHDVI_IC_CALLoad ,0x003);	//disconnect 1 kOhm
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

		//Check latched status
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x1F) != 0x2)
		{
			IClamp_Check = IClamp_Check | 0x04;
		}

		//Remove Alarm
		inst()->writeReg(slot(),  CSCHDVI_VIS_TestCommand, 0x40);	//Clear Alarm

		//Check latched status
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);
		inst()->readReg(slot(),CSCHDVI_VIS_AlarmStatus, Alarm_Reg);
		if ((Alarm_Reg & 0x1F) != 0x0)
		{
			IClamp_Check = IClamp_Check | 0x08;
		}

		//Check status register
		inst()->readReg(slot(),CSCHDVI_IC_ICStatus2, Status_Reg);
		if ((Status_Reg & 0x20) != 0x0)
		{
			IClamp_Check = IClamp_Check | 0x10;
		}

		ret = ReportMsrmntResultOSI(
					getTestID(index),
					getCurrentTaskName(),
					U_HEX32,
					0x00,
					IClamp_Check,
					0x00,
					"Check IClamp Alarm");
		++index;
		if(ret == keTR_FAILED)
		{
			result = false;
		}
		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return 0;  //return UDS::RESET;
		}

		//Disconnect external-Sense to V-FB
		inst()->writeReg(slot(),  CSCHDVI_VIS_MonitorFeedback, 0x200);
		inst()->writeReg(slot(),  CSCHDVI_VIS_ForceSence, 0x2);
		inst()->turnOff(sig());
	}

	//Disconnect the external-Sense to GND thru a 1k Load
	inst()->writeReg(slot(),CSCHDVI_IC_CALLoad,0x0);

	reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed)
	{
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return keTR_ABORTED;  //return UDS::RESET;
	}

	// All measurements have been done
	// Decide what to return Pass or Fail and...
	setResult(result);

	return result;
}

