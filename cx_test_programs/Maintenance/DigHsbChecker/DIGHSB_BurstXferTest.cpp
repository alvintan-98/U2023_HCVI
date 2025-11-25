// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
// --------------------------------------------------------------------------------------------------------------------
// The HSB board offers two methods of accessing acquisition data within memory.  The first is to issue random-access reads 
// through the step bus.  The second method is to use a Burst Transfer, similar to a DMA transfer.  Ensure that this Burst 
// Transfer method is functional.
// --------------------------------------------------------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define DIGHSB_MEMSIZE (1024 * 1024 * 8)
#define DIGHSB_MEMSTART (0x8000)
#define RAMP_SIZE 1024 * 64
static STEPREG blockData[DIGHSB_MEMSIZE + 2];
static const char* waveformName = "TestPattern";
static BOOL burstPassed;

#if 0
  functions are not used - commented out to fix compiler warning
static void testPatternNewFirm(unsigned int numPoint, unsigned short *patternArray);
static BOOL ValidateDataHeadNewFirm (STEPREG* blockData, STEPREG* startValue, int length);
static void ReadDigPatternSizeNewFirm (UINT slot, UINT channel, STEPREG* blockData, int length);
#endif /* 0 */
static void LoadLowMemoryNewFirm (UINT slot, UINT channel);
static int BurstReadNewFirm (UINT slot, int maxBurstSize) ;
static void ReadDigHsbSizeNewFirm (UINT slot, UINT channel, STEPREG* blockData, int length);
// --------------------------------------------------------------------------------------------------------------------
//
//  ValidateDataHead
//
// --------------------------------------------------------------------------------------------------------------------

static BOOL ValidateDataHead (STEPREG* blockData, STEPREG startValue, int length)
{
    BOOL pass = TRUE;
	
    for (int i = 0 ; i < length ; i++)
        pass &= (blockData[i] == (STEPREG) ((startValue- i) & 0xFFFF));

    return pass;
}

// --------------------------------------------------------------------------------------------------------------------
//
//  ValidateDataTail
//
// --------------------------------------------------------------------------------------------------------------------

static BOOL ValidateDataTail (STEPREG* blockData, STEPREG startValue, int start)
{
    BOOL    pass = TRUE;
    int     length = MAX_BURST_SAMPLES*2 - start;

    for (int i = 0 ; i < length ; i++)
        pass &= (blockData[i] == (STEPREG) ((startValue-i-start) & 0xFFFF));

    return pass;
}

// --------------------------------------------------------------------------------------------------------------------
//
//  LoadLowMemory 
//
// --------------------------------------------------------------------------------------------------------------------

static void LoadLowMemory (UINT slot, UINT channel)
{
    int i;
    STEPREG data;
    char comment[128];
    STEPREG* waveData = new STEPREG[RAMP_SIZE];
    for (i = 0 ; i < RAMP_SIZE ; i++)
        waveData[i] = (DIGHSB_MEMSTART - i) & 0xFFFF;

    for (i = 0 ; i < DIGHSB_MEMSIZE ; i += RAMP_SIZE)
    {
        data = (DIGHSB_MEMSTART - i) & 0xFFFF;
        dighsb->Load16BitData(slot, channel, i, RAMP_SIZE, FALSE, waveData, TRUE);
    }
    delete [] waveData;

    dighsb->DefineWaveform(slot, channel, waveformName, 0, DIGHSB_MEMSIZE);

    WaitWithSlotWrite(1000, slot); // Bus turnaround.
    sprintf (comment, "Address 0");
    dighsb->ReadBinary16BitData(slot, channel, waveformName, &data, NULL, 1, 0);
    burstPassed &= tester->DLog (abs(DIGHSBCK_AUTONUM), "Memory Load", data, DIGHSB_MEMSTART, DIGHSB_MEMSTART, U_HEX16, comment, slot, channel);

    sprintf (comment, "Address %d", (DIGHSB_MEMSIZE / 2));
    dighsb->ReadBinary16BitData(slot, channel, waveformName, &data, NULL, 1, (DIGHSB_MEMSIZE / 2));
    burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "Memory Load", data, DIGHSB_MEMSTART, DIGHSB_MEMSTART, U_HEX16, comment, slot, channel);

    sprintf (comment, "Address %d", (DIGHSB_MEMSIZE -1));
    dighsb->ReadBinary16BitData(slot, channel, waveformName, &data, NULL, 1, (DIGHSB_MEMSIZE -1)); 
    burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "Memory Load", data, DIGHSB_MEMSTART - (-1), DIGHSB_MEMSTART - (-1), U_HEX16, comment, slot, channel);
 
}

