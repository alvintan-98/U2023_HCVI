/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.               All Rights Reserved.  *
\*************************************************************************/

#include "UnisonDriver.h"
#include "data_buffer/unit_test/DataBufferSUT.h" //for verbose level and unit test macros
#include "unit_test/LtxUtso.h"

using namespace LTXC;

namespace {
    /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above
     5 - expected vs actual + all of above
    */

    // false = skip test      true = run test
    bool const IsTestCreateDelete(true);
    bool const IsTestIsInContext(true);
    bool const IsTestWriteReadSimple(true);
    bool const IsTestReleaseStorageReadWriteDetail(true);
    bool const IsTestReenableExecution(true);
    bool const IsTestGetNames(true);
    bool const IsTestAttribute(true);
    bool const IsTestExecObject(true);
    bool const IsTestGlobalControl(true);
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
}

TEST(CreateDelete)
{
    PrintTestName(IsTestCreateDelete);
    subTestHeader("DATABUFF.Create(): Negative");
    NEGATIVE(DATABUFF.Create(""));
    NEGATIVE(DATABUFF.Create("", DATABUFF_NON_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_DOUBLE_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_INT_64_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_INT_32_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_INT_16_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_INT_8_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_UNSIGNED_64_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_UNSIGNED_32_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_UNSIGNED_16_DATA));
    NEGATIVE(DATABUFF.Create("", DATABUFF_UNSIGNED_8_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_NON_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_DOUBLE_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_INT_64_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_INT_32_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_INT_16_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_INT_8_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_UNSIGNED_64_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_UNSIGNED_32_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_UNSIGNED_16_DATA));
    NEGATIVE(DATABUFF.Create(UTL_VOID, DATABUFF_UNSIGNED_8_DATA));

    subTestHeader("DATABUFF.Delete(): Invalid buffer names does nothing and does not crash");
    VERBOSE(DATABUFF.Delete(""));
    VERBOSE(DATABUFF.Delete(UTL_VOID));
    VERBOSE(DATABUFF.Delete("NonexistentBuffer"));

    subTestHeader("DATABUFF.Create() and DATABUFF.Delete(): Empty Buffer"); //creating buffers with data tested in Write/Read test
    VERBOSE(DATABUFF.Create("EmptyBuffNonData"));
    VERBOSE(DATABUFF.Delete("EmptyBuffNonData"));
    VERBOSE(DATABUFF.Create("EmptyBuffFloat", DATABUFF_DOUBLE_DATA));
    VERBOSE(DATABUFF.Delete("EmptyBuffFloat"));

    subTestHeader("DATABUFF.Delete(): Call delete twice");
    VERBOSE(DATABUFF.Create("EmptyBuff")); //create empty buffer and delete twice
    VERBOSE(DATABUFF.Delete("EmptyBuff"));
    VERBOSE(DATABUFF.Delete("EmptyBuff"));

    VERBOSE(DATABUFF.Create("BuffWithData"));
    VERBOSE(DATABUFF.Write("BuffWithData", FloatS1D(1.0, 1.0)));
    VERBOSE(DATABUFF.Delete("BuffWithData"));
    VERBOSE(DATABUFF.Delete("BuffWithData"));
}


TEST(IsInContext)
{
    PrintTestName(IsTestIsInContext);
    VERBOSE_CHECK_EQUAL(false, DATABUFF.IsInContext(""));
    VERBOSE_CHECK_EQUAL(false, DATABUFF.IsInContext(UTL_VOID));
    VERBOSE_CHECK_EQUAL(false, DATABUFF.IsInContext("NonexistentBuffer"));
    DATABUFF.Delete("NonexistentBuffer");
    DATABUFF.Create("EmptyBuffer1"); 
    VERBOSE_CHECK_EQUAL(false, DATABUFF.IsInContext("EmptyBuffer1"));
    DATABUFF.Delete("EmptyBuffer1"); //chose different name than EmptyBuff below because delete marks for deletion and may not actually delete
    DATABUFF.Write("BufName", IntS1D(1,1));
    VERBOSE_CHECK_EQUAL(true, DATABUFF.IsInContext("BufName"));
    DATABUFF.Delete("BufName");
    VERBOSE_CHECK_EQUAL(false, DATABUFF.IsInContext("BufName"));
    //TODO test when DATABUFF.IsInContext() returns true (e.g. when idriver writes to a buffer, DATABUFF.IsInContext returns true.
    //Will be tested in Pin unit test)
}

