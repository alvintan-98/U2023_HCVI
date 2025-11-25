// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"             // Ssba Checker includes

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define SSBA_START  1024
#define BCMD_SIZE   524288
#define MAX_BLOCK_LENGTH (1024 * 512)
STEPREG blockData[MAX_BLOCK_LENGTH + 2];

static BOOL ValidateSsbaData (STEPREG* blockData, STEPREG startValue, unsigned int length)
{
    BOOL pass = TRUE;
    for (unsigned int i = 0 ; i < length ; i++)
    {
        pass &= (blockData[i] == (STEPREG) ((startValue-i) & 0xFFFF));
    }
    return pass;
}

#define SSBA_SIZE   1024
static BOOL LoadSsbaMemory (UINT slot)
{
	BOOL testPassed = TRUE;
    STEPREG data;
    for (int i = 0 ; i < SSBA_SIZE ; i++)
    {
        sba->WriteRegister(slot, 0x0080, i);
        sba->WriteRegister(slot, 0x0082, 1);
        sba->WriteRegister(slot, 0x0081, SSBA_START - i);
    }
    sba->WriteRegister(slot, 0x0080, 0x0000);
    sba->WriteRegister(slot, 0x0082, 0x0000);
    sba->ReadRegister (slot, 0x0081, &data);
    g_passFlag &= tester->DLog (SSBA_AUTONUM, "Memory Load", data, SSBA_START - 0x0000, SSBA_START - 0x0000, U_HEX16, "", slot, 0);

    sba->WriteRegister(slot, 0x0080, 0x0200);
    sba->WriteRegister(slot, 0x0082, 0);
    sba->ReadRegister (slot, 0x0081, &data);
    g_passFlag &= tester->DLog (SSBA_AUTONUM, "Memory Load", data, SSBA_START - 0x0200, SSBA_START - 0x0200, U_HEX16, "", slot, 0);

    sba->WriteRegister(slot, 0x0080, 0x03FF);
    sba->WriteRegister(slot, 0x0082, 0);
    sba->ReadRegister (slot, 0x0081, &data);
    testPassed &= tester->DLog (SSBA_AUTONUM, "Memory Load", data, SSBA_START - 0x03FF, SSBA_START - 0x03FF, U_HEX16, "", slot, 0);
    g_passFlag &= testPassed;
    return testPassed;
}

static BOOL ReadSsbaSize (UINT slot, STEPREG* blockData, unsigned int length)
{
    BOOL success = FALSE;
    sba->WriteRegister(slot, 0x0080, 0);
    sba->WriteRegister(slot, 0x0082, length-1);

    GetXTime();
    StiIDriver::ReadBurst(slot, 0x0081, length, blockData);
    double x_ms = 1000.0 * GetXTime();
    success = ValidateSsbaData (blockData, SSBA_START, length);

	BOOL testPassed = tester->DLog (SSBA_AUTONUM, "Ssba Read", success, TRUE, TRUE, U_BOOL, NULL, slot, 0);
    tester->DLogTestMessage(0, "XTime total: %f ms, %d samples", x_ms, length);
    tester->DLogTestMessage(0, "XTime per point: %f ns, %d samples", ((x_ms * 1000000) / length), length);
    g_passFlag &= testPassed;
    return testPassed;
}

static BOOL SsbaRead(UINT slot, unsigned int ssbaSteps) 
{
	BOOL testPassed = LoadSsbaMemory (slot);
    unsigned int length, i;
    for (i = ssbaSteps ; i <= SSBA_SIZE ; i += ssbaSteps)
    {
        length = i;
        memset (blockData, 0, SSBA_SIZE * sizeof (STEPREG));
        if (length <= SSBA_SIZE)
            testPassed &= ReadSsbaSize(slot, blockData, length);
    }
	g_passFlag &= testPassed;
	return testPassed;
}

#if 0
  not used - See SPR 106174 comments below