// --------------------------------------------------------------------------------------------------------------------
//
//  ReadDigHsSize 
//
// --------------------------------------------------------------------------------------------------------------------

static void ReadDigHsbSize (UINT slot, UINT channel, STEPREG* blockData, int length)
{
    char comment[64];
    sprintf(comment, "%d samples", length);
    BOOL success = FALSE;
    STEPREG* channel1Data = NULL;
    STEPREG* channel2Data = NULL;
  
    if (channel == DIGHSB_CHAN_1)
        channel1Data = blockData;
    else
        channel2Data = blockData;
  
    GetXTime();
    dighsb->DefineWaveform(slot, channel, waveformName, 0, length);
    dighsb->ReadBinary16BitData (slot, channel, waveformName, channel1Data, channel2Data);
    double x = GetXTime();
    success = ValidateDataHead (blockData, DIGHSB_MEMSTART, length);

	burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "DigHsb lowRead",  success,    TRUE,  TRUE,          U_INT, comment, slot, channel);
    burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "XTime total",     x,          20e-9, INVALID_FLOAT, U_ms,   comment, slot, channel);
}

// --------------------------------------------------------------------------------------------------------------------
//
//  BurstCapable
//
// --------------------------------------------------------------------------------------------------------------------

static BOOL BurstCapable (UINT slot)
{
    if (sba->IsNotSsba(SbaSlotForCageSlot(slot)))
    {
        tester->DLogTestMessage(1,"  Skipped Burst Read Test - StepBus 1");
        return FALSE;
    }
    if (dighsb->ReadInterfaceFpgaRev(slot) < 24)
    {
        tester->DLogTestMessage(1,"  Skipped Burst Read Test - DigHsb not burst ready");
        return FALSE;
    }
    return TRUE;
}


// --------------------------------------------------------------------------------------------------------------------
//
//  BurstRead 
//
// --------------------------------------------------------------------------------------------------------------------

static int BurstRead (UINT slot, int maxBurstSize) 
{   // Hss Burst Transfer
    int i, j;

    if (maxBurstSize < 1 || maxBurstSize > DIGHSB_MEMSIZE)
        maxBurstSize = DIGHSB_MEMSIZE;
  
    int burstStep = maxBurstSize / 8;
  
    if (BurstCapable(slot))
        for (j = 1 ; j <= 2 ; j++)
        {
            LoadLowMemory  (slot, j);
            for (i = burstStep / 8 ; i <= burstStep / 2 ; i += burstStep / 8)
            {   // smaller blocks.
                memset (blockData, 0, DIGHSB_MEMSIZE * sizeof (STEPREG));
                if (i <= DIGHSB_MEMSIZE)
                    ReadDigHsbSize(slot, j, blockData, i);
            }
            for (i = burstStep ; i <= maxBurstSize ; i += burstStep)
            {
                memset (blockData, 0, DIGHSB_MEMSIZE * sizeof (STEPREG));
                if (i <= DIGHSB_MEMSIZE)
                    ReadDigHsbSize(slot, j, blockData, i);
            }
        }
    return 0;
}

// --------------------------------------------------------------------------------------------------------------------
//
//  ReadDigHsSize 
//
// --------------------------------------------------------------------------------------------------------------------

static void ReadDigRampSize (UINT slot, UINT channel, STEPREG* blockData, int length)
{
    BOOL success = FALSE;
    STEPREG* channel1Data = NULL;
    STEPREG* channel2Data = NULL;
  
    if (channel == DIGHSB_CHAN_1)
        channel1Data = blockData;
    else
        channel2Data = blockData;
	
    dighsb->WriteRegister (slot, 0x007C, 0x0001);
    GetXTime();
    dighsb->DefineWaveform         (slot, channel, waveformName, 0, length);
    dighsb->ReadBinary16BitData (slot, channel, waveformName, channel1Data, channel2Data);
    double x = GetXTime();
    dighsb->WriteRegister (slot, 0x007C, 0x0000);
    STEPREG startValue = length & 0x0000FFFF;
    success = ValidateDataHead (blockData, startValue, length);
    if(success == FALSE)
      burstPassed = FALSE;
    tester->DLogTestMessage(0, "  DigHsb Ramp Register, %d samples", length);
    tester->DLogTestMessage(0, "  XTime total, %d samples: %f ms", length, (x * 1000));
    tester->DLogTestMessage(0, "  XTime per point, %d samples: %f ns", length, ((x * 1000000000) / length));
}


