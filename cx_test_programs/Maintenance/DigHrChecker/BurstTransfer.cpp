// -------------------------------------------------------------------------
// BurstTransfer.cpp - TestScape test function file.
// ------------------------------------------------------------------------- 
// 19 Nov 07  wabbott  Final tidy-up
//  7 Nov 07  wabbott  Down-rev shouldn't be a fail. Other clean-up.
// 25 Oct 07  wabbott  Define connected to tester true, for check-in. wabbott
// 17 Sept 07 wabbott  OSI mods, make datalog unconditional, use DCV style datalog.
  

#include "StdAfx.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define DIGHR_MEMSIZE (1024 * 512)
#define DIGHR_MEMSTART (0x8000)
#define MAX_MEM_FAILS_TO_DISPLAY 10

#ifndef   EVt_CONNECTED_TO_TESTER
// #define   EVt_CONNECTED_TO_TESTER (tr_sp->hwp_to_hw)
#define   EVt_CONNECTED_TO_TESTER 1
#endif /* EVt_CONNECTED_TO_TESTER */


#define DEFAULT_STRING_SIZE 128

STEPREG blockData[DIGHR_MEMSIZE + 2];

// These are the subtest divisions in this test block. Each has its own starting point.
// The block starts at 1200000000, 1,200,000,000, with the low 4 digits reserved for slot and
// pin unique ids. BurstRead gets called for 32K, 64K, 96K, 128K, 256K and 512K, 6 times, The capability
// check (hardware rev), and the check after Memory Load each need about 3 points to log.
// The purpose of this enum/set of constants is so that any given function can start logging at a FIXED
// location with a noun name. -10000 or -20000 can be using inside the test, but we start with these 
// positive offsets which are added to the overall base set by title.

enum {	CapableOffset = 0, 
	MemLoadOffset = 100000, 
	BurstReadOffset = 200000, 
	TotalFailsAutoInc = -20000, 
	TimePerPtAutoInc = -20000 };


// local function logOffset( int )
// Return the DLog offset (to add to the title's base set from the Diag Registry) for a given length of test.
// Return 0 if the output value would be 2G or bigger- that's TOO big, therefore doesn't matter.

static UINT logOffset( int length )
{
	// the index of lengths * 10, 
	// to leave a gap between test testIDs,
	// smallest test is 32K, 1/16 of DIGHR_MEMSIZE... 
	// we'll use this same number for all memory read tests- 
	// test numbers are different by burst length but not by address.
	UINT thisOffset = BurstReadOffset + ( 10000 * (UINT)((length/(DIGHR_MEMSIZE/16))) * 10);

	if ( thisOffset > 0x7fffffff ) // > 2G -1 .. = 2 big!
    {
      thisOffset = 0; // any number will do, so 0 is an easy one, requiring the least explanation.
    }
	return thisOffset;
}




// Returns true = pass, false = fail.
static bool ValidateDataHead (STEPREG* blockData, STEPREG startValue, int length, UINT slot, UINT channel )
{
	bool testPassed = true;
    STEPREG expect;
    STEPREG actual;
    char logString[DEFAULT_STRING_SIZE];
    char comment[DEFAULT_STRING_SIZE];
    signed int errors = 0;
	int start = 0;

    sprintf(logString, "DigHr BurstRead, 0x%x-0x%x, location: 0x", start, length );

	for (int i = 0 ; i < length ; i++)
	{
		expect = (STEPREG) ( (startValue-i) & 0xFFFF );
		actual = blockData[ i ]; // Only look this up once... probably the compiler does this anyway...
		if (actual != expect)
		{
			errors++;  // we count and log the total number
			if (errors <= MAX_MEM_FAILS_TO_DISPLAY)
			{
				sprintf( comment, "0x%x", i );
				testPassed &= tester->DLog( logOffset( length ),
					logString, actual, expect, expect, U_HEX16, comment, slot, channel );
			}
		} // if  actual !=
	} // for int i ...

    sprintf( logString, "read-back failures" );
    testPassed &= tester->DLog(  TotalFailsAutoInc, logString, errors, 0, 0, U_INT, "", slot, channel );

    return testPassed;
}


// This routine is being maintained in parallel with ValidateDataHead but it isn't used in any product code today. wabbott 10-24-07
// Returns true = pass, false = fail.
static bool ValidateDataTail (STEPREG* blockData, STEPREG startValue, int start, UINT slot, UINT channel )
{
	bool testPassed = true;
    STEPREG expect;
    STEPREG actual;
    char logString[DEFAULT_STRING_SIZE];
    char comment[DEFAULT_STRING_SIZE];
    int length = DIGHR_MEMSIZE - start;
    signed int errors = 0;

    sprintf(logString, "DigHr BurstRead, 0x%x-0x%x, location: 0x", start, DIGHR_MEMSIZE );

	for (int i = 0 ; i < length ; i++)
	{
        expect = (STEPREG) ((startValue-i-start) & 0xFFFF);
        actual = blockData[ i ]; // Only look this up once... probably the compiler does this anyway...
        if (actual != expect)
        {
          errors++;  // we count and log the total number
          if (errors <= MAX_MEM_FAILS_TO_DISPLAY)
          {
          sprintf( comment,  "%x  expect: 0x%x  act: 0x%x", i, expect, actual );
          testPassed &= tester->DLog( ((200 * 10000) + logOffset( length )), logString, actual, expect, expect, U_HEX16, comment, slot, channel );
          }
        } // if  actual !=
    } // for int i ...

    sprintf( logString, "read-back failures" );
    testPassed &= tester->DLog(  TotalFailsAutoInc, logString, errors, 0, 0, U_INT, "", slot, channel );

    return testPassed;
}



