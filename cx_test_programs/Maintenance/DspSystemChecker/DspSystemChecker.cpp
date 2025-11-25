/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdAfx.h"

#include "TestExecApi.h"
#include "LbSupport.h"
#include "DspSystemChecker.h"
#include "DSP_CoaxRelayTest.h"
#include "DSP_FilterTest.h"
#include "DSP_FreqTest.h"
#include "CheckDspSystem.h"
#include "MathLib.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static	CCV_STATE g_ccvStatus		=	CCV_ABORTED;
static	UINT g_firstBoardSlot	=	0;
static	UINT g_slot				=	0;
		bool g_passFlag			=	false;
static	bool g_initialized		=	false;
unsigned long * abortFlag		=	NULL;
static  UINT g_digSlot          =   0;
static  UINT g_awgSlot          =   0;

        char buff[128],
			 test_name_buff[128],
			 slot_num_buff[32];

StiFlashHeader	eeprom;


static UINT GetSlotNumber (void);


extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    return FALSE;
}



extern "C" TESTAPP_API CCV_STATE RunTest() 
{   
	CheckDspSystem();
}



extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}


extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}


extern "C" TESTAPP_API void InitializeTest() 
{   
	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(2+1);

	g_digSlot = tester->GetModeVarInt ("DigitizerSlot");
	g_awgSlot = tester->GetModeVarInt ("AwgSlot");

	dig->BoardInit(g_digSlot);
	awg->BoardInit(g_awgSlot);


	
}


static UINT GetSlotNumber ()
{
    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 2)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first DIGHS board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
    }
    if (dighs->IsDigHs(slot))
        return slot;
    sprintf (message, "Slot %d is not a DIGHS board.", slot);
    TraceMessage(message);
    return 0;

}


extern "C" TESTAPP_API CCV_STATE DSP_Coax_Relay_Test() 
{   
	if (dig->IsDig(g_digSlot) && awg->IsAwg(g_awgSlot))
	{
	   dig->BoardInit(g_digSlot);
	   awg->BoardInit(g_awgSlot);
	   g_passFlag &= DSP_CoaxRelayTest(g_digSlot, g_awgSlot);
	}
}



extern "C" TESTAPP_API CCV_STATE DSP_FilterTests() 
{   
	if (dig->IsDig(g_digSlot) && awg->IsAwg(g_awgSlot))
	{
	   dig->BoardInit(g_digSlot);
	   awg->BoardInit(g_awgSlot);
	   g_passFlag &= DSP_FilterTest(g_digSlot, g_awgSlot);
	}
}




extern "C" TESTAPP_API CCV_STATE DSP_DDS_Frequency_Test() 
{   

	if (dig->IsDig(g_digSlot) && awg->IsAwg(g_awgSlot))
	{
	   dig->BoardInit(g_digSlot);
	   awg->BoardInit(g_awgSlot);
	   g_passFlag &= DSP_FreqTest(g_digSlot, g_awgSlot);
	}
	else 
	   g_passFlag = FALSE;
}



extern "C" TESTAPP_API CCV_STATE DspInitializeChecker() 
{   
    char instruct[128];
	
	// Identify board part serial number, part number. version, and revision
	if (awg->ReadEEPromHeader(g_awgSlot,eeprom) == STISTATUS_ERROR)
	{
		tester->SetFailed();
		sprintf (test_name_buff, "Could not read AWG eeprom");
		ShowTraceMessage (test_name_buff, MESSAGE_TYPE_ERROR);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	} 
	else
	{
		LbLogHeader(g_awgSlot, "AWG", eeprom);
	} // else awg->ReadEEPromHeader

	if (awg->ReadEEPromHeader(g_digSlot,eeprom) == STISTATUS_ERROR)
	{
		tester->SetFailed();
		sprintf (test_name_buff, "Could not read Dig eeprom");
		ShowTraceMessage (test_name_buff, MESSAGE_TYPE_ERROR);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	} 
	else
	{
		LbLogHeader(g_digSlot, "DIG", eeprom);
	} // else awg->ReadEEPromHeader


	if(tester->IsSequenceEnabled ("DSP_Coax_Relay_Test")== TRUE ||
	   tester->IsSequenceEnabled ("DSP_FilterTests")== TRUE ||
	   tester->IsSequenceEnabled ("DSP_DDS_Frequency_Test")== TRUE)
	{
	    sprintf(instruct,"Connect the outputs of the Dual AWG in Slot %d to\n"
           "the inputs of the Dual Digitizer in Slot %d respectively.", g_awgSlot, g_digSlot);

	    tester->PromptBox(instruct,PB_OK);
	}
}

