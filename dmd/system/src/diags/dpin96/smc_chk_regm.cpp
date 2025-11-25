/**********************************************************************
 * Module:  chk_regm.c
 *
 * Purpose:  Kalos II Register/Memory Diagnostics
 *
 * Usage:
 *
 * Reference:  chk_pg_regm.c for Kalos I by Joseph Phan
 *
 * Error Handling:
 *
 * History:  7/25/00 - 8/15/00 Generic functions only
 *           4/23/01 - 4/26/01 Generic functions Rewrite
 *           4/26/01 - 5/4/01  Generic functions used by Ksim reg/mem
 *                             tests
 *           6/28/02 Clear memory uses Kburstwrite
 *           7/08/02 Checkerboard uses Kburstwrite/Kburstread
 *           7/16/02 add clear memory with all 1's option
 *           9/20/02 - 9/23/02 Generic functions rewrite to take
 *                   RtAddress to use K2 read/write functions.
 *
 * Debug Variable:
 *   cd_debug_flags.int1 - default value 0 to clear memory with all 0's;
 *                         value 1 to clear memory with all 1's;
 *                         values other than 0/1 to clear memory with all 0's.
 *   cd_debug_flags.int2 - Maximum failure number
 *                         x >  0, MAX=x;
 *                         x <= 0, MAX=10;
 *   cd_debug_flags.int3 - CView print checkerboard fail addresses percentage
 *                         x =  0, doesn't print;
 *                         x != 0, print;
 *   cd_debug_flags.float1 - set non-zero value to skip Data Uniq Test
 *   cd_debug_flags.float2 - set non-zero value to skip Address Uniq Test
 *   cd_debug_flags.float3 - set non-zero value to skip Checkerboard Test
 *
 ***********   Discussion of Test Schemes   ***************************
 *
 * 1. Data Uniqueness Tests
 * ************************
 *
 * They test the independence of the data lines of a register/memory,
 * whether each data bit can be driven both low/0 and high/1
 * independently. For a register, they test all cells at the address
 * location. For a memory, they test memory cells for only one address
 * location, relative address 0x0.
 *
 * 1.1. Zero-One Test
 * ******************
 *
 * It checks the ability of data lines to be driven both low/0
 * and high/1. It will detect a data line that is stuck in
 * either a 1 state or a 0 state.
 *
 * Algorithm
 *         Step 1: write 0x00 to location 0x0;
 *         Step 2: read back from location 0x0;
 *         Step 3:    write 0xff to location 0x0;
 *      Step 4: read back from location 0x0;
 *
 * Notes
 *      In Kalos I chk_pg_regm.c
 *      Both write 0 and write 1 tests don't check whether the fail
 *      counter meets/exceeds the maximum because we usually set
 *      maximum value greater than 2. Even for any reason we set
 *      maximum value to 0, 1 or 2, the test will stop (quit
 *      chk_regm_cent function) in the first loop of walking a 1
 *      test.
 *      In Kalos II chk_regm.c
 *      We check whether fail counter meets/exceeds the maxium because
 *      in writing 0 and writing 1 tests we call the same readback
 *      function as in walking 1, address uniqueness and checkerboard
 *      tests.
 *
 * Question
 *      Do we want to count only one fail for either writing 0 test
 *      or writing 1 test, or count as many fails as failed bits??
 *
 * 1.2. Walking a 1 Test
 * *********************
 *
 * It checks the ability of a data line to be driven independently
 * of other data lines. It will walk a 1 through data lines.
 * It totally includes up to 32 tests, one for each enabled bit.
 *
 * Algorithm for width = 8 bits
 *      Step 1: write 0x01 to location 0x0;
 *              read back from location 0x0;
 *      Step 2: write 0x02 to location 0x0;
 *              read back from location 0x0;
 *      Step 3: write 0x04 to location 0x0;
 *              read back from location 0x0;
 *      Step 4: write 0x08 to location 0x0;
 *              read back from location 0x0;
 *      Step 5: write 0x10 to location 0x0;
 *              read back from location 0x0;
 *      Step 6: write 0x20 to location 0x0;
 *              read back from location 0x0;
 *      Step 7: write 0x40 to location 0x0;
 *              read back from location 0x0;
 *         Step 8: write 0x80 to location 0x0;
 *                 read back from location 0x0;
 *
 *
 * 2. Address Uniqueness Test (Walking a 1 Test to Address Lines)
 * **************************
 *
 * It checks the ability of a address line of a RAM to be driven both
 * low/0 and high/1 independently of other address lines. It will
 * walk a 1 through address lines, so it will test only the roll-over
 * points of the addresses (locations 0/00000000, 1/00000001,
 * 2/00000010, 4/00000100, 8/00001000, 16/00010000, 32/00100000...).
 *
 * Algorithm for a 16x8 RAM
 *      Step 1: Initialize all locations to zero; (Practically this
 *             step is omitted because the initialization is done right
 *             before data uniqueness tests. All previous tests are
 *          known, so the test condition is known and the same for
 *          each time)
 *         Step 2: Write
 *                 0x00 to location  0000,
 *                 0xff to location  0001,
 *                 0x00 to locations 0010, 0100, 1000;
 *                 Read back from locations 0000, 0001, 0010, 0100, 1000;
 *         Step 3: Write
 *                 0x00 to locations 0000, 0001,
 *                 0xff to location  0010,
 *                 0x00 to locations 0100, 1000;
 *                 Read back from locations 0000, 0001, 0010, 0100, 1000;
 *         Step 4: Write
 *                 0x00 to locations 0000, 0001, 0010,
 *                 0xff to location  0100,
 *                 0x00 to location  1000;
 *                 Read back from locations 0000, 0001, 0010, 0100, 1000;
 *         Step 5: Write
 *                 0x00 to locations 0000, 0001, 0010, 0100,
 *                 0xff to location  1000;
 *                 Read back from locations 0000, 0001, 0010, 0100, 1000;
 *
 * Examples
 *
 *      Acronym: AIW - Address we Intended to Write to
 *               DIW - Data we Intended to Write to AIW
 *               AAW - Address we Actually Write to
 *               DAW - Data we Actually Write to AAW
 *               AIR - Address we Intended to Read from
 *               DIR - Data we Intended to Read from AIR
 *               AAR - Address we Actually Read from
 *               DAR - Data we Actually Read from AAR
 *
 *      Case 1: Address line A0 is stuck at 0.
 *
 *        |      Write        | RAM Content |       Readback
 *        |                   | after Write |
 *        |-------------------+-------------+-------------------------
 *        | AIW  DIW AAW  DAW | Addr   Data | AIR  DIR AAR  DAR | Fail
 *--------+-------------------+-------------+-------------------+-----
 *        | 0000 00  0000 00  | 0000   ff   | 0000 00  0000 ff  |  X
 *        | 0001 ff  0000 ff  | 0001   ??   | 0001 ff  0000 ff  |
 * Step 2 | 0010 00  0010 00  | 0010   00   | 0010 00  0010 00  |
 *        | 0100 00  0100 00  | 0100   00   | 0100 00  0100 00  |
 *        | 1000 00  1000 00  | 1000   00   | 1000 00  1000 00  |
 *
 *      Case 2: Address line A0 is stuck at 1.
 *
 *        |      Write        | RAM Content |       Readback
 *        |                   | after Write |
 *        |-------------------+-------------+-------------------------
 *        | AIW  DIW AAW  DAW | Addr   Data | AIR  DIR AAR  DAR | Fail
 *--------+-------------------+-------------+-------------------+-----
 *        | 0000 00  0001 00  | 0000   ??   | 0000 00  0001 ff  |  X
 *        | 0001 ff  0001 ff  | 0001   ff   | 0001 ff  0001 ff  |
 * Step 2 | 0010 00  0011 00  | 0010   ??   | 0010 00  0011 00  |
 *        |                   | 0011   00   |                   |
 *        | 0100 00  0101 00  | 0100   ??   | 0100 00  0101 00  |
 *        |                   | 0101   00   |                   |
 *        | 1000 00  1001 00  | 1000   ??   | 1000 00  1001 00  |
 *        |                   | 1001   00   |                   |
 *
 *      Case 3: Address lines A0 and A1 are shorted.
 *
 *        |      Write        | RAM Content |       Readback
 *        |                   | after Write |
 *        |-------------------+-------------+-------------------------
 *        | AIW  DIW AAW  DAW | Addr   Data | AIR  DIR AAR  DAR | Fail
 *--------+-------------------+-------------+-------------------+-----
 *        | 0000 00  0000 00  | 0000   00   | 0000 00  0000 00  |
 *        | 0001 ff  0011 ff  | 0001   ??   | 0001 ff  0011 00  |  X
 * Step 2 | 0010 00  0011 00  | 0010   ??   | 0010 00  0011 00  |
 *        |                   | 0011   00   |                   |
 *        | 0100 00  0100 00  | 0100   00   | 0100 00  0100 00  |
 *        | 1000 00  1000 00  | 1000   00   | 1000 00  1000 00  |
 *
 *
 * 3. Checkerboard Test
 * ********************
 *
 * The cells of the memory are divided into two groups, cells-1 and
 * cells-0, forming a checkerboard pattern as follows:
 *         10101010
 *         01010101
 *         10101010
 *         01010101
 *
 * Algorithm for a 16x8 RAM
 *         Step 1: write 1's into all cells-1 and 0's into all cells-0
 *             (write 0xaa to even locations 0, 2, 4, 6, 8, 10,
 *             12, 14 and write 0x55 to odd locations 1, 3, 5, 7,
 *             9, 11, 13, 15);
 *         Step 2: read back from all locations;
 *         Step 3: write 0's into all cells-1 and 1's into all cells-0
 *             (write 0x55 to even locations 0, 2, 4, 6, 8, 10,
 *             12, 14 and write 0xaa to odd locations 1, 3, 5, 7,
 *             9, 11, 13, 15);
 *         Step 4: read back from all locations;
 *
 * Coding Steps
 *      1. Write aaaa patterns to even locations
 *         Write 5555 patterns to odd locations alternatively
 *         Read back from all locations
 *      2. Write 5555 patterns to even locations
 *         Write aaaa patterns to odd locations alternatively
 *         Read back from all locations
 *
 * Notes
 *      Checkerboard test detects shorts between adjacent cells,
 *      besides the ability of each cell to be driven both low/0 and
 *      high/1, under the condition that the address decoder
 *      functions correctly. If there is a short, both cells will be
 *      in the same state. Note that for correct application of this
 *      test pattern, the exact location of each cell must be known.
 *      That means that if the address lines are scrambled within the
 *      chip, which is often the case, the scrambling table must be
 *      known in order to be able to perform the checkerboard test.
 *
 *
 **********************************************************************/

