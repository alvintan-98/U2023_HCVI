
/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_MemoryTest.cpp
//
// Purpose: Contains MPT Memory Test definition.
//
// History:
//          09/25/2012 Ming Fu.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "MPT_MemoryTest.h"  //class definition.
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs
#include "dev/DcvMemory.h"
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                  // for GenericDlog::
#include "MPT_Check_TestID_Registry.h"    // for MPT_ck_Registry

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/instrument_generic/generic/Instrument.h"         // for Instrument
#include "dev/UTLDriverManager.h"                               // for UTL_DRIVER_MANAGER

#define MPT_SEGNUM_0    0
#define MPT_SEGNUM_1    1
#define MPT_REGFMT_0    0
#define MPT_REGFMT_12   12

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter and dcvMemory
using namespace DCV;  //for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace std;

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  
  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
}
/***************************************************************************
** XPAT SODIMM Memory Test
****************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_XpatMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool dlogPassed(true);
    int memInc=0x64000, numOfPrints=5;
    unsigned startAddr=0x0, length=0x3fffffff;

    utl_IPinML pinToTest;
    dcvMemoryInfo sodimmMemInfo;

    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("XPAT Sodimm Memory");

    // Get parameters from SMC+
    if (!DiagSupportLib::GetCharParameter("StartAddr", startAddr) ||
        !DiagSupportLib::GetCharParameter("Length", length)       ||
        !DiagSupportLib::GetCharParameter("Inc", memInc)          ||
        !DiagSupportLib::GetCharParameter("NumOfPrints", numOfPrints))
    { 
        // use default values
    }

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    sodimmMemInfo.memName               = "XPAT SODIMM";
    sodimmMemInfo.regAddress            = CLC_PTR;
    sodimmMemInfo.regData               = CLC_DAT_1;
    sodimmMemInfo.testID                = 20000;    
    sodimmMemInfo.pinsToTest            = pinInfoGrpBy0;    
    sodimmMemInfo.regAddress_Msk        = 0x3fffffff;  // test both DC and FC sections
    sodimmMemInfo.regAddress_Wprtct     = 0;    
    sodimmMemInfo.regData_Msk           = CLC_DAT_1_DATA;    
    sodimmMemInfo.regData_Wprtct        = 0x0;    
    sodimmMemInfo.segNum                = MPT_SEGNUM_1;    
    sodimmMemInfo.regFmt                = MPT_REGFMT_0;    
    sodimmMemInfo.startAddrToTest       = startAddr; 
    sodimmMemInfo.addressInc            = memInc; 
    sodimmMemInfo.numberOfFailsToDlog   = 10; 
    sodimmMemInfo.numberOfPassesToDlog  = numOfPrints;    
    if (isSim()) {
        sodimmMemInfo.lengthOfAddressToTest = 1;    
    } else {
        sodimmMemInfo.lengthOfAddressToTest = length;
    }
    for (int i=0; i<NUMOFPAT; i++) {
        sodimmMemInfo.patternsToTest[i] = true;  
    }

    dcvMemory testXpatMemory(sodimmMemInfo);
    testXpatMemory.doMemTest();

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/***************************************************************************
** MPAT SODIMM Memory Test
****************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_MpatMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool dlogPassed(true);  
    int  memInc=0x64000, numOfPrints=5;
    unsigned startAddr=0x0, length=0x3fffffff;

    utl_IPinML pinToTest;
    dcvMemoryInfo sodimmMemInfo;

    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("MPAT Sodimm Memory");

    // Get parameters from SMC+
    if (!DiagSupportLib::GetCharParameter("StartAddr", startAddr) ||
        !DiagSupportLib::GetCharParameter("Length", length)       ||
        !DiagSupportLib::GetCharParameter("Inc", memInc)          ||
        !DiagSupportLib::GetCharParameter("NumOfPrints", numOfPrints))
    { 
        // use default values
    }

    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    sodimmMemInfo.memName               = "MPAT SODIMM";
    sodimmMemInfo.regAddress            = TXR_DIR_ADR;
    sodimmMemInfo.regData               = TXR_DIR_DAT;
    sodimmMemInfo.testID                = 30000;    
    sodimmMemInfo.pinsToTest            = pinInfoGrpBy0; 
    sodimmMemInfo.regAddress_Msk        = TXR_DIR_ADR_ADDR;   
    sodimmMemInfo.regAddress_Wprtct     = 0x0;    
    sodimmMemInfo.regData_Msk           = TXR_DIR_DAT_BITS;     
    sodimmMemInfo.regData_Wprtct        = 0x0;      
    sodimmMemInfo.segNum                = MPT_SEGNUM_1;    
    sodimmMemInfo.regFmt                = MPT_REGFMT_0;    
    sodimmMemInfo.startAddrToTest       = startAddr; 
    sodimmMemInfo.addressInc            = memInc; 
    sodimmMemInfo.numberOfFailsToDlog   = 10;
    sodimmMemInfo.numberOfPassesToDlog  = numOfPrints;    
    if (isSim()) {
        sodimmMemInfo.lengthOfAddressToTest = 1;    
    } else {
        sodimmMemInfo.lengthOfAddressToTest = length;
    }
    for (int i=0; i<NUMOFPAT; i++) {
        sodimmMemInfo.patternsToTest[i] = true;  
    }

    dcvMemory testMpatMemory(sodimmMemInfo);
    testMpatMemory.doMemTest();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

///////////////////////////////////////////////////////////////////////////
// FPGA Internal Memory Test
///////////////////////////////////////////////////////////////////////////
#define numOfPat     3   // patterns: All_1, Alt_5a, Alt_a5
#define numOfWords   3   // number of words per entry

/************************************************************************
 * Structure for memory info
 ************************************************************************/