// --------------------------------------------------------------------------------------------------------------------
//
//  BurstRamp
//
// --------------------------------------------------------------------------------------------------------------------

static int BurstRamp (UINT slot, int maxBurstSize) 
{   // Hss Burst Transfer
    int i;

    if (maxBurstSize < 1 || maxBurstSize > DIGHSB_MEMSIZE)
        maxBurstSize = DIGHSB_MEMSIZE;
  
    int burstStep = maxBurstSize / 2;
  
    if (BurstCapable(slot))
        for (i = burstStep ; i <= maxBurstSize ; i += burstStep)
        {
            memset (blockData, 0, DIGHSB_MEMSIZE * sizeof (STEPREG));
            if (i <= DIGHSB_MEMSIZE)
                ReadDigRampSize(slot, 1, blockData, i);
        }
    return 0;
}

// --------------------------------------------------------------------------------------------------------------------
//
//  ExhaustiveBurstRead 
//
// --------------------------------------------------------------------------------------------------------------------

static int ExhaustiveBurstRead(UINT slot)
{   // 
    UINT    i;
    BOOL    success;
    char    comment[128];

    if (! BurstCapable(slot))
        return 0;

    LoadLowMemory (slot, 1);
    tester->DLogTestMessage(0,"Growing");
    memset (blockData, 0, DIGHSB_MEMSIZE * sizeof (STEPREG));

    for (i = 1 ; i <= MAX_BURST_SAMPLES*2 ; i++)
    {
        sprintf (comment, "%d samples", i);
        memset (blockData, 0, (i + 1) * sizeof (STEPREG));
        dighsb->DefineWaveform(slot, 1, waveformName, 0, i);
        dighsb->ReadBinary16BitData (slot, 1, waveformName, blockData);
        success = ValidateDataHead (blockData, DIGHSB_MEMSTART, i);
    
        if (! success)
            burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "DigHsb low Read", success, TRUE, TRUE, U_INT, comment, slot, 0);
    
        if (i % 1024 == 0)
        {
            tester->DLogTestMessage(0,"Still Going ");
        }
    }

    tester->DLogTestMessage(0,"Shrinking");
    memset (blockData, 0, DIGHSB_MEMSIZE * sizeof (STEPREG));
    for (i = 0 ; i < MAX_BURST_SAMPLES*2 ; i++)
    {
        sprintf (comment, "%d samples", MAX_BURST_SAMPLES*2 - i);
        memset (blockData, 0, (i + 1) * sizeof (STEPREG));
        dighsb->DefineWaveform(slot, 1, waveformName, i, MAX_BURST_SAMPLES*2 - i);
        dighsb->ReadBinary16BitData (slot, 1, waveformName, blockData);
        success = ValidateDataTail (blockData, DIGHSB_MEMSTART, i);

        if (! success)
            burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "DigHsb low Read", success, TRUE, TRUE, U_INT, comment, slot, 0);

        if (i % 1024 == 0)
        {
	    sprintf(comment,"Still Going: %d samples", MAX_BURST_SAMPLES*2 - i);
            tester->DLogTestMessage(0,comment);
        }
    }
    return 0;
}
//==========================================================================================
//NEW FIRMWARE FUNCTION
// --------------------------------------------------------------------------------------------------------------------
//
//  Count pattern for new version firmware 40 or above
//
// --------------------------------------------------------------------------------------------------------------------

#if 0
  function is not used - commented out to fix compiler warning
