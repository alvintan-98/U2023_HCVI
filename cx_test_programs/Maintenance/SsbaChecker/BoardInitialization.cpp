// --------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

// Date     Revision Label    Engineer’s Name    Description of Change
// ======   ================  =================  =====================================================================
// 050603   R12.3.0           McFarland          SPR #100755.  Changed SBA_CONTROL_STATUS check to only check SBAs in slot 1.  


#include "StdAfx.h"             // Ssba Checker includes

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#undef  AUTONUM
#define AUTONUM SSBA_AUTONUM

static CCV_STATE CheckInitialization (UINT sbaSlot)
{
    unsigned short	data;
    unsigned short	readdata;
    BOOL            passFlag = TRUE;
    const char			*testString;

    testString = "SSBA Board Init";

    data = 0;

    tester->DLogTestTitle(testString);
    if (!sba->IsSba (sbaSlot))
    {
	g_passFlag = FALSE;
        tester->DLogFailMessage(sbaSlot,0,AUTONUM, testString, "Sba Board Not Found");
		return CCV_FAILED;
    }

    //  Check for proper initialization of registers.
    sba->ReadRegister(sbaSlot,BUS_RELAY_CONTROL, &readdata);    //Bus Relay control register
    data = 0xFFFF;
    passFlag&=tester->DLog (SSBA_AUTONUM, "SBA BUS_RELAY_CONTROL", readdata, data, data, U_HEX16, "", sbaSlot, 0);

    sba->ReadRegister(sbaSlot,MEASURE_RELAY_CONTROL, &readdata);    //Analog Bus relay control register
    data = 0x000F;
    readdata = readdata & 0x000F; //Note bits 7:4 are unpredictable, they are open.
    g_passFlag&=tester->DLog (SSBA_AUTONUM,"MEASURE_RELAY_CONTROL", readdata, data, data, U_HEX16, "", sbaSlot, 0);

    sba->ReadRegister(sbaSlot,SBA_CONTROL_STATUS, &readdata);    //CSR register


    if ((readdata & 0x0400) != 0x400)
    {
        tester->DLogTestMessage(0, "  SBA C&S Reg: External Reference not Detected");
    }

    sba->ReadRegister(sbaSlot,SBA_CONTROL_STATUS, &readdata);	// Reg. Addr. 0x08
    if ((readdata & 0x0400) == 0x200)
    {
        tester->DLogFailMessage(sbaSlot,0,AUTONUM, "SBA C&S Reg", "POWER Failure Bit Set");
    }

    // D. McFarland 5/17/05 -- SPR #100755.  This SPR was complaining about problems with the SSBA 
    // check on an EX with SSBA's that are in crates 1-3.  Changed the code so it only checks the
    // SSBA in slot 1.  The least significant bit in the SBA_CONTROL_STATUS register merely lights
    // a status LED.  This LED is tied to an outside indicator for the first SSBA board, but
    // is not visible for the other 3 boards, so Chris Hannaford recommended ignoring the check 
    // for all but slot 1.

    if (sbaSlot==1)
    {
        data = 0x0007;

        readdata = readdata & 0x0007;
        passFlag&=tester->DLog (SSBA_AUTONUM, "SBA_CONTROL_STATUS", readdata, data, data, U_HEX16, "", sbaSlot, 0);
    }
    else
        passFlag&=tester->DLog (SSBA_AUTONUM, "SBA_CONTROL_STATUS only checked on SBA slot 1", TRUE, TRUE, TRUE, U_BOOL, "", sbaSlot, 0);

    tester->DLog(SSBA_AUTONUM, "SSBA Initialization", passFlag,TRUE, TRUE, U_BOOL, "", sbaSlot, 0);
    g_passFlag &= passFlag;
    return passFlag ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE BoardInitialization() 
{
	UINT slot = GetSlotNumber();
	if (slot) {
		return CheckInitialization(slot);
	}
	return CCV_NOT_RUN;
}