typedef struct {
  string memName;               // Memory Name
  int regAddr;                  // Addressing Register ID
  int regData;                  // Data Register ID 
  int testID;
  utl_IPinML pinsToTest;        // prefiltered pins to test
  int regAddr_Msk;              // mask address
  int regAddr_Wprtct;           // Address Write protect
  int regData_Msk[numOfWords];  // mask data
  int regData_Wprtct;           // Data Write protect
  int segNum;                   // Segment number
  int regFmt;                   // 0 is a bus reg, others are resource reg
  int startAddrToTest;          // start location index to test
  int lenOfAddrToTest;          // length of indexes to test
  int addressInc;               // Address increments. If 0 then Auto-inc 
                                // otherwise write reg for every Address.
  bool patToTest[numOfPat];     // All_1, Alt_5a, Alt_a5
  int numOfFailsToDlog;         // number of fails to datalog.
  int verbose;                  // debug level
} MemoryInfo_t;

/************************************************************************
 * class for memory test
 ************************************************************************/
class dcvMem
{
  public:
    dcvMem(MemoryInfo_t memInfo);
   ~dcvMem();

    bool doMemoryTest();

  private:
    enum patToTestEnum {All_1, Alt_5a, Alt_a5};
    MemoryInfo_t memCtxt; // memory information to test.

    bool accessMem(patToTestEnum patToTest, LTXC::Core::Register &reg, 
                   int slot, int channel, int addrInc, int &numOfFailsPerPin,
                   bool isWrite, int verbose);
    int numOfFails; // total number of fails for this memory
    bool _autoInc;
};

/************************************************************************
 * class for memory test
 ************************************************************************/
dcvMem::dcvMem(MemoryInfo_t memInfo)
{
  memCtxt.memName          = memInfo.memName; 
  memCtxt.regAddr          = memInfo.regAddr; 
  memCtxt.regData          = memInfo.regData;  
  memCtxt.testID           = memInfo.testID;    
  memCtxt.pinsToTest       = memInfo.pinsToTest;
  memCtxt.regAddr_Msk      = memInfo.regAddr_Msk;
  memCtxt.regAddr_Wprtct   = memInfo.regAddr_Wprtct;
  memCtxt.regData_Wprtct   = memInfo.regData_Wprtct;
  memCtxt.segNum           = memInfo.segNum;
  memCtxt.regFmt           = memInfo.regFmt;
  memCtxt.startAddrToTest  = memInfo.startAddrToTest;
  memCtxt.lenOfAddrToTest  = memInfo.lenOfAddrToTest;
  memCtxt.addressInc       = memInfo.addressInc;
  memCtxt.numOfFailsToDlog = memInfo.numOfFailsToDlog;
  memCtxt.verbose          = memInfo.verbose;

  for (int i=0; i<numOfWords; i++) {
    memCtxt.regData_Msk[i] = memInfo.regData_Msk[i];
  }
  
  for (int i=0; i< numOfPat; i++) {
    memCtxt.patToTest[i]   = memInfo.patToTest[i];
  }

  numOfFails=0;
  _autoInc = (memCtxt.addressInc == 0); // addressInc = 0 means auto inc.
}