// Returns true = pass, false = fail.
static bool LoadLowMemory (UINT slot, UINT channel)
{
	bool testPassed = true;
    STEPREG data;
    char logString[DEFAULT_STRING_SIZE];
    char comment[DEFAULT_STRING_SIZE];
    int loc;
    STEPREG expect;

    // we don't log slot in here, just channel. Slot is already being displayed.

    sprintf (logString, "Ch %d  Memory Load, loc: 0x", channel );

    dighr->WriteRegister(slot, DSPHR_CLK_SEL(channel), 0x0000);

    dighr->WriteRegister(slot, DSPHR_DMA_CTRL(channel), 0x0003);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(channel), 0);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(channel), 0);
    for (int i = 0 ; i < DIGHR_MEMSIZE ; i++)
        dighr->WriteRegister(slot, DSPHR_DMA_DATA_L(channel), (DIGHR_MEMSTART - i) & 0xFFFF);
    WaitmSec (1); // Bus turnaround.



    dighr->WriteRegister(slot, DSPHR_DMA_CTRL(channel), 0x0003);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(channel), 0);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(channel), 0);
    dighr->ReadRegister (slot, DSPHR_DMA_DATA_L(channel), &data);
    loc = 0; // see above
    expect = DIGHR_MEMSTART;
    sprintf (comment, "%x, expect: 0x%x, act: 0x%d", loc, expect, data );

    testPassed &= tester->DLog ( MemLoadOffset, logString, data, expect, expect, U_HEX16, comment, slot, channel);



    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(channel), (DIGHR_MEMSIZE / 2) >> 16);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(channel), (DIGHR_MEMSIZE / 2) & 0xFFFF);
    dighr->ReadRegister (slot, DSPHR_DMA_DATA_L(channel), &data);
    loc = DIGHR_MEMSIZE/2;
    // expect is same as above. Real tige is do you need another test?
    sprintf (comment, "%x, expect: 0x%x, act: 0x%d", loc, expect, data );

    testPassed &= tester->DLog (-10000, logString, data, expect, expect, U_HEX16, comment, slot, channel);



    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(channel), (DIGHR_MEMSIZE - 1) >> 16);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(channel), (DIGHR_MEMSIZE - 1) & 0xFFFF);
    dighr->ReadRegister (slot, DSPHR_DMA_DATA_L(channel), &data);
    loc = DIGHR_MEMSIZE - 1;
    expect = (DIGHR_MEMSTART - (-1));
    sprintf (comment, "%x, expect: 0x%x, act: 0x%d", loc, expect, data );

    testPassed &= tester->DLog (-10000, logString, data, expect, expect, U_HEX16, comment,  slot, channel);



    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(channel), (DIGHR_MEMSIZE & 0xAAAAAAAA) >> 16);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(channel), (DIGHR_MEMSIZE & 0xAAAAAAAA) & 0xFFFF);
    dighr->ReadRegister (slot, DSPHR_DMA_DATA_L(channel), &data);
    loc = DIGHR_MEMSIZE & 0xAAAAAAAA;
    expect = ((DIGHR_MEMSTART - loc) & 0xFFFF);
    sprintf (comment, "%x, expect: 0x%x, act: 0x%d", loc, expect, data );

    testPassed &= tester->DLog (-10000, logString, data, expect, expect, U_HEX16, comment,  slot, channel);


    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_H(channel), (DIGHR_MEMSIZE & 0x5555555) >> 16);
    dighr->WriteRegister(slot, DSPHR_DMA_ADDR_L(channel), (DIGHR_MEMSIZE & 0x5555555) & 0xFFFF);
    dighr->ReadRegister (slot, DSPHR_DMA_DATA_L(channel), &data);
    loc = DIGHR_MEMSIZE & 0x55555555;
    expect = ((DIGHR_MEMSTART - loc) & 0xFFFF);
    sprintf (comment, "%x, expect: 0x%x, act: 0x%d", loc, expect, data );

    testPassed &= tester->DLog (-10000, logString, data, expect, expect, U_HEX16, comment,  slot, channel);

	return testPassed;
}



// Returns true = pass, false = fail.
static bool ReadDigHrSize (UINT slot, UINT channel, STEPREG* blockData, int length)
{
	bool testPassed = true;
    char comment[DEFAULT_STRING_SIZE];
    sprintf(comment, "%d samples on channel %d", length, channel);
    GetXTime();
    dighr->ReadData (slot, channel, length, (SHORT*) blockData);
    double x = GetXTime();
    ValidateDataHead (blockData, DIGHR_MEMSTART, length, slot, channel ); // This will set the logging base offset.

    testPassed &= tester->DLog ( TimePerPtAutoInc, "XTime per point", (x / length), 20e-9, 100e-9, U_ns, comment,  slot, channel);
// Use an autoinc to leave a clear step between the data logged in ValidateDataHead 
// and here. We use autoincrement here because the offset is different per length of 
// data; we don't have to calculate the offset twice, or return it, this way.
    return testPassed;
}



