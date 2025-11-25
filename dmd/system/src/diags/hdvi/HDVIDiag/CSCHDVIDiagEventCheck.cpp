//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

/*
 * Jan 21st 2010, RGB: Changed for Write Enable bits (indicated by @@ )
*/
#include <string>
#include <cmath>
#include "CSCHDVIDiagEventCheck.h"
#include "PhxUtils.h"

//version stuff
#define __CSCHDVIVERSION "$Rev: 948 $"

extern DiagRegistry localRegistry[];

std::string Event_Check_Diagnostics::getBuildDate()
{
	return __DATE__;
}

std::string Event_Check_Diagnostics::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 Event_Check_Diagnostics::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}


using namespace std;

void Event_Check_Diagnostics::UpdateCharParams()
{
}

bool Event_Check_Diagnostics::test()
{
	bool result,blBusyFlag/*,Inc_Event,Dec_Event,No_Loop*/;
//    double measuredCurrent;
	csc::UINT32 baseaddr,caladdr;
	csc::UINT32 Inc_Value,Dec_Value,Cur_Value,Inc_Addr,Dec_Addr,Cur_Ptr,Event_Mode_In;
	csc::UINT32 values[0x100];
	csc::UINT32 Current_Pointer,Start_Pointer,Stop_Pointer,Inc_Pointer,Dec_Pointer,Inc_Data,Dec_Data,Cur_Data;
	int DPS_No,Trig;
	csc::UINT32 iTimeoutCounter;
	csc::UINT32 value, Event_Mode;
	bool Backplane_Event;
	bool reset_pushed;
	int index = 0;
	//int ret;


	const char *testName = "Check events";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	result = true;
	//Inc_Event = true;
	//Dec_Event = true;
	//No_Loop = true;
	Backplane_Event = false; //true; // set tru to send and recieve events over the backplane.

	if (Backplane_Event)
	{
		inst()->writeReg(slot(),0x148, 0x300);
		inst()->writeReg(slot(),0xD4, 0xFF);           //Init BI HDVI board
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	}

	//Fill Wave Memory with default Values
	for (DPS_No=0; DPS_No<72; DPS_No++)
	{
		if (DPS_No < 64)
		{
			baseaddr = 0xA00000 | ((DPS_No & 0x0F) << 14);
			inst()->writeReg(slot(),0x800008,0x84 + ((DPS_No & 0x30)>>4));
		}
		else
		{
			baseaddr = 0xA00000 | ((DPS_No & 0x7) << 14 | 0x20000);
			inst()->writeReg(slot(),0x800008,0x83);
		}
		value = (DPS_No << 8);

		// Write Wave Table        CSCHDVIDiagDacCor.cpp:57: warning: unsigned int format, long unsigned int arg
		for(caladdr = 0; caladdr <= 100; caladdr++)
		{
			values[caladdr] = value | caladdr;
		}
		inst()->burstWrite(slot(), baseaddr, 0x100, &values[0]);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	}
	waitForHdviReady();

 
    //Initialize the BI
//    inst()->writeReg(slot(), BI_TRG_BKPL, 0x300);
//    inst()->writeReg(slot(), BI_TRG_BKPL, 0x30);
//    for (Event_No=0; Event_No<10; Event_No++)
//    {	//Fill Tables in Memory
//        inst()->writeReg(slot(), BI_TRG_DAT+(Event_No<<7), 0xC000043F);
//        inst()->writeReg(slot(), BI_TRG_ADD+(Event_No<<7), Event_No);
//	inst()->writeReg(slot(), BI_TRG_ARM+(Event_No<<2), 0x30);
//    }

	//=============================== Test with Increment Event ========================================================
	//Select All DPS's
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
	inst()->writeReg(slot(), 0x8010E8, 10);	// Set Stop Pointer
	inst()->writeReg(slot(), 0x8010E4, 5);		// Set Start Pointer
	inst()->writeReg(slot(), 0x801058, 0x1234);	// Set Default Data to check if pre-load is gone

	Cur_Ptr = 5;
    Inc_Addr = 5;
    Dec_Addr = 5;
	Cur_Value = 0x1234;
    for (csc::UINT32 Trig_Cnt=0; Trig_Cnt<20; Trig_Cnt++)
    {
        inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
// @@        if (Trig_Cnt<8) Event_Mode_In = 0x1FA0+Trig_Cnt;
// @@        else Event_Mode_In = 0x1FA1;                           // Set Trigger 1 on Inc Event and Trigger 2 on Dec Event    
// @@        inst()->writeReg(slot(), 0x8010EC, Event_Mode_In);

		inst()->writeReg(slot(),CSCHDVI_VIS_MeasBufControl, 0x001F);   // @@ Disable measure events
        if (Trig_Cnt<8) Event_Mode_In = 0x4A00 + Trig_Cnt;          // @@
            else Event_Mode_In = 0x4A01;                            // @@ Set Trigger 1 on Inc Event and Trigger 2 on Dec Event    
		inst()->writeReg(slot(), CSCHDVI_VIS_Events, Event_Mode_In | 0x9010);  // @@ Add WE bits
		waitForHdviReady();

		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
		{
			//Select Channel
			setChannel(DPS_No);
			index = 0;
			inst()->select(sig());
			inst()->setAccuracyMode(sig(), CSC::DMD::HDVI_ACCURACY_LOW);

			iTimeoutCounter = 20;
			inst()->isBusy(sig(),blBusyFlag);
			while((blBusyFlag==true)&&(iTimeoutCounter>0))
			{
				iTimeoutCounter--;
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
				inst()->isBusy(sig(),blBusyFlag);
			}

				//Readback the Event Values
			inst()->readReg(slot(),0x8010E0, Current_Pointer);
			inst()->readReg(slot(),0x8010E4, Start_Pointer);
			inst()->readReg(slot(),0x8010E8, Stop_Pointer);
			inst()->readReg(slot(),0x8010EC, Event_Mode);
			inst()->readReg(slot(),0x801110, Inc_Pointer);
			inst()->readReg(slot(),0x801114, Dec_Pointer);
			inst()->readReg(slot(),0x801108, Inc_Data);
			inst()->readReg(slot(),0x80110C, Dec_Data);
			inst()->readReg(slot(),0x801058, Cur_Data);
			//Determine Limits
			if (Trig_Cnt != 0)	Cur_Value = Cur_Ptr + (DPS_No << 8);	//Pre-Load
			Inc_Value = Inc_Addr + (DPS_No << 8);	//Pre-Load
			Dec_Value = Dec_Addr + (DPS_No << 8);	//Pre-Load

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Cur_Ptr,
				Current_Pointer,
				Cur_Ptr,
				"Test with Increment Event - Current_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Event_Mode_In,
				Event_Mode,
				Event_Mode_In,
				"Test with Increment Event - Event_Mode");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				5,
				Start_Pointer,
				5,
				"Test with Increment Event - Start_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				10,
				Stop_Pointer,
				10,
				"Test with Increment Event - Stop_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Inc_Addr,
				Inc_Pointer,
				Inc_Addr,
				"Test with Increment Event - Inc_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Addr,
				Dec_Pointer,
				Dec_Addr,
				"Test with Increment Event - Dec_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Addr,
				Dec_Pointer,
				Dec_Addr,
				"Test with Increment Event - Dec_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Value,
				Dec_Data, 
				Dec_Value,
				"Test with Increment Event - Dec_Data");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Inc_Value,
				Inc_Data, 
				Inc_Value,
				"Test with Increment Event - Inc_Data");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Cur_Value,
				Cur_Data, 
				Cur_Value,
				"Test with Increment Event - Cur_Data");
			index++;

			if ((Current_Pointer != Cur_Ptr) || (Event_Mode != Event_Mode_In) ||
				(Start_Pointer != 5) || (Stop_Pointer != 10) ||
				(Inc_Pointer != Inc_Addr) || (Dec_Pointer != Dec_Addr) ||
				((Dec_Data - (DPS_No << 8)) != Dec_Value) || ((Inc_Data - (DPS_No << 8)) != Inc_Value) ||
				((Cur_Data - (DPS_No << 8)) != Cur_Value))
			{
				result = false;
				//Inc_Event = false;
				ReportMsrmntResult(keTR_FAILED);

				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return 0;  //return UDS::RESET;
				}
			}
			else
			{
				ReportMsrmntResult(keTR_PASSED);

				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return 0;  //return UDS::RESET;
				}
			}
		}
		setChannel(15);
		inst()->select(sig());