dcvMem::~dcvMem()
{
  // Nothing to do here.
}

/************************************************************************
 * Access Memory
 ************************************************************************/
bool dcvMem::accessMem(patToTestEnum patToTest, LTXC::Core::Register &reg, 
                       int slot, int channel, int addrInc, 
                       int &numOfFailsPerPin, bool isWrite, int verbose) 
{
  bool status=true;
  char dlogMsg[128];  
  int  wrData[numOfWords], rdData[numOfWords];
  int  pattern[numOfWords];

  for (int wordNum=0; wordNum<numOfWords; wordNum++) 
  {
    switch (patToTest)  {
      case All_1 :
        pattern[wordNum] = 0xffffffff;
        wrData[wordNum]  = pattern[wordNum] & memCtxt.regData_Msk[wordNum];
        break ;
      case Alt_5a  :
        pattern[wordNum] = 0x5a5a5a5a;      
        wrData[wordNum]  = pattern[wordNum] & memCtxt.regData_Msk[wordNum] ;
        break ;
      case Alt_a5  :
        pattern[wordNum] = 0xa5a5a5a5;      
        wrData[wordNum]  = pattern[wordNum] & memCtxt.regData_Msk[wordNum] ;
        break ;
		  default:
        break ;
    } 
  }

  reg.write(memCtxt.regAddr, 
           ((memCtxt.startAddrToTest & memCtxt.regAddr_Msk) | 
             memCtxt.regAddr_Wprtct));

  // Loop on all address indexes. 
  for (int idx=memCtxt.startAddrToTest, cnt=0; 
      (cnt < memCtxt.lenOfAddrToTest) && (idx >= 0); 
      idx += addrInc, cnt += abs(addrInc))
  {
    if (!_autoInc) {
      reg.write(memCtxt.regAddr, 
               ((idx & memCtxt.regAddr_Msk) | memCtxt.regAddr_Wprtct));
    }

    if (isWrite) {
      for (int wordNum=0; wordNum<numOfWords; wordNum++) {
        reg.write(memCtxt.regData, wrData[wordNum] | memCtxt.regData_Wprtct);
      }
    } else {
      for (int wordNum=0; wordNum<numOfWords; wordNum++) {
        rdData[wordNum]=reg.read(memCtxt.regData);
      }

      for (int wordNum=0; wordNum<numOfWords; wordNum++) 
      {
        if (wrData[wordNum] == rdData[wordNum]) 
        {
          // Debug display
          if (verbose) {
            sprintf(dlogMsg, "Indx 0x%04X (word %d)", 
                    (idx & memCtxt.regAddr_Msk), wordNum);
            DCV::GenericDlog::DLog(
                abs(memCtxt.testID),    //const int testID
                slot,                   //const int slot
                channel,                //const int channel
                rdData[wordNum],        //const double value
                wrData[wordNum],        //const double expected
                wrData[wordNum],        //const double loLimit
                wrData[wordNum],        //const double hiLimit
                DCV::DLOG_SCALE_NONE,   //const displayScaling
                DCV::DLOG_UNIT_HEX32,   //const baseUnit
                dlogMsg,                //const char *comment
                0                       //const int numDigits=6,
                ); 
          }
        }

        // Dlog
        if (wrData[wordNum] != rdData[wordNum]) 
        {
          ++numOfFailsPerPin;
          //if (numOfFailsPerPin < memCtxt.numOfFailsToDlog) {
            sprintf(dlogMsg, "Indx 0x%04X (word %d)", 
                  (idx & memCtxt.regAddr_Msk), wordNum);
            status=false;

            //dlog fail 
            DCV::GenericDlog::DLog(
                abs(memCtxt.testID),  //const int testID
                slot,                 //const int slot
                channel,              //const int channel
                rdData[wordNum],      //const double value
                wrData[wordNum],      //const double expected
                wrData[wordNum],      //const double loLimit
                wrData[wordNum],      //const double hiLimit
                DCV::DLOG_SCALE_NONE, //const displayScaling
                DCV::DLOG_UNIT_HEX32, //const baseUnit
                dlogMsg,              //const char *comment
                0                     //const int numDigits=6,
                );               
          //}
        }    
      }
    } //doing read
  } //for (int idx= memCtxt.startAddrToTest

  return status;
}