#include <math.h>
#include <iostream>
#include <stdarg.h>
#include <string.h>
#include <sstream>

#include "cd_global.h"
#include "chk_regm_test.h"
#include "temp_datalog.h"
#include <vector>
#include <string>

#include "dcTaskBase.h"
#include "smc_chk_regm_test.h"
#include "system/include/CSCGenericException.h"



/* Maximum fails allowed for central reg/mem, can be changed */
/* lisa
#define FAIL_COUNT_CENT_MAX ((cd_debug_flags.int2 > 0) ? cd_debug_flags.int2 : 10)
*/
#define FAIL_COUNT_CENT_MAX  10

/* Maximum fails allowed for channel reg/mem, can be changed */
/* lisa
#define FAIL_COUNT_CHAN_MAX ((cd_debug_flags.int2 > 0) ? cd_debug_flags.int2 : 10)
*/
#define FAIL_COUNT_CHAN_MAX  10

#define FAIL            -1
#define PASS             0
#define NOT_SERIAL      -1

using namespace std;


/*
 * Global variable for trace mode to print every Kmaskread result for
 * verilog simulation purpose.
 */
// STATUS _wait_and_check_anc_busy(void);

/* Public Function Implementation */

/**********************************************************************
 **     Generic Central Register/Memory Test Function                **
 **     -- chk_regm_cent                                             **
 **********************************************************************
 * chk_regm_cent -- Tests the central registers and memories on a
 *      specified ASIC chip. For memories, it does data uniqueness
 *      tests (zero-one test, walking a 1 test), address uniqueness
 *      test and checker board test. For registers, since they are
 *      treated as one location memories, only data uniqueness test
 *      is applicable.
 *      For each call of the function, there is a maximum of fails
 *      allowed. If a register/memory fails more than the maximum,
 *      the test will quit (the function will return with a warning
 *      message).
 *
 * Parameters
 *      asic -- Name of ASIC under test, like OMNI, ANC, etc.
 *              Currently only OMNI is considered. This parameter is
 *              reserved for future expansion of the function.
 *      reg  -- Name of the register/ram
 *
 **********************************************************************/

teStepResult SMChkRegm::chk_regm_cent(UINT asic, RtAddress reg, unsigned int &testID)
{
        /* lisa
	if (!regmem_enable(RtGetRegName(reg)))
		return;
*/
	return RegMemTest(asic, reg, FALSE, testID);
}