namespace {
    struct ReadWriteSimpleTest {
        DatabuffDataTypeS dtype;
        std::string title;
        StringS BufName;
        BasicVar const &wData;
        BasicVar &rData;
        BasicVar const &expData;
    };
}
TEST(WriteReadSimple)
{
    PrintTestName(IsTestWriteReadSimple);
    subTestHeader("DATABUFF.Write() and DATABUFF.Read(): Negative Simple");
    IntS1D intWData(1, 1);
    NEGATIVE(DATABUFF.Write(UTL_VOID, intWData)); //UTL_VOID BufName
    NEGATIVE(DATABUFF.Write("", intWData)); //empty string BufName
    IntS1D intRData;
    NEGATIVE(DATABUFF.Read(UTL_VOID, intRData));
    NEGATIVE(DATABUFF.Read("", intRData));

    DATABUFF.Create("MyBufFloat");
    subTestHeader("Float Data DATABUFF.Write()/Read() Simple Test Case. Initial data is empty.");
    FloatS1D dataFloatW(2, 1.5);
    DATABUFF.Write("MyBufFloat", dataFloatW);
    FloatS1D dataFloatR;
    DATABUFF.Read("MyBufFloat", dataFloatR);
    VERBOSE_CHECK_EQUAL(dataFloatW, dataFloatR); //ok to use check_equal because we want to read exactly what was written

    subTestHeader("Int Data DATABUFF.Write()/Read() Simple Test Case. Initial data is empty.");
    IntS1D dataIntW(3, -2);
    DATABUFF.Write("MyBufInt", dataIntW);
    IntS1D dataIntR;
    DATABUFF.Read("MyBufInt", dataIntR);
    VERBOSE_CHECK_EQUAL(dataIntW, dataIntR);

    subTestHeader("Unsigned Data DATABUFF.Write()/Read() Simple Test Case. Initial data is empty");
    UnsignedS1D dataUnsignedW(4, 5);
    DATABUFF.Write("MyBufUnsigned", dataUnsignedW);
    UnsignedS1D dataUnsignedR;
    DATABUFF.Read("MyBufUnsigned", dataUnsignedR);

    subTestHeader("DATABUFF.Read() Negative: Attempt to read data of one type into *S1D of another type");
    NEGATIVE(DATABUFF.Read("MyBufFloat", dataIntR));
    NEGATIVE(DATABUFF.Read("MyBufFloat", dataUnsignedR));
    NEGATIVE(DATABUFF.Read("MyBufInt", dataFloatR));
    NEGATIVE(DATABUFF.Read("MyBufInt", dataUnsignedR));
    NEGATIVE(DATABUFF.Read("MyBufUnsigned", dataIntR));
    NEGATIVE(DATABUFF.Read("MyBufUnsigned", dataFloatR));
    DATABUFF.Delete("MyBufUnsigned"); //don't want this to influence below tests with MyBuf
    DATABUFF.Delete("MyBufInt"); //don't want this to influence below tests with MyBuf
    DATABUFF.Delete("MyBufFloat"); //don't want this to influence below tests with MyBuf

    subTestHeader("DATABUFF.Write() and DATABUFF.Read() with User Data smaller, larger, and same size as data written with DATABUFF.Write()");
    //All structured variables needed for Read/Write tests for data smaller, larger, and same size as user data.
    FloatS1D floatWDataOrig(4, 2.3), smallerRFloatS1D(1, 1.1), largerRFloatS1D(6, 1.2), sameSizeRFloatS1D(2, 2.2);
    FloatS1D floatWDataLExp(6);
    for (int idx(0), len(floatWDataOrig.GetSize()); idx < len; ++idx)
        floatWDataLExp[idx] = 2.3;
    for (int idx(floatWDataOrig.GetSize()), len(floatWDataLExp.GetSize()); idx < len; ++idx)
        floatWDataLExp[idx] = UTL_FAIL_VALUE;
    int intLWExp[] {-4, -4, -4, -1, -1};
    int int16WOrig[] = {0x43214567, 0x28760923}; //four 16-bit ints packed into two 32-bit ints
    int int16WSmaller[] = {0x1111};
    int int16WLarger[] = {0x11112222, 0x33334444, 0x55556666}; //six 16-bit ints packed into two 32-bit ints
    int int16WSameSize[] = {0x11112222, 0x33334444};
    int int16WLExp[] = {0x43214567, 0x28760923, -1};
    int int8WOrig[] = {0x43459809}; //four 8-bit ints packed into one 32-bit int
    int int8WSmaller[] = {0x11};
    int int8WLarger[] = {0x11223344, 0x5566};
    int int8WSameSize[] = {0x11223344};
    int int8WLExp[] = {0x43459809, -1};
    int int64WOrig[] = {0x32100123, 0x22222222, 0x33333333, 0x00044455};
    int int64WSmaller[] = {0x1111, 0x2222};
    int int64WLarger[] = {0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666};
    int int64WSameSize[] = {0x1111, 0x2222, 0x3333, 0x4444};
    int int64WLExp[] = {0x32100123, 0x22222222, 0x33333333, 0x00044455, -1, -1};
    IntS1D intWDataOrig(3, -4), smallerRIntS1D(1,1), largerRIntS1D(5,2), sameSizeRIntS1D(3, -3), intWDataLExp(intLWExp);
    IntS1D int16WDataOrig(int16WOrig), smallerR16IntS1D(int16WSmaller), largerR16IntS1D(int16WLarger), sameSizeR16IntS1D(int16WSameSize), int16WDataLExp(int16WLExp);
    IntS1D int8WDataOrig(int8WOrig), smallerR8IntS1D(int8WSmaller), largerR8IntS1D(int8WLarger), sameSizeR8IntS1D(int8WSameSize), int8WDataLExp(int8WLExp);
    IntS1D int64WDataOrig(int64WOrig), smallerR64IntS1D(int64WSmaller), largerR64IntS1D(int64WLarger), sameSizeR64IntS1D(int64WSameSize), int64WDataLExp(int64WLExp);
    unsigned int unsignedLWExp[] {4, 4, 4, 4294967295, 4294967295, 4294967295};
    unsigned int unsigned16WOrig[] = {0x4321, 0x4567, 0x9876, 0x0923};
    unsigned int unsigned16WSmaller[] = {0x1111};
    unsigned int unsigned16WLarger[] = {0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666};
    unsigned int unsigned16WSameSize[] = {0x1111, 0x2222, 0x3333, 0x4444};
    unsigned int unsigned16WLExp[] = {0x4321, 0x4567, 0x9876, 0x0923, 4294967295, 4294967295};
    unsigned int unsigned8WOrig[] = {0x43, 0x45, 0x98, 0x09};
    unsigned int unsigned8WSmaller[] = {0x11};
    unsigned int unsigned8WLarger[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66};
    unsigned int unsigned8WSameSize[] = {0x11, 0x22, 0x33, 0x44};
    unsigned int unsigned8WLExp[] = {0x43, 0x45, 0x98, 0x09, 4294967295, 4294967295};
    unsigned int unsigned64WOrig[] = {0x87654321, 0x45678901, 0x98765432, 0x09234567}; //two 64-bit unsigned here (two 32-bit combine to one 64-bit)
    unsigned int unsigned64WSmaller[] = {0x1111, 0x1111};
    unsigned int unsigned64WLarger[] = {0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x55555555, 0x66666666}; //three 64-bit unsigned here (two 32-bit combine to one 64-bit)
    unsigned int unsigned64WSameSize[] = {0x11111111, 0x22222222, 0x33333333, 0x44444444};
    unsigned int unsigned64WLExp[] = {0x87654321, 0x45678901, 0x98765432, 0x09234567, 4294967295, 4294967295}; //fill extra with largest unsigned 32-bit
    UnsignedS1D unsignedWDataOrig(3, 4), smallerRUnsignedS1D(1, 1), largerRUnsignedS1D(6, 2), unsignedWDataLExp(unsignedLWExp), sameSizeRUnsignedS1D(3, 3);
    UnsignedS1D unsigned16WDataOrig(unsigned16WOrig), smallerR16UnsignedS1D(unsigned16WSmaller), largerR16UnsignedS1D(unsigned16WLarger), unsigned16WDataLExp(unsigned16WLExp), sameSizeR16UnsignedS1D(unsigned16WSameSize);
    UnsignedS1D unsigned8WDataOrig(unsigned8WOrig), smallerR8UnsignedS1D(unsigned8WSmaller), largerR8UnsignedS1D(unsigned8WLarger), unsigned8WDataLExp(unsigned8WLExp), sameSizeR8UnsignedS1D(unsigned8WSameSize);
    UnsignedS1D unsigned64WDataOrig(unsigned64WOrig), smallerR64UnsignedS1D(unsigned64WSmaller), largerR64UnsignedS1D(unsigned64WLarger), unsigned64WDataLExp(unsigned64WLExp), sameSizeR64UnsignedS1D(unsigned64WSameSize);
    IntS1D emptyUserData;
    IntS1D intWDataLarge(1000000);
    srand(1234);
    for (int idx(0), len(intWDataLarge.GetSize()); idx < len; ++idx) {
        intWDataLarge[idx] = rand();
    }

    std::vector<ReadWriteSimpleTest> tests = {
        {DATABUFF_DOUBLE_DATA, "FloatS1D User Data is smaller than data written and read from DATABUFF.Read(). User Data size must be increased", "MyBufFloat", floatWDataOrig, smallerRFloatS1D, floatWDataOrig},
        {DATABUFF_DOUBLE_DATA, "FloatS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with UTL_FAIL_VALUE", "MyBufFloat", floatWDataOrig, largerRFloatS1D, floatWDataLExp},
        {DATABUFF_DOUBLE_DATA, "FloatS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufFloat", floatWDataOrig, sameSizeRFloatS1D, floatWDataOrig},
        {DATABUFF_INT_32_DATA, "IntS1D User Data is smaller than data written and read from DATABUFF.Read().", "MyBufInt32", intWDataOrig, smallerRIntS1D, intWDataOrig},
        {DATABUFF_INT_32_DATA, "IntS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with -1", "MyBufInt32", intWDataOrig, largerRIntS1D, intWDataLExp},
        {DATABUFF_INT_32_DATA, "IntS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufInt32", intWDataOrig, sameSizeRIntS1D, intWDataOrig},
        {DATABUFF_INT_32_DATA, "IntS1D Written Data is Large.", "MyBufInt32", intWDataLarge, emptyUserData, intWDataLarge},
        {DATABUFF_INT_16_DATA, "IntS1D User Data is smaller than data written and read from DATABUFF.Read().", "MyBufInt16", int16WDataOrig, smallerR16IntS1D, int16WDataOrig},
        {DATABUFF_INT_16_DATA, "IntS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with -1", "MyBufInt16", int16WDataOrig, largerR16IntS1D, int16WDataLExp},
        {DATABUFF_INT_16_DATA, "IntS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufInt16", int16WDataOrig, sameSizeR16IntS1D, int16WDataOrig},
        {DATABUFF_INT_8_DATA, "IntS1D User Data is smaller than data written and read from DATABUFF.Read().", "MyBufInt8", int8WDataOrig, smallerR8IntS1D, int8WDataOrig},
        {DATABUFF_INT_8_DATA, "IntS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with -1", "MyBufInt8", int8WDataOrig, largerR8IntS1D, int8WDataLExp},
        {DATABUFF_INT_8_DATA, "IntS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufInt8", int8WDataOrig, sameSizeR8IntS1D, int8WDataOrig},
        {DATABUFF_INT_64_DATA, "IntS1D User Data is smaller than data written and read from DATABUFF.Read().", "MyBufInt64", int64WDataOrig, smallerR64IntS1D, int64WDataOrig},
        {DATABUFF_INT_64_DATA, "IntS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with -1", "MyBufInt64", int64WDataOrig, largerR64IntS1D, int64WDataLExp},
        {DATABUFF_INT_64_DATA, "IntS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufInt64", int64WDataOrig, sameSizeR64IntS1D, int64WDataOrig},
        {DATABUFF_UNSIGNED_32_DATA, "UnsignedS1D User Data is smaller than data written and read from DATABUFF.Read().", "MyBufUnsigned32", unsignedWDataOrig, smallerRUnsignedS1D, unsignedWDataOrig},
        {DATABUFF_UNSIGNED_32_DATA, "UnsignedS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with 4294967295", "MyBufUnsigned32", unsignedWDataOrig, largerRUnsignedS1D, unsignedWDataLExp},
        {DATABUFF_UNSIGNED_32_DATA, "UnsignedS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufUnsigned32", unsignedWDataOrig, sameSizeRUnsignedS1D, unsignedWDataOrig},
        {DATABUFF_UNSIGNED_16_DATA, "UnsignedS1D User Data is smaller than data written and read from DATABUFF.Read().", "MyBufUnsigned16", unsigned16WDataOrig, smallerR16UnsignedS1D, unsigned16WDataOrig},
        {DATABUFF_UNSIGNED_16_DATA, "UnsignedS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with 4294967295", "MyBufUnsigned16", unsigned16WDataOrig, largerR16UnsignedS1D, unsigned16WDataLExp},
        {DATABUFF_UNSIGNED_16_DATA, "UnsignedS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufUnsigned16", unsigned16WDataOrig, sameSizeR16UnsignedS1D, unsigned16WDataOrig},
        {DATABUFF_UNSIGNED_8_DATA, "UnsignedS1D User Data is smaller than data written and read from DATABUFF.Read().", "MyBufUnsigned8", unsigned8WDataOrig, smallerR8UnsignedS1D, unsigned8WDataOrig},
        {DATABUFF_UNSIGNED_8_DATA, "UnsignedS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with 4294967295", "MyBufUnsigned8", unsigned8WDataOrig, largerR8UnsignedS1D, unsigned8WDataLExp},
        {DATABUFF_UNSIGNED_8_DATA, "UnsignedS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufUnsigned8", unsigned8WDataOrig, sameSizeR8UnsignedS1D, unsigned8WDataOrig},
        {DATABUFF_UNSIGNED_64_DATA, "UnsignedS1D User Data is smaller than data written and read from DATABUFF.Read().", "MyBufUnsigned64", unsigned64WDataOrig, smallerR64UnsignedS1D, unsigned64WDataOrig},
        {DATABUFF_UNSIGNED_64_DATA, "UnsignedS1D User Data is larger than data written and read from DATABUFF.Read(). Do not change User Data size, fill extra with 4294967295", "MyBufUnsigned64", unsigned64WDataOrig, largerR64UnsignedS1D, unsigned64WDataLExp},
        {DATABUFF_UNSIGNED_64_DATA, "UnsignedS1D User Data is same size as data written and read from DATABUFF.Read().", "MyBufUnsigned64", unsigned64WDataOrig, sameSizeR64UnsignedS1D, unsigned64WDataOrig},
    };

    int idx(0), len(tests.size());
    for (auto const &test : tests) {
        if (verboseLevel() >= 3)
            std::cout << "Subtest " << (++idx) << " of " << len << ":  " << test.title << std::endl;
        VERBOSE(DATABUFF.Create(test.BufName, test.dtype));
        switch (test.dtype) {
        default: break; //should never be here. DATABUFF_NON_DATA already tested in above simple test case where type is not specified in DATABUFF.Create()
        case DATABUFF_INT_32_DATA:
        case DATABUFF_INT_16_DATA:
        case DATABUFF_INT_8_DATA:
        case DATABUFF_INT_64_DATA: {
            IntS1D const &wData(static_cast<IntS1D const &>(test.wData));
            DATABUFF.Write(test.BufName, wData);
            IntS1D &rData(static_cast<IntS1D &>(test.rData));
            DATABUFF.Read(test.BufName, rData);
            IntS1D const &expData(static_cast<IntS1D const &>(test.expData));
            VERBOSE_CHECK_EQUAL(expData, rData);
            DATABUFF.Delete(test.BufName);
            break;
        }
        case DATABUFF_UNSIGNED_32_DATA:
        case DATABUFF_UNSIGNED_16_DATA:
        case DATABUFF_UNSIGNED_8_DATA:
        case DATABUFF_UNSIGNED_64_DATA: {
            UnsignedS1D const &wData(static_cast<UnsignedS1D const &>(test.wData));
            DATABUFF.Write(test.BufName, wData);
            UnsignedS1D &rData(static_cast<UnsignedS1D &>(test.rData));
            DATABUFF.Read(test.BufName, rData);
            UnsignedS1D const &expData(static_cast<UnsignedS1D const &>(test.expData));
            VERBOSE_CHECK_EQUAL(expData, rData);
            DATABUFF.Delete(test.BufName);
            break;
        }
        case DATABUFF_DOUBLE_DATA:
            FloatS1D const &wData(static_cast<FloatS1D const &>(test.wData));
            DATABUFF.Write(test.BufName, wData);
            FloatS1D &rData(static_cast<FloatS1D &>(test.rData));
            DATABUFF.Read(test.BufName, rData);
            FloatS1D const &expData(static_cast<FloatS1D const &>(test.expData));
            VERBOSE_CHECK_EQUAL(expData, rData);
            DATABUFF.Delete(test.BufName);
            break;
        }
    }

    subTestHeader("DATABUFF.Read(),Write() to Previously Nonexistent Buffer. New buffer is automatically created");
    FloatS1D emptyWFloatS1D;
    FloatS1D emptyRFloatS1D;
    DATABUFF.Write("PrevNonExistentBuffer", emptyWFloatS1D);
    DATABUFF.Read("PrevNonExistentBuffer", emptyRFloatS1D);
    VERBOSE_CHECK_EQUAL(emptyWFloatS1D, emptyRFloatS1D);
    FloatS1D unsignedWData(1, 2.3);
    DATABUFF.Write("PrevNonExistentBuffer1", unsignedWData);
    FloatS1D unsignedRData;
    DATABUFF.Read("PrevNonExistentBuffer1", unsignedRData);
    VERBOSE_CHECK_EQUAL(unsignedRData, unsignedWData);
    FloatS1D floatRData(2, 3.0);
    NEGATIVE(DATABUFF.Read("PrevNonExistentBuffer2", floatRData)); //PrevNonExistentBuffer2 has type NON_DATA, so it cannot be written into FloatS1D
    DATABUFF.Delete("PrevNonExistentBuffer");
    DATABUFF.Delete("PrevNonExistentBuffer1");
    DATABUFF.Delete("PrevNonExistentBuffer2");

    subTestHeader("DATABUFF.Write() and DATABUFF.Read(): Data initialized to UTL_VOID Negative:");
    FloatS1D emptyFloatS1D, floatDataR(UTL_VOID);
    IntS1D emptyIntS1D, intDataR;
    UnsignedS1D emptyUnsignedS1D, unsignedDataR;
    DATABUFF.Create("BufNameF");
    DATABUFF.Write("BufNameF", FloatS1D(UTL_VOID));
    NEGATIVE(DATABUFF.Read("BufNameF", floatDataR)); //This is an error because data type is still NON_DATA
    DATABUFF.Write("BufNameI", IntS1D(UTL_VOID));
    NEGATIVE(DATABUFF.Read("BufNameI", intDataR));
    DATABUFF.Write("BufNameU", UnsignedS1D(UTL_VOID));
    NEGATIVE(DATABUFF.Read("BufNameU", unsignedDataR));
    DATABUFF.Delete("BufNameF");
    DATABUFF.Delete("BufNameI");
    DATABUFF.Delete("BufNameU");

    subTestHeader("DATABUFF.Write() after DATABUFF.ReleaseStorage()");
    DATABUFF.Create("BufName");
    DATABUFF.Write("BufName", FloatS1D(2, 2.0));
    DATABUFF.ReleaseStorage("BufName");
    DATABUFF.Write("BufName", FloatS1D(3, 2.0));
    FloatS1D floatAfterReleaseStg;
    DATABUFF.Read("BufName", floatAfterReleaseStg);
    VERBOSE_CHECK_EQUAL(FloatS1D(3, 2.0), floatAfterReleaseStg);

    subTestHeader("DATABUFF.Read() after DATABUFF.ReleaseStorage()");
    DATABUFF.ReleaseStorage("BufName"); //releasing storage from BufName written in previous subtest
    DATABUFF.Read("BufName", floatAfterReleaseStg);
    FloatS1D floatUTLFAILExp(3, UTL_FAIL_VALUE);
    VERBOSE_CHECK_EQUAL(floatUTLFAILExp, floatAfterReleaseStg);
    DATABUFF.Delete("BufName"); //need to delete to avoid messing up GetNames test

    subTestHeader("DATABUFF.Write() after DATABUFF.Delete()");
    DATABUFF.Write("BufName", IntS1D(2, 1));
    DATABUFF.Delete("BufName");
    DATABUFF.Write("BufName", IntS1D(3, 2));
    IntS1D intAfterDeleteW;
    NEGATIVE(DATABUFF.Read("BufName", intAfterDeleteW)); //after deleting, BufName has type NON_DATA which cannot be written into IntS1D

    subTestHeader("DATABUFF.Read() after DATABUFF.Delete()");
    DATABUFF.Write("BufName", IntS1D(1, 1));
    DATABUFF.Delete("BufName");
    IntS1D intAfterDelete;
    DATABUFF.Read("BufName", intAfterDelete);
    VERBOSE_CHECK_EQUAL(IntS1D(), intAfterDelete);
    DATABUFF.Delete("BufName"); //need to delete to avoid messing up GetNames test

    //TODO add test for Write/Read timing.  Write to buffer 2x and Read to buffer 2x.  Is the second time faster?
}

