//Linux Style EOL
//////////////////////////////////////////////////////////////////////////////
//
// File: CSCHDVIFlash.cpp
//
//////////////////////////////////////////////////////////////////////////////

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIFlash.h"
#include "PhxUtils.h"

using namespace std;

int const MAX_SLOTS(96); // TODO need rework

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string Flash_Diagnostics::getBuildDate()
{
	return __DATE__;
}

std::string Flash_Diagnostics::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 Flash_Diagnostics::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

void Flash_Diagnostics::UpdateCharParams()
{
}

void Flash_Diagnostics::registerTask()
{
}

//*****************************************************************************************
//Testsequence
//1. Read the contents from the 2nd page (Address 0x1000..0x108C)
//*****************************************************************************************
bool Flash_Diagnostics::test()
{
	csc::UINT32 Flash_Data[MAX_SLOTS];
	csc::UINT32 read_data;
	char errmsg[500];
	bool result;
	csc::UINT32 rev1,rev2;
	bool reset_pushed;
	string str;

	const char *testName = "Flash Diagnostics";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	Flash_Data[0]=0x5555;
	Flash_Data[1]=0xAAAA;
	Flash_Data[2]=0x3333;
	Flash_Data[3]=0xCCCC;
	Flash_Data[4]=0x0001;
	Flash_Data[5]=0x0002;
	Flash_Data[6]=0x0004;
	Flash_Data[7]=0x0008;
	Flash_Data[8]=0x0010;
	Flash_Data[9]=0x0020;
	Flash_Data[10]=0x0040;
	Flash_Data[11]=0x0080;
	Flash_Data[12]=0x0100;
	Flash_Data[13]=0x0200;
	Flash_Data[14]=0x0400;
	Flash_Data[15]=0x0800;
	Flash_Data[16]=0x1000;
	Flash_Data[17]=0x2000;
	Flash_Data[18]=0x4000;
	Flash_Data[19]=0x8000;
	Flash_Data[20]=0xFFFE;
	Flash_Data[21]=0xFFFD;
	Flash_Data[22]=0xFFFB;
	Flash_Data[23]=0xFFF7;
	Flash_Data[24]=0xFFEF;
	Flash_Data[25]=0xFFDF;
	Flash_Data[26]=0xFFBF;
	Flash_Data[27]=0xFF7F;
	Flash_Data[28]=0xFEFF;
	Flash_Data[29]=0xFDFF;
	Flash_Data[30]=0xFBFF;
	Flash_Data[31]=0xF7FF;
	Flash_Data[32]=0xEFFF;
	Flash_Data[33]=0xDFFF;
	Flash_Data[34]=0xBFFF;
	Flash_Data[35]=0x7FFF;

	result = true;
	//Select Second Page
	inst()->writeReg(slot(),0x800008,0x02);

	//Read Revision
	inst()->readReg(slot(),0xA00000, rev1);
	inst()->readReg(slot(),0xA00004, rev2);
	sprintf(errmsg,"HDVI Revision Number:%4.4x%4.4x",rev2,rev1);
	m_dlog->DLogTestMessage(1, errmsg);
	inst()->readReg(slot(),0xA00008, rev1);
	inst()->readReg(slot(),0xA0000C, rev2);
	sprintf(errmsg,"PAS Revision Number:%4.4x%4.4x",rev2,rev1);
	m_dlog->DLogTestMessage(1, errmsg);

	for (int i=0x0; i<36; i++)
	{
		inst()->readReg(slot(),0xA01000+(i*4), read_data);
		int teResult = ReportMsrmntResultOSI(
					getTestID(i),
					getCurrentTaskName(),
					U_HEX32,
					Flash_Data[i], 	// low limit
					read_data, 						// measured
					Flash_Data[i], 	// high limit
					"");

		if(teResult == keTR_FAILED)
		{
			result = false;
			if (m_iAction == keCMD_REPEAT_MEASUREMENT)
			{
				m_dlog->DLogTestMessage(1, "Repeating the measurement");
				--i;

				continue;
			}

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) 
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return 0; //return UDS::RESET;
			}
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	}

	ReportMsrmntResult(result? keTR_PASSED : keTR_FAILED);
	reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed) 
	{
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return keTR_ABORTED; //return UDS::RESET;
	}

	// All measurements have been done
	// Decide what to return Pass or Fail and...
	setResult(result);

	return result;
}