/**********************************************************************
 **     Generic Channel Register/Memory Test Function                **
 **     -- chk_regm_chan                                             **
 **********************************************************************
 * chk_regm_chan -- Tests the channel registers and memories on a
 *      specified ASIC chip. It writes to the selected channels'
 *      register/memory in parallel and    reads them back in parallel
 *      (OR operation for the same bit in different channels).
 *      This type of readbacks is called normal readback. If normal
 *      readbacks for all bits pass, the function writes inverted
 *      data to the selected channels' register/memory in parallel
 *      and reads them back in parallel, which is called invert
 *      readback. If both normal and invert readbacks pass, the
 *      function datalogs all selected channels as one datalog item.
 *      If a fail is detected during either normal parallel
 *      readbacks or invert parallel readbacks, the function will
 *      then do serial readbacks, one selected channel at a time, to
 *      locate the failed channel(s).
 *
 * Examples
 *
 *      Case 1: Both normal and invert readbacks pass.
 *
 *              Selected
 *              Channel     Write   Invert
 *                 0        1001    0110
 *                    1        1001    0110
 *                    2        1001    0110
 *              --------------------------
 *              Parallel
 *              Readback    1001    0110
 *
 *      Case 2: Normal readback fails and detects a stuck-1 fail at
 *              bit 1 channel 0.
 *
 *              Selected
 *              Channel     Write   Invert
 *                 0        1011    0100
 *                    1        1001    0110
 *                    2        1001    0110
 *              --------------------------
 *              Parallel
 *              Readback    1011    0110
 *
 *      Case 3: Invert readback fails and detects a stuck-0 fail at
 *              bit 0 channel 0.
 *
 *              Selected
 *              Channel     Write   Invert
 *                 0        1000    0111
 *                    1        1001    0110
 *                    2        1001    0110
 *              --------------------------
 *              Parallel
 *              Readback    1001    0111
 *
 * Parameters
 *      asic -- Name of ASIC under test, like OMNI, ANC, etc.
 *              Currently only OMNI is considered. This parameter is
 *              reserved for future expansion of the function.
 *      reg  -- Name of the register/ram
 *
 * Returns
 *      None
 *      Same as for central register/memory, for channel memories,
 *      we do data uniqueness tests (zero-one test, walking a 1 test),
 *      address uniqueness test and checker board test. For channel
 *      registers, since they are treated as one location memories,
 *      only data uniqueness test is applicable. For each call of
 *      the function, there is a maximum of fails allowed. If a
 *      register/memory fails more than the maximum, the test will
 *      quit (the function will return with a warning message).
 *
 *      The details of data uniqueness, address uniqueness and
 *      checkerborad tests for channel register/memory are the same
 *      as those tests for central register/memory.
 *
 **********************************************************************/

teStepResult SMChkRegm::chk_regm_chan(UINT asic, RtAddress reg, unsigned int &testID)
{
    /* lisa
    if (!regmem_enable(RtGetRegName(reg)))
        return;
         */

    /* sets VP map address to vp */
    pRT->w_rt_vp_set_vp(RT_VP_CD0);

    teStepResult result = RegMemTest(asic, reg, TRUE, testID);
    pRT->w_rt_vp_set_vp(RT_VP_NULL);

    return result;
}


/*
 * ClearMemory
 * -----------
 * Initializes memory with value zero (or all 1's) to make sure each
 * function call has the same test condition for the memory.
 * A register has only one location and will be writen during test,
 * so there is no need to initialize registers.
 *
 * Debug Variable:
 *   cd_debug_flags.int1 - default value 0 to clear memory with all 0's;
 *                         value 1 to clear memory with all 1's;
 *                         values other than 0/1 to clear memory with all 0's.
 */

void SMChkRegm::ClearMemory(UINT asic, RtAddress reg)
{
        /* lisa
    if (cd_debug_flags.int1 == 1) {
        rt_printf("clear memory with all 1's.\n");
        BurstWriteTwoData(asic, reg, 0xffffffff, 0xffffffff);
    }
    else
        */
        BurstWriteTwoData(asic, reg, 0, 0);
}

/*
 * BurstWriteTwoData
 * -----------------
 */

void SMChkRegm::BurstWriteTwoData(UINT asic, RtAddress reg, UINT dataEven, UINT dataOdd)
{
    UINT size;
    UINT *pData;
    UINT i;

    size = pRT->w_RtGetRegSize(reg);
    pData = (UINT *)calloc(size, sizeof(UINT));
    ASSERT(pData);
    for (i = 0; i < size; i++) /* prepare data array for burstwrite */
        pData[i] = ((i % 2) ? dataOdd : dataEven) & pRT->w_RtGetRegMask(reg);
    pRT->w_K2burstwrite(asic, reg, 0, size, pData);
    m_K2burst_cnt++;

    free(pData);
}

/****************** Private Function Implementations ******************/

/*
 * RegMemTest
 * ----------
 */

teStepResult SMChkRegm::RegMemTest(UINT asic, RtAddress reg, BOOL isChan, unsigned int &testID)
{
    UINT failCount = PASS;
    UINT size;
    teStepResult result = keSR_NONE;

    //smcLogOutput(pRT->w_RtGetRegName(reg));
///    dlg_hdr(HDR2, pRT->w_RtGetRegName(reg));
        /* lisa
    vector_log("#REM REGMEM %s Addr=0x%X Size=%d Mask=0x%X Chan=%c\n",
        RtGetRegName(reg),
        RtGetRegAddress(reg),
        RtGetRegSize(reg),
        RtGetRegMask(reg),
        isChan?'Y':'N'
    );
        */

    size = pRT->w_RtGetRegSize(reg);

    /* Register */
    if (size == 1) {
        return DataUnique(asic, reg, &failCount, isChan, testID);
    }

    /* Memory */
    ClearMemory(asic, reg);

    /* lisa
    if (!cd_debug_flags.float1) {
     */
         result = DataUnique(asic, reg, &failCount, isChan, testID);
     /*  if (!cd_debug_flags.float2) { lisa */
         if(result == keSR_PASSED) {
            result = AddrUnique(asic, reg, size, &failCount, isChan, testID);
            /*    if (!cd_debug_flags.float3) { lisa */
            if(result == keSR_PASSED)
                result = CheckerBoard(asic, reg, size, &failCount, isChan, testID);
    /* lisa
    }
         }
            }  */
         }
    return result;
}

