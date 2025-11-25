#pragma once
////////////////////////////////////////////////////////////////////////////////
// File:        DcvMemory.h
//
// This is a generic Memory routine that will test a memory.
// This routine requires the memory info (dcvMemoryInfo) structure be filled
// by the caller and the routine will do the rest. Here is how to use it
//
//   //Get all pins that match the Hardware Type Attribute in Task Description
//   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
//
//   // Here we are using the pin filter for registers/hydrants to select the first available pin in the group of 32. ie: it will change a list of pins from 0,1,2,3,4,5,..96 to 0,32,64, 96
//   // We only need one pin for every 32 pins group. See the pinfilter.h for more details on using the filter
//   PinGroupFilter filtByGrp32(taskConfiguredIPinML, 32);// filter the pins to group of 32 (ie: 0,32,64, 96,..)
//   utl_IPinML pinInfoByGrp32(filtByGrp32.PinMLGroup());
//
//   dcvMemoryInfo dcvMemoryInfoArr[]={{ memName, regAddress, regData, testID, pinsToTest_IpinMl, regAddress_Msk, regAddress_Wprtct, regData_Msk, regData_Wprtct, startAddrToTest, lengthOfAddressToTest, addressInc,        patternsToTest[NUMOFPAT], numberOfFailsToDlog, numberOfPassesToDlog }};
//   dcvMemoryInfo dcvMemoryInfoArr[]={{  "Mem1",       0x10,    0x20,  10000,    pinInfoByGrp32,          0x3ff,             0x200,         0x2,            0x3,               0,                 0x300,          5, {true,true,true,true,true,true},                  30,                   30 },
//                                     {  "Mem2",       0x10,    0x20,  10000,    pinInfoByGrp32,            0x1,               0x1,         0x2,            0x3,               0,                 0x300,          5, {true,true,true,true,true,true},                  30,                   30 }};
//   patternsToTest[NUMOFPAT] is the patterns that will be tested set is to true to test it. Here is the order: { All_1, All_0, 5a, a5,  prime13, prime13_not }
//
//   dcvMemory testdcvMemory(dcvMemoryInfoArr[0]);
//
//   testdcvMemory.doMemTest();
//
//
//
////////////////////////////////////////////////////////////////////////////////

#include "dev/PinSupport.h"               // for utl_IPinML

#include <string>

namespace LTXC {

namespace Core {
  class Register;
};

namespace DCVAPI {

#define NUMOFPAT 6         // number of patterns. All_1, All_0,5a,a5,prime13,prime13_not
#define NUMOFPRIME13 13

struct dcvMemoryInfo {
  std::string memName;            // Mem Name
  int regAddress;                 // Addressing Register ID
  int regData;                    // Data Register ID

  int testID;
  utl_IPinML pinsToTest;          // prefiltered pins to test

  int regAddress_Msk;             // mask address
  int regAddress_Wprtct;          // Address Write protect
  int regData_Msk;                // mask data
  int regData_Wprtct;             // Data Write protect
  int segNum;                     // Segment number
  int regFmt;                     // 0 is a bus reg, others are resource reg

  unsigned startAddrToTest;       // start location index to test
  unsigned lengthOfAddressToTest; // length of indexes to test
  int addressInc;                 // Address increments. If 0 then Auto-inc otherwise write reg for every Address.
  bool patternsToTest[NUMOFPAT];  // All_1, All_0, 5a, a5,  prime13, prime13_not
  int numberOfFailsToDlog;        // number of fails to datalog.
  int numberOfPassesToDlog;       // number of passes to datalog.
};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
class dcvMemory
{
public:
  dcvMemory(dcvMemoryInfo memInfo);
  ~dcvMemory();

  bool doMemTest();
private:
  enum patToTestEnum{ All_1, All_0, ALT_5a, ALT_a5,  PRIME13, PRIME13_not };
  int _prime13Pat[NUMOFPRIME13];
  dcvMemoryInfo memCtxt; // memory information to test.

  bool accessMem(patToTestEnum patToTest, LTXC::Core::Register &reg, int slot, int channel, int addrInc, int &numOfFailsPerPin, int &numOfTestsPerPin, bool isWrite);
  int numOfFails; // total number of fails for this memory
  bool _autoInc;

  int verbose; // Controls debug output, 0 = off

 protected:
  virtual int getChannelToLog(int instrumentRelativeId) { return instrumentRelativeId;}

};
}; // end namespace LTXC
};// end namespace DCVAPI
// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
