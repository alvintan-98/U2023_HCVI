//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include <math.h>
#include "CSCHDVIDiagDacCor.h"
#include "PhxUtils.h"

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagDacCor::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagDacCor::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagDacCor::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void HDVIDiagDacCor::UpdateCharParams()
{
}

bool HDVIDiagDacCor::test()
{
	/* For all channels:
	 */
	bool Passed;
	char szbuffer[1000];
	Passed = true;
	int channel;
	csc::UINT32 vf_hex/*, vf_hex_step*/;
	double vf_double, vf_double_step;
	csc::UINT32 /*Base_Entry,*/Mul_Factor,Exp_Factor,FV_Diff;
	csc::UINT32 rval,hval,lval,cor_rval;
	csc::UINT32 Old_Offset,New_Offset,Orig_Offset,Calc_Offset;
	csc::UINT32 hexval;
	double result;
	//int ret;

	const char *testName = "DAC Correction Checker";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	//vf_hex_step = 0x100;
	vf_double_step = 0.1;
	Passed = true;
	int testID;

	FOR_EACH_SEL_CH(channel)
	{
		setChannel(channel);
		inst()->select(sig());
		//Init Cal registers
		inst()->writeReg(slot(), 0x800008, 0x88);
		inst()->writeReg(slot(), 0xA002B0 + channel*0x2000, 0x24);     //Multiply Factor
		inst()->writeReg(slot(), 0xA002E0 + channel*0x2000, 0xDF80);
		inst()->writeReg(slot(), 0xA002E4 + channel*0x2000, 0xA020);
		inst()->writeReg(slot(), 0xA002E8 + channel*0x2000, 0xE666);
		inst()->writeReg(slot(), 0xA002EC + channel*0x2000, 0xA000);
		inst()->writeReg(slot(), 0xA002F0 + channel*0x2000, 0xE666);
		inst()->writeReg(slot(), 0xA002F4 + channel*0x2000, 0xA000);
		inst()->writeReg(slot(), 0xA002F8 + channel*0x2000, 0x0000);
		inst()->writeReg(slot(), 0xA002FC + channel*0x2000, 0xA000);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		// force multiplier to 1x in the driv            //Init whole hdvi board
		inst()->setForceMode(sig(), CSC::DMD::VFVM);
		inst()->setVForce(sig(),7,0);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		//Enable DAC_Cal correction option    WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB.

		inst()->writeReg(slot(),CSCHDVI_VIS_RTDACForce0Value, 0x0000);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x4);
		inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback, 0x204);
		inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0xC000);


		inst()->writeReg(slot(), 0x80111C, 0xA1);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		inst()->readReg(slot(),0x801080, Orig_Offset);               //Get Original Offset
		inst()->readReg(slot(),0x8010CC, hexval);
		hexval = hexval | 0x1000;
		inst()->writeReg(slot(),0x8010CC, hexval);                   //Reset DAC-Cal table
		//Base_Entry = 0;

		inst()->writeReg(slot(),0x801080, Orig_Offset);
		inst()->writeReg(slot(),0x8010CC, hexval);                       //Reset DAC-Cal table
		//Base_Entry = 0;
		int i = 0;
		for(vf_double = -7.0; vf_double <= 7.0; i += 10, vf_double += vf_double_step)
		{
			inst()->setVForce(sig(), 7.0, vf_double);
			Old_Offset = Orig_Offset;                       //The original offset is loaded when a setVForce is done
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

			inst()->readReg(slot(),0x801130, lval);
			inst()->readReg(slot(),0x801134, hval);
			rval = (lval | (hval <<16));
			cor_rval = (rval>>2) & 0x1FFFF;
			if ((rval & 0x80000) == 0)
			{
				cor_rval = cor_rval | 0x20000;
			}

			inst()->readReg(slot(),0x801124, Mul_Factor);
			inst()->readReg(slot(),0x801080, New_Offset);
			inst()->readReg(slot(),0x801058, vf_hex);

			FV_Diff = cor_rval - (csc::UINT32)(vf_hex<<2);
			Exp_Factor = (((FV_Diff * Mul_Factor)>>4) & 0xFFFF);
			Calc_Offset = (Old_Offset - Exp_Factor) & 0xFFFF;

			if((Calc_Offset-1) >= New_Offset >= (Calc_Offset+1))
			{
				sprintf(szbuffer, "Meas_Val: %4.4x (%4.4x) Forced_Val: %4.4x Mul_Factor: %4.4x Difference: %4.4x Offset Delta: %4.4x Offset Old: %4.4x New: %4.4x Calc: %4.4x",
									rval, cor_rval, (vf_hex<<2), Mul_Factor, FV_Diff, Exp_Factor, Old_Offset, New_Offset,Calc_Offset);
				testID = getTestID(10 +  100000 + i);
				m_dlog->DLogFailMessage(slot(), channel, testID, getCurrentTaskName(), szbuffer);
				Passed = false;
			}

			sprintf(szbuffer, "Measure Force A");
			inst()->getRawADC(sig(), 0, false, 2, result);
			testID = getTestID(11 +  100000 + i);
			/*ret =*/ ReportMsrmntResultOSI(
								testID,
								getCurrentTaskName(),
								U_V,// vf_double,
								vf_double-0.5,
								result,
								vf_double+0.5,
								szbuffer);

		}
		inst()->writeReg(slot(),0x801080, Orig_Offset);
		inst()->writeReg(slot(), 0x80111C, 0x00);

	}

	if(!Passed)
	{
		setFail();
	}

	return Passed;
}
