// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void ConnectionTest() 
{   // connection Test channel1
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	CString chStr;
	CString str;
	chStr = "Channel 1 ";
    int awgSlot = tester->GetModeVarInt("SLOT");
	//int awgSlot = tester->GetParmInt("SLOT");
	int awg_chan = tester->GetParmInt("CHANNEL");
    unsigned int   addressOffset = 0x00;
	unsigned short compRelay	 = AWGHSB_COMPDAC_RLY_50 + AWGHSB_COMPDAC_RLY_GND; 
	UINT adrOffset = 0;

    if (awg_chan == 2)
	{
		chStr = "Channel 2 ";
		addressOffset = 0x10; //for comp Dac connection ch2
	
	}

	float voltExpect  = 0.0;
	float voltMeas	  = 0.0;
	float value       = 0.0;
	awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  compRelay);

	awghsb->SetFilter(awgSlot, awg_chan, AWGHSB_FILTER_BYPASS);
	//AwgHsbSetAttenuation(awgSlot, awg_chan, AWGHSB_ATTENUATOR_TYPE attenuator, AWGHSB_ATTENUATION_TYPE attenuation);	
	AwgHsbSetAttenuation(awgSlot, awg_chan, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_0DB);	
	awghsb->WriteRegister(awgSlot, AWGHSB_ATTEN_1_RLY + addressOffset,  AWGHSB_ATT_0DB);
	//AwgHsbSetAttenuation(awgSlot, awg_chan, AWGHSB_ATTEN_OUT, AWGHSB_ATTEN_0DB);	
    //AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_P, voltExpect);
    



}