static void testPatternNewFirm(unsigned int numPoint, unsigned short *patternArray)
{
	unsigned int numQuadWords = numPoint/4; //pattern counter 
	unsigned int j;
	for(j = 0; j <numQuadWords; j++)
	{
		patternArray[j*4]   = 0xFFFF;						
		patternArray[j*4+1] = 0xFFFF - (numQuadWords - 1 - j);  //num quad -1
		patternArray[j*4+2] = 0x0000; 
		patternArray[j*4+3] = ~patternArray[j*4+1];
	}

}
#endif /* 0 */

// --------------------------------------------------------------------------------------------------------------------
//
//  ValidateDataHead for new version firmware 40 or above
//
// ------------------------------------------------------------------------------------------

static BOOL ValidateDataHeadNewFirm (STEPREG* blockData, STEPREG* startValue, int length)
{
    BOOL pass = TRUE;
	
    for (int i = 0 ; i < length ; i++)
        pass &= (blockData[i] == startValue[i]);

    return pass;
}
//-------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------
//
//  BurstPattern
//
// --------------------------------------------------------------------------------------------------------------------

#if 0
  function is not used - commented out to fix compiler warning
static int BurstPatternNewFirm (UINT slot, int maxBurstSize) 
{   // Hss Burst Transfer
    int i;

    if (maxBurstSize < 1 || maxBurstSize > DIGHSB_MEMSIZE)
        maxBurstSize = DIGHSB_MEMSIZE;
  
    int burstStep = maxBurstSize / 2;
  
    if (BurstCapable(slot))
        for (i = burstStep ; i <= maxBurstSize ; i += burstStep)
        {
			testPatternNewFirm(i, blockData)  ;         
            if (i <= DIGHSB_MEMSIZE)
                ReadDigPatternSizeNewFirm(slot, 1, blockData, i);
        }
    return 0;
}
#endif /* 0 */

// --------------------------------------------------------------------------------------------------------------------
//
//  ReadDigHsSize 
//
// --------------------------------------------------------------------------------------------------------------------

#if 0
  function is not used - commented out to fix compiler warning
static void ReadDigPatternSizeNewFirm (UINT slot, UINT channel, STEPREG* blockData, int length)
{
    char comment[64];
    sprintf(comment, "%d samples", length);
    BOOL success = FALSE;
    unsigned short *channel1Data = new unsigned short[length];
    unsigned short *channel2Data = new unsigned short[length];
  
	dighsb->Load16BitData(slot, channel, 0, length, FALSE, channel1Data, 0);
	dighsb->DefineWaveform(slot, channel, waveformName, 0, length);
	dighsb->EnableTestMode(slot,channel);
	GetXTime();
	dighsb->ReadBinary16BitData (slot, channel, waveformName, channel1Data, channel2Data);
    dighsb->DisableTestMode(slot,channel);
	double x = GetXTime();
	if (channel == DIGHSB_CHAN_1)
	{
		success = ValidateDataHeadNewFirm (blockData, channel1Data, length); //compare blockData to readback pattern
	}
	else
	{
		success = ValidateDataHeadNewFirm (blockData, channel2Data, length);
	}
	burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "DigHsb Ramp Register", success, TRUE, TRUE, U_INT, comment, slot, channel);
    burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "XTime total",          x,          20e-9, INVALID_FLOAT, U_ms,   comment, slot, channel);

   delete[] channel1Data;
   delete[] channel2Data;

}
#endif /* 0 */
// --------------------------------------------------------------------------------------------------------------------
//
//  LoadLowMemory New firmware
//
// --------------------------------------------------------------------------------------------------------------------

static void LoadLowMemoryNewFirm (UINT slot, UINT channel)
{
    int i;
    char comment[128];
    STEPREG* waveData = new STEPREG[RAMP_SIZE];
    for (i = 0 ; i < RAMP_SIZE ; i++)
        waveData[i] = (DIGHSB_MEMSTART - i) & 0xFFFF;

    for (i = 0 ; i < DIGHSB_MEMSIZE ; i += RAMP_SIZE)
    {
        dighsb->Load16BitData(slot, channel, i, RAMP_SIZE, FALSE, waveData, TRUE);
    }
    delete [] waveData;

    dighsb->DefineWaveform(slot, channel, waveformName, 0, 4);

    WaitWithSlotWrite(1000, slot); // Bus turnaround.
    sprintf (comment, "Address %d", 0);
    sprintf (comment, "Address %d", (DIGHSB_MEMSIZE / 2));
    sprintf (comment, "Address %d", (DIGHSB_MEMSIZE));
}

