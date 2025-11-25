/*************************************************************************\
* (c) Copyright 2019-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "../dspWdspDIGXsUT.h" // code shared by EUT and HUT
#include "cosmos/cap/area/CapArea.h" //to test NamedBuffer CAP Interface
#include "data_buffer/DataBuffer.h" // vobs/objects
#include "support_lib/data_buffer/namedBufferSupport.h" // vobs/objects

using namespace LTXC;
using namespace WDSP_UT;                  // For EUT/HUT shared helpers

namespace
{
  //----------------------------------------------------------------------------
  // File constants
  //----------------------------------------------------------------------------

  //----------------------------------------------------------------------------
  // Pins
  const UTL::PinM  Dig_OddA ("Dig_OddA"),  Dig_OddB ("Dig_OddB");
  const UTL::PinM  Dig_EvenA("Dig_EvenA"), Dig_EvenB("Dig_EvenB");
  const UTL::PinML Dig_Odd ("Dig_Odd"),    Dig_Even ("Dig_Even"), Dig_A("Dig_A"), Dig_B("Dig_B");
  const UTL::PinML allDigPins("Dig");

#ifdef DEBUG
  bool debugRun(getenv("WDSP_DATABUFF_DEBUG_FULLRUN") == 0);
#else
  bool debugRun(0);
#endif
  int const numSubTestCaptures(debugRun?3:20);  // Limit num loops for debug run for testtime

  template<typename T1MD>
  bool checkEqualPinM(PinM const &pin, T1MD const &expected, T1MD const &actual) {
    uint32_t numSamples(std::min(expected.GetSize(1), actual.GetSize(1)));
    uint32_t firstRecord = 0;
    uint32_t count = 0;
    bool pass(expected.GetSize(1) == actual.GetSize(1));
    
    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter str = ActiveSites.Begin(); !str.End() && pass; ++str) {
        SITE siteNo = str.GetValue();
        if (pin.GetChannelName(siteNo) != "") {
          for (uint32_t sampleNo = 0; sampleNo < numSamples && pass; ++sampleNo) {
             pass = (actual[siteNo][sampleNo] == expected[siteNo][sampleNo]);
             if (!pass && verboseLevel() < 5)
                 firstRecord = count;
             ++count;
          }
        }
    }
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5) {
        uint32_t pinColumnWidth = pinColumnWidthMax(pin);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pin);
        uint32_t maxCount = verboseCount() + firstRecord;
        count = 0; // reset count

        dprintf("   %-*s%5s %-*s%6s%14s%14s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "P/F");
        dprintf("   %-*s%5s %-*s%6s%14s%14s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-------------", "-------------", "---");

        for (SiteIter str = ActiveSites.Begin(); !str.End() && count < maxCount; ++str) {
            SITE siteNo = str.GetValue();

            if (pin.GetChannelName(siteNo) != "") {
                uint32_t sampleNo = 0;
                for (; sampleNo < numSamples && count < maxCount; ++sampleNo) {
                    // start to print from first fail if there is fail, or first pass if all pass
                    if (count >= firstRecord) {
                        bool result = actual[siteNo][sampleNo] == expected[siteNo][sampleNo];
                        dprintf("   %-*s%5d %-*s%6d%14d%14d%5s\n",
                                pinColumnWidth, (const char*) pin.GetName(), siteNo,
                                resourceColumnWidth, resourceName(pin, siteNo).c_str(),
                                sampleNo, actual[siteNo][sampleNo], expected[siteNo][sampleNo], passFail[result]);
                    }
                    ++count;
                }

                for (uint32_t sampleMax(actual.GetSize(1)); sampleNo < sampleMax && count < maxCount; ++sampleNo) {
                    if (count >= firstRecord)
                      dprintf("   %-*s%5d %-*s%6d%14d%14s%5s\n",
                              pinColumnWidth, (const char*) pin.GetName(), siteNo,
                              resourceColumnWidth, resourceName(pin, siteNo).c_str(),
                              sampleNo, actual[siteNo][sampleNo], "-------------", passFail[0]);
                    ++count;
                }
                for (uint32_t sampleMax(expected.GetSize(1)); sampleNo < sampleMax && count < maxCount; ++sampleNo) {
                    if (count >= firstRecord)
                        dprintf("   %-*s%5d %-*s%6d%14s%14d%5s\n",
                                pinColumnWidth, (const char*) pin.GetName(), siteNo,
                                resourceColumnWidth, resourceName(pin, siteNo).c_str(),
                                sampleNo, "-------------", expected[siteNo][sampleNo], passFail[0]);
                    ++count;
                }
                if (numSamples > 1) dprintf("\n");
            }
        }
        dprintf("\n");
    }

    return pass;
  }
}

//------------------------------------------------------------------------------
// Check Adapterboard
//------------------------------------------------------------------------------
TEST(Adapterboard)
{
  PrintTestName();

  // Set ExtendedValidation so the driver will run Validate
  setExtendedValidation(true);

  InitInstanceMap(); // Do not by-pass this call (calls UTL_DRIVER_EVENT_PROGRAM_PINMAP)

  CHECK_EQUAL(4, allDigPins.GetNumPins());
  for ( PinMLIter pin = allDigPins.Begin(); !pin.End(); ++pin ) {
    CHECK_EQUAL(true, (*pin).ValidPin());
  }

  CHECK_EQUAL(true, allDigPins.VerifyBasicTypes(PINTYPE_DSP_PIN));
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

TEST(NamedBufferPerPinWriteRead)
{
  PrintTestName();
  int numAllDigPins(allDigPins.GetNumPins());
  subTestHeader("DATABUFF.Write() and DATABUFF.Read(): Negative Invalid BufName PinML");
  NEGATIVE(DATABUFF.Write(UTL_VOID, allDigPins, FloatM2D(numAllDigPins, 3, 3.33))); //UTL_VOID BufName
  NEGATIVE(DATABUFF.Write("", allDigPins, FloatM2D(numAllDigPins, 3, 3.33))); //UTL_VOID BufName
  FloatM2D floatRDataM2D;
  NEGATIVE(DATABUFF.Read(UTL_VOID, allDigPins, floatRDataM2D));
  NEGATIVE(DATABUFF.Read("", allDigPins, floatRDataM2D));

  NEGATIVE(DATABUFF.Write(UTL_VOID, allDigPins, IntM2D(numAllDigPins, 3, -3))); //UTL_VOID BufName
  NEGATIVE(DATABUFF.Write("", allDigPins, IntM2D(numAllDigPins, 3, -3))); //empty string BufName
  IntM2D intRDataM2D;
  NEGATIVE(DATABUFF.Read(UTL_VOID, allDigPins, intRDataM2D));
  NEGATIVE(DATABUFF.Read("", allDigPins, intRDataM2D));

  NEGATIVE(DATABUFF.Write(UTL_VOID, allDigPins, UnsignedM2D(numAllDigPins, 3, 3))); //UTL_VOID BufName
  NEGATIVE(DATABUFF.Write("", allDigPins, UnsignedM2D(numAllDigPins, 3, -3))); //empty string BufName
  UnsignedM2D unsignedRDataM2D;
  NEGATIVE(DATABUFF.Read(UTL_VOID, allDigPins, unsignedRDataM2D));
  NEGATIVE(DATABUFF.Read("", allDigPins, unsignedRDataM2D));

  subTestHeader("DATABUFF.Write() and DATABUFF.Read(): Negative Invalid M2D Dimension PinML");
  NEGATIVE(DATABUFF.Write("MyBufFloat", allDigPins, FloatM2D(2, 4, 2.2)));
  NEGATIVE(DATABUFF.Write("MyBufInt", allDigPins, IntM2D(3, 3, 3)));
  NEGATIVE(DATABUFF.Write("MyBufUnsigned", allDigPins, UnsignedM2D(1, 3, 3)));
  VERBOSE(DATABUFF.Delete("MyBufFloat"));
  VERBOSE(DATABUFF.Delete("MyBufInt"));
  VERBOSE(DATABUFF.Delete("MyBufUnsigned"));

  subTestHeader("DATABUFF.Write() and DATABUFF.Read(): Negative Invalid BufName PinM");
  NEGATIVE(DATABUFF.Write(UTL_VOID, Dig_OddA, FloatM1D(3, 3.33))); //UTL_VOID BufName
  NEGATIVE(DATABUFF.Write("", Dig_OddA, FloatM1D(3, 3.33))); //empty string BufName
  FloatM1D floatRData;
  NEGATIVE(DATABUFF.Read(UTL_VOID, Dig_OddA, floatRData));
  NEGATIVE(DATABUFF.Read("", Dig_OddA, floatRData));

  NEGATIVE(DATABUFF.Write(UTL_VOID, Dig_OddA, IntM1D(3, -3))); //UTL_VOID BufName
  NEGATIVE(DATABUFF.Write("", Dig_OddA, IntM1D(3, -3))); //empty string BufName
  IntM1D intRData;
  NEGATIVE(DATABUFF.Read(UTL_VOID, Dig_OddA, intRData));
  NEGATIVE(DATABUFF.Read("", Dig_OddA, intRData));

  NEGATIVE(DATABUFF.Write(UTL_VOID, Dig_OddA, UnsignedM1D(3, -3))); //UTL_VOID BufName
  NEGATIVE(DATABUFF.Write("", Dig_OddA, UnsignedM1D(3, -3))); //empty string BufName
  UnsignedM1D unsignedRData;
  NEGATIVE(DATABUFF.Read(UTL_VOID, Dig_OddA, unsignedRData));
  NEGATIVE(DATABUFF.Read("", Dig_OddA, unsignedRData));
  
  subTestHeader("DATABUFF.Write/Read Simple Test Case Float PinML. Read into empty FloatM2D");
  FloatM floatM(0.0);
  { double val(0.1);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr, val += 0.1)
      floatM[sItr.GetValue()] = val;
  }
  FloatM2D floatM2DExp(allDigPins.GetNumPins(), 3, floatM);
  for (int pdx(0), pLen(floatM2DExp.GetSize(2)); pdx < pLen; ++pdx)
    for (int idx(0), iLen(floatM2DExp.GetSize(1)); idx < iLen; ++idx, floatM += 0.01)
      floatM2DExp.SetValue(pdx, idx, floatM);
  VERBOSE(DATABUFF.Create("MyBufFloatPinML"));
  VERBOSE(DATABUFF.Write("MyBufFloatPinML", allDigPins, floatM2DExp));
  FloatM2D rDataFloatM2D;
  VERBOSE(DATABUFF.Read("MyBufFloatPinML", allDigPins, rDataFloatM2D));
  VERBOSE_CHECK(checkClose(allDigPins, floatM2DExp, rDataFloatM2D, 0.0));
  VERBOSE(DATABUFF.Delete("MyBufFloatPinML"));

  subTestHeader("DATABUFF.Write/Read Simple Test Case Float PinM. Read into empty FloatM1D");
  floatM2DExp -= 10.0;
  VERBOSE(DATABUFF.Create("MyBufFloatPinM"));
  for (int pdx(0), pEnd(allDigPins.GetNumPins()); pdx < pEnd; ++pdx)
    VERBOSE(DATABUFF.Write("MyBufFloatPinM", allDigPins[pdx], floatM2DExp[pdx]));
  for (int pdx(0), pEnd(allDigPins.GetNumPins()); pdx < pEnd; ++pdx) {
    FloatM1D rDataFloatM1D;
    VERBOSE(DATABUFF.Read("MyBufFloatPinM", allDigPins[pdx], rDataFloatM1D));
    VERBOSE_CHECK(checkClosePinM(allDigPins[pdx], floatM2DExp[pdx], rDataFloatM1D, 0.0));
  }
  VERBOSE(DATABUFF.Delete("MyBufFloatPinM"));


  subTestHeader("DATABUFF.Write/Read Simple Test Case Int PinML. Read into empty IntM2D");
  IntM intM(0);
  { int val(10);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr, val += 10)
      intM[sItr.GetValue()] = val;
  }
  IntM2D intM2DExp(allDigPins.GetNumPins(), 3, intM);
  for (int pdx(0), pLen(intM2DExp.GetSize(2)); pdx < pLen; ++pdx)
    for (int idx(0), iLen(intM2DExp.GetSize(1)); idx < iLen; ++idx, intM += 1)
      intM2DExp.SetValue(pdx, idx, intM);
  VERBOSE(DATABUFF.Write("MyBufIntPinML", allDigPins, intM2DExp));
  IntM2D rDataIntM2D;
  VERBOSE(DATABUFF.Read("MyBufIntPinML", allDigPins, rDataIntM2D));
  VERBOSE_CHECK(checkEqual(allDigPins, intM2DExp, rDataIntM2D));

  subTestHeader("DATABUFF.Write/Read Simple Test Case Int PinM. Read into empty IntM1D");
  VERBOSE(DATABUFF.Write("MyBufIntPinM", allDigPins[0], IntM1D(3, -4)));
  IntM1D rDataIntM1D;
  VERBOSE(DATABUFF.Read("MyBufIntPinM", allDigPins[0], rDataIntM1D));
  VERBOSE_CHECK(checkEqualPinM(allDigPins[0], IntM1D(3, -4), rDataIntM1D));

  subTestHeader("DATABUFF.Write/Read Simple Test Case Unsigned PinML. Read into empty UnsignedM2D");
  UnsignedM unsignedM(0);
  { unsigned val(10);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr, val += 10)
      unsignedM[sItr.GetValue()] = val;
  }
  UnsignedM2D unsignedM2DExp(allDigPins.GetNumPins(), 4, unsignedM);
  for (int pdx(0), pLen(unsignedM2DExp.GetSize(2)); pdx < pLen; ++pdx)
    for (int idx(0), iLen(unsignedM2DExp.GetSize(1)); idx < iLen; ++idx, unsignedM += 1)
      unsignedM2DExp.SetValue(pdx, idx, unsignedM);
  VERBOSE(DATABUFF.Write("MyBufUnsignedPinML", allDigPins, unsignedM2DExp));
  UnsignedM2D rDataUnsignedM2D;
  VERBOSE(DATABUFF.Read("MyBufUnsignedPinML", allDigPins, rDataUnsignedM2D));
  VERBOSE_CHECK(checkEqual(allDigPins, unsignedM2DExp, rDataUnsignedM2D));

  subTestHeader("DATABUFF.Write/Read Simple Test Case Unsigned PinM. Read into empty UnsignedM1D");
  VERBOSE(DATABUFF.Write("MyBufUnsignedPinM", allDigPins[0], UnsignedM1D(3, 4)));
  UnsignedM1D rDataUnsignedM1D;
  VERBOSE(DATABUFF.Read("MyBufUnsignedPinM", allDigPins[0], rDataUnsignedM1D));
  VERBOSE_CHECK(checkEqualPinM(allDigPins[0], UnsignedM1D(3, 4), rDataUnsignedM1D));

    subTestHeader("DATABUFF.Write() and DATABUFF.Read() with User Data smaller, larger, and same size as data written with DATABUFF.Write()");
    //All structured variables needed for Read/Write tests for data smaller, larger, and same size as user data.
    double floatWOrig[] = {1.1, 2.2, 3.3, 4.4};
    double floatWLarger[] = {5.5, 6.6, 7.7, 8.8, 9.9, 10.1};
    double floatWSameSize[] = {-1.1, -2.2, -3.3, -4.4};
    FloatM2D floatWDataOrig(numAllDigPins, 4), smallerRFloatM2D(numAllDigPins, 1, 1), largerRFloatM2D(numAllDigPins, 6), sameSizeRFloatM2D(numAllDigPins, 4), floatWDataLExp(numAllDigPins, 6, UTL_FAIL_VALUE);

    int int32WOrig[] = {1, 2, 3, 4};
    int int32WLarger[] = {5, 6, 7, 8, 9, 10};
    int int32WSameSize[] = {-1, -2, -3, -4};

    int int16WOrig[] = {0x4321, 0x4567, 0x9876, 0x0923};
    int int16WLarger[] = {0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666};
    int int16WSameSize[] = {0x1111, 0x2222, 0x3333, 0x4444};
    int int8WOrig[] = {0x43, 0x45, 0x98, 0x09};
    int int8WLarger[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66};
    int int8WSameSize[] = {0x11, 0x22, 0x33, 0x44};

    /* // These settings cause an uninitalize read issue in:  checkEqualPinM  caught by valgrind.  Disable TEST(ReadRawBufferExecutionTime) for faster debug.
    int int16WOrig[] = {0x43214567, 0x28760923}; //four 16-bit ints packed into two 32-bit ints
    int int16WLarger[] = {0x11112222, 0x33334444, 0x55556666}; //six 16-bit ints packed into three 32-bit ints
    int int16WSameSize[] = {0x11112222, 0x33334444};
    int int8WOrig[] = {0x43459809, 0x12345678, 0x23456789}; //four 8-bit ints packed into one 32-bit int
    int int8WLarger[] = {0x11223344, 0x55665566, 0x11221122, 0x22112211};
    int int8WSameSize[] = {0x11223344, 0x23423423, 0x32323232};
    */

    int int64WOrig[] = {0x32100123, 0x22222222, 0x33333333, 0x00044455};
    int int64WLarger[] = {0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666};
    int int64WSameSize[] = {0x1111, 0x2222, 0x3333, 0x4444};
    IntM2D int32WDataOrig(numAllDigPins, 4), smallerR32IntM2D(numAllDigPins, 1, 1), largerR32IntM2D(numAllDigPins, 6), sameSizeR32IntM2D(numAllDigPins, 4), int32WDataLExp(numAllDigPins, 6, -1);
    IntM2D int16WDataOrig(numAllDigPins, 4), smallerR16IntM2D(numAllDigPins, 1, 0x1111), largerR16IntM2D(numAllDigPins, 6), sameSizeR16IntM2D(numAllDigPins, 4), int16WDataLExp(numAllDigPins, 6, -1);
    IntM2D int8WDataOrig(numAllDigPins, 4), smallerR8IntM2D(numAllDigPins, 1, 0x11), largerR8IntM2D(numAllDigPins, 6), sameSizeR8IntM2D(numAllDigPins, 4), int8WDataLExp(numAllDigPins, 6, -1);
    IntM2D int64WDataOrig(numAllDigPins, 4), smallerR64IntM2D(numAllDigPins, 1, 0x11111111), largerR64IntM2D(numAllDigPins, 6), sameSizeR64IntM2D(numAllDigPins, 4), int64WDataLExp(numAllDigPins, 6, -1);

    unsigned int unsigned32WOrig[] = {10, 20, 30, 40};
    unsigned int unsigned32WLarger[] = {100, 200, 300, 400, 500, 600};
    unsigned int unsigned32WSameSize[] = {11, 22, 33, 44};
    unsigned int unsigned16WOrig[] = {0x4321, 0x4567, 0x9876, 0x0923};
    unsigned int unsigned16WLarger[] = {0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666};
    unsigned int unsigned16WSameSize[] = {0x1111, 0x2222, 0x3333, 0x4444};
    unsigned int unsigned8WOrig[] = {0x43, 0x45, 0x98, 0x09};
    unsigned int unsigned8WLarger[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66};
    unsigned int unsigned8WSameSize[] = {0x11, 0x22, 0x33, 0x44};
    unsigned int unsigned64WOrig[] = {0x87654321, 0x45678901, 0x98765432, 0x09234567};
    unsigned int unsigned64WLarger[] = {0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x55555555, 0x66666666};
    unsigned int unsigned64WSameSize[] = {0x11111111, 0x22222222, 0x33333333, 0x44444444};
    UnsignedM2D unsigned32WDataOrig(numAllDigPins, 4), smallerR32UnsignedM2D(numAllDigPins, 1, 1), largerR32UnsignedM2D(numAllDigPins, 6), sameSizeR32UnsignedM2D(numAllDigPins, 4), unsigned32WDataLExp(numAllDigPins, 6, 4294967295);
    UnsignedM2D unsigned16WDataOrig(numAllDigPins, 4), smallerR16UnsignedM2D(numAllDigPins, 1, 0x1111), largerR16UnsignedM2D(numAllDigPins, 6), sameSizeR16UnsignedM2D(numAllDigPins, 4), unsigned16WDataLExp(numAllDigPins, 6, 4294967295);
    UnsignedM2D unsigned8WDataOrig(numAllDigPins, 4), smallerR8UnsignedM2D(numAllDigPins, 1, 0x11), largerR8UnsignedM2D(numAllDigPins, 6), sameSizeR8UnsignedM2D(numAllDigPins, 4), unsigned8WDataLExp(numAllDigPins, 6, 4294967295);
    UnsignedM2D unsigned64WDataOrig(numAllDigPins, 4), smallerR64UnsignedM2D(numAllDigPins, 1, 0x11111111), largerR64UnsignedM2D(numAllDigPins, 6), sameSizeR64UnsignedM2D(numAllDigPins, 4), unsigned64WDataLExp(numAllDigPins, 6, 4294967295);

    for (int pdx(0), len(largerR16IntM2D.GetSize(2)); pdx < len; ++pdx)
      for (int idx(0), len(largerR16IntM2D.GetSize(1)); idx < len; ++idx) { //Larger orig array is size 6 for all types to reuse this loop
        largerRFloatM2D.SetValue(pdx, idx, floatWLarger[idx]);
        largerR32IntM2D.SetValue(pdx, idx, int32WLarger[idx]);
        largerR16IntM2D.SetValue(pdx, idx, int16WLarger[idx]);
        largerR8IntM2D.SetValue(pdx, idx, int8WLarger[idx]);
        largerR64IntM2D.SetValue(pdx, idx, int64WLarger[idx]);
        largerR32UnsignedM2D.SetValue(pdx, idx, unsigned32WLarger[idx]);
        largerR16UnsignedM2D.SetValue(pdx, idx, unsigned16WLarger[idx]);
        largerR8UnsignedM2D.SetValue(pdx, idx, unsigned8WLarger[idx]);
        largerR64UnsignedM2D.SetValue(pdx, idx, unsigned64WLarger[idx]);
      }
    for (int pdx(0), len(int16WDataOrig.GetSize(2)); pdx < len; ++pdx)
      for (int idx(0), len(int16WDataOrig.GetSize(1)); idx < len; ++idx) {
        floatWDataOrig.SetValue(pdx, idx, floatWOrig[idx]); //set floatOrig
        sameSizeRFloatM2D.SetValue(pdx, idx, floatWSameSize[idx]); //set floatSameSize
        floatWDataLExp.SetValue(pdx, idx, floatWOrig[idx]); //set floatLarger. UTL_FAIL_VALUE value already filled in initialization of floatWDataLExp
        int32WDataOrig.SetValue(pdx, idx, int32WOrig[idx]); //set Int32Orig
        sameSizeR32IntM2D.SetValue(pdx, idx, int32WSameSize[idx]); //set Int32SameSize
        int32WDataLExp.SetValue(pdx, idx, int32WOrig[idx]); //set Int32Larger. -1 already filled in initialization of int32WDataLExp
        int16WDataOrig.SetValue(pdx, idx, int16WOrig[idx]); //set Int16Orig
        sameSizeR16IntM2D.SetValue(pdx, idx, int16WSameSize[idx]); //set Int16SameSize
        int16WDataLExp.SetValue(pdx, idx, int16WOrig[idx]); //set Int16Larger. -1 already filled in initialization of int16WDataLExp
        int8WDataOrig.SetValue(pdx, idx, int8WOrig[idx]); //set Int8Orig
        sameSizeR8IntM2D.SetValue(pdx, idx, int8WSameSize[idx]); //set Int8SameSize
        int8WDataLExp.SetValue(pdx, idx, int8WOrig[idx]); //set Int8Larger. -1 already filled in initialization of int8WDataLExp
        int64WDataOrig.SetValue(pdx, idx, int64WOrig[idx]); //set Int64Orig
        sameSizeR64IntM2D.SetValue(pdx, idx, int64WSameSize[idx]); //set Int64SameSize
        int64WDataLExp.SetValue(pdx, idx, int64WOrig[idx]); //set Int64Larger. -1 already filled in initialization of int64WDataLExp
        unsigned32WDataOrig.SetValue(pdx, idx, unsigned32WOrig[idx]); //set unsigned32Orig
        sameSizeR32UnsignedM2D.SetValue(pdx, idx, unsigned32WSameSize[idx]); //set Unsigned32SameSize
        unsigned32WDataLExp.SetValue(pdx, idx, unsigned32WOrig[idx]); //set Unsigned32Larger. -1 already filled in initialization of Unsigned32WDataLExp
        unsigned16WDataOrig.SetValue(pdx, idx, unsigned16WOrig[idx]); //set unsigned16Orig
        sameSizeR16UnsignedM2D.SetValue(pdx, idx, unsigned16WSameSize[idx]); //set Unsigned16SameSize
        unsigned16WDataLExp.SetValue(pdx, idx, unsigned16WOrig[idx]); //set Unsigned16Larger. -1 already filled in initialization of Unsigned16WDataLExp
        unsigned8WDataOrig.SetValue(pdx, idx, unsigned8WOrig[idx]); //set unsigned8Orig
        sameSizeR8UnsignedM2D.SetValue(pdx, idx, unsigned8WSameSize[idx]); //set Unsigned8SameSize
        unsigned8WDataLExp.SetValue(pdx, idx, unsigned8WOrig[idx]); //set Unsigned8Larger. -1 already filled in initialization of Unsigned8WDataLExp
        unsigned64WDataOrig.SetValue(pdx, idx, unsigned64WOrig[idx]); //set unsigned64Orig
        sameSizeR64UnsignedM2D.SetValue(pdx, idx, unsigned64WSameSize[idx]); //set Unsigned64SameSize
        unsigned64WDataLExp.SetValue(pdx, idx, unsigned64WOrig[idx]); //set Unsigned64Larger. -1 already filled in initialization of Unsigned64WDataLExp
      }

    std::vector<ReadWriteSimpleTest> tests = {
        {DATABUFF_INT_32_DATA, "Int32 Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write().", "MyBufInt32", int32WDataOrig, smallerR32IntM2D, int32WDataOrig},
        {DATABUFF_INT_32_DATA, "Int32 Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with -1", "MyBufInt32", int32WDataOrig, largerR32IntM2D, int32WDataLExp},
        {DATABUFF_INT_32_DATA, "Int32 Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufInt32", int32WDataOrig, sameSizeR32IntM2D, int32WDataOrig},
        {DATABUFF_INT_16_DATA, "Int16 Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write().", "MyBufInt16", int16WDataOrig, smallerR16IntM2D, int16WDataOrig},
        {DATABUFF_INT_16_DATA, "Int16 Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with -1", "MyBufInt16", int16WDataOrig, largerR16IntM2D, int16WDataLExp},
        {DATABUFF_INT_16_DATA, "Int16 Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufInt16", int16WDataOrig, sameSizeR16IntM2D, int16WDataOrig},
        {DATABUFF_INT_8_DATA, "Int8 Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write().", "MyBufInt8", int8WDataOrig, smallerR8IntM2D, int8WDataOrig},
        {DATABUFF_INT_8_DATA, "Int8 Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with -1", "MyBufInt8", int8WDataOrig, largerR8IntM2D, int8WDataLExp},
        {DATABUFF_INT_8_DATA, "Int8 Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufInt8", int8WDataOrig, sameSizeR8IntM2D, int8WDataOrig},
        {DATABUFF_INT_64_DATA, "Int64 Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write().", "MyBufInt64", int64WDataOrig, smallerR64IntM2D, int64WDataOrig},
        {DATABUFF_INT_64_DATA, "Int64 Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with -1", "MyBufInt64", int64WDataOrig, largerR64IntM2D, int64WDataLExp},
        {DATABUFF_INT_64_DATA, "Int64 Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufInt64", int64WDataOrig, sameSizeR64IntM2D, int64WDataOrig},
        {DATABUFF_UNSIGNED_32_DATA, "Unsigned32 Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write().", "MyBufUnsigned32", unsigned32WDataOrig, smallerR32UnsignedM2D, unsigned32WDataOrig},
        {DATABUFF_UNSIGNED_32_DATA, "Unsigned32 Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with 4294967295", "MyBufUnsigned32", unsigned32WDataOrig, largerR32UnsignedM2D, unsigned32WDataLExp},
        {DATABUFF_UNSIGNED_32_DATA, "Unsigned32 Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufUnsigned32", unsigned32WDataOrig, sameSizeR32UnsignedM2D, unsigned32WDataOrig},
        {DATABUFF_UNSIGNED_16_DATA, "Unsigned16 Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write().", "MyBufUnsigned16", unsigned16WDataOrig, smallerR16UnsignedM2D, unsigned16WDataOrig},
        {DATABUFF_UNSIGNED_16_DATA, "Unsigned16 Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with 4294967295", "MyBufUnsigned16", unsigned16WDataOrig, largerR16UnsignedM2D, unsigned16WDataLExp},
        {DATABUFF_UNSIGNED_16_DATA, "Unsigned16 Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufUnsigned16", unsigned16WDataOrig, sameSizeR16UnsignedM2D, unsigned16WDataOrig},
        {DATABUFF_UNSIGNED_8_DATA, "Unsigned8 Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write().", "MyBufUnsigned8", unsigned8WDataOrig, smallerR8UnsignedM2D, unsigned8WDataOrig},
        {DATABUFF_UNSIGNED_8_DATA, "Unsigned8 Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with 4294967295", "MyBufUnsigned8", unsigned8WDataOrig, largerR8UnsignedM2D, unsigned8WDataLExp},
        {DATABUFF_UNSIGNED_8_DATA, "Unsigned8 Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufUnsigned8", unsigned8WDataOrig, sameSizeR8UnsignedM2D, unsigned8WDataOrig},
        {DATABUFF_UNSIGNED_64_DATA, "Unsigned64 Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write().", "MyBufUnsigned64", unsigned64WDataOrig, smallerR64UnsignedM2D, unsigned64WDataOrig},
        {DATABUFF_UNSIGNED_64_DATA, "Unsigned64 Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with 4294967295", "MyBufUnsigned64", unsigned64WDataOrig, largerR64UnsignedM2D, unsigned64WDataLExp},
        {DATABUFF_UNSIGNED_64_DATA, "Unsigned64 Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufUnsigned64", unsigned64WDataOrig, sameSizeR64UnsignedM2D, unsigned64WDataOrig},
        {DATABUFF_DOUBLE_DATA, "Float Orig passed to DATABUFF.Read() is smaller than data written with DATABUFF.Write(). User Data size must be increased", "MyBufFloat", floatWDataOrig, smallerRFloatM2D, floatWDataOrig},
        {DATABUFF_DOUBLE_DATA, "Float Orig passed to DATABUFF.Read() is larger than data written with DATABUFF.Write(). Do not change User Data size, fill extra with UTL_FAIL_VALUE", "MyBufFloatPinML", floatWDataOrig, largerRFloatM2D, floatWDataLExp},
        {DATABUFF_DOUBLE_DATA, "Float Orig passed to DATABUFF.Read() is same size as data written with DATABUFF.Write().", "MyBufFloat", floatWDataOrig, sameSizeRFloatM2D, floatWDataOrig},
    };

    int idx(0), len(tests.size());
    for (auto const &test : tests) {
        if (verboseLevel() >= 3)
            std::cout << "Subtest " << (++idx) << " of " << len << ":  " << test.title << std::endl;
        StringS const bufNamePinM(test.BufName+"PinM");
        StringS const bufNamePinML(test.BufName+"PinML");
        VERBOSE(DATABUFF.Create(bufNamePinM, test.dtype));
        VERBOSE(DATABUFF.Create(bufNamePinML, test.dtype));
        switch (test.dtype) {
        default: break; //should never be here. DATABUFF_NON_DATA already tested in above simple test case where type is not specified in DATABUFF.Create()
        case DATABUFF_INT_32_DATA:
        case DATABUFF_INT_16_DATA:
        case DATABUFF_INT_8_DATA:
        case DATABUFF_INT_64_DATA: {
          IntM2D const &wData(static_cast<IntM2D const &>(test.wData));
          IntM2D &rData(static_cast<IntM2D &>(test.rData));
          IntM2D const &expData(static_cast<IntM2D const &>(test.expData));
          for (int pdx(0), pEnd(allDigPins.GetNumPins()); pdx < pEnd; ++pdx) {
            DATABUFF.Write(bufNamePinM, allDigPins[pdx], wData[pdx]);
          }
          for (int pdx(0), pEnd(allDigPins.GetNumPins()); pdx < pEnd; ++pdx) {
            IntM1D rDataM1D = rData[pdx];
            DATABUFF.Read(bufNamePinM, allDigPins[pdx], rDataM1D);
            VERBOSE_CHECK(checkEqualPinM(allDigPins[pdx], expData[pdx], rDataM1D));
          }
          VERBOSE(DATABUFF.Write(bufNamePinML, allDigPins, wData));
          VERBOSE(DATABUFF.Read(bufNamePinML, allDigPins, rData));
          VERBOSE_CHECK(checkEqual(allDigPins, expData, rData));
          DATABUFF.Delete(bufNamePinM);
          DATABUFF.Delete(bufNamePinML);
          break;
        }
        case DATABUFF_UNSIGNED_32_DATA:
        case DATABUFF_UNSIGNED_16_DATA:
        case DATABUFF_UNSIGNED_8_DATA:
        case DATABUFF_UNSIGNED_64_DATA: {
          UnsignedM2D const &wData(static_cast<UnsignedM2D const &>(test.wData));
          UnsignedM2D &rData(static_cast<UnsignedM2D &>(test.rData));
          UnsignedM2D const &expData(static_cast<UnsignedM2D const &>(test.expData));
          for (int pdx(0), pEnd(allDigPins.GetNumPins()); pdx < pEnd; ++pdx) {
            DATABUFF.Write(bufNamePinM, allDigPins[pdx], wData[pdx]);
          }
          for (int pdx(0), pEnd(allDigPins.GetNumPins()); pdx < pEnd; ++pdx) {
            UnsignedM1D rDataM1D = rData[pdx];
            DATABUFF.Read(bufNamePinM, allDigPins[pdx], rDataM1D);
            VERBOSE_CHECK(checkEqualPinM(allDigPins[pdx], expData[pdx], rDataM1D));
          }
          VERBOSE(DATABUFF.Write(bufNamePinML, allDigPins, wData));
          VERBOSE(DATABUFF.Read(bufNamePinML, allDigPins, rData));
          VERBOSE_CHECK(checkEqual(allDigPins, expData, rData));
          DATABUFF.Delete(bufNamePinM);
          DATABUFF.Delete(bufNamePinML);
          break;
        }
        case DATABUFF_DOUBLE_DATA:
          FloatM2D const &wData(static_cast<FloatM2D const &>(test.wData));
          FloatM2D &rData(static_cast<FloatM2D &>(test.rData));
          FloatM2D const &expData(static_cast<FloatM2D const &>(test.expData));
          for (int pdx(0), pEnd(allDigPins.GetNumPins()); pdx < pEnd; ++pdx) {
            VERBOSE(DATABUFF.Write(bufNamePinM, allDigPins[pdx], wData[pdx]));
          }
          for (int pdx(0), pEnd(allDigPins.GetNumPins()); pdx < pEnd; ++pdx) {
            FloatM1D rDataM1D = rData[pdx];
            VERBOSE(DATABUFF.Read(bufNamePinM, allDigPins[pdx], rDataM1D));
            FloatM2D const &expData(static_cast<FloatM2D const &>(test.expData));
            VERBOSE_CHECK(checkClosePinM(allDigPins[pdx], expData[pdx], rDataM1D, 0.0));
          }
          VERBOSE(DATABUFF.Write(bufNamePinML, allDigPins, wData));
          VERBOSE(DATABUFF.Read(bufNamePinML, allDigPins, rData));
          VERBOSE_CHECK(checkClose(allDigPins, expData, rData, 0.0));
          DATABUFF.Delete(bufNamePinM);
          DATABUFF.Delete(bufNamePinML);
          break;
        }
    }  
}