namespace {
    enum WType {IntType, FloatType, UnsignedType, NonType};
    typedef std::vector<std::string> StringList;
    struct ReleaseStorageTest {
        DatabuffDataTypeS dtype;
        std::string title;
        StringS BufName;
        BasicVar const &wData0;
        BasicVar const &wData;
        StringList errExp;
    };

    DATABUFF_DATATYPE primitiveType(DATABUFF_DATATYPE dataType) {
    switch (dataType) {
    case DATABUFF_INT_64_DATA:
    case DATABUFF_INT_16_DATA:
    case DATABUFF_INT_8_DATA:
      dataType = DATABUFF_INT_32_DATA;
      break;
    case DATABUFF_UNSIGNED_64_DATA:
    case DATABUFF_UNSIGNED_16_DATA:
    case DATABUFF_UNSIGNED_8_DATA:
      dataType = DATABUFF_UNSIGNED_32_DATA;
      break;
    default: break;
    }
    return dataType;
    }

}
TEST(ReleaseStorageReadWriteDetail)
{
    //To fully test ReleaseStorage (e.g. Write after ReleaseStorage), we also end up testing Read/Write fully so there is no need for a separate test
    PrintTestName(IsTestReleaseStorageReadWriteDetail);
    subTestHeader("DATABUFF.ReleaseStorage(): Invalid buffer names does nothing and does not crash");
    VERBOSE(DATABUFF.ReleaseStorage(""));
    VERBOSE(DATABUFF.ReleaseStorage(UTL_VOID));
    VERBOSE(DATABUFF.ReleaseStorage("NonexistentBuffer"));

    subTestHeader("DATABUFF.ReleaseStorage(): Empty buffer does nothing and does not crash");
    VERBOSE(DATABUFF.Create("EmptyBuff2"));
    VERBOSE(DATABUFF.ReleaseStorage("EmptyBuff2")); //releases storage but does not delete name
    VERBOSE(DATABUFF.Create("EmptyBuffFloat2", DATABUFF_DOUBLE_DATA));
    VERBOSE(DATABUFF.ReleaseStorage("EmptyBuffFloat2")); //releases storage but does not delete name

    subTestHeader("DATABUFF.ReleaseStorage(): Write to buffer, then release storage");
    VERBOSE(DATABUFF.Create("BufWithDataInt"));
    IntS1D intData(2, 1);
    VERBOSE(DATABUFF.Write("BufWithDataInt", intData));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithDataInt"));

    subTestHeader("DATABUFF.ReleaseStorage(): Write to same buffer again then release storage");
    IntS1D intDataNew(3, 3);
    VERBOSE(DATABUFF.Write("BufWithDataInt", intDataNew));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithDataInt"));

    subTestHeader("DATABUFF.ReleaseStorage(): Attempt to read from buffer after DATABUFF.ReleaseStorage()");
    IntS1D emptyIntRData, emptyIntS1D;
    VERBOSE(DATABUFF.Read("BufWithDataInt", emptyIntRData));
    VERBOSE_CHECK_EQUAL(emptyIntS1D, emptyIntRData); //do not change user's empty IntS1D

    IntS1D voidIntRData(UTL_VOID);
    VERBOSE(DATABUFF.Read("BufWithDataInt", voidIntRData));
    VERBOSE_CHECK_EQUAL(UTL_VOID, voidIntRData); //do not change user's IntS1D init to UTL_VOID

    IntS1D userIntData(2, -2);
    VERBOSE(DATABUFF.Read("BufWithDataInt", userIntData));
    VERBOSE_CHECK_EQUAL(IntS1D(2,-1), userIntData); //do not resize user data but fill with invalid value

    FloatS1D userFloatData(3, 3.33);
    UnsignedS1D userUnsignedData(4, 2);
    NEGATIVE(DATABUFF.Read("BufWithDataInt", userFloatData)); //even though we called ReleaseStorage, BufWithDataInt is still I32 type and cannot be read into FloatS1D or UnsignedS1D
    NEGATIVE(DATABUFF.Read("BufWithDataInt", userUnsignedData));

    VERBOSE(DATABUFF.Write("BufWithDataFloat", FloatS1D(2, 2.22)));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithDataFloat"));
    FloatS1D emptyFloatRData, emptyFloatS1D;
    VERBOSE(DATABUFF.Read("BufWithDataFloat", emptyFloatRData));
    VERBOSE_CHECK_EQUAL(emptyFloatS1D, emptyFloatRData); //do not change user's empty FloatS1D
    
    FloatS1D voidFloatRData(UTL_VOID);
    VERBOSE(DATABUFF.Read("BufWithDataFloat", voidFloatRData));
    VERBOSE_CHECK_EQUAL(UTL_VOID, voidFloatRData); //do not change user's FloatS1D init to UTL_VOID

    VERBOSE(DATABUFF.Read("BufWithDataFloat", userFloatData));
    VERBOSE_CHECK_EQUAL(FloatS1D(3, UTL_FAIL_VALUE), userFloatData); //do not resize user data but fill with invalid value

    NEGATIVE(DATABUFF.Read("BufWithDataFloat", userIntData));
    NEGATIVE(DATABUFF.Read("BufWithDataFloat", userUnsignedData));

    VERBOSE(DATABUFF.Write("BufWithDataUnsigned", UnsignedS1D(2, 2)));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithDataUnsigned"));

    UnsignedS1D emptyUnsignedRData, emptyUnsignedS1D;
    VERBOSE(DATABUFF.Read("BufWithDataUnsigned", emptyUnsignedRData));
    VERBOSE_CHECK_EQUAL(emptyUnsignedS1D, emptyUnsignedRData); //do not change user's empty UnsignedS1D
    
    UnsignedS1D voidUnsignedRData(UTL_VOID);
    VERBOSE(DATABUFF.Read("BufWithDataUnsigned", voidUnsignedRData));
    VERBOSE_CHECK_EQUAL(UTL_VOID, voidUnsignedRData); //do not change user's FloatS1D init to UTL_VOID

    VERBOSE(DATABUFF.Read("BufWithDataUnsigned", userUnsignedData));
    VERBOSE_CHECK_EQUAL(UnsignedS1D(4, 4294967295), userUnsignedData); //do not resize user data but fill with invalid value

    NEGATIVE(DATABUFF.Read("BufWithDataUnsigned", userIntData));
    NEGATIVE(DATABUFF.Read("BufWithDataUnsigned", userFloatData));

    subTestHeader("DATABUFF.ReleaseStorage(): Negative: Attempt to read from buffer after DATABUFF.ReleaseStorage() with type NON_DATA");
    VERBOSE(DATABUFF.Create("BufWithNonData"));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithNonData"));
    NEGATIVE(DATABUFF.Read("BufWithNonData", userIntData));
    NEGATIVE(DATABUFF.Read("BufWithNonData", userFloatData));
    NEGATIVE(DATABUFF.Read("BufWithNonData", userUnsignedData));

    DATABUFF.Delete("BufWithDataInt"); //delete all buffs to avoid messing up GetNames test
    DATABUFF.Delete("BufWithDataFloat");
    DATABUFF.Delete("BufWithDataUnsigned");
    DATABUFF.Delete("BufWithNonData");

    subTestHeader("DATABUFF.Write(), DATABUFF.ReleaseStorage(), then DATABUFF.Write()/Read() Again to Verify Data. Negative Tests for Writing Invalid Types after ReleaseStorage");
    int int16Data[] = {0x4321, 0x9876, 0x0123, 0x5678};
    IntS1D iwS1DEmpty, iwS1D1(1,1), iwS1D2(3,-2), iwS1D3(2, 0x87654321), iwS1D4(4, 0x87654321), iwS1D16(int16Data);
    FloatS1D fwS1D1(2, 2.0);
    UnsignedS1D uwS1D1(4, 3);

    std::vector<ReleaseStorageTest> tests = {
        {        DATABUFF_NON_DATA, "Create buff with type NON_DATA, ReleaseStorage, Write Int and Verify",   "BufWithNonData", UTL_VOID, iwS1D1},
        {     DATABUFF_INT_32_DATA, "Create buff with type I32_DATA, Write, ReleaseStorage, Write Same Data", "BufWithDataInt32", iwS1D2, iwS1D2, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType DOUBLE_DATA for Namedbuffer \"BufWithDataInt32\" because it was already set to INT_32_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const UnsignedS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType UNSIGNED_32_DATA for Namedbuffer \"BufWithDataInt32\" because it was already set to INT_32_DATA"
        }},
        {     DATABUFF_INT_32_DATA, "Create buff with type I32_DATA, Write Empty, ReleaseStorage, Write Data", "BufWithDataInt32", iwS1DEmpty, iwS1D2},
        {     DATABUFF_INT_32_DATA, "Create buff with type I32_DATA, Write, ReleaseStorage, Write New Data", "BufWithDataInt32", iwS1D1, iwS1D2},
        {     DATABUFF_INT_16_DATA, "Create buff with type I16_DATA, ReleaseStorage, Write Same Data", "BufWithDataInt16", iwS1D3, iwS1D3, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType DOUBLE_DATA for Namedbuffer \"BufWithDataInt16\" because it was already set to INT_16_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const UnsignedS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType UNSIGNED_32_DATA for Namedbuffer \"BufWithDataInt16\" because it was already set to INT_16_DATA"
        }},
        {     DATABUFF_INT_16_DATA, "Create buff with type I16_DATA, Write, ReleaseStorage, Write New Data", "BufWithDataInt16", iwS1D3, iwS1D16},
        {      DATABUFF_INT_8_DATA,  "Create buff with type I8_DATA, ReleaseStorage, Write Int and Check",  "BufWithDataInt8", iwS1D3, iwS1D3, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType DOUBLE_DATA for Namedbuffer \"BufWithDataInt8\" because it was already set to INT_8_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const UnsignedS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType UNSIGNED_32_DATA for Namedbuffer \"BufWithDataInt8\" because it was already set to INT_8_DATA"
        }},
        {     DATABUFF_INT_64_DATA, "Create buff with type I64_DATA, ReleaseStorage, Write Int and Check", "BufWithDataInt64", iwS1D4, iwS1D4, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType DOUBLE_DATA for Namedbuffer \"BufWithDataInt64\" because it was already set to INT_64_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const UnsignedS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType UNSIGNED_32_DATA for Namedbuffer \"BufWithDataInt64\" because it was already set to INT_64_DATA"
        }},
        {     DATABUFF_DOUBLE_DATA, "Create buff with type DBL_DATA, ReleaseStorage, Write Float and Check. Negative Test for Writing other types", "BufWithDataFloat", fwS1D1, fwS1D1, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const IntS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType INT_32_DATA for Namedbuffer \"BufWithDataFloat\" because it was already set to DOUBLE_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const UnsignedS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType UNSIGNED_32_DATA for Namedbuffer \"BufWithDataFloat\" because it was already set to DOUBLE_DATA"
        }},
        {DATABUFF_UNSIGNED_32_DATA, "Create buff with type U32_DATA, ReleaseStorage, Write Unsigned and Check. Negative Test for Writing other types", "BufWithDataU32", uwS1D1, uwS1D1, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const IntS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType INT_32_DATA for Namedbuffer \"BufWithDataUnsigned\" because it was already set to UNSIGNED_32_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType DOUBLE_DATA for Namedbuffer \"BufWithDataUnsigned\" because it was already set to UNSIGNED_32_DATA"
        }},
        {DATABUFF_UNSIGNED_16_DATA, "Create buff with type U16_DATA, ReleaseStorage, Write Unsigned and Check. Negative Test for Writing other types", "BufWithDataU16", uwS1D1, uwS1D1, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const IntS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType INT_32_DATA for Namedbuffer \"BufWithDataUnsigned16\" because it was already set to UNSIGNED_16_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType DOUBLE_DATA for Namedbuffer \"BufWithDataUnsigned16\" because it was already set to UNSIGNED_16_DATA"
        }},
        {DATABUFF_UNSIGNED_8_DATA, "Create buff with type U8_DATA, ReleaseStorage, Write Unsigned and Check. Negative Test for Writing other types", "BufWithDataU8", uwS1D1, uwS1D1, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const IntS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType INT_32_DATA for Namedbuffer \"BufWithDataUnsigned8\" because it was already set to UNSIGNED_8_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType DOUBLE_DATA for Namedbuffer \"BufWithDataUnsigned8\" because it was already set to UNSIGNED_8_DATA"
        }},
        {DATABUFF_UNSIGNED_64_DATA, "Create buff with type U64_DATA, ReleaseStorage, Write Unsigned and Check. Negative Test for Writing other types", "BufWithDataU64", uwS1D1, uwS1D1, {
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const IntS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType INT_32_DATA for Namedbuffer \"BufWithDataUnsigned64\" because it was already set to UNSIGNED_64_DATA",
            "ERROR (ValueSyntax): void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): setDataType(): NamedBuffer DataType already set.\nCannot set DataType DOUBLE_DATA for Namedbuffer \"BufWithDataUnsigned64\" because it was already set to UNSIGNED_64_DATA"
        }},
    };

    int idx(0), len(tests.size());
    for (auto const &test : tests) {
        if (verboseLevel() >= 3)
            std::cout << "Subtest " << (++idx) << " of " << len << ":  " << test.title << std::endl;
        if (test.dtype == DATABUFF_NON_DATA) {
            VERBOSE(DATABUFF.Create(test.BufName)); //test default behavior with DATABUFF_NON_DATA
        }
        else {
            VERBOSE(DATABUFF.Create(test.BufName, test.dtype));
        }
        DATABUFF_DATATYPE primType(primitiveType(test.dtype));
        switch (primType) {
        default: break;
        case DATABUFF_NON_DATA: //fall through here because after release storage on NON_DATA we can write any type. Choosing to write INT_32 here
        case DATABUFF_INT_32_DATA: {
            IntS1D const &wData0(static_cast<IntS1D const &>(test.wData0));
            VERBOSE(DATABUFF.Write(test.BufName, wData0));
            VERBOSE(DATABUFF.ReleaseStorage(test.BufName));
            IntS1D const &wData(static_cast<IntS1D const &>(test.wData));
            VERBOSE(DATABUFF.Write(test.BufName, wData));
            IntS1D rData;
            VERBOSE(DATABUFF.Read(test.BufName, rData));
            VERBOSE_CHECK_EQUAL(wData, rData);
            int edx(-1), esize(test.errExp.size());
            if (esize) {
                std::string errExp((++edx >= esize) ? "" : test.errExp[edx]);
                CHECK_NEGATIVE(DATABUFF.Write(test.BufName, FloatS1D()), errExp);
                errExp = (++edx >= esize) ? "" : test.errExp[edx];
                CHECK_NEGATIVE(DATABUFF.Write(test.BufName, UnsignedS1D()), errExp);
           }
            break;
        }
        case DATABUFF_DOUBLE_DATA: {
            FloatS1D const &wData0(static_cast<FloatS1D const &>(test.wData0));
            VERBOSE(DATABUFF.Write(test.BufName, wData0));
            VERBOSE(DATABUFF.ReleaseStorage(test.BufName));
            FloatS1D const &wData(static_cast<FloatS1D const &>(test.wData));
            VERBOSE(DATABUFF.Write(test.BufName, wData));
            FloatS1D rData;
            VERBOSE(DATABUFF.Read(test.BufName, rData));
            VERBOSE_CHECK_EQUAL(wData, rData);
            break;
        }
        case DATABUFF_UNSIGNED_32_DATA: {
            UnsignedS1D const &wData0(static_cast<UnsignedS1D const &>(test.wData0));
            VERBOSE(DATABUFF.Write(test.BufName, wData0));
            VERBOSE(DATABUFF.ReleaseStorage(test.BufName));
            UnsignedS1D const &wData(static_cast<UnsignedS1D const &>(test.wData));
            VERBOSE(DATABUFF.Write(test.BufName, wData));
            UnsignedS1D rData;
            VERBOSE(DATABUFF.Read(test.BufName, rData));
            VERBOSE_CHECK_EQUAL(wData, rData);
            break;
        }
        }
        VERBOSE(DATABUFF.Delete(test.BufName));
    }
    
    subTestHeader("DATABUFF.ReleaseStorage() called after DATABUFF.Delete()");
    UnsignedS1D unsignedData(4, 4);
    VERBOSE(DATABUFF.Write("BufWithDataU", unsignedData));
    VERBOSE(DATABUFF.Delete("BufWithDataU"));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithDataU"));

    subTestHeader("DATABUFF.ReleaseStorage() called before DATABUFF.Delete()");
    FloatS1D floatData(3, 3.33);
    VERBOSE(DATABUFF.Write("BufWithDataF", floatData));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithDataF"));
    VERBOSE(DATABUFF.Delete("BufWithDataF"));

    subTestHeader("DATABUFF.ReleaseStorage() called twice before DATABUFF.Delete()");
    VERBOSE(DATABUFF.Write("BufWithDataF", floatData));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithDataF"));
    VERBOSE(DATABUFF.ReleaseStorage("BufWithDataF"));
    VERBOSE(DATABUFF.Delete("BufWithData"));
    VERBOSE(DATABUFF.Delete("BufWithDataU"));
    VERBOSE(DATABUFF.Delete("BufWithDataF"));

    VERBOSE(DATABUFF.Delete("EmptyBuff2")); //so it does not disturb DATABUFF.GetNames() test
    VERBOSE(DATABUFF.Delete("EmptyBuffFloat2")); //so it does not disturb DATABUFF.GetNames() test
    VERBOSE(DATABUFF.Delete("NonexistentBuffer")); //so it does not disturb DATABUFF.GetNames() test
}