void getAsicName(UINT asic, char *asic_name){
    switch (asic){
        case OMNI0:
            strcpy(asic_name,"OMNI0");
            break;
        case OMNI1:
            strcpy(asic_name,"OMNI1");
            break;
        case MCFPGA0:
            strcpy(asic_name,"MCFPGA0");
            break;
        case MCFPGA1:
            strcpy(asic_name,"MCFPGA1");
            break;
        default:
            strcpy(asic_name,"UNKNOWN");
            break;
    }
}

/*
 * DataUnique
 * ----------
 */

teStepResult SMChkRegm::DataUnique(UINT asic, RtAddress reg, UINT *fcnt, BOOL isChan, unsigned int &testID)
{
    UINT mask;
    teStepResult result;
	teStepResult result1;
	teStepResult result2;
	teStepResult result3;

    //smcLogOutput("Data Uniqueness Tests for Register/Memory");

    mask = pRT->w_RtGetRegMask(reg);

    /* all 0 test */
    char buff[255] = "";
    char asic_name[50] = "";
    getAsicName(asic, asic_name);

    sprintf(buff,"%s %s Register/Memory, Data Uniqueness Tests for %s : ZeroOne Test data = 0",  asic_name, (isChan ? "Channel":"Central"), pRT->w_RtGetRegName(reg));
    result1 = ZeroOneTest(asic, reg, 0, fcnt, isChan, testID, buff);
	sprintf(buff,"%s %s Register/Memory, Data Uniqueness Tests for %s : ZeroOne Test", asic_name, (isChan ? "Channel":"Central"), pRT->w_RtGetRegName(reg));
	result2 = ZeroOneTest(asic, reg, mask, fcnt, isChan, testID, buff);
	sprintf(buff,"%s %s Register/Memory, Data Uniqueness Tests for %s : Walk1 Test", asic_name, (isChan ? "Channel":"Central"), pRT->w_RtGetRegName(reg));
	result3 = Walk1Test(asic, reg, mask, fcnt, isChan, testID, buff);
	result = result1;
    if (result == keSR_PASSED) {
        /* all 1 test */
//        sprintf(buff,"%s %s Register/Memory, Data Uniqueness Tests for %s : ZeroOne Test", asic_name, (isChan ? "Channel":"Central"), pRT->w_RtGetRegName(reg));
        result = result2;//ZeroOneTest(asic, reg, mask, fcnt, isChan, testID, buff);
        if (result == keSR_PASSED) {
            /* walk 1 test */
            if (mask == 0x1)
                return result;  // keSR_PASSED

//            sprintf(buff,"%s %s Register/Memory, Data Uniqueness Tests for %s : Walk1 Test", asic_name, (isChan ? "Channel":"Central"), pRT->w_RtGetRegName(reg));
            result = result3;//Walk1Test(asic, reg, mask, fcnt, isChan, testID, buff);
        }
    }

    return result;
}

/*
 * ZeroOneTest
 * -----------
 */

teStepResult SMChkRegm::ZeroOneTest(UINT asic, RtAddress reg, UINT data, UINT *fcnt, BOOL isChan, unsigned int &testID, const char * comment)
{
    STATUS failFlag = PASS;

    pRT->w_K2write(asic, reg, data);
    m_K_cnt++;

    /* These registers need poll ANC busy or some delay before read */
//    if(reg==R_ANC_SW_CTRL||reg==R_ANC_LVL_DIAG)
//        _wait_and_check_anc_busy();

    teStepResult result = ReadbackReg(asic, reg, 0, data, &failFlag, fcnt, isChan, testID, comment);
    testID ++;

    if (!failFlag) {
        //dlog_btest(pRT->w_RtGetRegAddress(reg), data, data);
        TPEIncTestCount(INC_LEL1);
    }
    return result;
}

/*
 * Walk1Test
 * ---------
 * Datalog only when all walk a 1 tests pass.
 */

teStepResult SMChkRegm::Walk1Test(UINT asic, RtAddress reg, UINT mask,
                        UINT *fcnt, BOOL isChan, unsigned int &testID, const char * comment)
{
    STATUS failFlag = PASS;
    UINT data;
    //UINT lastExp;
    teStepResult result = keSR_NONE;

    for (data = 1; (data <= mask) && (data != 0); data <<=1) {
        pRT->w_K2write(asic, reg, data);
        m_K_cnt++;

        /* These registers need poll ANC busy or some delay before read */
//        if(reg==R_ANC_SW_CTRL||reg==R_ANC_LVL_DIAG)
//            _wait_and_check_anc_busy();

        result = ReadbackReg(asic, reg, 0, data, &failFlag, fcnt, isChan, testID, comment);
        testID++;


        if (result != keSR_PASSED)
            return result;
    }

    if (!failFlag) {
        //lastExp = ~(mask>>1) & mask;
        //dlog_btest(pRT->w_RtGetRegAddress(reg), lastExp, lastExp);
        TPEIncTestCount(INC_LEL1);
    }
    return result;
}

/*
 * AddrUnique
 * ----------
 * performs address uniqueness test.
 * Relative address 0 had "write all 1" test in Data Uniqueness Test,
 * so it is not tested here.
 */

teStepResult SMChkRegm::AddrUnique(UINT asic, RtAddress reg, UINT size, UINT *fcnt, BOOL isChan, unsigned int &testID)
{
    STATUS failFlag = PASS;
    UINT mask;
    UINT i;
    teStepResult result;

    //smcLogOutput("Address Uniqueness Test for Memory");
    mask = pRT->w_RtGetRegMask(reg);
    unsigned int id = testID;
    testID += 3;
    for (i = 1; (i < size) && (i != 0); i <<= 1) {
        WriteMaskToOneLocationZeroToRest(asic, reg, i, mask, size);
        char buff[255] = "";
        char asic_name[50] = "";
        getAsicName(asic, asic_name);
        sprintf(buff,"%s %s Register/Memory, Address Uniqueness Test for %s", asic_name, (isChan ? "Channel":"Central"), pRT->w_RtGetRegName(reg));
        result = ReadbackMaskToOneLocationZeroToRest(asic, reg, i, mask, size, &failFlag, fcnt, isChan,
                                                     id, buff);

        if(result != keSR_PASSED)
            return result;
    }

    if (!failFlag) {
        //dlog_btest(pRT->w_RtGetRegAddress(reg) + i, mask, mask);
        TPEIncTestCount(INC_LEL1);
    }
    return result;
}


/*
 * WriteMaskToOneLocationZeroToRest
 * --------------------------------
 */

