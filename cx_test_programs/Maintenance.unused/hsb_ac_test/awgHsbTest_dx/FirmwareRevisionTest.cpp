// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#define DIGHSB_CPLD_REG 0x8f
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void FirmwareRevisionTest() 
{   // Firmware Revision Test
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	CString str;
	unsigned int FPGA = 0; 
	char FpgaName[50]; 
	int  FpgaRev   = 0; 
	int lowLimit[3]= {tester->GetParmInt("FPGA_FIRM_LO_LIMIT"), tester->GetParmInt("CPLD1_FIRM_LO_LIMIT"), tester->GetParmInt("CPLD2_FIRM_LO_LIMIT")}; 
	int hiLimit[3] = {tester->GetParmInt("FPGA_FIRM_HI_LIMIT"), tester->GetParmInt("CPLD1_FIRM_HI_LIMIT"), tester->GetParmInt("CPLD2_FIRM_HI_LIMIT")};
	unsigned int awgSlot = GetSlotNumber(AWGHSB);
	
	getSerialAndVersion(awgSlot, AWGHSB);
	for(FPGA = 0; FPGA<=2; FPGA ++)
	{
		dighsb->FPGARev(awgSlot, FPGA, FpgaName, &FpgaRev); //should be awghsb->, but does not work
													     //use dighsb for now
		str.Format("Firmware name #: %5s, Revision # %4d\n",FpgaName,FpgaRev);
		tester->DLog(AUTONUM, str, FpgaRev, lowLimit[FPGA], hiLimit[FPGA], U_INT );
	}
}