/************************************************************************
 * Run Memory Test
 ************************************************************************/
bool dcvMem::doMemoryTest()
{
  bool status=true;
  char dlogMsg[128];
  int  slot=0, channel=0;
  patToTestEnum patToTest;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());
   
  const Core::Resource rsrc(memCtxt.pinsToTest.GetFilteredTesterBusResource());

  int addrInc = _autoInc ? 1: memCtxt.addressInc;

  //loop on all resources.
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
  {
    slot    = rItr.getSlotId();
    channel = rItr.getInstrRelativeId();

    // For bus registers: set the right segment
    if (memCtxt.regFmt == 0) {
      Instrument *instr(TesterBus::InstrumentTable::getInstrumentTable()
                                     .getInstrument(slot));
      if (instr) {
        RegisterBus &regBus(instr->getRegisterBusByIndex(memCtxt.segNum));
        reg.setRegisterBus(regBus);   
      }
      
      // For resource registers: push resource into the context for access.
    } else {
      HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());        
      HWContext::ResourcePusher pushit(hwc,*rItr );
    }

    // loop on all patterns
    for (int patNum=0; patNum<numOfPat; patNum++)
    {
      int numOfFailsPerPin=0;
      int numOfPasses = 0;

      if (memCtxt.patToTest[patNum]) {
        patToTest=(patToTestEnum)patNum;

        // true = write memory
        status &= accessMem(patToTest, reg, slot, channel, addrInc, 
                          numOfFailsPerPin, true,  memCtxt.verbose);

        // false = read memory and dlog errors
        status &= accessMem(patToTest, reg, slot, channel, addrInc, 
                          numOfFailsPerPin, false,  memCtxt.verbose);

        numOfPasses = memCtxt.lenOfAddrToTest - numOfFailsPerPin;
        sprintf(dlogMsg, "Total num of passes for pattern %d", patToTest);

        DCV::GenericDlog::DLog(
            abs(memCtxt.testID)+40,  //const int testID
            slot,                    //const int slot
            channel,                 //const int channel
            numOfPasses,             //const double value
            memCtxt.lenOfAddrToTest, //const double expected
            memCtxt.lenOfAddrToTest, //const double loLimit
            memCtxt.lenOfAddrToTest, //const double hiLimit
            DCV::DLOG_SCALE_NONE,    //const displayScaling
            DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
            dlogMsg,                 //const char *comment
            0                        //const int numDigits=6,
        ); 
      } //if (memCtxt.patToTest[patNum])
    } //for (int i=0; i<N
  }

  return status;
}