//        //Connect Event 1 of DIBU to Event 1 of HDVI
//        m_bpmSpiInterface->routeOneEvent(9,0x01,slot(),0x01)
//               
		if (Trig_Cnt < 8) Trig = Trig_Cnt;
		else Trig = 1;

		if (Backplane_Event)
		{
			inst()->writeReg(slot(),0x148, 0x30 + Trig);
			//inst()->writeReg(slot(),0xA0, 0x30);
			inst()->writeReg(slot(),0x148, 0x40);
			//inst()->writeReg(slot(),0x148, 0x20);
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		}
		else    inst()->writeReg(slot(), 0x8010FC, Trig);	//Give Trigger 1

		waitForHdviReady();

		// Update the shadow pointers
		Cur_Ptr = 5 + Trig_Cnt;
		while(Cur_Ptr > 10) Cur_Ptr = Cur_Ptr - 6;
	
		if (Cur_Ptr == 10) Inc_Addr = 5;
		else  Inc_Addr = Cur_Ptr +1;
		if (Cur_Ptr == 5) Dec_Addr = 10;
		else  Dec_Addr = Cur_Ptr -1;

	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	waitForHdviReady();
	iTimeoutCounter = 20;
	inst()->isBusy(sig(),blBusyFlag);
	while((blBusyFlag == true) && (iTimeoutCounter > 0))
	{
		iTimeoutCounter--;
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->isBusy(sig(),blBusyFlag);
	}

	//=============================== Test with decrement Event ========================================================
	//Select All DPS's
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
	inst()->writeReg(slot(), 0x8010E8, 10);		//Set Stop Pointer
	inst()->writeReg(slot(), 0x8010E4, 5);		//Set Start Pointer
	inst()->writeReg(slot(), 0x801058, 0x4321);	// Set Default Data to check if pre-load is gone