namespace {
bool isPinMember(PinM pinM, PinML pins) {
  for (int pdx(0), pLen(pins.GetNumPins()); pdx < pLen; ++pdx) {
    if (pins[pdx] == pinM)
      return true;
  }
  return false;
}
  bool checkEqual(char const *const expected, char const *const actual) {
    bool const pass(!std::strcmp(expected, actual));
    if (!pass || verboseLevel() >= 4)
      dprintf("Expected \"%s\" but was \"%s\"\n", expected, actual);
    return pass;
  }
}

TEST(NamedBufferPerPinCommand)
{
  PrintTestName();
  subTestHeader("DATABUFF.IsDataComplete() Invalid BufName");
  VERBOSE_CHECK_EQUAL(Dig_OddA, false, DATABUFF.IsDataComplete("", Dig_OddA)); //verify that invalid BufName returns false
  VERBOSE_CHECK_EQUAL(Dig_OddA, false, DATABUFF.IsDataComplete(UTL_VOID, Dig_OddA));
  VERBOSE_CHECK_EQUAL(allDigPins, false, DATABUFF.IsDataComplete("", allDigPins));
  VERBOSE_CHECK_EQUAL(allDigPins, false, DATABUFF.IsDataComplete(UTL_VOID, allDigPins));

  subTestHeader("DATABUFF.IsDataComplete() PinM - Write to each pin one at a time");
  for (int pdx(0), pLen(allDigPins.GetNumPins()); pdx < pLen; ++pdx) {
    VERBOSE(DATABUFF.Write("BufPinMInt", allDigPins[pdx], IntM1D(3, pdx+1)));
    VERBOSE_CHECK_EQUAL(allDigPins[pdx], true, DATABUFF.IsDataComplete("BufPinMInt", allDigPins[pdx])); //write to pin, check that IsDataComplete returns true
    for (int odx(pdx+1), oLen(allDigPins.GetNumPins()); odx < oLen; ++odx) {
      VERBOSE_CHECK_EQUAL(allDigPins[odx], false, DATABUFF.IsDataComplete("BufPinMInt", allDigPins[odx])); //check that other pins return IsDataComplete = false
    }
  }

  subTestHeader("DATABUFF.GetPins() with default UTL_VOID BufName");
  std::vector<std::string> pinNamesExpVec = {"", "Dig_EvenA", "Dig_EvenB", "Dig_OddA", "Dig_OddB"};
  StringS1D pinNamesExp(pinNamesExpVec.size());
  for (int idx(0), len(pinNamesExpVec.size()); idx < len; ++idx) {
    pinNamesExp[idx] = pinNamesExpVec[idx].c_str(); //stuff expected StringS1D
  }
  VERBOSE_CHECK_EQUAL(pinNamesExp.GetSize(), DATABUFF.GetPins().GetSize());
  StringS1D pinNames(DATABUFF.GetPins());
  for (int idx(0), len(pinNamesExp.GetSize()); idx < len; ++idx) {
    VERBOSE_CHECK_EQUAL(pinNamesExp[idx], pinNames[idx]);
  }

  subTestHeader("DATABUFF.GetPins() with empty string BufName"); {
    StringS1D pinNames(DATABUFF.GetPins(""));
    VERBOSE_CHECK_EQUAL(pinNamesExp.GetSize(), DATABUFF.GetPins().GetSize());
    for (int idx(0), len(pinNamesExp.GetSize()); idx < len; ++idx) {
      VERBOSE_CHECK_EQUAL(pinNamesExp[idx], pinNames[idx]);
    }
  }

  subTestHeader("DATABUFF.GetPins() Negative");
  NEGATIVE(DATABUFF.GetPins("InvalidBufName"));

  subTestHeader("DATABUFF.GetPins() with BufName BufPinMInt"); {
    std::vector<std::string> pinNamesExpVec = {"Dig_EvenA", "Dig_EvenB", "Dig_OddA", "Dig_OddB"};
    StringS1D pinNamesExp(pinNamesExpVec.size());
    for (int idx(0), len(pinNamesExpVec.size()); idx < len; ++idx) {
        pinNamesExp[idx] = pinNamesExpVec[idx].c_str(); //stuff expected StringS1D
    }
    VERBOSE_CHECK_EQUAL(pinNamesExp.GetSize(), DATABUFF.GetPins("BufPinMInt").GetSize());
    StringS1D pinNames(DATABUFF.GetPins("BufPinMInt"));
    for (int idx(0), len(pinNamesExp.GetSize()); idx < len; ++idx) {
      VERBOSE_CHECK_EQUAL(pinNamesExp[idx], pinNames[idx]);
    }
  }

  subTestHeader("DATABUFF.IsDataComplete() PinML - Write to all pins at the same time");

  IntM intM(0);
  { int val(10);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr, val += 10)
      intM[sItr.GetValue()] = val;
  }
  IntM2D intM2DExp(allDigPins.GetNumPins(), 3, intM);
  for (int pdx(0), pLen(intM2DExp.GetSize(2)); pdx < pLen; ++pdx)
    for (int idx(0), iLen(intM2DExp.GetSize(1)); idx < iLen; ++idx, intM += 1)
      intM2DExp.SetValue(pdx, idx, intM);
  VERBOSE(DATABUFF.Write("BufPinMLInt", allDigPins, intM2DExp));
  VERBOSE_CHECK_EQUAL(allDigPins, true, DATABUFF.IsDataComplete("BufPinMLInt", allDigPins));

  subTestHeader("DATABUFF.IsDataComplete() PinM and PinML - Write to Dig_Odd only");
  IntM intMn(0);
  { int val(10);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr, val += 10)
      intMn[sItr.GetValue()] = val;
  }
  IntM2D intM2DDigOddExp(Dig_Odd.GetNumPins(), 3, intMn);
  for (int pdx(0), pLen(intM2DDigOddExp.GetSize(2)); pdx < pLen; ++pdx)
    for (int idx(0), iLen(intM2DDigOddExp.GetSize(1)); idx < iLen; ++idx, intMn += 1)
      intM2DDigOddExp.SetValue(pdx, idx, intMn);
  VERBOSE(DATABUFF.Write("BufDigOddInt", Dig_Odd, intM2DDigOddExp)); //write to all odd pins
  for (int pdx(0), pLen(allDigPins.GetNumPins()); pdx < pLen; ++pdx) {
    if (isPinMember(allDigPins[pdx], Dig_Odd))
      VERBOSE_CHECK_EQUAL(allDigPins[pdx], true, DATABUFF.IsDataComplete("BufDigOddInt", allDigPins[pdx]));
    else
      VERBOSE_CHECK_EQUAL(allDigPins[pdx], false, DATABUFF.IsDataComplete("BufDigOddInt", allDigPins[pdx]));
  }
  VERBOSE_CHECK_EQUAL(Dig_Odd, true, DATABUFF.IsDataComplete("BufDigOddInt", Dig_Odd));
  bool boolArrExp[] = {true, true, false, false};
  BoolM1D isDataCompletePinMLExp(boolArrExp);
  VERBOSE_CHECK_EQUAL(allDigPins, isDataCompletePinMLExp,DATABUFF.IsDataComplete("BufDigOddInt", allDigPins));

  subTestHeader("DATABUFF.GetPins() with BufName BufDigOddInt"); {
    std::vector<std::string> pinNamesExpVec = {"Dig_OddA", "Dig_OddB"};
    StringS1D pinNamesExp(pinNamesExpVec.size());
    for (int idx(0), len(pinNamesExpVec.size()); idx < len; ++idx) {
        pinNamesExp[idx] = pinNamesExpVec[idx].c_str(); //stuff expected StringS1D
    }
    VERBOSE_CHECK_EQUAL(pinNamesExp.GetSize(), DATABUFF.GetPins("BufDigOddInt").GetSize());
    StringS1D pinNames(DATABUFF.GetPins("BufDigOddInt"));
    for (int idx(0), len(pinNamesExp.GetSize()); idx < len; ++idx) {
      VERBOSE_CHECK_EQUAL(pinNamesExp[idx], pinNames[idx]);
    }
  }

  subTestHeader("DATABUFF.ContainsPin() with BufName BufDigOddInt"); {
    NEGATIVE(DATABUFF.ContainsPin("InvalidBufName", Dig_OddA));
    NEGATIVE(DATABUFF.ContainsPin("InvalidBufName", allDigPins));
    DATABUFF.ContainsPin(UTL_VOID, Dig_OddB); //should do nothing and not fail
    DATABUFF.ContainsPin("", Dig_EvenA); //should do nothing and not fail
    VERBOSE_CHECK_EQUAL(Dig_OddA, true, DATABUFF.ContainsPin("BufDigOddInt", Dig_OddA));
    VERBOSE_CHECK_EQUAL(Dig_EvenA, false, DATABUFF.ContainsPin("BufDigOddInt", Dig_EvenA));
    VERBOSE_CHECK_EQUAL(Dig_Odd, true, DATABUFF.ContainsPin("BufDigOddInt", Dig_Odd));
    VERBOSE_CHECK_EQUAL(Dig_Even, false, DATABUFF.ContainsPin("BufDigOddInt", Dig_Even));
    bool boolArrExp[] = {true, true, false, false};
    BoolM1D containsPinMLExp(boolArrExp);
    VERBOSE_CHECK_EQUAL(allDigPins, containsPinMLExp, DATABUFF.ContainsPin("BufDigOddInt", allDigPins));
  }
  VERBOSE(DATABUFF.Delete("BufDigOddInt"));

  subTestHeader("DATABUFF.GetDataType() PinM");
  VERBOSE_CHECK_EQUAL(Dig_OddA, DATABUFF_NON_DATA, DATABUFF.GetDataType("", Dig_OddA));
  VERBOSE_CHECK_EQUAL(Dig_OddA, DATABUFF_NON_DATA, DATABUFF.GetDataType(UTL_VOID, Dig_OddA));
  VERBOSE_CHECK_EQUAL(Dig_OddA, DATABUFF_NON_DATA, DATABUFF.GetDataType("NonexistentBuff", Dig_OddA));
  DATABUFF.Delete("NonexistentBuff");
  VERBOSE(DATABUFF.Write("BuffDataI", Dig_OddA, IntM1D(5,1)));
  VERBOSE_CHECK_EQUAL(Dig_OddA, DATABUFF_INT_32_DATA, DATABUFF.GetDataType("BuffDataI", Dig_OddA));
  VERBOSE(DATABUFF.Delete("BuffDataI"));
  VERBOSE(DATABUFF.Write("BuffDataF", Dig_OddB, FloatM1D(3,1.5)));
  VERBOSE_CHECK_EQUAL(Dig_OddB, DATABUFF_DOUBLE_DATA, DATABUFF.GetDataType("BuffDataF", Dig_OddB));
  VERBOSE(DATABUFF.Delete("BuffDataF"));
  DATABUFF.Write("BuffDataU", Dig_EvenA, UnsignedM1D(4,2));
  VERBOSE_CHECK_EQUAL(Dig_EvenA, DATABUFF_UNSIGNED_32_DATA, DATABUFF.GetDataType("BuffDataU", Dig_EvenA));
  VERBOSE(DATABUFF.Delete("BuffDataU"));

  DATABUFF.Create("BuffDataI16", DATABUFF_INT_16_DATA);
  VERBOSE_CHECK_EQUAL(Dig_EvenB, DATABUFF_INT_16_DATA, DATABUFF.GetDataType("BuffDataI16", Dig_EvenB));
  VERBOSE(DATABUFF.Delete("BuffDataI16"));
  DATABUFF.Create("BuffDataI8", DATABUFF_INT_8_DATA);
  VERBOSE_CHECK_EQUAL(Dig_EvenB, DATABUFF_INT_8_DATA, DATABUFF.GetDataType("BuffDataI8", Dig_EvenB));
  VERBOSE(DATABUFF.Delete("BuffDataI8"));
  DATABUFF.Create("BuffDataI64", DATABUFF_INT_64_DATA);
  VERBOSE_CHECK_EQUAL(Dig_EvenB, DATABUFF_INT_64_DATA, DATABUFF.GetDataType("BuffDataI64", Dig_EvenB));
  VERBOSE(DATABUFF.Delete("BuffDataI64"));
  DATABUFF.Create("BuffDataU16", DATABUFF_UNSIGNED_16_DATA);
  VERBOSE_CHECK_EQUAL(Dig_EvenB, DATABUFF_UNSIGNED_16_DATA, DATABUFF.GetDataType("BuffDataU16", Dig_EvenB));
  VERBOSE(DATABUFF.Delete("BuffDataU16"));
  DATABUFF.Create("BuffDataU8", DATABUFF_UNSIGNED_8_DATA);
  VERBOSE_CHECK_EQUAL(Dig_EvenB, DATABUFF_UNSIGNED_8_DATA, DATABUFF.GetDataType("BuffDataU8", Dig_EvenB));
  VERBOSE(DATABUFF.Delete("BuffDataU8"));
  DATABUFF.Create("BuffDataU64", DATABUFF_UNSIGNED_64_DATA);
  VERBOSE_CHECK_EQUAL(Dig_EvenB, DATABUFF_UNSIGNED_64_DATA, DATABUFF.GetDataType("BuffDataU64", Dig_EvenB));
  VERBOSE(DATABUFF.Delete("BuffDataU64"));

  subTestHeader("DATABUFF.GetDataType() PinML");
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_NON_DATA, DATABUFF.GetDataType("", allDigPins));
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_NON_DATA, DATABUFF.GetDataType(UTL_VOID, allDigPins));
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_NON_DATA, DATABUFF.GetDataType("NonexistentBuff", allDigPins));
  DATABUFF.Delete("NonexistentBuff");
  int numDigPins(allDigPins.GetNumPins());
  VERBOSE(DATABUFF.Write("BuffDataI", allDigPins, IntM2D(numDigPins, 5, 1)));
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_INT_32_DATA, DATABUFF.GetDataType("BuffDataI", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataI"));
  VERBOSE(DATABUFF.Write("BuffDataF", allDigPins, FloatM2D(numDigPins, 3, 1.5)));
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_DOUBLE_DATA, DATABUFF.GetDataType("BuffDataF", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataF"));
  DATABUFF.Write("BuffDataU", allDigPins, UnsignedM2D(numDigPins, 4, 2));
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_UNSIGNED_32_DATA, DATABUFF.GetDataType("BuffDataU", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataU"));

  DATABUFF.Create("BuffDataI16", DATABUFF_INT_16_DATA);
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_INT_16_DATA, DATABUFF.GetDataType("BuffDataI16", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataI16"));
  DATABUFF.Create("BuffDataI8", DATABUFF_INT_8_DATA);
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_INT_8_DATA, DATABUFF.GetDataType("BuffDataI8", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataI8"));
  DATABUFF.Create("BuffDataI64", DATABUFF_INT_64_DATA);
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_INT_64_DATA, DATABUFF.GetDataType("BuffDataI64", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataI64"));
  DATABUFF.Create("BuffDataU16", DATABUFF_UNSIGNED_16_DATA);
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_UNSIGNED_16_DATA, DATABUFF.GetDataType("BuffDataU16", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataU16"));
  DATABUFF.Create("BuffDataU8", DATABUFF_UNSIGNED_8_DATA);
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_UNSIGNED_8_DATA, DATABUFF.GetDataType("BuffDataU8", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataU8"));
  DATABUFF.Create("BuffDataU64", DATABUFF_UNSIGNED_64_DATA);
  VERBOSE_CHECK_EQUAL(allDigPins, DATABUFF_UNSIGNED_64_DATA, DATABUFF.GetDataType("BuffDataU64", allDigPins));
  VERBOSE(DATABUFF.Delete("BuffDataU64"));

  subTestHeader("DATABUFF.GetDataSize() PinM Simple");
  VERBOSE_CHECK(checkEqual(0, DATABUFF.GetDataSize("", Dig_OddA))); //empty string BufName
  VERBOSE_CHECK(checkEqual(0, DATABUFF.GetDataSize(UTL_VOID, Dig_OddA))); //UTL_VOID BufName
  VERBOSE_CHECK(checkEqual(0, DATABUFF.GetDataSize("NonexistentBuff", Dig_OddA))); //NonexistentBuff
  VERBOSE(DATABUFF.Delete("NonexistentBuff"));

  VERBOSE(DATABUFF.Create("BufInt"));
  IntM1D intM1DOrig(2, -3);
  IntM1D intM1DNew(4, -5);
  VERBOSE(DATABUFF.Write("BufInt", Dig_OddA, intM1DOrig));
  VERBOSE_CHECK_EQUAL(intM1DOrig.GetSize(), DATABUFF.GetDataSize("BufInt", Dig_OddA));
  VERBOSE(DATABUFF.Write("BufInt", Dig_OddA, intM1DNew));
  VERBOSE_CHECK_EQUAL(intM1DNew.GetSize(), DATABUFF.GetDataSize("BufInt", Dig_OddA));
  VERBOSE(DATABUFF.Delete("BufInt"));

  FloatM1D floatM1DOrig(2, 3.3);
  FloatM1D floatM1DNew(4, 5.5);
  VERBOSE(DATABUFF.Write("BufFloat", Dig_OddA, floatM1DOrig));
  VERBOSE_CHECK_EQUAL(floatM1DOrig.GetSize(), DATABUFF.GetDataSize("BufFloat", Dig_OddA));
  VERBOSE(DATABUFF.Write("BufFloat", Dig_OddA, floatM1DNew));
  VERBOSE_CHECK_EQUAL(floatM1DNew.GetSize(), DATABUFF.GetDataSize("BufFloat", Dig_OddA));
  VERBOSE(DATABUFF.Delete("BufFloat"));

  UnsignedM1D unsignedM1DOrig(2, 3);
  UnsignedM1D unsignedM1DNew(3, 4);
  VERBOSE(DATABUFF.Write("BufUnsigned", Dig_OddA, unsignedM1DOrig));
  VERBOSE_CHECK_EQUAL(unsignedM1DOrig.GetSize(), DATABUFF.GetDataSize("BufUnsigned", Dig_OddA));
  VERBOSE(DATABUFF.Write("BufUnsigned", Dig_OddA, unsignedM1DNew));
  VERBOSE_CHECK_EQUAL(unsignedM1DNew.GetSize(), DATABUFF.GetDataSize("BufUnsigned", Dig_OddA));
  VERBOSE(DATABUFF.Delete("BufUnsigned"));

  subTestHeader("DATABUFF.GetDataSize() PinML Simple");
  VERBOSE_CHECK_EQUAL(allDigPins, 0, DATABUFF.GetDataSize("", allDigPins)); //empty string BufName
  VERBOSE_CHECK_EQUAL(allDigPins, 0, DATABUFF.GetDataSize(UTL_VOID, allDigPins)); //UTL_VOID BufName
  VERBOSE_CHECK_EQUAL(allDigPins, 0, DATABUFF.GetDataSize("NonexistentBuff", allDigPins)); //NonexistentBuff
  VERBOSE(DATABUFF.Delete("NonexistentBuff"));

  IntM2D intM2DOrig(numDigPins, 2, -3);
  UnsignedM1D getDataSizeOrigExp(4, 2);
  IntM2D intM2DNew(numDigPins, 4, -5);
  UnsignedM1D getDataSizeNewExp(4, 4);
  VERBOSE(DATABUFF.Write("BufInt", allDigPins, intM2DOrig));
  VERBOSE_CHECK_EQUAL(allDigPins, getDataSizeOrigExp, DATABUFF.GetDataSize("BufInt", allDigPins));
  VERBOSE(DATABUFF.Write("BufInt", allDigPins, intM2DNew));
  VERBOSE_CHECK_EQUAL(allDigPins, getDataSizeNewExp, DATABUFF.GetDataSize("BufInt", allDigPins));
  VERBOSE(DATABUFF.Delete("BufInt"));

  FloatM2D floatM2DOrig(numDigPins, 3, 3.3);
  UnsignedM1D getDataSizeFloatOrigExp(4, 3);
  FloatM2D floatM2DNew(numDigPins, 5, 5.5);
  UnsignedM1D getDataSizeFloatNewExp(4, 5);
  VERBOSE(DATABUFF.Write("BufFloat", allDigPins, floatM2DOrig));
  VERBOSE_CHECK_EQUAL(allDigPins, getDataSizeFloatOrigExp, DATABUFF.GetDataSize("BufFloat", allDigPins));
  VERBOSE(DATABUFF.Write("BufFloat", allDigPins, floatM2DNew));
  VERBOSE_CHECK_EQUAL(allDigPins, getDataSizeFloatNewExp, DATABUFF.GetDataSize("BufFloat", allDigPins));
  VERBOSE(DATABUFF.Delete("BufFloat"));

  UnsignedM2D unsignedM2DOrig(numDigPins, 4, 3);
  UnsignedM1D getDataSizeUOrigExp(4, 4);
  UnsignedM2D unsignedM2DNew(numDigPins, 3, 6);
  UnsignedM1D getDataSizeUNewExp(4, 3);
  VERBOSE(DATABUFF.Write("BufUnsigned", allDigPins, unsignedM2DOrig));
  VERBOSE_CHECK_EQUAL(allDigPins, getDataSizeUOrigExp, DATABUFF.GetDataSize("BufUnsigned", allDigPins));
  VERBOSE(DATABUFF.Write("BufUnsigned", allDigPins, unsignedM2DNew));
  VERBOSE_CHECK_EQUAL(allDigPins, getDataSizeUNewExp, DATABUFF.GetDataSize("BufUnsigned", allDigPins));
  VERBOSE(DATABUFF.Delete("BufUnsigned"));

  subTestHeader("DATABUFF.GetDataSize() PinM and PinML - Write to Dig_Odd only");
  {
    IntM intMn(0);
    { int val(10);
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr, val += 10)
        intMn[sItr.GetValue()] = val;
    }
    IntM2D intM2DDigOddExp(Dig_Odd.GetNumPins(), 3, intMn);
    for (int pdx(0), pLen(intM2DDigOddExp.GetSize(2)); pdx < pLen; ++pdx)
      for (int idx(0), iLen(intM2DDigOddExp.GetSize(1)); idx < iLen; ++idx, intMn += 1)
        intM2DDigOddExp.SetValue(pdx, idx, intMn);
    VERBOSE(DATABUFF.Write("BufDigOddInt", Dig_Odd, intM2DDigOddExp)); //write to all odd pins
    for (int pdx(0), pLen(allDigPins.GetNumPins()); pdx < pLen; ++pdx) {
      if (isPinMember(allDigPins[pdx], Dig_Odd))
        VERBOSE_CHECK_EQUAL(allDigPins[pdx], intM2DDigOddExp.GetSize(1), DATABUFF.GetDataSize("BufDigOddInt", allDigPins[pdx]));
      else
        VERBOSE_CHECK_EQUAL(allDigPins[pdx], 0, DATABUFF.GetDataSize("BufDigOddInt", allDigPins[pdx]));
    }

    //PinML version
    unsigned unsignedArrExp[] = {3, 3, 0, 0};
    UnsignedM1D getDataSizeExp(unsignedArrExp);
    VERBOSE_CHECK_EQUAL(Dig_Odd, intM2DDigOddExp.GetSize(1), DATABUFF.GetDataSize("BufDigOddInt", Dig_Odd));
    VERBOSE_CHECK_EQUAL(allDigPins, getDataSizeExp, DATABUFF.GetDataSize("BufDigOddInt", allDigPins));
    VERBOSE(DATABUFF.Delete("BufDigOddInt"));
  }
}

//needed for negative tests using COSMOS_USER_THROW
#define CHECK_NEGATIVE(text, msg) {                                     \
    if (verboseLevel() >= 4)                                            \
      dprintf("%s:%d: info: %s msg: %s\n", __FILE__, __LINE__, #text, #msg); \
    try {                                                               \
      text;                                                             \
      std::cerr << "  expected exception\n\"" << msg << "\"" << std::endl; \
      CHECK(false);                                                     \
    }                                                                   \
    catch(std::exception const &exc) {                                  \
      bool result(!std::string(msg).empty() && std::string::npos != std::string(exc.what()).find(msg)); \
      if (!result || verboseLevel() >= 5)                               \
        std::cerr << "  expected\n\"" << msg << "\"\n  actual\n\"" << exc.what() << "\"" << std::endl; \
      CHECK(result);                                                    \
    }                                                                   \
  }

namespace {
  struct NamedBufferCAPTest {
    std::string dataType;
    DatabuffDataTypeS dtype;
    std::string title;
    std::string bufName;
    int pinUid; //this uniquely identifies the pinName and site
    ArrayOfDouble dblData;
    ArrayOfInt intData;
    ArrayOfOctet octetData;
    ArrayOfLongLong llData;
  };

  std::vector<DatabuffDataTypeS> allDataTypes = {DATABUFF_NON_DATA, DATABUFF_DOUBLE_DATA, DATABUFF_INT_64_DATA, DATABUFF_INT_32_DATA, DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_UNSIGNED_64_DATA, DATABUFF_UNSIGNED_32_DATA, DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA};
  std::vector<std::string> allDataTypeStrings = {"NON_DATA", "DOUBLE_DATA", "INT_64_DATA", "INT_32_DATA", "INT_16_DATA", "INT_8_DATA", "UNSIGNED_64_DATA", "UNSIGNED_32_DATA", "UNSIGNED_16_DATA", "UNSIGNED_8_DATA"};

  DatabuffDataTypeS primitiveType(DatabuffDataTypeS dataType) {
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

bool checkEqual(const std::string &expected, const std::string &actual) {
    bool pass = (expected == actual);

    if (!pass || verboseLevel() >= 5)
    {
        dprintf("Expected \"%s\" but was \"%s\"\n", expected.c_str(), actual.c_str());
    }
    return pass;
}  
}

TEST(NamedBufferPerPinCAPArea)
{
  PrintTestName();
  Cosmos::CapArea::Pointer dataBuffCap(Cosmos::CapArea::rootArea(""));
  dataBuffCap->setAreaName("UTL.Databuff");

  subTestHeader("CAP Area PinIdCmds");
  int site;
  VERBOSE(dataBuffCap->getI("PinId.SiteId", site)); //get site before doing anything. defaults to 0
  VERBOSE_CHECK_EQUAL(0, site);
  std::string name;
  VERBOSE(dataBuffCap->getS("PinId.Name", name));
  VERBOSE_CHECK_EQUAL("", name);
  bool isDefaultValid;
  dataBuffCap->getB("PinId.Valid", isDefaultValid);
  VERBOSE_CHECK_EQUAL(true, isDefaultValid);

  if (verboseLevel() >= 5)
        VERBOSE(dataBuffCap->setS("Display", ""));

  utl_IPinML ipins(UTL_GetInternalPinML(allDigPins));
  utl_IPinMLIter pinItr(ipins.Begin());

  Cosmos::BitMask uidsBitMask;
  Cosmos::ArrayOfInt allUidKeys;    
  VERBOSE(dataBuffCap->getIarray("PinId.Uid", allUidKeys, 0, 0));
  VERBOSE_CHECK_EQUAL(ipins.GetNumPins()*ipins.GetNumSites()+1, allUidKeys.size());  //+1 for 1st nullpinsrec
  for (int udx(0), len(allUidKeys.size()); udx < len; ++udx) {
      uidsBitMask += allUidKeys[udx];
      VERBOSE(dataBuffCap->setI("PinId.Uid", allUidKeys[udx]));
      int uid;
      VERBOSE(dataBuffCap->getI("PinId.Uid", uid));
      VERBOSE_CHECK_EQUAL(allUidKeys[udx], uid);
      bool isValid;
      VERBOSE(dataBuffCap->getB("PinId.Valid", isValid));
      VERBOSE_CHECK_EQUAL(true, isValid);
      utl_PinSRec const &psrec((!udx) ? utl_PinSRec::NullPinSRec() : *pinItr);
      std::string pinName;
      VERBOSE(dataBuffCap->getS("PinId.Name", pinName));
      VERBOSE_CHECK_EQUAL(psrec.GetPinName(), StringS(pinName.c_str()));
      int utlId;
      VERBOSE(dataBuffCap->getI("PinId.UtlId", utlId));
      VERBOSE_CHECK_EQUAL(psrec.GetResource(), utlId);
      int siteId;
      VERBOSE(dataBuffCap->getI("PinId.SiteId", siteId));
      VERBOSE_CHECK_EQUAL(psrec.GetSite(), siteId);
      if (udx)
          ++pinItr;
  }
  pinItr = ipins.Begin(); //reset pin iterator to beginning
  Cosmos::BitMask uidsFromNameAndSite;
  Cosmos::ArrayOfString pinNames;
  VERBOSE(dataBuffCap->getSarray("PinId.Name", pinNames, 0, 0));
  for (int pdx(0), len(pinNames.size()); pdx < len; ++pdx) {
    if (pdx)
      std::cout << ",";
    std::cout << pinNames[pdx];
  }
  std::cout << "\n END DEBUG" << std::endl;
  std::vector<std::string> pinNamesExp = {"", "Dig_EvenA", "Dig_EvenB", "Dig_OddA", "Dig_OddB"}; //can't use iterator because pin names are not in the same order
  for (int pdx(0), len(pinNames.size()); pdx < len; ++pdx) {
      std::cout << "pinNames[pdx]," << pinNames[pdx] << std::endl;
      VERBOSE(dataBuffCap->setS("PinId.Name", pinNames[pdx]));
      std::string pinName;
      VERBOSE(dataBuffCap->getS("PinId.Name", pinName));
      VERBOSE_CHECK_EQUAL(pinNamesExp[pdx].c_str(), pinName.c_str());
      Cosmos::ArrayOfInt sites;
      VERBOSE(dataBuffCap->getIarray("PinId.SiteId", sites, 0, 0));
      for (int sdx(0), len(sites.size()); sdx < len; ++sdx) {
          VERBOSE(dataBuffCap->setI("PinId.SiteId", sites[sdx]));
          int site;
          VERBOSE(dataBuffCap->getI("PinId.SiteId", site));
          VERBOSE_CHECK_EQUAL(sites[sdx], site);
          bool isValid;
          VERBOSE(dataBuffCap->getB("PinId.Valid", isValid));
          VERBOSE_CHECK_EQUAL(true, isValid);
          int uid;
          VERBOSE(dataBuffCap->getI("PinId.Uid", uid));
          uidsFromNameAndSite += uid;
      }
  }
  VERBOSE_CHECK_TRUE(uidsBitMask == uidsFromNameAndSite);

  subTestHeader("CAP Area Simple Test Case: Create New Buffer of Type Double and Write Data");
  //all buffs before creating TestBuffDbl
  std::string allBuffsBeforeArr[] = {"BufPinMInt", "BufPinMLInt", "MyBufIntPinM", "MyBufIntPinML", "MyBufUnsignedPinM", "MyBufUnsignedPinML"};
  Cosmos::ArrayOfString bufNamesAllBeforeExp(allBuffsBeforeArr, 6, false);
  Cosmos::ArrayOfString bufNamesAllBeforeActual;
  dataBuffCap->getSarray("AllBuffers", bufNamesAllBeforeActual, 0, 0);
  VERBOSE_CHECK_EQUAL(bufNamesAllBeforeExp.size(), bufNamesAllBeforeActual.size());
  for (int bdx(0), len(bufNamesAllBeforeExp.size()); bdx < len; ++bdx) {
    VERBOSE_CHECK_EQUAL(bufNamesAllBeforeExp[bdx], StringS(std::string(bufNamesAllBeforeActual[bdx]).c_str()));
  }

  dataBuffCap->setS("NamedBuffer.DataType", "DOUBLE_DATA");
  Cosmos::ArrayOfInt uidKeys;
  dataBuffCap->getIarray("PinId.Uid", uidKeys, 0, 0);
  dataBuffCap->setI("PinId.Uid", uidKeys[1]);
  dataBuffCap->setS("NamedBuffer.Create", "TestBuffDbl");

  std::string allBuffsArr[] = {"BufPinMInt", "BufPinMLInt", "MyBufIntPinM", "MyBufIntPinML", "MyBufUnsignedPinM", "MyBufUnsignedPinML", "TestBuffDbl"};
  Cosmos::ArrayOfString bufNamesAllExp(allBuffsArr, sizeof(allBuffsArr)/sizeof(allBuffsArr[0]), false);
  Cosmos::ArrayOfString bufNamesAll;
  dataBuffCap->getSarray("AllBuffers", bufNamesAll, 0, 0);
  VERBOSE_CHECK_EQUAL(bufNamesAllExp.size(), bufNamesAll.size());
  for (int bdx(0), len(bufNamesAll.size()); bdx < len; ++bdx) {
    VERBOSE_CHECK_EQUAL(bufNamesAllExp[bdx].c_str(), std::string(bufNamesAll[bdx]).c_str());
  }
  
  std::string activeBuffsArr[] = {"BufPinMInt", "BufPinMLInt", "MyBufIntPinM", "MyBufIntPinML", "MyBufUnsignedPinM", "MyBufUnsignedPinML"};
  Cosmos::ArrayOfString bufNamesActiveExp(activeBuffsArr, sizeof(activeBuffsArr)/sizeof(activeBuffsArr[0]), false);
  Cosmos::ArrayOfString bufNamesActive;
  dataBuffCap->getSarray("ActiveBuffers", bufNamesActive, 0, 0);
  VERBOSE_CHECK_EQUAL(bufNamesActiveExp.size(), bufNamesActive.size());
  for (int bdx(0), len(bufNamesActive.size()); bdx < len; ++bdx) {
    VERBOSE_CHECK_EQUAL(bufNamesActiveExp[bdx], StringS(std::string(bufNamesActive[bdx]).c_str()));
  }

  Cosmos::CapArea::Pointer dataLinkCap(dataBuffCap->getArea("NamedBuffer.DataLink"));
  double arrDbl[] = {1.1, 2.2, 3.3};
  Cosmos::ArrayOfDouble arrDblExp(arrDbl, sizeof(arrDbl)/sizeof(arrDbl[0]), false);
  dataLinkCap->setDarray("Data", 0, arrDblExp);
  Cosmos::ArrayOfDouble arrDblResult;
  dataLinkCap->getDarray("Data", arrDblResult, 0, 0);
  VERBOSE_CHECK_EQUAL(arrDblExp.size(), arrDblResult.size());
  for (int idx(0), len(arrDblExp.size()); idx < len; ++idx) {
    VERBOSE_CHECK(checkClose(Dig_EvenA, arrDblExp[idx], arrDblResult[idx], 0.0));
  }

  std::string activeBuffsArrAll[] = {"BufPinMInt", "BufPinMLInt", "MyBufIntPinM", "MyBufIntPinML", "MyBufUnsignedPinM", "MyBufUnsignedPinML", "TestBuffDbl"};
  Cosmos::ArrayOfString bufNamesActiveAllExp(activeBuffsArrAll, 7, false);
  Cosmos::ArrayOfString bufNamesActiveAll;
  dataBuffCap->getSarray("AllBuffers", bufNamesActiveAll, 0, 0);
  VERBOSE_CHECK_EQUAL(bufNamesActiveAllExp.size(), bufNamesActiveAll.size());
  for (int bdx(0), len(bufNamesActiveAll.size()); bdx < len; ++bdx) {
    VERBOSE_CHECK_EQUAL(bufNamesActiveAllExp[bdx], StringS(std::string(bufNamesActiveAll[bdx]).c_str()));
  }

  int arrInt32[] = {1, -2, 3, -4};
  Cosmos::ArrayOfInt arrInt32Exp(arrInt32, 4, false);

  short arrInt16[] = {0x4321, 0x4567, 0x0892, 0x0923, 0x1234};
  Cosmos::ArrayOfInt arrInt16Exp(3); //two I16 packed in each int32. odd number rounds up
  std::memcpy(arrInt16Exp.getBuffer(), arrInt16, sizeof(arrInt16));

  char arrInt8[] = {0x43, 0x45, 0x38, 0x09, 0x48};
  Cosmos::ArrayOfOctet arrInt8Exp(5);
  std::memcpy(arrInt8Exp.getBuffer(), arrInt8, sizeof(arrInt8)/sizeof(arrInt8[0]));

  long long arrInt64[] = {0x3210012322222222, 0x3333333300044455};
  Cosmos::ArrayOfLongLong arrInt64Exp(arrInt64, sizeof(arrInt64)/sizeof(arrInt64[0]), false);

  unsigned int arrU32[] = {0, 2, 4, 6, 8};
  Cosmos::ArrayOfInt arrU32Exp(sizeof(arrU32)/sizeof(arrU32[0]));
  std::memcpy(arrU32Exp.getBuffer(), arrU32, sizeof(arrU32));

  unsigned short arrU16[] = {0x1234, 0x4321, 0x2222, 0x3333, 0x2323};
  Cosmos::ArrayOfInt arrU16Exp(3);
  std::memcpy(arrU16Exp.getBuffer(), arrU16, sizeof(arrU16));

  unsigned char arrU8[] = {0x11, 0x22, 0x33, 0x09, 0x48};
  Cosmos::ArrayOfOctet arrU8Exp(5);
  std::memcpy(arrU8Exp.getBuffer(), arrU8, sizeof(arrU8)/sizeof(arrU8[0]));

  unsigned long long arrU64[] = {0x9210012322222222, 0x8833333300044455, 0x7737333300044999};
  Cosmos::ArrayOfLongLong arrU64Exp(3);
  std::memcpy(arrU64Exp.getBuffer(), arrU64, sizeof(arrU64));

  subTestHeader("CAP Area Create Buffers of All Data Types");
  std::vector<NamedBufferCAPTest> tests = {
  //     dataType (string),           dataType (enum),                                        title,             bufName, pinUid, data
    {      "DOUBLE_DATA",      DATABUFF_DOUBLE_DATA,      "NamedBuffer type DOUBLE_DATA with pin",       "TestBuffDbl",      1, arrDblExp},
    {      "DOUBLE_DATA",      DATABUFF_DOUBLE_DATA,        "NamedBuffer type DOUBLE_DATA global", "TestBuffDblGlobal",      0, arrDblExp},
    {      "INT_32_DATA",      DATABUFF_INT_32_DATA,      "NamedBuffer type INT_32_DATA with pin",       "TestBuffI32",      2, Cosmos::ArrayOfDouble(), arrInt32Exp},
    {      "INT_32_DATA",      DATABUFF_INT_32_DATA,        "NamedBuffer type INT_32_DATA global", "TestBuffI32Global",      0, Cosmos::ArrayOfDouble(), arrInt32Exp},
    {      "INT_16_DATA",      DATABUFF_INT_16_DATA,      "NamedBuffer type INT_16_DATA with pin",       "TestBuffI16",      3, Cosmos::ArrayOfDouble(), arrInt16Exp},
    {      "INT_16_DATA",      DATABUFF_INT_16_DATA,        "NamedBuffer type INT_16_DATA global", "TestBuffI16Global",      0, Cosmos::ArrayOfDouble(), arrInt16Exp},
    {       "INT_8_DATA",       DATABUFF_INT_8_DATA,       "NamedBuffer type INT_8_DATA with pin",        "TestBuffI8",      4, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrInt8Exp},
    {       "INT_8_DATA",       DATABUFF_INT_8_DATA,         "NamedBuffer type INT_8_DATA global",  "TestBuffI8Global",      0, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrInt8Exp},
    {      "INT_64_DATA",      DATABUFF_INT_64_DATA,      "NamedBuffer type INT_64_DATA with pin",       "TestBuffI64",      5, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrInt64Exp},
    {      "INT_64_DATA",      DATABUFF_INT_64_DATA,        "NamedBuffer type INT_64_DATA global", "TestBuffI64Global",      0, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrInt64Exp},
    { "UNSIGNED_32_DATA", DATABUFF_UNSIGNED_32_DATA,          "NamedBuffer type UNSIGNED_32_DATA",       "TestBuffU32",      6, Cosmos::ArrayOfDouble(), arrU32Exp},
    { "UNSIGNED_32_DATA", DATABUFF_UNSIGNED_32_DATA,   "NamedBuffer type UNSIGNED_32_DATA global", "TestBuffU32Global",      0, Cosmos::ArrayOfDouble(), arrU32Exp},
    { "UNSIGNED_16_DATA", DATABUFF_UNSIGNED_16_DATA, "NamedBuffer type UNSIGNED_16_DATA with pin",       "TestBuffU16",      7, Cosmos::ArrayOfDouble(), arrU16Exp},
    { "UNSIGNED_16_DATA", DATABUFF_UNSIGNED_16_DATA,   "NamedBuffer type UNSIGNED_16_DATA global", "TestBuffU16Global",      0, Cosmos::ArrayOfDouble(), arrU16Exp},
    {  "UNSIGNED_8_DATA",  DATABUFF_UNSIGNED_8_DATA,  "NamedBuffer type UNSIGNED_8_DATA with pin",        "TestBuffU8",      8, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrU8Exp},
    {  "UNSIGNED_8_DATA",  DATABUFF_UNSIGNED_8_DATA,    "NamedBuffer type UNSIGNED_8_DATA global",  "TestBuffU8Global",      0, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrU8Exp},
    { "UNSIGNED_64_DATA", DATABUFF_UNSIGNED_64_DATA, "NamedBuffer type UNSIGNED_64_DATA with pin",       "TestBuffU64",      9, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrU64Exp},
    { "UNSIGNED_64_DATA", DATABUFF_UNSIGNED_64_DATA,   "NamedBuffer type UNSIGNED_64_DATA global", "TestBuffU64Global",      0, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrU64Exp},
  
  };

  int idx(0), len(tests.size());
  for (auto const &test : tests) {
    if (verboseLevel() >= 3)
      std::cout << "Subtest " << (++idx) << " of " << len << ":  " << test.title << std::endl;
    
    dataBuffCap->setS("NamedBuffer.DataType", test.dataType);
    dataBuffCap->setI("PinId.Uid", test.pinUid);
    dataBuffCap->setS("NamedBuffer.Create", test.bufName);

    for (int ddx(0), len(allDataTypes.size()); ddx < len; ++ddx) {
      DatabuffDataTypeS dataType(allDataTypes[ddx]);
      dataBuffCap->setS("NamedBuffer.DataType", allDataTypeStrings[ddx]);
      dataBuffCap->setI("PinId.Uid", test.pinUid);
      if (dataType == DATABUFF_NON_DATA) {
        dataBuffCap->setS("NamedBuffer.Create", test.bufName); //should do nothing
      }
      else if (primitiveType(dataType) != primitiveType(test.dtype)) {
        CHECK_NEGATIVE(dataBuffCap->setS("NamedBuffer.Create", test.bufName), "ERROR (ValueSyntax): setDataType(): NamedBuffer DataType already set.\nCannot set DataType "+ allDataTypeStrings[ddx] +" for Namedbuffer \""+test.bufName+"\" because it was already set to "+test.dataType);
      }
    }
    dataLinkCap = dataBuffCap->getArea("NamedBuffer.DataLink");
    switch (test.dtype) {
    default: break; 
    case DATABUFF_UNSIGNED_32_DATA:
    case DATABUFF_UNSIGNED_16_DATA:
    case DATABUFF_INT_16_DATA:
    case DATABUFF_INT_32_DATA: {
      dataLinkCap->setIarray("Data", 0, test.intData);
      Cosmos::ArrayOfInt arrIntResult;
      dataLinkCap->getIarray("Data", arrIntResult, 0, 0);
      VERBOSE_CHECK_EQUAL(test.intData.size(), arrIntResult.size());
      for (int idx(0), len(arrIntResult.size()); idx < len; ++idx) {
          VERBOSE_CHECK_EQUAL(test.intData[idx], arrIntResult[idx]);
      }
      break;
    }
    case DATABUFF_UNSIGNED_8_DATA:
    case DATABUFF_INT_8_DATA: {
      dataLinkCap->setOarray("Data", 0, test.octetData);
      Cosmos::ArrayOfOctet arrOctetResult;
      dataLinkCap->getOarray("Data", arrOctetResult, 0, 0);
      VERBOSE_CHECK_EQUAL(test.octetData.size(), arrOctetResult.size());
      for (int idx(0), len(arrOctetResult.size()); idx < len; ++idx) {
          VERBOSE_CHECK_EQUAL(test.octetData[idx], arrOctetResult[idx]);
      }
      break;
    }
    case DATABUFF_UNSIGNED_64_DATA:
    case DATABUFF_INT_64_DATA: {
      dataLinkCap->setLLarray("Data", 0, test.llData);
      Cosmos::ArrayOfLongLong arrLLResult;
      dataLinkCap->getLLarray("Data", arrLLResult, 0, 0);
      VERBOSE_CHECK_EQUAL(test.llData.size(), arrLLResult.size());
      for (int idx(0), len(arrLLResult.size()); idx < len; ++idx) {
        VERBOSE_CHECK_EQUAL(test.llData[idx], arrLLResult[idx]);
      }
      break;
    }
    case DATABUFF_DOUBLE_DATA: {
      dataLinkCap->setDarray("Data", 0, test.dblData);
      Cosmos::ArrayOfDouble arrDblResult;
      dataLinkCap->getDarray("Data", arrDblResult, 0, 0);
      VERBOSE_CHECK_EQUAL(test.dblData.size(), arrDblResult.size());
      for (int idx(0), len(arrDblResult.size()); idx < len; ++idx) {
        VERBOSE_CHECK(checkClose(UTL::FloatM(test.dblData[idx]), UTL::FloatM(arrDblResult[idx]), UTL::FloatM(0.0)));
      }
      break;
    }
    }
  } //end loop capdatatest
  if (verboseLevel() >= 5)
    VERBOSE(dataBuffCap->setS("Display", ""));
}

namespace {
  using LTXC::DataBuffer;

//#define WDSP_DEBUG_BUFF

  // buffResult = buffCapture - buffLoaded
  class BufferExecDiff : public DataBuffer::BufferExec {
  public:
      struct TestData {
          int dataSize;
          //Cosmos::CpuTickTime stag;
          //Cosmos::CpuTickTime etag;
          TestData(): // stag(0), etag(0)
              dataSize(0) {}
      };
      TestData &getTestData(const DataBuffer::PinId &id) {
          Cosmos::Mutex::Lock lock(_mu);
          return timeExecMap[id];
      }
      void clearTestData() {
          Cosmos::Mutex::Lock lock(_mu);
          timeExecMap.clear();
      }

    BufferExecDiff(char const *execName, char const *buffNameResult, char const *buffNameLoaded) :
      DataBuffer::BufferExec(execName), buffNameResult(buffNameResult), buffNameLoaded(buffNameLoaded) {
    }

    // 1. user implements calculation code in self-contained and reentrant userCode()
    void userCode(DataBuffer::BufferHandle &captureh) {
#ifdef WDSP_DEBUG_BUFF
      Cosmos::CpuTickTime timeEnter, timeExit, timeComplete;
#endif
      DataBuffer::PinId const &pinId(captureh.getPinId());
      auto &timElem(getTestData(pinId));
      timElem.dataSize=0;
#ifdef WDSP_DEBUG_BUFF
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      //hwc.getCOut()<<"PThrdId["<<std::hex<<pthread_self()<<std::dec/*<<','<<timeEnter.count()*/<<"]: UserCode";
      hwc.getCOut()<<pinId;
#endif
      if (captureh.isDbl()) { // store result in separate buffNameResult
        double const *capturePtr(captureh.getConstDblArray());
        if (capturePtr) {
          DataBuffer &dataBuffer(DataBuffer::get());
          unsigned const sliceId(captureh.getSliceId());
          DataBuffer::BufferHandle loadedh(dataBuffer.getDataBuffer(buffNameLoaded, pinId));
          loadedh.setSliceId(sliceId);
          double const *loadedPtr(loadedh.getConstDblArray());

          unsigned long long const sliceSize(captureh.getSliceSize()); // 64k*1
          DataBuffer::BufferHandle resulth(dataBuffer.getDataBuffer(buffNameResult, pinId, true, captureh.getDataType()));
          if (!resulth.getNumSlices()) // warning: first time: set array size to avoid UMR with resultPtr
            resulth.setArraySize(sliceSize, captureh.getNumSlices());
          resulth.setSliceId(sliceId);
          double *resultPtr(resulth.getDblArray());

          // 64k per slice of a pin (1 slice), process by chunk of 16k
          unsigned long long const samplesMin(1<<14); // 16k
          unsigned long long samplesAvail(0), ddx(0), samplesRequest(0);
          do {
            samplesRequest = samplesAvail + samplesMin;
            if (samplesRequest > sliceSize)
              samplesRequest = sliceSize;
            // *** Leave timeout at 100ms so this times out under heavy load conditions (EUT nightly)
            //  This way the check in the parent adjusts the expect size so the test passes.
            samplesAvail = captureh.waitForAvailable(samplesRequest, 100e-3, true);
#ifdef WDSP_DEBUG_BUFF
            hwc.getCOut() << ' ' << samplesRequest<<':'<<samplesAvail;
            //hwc.getCOut() << ' ' << *capturePtr<<'-'<<*loadedPtr;
#endif
            if (samplesAvail < samplesRequest) {
#ifdef WDSP_DEBUG_BUFF
              timeExit.tag();
              hwc.getCOut() << " *F* timedout,"<<Cosmos::SecondsValue(timeExit.time(timeEnter)) << std::endl;
#endif
              for (; ddx < sliceSize; ++ddx, ++resultPtr) // avoid UMR
                *resultPtr = UTL_FAIL_VALUE;
              return; // timeout for the slice
            }

            for (; ddx < samplesAvail; ++ddx, ++capturePtr, ++loadedPtr, ++resultPtr)
              *resultPtr = *capturePtr - *loadedPtr;
          } while (samplesRequest < sliceSize);
#ifdef WDSP_DEBUG_BUFF
          timeComplete.tag();
#endif
          resulth.setDataComplete(true); // slice complete
          timElem.dataSize = sliceSize;
        }
      }
#ifdef WDSP_DEBUG_BUFF
      timeExit.tag();
      hwc.getCOut() << ",setDataComplete,"/*<<timeComplete.count()<< ", "*/<<Cosmos::SecondsValue(timeComplete.time(timeEnter))
                    << ", "/*<<timeExit.count()<< ", "*/<<Cosmos::SecondsValue(timeExit.time(timeEnter)) << std::endl;
#endif
    }

  private:
    char const *const buffNameResult;
    char const *const buffNameLoaded;
    Cosmos::Mutex _mu;
    std::map<DataBuffer::PinId, TestData> timeExecMap;
  };
}

TEST(ReadRawBufferExecutionTime)
{
  PrintTestName();

  setExtendedValidation(false);
  RestoreForceHwRead restoreForceHwRead; // WDSP_PR_DATABUFF_READ does not support IsForceHwRead

  unsigned const captureSize(MEMDAT_DEPTH_SIM); // 65536 mem locations (max for simulation) per pin.
  LoadCaptureMemory loadCaptureMemory(captureSize); // LoadCaptureMemory just to use dataM2DLoaded
  UnsignedM1D const offsetM1D(1, 0);
  UnsignedM1D const captureSizeM1D(1, captureSize);
  StringS waveNameS("CaptureBuffer");
  FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
  UnsignedM decimationRatioM(1);
  UnsignedM utpAveragesM(1);
  UnsignedM loopCountM(1);
  UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

  char const *const buffLoadedName("LoadedBuffer");
  VERBOSE(DATABUFF.Write(buffLoadedName, loadCaptureMemory.loadedPinML, loadCaptureMemory.dataM2DLoaded));

  char const *const buffName("ReadRawBufferExecutionTime");
  StringS execNameS("execDiff");
  BufferExecDiff execDiff(execNameS, buffName, buffLoadedName);
  NamedBuffer::NamedBufferSupp &buffSup(NamedBuffer::NamedBufferSupp::get());
#ifdef WDSP_DEBUG_BUFF
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
#endif

  std::cout<<" NumSubTestLoops="<<numSubTestCaptures<<std::endl;
    
  std::vector<Sites> sites  = { SITE_1, (SITE_1 + SITE_3), (SITE_1 + SITE_2 + SITE_3 + SITE_4) };
  std::vector<PinML> pinMLs = { Dig_OddA, Dig_A };
  for (auto const &site : sites) {
    SiteSetRestore siteSetRestore(site);
    for (auto const &pinML : pinMLs) {
      std::ostringstream ss;
      ss << "ReadRawBuffer captureSize " << captureSize << " site(s) " << site << " pin(s) " << pinML;
      subTestHeader(ss.str());

      // DefineWaveform
      DefineWaveform defineWaveform(waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

      // 4. user defines a SettingsBuffer and stuffs it with setup info needed for calculation
      // 5. user defines a ReferenceBuffer and stuffs it with reference data needed for calculation
      // 6. user assigns the named CaptureBuffer to the instrument readback engine
      // 7. user sets up test
      // Prepare
      int numPins(pinML.GetNumPins());
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      TestTimeHelper testTimeHelper(ss.str());
      for (int idx(0); idx < numSubTestCaptures; ++idx) {
        // 2. user defines a named CaptureBuffer with associated pins
        VERBOSE(DATABUFF.ReleaseStorage(waveNameS));
        VERBOSE(DATABUFF.ReleaseStorage(buffName));
        // 3. user assigns a named ExecObject to the named CaptureBuffer
        VERBOSE(DATABUFF.AssignExecObject(waveNameS, execNameS, DATABUFF_PER_PIN)); // ReleaseStorage clears assigned object
        execDiff.clearTestData();
        UnsignedM1D countM1D;
        testTimeHelper.StartTimer();
        Cosmos::CpuTickTime tag1;
        for (int pdx(0); pdx < numPins; ++pdx) {
          UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offsetM1D, captureSizeM1D, loadCaptureMemory.dataM2DLoaded, DSP_DATA_TYPE_ALL, false /*enablefir*/);
          //ExecutionTime execTime("ReadRawBuffer UTL_DSP_PR_DATABUFF_READ");
          dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pinML[pdx], st); // timed capture thus no VERBOSE
          // 8. user executes test. The named ExecObject is started in a thread (per pin per slice) when the CaptureData becomes available
          // 9. The named ExecObject does the calculation and puts data into result buffers. ExecObject accesses the SettingsBuffer and ReferenceBuffer during the caculation process.
          dspPM->WriteProperty(UTL_DSP_PR_DATABUFF_READ, pinML[pdx], UTL_DSP_DATABUFF_READ_STRUCT(UTL_DSP_DATABUFF_READ_TASK, waveNameS));
        }
         // 10. User waits for result buffers to become available and reads them
          //ExecutionTime execTime("ReadRawBuffer WaitForData");
          Cosmos::CpuTickTime tb4;
          countM1D = DATABUFF.WaitForData(buffName, pinML, 1.0); // timed capture thus no VERBOSE
          Cosmos::CpuTickTime taf;
        
        testTimeHelper.StopTimer();

        int errPins(0);
        UnsignedM1D expectSizeM1D(pinML.GetNumPins(), captureSize);
        utl_IPinML ipins(UTL_GetInternalPinML(pinML));
        utl_IPinMLIter pItr;
        utl_IRWUnsignedM1DIter expItr(expectSizeM1D, pItr);
        for(pItr = ipins.Begin(); !pItr.End(); ++pItr) {
            unsigned esize(execDiff.getTestData(buffSup.getPinId(*pItr)).dataSize);
            *expItr = esize;
            if (esize != captureSize) errPins++;
        }
        VERBOSE_CHECK_EQUAL(pinML, expectSizeM1D, countM1D);
        // This check is for debug only to validate under heavy load conditions we see data timeouts.  
        //VERBOSE_CHECK_EQUAL(0, errPins); // Normal usage would set the timeout value larger than 100e-3.
#ifdef WDSP_DEBUG_BUFF
        //hwc.getCOut() << "WaitForData b4 "<<tb4.count() << " af "<<taf.count() << ' ' <<Cosmos::SecondsValue(taf.time(tb4)) << ' ' << countM1D << std::endl;
#endif
        // TODO check buffer result
        FloatM2D rDataFloatM2D;
        VERBOSE(DATABUFF.Read(buffName, pinML, rDataFloatM2D));
        if (captureSize == countM1D) // no need to check if size already failed
          VERBOSE_CHECK(checkClose(pinML, 0.0, rDataFloatM2D, 0.0));
      }
      testTimeHelper.Display();
    }
  }
  VERBOSE(DATABUFF.Delete(buffLoadedName));
  VERBOSE(DATABUFF.Delete(waveNameS));
  VERBOSE(DATABUFF.Delete(buffName));
  VERBOSE(InitAtEndOfTestBlock());
  setExtendedValidation(true);
}