/***************************************************************************
** MPAT AUX Vector Memory Test:
****************************************************************************/
// It requires 3 address locations to store each AUX_MEM entry in the memory.
// It is defined as follows:
//    0: vec_data[15:0], 2'b00, PE[6:0][Alt-Central-En, Central-En]
//    1: vec_data[47:16]
//    2: 5'h00, ALIG2DAT, DCON, FCON, vec_data[71:48]
// Note: The AUX_MEM_P will auto increment after each 3 writes.
//--------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus MPT_AuxMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool dlogPassed(true); 
    int startAddr=0x0, length=0x1800/3, memInc=0;  
    int verbose=0;
    utl_IPinML pinToTest;
    MemoryInfo_t memInfo;

    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("MPAT Internal AUX Memory");

    // Get parameters from SMC+
    if (!DiagSupportLib::GetCharParameter("StartAddr", startAddr) ||
        !DiagSupportLib::GetCharParameter("Length", length)   ||
        !DiagSupportLib::GetCharParameter("Inc", memInc)) 
    { 
        // use default values
    }
    
    // Get verbose parameter
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    
    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    // Fill out the memory structure
    memInfo.memName            = "AUX_MEM";
    memInfo.regAddr            = AUX_MEM_P;
    memInfo.regData            = AUX_MEM_DAT0;
    memInfo.testID             = 30000;    
    memInfo.pinsToTest         = pinInfoGrpBy0; 
    memInfo.regAddr_Msk        = AUX_MEM_P_PTR;   
    memInfo.regAddr_Wprtct     = AUX_MEM_P_PTR_WE;    
    memInfo.regData_Wprtct     = 0x0;      
    memInfo.segNum             = MPT_SEGNUM_1;    
    memInfo.regFmt             = MPT_REGFMT_0;    
    memInfo.startAddrToTest    = startAddr; 
    memInfo.addressInc         = memInc; 
    memInfo.numOfFailsToDlog   = 10; 
    memInfo.verbose            = verbose;

    for (int wordNum=0; wordNum<numOfWords; wordNum++) 
    {
      if (wordNum == 0) {
        memInfo.regData_Msk[wordNum] = AUX_MEM_DAT0_DATA & 0xffff3fff;  
      } else if (wordNum == 2) {
        memInfo.regData_Msk[wordNum] = AUX_MEM_DAT0_DATA & 0x0fffffff;  
      } else {
        memInfo.regData_Msk[wordNum] = AUX_MEM_DAT0_DATA;
      }
    }

    if (isSim()) {
        memInfo.lenOfAddrToTest = 2;    
    } else {
        memInfo.lenOfAddrToTest = length;
    }
    for (int i=0; i<numOfPat; i++) {
        memInfo.patToTest[i] = true;  
    }

    dcvMem testAuxMemory(memInfo);
    testAuxMemory.doMemoryTest();

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

/***************************************************************************
** MPAT IOS Map Memory Test
****************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_IosMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool dlogPassed(true);  
    int startAddr=0x0, length=0x600/3, memInc=0;   
    int verbose=0;
    utl_IPinML pinToTest;
    MemoryInfo_t memInfo;

    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("MPAT Internal IOS Memory");

    // Get parameters from SMC+
    if (!DiagSupportLib::GetCharParameter("StartAddr", startAddr) ||
        !DiagSupportLib::GetCharParameter("Length", length)   ||
        !DiagSupportLib::GetCharParameter("Inc", memInc)) 
    { 
        // use default values
    }
    
    // Get verbose parameter
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    
    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, MPT_REGFMT_0);
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    // Fill out the memory structure
    memInfo.memName            = "IOS_MAP";
    memInfo.regAddr            = IOS_MAP_P;
    memInfo.regData            = IOS_MAP_DAT0;
    memInfo.testID             = 40000;    
    memInfo.pinsToTest         = pinInfoGrpBy0; 
    memInfo.regAddr_Msk        = IOS_MAP_P_PTR;   
    memInfo.regAddr_Wprtct     = IOS_MAP_P_PTR_WE;    
    memInfo.regData_Wprtct     = 0x0;      
    memInfo.segNum             = MPT_SEGNUM_1;    
    memInfo.regFmt             = MPT_REGFMT_0;    
    memInfo.startAddrToTest    = startAddr; 
    memInfo.addressInc         = memInc; 
    memInfo.numOfFailsToDlog   = 10; 
    memInfo.verbose            = verbose;

    for (int wordNum=0; wordNum<numOfWords; wordNum++) 
    {
      if (wordNum == 0) {
        memInfo.regData_Msk[wordNum] = IOS_MAP_DAT0_DATA & 0xffff3fff;  
      } else if (wordNum == 2) {
        memInfo.regData_Msk[wordNum] = IOS_MAP_DAT0_DATA & 0xffffff;  
      } else {
        memInfo.regData_Msk[wordNum] = IOS_MAP_DAT0_DATA;
      }
    }

    if (isSim()) {
        memInfo.lenOfAddrToTest = 2;    
    } else {
        memInfo.lenOfAddrToTest = length;
    }
    for (int i=0; i<numOfPat; i++) {
        memInfo.patToTest[i] = true;  
    }

    dcvMem testIosMemory(memInfo);
    testIosMemory.doMemoryTest();

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