void SMChkRegm::WriteMaskToOneLocationZeroToRest(UINT asic, RtAddress reg,
                UINT addrWalk1, UINT mask, UINT size)
{
    UINT i;

    /* Location 0 can't be put in the loop */
    pRT->w_K2writeOffset(asic, reg, 0, 0);
    m_K_cnt++;

    for (i = 1; (i < size) && (i != 0); i <<= 1) {
        if (i == addrWalk1) {
            pRT->w_K2writeOffset(asic, reg, i, mask);
            m_K_cnt++;
        }
        else {
            pRT->w_K2writeOffset(asic, reg, i, 0);
            m_K_cnt++;
        }
    }
}

/*
 * ReadbackMaskToOneLocationZeroToRest
 * -----------------------------------
 */

teStepResult SMChkRegm::ReadbackMaskToOneLocationZeroToRest(UINT asic, RtAddress reg,
                  UINT addrWalk1, UINT mask, UINT size, STATUS *fflg, UINT *fcnt, BOOL isChan,
                  unsigned int testID, const char * comment)
{
    UINT i;
    char buffer[255] = "";
    sprintf(buffer,"%s : 0 location check", comment);

    /* Location 0 can't be put in the loop */
    teStepResult result = ReadbackReg(asic, reg, 0, 0, fflg, fcnt, isChan, testID, buffer);
    if (result == keSR_PASSED)  {
        for (i = 1; (i < size) && (i != 0); i <<= 1) {
            if (i == addrWalk1) {
                sprintf(buffer,"%s : Address Walk 1", comment);
                result = ReadbackReg(asic, reg, i, mask, fflg, fcnt, isChan, testID + 1, buffer);
                if(result != keSR_PASSED)
                    break;
            }
            else {
                result = ReadbackReg(asic, reg, i, 0, fflg, fcnt, isChan, testID + 2, comment);
                if(result != keSR_PASSED)
                    break;
            }
        }
    }

    return result;
}

/*
 * CheckerBoard
 * ------------
 */

teStepResult SMChkRegm::CheckerBoard(UINT asic, RtAddress reg, UINT size, UINT *fcnt, BOOL isChan, unsigned int &testID)
{
    STATUS failFlag = PASS;
    UINT mask;
    UINT data_aa;
    UINT data_55;
    teStepResult result;

    //smcLogOutput("Checkerboard Test for Memory");

    mask = pRT->w_RtGetRegMask(reg);
    data_aa = DATA_AA & mask;
    data_55 = DATA_55 & mask;

    char buff[255] = "";
    char asic_name[50] = "";
    getAsicName(asic, asic_name);
    sprintf(buff,"%s %s Register/Memory, Checkerboard Test for %s : Even = DATA_AA, ODD = DATA_55", asic_name, (isChan ? "Channel":"Central"), pRT->w_RtGetRegName(reg));
    result = ChkbrdOnePattern(asic, reg, size, data_aa, data_55, &failFlag, fcnt, isChan, testID, buff);
    if (result != keSR_PASSED)
        return result;
    sprintf(buff,"%s %s Register/Memory, Checkerboard Test for %s : Even = DATA_55, ODD = DATA_AA", asic_name, (isChan ? "Channel":"Central"), pRT->w_RtGetRegName(reg));
    result = ChkbrdOnePattern(asic, reg, size, data_55, data_aa, &failFlag, fcnt, isChan, testID, buff);
    if (result != keSR_PASSED)
        return result;

    if (!failFlag) {
        //dlog_btest(pRT->w_RtGetRegAddress(reg) + size - 1, data_aa, data_aa);
        TPEIncTestCount(INC_LEL1);
                /* lisa
        if (cd_debug_flags.int3)
            rt_printf("%25s\n", RtGetRegName(reg));
                 */
//    } else {
                /* lisa
        if (cd_debug_flags.int3)
            rt_printf("%25s    size= %4u    mask= 0x%-8x (%2u bits)    fails= %5u (%3u%%)\n", RtGetRegName(reg), size, mask, (UINT)log2(mask)+1, *fcnt, *fcnt*100/(size*2));
                 */
    }
    return result;
}

/*
 * ChkbrdOnePattern
 * ----------------
 */

teStepResult SMChkRegm::ChkbrdOnePattern(UINT asic, RtAddress reg, UINT size, UINT dataEven,
                UINT dataOdd, STATUS *fflg, UINT *fcnt, BOOL isChan, unsigned int &testID,
                const char *comment)
{
    teStepResult result;

    BurstWriteTwoData(asic, reg, dataEven, dataOdd);

    if (isChan)
        result = BurstReadChannelRam(asic, reg, size, dataEven, dataOdd, fflg, fcnt, testID, comment);
    else
        result = BurstReadCentralRam(asic, reg, size, dataEven, dataOdd, fflg, fcnt, testID, comment);

    return result;
}

/*
 * BurstReadCentralRam
 * -------------------
 * burst rdbk all locations at a time and store in an array
 * check one address at a time and dlg if fails
 */

teStepResult SMChkRegm::BurstReadCentralRam(UINT asic, RtAddress reg, UINT size,
                           UINT dataEven, UINT dataOdd, STATUS *fflg, UINT *fcnt,
                           unsigned int & testID, const char * comment)
{
    UINT *pData, exp, act;
    UINT i;
    UINT mask;
    teDcState smcCmd(keCMD_CONTINUE);
    teStepResult overallResult = keSR_PASSED;

    pData = (UINT *)calloc(size, sizeof(UINT));
    ASSERT(pData);
    pRT->w_K2burstread(asic, reg, 0, size, pData);
    m_K2burst_cnt++;

    mask = pRT->w_RtGetRegMask(reg);

    for (i = 0; i < size; i++) {
        act = pData[i];
        exp = ((i % 2) ? dataOdd : dataEven) & mask;

        bool ret = DCV::GenericDlog::DLog(
        testID + i%2,
        comment,
        act,
        exp,
        exp,
        U_HEX32,
        "",
        DiagSupportLib::GetSlotNumber(),
        TR_NO_INT);

		if (!ret) {
            smcCmd = m_ptrTaskBase->ReportMsrmntResult(keTR_PASSED);
        }
        else
        {
            //dlog_btest(pRT->w_RtGetRegAddress(reg) + i, act, exp);
            smcCmd = m_ptrTaskBase->ReportMsrmntResult(keTR_FAILED);
            overallResult = keSR_FAILED;
            *fflg = FAIL;
            (*fcnt)++;
            TPEIncTestCount(INC_LEL1);
            if (*fcnt >= FAIL_COUNT_CENT_MAX) {
                break;
            }
            *fflg = FAIL;
        }


//        if (act != exp) {
///            dlog_btest(pRT->w_RtGetRegAddress(reg) + i, act, exp);
//            TPEIncTestCount(INC_LEL1);
//            (*fcnt)++;
//            if (*fcnt >= FAIL_COUNT_CENT_MAX) {
//                free(pData);
//                return (ERROR);
//            }
//            *fflg = FAIL;
//        }
        if(smcCmd == keCMD_REPEAT_MEASUREMENT)
        {
            pRT->w_K2burstread(asic, reg, 0, size, pData);
            m_K2burst_cnt++;
            i--;
        }
        else if(smcCmd == keCMD_STOP  ||  smcCmd == keCMD_MAX_FAIL)
            break;
    }
    testID +=2;

    free(pData);

    if(smcCmd == keCMD_STOP)
        return keSR_ABORTED;

    if(smcCmd == keCMD_MAX_FAIL)
        return keSR_STOPFAILED;

    return overallResult;
}