// --------------------------------------------------------------------------------------------------------------------
//
//  BurstRead New Firmware
//
// --------------------------------------------------------------------------------------------------------------------

static int BurstReadNewFirm (UINT slot, int maxBurstSize) 
{   // Hss Burst Transfer
    int i, channel;

    if (maxBurstSize < 1 || maxBurstSize > DIGHSB_MEMSIZE)
        maxBurstSize = DIGHSB_MEMSIZE;
  
    int burstStep = maxBurstSize / 8;
  
    if (BurstCapable(slot))
        for (channel = 1 ; channel <= 2 ; channel++)
        {
            LoadLowMemoryNewFirm(slot, channel);
            for (i = burstStep / 8 ; i <= burstStep / 2 ; i += burstStep / 8)
            {   // smaller blocks.
                memset (blockData, 0, DIGHSB_MEMSIZE * sizeof (STEPREG));
                if (i <= DIGHSB_MEMSIZE)
                    ReadDigHsbSizeNewFirm(slot, channel, blockData, i);
            }
            for (i = burstStep ; i <= maxBurstSize ; i += burstStep)
            {
                memset (blockData, 0, DIGHSB_MEMSIZE * sizeof (STEPREG));
                if (i <= DIGHSB_MEMSIZE)
                    ReadDigHsbSizeNewFirm(slot, channel, blockData, i);
            }
        }
    return 0;
}

// --------------------------------------------------------------------------------------------------------------------
//
//  ReadDigHsSize new firmware
//
// --------------------------------------------------------------------------------------------------------------------

static void ReadDigHsbSizeNewFirm (UINT slot, UINT channel, STEPREG* blockData, int length)
{
    char comment[64];
    sprintf(comment, "%d samples", length);
    BOOL testPassed = FALSE;
    STEPREG* channel1Data = NULL;
    STEPREG* channel2Data = NULL;
  
    if (channel == DIGHSB_CHAN_1)
        channel1Data = blockData;
    else
        channel2Data = blockData;

    GetXTime();
    dighsb->DefineWaveform(slot, channel, waveformName, 0, length);
    dighsb->ReadBinary16BitData (slot, channel, waveformName, channel1Data, channel2Data);
    double x = GetXTime();
    if(channel == DIGHSB_CHAN_1)
    {
	testPassed = ValidateDataHeadNewFirm (blockData, channel1Data, length);
    }
    else
    {
	testPassed = ValidateDataHeadNewFirm (blockData, channel2Data, length);
    }
    burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "DigHsb low Read", testPassed, TRUE,  TRUE,          U_INT, comment, slot, channel);
    burstPassed &= tester->DLog (DIGHSBCK_AUTONUM, "XTime total",     x,          20e-9, INVALID_FLOAT, U_ms,   comment, slot, channel);
}

//========END NEW FIRMWARE FUNCTION======================================


extern "C" TESTAPP_API CCV_STATE DIGHSB_BurstXferTest() 
{
	UINT        slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;

    const char*       BurstTestName = "DIGHSB Burst Transfer Test";

    tester->DLogTestTitle(BurstTestName);

    burstPassed = TRUE;
    if(dighsb->ReadInterfaceFpgaRev(slot)<40) //old firmware V30 and before
    {
	BurstRamp (slot, MAX_BURST_SAMPLES);
	BurstRead (slot, DIGHSB_MEMSIZE);
    }
    else //new firmware 40 and higher
    {
	//BurstPatternNewFirm(slot, MAX_BURST_SAMPLES);
	BurstReadNewFirm(slot, DIGHSB_MEMSIZE);
    }
    g_testPassed &= burstPassed;
	return burstPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DIGHSB_ExhaustiveBurstXferTest() 
{
	UINT        slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;

    const char*       ExhaustiveBurstName = "DIGHSB Exhaustive Burst Transfer Test";

    tester->DLogTestTitle(ExhaustiveBurstName);

    burstPassed = TRUE;
    if(dighsb->ReadInterfaceFpgaRev(slot)<40) //old firmware V30 and before
    {
	ExhaustiveBurstRead (slot);
    }
    g_testPassed &= burstPassed;
	return burstPassed ? CCV_PASSED : CCV_FAILED;
}