TEST(ReenableExecution)
{
    PrintTestName(IsTestReenableExecution);

    subTestHeader("DATABUFF.ReenableExecution() called after Write/Read. Read again and Write again");
    VERBOSE(DATABUFF.Create("BufInt"));
    int intWArray[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    IntS1D intWData(intWArray);
    VERBOSE(DATABUFF.Write("BufInt", intWData));
    IntS1D intRData;
    VERBOSE(DATABUFF.Read("BufInt", intRData));
    VERBOSE_CHECK_EQUAL(intWData, intRData);
    VERBOSE_CHECK_EQUAL(true, DATABUFF.IsDataComplete("BufInt"));
    VERBOSE(DATABUFF.ReenableExecution("BufInt"));
    VERBOSE_CHECK_EQUAL(false, DATABUFF.IsDataComplete("BufInt"));
    IntS1D intRData2;
    VERBOSE(DATABUFF.Read("BufInt", intRData2));
    VERBOSE_CHECK_EQUAL(intWData, intRData2);
    int intWArray2[] = {-1, -2, -3, -4};
    IntS1D intWData2(intWArray2);
    VERBOSE(DATABUFF.Write("BufInt", intWData2));
    VERBOSE(DATABUFF.Read("BufInt", intRData2));
    int intRArrayExp[] = {-1, -2, -3, -4, -1, -1, -1, -1, -1, -1};
    IntS1D intRDataExp(intRArrayExp);
    VERBOSE_CHECK_EQUAL(intRArrayExp, intRData2);
    VERBOSE(DATABUFF.Delete("BufInt"));

    subTestHeader("DATABUFF.ReenableExecution() with invalid BufName and nonexistent buffer");
    VERBOSE(DATABUFF.ReenableExecution(""));
    VERBOSE(DATABUFF.ReenableExecution(UTL_VOID));
    VERBOSE(DATABUFF.ReenableExecution("NonExistentBuffer"));
    VERBOSE(DATABUFF.Delete("NonExistentBuffer")); //need to delete or it will disturb GetNames test

    subTestHeader("DATABUFF.ReenableExecution() called twice");
    VERBOSE(DATABUFF.Create("BufFloat"));
    VERBOSE(DATABUFF.Write("BufFloat", FloatS1D(2, 3.3)));
    VERBOSE(DATABUFF.ReenableExecution("BufFloat"));
    VERBOSE(DATABUFF.ReenableExecution("BufFloat"));
    VERBOSE(DATABUFF.Delete("BufFloat"));
}

TEST(GetNames)
{
    PrintTestName(IsTestGetNames);

    subTestHeader("DATABUFF.GetNames(): Empty");
    VERBOSE_CHECK_EQUAL(StringS1D(), DATABUFF.GetNames(true));

    subTestHeader("DATABUFF.GetNames(): 1 Buffer Name, All=true (All buffers in context and not in context)");
    DATABUFF.Create("Buff1");
    VERBOSE_CHECK_EQUAL(StringS1D(1, "Buff1"), DATABUFF.GetNames(true));

    subTestHeader("DATABUFF.GetNames(): 1 Buffer Name, All=false (No buffers in context)");
    VERBOSE_CHECK_EQUAL(StringS1D(), DATABUFF.GetNames());

    subTestHeader("DATABUFF.GetNames(): 2 Buffer Names, All=true");
    DATABUFF.Create("Buff2");
    StringS1D buffNames2Exp(2);
    buffNames2Exp[0] = "Buff1";
    buffNames2Exp[1] = "Buff2";
    VERBOSE_CHECK_EQUAL(buffNames2Exp, DATABUFF.GetNames(true));

    subTestHeader("DATABUFF.GetNames(): 2 Buffer Names, All=false (Buff2 in context, Buff1 not in context)");
    UnsignedS1D dataUnsignedW(2, 5);
    DATABUFF.Write("Buff2", dataUnsignedW);
    StringS1D buffNames2Only(1, "Buff2");
    VERBOSE_CHECK_EQUAL(buffNames2Only, DATABUFF.GetNames(false));

    //TODO add loop to test more than 2 buffers
}

TEST(Attribute)
{
    PrintTestName(IsTestAttribute);
    subTestHeader("DATABUFF.SetAttribute() Negative");
    NEGATIVE(DATABUFF.SetAttribute("", UTL_VOID, UTL_VOID));
    NEGATIVE(DATABUFF.SetAttribute("", "AtName", UTL_VOID));
    NEGATIVE(DATABUFF.SetAttribute("", UTL_VOID, "AtVal"));
    NEGATIVE(DATABUFF.SetAttribute("", "AtName", "AtVal"));
    NEGATIVE(DATABUFF.SetAttribute(UTL_VOID, UTL_VOID, UTL_VOID));
    NEGATIVE(DATABUFF.SetAttribute(UTL_VOID, "AtName", UTL_VOID));
    NEGATIVE(DATABUFF.SetAttribute(UTL_VOID, UTL_VOID, "AtVal"));
    NEGATIVE(DATABUFF.SetAttribute(UTL_VOID, "AtName", "AtVal"));

    subTestHeader("DATABUFF.GetAttribute() Negative");
    NEGATIVE(DATABUFF.GetAttribute("", UTL_VOID));
    NEGATIVE(DATABUFF.GetAttribute("", "AtName"));
    NEGATIVE(DATABUFF.GetAttribute(UTL_VOID, UTL_VOID));
    NEGATIVE(DATABUFF.GetAttribute(UTL_VOID, "AtName"));

    subTestHeader("DATABUFF.GetAttribute() for Nonexistent attribute name. Previously nonexistent buffer automatically created.");
    VERBOSE_CHECK_EQUAL("", DATABUFF.GetAttribute("NonexistentBuffA", "NonExistentAttr"));

    subTestHeader("DATABUFF.SetAttribute() and DATABUFF.GetAttribute(). Previously nonexistent buffer automatically created.");
    subTestHeader("DATABUFF.SetAttribute() and DATABUFF.GetAttribute(). UTL_VOID and empty string are allowed as attribute values but are treated the same.");
    DATABUFF.SetAttribute("MyBuf", UTL_VOID, "MyVal"); //UTL_VOID is a valid AttributeName

    VERBOSE_CHECK_EQUAL("MyVal", DATABUFF.GetAttribute("MyBuf", UTL_VOID));
    DATABUFF.SetAttribute("MyBuf", "", "MyVal2"); //Empty string is a valid AttributeName but is treated the same as UTL_VOID
    VERBOSE_CHECK_EQUAL("MyVal2", DATABUFF.GetAttribute("MyBuf", UTL_VOID));
    VERBOSE_CHECK_EQUAL("MyVal2", DATABUFF.GetAttribute("MyBuf", ""));

    DATABUFF.SetAttribute("MyBuf", "MyAt", UTL_VOID); //UTL_VOID is a valid AttributeValue but it is equivalent to empty string
    VERBOSE_CHECK_EQUAL("", DATABUFF.GetAttribute("MyBuf", "MyAt"));
    DATABUFF.SetAttribute("MyBuf", "MyAt", ""); //Empty string is a valid AttributeValue
    VERBOSE_CHECK_EQUAL("", DATABUFF.GetAttribute("MyBuf", "MyAt"));

    DATABUFF.SetAttribute("MyBuf", "MyAt", "MyVal");
    VERBOSE_CHECK_EQUAL("MyVal", DATABUFF.GetAttribute("MyBuf", "MyAt"));

    subTestHeader("Create buffer, DATABUFF.GetAttribute() for Nonexistent attribute name");
    DATABUFF.Create("BuffName");
    VERBOSE_CHECK_EQUAL("", DATABUFF.GetAttribute("BuffName", "NonExistentAttr"));

    subTestHeader("DATABUFF.SetAttribute() and DATABUFF.GetAttribute(): Set attribute for existing buffer.");
    DATABUFF.SetAttribute("BuffName", "AtName", "AtVal");
    VERBOSE_CHECK_EQUAL("AtVal", DATABUFF.GetAttribute("BuffName", "AtName"));
    DATABUFF.SetAttribute("BuffName", "AtName2", "AtVal2"); //set a second attribute for same buff name
    VERBOSE_CHECK_EQUAL("AtVal2", DATABUFF.GetAttribute("BuffName", "AtName2"));
    DATABUFF.SetAttribute("BuffName", "AtName2", "AtValOverwrite"); //overwrite attribute value for existing attr name
    VERBOSE_CHECK_EQUAL("AtValOverwrite", DATABUFF.GetAttribute("BuffName", "AtName2"));

    subTestHeader("DATABUFF.GetAttribute(): Nonexistent attribute name");
    VERBOSE_CHECK_EQUAL("", DATABUFF.GetAttribute("BuffName", "NonExistentAttr"));
}

TEST(ExecObject)
{
    PrintTestName(IsTestExecObject);
    subTestHeader("DATABUFF.AssignExecObject Negative");
    CHECK_NEGATIVE(DATABUFF.AssignExecObject(UTL_VOID, UTL_VOID, UTL_VOID), "ERROR (ValueSyntax): UTL_DATABUFFER.AssignExec: NamedBuffer not found\nName="); //all UTL_VOID
    CHECK_NEGATIVE(DATABUFF.AssignExecObject("NonexistentBuff", UTL_VOID, UTL_VOID), "ERROR: UTL_DATABUFFER.AssignExec: NamedBuffer not found"); //Nonexistent buff else all UTL_VOID
    CHECK_NEGATIVE(DATABUFF.AssignExecObject(UTL_VOID, "ExecObjName", UTL_VOID), "ERROR: UTL_DATABUFFER.AssignExec: ExecObject not found"); //ExecObjName else all UTL_VOID
    CHECK_NEGATIVE(DATABUFF.AssignExecObject(UTL_VOID, UTL_VOID, DATABUFF_GLOBAL), "ERROR: UTL_DATABUFFER.AssignExec: NamedBuffer not found"); //ExecMode else all UTL_VOID
    CHECK_NEGATIVE(DATABUFF.AssignExecObject(UTL_VOID, "ExecObjName", DATABUFF_GLOBAL), "ERROR: UTL_DATABUFFER.AssignExec: ExecObject not found"); //only BufName = UTL_VOID
    CHECK_NEGATIVE(DATABUFF.AssignExecObject("NonexistentBuff", UTL_VOID, DATABUFF_GLOBAL), "ERROR: UTL_DATABUFFER.AssignExec: NamedBuffer not found"); //only ExecObjName = UTL_VOID
    CHECK_NEGATIVE(DATABUFF.AssignExecObject("NonexistentBuff", "ExecObjName", UTL_VOID), "ERROR: UTL_DATABUFFER.AssignExec: ExecObject not found"); //only ExecMode UTL_VOID
    CHECK_NEGATIVE(DATABUFF.AssignExecObject("NonexistentBuff", "ExecObjName", DATABUFF_GLOBAL), "ERROR: UTL_DATABUFFER.AssignExec: ExecObject not found"); //NonexistentBuff, ExecObjName, Valid ExecMode
    //TODO do positive testing when GetAssignedExecObject is available
    //TODO Also cannot create BufferExec here to call AssignExecObject
}

TEST(GlobalControl)
{
    PrintTestName(IsTestGlobalControl);
    subTestHeader("DATABUFF.IsDataComplete()");
    DATABUFF.Create("BuffWithData");
    IntS1D intData(3, 2);
    DATABUFF.Write("BuffWithData", intData);
    VERBOSE_CHECK_EQUAL(true, DATABUFF.IsDataComplete("BuffWithData")); //after write, data is avail
    DATABUFF.Create("EmptyBuff");
    VERBOSE_CHECK_EQUAL(false, DATABUFF.IsDataComplete("EmptyBuff"));
    VERBOSE_CHECK_EQUAL(false, DATABUFF.IsDataComplete("NonexistentBuff2"));
    DATABUFF.Delete("NonexistentBuff2"); //chose different name than previous Nonexistent buff because delete only marks for deletion
    //TODO need to test when idriver fills in data in pin unit test

    subTestHeader("DATABUFF.GetDataType(): Nonexistent buffer and Empty buffer");
    VERBOSE_CHECK_EQUAL(DATABUFF_NON_DATA, DATABUFF.GetDataType("NonexistentBuff3"));
    DATABUFF.Delete("NonexistentBuff3");
    DATABUFF.Create("EmptyBuff");
    VERBOSE_CHECK_EQUAL(DATABUFF_NON_DATA, DATABUFF.GetDataType("EmptyBuff"));

    subTestHeader("DATABUFF.GetDataType(): Buffer with data");
    VERBOSE(DATABUFF.Write("BuffDataI", IntS1D(5,1)));
    VERBOSE_CHECK_EQUAL(DATABUFF_INT_32_DATA, DATABUFF.GetDataType("BuffDataI"));
    VERBOSE(DATABUFF.Write("BuffDataF", FloatS1D(3,1.5)));
    VERBOSE_CHECK_EQUAL(DATABUFF_DOUBLE_DATA, DATABUFF.GetDataType("BuffDataF"));
    DATABUFF.Write("BuffDataU", UnsignedS1D(4,2));
    VERBOSE_CHECK_EQUAL(DATABUFF_UNSIGNED_32_DATA, DATABUFF.GetDataType("BuffDataU"));

    DATABUFF.Create("BuffDataI16", DATABUFF_INT_16_DATA);
    VERBOSE_CHECK_EQUAL(DATABUFF_INT_16_DATA, DATABUFF.GetDataType("BuffDataI16"));
    DATABUFF.Create("BuffDataI8", DATABUFF_INT_8_DATA);
    VERBOSE_CHECK_EQUAL(DATABUFF_INT_8_DATA, DATABUFF.GetDataType("BuffDataI8"));
    DATABUFF.Create("BuffDataI64", DATABUFF_INT_64_DATA);
    VERBOSE_CHECK_EQUAL(DATABUFF_INT_64_DATA, DATABUFF.GetDataType("BuffDataI64"));
    DATABUFF.Create("BuffDataU16", DATABUFF_UNSIGNED_16_DATA);
    VERBOSE_CHECK_EQUAL(DATABUFF_UNSIGNED_16_DATA, DATABUFF.GetDataType("BuffDataU16"));
    DATABUFF.Create("BuffDataU8", DATABUFF_UNSIGNED_8_DATA);
    VERBOSE_CHECK_EQUAL(DATABUFF_UNSIGNED_8_DATA, DATABUFF.GetDataType("BuffDataU8"));
    DATABUFF.Create("BuffDataU64", DATABUFF_UNSIGNED_64_DATA);
    VERBOSE_CHECK_EQUAL(DATABUFF_UNSIGNED_64_DATA, DATABUFF.GetDataType("BuffDataU64"));

    subTestHeader("DATABUFF.GetDataSize() Simple");
    VERBOSE_CHECK_EQUAL(0, DATABUFF.GetDataSize("")); //empty string BufName
    VERBOSE_CHECK_EQUAL(0, DATABUFF.GetDataSize(UTL_VOID)); //UTL_VOID BufName
    VERBOSE_CHECK_EQUAL(0, DATABUFF.GetDataSize("NonexistentBuff")); //NonexistentBuff
    DATABUFF.Delete("NonexistentBuff");
    DATABUFF.Create("EmptyBuffer");
    VERBOSE_CHECK_EQUAL(0, DATABUFF.GetDataSize("EmptyBuffer")); //Empty buffer
    DATABUFF.Delete("EmptyBuffer");
    DATABUFF.Create("MyBuf");
    DATABUFF.Write("MyBuf", IntS1D(5,1));
    VERBOSE_CHECK_EQUAL(5, DATABUFF.GetDataSize("MyBuf"));
    IntS1D intDataNew(2, 2);
    DATABUFF.Write("MyBuf", intDataNew); //Overwrite data and check size again
    VERBOSE_CHECK_EQUAL(2, DATABUFF.GetDataSize("MyBuf"));
    DATABUFF.Delete("MyBuf");

    subTestHeader("DATABUFF.GetDataSize() With Packing");
    VERBOSE(DATABUFF.Create("Int16Buff", DATABUFF_INT_16_DATA));
    int int16W[] = {0x43214567, 0x28760923}; //pack data so there are two 16-bit ints in each 32-bit int
    IntS1D int16WData(int16W); //store in IntS1D
    VERBOSE(DATABUFF.Write("Int16Buff", int16WData));
    VERBOSE_CHECK_EQUAL(4, DATABUFF.GetDataSize("Int16Buff"));

    VERBOSE(DATABUFF.Create("Unsigned64Buff", DATABUFF_UNSIGNED_64_DATA));
    unsigned int unsigned64W[] = {0x87654321, 0x45678901, 0x98765432, 0x09234567}; //Two 64-bit unsigned packed as four 32-bit unsigned
    UnsignedS1D unsigned64WData(unsigned64W); //store in UnsignedS1D
    VERBOSE(DATABUFF.Write("Unsigned64Buff", unsigned64WData));
    VERBOSE_CHECK_EQUAL(2, DATABUFF.GetDataSize("Unsigned64Buff"));

    VERBOSE(DATABUFF.Create("Int8Buff", DATABUFF_INT_8_DATA));
    int int8W[] = {0x43459809}; //four 8-bit ints packed into one 32-bit int
    IntS1D int8WData(int8W);
    VERBOSE(DATABUFF.Write("Int8Buff", int8WData));
    VERBOSE_CHECK_EQUAL(4, DATABUFF.GetDataSize("Int8Buff"));

    subTestHeader("DATABUFF.GetPins()");
    NEGATIVE(DATABUFF.GetPins("InvalidBufName"));
    VERBOSE_CHECK_EQUAL(0, DATABUFF.GetPins().GetSize()); // TODO
    VERBOSE_CHECK_EQUAL(StringS1D(), DATABUFF.GetPins()); // TODO
    VERBOSE_CHECK_EQUAL(0, DATABUFF.GetPins("").GetSize()); // TODO
    VERBOSE_CHECK_EQUAL(StringS1D(), DATABUFF.GetPins("")); // TODO

    {
        subTestHeader("DATABUFF.WaitForData");
        VERBOSE(DATABUFF.Create("BuffWithData"));
        IntS1D intData(3, 2);
        VERBOSE(DATABUFF.Write("BuffWithData", intData));
        UnsignedS samples(DATABUFF.WaitForData("BuffWithData", 10.0));
        VERBOSE_CHECK_EQUAL(intData.GetSize(), samples);

        VERBOSE(DATABUFF.Write("BuffWithData", IntS1D(14, 4)));
        samples = DATABUFF.WaitForData("BuffWithData", 10.0, 4);
        VERBOSE_CHECK_EQUAL(14, samples);
    }
}
