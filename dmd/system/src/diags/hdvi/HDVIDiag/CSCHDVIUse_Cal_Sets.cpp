//Linux Style EOL
//////////////////////////////////////////////////////////////////////////////
//
// File: Cal_Usage_Diagnostics.cpp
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

/*
 * Jan 21st 2010, RGB: Changed for Write Enable bits (indicated by @@ )
*/

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIUse_Cal_Sets.h"

#include "testerbus/manager/TesterBusIf.h" //for Core::TesterBusIf().isSimMode()
#include <cmath>
#include "PhxUtils.h"

#define HEXCHECKERROR "Error: write %.8X -> read: %.8X"

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string Cal_Usage_Diagnostics::getBuildDate()
{
	return __DATE__;
}

std::string Cal_Usage_Diagnostics::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 Cal_Usage_Diagnostics::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void Cal_Usage_Diagnostics::UpdateCharParams()
{
}

void Cal_Usage_Diagnostics::registerTask()
{
}

bool Cal_Usage_Diagnostics::test()
{
	int index = 0;
	bool result,isBusy;
	char errmsg[500];
	unsigned int baseaddr,caladdr;
	csc::UINT32 offset,gain,value,cmrr;
	//double measureRange[10],forceRange[2];
	int irange,DPS_No;
	//int ret;

	const char *testName = "Cal Usage Diagnostics";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	result = true;
	//Fill Measurement Cal-Memory with unique offset data and Gain=0
	inst()->writeReg(slot(),0x800008,0x88);
	FOR_EACH_SEL_CH(DPS_No)
	{
		baseaddr = 0xA00000 | (DPS_No << 10);
		value = (DPS_No << 10);

		//Write RT DAC Force Tables
		for(caladdr = 0x0000; caladdr <= 0x001C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}
		//Write
		for(caladdr = 0x0040; caladdr <= 0x006C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		//Write
		for(caladdr = 0x0080; caladdr <= 0x00AC; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		for(caladdr = 0x00C0; caladdr <= 0x00EC; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		for(caladdr = 0x0100; caladdr <= 0x011C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		for(caladdr = 0x0140; caladdr <= 0x015C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		cmrr = 0;
		for(caladdr = 0x0180; caladdr <= 0x0194; caladdr += 0x4)
		{
			cmrr = cmrr + 1;
			inst()->writeReg(slot(), baseaddr | caladdr, (cmrr*0x10 + cmrr*0x400));
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		inst()->writeReg(slot(), baseaddr | 0x1A0, ((DPS_No & 0x3F) + (((DPS_No+1) & 0x1F)*0x80)) | 0x1040);
		inst()->writeReg(slot(), baseaddr | 0x1A4, ((DPS_No & 0xF) + (((DPS_No+1) & 0x7)*0x20) + (((DPS_No+2) & 0x3)*0x200)) | 0x910);
		inst()->writeReg(slot(), baseaddr | 0x1A8, ((DPS_No+1 & 0x3F) + (((DPS_No+2) & 0x1F)*0x80)) | 0x1040);
		inst()->writeReg(slot(), baseaddr | 0x1AC, ((DPS_No+1 & 0xF) + (((DPS_No+2) & 0x7)*0x20) + (((DPS_No+3) & 0x3)*0x200)) | 0x910);

		//I-Clamp Cal Values
		for(caladdr = 0x01B0; caladdr <= 0x01BC; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		inst()->writeReg(slot(), baseaddr | 0x1C0, 0x1C0+value);     //PAS Offset (3V)
		inst()->writeReg(slot(), baseaddr | 0x1C4, DPS_No+0x100);            //PAS Gain (3V)
		inst()->writeReg(slot(), baseaddr | 0x1C8, 0x1C8+value);     //PAS Offset (6V)
		inst()->writeReg(slot(), baseaddr | 0x1CC, (0x80 | DPS_No)+0x100);     //PAS Gain (6V)

		for(caladdr = 0x0200; caladdr <= 0x021C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		for(caladdr = 0x0220; caladdr <= 0x023C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		for(caladdr = 0x0240; caladdr <= 0x026C; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		for(caladdr = 0x0280; caladdr <= 0x02AC; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value-0x40);
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		for(caladdr = 0x02C0; caladdr <= 0x02DC; caladdr += 0x4)
		{
			inst()->writeReg(slot(), baseaddr | caladdr, caladdr+value);
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	}

	//measureRange[0] = 0.000125;
	//measureRange[1] = 0.001;
	//measureRange[2] = 0.008;
	//measureRange[3] = 0.128;
	//measureRange[4] = 0.512;
	//forceRange[0] = 3.6;
	//forceRange[1] = 7;

	//Check FVMI Mode
	for (irange=0; irange<5; irange++)
	{
		//Select All DPS's
		inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);

		//=================== Measure Current ================================
		inst()->writeReg(slot(), 0x801008,0x8 + (irange & 0x7));	//Set Current Range
		inst()->writeReg(slot(), 0x801040,0x8 + (irange & 0x3));	//Set Voltage Range
		inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config,(irange & 0x3) | 0x0008); // @@ Set Multiply Factor

		//Waite Until Ready
		inst()->writeReg(slot(), 0x801010,0x5); 	//Set MI mode
		inst()->writeReg(slot(), 0x801014,0x2); 	//Set FV mode

		inst()->writeReg(slot(), 0x8010C8,0x1); 	//Start Measure

		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);

		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
		{	//Select Channel
			setChannel(DPS_No);
			inst()->select(sig());

			do
			{
				inst()->isBusy(sig(),isBusy);
			} while (isBusy == true);

			value = (0x240 + (irange*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the Measurement Cal values
			inst()->readReg(slot(),0x801038, offset);
			inst()->readReg(slot(),0x80103C, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the Measurement Cal values. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the Measurement Cal values. Cal-Usage Gain");
			++index;

			value = ((irange & 0x3)*8) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the RT DAC Force 0 Offset/Gain
			inst()->readReg(slot(),0x801080, offset);
			inst()->readReg(slot(),0x801084, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the RT DAC Force 0. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the RT DAC Force 0. Cal-Usage Gain");
			++index;

			value = (0x80 + (irange*8)) | (DPS_No << 10);
		value = value & 0xFFFF;

			cmrr = (((irange+1)*0x10) + ((irange+1)*0x400)) + irange;
		//Readback the cmrr
		inst()->readReg(slot(),0x801008, offset);

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			cmrr,
			offset & 0x7DF7,
			cmrr,
			"Readback the cmrr. Cal-Usage Offset");
		++index;
		}

		//Select All DPS's
		inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);

		inst()->writeReg(slot(), CSCHDVI_VIS_TestCommand, 0x4000);   // @@ Read back all Jupiters

		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);

		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
		{	//Select Channel
			setChannel(DPS_No);
			inst()->select(sig());

			do
			{
				inst()->isBusy(sig(),isBusy);
			} while (isBusy == true);

			value = (0x240 + (irange*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the Measurement Cal values
			inst()->readReg(slot(),0x801038, offset);
			inst()->readReg(slot(),0x80103C, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the Measurement Cal values. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the Measurement Cal values. Cal-Usage Gain");
			++index;

			value = ((irange & 0x3)*8) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the RT DAC Force 0 Offset/Gain
			inst()->readReg(slot(),0x801080, offset);
			inst()->readReg(slot(),0x801084, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the RT DAC Force 0. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the RT DAC Force 0. Cal-Usage Gain");
			++index;

			value = (0x80 + (irange*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			cmrr = (((irange+1)*0x10) + ((irange+1)*0x400))+irange;
			//Readback the cmrr
			inst()->readReg(slot(),0x801008, offset);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				cmrr,
				offset & 0x7DF7,
				cmrr,
				"Readback the cmrr. Cal-Usage Offset");
			++index;
		}
	}


	//Fill CMRR Cal-Memory with unique offset data and Gain
	inst()->writeReg(slot(),0x800008,0x88);
	FOR_EACH_SEL_CH(DPS_No)
	{
		baseaddr = 0xA00000 | (DPS_No << 10);

		value = 0;
		for(caladdr = 0x0180; caladdr <= 0x0194; caladdr += 0x4)
		{
			cmrr = ((DPS_No & 0x1F)*0x10) + (((~DPS_No & 0x01F))*0x400);
			inst()->writeReg(slot(), baseaddr | caladdr, cmrr);
			value = value + 1;
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	}

	//Check FIMV Mode
	for (irange=0; irange<5; irange++)
	{
		//Select All DPS's
		inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);

		//=================== Measure Current ================================
		inst()->writeReg(slot(), 0x801008,0x8 + (irange & 0x7));	//Set Current Range
		inst()->writeReg(slot(), 0x801040,0x8 + (irange & 0x3));	//Set Voltage Range
		inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config,(irange & 0x3) | 0x0008); // @@ Set Multiply Factor


		//Waite Until Ready
		inst()->writeReg(slot(), 0x801010,0x4); 	//Set MV mode
		inst()->writeReg(slot(), 0x801014,0x3); 	//Set FI mode
		inst()->writeReg(slot(), 0x801000,0x8 + (irange & 0x3)); 	//Change VClamp Range
		inst()->writeReg(slot(), 0x80105C,0x0); 	//Force Current (Triggers Cal-Table_Load)

		inst()->writeReg(slot(), 0x8010C8,0x1); 	//Start Measure

		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
		{
			//Select Channel
			setChannel(DPS_No);
			inst()->select(sig());

			do
			{
				inst()->isBusy(sig(),isBusy);
			} while (isBusy == true);

			value = (0x200 + ((irange & 0x3)*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the Measurement Cal values
			inst()->readReg(slot(),0x801038, offset);
			inst()->readReg(slot(),0x80103C, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the Measurement Cal values. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the Measurement Cal values. Cal-Usage Gain");
			++index;

			value = (0x40 +(irange*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the RT DAC Force 0 Offset/Gain
			inst()->readReg(slot(),0x801088, offset);
			inst()->readReg(slot(),0x80108C, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the RT DAC Force 0. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the RT DAC Force 0. Cal-Usage Gain");
			++index;

			value = (0x100 + ((irange & 0x3)*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the V-CL-High Offset/Gain
			inst()->readReg(slot(),0x8010A0, offset);
			inst()->readReg(slot(),0x8010A4, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the V-CL-High. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the V-CL-High. Cal-Usage Gain");
			++index;

			value = (0x140 + ((irange & 0x3)*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the V-CL-Low Offset/Gain
			inst()->readReg(slot(),0x8010A8, offset);
			inst()->readReg(slot(),0x8010AC, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the V-CL-Low. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the V-CL-Low. Cal-Usage Gain");
			++index;

			cmrr = ((DPS_No & 0x1F)*0x10) + (((~DPS_No & 0x01F))*0x400);

			//Readback the cmrr
			inst()->readReg(slot(),0x801008, offset);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				cmrr,
				offset & 0x7DF0,
				cmrr,
				"Readback the cmrr. Cal-Usage offset");
			++index;
		}

		//Force a high current to force the use of the second segment
		//Select All DPS's
		inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
		inst()->writeReg(slot(), 0x80105C,0x8100); 	//Force Current (Triggers Cal-Table_Load)

		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
		{
			//Select Channel
			setChannel(DPS_No);
			inst()->select(sig());

			do
			{
				inst()->isBusy(sig(),isBusy);
			} while (isBusy == true);

			value = (0x80 +(irange*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the RT DAC Force 0 Offset/Gain
			inst()->readReg(slot(),0x801088, offset);
			inst()->readReg(slot(),0x80108C, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the RT DAC Force 0. Cal-Usage Offset");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the RT DAC Force 0. Cal-Usage Gain");
			++index;
		}
	}

	//If we do not change back to FV the supply current on the 48V is 0.8A higher??
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
	inst()->writeReg(slot(), 0x801014,0x2);            //Set FV mode

	//Check Load Static DAC Cal
	//Select All DPS's
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);

	//=================== Measure Current ================================
	inst()->writeReg(slot(), CSCHDVI_VIS_TestCommand, 0x0008);   // @@ Load Static DAC Cal Values

	do
	{
		inst()->isBusy(sig(),isBusy);
	} while (isBusy == true);

	//Check used if Cal-Tables are loaded
	FOR_EACH_SEL_CH(DPS_No)
	{
		csc::UINT32 value1,value2;
		//Select Channel
		setChannel(DPS_No);
		inst()->select(sig());

		value1 = (DPS_No & 0x3F) + (((DPS_No+1) & 0x1F)*0x80) + 0x1040;
		value2 = (DPS_No & 0xF) + (((DPS_No+1) & 0x7)*0x20) + (((DPS_No+2) & 0x3)*0x200) + 0x910;

		//Readback the Static DAC Cal bits
		inst()->readReg(slot(),0x801020, offset);
		inst()->readReg(slot(),0x801024, gain);

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value1,
			offset,
			value1,
			"Readback the Static DAC Cal bits. Cal-Usage Offset");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value2,
			gain,
			value2,
			"Readback the Static DAC Cal bits. Cal-Usage Gain");
		++index;

		value1 = (DPS_No+1 & 0x3F) + (((DPS_No+2) & 0x1F)*0x80) + 0x1040;
		value2 = (DPS_No+1 & 0xF) + (((DPS_No+2) & 0x7)*0x20) + (((DPS_No+3) & 0x3)*0x200) + 0x910;

		//Readback the RT DAC Cal Bits
		inst()->readReg(slot(),0x801070, offset);
		inst()->readReg(slot(),0x801074, gain);

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value1,
			offset,
			value1,
			"Readback the RT DAC Cal Bits. Cal-Usage Offset");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value2,
			gain,
			value2,
			"Readback the RT DAC Cal Bits. Cal-Usage Gain");
		++index;

		value = (0x1B0) | (DPS_No << 10);
		value = value & 0xFFFF;

		//Readback the I-CL-Source Offset/Gain (Not load wit ForceV Anymore
		inst()->readReg(slot(),0x801090, offset);
		inst()->readReg(slot(),0x801094, gain);

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value,
			offset,
			value,
			"Readback the I-CL-Source (Not load wit ForceV Anymore). Cal-Usage Offset");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value + 0x04,
			gain,
			value + 0x04,
			"Readback the I-CL-Source (Not load wit ForceV Anymore). Cal-Usage Gain");
		++index;

		value = (0x1B8) | (DPS_No << 10);
		value = value & 0xFFFF;

		//Readback the I-CL-Sink Offset/Gain
		inst()->readReg(slot(),0x801098, offset);
		inst()->readReg(slot(),0x80109C, gain);

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value,
			offset,
			value,
			"Readback the I-CL-Sink. Cal-Usage Offset");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value + 0x04,
			gain,
			value + 0x04,
			"Readback the I-CL-Sink. Cal-Usage Gain");
		++index;
	}

	//Select All DPS's
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
	  inst()->writeReg(slot(), CSCHDVI_VIS_TestCommand, 0x4000);   // @@ Read back all Jupiters
	do
	{
		inst()->isBusy(sig(),isBusy);
	} while (isBusy == true);

	//Check used if Cal-Tables are loaded
	FOR_EACH_SEL_CH(DPS_No)
	{
		csc::UINT32 value1,value2;
		//Select Channel
		setChannel(DPS_No);
		inst()->select(sig());

		value1 = (DPS_No & 0x3F) + (((DPS_No+1) & 0x1F)*0x80);
		value2 = (DPS_No & 0xF) + (((DPS_No+1) & 0x7)*0x20) + (((DPS_No+2) & 0x3)*0x200);

		//Readback the Static DAC Cal bits
		inst()->readReg(slot(),0x801020, offset);
		inst()->readReg(slot(),0x801024, gain);
		offset = offset & 0x0FBF;
		gain = gain & 0x6EF;

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value1,
			offset,
			value1,
			"Readback the Static DAC Cal bits. Cal-Usage Offset");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value2,
			gain,
			value2,
			"Readback the Static DAC Cal bits. Cal-Usage Gain");
		++index;

		value1 = (DPS_No+1 & 0x3F) + (((DPS_No+2) & 0x1F)*0x80);
		value2 = (DPS_No+1 & 0xF) + (((DPS_No+2) & 0x7)*0x20) + (((DPS_No+3) & 0x3)*0x200);

		//Readback the RT DAC Cal Bits
		inst()->readReg(slot(),0x801070, offset);
		inst()->readReg(slot(),0x801074, gain);
		offset = offset & 0x0FBF;
		gain = gain & 0x6EF;


		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value1,
			offset,
			value1,
			"Readback the RT DAC Cal Bits. Cal-Usage Offset");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value2,
			gain,
			value2,
			"Readback the RT DAC Cal Bits. Cal-Usage Gain");
		++index;

		value = (0x1B0) | (DPS_No << 10);
		value = value & 0xFFFF;

		//Readback the I-CL-Source Offset/Gain (Not load wit ForceV Anymore
		inst()->readReg(slot(),0x801090, offset);
		inst()->readReg(slot(),0x801094, gain);

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value,
			offset,
			value,
			"Readback the I-CL-Source (Not load wit ForceV Anymore. Cal-Usage Offset)");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value + 0x04,
			gain,
			value + 0x04,
			"Readback the I-CL-Source (Not load wit ForceV Anymore. Cal-Usage Gain");
		++index;

		value = (0x1B8) | (DPS_No << 10);
		value = value & 0xFFFF;

		//Readback the I-CL-Sink Offset/Gain
		inst()->readReg(slot(),0x801098, offset);
		inst()->readReg(slot(),0x80109C, gain);

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value,
			offset,
			value,
			"Readback the I-CL-Sink. Cal-Usage Offset)");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value + 0x04,
			gain,
			value + 0x04,
			"Readback the I-CL-Sink. Cal-Usage Gain");
		++index;
	}


	//Check all data combinations
	FOR_EACH_SEL_CH(DPS_No)
	{
		csc::UINT32 value1,value2,value3,value4;
		//Select Channel
		setChannel(DPS_No);
		inst()->select(sig());

		for (int cal_data=0; cal_data<=65; cal_data++)
		{
			value1 = ((cal_data & 0x3F) + (((cal_data+1) & 0x1F)*0x80));
			value2 = ((cal_data+2 & 0xF) + (((cal_data+3) & 0x7)*0x20) + (((cal_data+4) & 0x3)*0x200));
			value3 = ((cal_data+5 & 0x3F) + (((cal_data+6) & 0x1F)*0x80));
			value4 = ((cal_data+7 & 0xF) + (((cal_data+8) & 0x7)*0x20) + (((cal_data+9) & 0x3)*0x200));

			inst()->writeReg(slot(),0x801020, value1 | 0x1040);
			inst()->writeReg(slot(),0x801024, value2 | 0x910);
			inst()->writeReg(slot(),0x801070, value3 | 0x1040);
			inst()->writeReg(slot(),0x801074, value4 | 0x910);

			inst()->writeReg(slot(), CSCHDVI_VIS_TestCommand, 0x4000);   // @@ Read back all Jupiters
			do
			{
				inst()->isBusy(sig(),isBusy);
			} while (isBusy == true);

			//Readback the Static DAC Cal bits
			inst()->readReg(slot(),0x801020, offset);
			inst()->readReg(slot(),0x801024, gain);
			offset = offset & 0x0FBF;
			gain = gain & 0x6EF;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value1,
				offset,
				value1,
				"Readback the Static DAC Cal bits. Cal-Usage Offset)");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value2,
				gain,
				value2,
				"Readback the Static DAC Cal bits. Cal-Usage Gain");
			++index;
			if ((offset != value1) || (gain != value2))
			{
				sprintf(errmsg, "DPS%d Static DAC Cal bits Upper Jupiter1 (%4.4x)%4.4x Middle(%4.4x)%4.4x",(int)DPS_No+1,(int)offset,(int)value1, (int)gain,(int)value2);
				m_dlog->DLogFailMessage(index + slot(), 0, 0, getCurrentTaskName(), errmsg);
				++index;
				result = false;
				ReportMsrmntResult(keTR_FAILED);
			}
			else
			{
				ReportMsrmntResult(keTR_PASSED);
			}

			//Readback the RT DAC Cal Bits
			inst()->readReg(slot(),0x801070, offset);
			inst()->readReg(slot(),0x801074, gain);
			offset = offset & 0x0FBF;
			gain = gain & 0x6EF;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value3,
				offset,
				value3,
				"Readback the RT DAC Cal Bits. Cal-Usage Offset)");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value4,
				gain,
				value4,
				"Readback the RT DAC Cal Bits. Cal-Usage Gain");
			++index;
		}
	}

	 //Setup
	FOR_EACH_SEL_CH(DPS_No)
	{
		csc::UINT32 value1,value2;
		//Select Channel
		setChannel(DPS_No);
		inst()->select(sig());

		inst()->writeReg(slot(), 0x800008,0x88);				//Select Cal Memory
		inst()->writeReg(slot(), 0xA001C0+DPS_No*0x400,DPS_No+1);		//PAS Range 3V Offset
		inst()->writeReg(slot(), 0xA001C4+DPS_No*0x400,DPS_No+2 + 0x100);	//PAS Range 3V Gain
		inst()->writeReg(slot(), 0xA001C8+DPS_No*0x400,DPS_No+3);		//PAS Range 6V Offset
		inst()->writeReg(slot(), 0xA001CC+DPS_No*0x400,DPS_No+4 + 0x100);	//PAS Range 6V Gain
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);

		for (int Range=0; Range<2; Range++)
		{
			if (DPS_No %2)
			{
				inst()->writeReg(slot(), 0x80222C,Range);	//Select Range Odd Channels
			}
			else
			{
				inst()->writeReg(slot(), 0x80202C,Range);		//Select Range Even Channels
			}

			do
			{
				inst()->isBusy(sig(),isBusy);
			} while (isBusy == true);

			inst()->writeReg(slot(), 0x80100C,0xC);	//Select VEXT

			do
			{
				inst()->isBusy(sig(),isBusy);
			} while (isBusy == true);

			//Readback the RT DAC Cal Bits
			inst()->readReg(slot(),0x80105C, offset);
			inst()->readReg(slot(),0x801034, gain);
			if (Range==0) 
			{
				value1 = DPS_No+1;
				value2 = DPS_No+2 + 0x100;
			}
			else 
			{
				value1 = DPS_No+3;
				value2 = DPS_No+4 + 0x100;
			}

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value1,
				offset,
				value1,
				"Readback the RT DAC Cal Bits. Cal-Usage Offset)");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value2,
				gain,
				value2,
				"Readback the RT DAC Cal Bits. Cal-Usage Gain");
			++index;
		}
		//If we do not disconnect this the supply current increases with 60mA on the 48V
		inst()->writeReg(slot(), 0x80100C,0x8);	//Select VEXT
	 }

	 /********************************************************************************************/
	 /* Check usage of PAS cal values                                                            */
	 /********************************************************************************************/
	//Fill Measurement Pas-Cal-Memory with unique offset data and Gain=0
	inst()->writeReg(slot(),0x800008,0x88);
	FOR_EACH_SEL_CH(DPS_No)
	{
		baseaddr = 0xA00000 | (DPS_No << 10);
		value = (DPS_No << 10);

		inst()->writeReg(slot(), baseaddr | 0x1C0, 0x1C0+value);     //PAS Offset (3V)
		inst()->writeReg(slot(), baseaddr | 0x1C4, DPS_No+0x100);            //PAS Gain (3V)
		inst()->writeReg(slot(), baseaddr | 0x1C8, 0x1C8+value);     //PAS Offset (6V)
		inst()->writeReg(slot(), baseaddr | 0x1CC, (0x80 | DPS_No)+0x100);     //PAS Gain (6V)
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	}

	for (int Pas_Range=0; Pas_Range<2; Pas_Range++)
	{
		csc::UINT32 value1,value2;
		//Select All DPS's
		inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);

		inst()->writeReg(slot(), 0x80202C,Pas_Range); 	//Set first PAS in a Range
		inst()->writeReg(slot(), 0x80222C,Pas_Range); 	//Set second PAS in a Range
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->writeReg(slot(), 0x80100C,0x0C); 	//Set Vext to VF
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);

		//Check used if Cal-Tables are loaded
		FOR_EACH_SEL_CH(DPS_No)
		{
			//Select Channel
			setChannel(DPS_No);
			inst()->select(sig());

			value1 = (0x1C0 + Pas_Range*8) | (DPS_No << 10);
			value2 = DPS_No + (Pas_Range * 0x80);
			value1 = value1 & 0xFFFF;

			//Readback the Static DAC Cal bits
			inst()->readReg(slot(),0x80105C, offset);
			inst()->readReg(slot(),0x801034, gain);
			gain = gain & 0xFF;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value1,
				offset,
				value1,
				"Readback the Static DAC Cal bits. Cal-Usage Offset)");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value2,
				gain,
				value2,
				"Readback the Static DAC Cal bits. Cal-Usage Gain");
			++index;
			inst()->writeReg(slot(), 0x80100C,0x8);	//Set Back to default
		}
	}

	//Check ADC Measurement
	for (irange=0; irange<4; irange++)
	{
		//Select All DPS's
		inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);

		inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config,(irange & 0x3) | 0x0008);  // @@ Set Multiply Factor
		inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config, 0x4000);                  // @@ Connect ADC to cal bus

		inst()->writeReg(slot(), 0x8010C8,0x1); 		//Start Measure

		do
		{
			inst()->isBusy(sig(),isBusy);
		} while (isBusy == true);

		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
		{
			//Select Channel
			setChannel(DPS_No);
			inst()->select(sig());

			value = (0x2C0 + (irange*8)) | (DPS_No << 10);
			value = value & 0xFFFF;

			//Readback the Measurement Cal values
			inst()->readReg(slot(),0x801038, offset);
			inst()->readReg(slot(),0x80103C, gain);

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value,
				offset,
				value,
				"Readback the Measurement Cal values. Cal-Usage Offset)");
			++index;
			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index + slot()),
				getCurrentTaskName(),
				U_HEX16,
				value + 0x4,
				gain,
				value + 0x4,
				"Readback the Measurement Cal values. Cal-Usage Gain");
			++index;
		}
	}

	//Check Diagnostics Cal Measurement
	//Select All DPS's CSCHDVIUse_Cal_Sets
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);

	inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config,(irange & 0x3) | 0x0008);  // @@ Set Multiply Factor
	inst()->writeReg(slot(), CSCHDVI_VIS_Measurement_Config, 0x5000);                  // @@ Connect ADC single ended

	inst()->writeReg(slot(), 0x801010, 0x7);	 	//Connect the Diagnostics to the Monitor
	inst()->writeReg(slot(), 0x8010C8,0x1); 		//Start Measure

	do
	{
		inst()->isBusy(sig(),isBusy);
	} while (isBusy == true);

	//Check used Cal Tables
	FOR_EACH_SEL_CH(DPS_No)
	{
		//Select Channel
		setChannel(DPS_No);
		inst()->select(sig());

		value = (0x2C0) | (DPS_No << 10);
		value = value & 0xFFFF;

		//Readback the Measurement Cal values
		inst()->readReg(slot(),0x801038, offset);
		inst()->readReg(slot(),0x80103C, gain);

		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value,
			offset,
			value,
			"Readback the Measurement Cal values. Cal-Usage Offset)");
		++index;
		/*ret =*/ ReportMsrmntResultOSI(
			getTestID(index + slot()),
			getCurrentTaskName(),
			U_HEX16,
			value + 0x4,
			gain,
			value + 0x4,
			"Readback the Measurement Cal values. Cal-Usage Gain");
		++index;
	}

	//Load Caltables out of flash into the BlockRams
	inst()->writeReg(slot(),0x800008,0x88);

	if (LTXC::Core::TesterBusIf().isSimMode())  // Need it, otherwize the following loop hangs in sim.
		inst()->writeReg(slot(),0x800014,0);

	do
	{
		inst()->readReg(slot(),0x800014,value);
		value = value & 0x1F;
	} while (value != 0);

	string str;

	ReportMsrmntResult(result? keTR_PASSED : keTR_FAILED);
	bool reset_pushed = DiagSupportLib::DiagUserReset();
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