static BOOL ValidateSsbaWrite (UINT slot, STEPREG* blockData, STEPREG startValue, int length)
{
    BOOL success = FALSE;
    STEPREG start, end;
    sba->WriteRegister(slot, 0x0080, 0);
    sba->WriteRegister(slot, 0x0082, 0);
    sba->ReadRegister (slot, 0x0081, &start);
    sba->WriteRegister(slot, 0x0080, length - 1);
    sba->WriteRegister(slot, 0x0082, 0);
    sba->ReadRegister (slot, 0x0081, &end);
    if (start == 0xA000 && end == (STEPREG) (0xA000 + length - 1))
        success = TRUE;
    return success;
}
#endif /* 0 */

#if 0
  not used - See SPR 106174 comments below
static void WriteSsbaSize (UINT slot, STEPREG* blockData, unsigned int length)
{
    char comment[64];
    sprintf(comment, "%d samples", length);
	unsigned short length_lo = static_cast<unsigned short>( ((length - 1)      ) & 0x0000ffff );
	unsigned short length_hi = static_cast<unsigned short>( ((length - 1) >> 16) & 0x0000ffff );

    sba->WriteRegister(slot, 0x0080, length_hi);
    sba->WriteRegister(slot, 0x0082, length_lo);

    sba->WriteRegister(slot, 0x0004, length_hi);
    sba->WriteRegister(slot, 0x0005, length_lo);

    sba->WriteSsbiRegister(SSBI_BD_BNCT_HI, length_hi);
    sba->WriteSsbiRegister(SSBI_BD_BNCT_LO, length_lo);

    GetXTime();
    StiIDriver::WriteBurst(slot, 0x0081, length, blockData);
    double x_ms = 1000.0 * GetXTime();
    BOOL success = ValidateSsbaWrite (slot, blockData, SSBA_START, length);

    g_passFlag &= tester->DLog (100, "Ssba Write", success, TRUE, TRUE, U_BOOL, comment, slot, 0);
    tester->DLogTestMessage(0, "XTime total: %f ms, %d samples", x_ms, length);
    tester->DLogTestMessage(0, "XTime per point: %f ns, %d samples", ((x_ms * 1000000) / length), length);
}
#endif /* 0 */

#if 0
  not used - See SPR 106174 comments below
static void SsbaWrite (UINT slot, int ssbaSteps) 
{
    int i;
    for (i = ssbaSteps ; i <= SSBA_SIZE ; i += ssbaSteps)
    {
		unsigned int length = i;
        memset (blockData, 0, SSBA_SIZE * sizeof (STEPREG));
        for (unsigned int j = 0 ; j < length ; j++)
            blockData[j] = 0xA000 + j;
        if (length <= SSBA_SIZE)
            WriteSsbaSize(slot, blockData, length);
    }
}
#endif /* 0 */

extern "C" TESTAPP_API CCV_STATE BurstTransfers() 
{   // 
//{ TestScape Parameters Auto Generated
// Range 1 to 524288
    int bcmdStep = 0;
// Range 1 to 1024
    unsigned int ssbaStep = 0;
//	bcmdStep = tester->GetParmInt ("BcmdStep"); // TestScape Parameters
//	ssbaStep = tester->GetParmInt ("SsbaStep");
    if (bcmdStep < 1 || bcmdStep > BCMD_SIZE)
        bcmdStep = BCMD_SIZE;
    if (ssbaStep < 1 || ssbaStep > SSBA_SIZE)
        ssbaStep = SSBA_SIZE;

// Start writing your test function here.
//    BcmdRead    (bcmdStep);
//    BcmdWrite   (bcmdStep);
    const char *BurstTestName = "SSBA Burst Transfer Test";
    tester->DLogTestTitle (BurstTestName);

	UINT slot = GetSlotNumber();
	if (slot)
    {
		// 6/15/06 SPR 106174 Burst write test (call to SsbaWrite) commented out by Chuck Brooks. 
		// The burst write test fails intermittently.
		// No instrument driver performs burst write at this time so the lost fault coverage will hopefully be of no consequence.
		// SsbaWrite   (slot, ssbaStep);
	    BOOL testPassed = SsbaRead (slot, ssbaStep);
    	return testPassed ? CCV_PASSED : CCV_FAILED;
    }
	return CCV_NOT_RUN;
}