// @@    Event_Mode_In = 0x1F21;
// @@    inst()->writeReg(slot(), 0x8010EC, Event_Mode_In);	//Set Trigger 1 on Inc Event and Trigger 2 on Dec Event    
	Event_Mode_In = 0x4201;                                                         // @@ Set Trigger 1 on Inc Event and Trigger 2 on Dec Event
	inst()->writeReg(slot(), CSCHDVI_VIS_Events, Event_Mode_In | 0x9010);  // @@ Add WE bits

	Cur_Ptr = 5;
    Inc_Addr = 5;
    Dec_Addr = 5;
	Cur_Value = 0x4321;
	waitForHdviReady();
	for (csc::UINT32 Trig_Cnt=0; Trig_Cnt<20; Trig_Cnt++)
	{
		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
		{
			//Select Channel
			setChannel(DPS_No);
			index = 100;
			inst()->select(sig());
			waitForHdviReady();

				//Readback the Event Values
			inst()->readReg(slot(),0x8010E0, Current_Pointer);
			inst()->readReg(slot(),0x8010E4, Start_Pointer);
			inst()->readReg(slot(),0x8010E8, Stop_Pointer);
			inst()->readReg(slot(),0x8010EC, Event_Mode);
			inst()->readReg(slot(),0x801110, Inc_Pointer);
			inst()->readReg(slot(),0x801114, Dec_Pointer);
			inst()->readReg(slot(),0x801108, Inc_Data);
			inst()->readReg(slot(),0x80110C, Dec_Data);
			inst()->readReg(slot(),0x801058, Cur_Data);
			//Determine Limits
			if (Trig_Cnt != 0)	Cur_Value = Cur_Ptr + (DPS_No << 8);	//Pre-Load
			Inc_Value = Inc_Addr + (DPS_No << 8);	//Pre-Load
			Dec_Value = Dec_Addr + (DPS_No << 8);	//Pre-Load
	

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Cur_Ptr,
				Current_Pointer,
				Cur_Ptr,
				"Test with decrement Event - Current_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Event_Mode_In,
				Event_Mode,
				Event_Mode_In,
				"Test with decrement Event - Event_Mode");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				5,
				Start_Pointer,
				5,
				"Test with decrement Event - Start_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				10,
				Stop_Pointer,
				10,
				"Test with decrement Event - Stop_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Inc_Addr,
				Inc_Pointer,
				Inc_Addr,
				"Test with decrement Event - Inc_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Addr,
				Dec_Pointer,
				Dec_Addr,
				"Test with decrement Event - Dec_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Addr,
				Dec_Pointer,
				Dec_Addr,
				"Test with decrement Event - Dec_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Value,
				Dec_Data, 
				Dec_Value,
				"Test with decrement Event - Dec_Data");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Inc_Value,
				Inc_Data, 
				Inc_Value,
				"Test with decrement Event - Inc_Data");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Cur_Value,
				Cur_Data, 
				Cur_Value,
				"Test with decrement Event - Cur_Data");
			index++;

			if ((Current_Pointer != Cur_Ptr) || (Event_Mode != Event_Mode_In) ||
				(Start_Pointer != 5) || (Stop_Pointer != 10) ||
				(Inc_Pointer != Inc_Addr) || (Dec_Pointer != Dec_Addr) ||
				((Dec_Data - (DPS_No << 8)) != Dec_Value) || ((Inc_Data - (DPS_No << 8)) != Inc_Value) ||
				((Cur_Data - (DPS_No << 8)) != Cur_Value))
			{
				result = false;
				//Dec_Event = false;
				ReportMsrmntResult(keTR_FAILED);

				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return 0;  //return UDS::RESET;
				}
			}
			else
			{
				ReportMsrmntResult(keTR_PASSED);

				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return 0;  //return UDS::RESET;
				}
			}
		}
		setChannel(15);
		inst()->select(sig());

		if (Backplane_Event)
		{
			inst()->writeReg(slot(),0x148, 0x32);
			//inst()->writeReg(slot(),0xA0, 0x30);
			inst()->writeReg(slot(),0x148, 0x40);
			//inst()->writeReg(slot(),0x148, 0x20);
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		}
		else  inst()->writeReg(slot(), 0x8010FC, 0x2);	//Give Trigger 2 (Decrement)

		waitForHdviReady();
		if (Trig_Cnt != 0){
			//Update the shadow pointers
			if (Cur_Ptr == 5) Cur_Ptr = 10;
			else Cur_Ptr = Cur_Ptr-1;
		}
		if (Cur_Ptr == 10) Inc_Addr = 5;
		else  Inc_Addr = Cur_Ptr + 1;
		if (Cur_Ptr == 5) Dec_Addr = 10;
		else  Dec_Addr = Cur_Ptr -1;
	}

	waitForHdviReady();

	//=============================== Test with Increment Event an no looping =============================================
	//Select All DPS's
	inst()->selectBrdGrp(slot(),IC_SG_SYS_BRD_ALL);
	inst()->writeReg(slot(), 0x8010E8, 10);		//Set Stop Pointer
	inst()->writeReg(slot(), 0x8010E4, 5);		//Set Start Pointer
	inst()->writeReg(slot(), 0x801058, 0x4321);	// Set Default Data to check if pre-load is gone
