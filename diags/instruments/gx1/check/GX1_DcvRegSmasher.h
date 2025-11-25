#pragma once
/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/


// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

////////////////////////////////////////////////////////////////////////////////
// File:        GX1_DcvRegSmasher.h
//
// This is a generic Register test routine that will test a list of registers.
// This routine requires the reg information (dcvRegInfo) structure be filled
// by the caller and the routine will do the rest. Here is how to use it:
//
// // Here we are using the pin filter for registers to select the first available pin in the group of 32.ie: it will change a list of pins from 0,1,2,3,4,5,..96 to 0,32,64, 96
// // We only need one pin for every 32 pins group. See the pinfilter.h for more details on using the filter
//	PinGroupFilter filtByGrp32(taskConfiguredIPinML, 32);
//	utl_IPinML pinInfoByGrp32(filtByGrp32.PinMLGroup());
//
//  Using the xml_to_regTest.pl script to generate a structure ie: phxRegInfo
//
//                dcvRegInfo regInfo={pinInfoByGrp32,SDU_REGTEST[regCnt].regName,  SDU_REGTEST[regCnt].regNum,  SDU_REGTEST[regCnt].wrMask,SDU_REGTEST[regCnt].weMask, segNumtestID, {true,true,true}};
//                dcvRegInfo regInfo={pinInfoGrp, 
//                        PHX_MP1_REGTEST[regCnt].regName,  
//                        PHX_MP1_REGTEST[regCnt].regNum,  
//                        PHX_MP1_REGTEST[regCnt].wrMask,
//                        PHX_MP1_REGTEST[regCnt].weMask,
//                        PHX_MP1_REGTEST[regCnt].segNum,
//                        PHX_MP1_REGTEST[regCnt].regFmt,
//                        testID, 
//                        {true,true,true}};
//
//                testDcvReg.addReg(regInfo);
//                testDcvReg.doRegTest(<testMethod>); // test method is an enum of "SkipCrossTalkCheck", "UseDmaOnOtherPins" or  "UseSingleReadPerRsrc" if no parameter is passed-in the default would be use Dma.
//
//
//
////////////////////////////////////////////////////////////////////////////////

#include <string>
#include <vector>

// Forward declaration.
class utl_IPinML;

namespace LTXC {

namespace Core {
  class Register;
  class Resource;
  class HWContext;
};

namespace DCVAPI {

enum testMethodEnumSmasher{ SkipCrossTalkCheckSmasher=0,    // check for cross tack between pins
                 UseDmaOnOtherPinsSmasher, // When checking for crossTalk, use Dma when testing other pins 
                 UseSingleReadPerRsrcSmasher}; // When checking for crossTalk, read one resource at a time. This method is slow.


#define REGNUMOFPATSmasher 1         // number of patterns. Random

struct dcvRegInfoSmasher{
  utl_IPinML *pinsToTest;     // prefiltered pins to test
  std::string regName;            // Register Name
  int regAddress;            // Addressing Register ID
  int reg_Msk;               // mask address
  int reg_Wprtct;            //  Write protect
  int segNum;                 // Segment number
  int regFmt;                 // if equal 1 or above it a resource register (if equal 0 it is a bus reg)
  int testID;                // for dlog test id
  bool patternsToTest[REGNUMOFPATSmasher];    // All_Random
};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
class dcvRegSmasher
{
public:
  dcvRegSmasher();
  ~dcvRegSmasher();

  void addReg(dcvRegInfoSmasher regInfo); //to override the default prime13
  bool doRegTest(int seed, testMethodEnumSmasher tMethod=UseDmaOnOtherPinsSmasher);
  dcvRegInfoSmasher getReg(int i);
	// Return the number of elements in the register list
	int getRegListSize() { return m_regListCtxt.size(); }
	// Remove the most recently added register definition
	void removeLastReg() { m_regListCtxt.pop_back(); }

  unsigned int verbose;

protected:
  // A recovery function must be implemented in the derived class, but it may be empty.
  virtual bool recoverReg(int slot, LTXC::Core::Register &reg, Core::HWContext &hwc) = 0;
	// This tests a single register (with all resources, if applicable).
  bool doWriteRead(Core::Register &reg, Core::HWContext &hwc, int regNum, int slot, int channel, int segNum);
  bool doReadOtherDma(Core::Register &reg, Core::Resource &rsrc, Core::HWContext &hwc, int regNum, int slot, int channel);
  bool doReadOther(Core::Register &reg, Core::Resource &rsrc, Core::HWContext &hwc, int regNum, int slot, int channel);

private:
  enum patToTestEnum{ All_Random};

  std::vector <dcvRegInfoSmasher> m_regListCtxt; // Reg information to test.

  int _Expected_Participate;
  
  int numOfFails; // total number of fails
  int _seed;
};
}; // end namespace DCVAPI 
};// end namespace LTXC 
// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
