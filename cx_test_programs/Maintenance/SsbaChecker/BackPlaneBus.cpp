// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"             // Ssba Checker includes

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE OviFifoCheck(UINT slot)
{
    USHORT data1;
    USHORT data[4095], rdata[4095];
    int i;
    UINT oviSlot = FindOviBoardInCage(slot);
    char comment [128];

    data1= 1;
    BOOL passFlag = TRUE;

    const char * FifoTestName = "SSBA_CK OVI FIFO Test";
    tester->DLogTestTitle (FifoTestName);

    if (!oviSlot) 
    {
        sprintf(comment,"FIFO check not done: OVI Board is not present in slot %d", oviSlot);
        tester->DLogTestMessage(1,comment);
        return CCV_NOT_RUN;
    } // else tester->DLog(AUTONUM);	// Keep ID's consistant

    for (i = 0 ; i < 32 ; i++) {
        rdata[i] = 0x0;
        data[i] = 0x0;
    }

    ovi->GateOn(oviSlot);

    /* board reset */
    ovi->WriteRegister ( oviSlot, VI_CONTROL_STATUS, 0x8000);

    ovi->WriteRegister ( oviSlot, VI_CONTROL_STATUS, 0x1000);  /* reset FIFO */
    ovi->WriteRegister ( oviSlot, VI_CONTROL_STATUS, 0x0000);

    /* disable adc enable diag reg */
    ovi->WriteRegister ( oviSlot, VI_CONTROL_STATUS, 0x0140);
    data1 = 0x1;
    for (i = 0 ; i < 32 ; i++) {

        if (i==18) data1=0x5555;
        if (i==19) data1=0xAAAA;
        if (i==16) data1=0xFFFF;
        if (i==17) data1=0x0000;
        if (i==20) data1=1;

        data[i]=data1;
        ovi->WriteRegister ( oviSlot, ADC_DIAGNOSTICS, data1);
        ovi->WriteRegister ( oviSlot, VI_CONTROL_STATUS, 0x01C0); /* clock fifo */
        ovi->WriteRegister ( oviSlot, VI_CONTROL_STATUS, 0x0140);
        //data1 += 0x1111;
        if ((i<16)||(i>19)) data1<<=1;
    }

    ovi->WriteRegister ( oviSlot, VI_CONTROL_STATUS, 0x0040); /* disable diag reg */

    /* First Piped read throw away  */
    sba->ClearPipeLine(oviSlot, DATAFIFO);
    for (i = 0 ; i < 32 ; i++)
    {
        ovi->ReadRegister( oviSlot, DATAFIFO, &rdata[i], FALSE);
        passFlag &= tester->DLog (SSBA_AUTONUM, FifoTestName, rdata[i], data[i], data[i], U_HEX16, "", slot, 0);
    }
    ovi->WriteRegister ( oviSlot, VI_CONTROL_STATUS, 0x0000);
    ovi->BoardInit( oviSlot);
    ovi->GateOff(oviSlot);
    sprintf(comment,"OVI FIFO Test %s", (passFlag) ? "PASSED" : "FAILED");
    tester->DLog(SSBA_AUTONUM, comment, passFlag, TRUE, TRUE, U_BOOL, "", slot, 0);
    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE OviFIFO()
{
	UINT slot;
	slot = GetSlotNumber();
	if (slot)
        return OviFifoCheck(slot);
	return CCV_NOT_RUN;
}

static CCV_STATE WalkingOneTest (UINT sbaSlot)
{
    unsigned short  data, readdata;
    unsigned int   longindex;
    BOOL passFlag = TRUE;
    char comment [128];

    const char * SbaRegA = "SBA REG A";
    tester->DLogTestTitle (SbaRegA);

    for (longindex = 1; longindex <= 0x8000; longindex = longindex << 1)
    {
        data = (unsigned short)longindex;
        sba->WriteRegister(sbaSlot, SSBA_SYS_SYN_CTRL,  data);  //write pattern
        sba->WriteRegister(sbaSlot, SSBA_BP_SYN_CTRL,  ~data);  //write complement pattern
        readdata = 0;
        sba->ReadRegister (sbaSlot, SSBA_SYS_SYN_CTRL, &readdata);//read back pattern

        passFlag &= tester->DLog(SSBA_AUTONUM, "SBA REG A", readdata, data,data, U_HEX16, "Walking one test", sbaSlot, 0);
    }

    sprintf(comment,"SBA REG A Test %s", (passFlag) ? "PASSED" : "FAILED");
    tester->DLog(SSBA_AUTONUM, comment, passFlag, TRUE, TRUE, U_BOOL,"Walking one Test", sbaSlot, 0);
    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE WalkingOne() 
{ 
	UINT slot = GetSlotNumber();
	if (slot) {
		return WalkingOneTest(slot);
	}
	return CCV_NOT_RUN;
}