//    Event_Mode_In = 0x0F30;
//    inst()->writeReg(slot(), 0x8010EC, Event_Mode_In);	//Set Trigger 0 on Inc Event and Trigger 3 on Dec Event    
	Event_Mode_In = 0x0300;                                                         // @@ Set Trigger 0 on Inc Event and Trigger 3 on Dec Event
	inst()->writeReg(slot(), CSCHDVI_VIS_Events, Event_Mode_In | 0x9010);  // @@ Add WE bits

	Cur_Ptr = 5;
    Inc_Addr = 5;
	Dec_Addr = 5; //10; // fixed decrement event. decrement event will not loop when starting from startptr

	Cur_Value = 0x4321;
	waitForHdviReady();
	for (csc::UINT32 Trig_Cnt=0; Trig_Cnt<20; Trig_Cnt++)
	{
		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
		{
			//Select Channel
			setChannel(DPS_No);
			index = 200;
			inst()->select(sig());
			waitForHdviReady();

			//Readback the Event Values
			inst()->readReg(slot(),0x8010E0, Current_Pointer);
			inst()->readReg(slot(),0x8010E4, Start_Pointer);
			inst()->readReg(slot(),0x8010E8, Stop_Pointer);
			inst()->readReg(slot(),0x8010EC, Event_Mode);
			inst()->readReg(slot(),0x801110, Inc_Pointer);
			inst()->readReg(slot(),0x801114, Dec_Pointer);
			inst()->readReg(slot(),0x801108, Inc_Data);
			inst()->readReg(slot(),0x80110C, Dec_Data);
			inst()->readReg(slot(),0x801058, Cur_Data);
			//Determine Limits
			if (Trig_Cnt != 0)	Cur_Value = Cur_Ptr + (DPS_No << 8);	//Pre-Load
			Inc_Value = Inc_Addr + (DPS_No << 8);	//Pre-Load
			Dec_Value = Dec_Addr + (DPS_No << 8);	//Pre-Load

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Cur_Ptr,
				Current_Pointer,
				Cur_Ptr,
				"Test with Increment Event and no looping - Current_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Event_Mode_In,
				Event_Mode,
				Event_Mode_In,
				"Test with Increment Event and no looping - Event_Mode");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				5,
				Start_Pointer,
				5,
				"Test with Increment Event and no looping - Start_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				10,
				Stop_Pointer,
				10,
				"Test with Increment Event and no looping - Stop_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Inc_Addr,
				Inc_Pointer,
				Inc_Addr,
				"Test with Increment Event and no looping - Inc_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Addr,
				Dec_Pointer,
				Dec_Addr,
				"Test with Increment Event and no looping - Dec_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Addr,
				Dec_Pointer,
				Dec_Addr,
				"Test with Increment Event and no looping - Dec_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Value,
				Dec_Data, 
				Dec_Value,
				"Test with Increment Event and no looping - Dec_Data");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Inc_Value,
				Inc_Data, 
				Inc_Value,
				"Test with Increment Event and no looping - Inc_Data");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Cur_Value,
				Cur_Data, 
				Cur_Value,
				"Test with Increment Event and no looping - Cur_Data");
			index++;

			if ((Current_Pointer != Cur_Ptr) || (Event_Mode != Event_Mode_In) ||
				(Start_Pointer != 5) || (Stop_Pointer != 10) ||
				(Inc_Pointer != Inc_Addr) || (Dec_Pointer != Dec_Addr) ||
				((Dec_Data - (DPS_No << 8)) != Dec_Value) || ((Inc_Data - (DPS_No << 8)) != Inc_Value) ||
				((Cur_Data - (DPS_No << 8)) != Cur_Value))
			{
				result = false;
				//No_Loop = false;
				ReportMsrmntResult(keTR_FAILED);
				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed){
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return 0;  //return UDS::RESET;
				}
			}else
			{
				ReportMsrmntResult(keTR_PASSED);
				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed){
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return 0;  //return UDS::RESET;
				}
			}
		}
		setChannel(15);
		inst()->select(sig());
		if (Backplane_Event)
		{
			inst()->writeReg(slot(),0x148, 0x30);
            //inst()->writeReg(slot(),0xA0, 0x30);
            inst()->writeReg(slot(),0x148, 0x40);
            //inst()->writeReg(slot(),0x148, 0x20);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
        }
        else  inst()->writeReg(slot(), 0x8010FC, 0x0);	//Give Trigger 0 

        waitForHdviReady();     	


		//Update the shadow pointers
		if (Cur_Ptr != 10) Cur_Ptr = 5 + Trig_Cnt;
		
		if (Cur_Ptr == 10) Inc_Addr = 10;
		else  Inc_Addr = Cur_Ptr + 1;
		if (Cur_Ptr == 5) Dec_Addr = 5;
		else  Dec_Addr = Cur_Ptr -1;

	}

	//=============================== Test with Decrement Event an no looping =============================================
	//Select All DPS's
	setChannel(15);
	inst()->select(sig());
	if (Backplane_Event)
	{
		inst()->writeReg(slot(),0x148, 0x33);
        //inst()->writeReg(slot(),0xA0, 0x30);
        inst()->writeReg(slot(),0x148, 0x40);
        //inst()->writeReg(slot(),0x148, 0x20);
        PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
    }
    else  inst()->writeReg(slot(), 0x8010FC, 0x3);	//Give Trigger 3 (Decrement) 

	waitForHdviReady();

	//No_Loop = true;
	//Update the shadow pointers
	Inc_Addr = Cur_Ptr;
	Cur_Ptr = Cur_Ptr - 1;
	Dec_Addr = Cur_Ptr - 1;

	for (csc::UINT32 Trig_Cnt=0; Trig_Cnt<20; Trig_Cnt++)
	{
		//Check used Cal Tables
		FOR_EACH_SEL_CH(DPS_No)
    	{	//Select Channel
			setChannel(DPS_No);
			index = 300;
			inst()->select(sig());

			waitForHdviReady();
			iTimeoutCounter = 20;
			inst()->isBusy(sig(),blBusyFlag);
			while((blBusyFlag==true)&&(iTimeoutCounter>0))
			{
				iTimeoutCounter--;
				PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
				inst()->isBusy(sig(),blBusyFlag);
			}
			//1. Increment Event for VIS with looping
			//2. Decrement Event for VIS with looping

			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

				//Readback the Event Values
			inst()->readReg(slot(),0x8010E0, Current_Pointer);
			inst()->readReg(slot(),0x8010E4, Start_Pointer);
			inst()->readReg(slot(),0x8010E8, Stop_Pointer);
			inst()->readReg(slot(),0x8010EC, Event_Mode);
			inst()->readReg(slot(),0x801110, Inc_Pointer);
			inst()->readReg(slot(),0x801114, Dec_Pointer);
			inst()->readReg(slot(),0x801108, Inc_Data);
			inst()->readReg(slot(),0x80110C, Dec_Data);
			inst()->readReg(slot(),0x801058, Cur_Data);
			//Determine Limits
			Cur_Value = Cur_Ptr + (DPS_No << 8);	//The Start/Current Pointer is not written so the counters continue
			Inc_Value = Inc_Addr + (DPS_No << 8);	//
			Dec_Value = Dec_Addr + (DPS_No << 8);	//

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Cur_Ptr,
				Current_Pointer,
				Cur_Ptr,
				"Test with Decrement Event and no looping - Current_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Event_Mode_In,
				Event_Mode,
				Event_Mode_In,
				"Test with Decrement Event and no looping - Event_Mode");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				5,
				Start_Pointer,
				5,
				"Test with Decrement Event and no looping - Start_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				10,
				Stop_Pointer,
				10,
				"Test with Decrement Event and no looping - Stop_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Inc_Addr,
				Inc_Pointer,
				Inc_Addr,
				"Test with Decrement Event and no looping - Inc_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Addr,
				Dec_Pointer,
				Dec_Addr,
				"Test with Decrement Event and no looping - Dec_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Addr,
				Dec_Pointer,
				Dec_Addr,
				"Test with Decrement Event and no looping - Dec_Pointer");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Dec_Value,
				Dec_Data, 
				Dec_Value,
				"Test with Decrement Event and no looping - Dec_Data");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Inc_Value,
				Inc_Data, 
				Inc_Value,
				"Test with Decrement Event and no looping - Inc_Data");
			index++;

			/*ret =*/ ReportMsrmntResultOSI(
				getTestID(index),
				getCurrentTaskName(),
				U_HEX32,
				Cur_Value,
				Cur_Data, 
				Cur_Value,
				"Test with Decrement Event and no looping - Cur_Data");
			index++;

			if ((Current_Pointer != Cur_Ptr) || (Event_Mode != Event_Mode_In) ||
				(Start_Pointer != 5) || (Stop_Pointer != 10) ||
				(Inc_Pointer != Inc_Addr) || (Dec_Pointer != Dec_Addr) ||
				((Dec_Data - (DPS_No << 8)) != Dec_Value) || ((Inc_Data - (DPS_No << 8)) != Inc_Value) ||
				((Cur_Data - (DPS_No << 8)) != Cur_Value))
			{
				result = false;
				//No_Loop = false;
				ReportMsrmntResult(keTR_FAILED);

				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());
					return 0;  //return UDS::RESET;
				}
			}
			else
			{
				ReportMsrmntResult(keTR_PASSED);

				reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed) {
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User\n";
					m_dlog->DLogTestMessage(1,  str.c_str());
					return 0;  //return UDS::RESET;
				}
			}
		}
		setChannel(15);
		inst()->select(sig());
		if (Backplane_Event)
		{
			inst()->writeReg(slot(),0x148, 0x33);
            //inst()->writeReg(slot(),0xA0, 0x30);
            inst()->writeReg(slot(),0x148, 0x40);
            //inst()->writeReg(slot(),0x148, 0x20);
            PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
        }
        else  inst()->writeReg(slot(), 0x8010FC, 0x3);	//Give Trigger 3 (Decrement) 

		//Update the shadow pointers
		if (Cur_Ptr != 5) Cur_Ptr = Cur_Ptr - 1;
	
		Inc_Addr = Cur_Ptr + 1;
		if (Cur_Ptr == 5) Dec_Addr = 5;
		else  Dec_Addr = Cur_Ptr -1;
    }

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	iTimeoutCounter = 20;
	inst()->isBusy(sig(),blBusyFlag);
	while((blBusyFlag==true)&&(iTimeoutCounter>0))
	{
		iTimeoutCounter--;
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->isBusy(sig(),blBusyFlag);
	}

	waitForHdviReady();

	if (Backplane_Event)
	{
		inst()->writeReg(slot(),0x148, 0x200);         //Disable all Event-Out
        //inst()->writeReg(slot(),0x148, 0x20);          //Deselect Event-Out
		inst()->writeReg(slot(),0xD4, 0x00);           //Disable Events to IC
        //inst()->writeReg(slot(),0xC0, 0x00);           //Tri-State Enable
	}

	ReportMsrmntResult(result? keTR_PASSED : keTR_FAILED);
	reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed) {
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User\n";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return keTR_ABORTED;  //return UDS::RESET;
	}

	// All measurements have been done
	// Decide what to return Pass or Fail and...
	setResult(result);

	return result;
}