/*
 * BurstReadChannelRam
 * -------------------
 * 1. burst readback both parallel and invert parallel and store in two arrays
 * 2. check one address at a time:
 *   if parallel fails, check serial;
 *   if parallel passes, check invert parallel
 *      if invert parallel fails, check serial
 */


teStepResult SMChkRegm::BurstReadChannelRam(UINT asic, RtAddress reg, UINT size,
                           UINT dataEven, UINT dataOdd, STATUS *fflg, UINT *fcnt,
                           unsigned int &testID, const char *comment)
{
    UINT *pDataParal, *pDataInvParal;
    UINT expParal, actParal, expInvP, actInvP;
    UINT i;
    UINT mask;
    teDcState smcCmd = keCMD_REPEAT_MEASUREMENT;
    teStepResult overallResult = keSR_PASSED;
    teTaskResult msrmntResult;
    teStepResult localResult;

    /* Parallel Readback */
    pDataParal = (UINT *)calloc(size, sizeof(UINT));
    ASSERT(pDataParal);

    while(smcCmd == keCMD_REPEAT_MEASUREMENT)
    {
        pRT->w_K2write(OMNI, R_INVERT_RB, 0x0);
        m_K_cnt++;

        /* additional set vp to show hw 2.5ns domain corruption as of 1/21/03 */
        pRT->w_rt_vp_set_vp(RT_VP_CD0);
        pRT->w_K2burstread(asic, reg, 0, size, pDataParal);
        m_K2burst_cnt++;

        /* set invert bit */
        pRT->w_K2write(OMNI, R_INVERT_RB, 0x1);
        m_K_cnt++;

        /* Invert Parallel Readback */
        pDataInvParal = (UINT *)calloc(size, sizeof(UINT));
        ASSERT(pDataInvParal);
        /* additional set vp to show hw 2.5ns domain corruption as of 1/21/03 */
        pRT->w_rt_vp_set_vp(RT_VP_CD0);
        pRT->w_K2burstread(asic, reg, 0, size, pDataInvParal);
        m_K2burst_cnt++;

        /* reset invert bit */
        pRT->w_K2write(OMNI, R_INVERT_RB, 0x0);
        m_K_cnt++;

        mask = pRT->w_RtGetRegMask(reg);

        msrmntResult = keTR_PASSED;

        for (i = 0; i < size; i++) {
            actParal = pDataParal[i];
            expParal = ((i % 2) ? dataOdd : dataEven) & mask;
            actInvP  = pDataInvParal[i];
            expInvP  = ~expParal & mask;

//            m_ptrTaskBase->LogMessage("Parallel Burst Readback ", (actParal == expParal  ?  keDCLOG_PASS  :  keDCLOG_FAIL));
//            dlog_btest(pRT->w_RtGetRegAddress(reg) + i, actParal, expParal);
//            m_ptrTaskBase->LogMessage("Invert Parallel Burst Readback ", (actInvP != expInvP  ?  keDCLOG_PASS  :  keDCLOG_FAIL));
//            dlog_btest(pRT->w_RtGetRegAddress(reg) + i, actInvP, expInvP);

            bool ret = DCV::GenericDlog::DLog(
                testID,
                comment,
                actParal,
                expParal,
                expParal,
                U_HEX32,
                " Parallel Burst Readback",
                DiagSupportLib::GetSlotNumber(),
                TR_NO_INT);

            ret &= DCV::GenericDlog::DLog(
                testID + 1,
                comment,
                actInvP,
                expInvP,
                expInvP,
                U_HEX32,
                " Invert Parallel Burst Readback",
                DiagSupportLib::GetSlotNumber(),
                TR_NO_INT);

            testID += 5;

            if (!ret) {

    			TPEIncTestCount(INC_LEL1);
                msrmntResult = keTR_FAILED;
                char buff[255] = "";
                sprintf(buff,"%s, Burst Read", comment);
                localResult = ReadChannelSerial(asic, reg, i, expParal, fflg, fcnt, testID, buff);
                if(localResult != keSR_PASSED) {
                    // ReportMeasurementResult() would be called in this case in ReadChannelSerial()
                    // if keCMD_REPEAT_MEASUREMENT returned the measurement's repeating would be done
                    // in ReadChannelSerial function. So, dataParallel measurements would not be repeated
                    // if it fails in ReadChannelSerial() too.
                    free(pDataParal);
                    free(pDataInvParal);
                    return localResult;
                }
            }
        }

        if(msrmntResult == keTR_FAILED)
            overallResult = keSR_FAILED;

        smcCmd = m_ptrTaskBase->ReportMsrmntResult(msrmntResult);
    }

    free(pDataParal);
    free(pDataInvParal);

    if(smcCmd == keCMD_STOP)
        return keSR_ABORTED;

    if(smcCmd == keCMD_MAX_FAIL)
        return keSR_STOPFAILED;

    return overallResult;
}


/*
 * ReadbackReg
 * -----------
 */

teStepResult SMChkRegm::ReadbackReg(UINT asic, RtAddress reg, UINT offset,
                UINT expData, STATUS *fflg, UINT *fcnt, BOOL isChan, unsigned int testID, const char *comment)
{
    teStepResult result;

    if (isChan)
        result = ReadChannelReg(asic, reg, offset, expData, fflg, fcnt, testID, comment);
    else
        result = ReadCentralReg(asic, reg, offset, expData, fflg, fcnt, testID, comment);

    return result;
}

/*
 * ReadCentralReg
 * --------------
 */

