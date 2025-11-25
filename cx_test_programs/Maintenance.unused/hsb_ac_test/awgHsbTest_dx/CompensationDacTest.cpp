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

extern "C" TESTAPP_API void CompensationDacTest() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	CString chStr;
	CString str;
	chStr = "Channel 1 ";
	int slot = tester->GetModeVarInt("SLOT");
	//int slot = tester->GetParmInt("SLOT");
	int chan = tester->GetParmInt("CHANNEL");
    unsigned int   addressOffset = 0x00;
	unsigned short compRelay	 = 0x05; //connect comp DAC to Diff Amp
	UINT adrOffset = 0;
    if (chan == 2)
	{
		chStr = "Channel 2 ";
		addressOffset = 0x10;
		adrOffset = AWGHSB_ADR_OFFSET;
	}

	float voltExpect  = 0.0;
	float voltMeas	  = 0.0;
	float value       = 0.0;
	awghsb->WriteRegister(slot, AWGHSB_COMP_SEL_RLY + addressOffset,  compRelay);

	for(int i = 0; voltExpect < 5.00; i++ )
	{
		voltExpect = -5 + i*0.5;
/*		value = voltExpect;
		if (value > 5.0 - DAC_LSB ) 
            value = 5.0 - DAC_LSB;
        else if (value < -5.0 )             
            value = -5.0;

        STEPREG bits = (1 + value/5.0) * 32768;  
*/	          
        //awghsb->WriteRegister(slot,AWGHSB_COMP_DAC_P_REG + adrOffset, bits);
        //AwgHsbSetCompensationDacBits ( slot, chan, AWGHSB_COMPDAC_P, bits);
        AwgHsbSetCompensationDac (slot, chan, AWGHSB_COMPDAC_P, voltExpect);
		str.Format("%s%s%lf%s%lf%s",chStr,"Comp Dac P expect ",voltExpect, "v measure ",voltMeas, "v");
		tester->DLog(AUTONUM,str,voltMeas,0,63,U_INT);
        
        //awghsb->WriteRegister(slot,AWGHSB_COMP_DAC_M_REG + adrOffset, bits);
        //AwgHsbSetCompensationDacBits ( slot, chan, AWGHSB_COMPDAC_M, bits);
		AwgHsbSetCompensationDac (slot, chan, AWGHSB_COMPDAC_M, voltExpect);
		str.Format("%s%s%lf%s%lf%s",chStr,"Comp Dac M expect ",voltExpect, "v measure ",voltMeas, "v");
		tester->DLog(AUTONUM,str,voltMeas,0,63,U_INT);
	}
	//AwgHsbSetCompensationDacBits (UINT slot, UINT pin, AWGHSB_COMPDAC_TYPE dac, STEPREG bits);

}

