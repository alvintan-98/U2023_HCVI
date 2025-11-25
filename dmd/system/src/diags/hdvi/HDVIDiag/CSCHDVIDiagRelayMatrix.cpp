//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDiagRelayMatrix.h"
#include "PhxUtils.h"

using namespace std;

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagVISRelayMatrix::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagVISRelayMatrix::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagVISRelayMatrix::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}


void HDVIDiagVISRelayMatrix::UpdateCharParams()
{
}

// THIS TEST CANNOT BE RUN WITH A DIB ATTACHED!
bool HDVIDiagVISRelayMatrix::test()
{
	const double vforce = 7;
	const double lim_lo = vforce * 0.9;
	const double lim_hi = vforce * 1.1;

	int channel;
	double res_pass;
	bool pass = true;
	int ret;
	bool reset_pushed;
	const char *testName = "Check VIS relay matrix";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	if(isDIBPresent())
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Aborting");
		setAbort();
		return 0;
	}

	//This must be done because the new board have a resistoCALLOAD_VIHiS | CALLOAD_62k_Ohmr of 1M between Force-Sense
	inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence,0x780);       //Close ES-OE na Select Sense to Ext-Sense
	inst()->writeReg(slot(), CSCHDVI_IC_CALLoad, CALLOAD_VIHiS | CALLOAD_62k_Ohm);

	FOR_EACH_SEL_CH(channel)
	{
		setChannel(channel);
		inst()->select(sig());
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		inst()->setForceMode(sig(), CSC::DMD::VFVM);
		inst()->setSampleAverageCount(sig(), 1024);
		inst()->disableAlarm(CSC::DMD::HDVI_KELVIN);

		inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence,0xC000);      //Set DGS to GND

		// we want to measure the output of ForceB, so set the MV mux to ForceB instead of the sense
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit,0x0005);

		inst()->close(sig(), CSC::DMD::VIS_FORCE_LOOP);
		inst()->close(sig(), CSC::DMD::VIS_SENSE);

		inst()->turnOn(sig());
		inst()->setVForce(sig(), 7, -vforce);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);

		inst()->measure(sig(), res_pass);
		ret = ReportMsrmntResultOSI(getTestID( 0 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*-vforce,*/ -lim_hi, res_pass, -lim_lo, "SENSE and LOOP connected -7V");
		if(ret == keTR_FAILED)
		{
			pass = false;
		}
		inst()->turnOff(sig());

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return 0;  //return UDS::RESET;
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->turnOn(sig());
		inst()->setVForce(sig(), 7, vforce);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->measure(sig(), res_pass);
		ret = ReportMsrmntResultOSI(getTestID( 1 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*vforce,*/ lim_lo, res_pass, lim_hi, "SENSE and LOOP connected 7V");

		if(ret == keTR_FAILED)
		{
			pass = false;
		}
		inst()->turnOff(sig());

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return 0;  //return UDS::RESET;
		}

		inst()->open(sig(), CSC::DMD::VIS_FORCE_LOOP);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->setVForce(sig(), 7, -vforce);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->measure(sig(), res_pass);
		inst()->turnOff(sig());

		if(res_pass < -8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 2 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*-10,*/ -11, res_pass, -8, "SENSE connected, LOOP disconnected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else if(res_pass > 8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 2 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*10,*/ 8, res_pass, 11, "SENSE connected, LOOP disconnected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else
		{
			ret = ReportMsrmntResultOSI(getTestID( 2 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*0,*/ 0, res_pass, 0, "SENSE connected, LOOP disconnected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
			pass = false;
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->setVForce(sig(), 7, vforce);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->measure(sig(), res_pass);
		inst()->turnOff(sig());

		if(res_pass < -8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 3 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*-10,*/ -11, res_pass, -8, "SENSE connected, LOOP disconnected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else if(res_pass > 8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 3 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*10,*/ 8, res_pass, 11, "SENSE connected, LOOP disconnected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else
		{
			ret = ReportMsrmntResultOSI(getTestID( 3 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*0,*/ 0, res_pass, 0, "SENSE connected, LOOP disconnected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
			pass = false;
		}

		inst()->close(sig(), CSC::DMD::VIS_FORCE_LOOP);
		inst()->open(sig(), CSC::DMD::VIS_SENSE);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->setVForce(sig(), 7, -vforce);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->measure(sig(), res_pass);
		inst()->turnOff(sig());

		if(res_pass < -8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 4 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*10,*/ -11, res_pass, -8, "SENSE disconnected, LOOP connected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else if(res_pass > 8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 4 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*10,*/ 8, res_pass, 11, "SENSE disconnected, LOOP connected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else
		{
			ret = ReportMsrmntResultOSI(getTestID( 4 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*0,*/ 0, res_pass, 0, "SENSE disconnected, LOOP connected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
			pass = false;
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->setVForce(sig(), 7, vforce);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->measure(sig(), res_pass);
		inst()->turnOff(sig());

		if(res_pass < -8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 5 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*-10,*/ -11, res_pass, -8, "SENSE disconnected, LOOP connected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else if(res_pass > 8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 5 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*10,*/ 8, res_pass, 11, "SENSE disconnected, LOOP connected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else
		{
			ret = ReportMsrmntResultOSI(getTestID( 5 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*0,*/ 0, res_pass, 0, "SENSE disconnected, LOOP connected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
			pass = false;
		}

		inst()->open(sig(), CSC::DMD::VIS_FORCE_LOOP);
		inst()->open(sig(), CSC::DMD::VIS_SENSE);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->turnOn(sig());
		inst()->setVForce(sig(), 7, -vforce);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->measure(sig(), res_pass);
		inst()->turnOff(sig());

		if(res_pass < -8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 6 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*-10,*/ -11, res_pass, -8, "SENSE and LOOP disconnected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else if(res_pass > 8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 6 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*10,*/ 8, res_pass, 11, "SENSE and LOOP disconnected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else
		{
			ret = ReportMsrmntResultOSI(getTestID( 6 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*0,*/ 0, res_pass, 0, "SENSE and LOOP disconnected -7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
			pass = false;
		}

		inst()->turnOn(sig());        inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence,0x8000);

		inst()->setVForce(sig(), 7, vforce);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
		inst()->measure(sig(), res_pass);
		inst()->turnOff(sig());

		if(res_pass < -8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 7 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*-10,*/ -11, res_pass, -8, "SENSE and LOOP disconnected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else if(res_pass > 8)
		{
			ret = ReportMsrmntResultOSI(getTestID( 7 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*10,*/ 8, res_pass, 11, "SENSE and LOOP disconnected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
		}
		else
		{
			ret = ReportMsrmntResultOSI(getTestID( 7 * TN_SUBTESTNR_OFFSET), getCurrentTaskName(), U_V, /*0,*/ 0, res_pass, 0, "SENSE and LOOP disconnected 7V");
			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0;  //return UDS::RESET;
			}
			pass = false;
		}

		inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence,0x8000);
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit,0x0006);
	}

	//Disconnect the Calbus
	inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence,0x500);       //Claose ES-OE na Select Sense to Ext-Sense
	inst()->writeReg(slot(), CSCHDVI_IC_CALLoad, 0);

	if(!pass)
	{
		setFail();
	}

	return 0;
}