teStepResult SMChkRegm::ReadCentralReg(UINT asic, RtAddress reg, UINT offset,
                UINT expData, STATUS *fflg, UINT *fcnt, unsigned int testID, const char *comment)
{
    UINT rdbkData;
    teDcState smcCMD = keCMD_REPEAT_MEASUREMENT;
    teStepResult overallResult = keSR_PASSED;

    do
    {
        rdbkData = pRT->w_K2readOffset(asic, reg, offset);
        UINT addr = pRT->w_RtGetRegAddress(reg);

        m_K_cnt++;

        /* Trace Mode */
        if (m_regmemReadTrace)
            ReadTracePrintf(asic, addr + offset, expData, rdbkData, "central",
                NOT_SERIAL);

        bool ret = DCV::GenericDlog::DLog(
        testID,
        comment,
        rdbkData,
        expData,
        expData,
        U_HEX32,
        "",
        DiagSupportLib::GetSlotNumber(),
        TR_NO_INT);

        if (!ret) {
            //dlog_btest(pRT->w_RtGetRegAddress(reg), rdbkData, expData);
            overallResult = keSR_FAILED;
            smcCMD = m_ptrTaskBase->ReportMsrmntResult(keTR_FAILED);

//#if 0
            TPEIncTestCount(INC_LEL1);
//#endif
            (*fcnt)++;
            if (*fcnt >= FAIL_COUNT_CENT_MAX) {
            /*    dlg_hdr(HDR2, "'Warning! Fails exceed limit. Quit test!'");*/
//                smcCMD == keCMD_CONTINUE;
                break;
//                return (ERROR);
            }
            *fflg = FAIL;
        }
        else
            smcCMD = m_ptrTaskBase->ReportMsrmntResult(keTR_PASSED);

    } while(smcCMD == keCMD_REPEAT_MEASUREMENT);

    if(smcCMD == keCMD_STOP)
        return keSR_ABORTED;

    if(smcCMD == keCMD_MAX_FAIL)
        return keSR_STOPFAILED;

    return overallResult;
}


/*
 * ReadTracePrintf
 * ---------------
 * chanNum - channel number in serial readback; NOT_SERIAL for others
 */

void SMChkRegm::ReadTracePrintf(UINT asic, UINT addr, UINT expData,
                UINT actData, const char *detail, int chanNum)
{
    static char buf[512];

    sprintf(buf, "read %s (%s): addr = 0x%X, ", pRT->w_RtGetSectionName(asic),
        detail, (unsigned int)addr);

    char* ptr = buf + strlen(buf);

    if (chanNum != NOT_SERIAL) {
        sprintf(ptr, "chan = %u, ", chanNum);
        ptr = ptr + strlen(ptr);
    }
    sprintf(ptr, "expData = 0x%X, actData = 0x%X", (unsigned int)expData, (unsigned int)actData);

    int logLevel = keDCLOG_PASS;
    if(actData != expData)
    {
        ptr = buf + strlen(buf);
        sprintf(ptr, "**FAIL**");
        logLevel = keDCLOG_FAIL;
    }

    m_ptrTaskBase->LogMessage(buf, logLevel, keLF_AddNewLine);
}

/*
 * ReadChannelReg
 * --------------
 */

teStepResult SMChkRegm::ReadChannelReg(UINT asic, RtAddress reg, UINT offset,
                UINT expData, STATUS *fflg, UINT *fcnt, unsigned int testID, const char * comment)
{
    UINT dataParallel;

    dataParallel = pRT->w_K2readOffset(asic, reg, offset); /* Parrallel Readback */
    m_K_cnt++;

    /* Trace Mode */
    if (m_regmemReadTrace)
        ReadTracePrintf(asic, pRT->w_RtGetRegAddress(reg) + offset, expData, dataParallel,
            "channel parallel", NOT_SERIAL);

    if (dataParallel != expData) {
        return ReadChannelSerial(asic, reg, offset, expData, fflg, fcnt, testID, comment);
    }
    else {
        return ReadChannelInvertParallel(asic, reg, offset, expData, fflg, fcnt, testID, comment);
    }

    return keSR_PASSED; // never reaches here
}


// The following functions are defined in temp_datalog.cpp
REAL get_pptest48_lolim();
REAL get_pptest48_hilim();
const char* get_pptest48_unit();
int get_pptest48_val_per_line();

int g_iValuesPerLine = 0;


void SMChkRegm::pbtest48_HeaderOutput()
{
    g_iValuesPerLine = get_pptest48_val_per_line();

    stringstream sout;

    //sout << "lolim = " << get_pptest48_lolim() << " " << get_pptest48_unit() << endl;

    //sout << "hilim = " << get_pptest48_hilim() << " " << get_pptest48_unit() << endl;

    ASSERT(m_ptrTaskBase);
    //m_ptrTaskBase->LogMessage(sout, keDCLOG_ALL );
}

/*
 * ReadChannelSerial
 * -----------------
 */

