//Linux Style EOL


//////////////////////////////////////////////////////////////////////////////
//
// File: taskXXX.cpp
//
// Copy this file with another name (by replacing XXX with short task name)
// to add a new task to task (.so) library.
// Replace also all "XXX" below in this file.
// Do the same tith taskXXX.h.
// Change sample implenetation of RegisterTask() and RunTask() functions
// according to new task needs.
// Add this file to appropriate task library makefile.
// Do not forget to add AddTask(new taskYouTask); call to OnLoadLibrary()
// function in initYourLibrary.cpp file.
//
//////////////////////////////////////////////////////////////////////////////

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif
#include <string>
#include "CSCHDVIDiags.h"
#include "PhxUtils.h"

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string Group_Site_Diagnostics::getBuildDate()
{
	return __DATE__;
}

std::string Group_Site_Diagnostics::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 Group_Site_Diagnostics::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void Group_Site_Diagnostics::UpdateCharParams()
{
}

void Group_Site_Diagnostics::registerTask()
{
}

//*****************************************************************************************
//Testsequence
//1. Fill first 72 positions of group memory with 1 VI/Group
//2. Set Every VI on Site 2
//3. Enable Site 2
//4. Verify when group is selected the correct VI is enabled
//5. Enable Site 3
//6. Verify when group is select no VI is selected
//7. Enable AnySite
//8. Verify when group is selected the correct VI is enabled
//9. Fill group 8190 with all even VI's and 8191 with all odd VI's
//10. Select group 8190 and verify if the even channels are selected
//11. Select group 8191 and verify if the odd channels are selected
//12. Set Every VI to Site 1023
//13. Enable Site 1023
//14. Select group 8190 and verify if the even channels are selected
//15. Select group 8191 and verify if the odd channels are selected
//*****************************************************************************************
bool Group_Site_Diagnostics::test()
{
	csc::UINT32 Signal_Group[4];
	csc::UINT32 read_data;
	bool result;
	int indexGrp0 = 0;
	int indexGrp1 = 0;
	int indexGrp2 = 0;

	const char *testName = "Group and Site Diagnostics";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	result = true;
	//Write all single selections to the Memory
	inst()->writeReg(slot(),0x800008,0x080);
	for (int i=0; i<72; i++)
	{
		Signal_Group[0] = 0;
		Signal_Group[1] = 0;
		Signal_Group[2] = 0;
		Signal_Group[3] = 0;
		if (i<=17)
		{
			Signal_Group[0] = 1<<i;
		}
		else if(i<=35)
		{
			Signal_Group[1] = 1<<(i-18);
		}
		else if(i<=53)
		{
			Signal_Group[2] = 1<<(i-36);
		}
		else
		{
			Signal_Group[3] = 1<<(i-54);
		}
		inst()->writeReg(slot(),0xA00000+0x10*i,Signal_Group[0]);
		inst()->writeReg(slot(),0xA00000+0x10*i+4,Signal_Group[1]);
		inst()->writeReg(slot(),0xA00000+0x10*i+8,Signal_Group[2]);
		inst()->writeReg(slot(),0xA00000+0x10*i+0xC,Signal_Group[3]);
	}

	//Assign all pins to Site 2
	for (int i=0; i<72; i++)
	{
		inst()->writeReg(slot(),0x840400+0x4*i,0x1);
	}

	//Set Site 2 Active
	inst()->writeReg(slot(),0x840000,0x2);
    for(int i = 0x4; i <= 0x7C; i+=0x4)
    {
        inst()->writeReg(slot(),0x840000 + i,0x0);
    }

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

	indexGrp0 = 0;
	indexGrp1 = 0;
	indexGrp2 = 0;
	//Select All 72 Groups and check if right channels are selected
	for (int i=0; i<72; i++)
	{
		inst()->writeReg(slot(),0x840200,i);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		Signal_Group[0] = 0;
		Signal_Group[1] = 0;
		Signal_Group[2] = 0;
		if (i<=31)
		{
			Signal_Group[0] = 1<<i;
			indexGrp0++;
			indexGrp1 = 0;
			indexGrp2 = 0;
		}
		else if(i<=63)
		{
			Signal_Group[1] = 1<<(i-32);
			indexGrp1++;
			indexGrp0 = 0;
			indexGrp2 = 0;
		}
		else
		{
			Signal_Group[2] = 1<<(i-64);
			indexGrp2++;
			indexGrp0 = 0;
			indexGrp1 = 0;
		}

		inst()->readReg(slot(),0x8010F0, read_data);
		ReportMsrmntResultOSI(
			indexGrp0,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			Signal_Group[0],
			read_data,
			Signal_Group[0],
			"Assign all pins to Site 2, Set Site 2 Active. Check if right channels are selected (Reg = 0x8010F0)");
		if (read_data != Signal_Group[0])
		{
			result = false;
		}

		inst()->readReg(slot(),0x8010F4, read_data);
		ReportMsrmntResultOSI(
			100 + indexGrp1,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			Signal_Group[1],
			read_data,
			Signal_Group[1],
			"Assign all pins to Site 2, Set Site 2 Active. Check if right channels are selected (Reg = 0x8010F4)");
		if (read_data != Signal_Group[1])
		{
			result = false;
		}

		inst()->readReg(slot(),0x8010F8, read_data);
		ReportMsrmntResultOSI(
			200 + indexGrp2,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			Signal_Group[2],
			read_data,
			Signal_Group[2],
			"Assign all pins to Site 2, Set Site 2 Active. Check if right channels are selected (Reg = 0x8010F8)");
		if (read_data != Signal_Group[2]) 
		{
			result = false;
		}
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

	//Set Site 3 Active
	inst()->writeReg(slot(),0x840000,0x4);

	//Select All 72 Groups and check if no channels are selected
	for (int i=0; i<72; i++)
	{
		inst()->writeReg(slot(),0x840200,i);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->readReg(slot(),0x8010F0, read_data);
		ReportMsrmntResultOSI(
			300,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			0,
			read_data,
			0,
			"Assign all pins to Site 2, Set Site 3 Active. Check if no channels are selected (Reg = 0x8010F0)");
		if (read_data != 0)
		{
			result = false;
		}
		inst()->readReg(slot(),0x8010F4, read_data);
		ReportMsrmntResultOSI(
			301,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			0,
			read_data,
			0,
			"Assign all pins to Site 2, Set Site 3 Active. Check if no channels are selected (Reg = 0x8010F4)");
		if (read_data != 0)
		{
			result = false;
		}
		inst()->readReg(slot(),0x8010F8, read_data);
		ReportMsrmntResultOSI(
			302,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			0,
			read_data,
			0,
			"Assign all pins to Site 2, Set Site 3 Active. Check if no channels are selected (Reg = 0x8010F8)");
		if (read_data != 0)
		{
			result = false;
		}
	}

	indexGrp0 = 0;
	indexGrp1 = 0;
	indexGrp2 = 0;
	//Assign all pins to Site AnySite
	for (int i=0; i<72; i++)
	{
		inst()->writeReg(slot(),0x840400+0x4*i,HDVI_ANYSITE);
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

	//Select All 72 Groups and check if right channels are selected
	for (int i=0; i<72; i++)
	{
		inst()->writeReg(slot(),0x840200,i);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		Signal_Group[0] = 0;
		Signal_Group[1] = 0;
		Signal_Group[2] = 0;
		if (i<=31)
		{
			Signal_Group[0] = 1<<i;
			indexGrp0++;
			indexGrp1 = 0;
			indexGrp2 = 0;
		}
		else if(i<=63)
		{
			Signal_Group[1] = 1<<(i-32);
			indexGrp1++;
			indexGrp0 = 0;
			indexGrp2 = 0;
		}
		else
		{
			Signal_Group[2] = 1<<(i-64);
			indexGrp2++;
			indexGrp0 = 0;
			indexGrp1 = 0;
		}
		inst()->readReg(slot(),0x8010F0, read_data);
		ReportMsrmntResultOSI(
			400 + indexGrp0,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			Signal_Group[0],
			read_data,
			Signal_Group[0],
			"Assign all pins to Site AnySite. Check if right channels are selected (Reg = 0x8010F0)");
		if (read_data != Signal_Group[0])
		{
			result = false;
		}
		inst()->readReg(slot(),0x8010F4, read_data);
		ReportMsrmntResultOSI(
			500 + indexGrp1,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			Signal_Group[1],
			read_data,
			Signal_Group[1],
			"Assign all pins to Site AnySite. Check if right channels are selected (Reg = 0x8010F4)");
		if (read_data != Signal_Group[1])
		{
			result = false;
		}
		inst()->readReg(slot(),0x8010F8, read_data);
		ReportMsrmntResultOSI(
			600 + indexGrp2,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
			getCurrentTaskName(),
			U_HEX32,// data[i],
			Signal_Group[2],
			read_data,
			Signal_Group[2],
			"Assign all pins to Site AnySite. Check if right channels are selected (Reg = 0x8010F8)");
		if (read_data != Signal_Group[2])
		{
			result = false;
		}
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

	inst()->writeReg(slot(),0xA00000+0x10*8190,0x2AAAA);
	inst()->writeReg(slot(),0xA00000+0x10*8190+4,0x2AAAA);
	inst()->writeReg(slot(),0xA00000+0x10*8190+8,0x2AAAA);
	inst()->writeReg(slot(),0xA00000+0x10*8190+0xC,0x2AAAA);
	inst()->writeReg(slot(),0xA00000+0x10*8191,0x15555);
	inst()->writeReg(slot(),0xA00000+0x10*8191+4,0x15555);
	inst()->writeReg(slot(),0xA00000+0x10*8191+8,0x15555);
	inst()->writeReg(slot(),0xA00000+0x10*8191+0xC,0x15555);

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

	//
	inst()->writeReg(slot(),0x840200,8190);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	inst()->readReg(slot(),0x8010F0, read_data);
	ReportMsrmntResultOSI(
		700,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0xAAAAAAAA,
		read_data,
		0xAAAAAAAA,
		"(Reg = 0x8010F0)");
	if (read_data != 0xAAAAAAAA)
	{
		result = false;
	}
	inst()->readReg(slot(),0x8010F4, read_data);
	ReportMsrmntResultOSI(
		701,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0xAAAAAAAA,
		read_data,
		0xAAAAAAAA,
		"(Reg = 0x8010F4)");
	if (read_data != 0xAAAAAAAA)
	{
		result = false;
	}
	inst()->readReg(slot(),0x8010F8, read_data);
	ReportMsrmntResultOSI(
		702,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0xAA,
		read_data,
		0xAA,
		"(Reg = 0x8010F8)");
	if (read_data != 0xAA)
	{
		result = false;
	}
	inst()->writeReg(slot(),0x840200,8191);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	inst()->readReg(slot(),0x8010F0, read_data);
	ReportMsrmntResultOSI(
		710,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0x55555555,
		read_data,
		0x55555555,
		"(Reg = 0x8010F0)");
	if (read_data != 0x55555555)
	{
		result = false;
	}
	inst()->readReg(slot(),0x8010F4, read_data);
	ReportMsrmntResultOSI(
		711,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0x55555555,
		read_data,
		0x55555555,
		"(Reg = 0x8010F4)");
	if (read_data != 0x55555555)
	{
		result = false;
	}
	inst()->readReg(slot(),0x8010F8, read_data);
	ReportMsrmntResultOSI(
		712,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0x55,
		read_data,
		0x55,
		"(Reg = 0x8010F8)");
	if (read_data != 0x55)
	{
		result = false;
	}

	//Assign all pins to Site 1022
	for (int i=0; i<72; i++)
	{
		inst()->writeReg(slot(),0x840400+(0x4*i),1022);
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

	//Select Site 1023
	inst()->writeReg(slot(),0x840000,0x0);
	inst()->writeReg(slot(),0x84007C,0x80000000);

	inst()->writeReg(slot(),0x840200,8190);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	inst()->readReg(slot(),0x8010F0, read_data);
	ReportMsrmntResultOSI(
		800,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0,
		read_data,
		0,
		"Assign all pins to Site 1022, Select Site 1022. Check if no channels are selected (Reg = 0x8010F0)");
	if (read_data != 0x0)
	{
		result = false;
	}
	inst()->readReg(slot(),0x8010F4, read_data);
	ReportMsrmntResultOSI(
		801,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0,
		read_data,
		0,
		"Assign all pins to Site 1022, Select Site 1022. Check if no channels are selected (Reg = 0x8010F4)");
	if (read_data != 0x0) 
	{
		result = false;
	}
	inst()->readReg(slot(),0x8010F8, read_data);
	ReportMsrmntResultOSI(
		802,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0,
		read_data,
		0,
		"Assign all pins to Site 1022, Select Site 1022. Check if no channels are selected (Reg = 0x8010F8)");
	if (read_data != 0x0)
	{
		result = false;
	}
	inst()->writeReg(slot(),0x840100,8191);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	inst()->readReg(slot(),0x8010F0, read_data);
	ReportMsrmntResultOSI(
		810,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0,
		read_data,
		0,
		"Check if no channels are selected (Reg = 0x8010F0)");
	if (read_data != 0x0)
	{
		result = false;
	}
	inst()->readReg(slot(),0x8010F4, read_data);
	ReportMsrmntResultOSI(
		811,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0,
		read_data,
		0,
		"Check if no channels are selected (Reg = 0x8010F4)");
	if (read_data != 0x0) 
	{
		result = false;
	}
	inst()->readReg(slot(),0x8010F8, read_data);
	ReportMsrmntResultOSI(
		812,//getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
		getCurrentTaskName(),
		U_HEX32,// data[i],
		0,
		read_data,
		0,
		"Check if no channels are selected (Reg = 0x8010F8)");
	if (read_data != 0x0)
	{
		result = false;
	}

	string str;

	int ret = ReportMsrmntResult(result? keTR_PASSED : keTR_FAILED);
	if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL)
	{
		str = GetName();
		str += " Interrupted by User";
		m_dlog->DLogTestMessage(1,  str.c_str());

		// TODO: Put the m_dlog in a safe state and...
		return keTR_ABORTED;
	}

	// All measurements have been done
	// Decide what to return Pass or Fail and...
	setResult(result);

	return result;
}