// Returns true = burst capable
// Datalogs a "pass" to avoid "u" in the summary.
static bool BurstCapable (UINT slot)
{
    UINT ssbaSlot = SbaSlotForCageSlot(slot);
    if (sba->IsNotSsba(ssbaSlot))
    {
        tester->DLog(0,"Burst Test not applicable", 0,0,0,U_INT, "StepBus 1", slot,0);
		tester->DLogTestMessage(0, "  Skipping Burst test");
        return false;
    }
    int fpgaRev = dighr->ReadInterfaceFpgaRev(slot);
    if (fpgaRev < 3)
    {
		char msg[100];
		snprintf(msg, sizeof(msg), "Fpga version (%d)", fpgaRev);
        tester->DLog(0,"Burst Test not applicable", 0,0,0,U_INT, msg, slot,0);
		tester->DLogTestMessage(0, "  Skipping Burst test");
        return false;
    }
    return true;
}


// Returns true=pass, false=fail
bool BurstRead (UINT slot, int maxBurstSize) 
{   // Hss Burst Transfer
    int i, channel;

    tester->DLogTestTitle("DigHr Burst Transfer");     
    bool testPassed = true;

    if (!BurstCapable(slot)) // this has its own logging, so ...
        return false;

    if (maxBurstSize < 1 || maxBurstSize > DIGHR_MEMSIZE)
        maxBurstSize = DIGHR_MEMSIZE;
    int burstStep = maxBurstSize / 2;

    for (channel = 1 ; channel <= 2 ; channel++)
    {
        testPassed &= LoadLowMemory  (slot, channel);
        for (i = burstStep / 8 ; i <= burstStep / 2 ; i += burstStep / 8)
        {   // smaller blocks.
            memset (blockData, 0, DIGHR_MEMSIZE * sizeof (STEPREG));
            if (i <= DIGHR_MEMSIZE)
                testPassed &= ReadDigHrSize(slot, channel, blockData, i);
        }
        for (i = burstStep ; i <= maxBurstSize ; i += burstStep)
        {
            memset (blockData, 0, DIGHR_MEMSIZE * sizeof (STEPREG));
            if (i <= DIGHR_MEMSIZE)
                testPassed &= ReadDigHrSize(slot, channel, blockData, i);
        }
    }
    return testPassed;
}



// Returns true=pass, false=fail
bool ExhaustiveBurstRead(UINT slot)
{   // 
    int i, length;
    BOOL success;
    char comment[128];

    tester->DLogTestTitle("DigHr Exhaustive Burst Transfer Test");     
    bool testPassed = true;

    if (!BurstCapable(slot))
        return false;

    testPassed &= LoadLowMemory (slot, 1);
    tester->DLogTestMessage(0, "Growing");
    int testID = 10000;
    memset (blockData, 0, DIGHR_MEMSIZE * sizeof (STEPREG));
    for (i = 1 ; i <= DIGHR_MEMSIZE ; i++)
    {
        length = i;
        memset (blockData, 0, (i + 1) * sizeof (STEPREG));
        dighr->ReadData(slot, 1, length, (SHORT*) blockData);
        success = ValidateDataHead (blockData, DIGHR_MEMSTART, length, slot, 1 );
        if (! success) {
            sprintf (comment, "%d samples", i);
            testPassed &= tester->DLog (testID, "DigHR low Read", success, TRUE, TRUE, U_BOOL, comment, slot, 1);
        }
        if (i % 1024 == 0)
        {
            sprintf (comment, "%d samples", i);
			tester->DLog(testID, "Still Going", i, i, i, U_INT, comment, slot, 1);
        }
    }

    tester->DLogTestMessage(0, "Shrinking");
    testID = 20000;
    memset (blockData, 0, DIGHR_MEMSIZE * sizeof (STEPREG));
    for (i = 0 ; i < DIGHR_MEMSIZE ; i++)
    {
        length = i;
        memset (blockData, 0, (i + 1) * sizeof (STEPREG));
        dighr->ReadData(slot, 1, i, DIGHR_MEMSIZE - i, (SHORT*) blockData);
        success = ValidateDataTail (blockData, DIGHR_MEMSTART, length, slot, 1 );
        if (! success) {
            sprintf (comment, "%d samples", DIGHR_MEMSIZE - i);
            testPassed &= tester->DLog (testID, "DigHR low Read", success, TRUE, TRUE, U_BOOL, comment, slot, 1);
        }
        if (i % 1024 == 0)
        {
            sprintf (comment, "%d samples", DIGHR_MEMSIZE - i);
			tester->DLog(testID, "Still Going", i, i, i, U_INT, comment, slot, 1);
        }
    }
    return testPassed;
}