teStepResult SMChkRegm::ReadChannelSerial(UINT asic, RtAddress reg, UINT offset,
                UINT expData, STATUS *fflg, UINT *fcnt, unsigned int testID, const char * comment)
{
    teDcState     smcCmd(keCMD_CONTINUE);
    teStepResult  overallResult = keSR_PASSED;

    UINT *dataSerial, *vplist;
    //UINT i, j, k;
    int i, j, k;

    vplist = (UINT *)calloc(n_board_chnl+1, sizeof(UINT));
    dataSerial = (UINT *)calloc(n_board_chnl, sizeof(UINT));

    if ((asic == OMNI0) || (asic == OMNI1)) {
        j = 0; // j represents the total number of channels in vplist[]
        // Loop through all 48 channels in one OMNIs
        for (i=0; i<N_OMNI_CHNL && j<n_board_chnl; i++) {
            // If channel i+asic*N_OMNI_CHNL is in cd_vplist[], assign it to vplist[] as well.
            for (k=1; k<=n_board_chnl; k++) { // There are totally n_board_chnl+1 elements in cd_vplist[]
                if ((i+asic*N_OMNI_CHNL) == cd_vplist.get()[k]) {
                    j++;
                    vplist[j] = cd_vplist.get()[k];
                    break;
                }
            }
        }
        vplist[0] = j;
    } else { // asic == OMNI
        for (i=0; i<=n_board_chnl; i++) {
            vplist[i] = cd_vplist.get()[i];
        }
    }

    if(vplist[0] > 1)
    {
        pbtest48_HeaderOutput();

        int ndxLine = 0;
        int ndx;
        bool bIsRepeating = FALSE;

        for (i = 1; i <= static_cast<int>(vplist[0]); ++i) {

            /* sets VP map address to enable one channel for reading */
            pRT->w_rt_vp_set_vp(vplist[i]);

            m_K_cnt++;

            /* Read actual data for this particular channel and
            * write the data into array */
            dataSerial[i - 1] = pRT->w_K2readOffset(asic, reg, offset);

            /* Trace Mode */
            if (m_regmemReadTrace)
                ReadTracePrintf(asic, pRT->w_RtGetRegAddress(reg) + offset, expData, dataSerial[i - 1],
                    "channel serial", vplist[i]);

            // Output table line if necessary
            if(bIsRepeating)
            {
                // Output last line till current measurement if repeating the measurement
                //pbtest48_LineOutput(vplist, dataSerial, i, -1, expData);
                bIsRepeating = FALSE;
            }
            else
            {
                // Output all last line(s) as we switch to the next line
                ndx = vplist[i] / g_iValuesPerLine;
                while(ndxLine < ndx)
                {
                    //pbtest48_LineOutput(vplist, dataSerial, i, ndxLine, expData);
                    ndxLine++;
                }
            }

            bool ret = DCV::GenericDlog::DLog(
                    testID,
                    comment,
                    dataSerial[i - 1],
                    expData,
                    expData,
                    U_HEX32,
                    "",
                    DiagSupportLib::GetSlotNumber(),
                    i-1);

            // Report Measurement Result to SMC
            if(ret)
            {
                smcCmd = m_ptrTaskBase->ReportMsrmntResult(keTR_PASSED);
            }
            else
            {
                smcCmd = m_ptrTaskBase->ReportMsrmntResult(keTR_FAILED);
                overallResult = keSR_FAILED;
            }

            if(smcCmd == keCMD_REPEAT_MEASUREMENT)
            {
                i--;
                bIsRepeating = TRUE;
                continue;
            }
            else if(smcCmd == keCMD_STOP  ||  smcCmd == keCMD_MAX_FAIL)
                break;
        }

//    /* 48 Parallel Datalog */
//    dlg_pbtest48(pRT->w_RtGetRegAddress(reg) + offset, vplist, dataSerial, expData);
        if(smcCmd != keCMD_STOP  &&  smcCmd != keCMD_MAX_FAIL)
        {
            TPEIncTestCount(INC_LEL1);

            // Output the rest of the table rows, if necessary
            int tot_num_row = n_board_chnl / g_iValuesPerLine;  // it seems that assumed n_board_chnl % g_iValuesPerLine == 0
            if(tot_num_row < 1)
                tot_num_row = 1;

            i = static_cast<int>(vplist[0]);
            /*while(ndxLine < tot_num_row)
            {
                    ASSERT(smcCmd != keCMD_STOP  &&  smcCmd != keCMD_MAX_FAIL);
                //pbtest48_LineOutput(vplist, dataSerial, i-1, ndxLine++, expData);
            };*/
        }
    }

//    if(i == static_cast<int>(vplist[0])
//        &&  (vplist[i-1] %  != 0))
//    {
//            ASSERT(smcCmd != keCMD_STOP  &&  smcCmd != keCMD_MAX_FAIL);
//        pbtest48_LineOutput(vplist, dataSerial, i-1, ++ndxLine, expData);
//    }

    free(vplist);
    free(dataSerial);

    /* Sets VP map address back to enable all channels in vp */
    pRT->w_rt_vp_set_vp(RT_VP_CD0);

    // Copied this code from original chk_regm.cpp. Can not catch the reason though... Is it correct?
    ++(*fcnt);
    if (*fcnt >= FAIL_COUNT_CHAN_MAX) {
//        /*dlg_hdr(HDR2, "'Warning! Fails exceed limit. Quit test!'");*/
//        return (ERROR);
        overallResult = keSR_FAILED;
        smcCmd = keCMD_CONTINUE;
    }
    *fflg = FAIL;

    if(smcCmd == keCMD_STOP)
        return keSR_ABORTED;
    else if(smcCmd == keCMD_MAX_FAIL)
        return keSR_STOPFAILED;

    testID += 5;
    return overallResult;
}


/*
 * ReadChannelInvertParallel
 * -------------------------
 */

teStepResult SMChkRegm::ReadChannelInvertParallel(UINT asic, RtAddress reg, UINT offset,
                UINT expData, STATUS *fflg, UINT *fcnt, unsigned int testID, const char * comment)
{
    UINT dataInvParal;

    /* Set invert readback bit */
    pRT->w_K2write(OMNI, R_INVERT_RB, 0x1);
    m_K_cnt++;

    /* Parallel invert readback */
    dataInvParal = pRT->w_K2readOffset(asic, reg, offset);
    m_K_cnt++;

    /* Trace Mode */
    if (m_regmemReadTrace)
        ReadTracePrintf(asic, pRT->w_RtGetRegAddress(reg) + offset, expData, dataInvParal,
            "channel invert parallel", NOT_SERIAL);

    /* Reset invert readback bit */
    /* Q: Do we need to reset INVERT_RB right before normal
     * parallel reading rather than here?
     * A: No. We need it to be reset here, so all dataSerial[i - 1]
     * will be normal data, not inverted data. */
    pRT->w_K2write(OMNI, R_INVERT_RB, 0x0);
    m_K_cnt++;

    if (dataInvParal != (~expData & pRT->w_RtGetRegMask(reg))) {
        return ReadChannelSerial(asic, reg, offset, expData, fflg, fcnt, testID, comment);
        /*    dlg_hdr(HDR2, "'Warning2! Fails exceed limit. Quit test!'");*/
//        }
    }

    bool ret = DCV::GenericDlog::DLog(
        testID,
        comment,
        dataInvParal,
        (~expData & pRT->w_RtGetRegMask(reg)),
        (~expData & pRT->w_RtGetRegMask(reg)),
        U_HEX32,
        "Channel Invert Parallel",
        DiagSupportLib::GetSlotNumber(),
        TR_NO_INT);
    testID += 5;

    return keSR_PASSED;
}



/*
 * gls 10/31/03
 */
#if 0
STATUS _wait_and_check_anc_busy()
{
    BOOL busy;

    /* It takes about 300ns for ANC busy coming up after write to ANC_SW_CTRL */
    pRT->w_rt_timer_set_user_timer(500000.0);
    pRT->w_rt_timer_wait_user_timer();

    pRT->w_rt_timer_start_polling_timer();
    while (pRT->w_rt_pe_get_anc_busy(&busy),busy) {
      if (pRT->w_rt_timer_get_polling_timer_sec() >= 5) {
        CD_ERROR(ANC busy time out!);
        return ERROR;
      }
    }

    return OK;
}
#endif
