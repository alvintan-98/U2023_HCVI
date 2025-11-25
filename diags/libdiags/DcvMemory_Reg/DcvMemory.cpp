////////////////////////////////////////////////////////////////////////////////
// File:        DcvMemory.cpp
//
//
////////////////////////////////////////////////////////////////////////////////


#include <iostream>

//#include "UnisonDiag.h"

#include "dev/DcvMemory.h"

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h" // For instrument table access.
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument

#include "genericDlog.h"                  // for GenericDlog::
// the following 2 calls should be called from the individual checker
// m_dlog->useRegistry(MPT_ck_Registry);
//  m_dlog->DLogTestTitle("MPT Memory Test");
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
 
using namespace LTXC;
using namespace DCVAPI;
using namespace UTL;


// ************************************************************************

dcvMemory::dcvMemory(dcvMemoryInfo memInfo)
  : numOfFails(0)
  , _autoInc(memInfo.addressInc ==0) // if address increment is 0 then assume auto inc.
  , verbose(0)
{
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  memCtxt.memName = memInfo.memName;        // memory Name
  memCtxt.regAddress = memInfo.regAddress;            // Addressing Register ID
  memCtxt.regData = memInfo.regData;               // Data Register ID
  memCtxt.testID = memInfo.testID;    //  test id
  memCtxt.pinsToTest = memInfo.pinsToTest;    // prefiltered pins to test

  memCtxt.regAddress_Msk = memInfo.regAddress_Msk;        // mask address
  memCtxt.regAddress_Wprtct = memInfo.regAddress_Wprtct;        // Address Write protect
  memCtxt.regData_Msk = memInfo.regData_Msk;           // mask data
  memCtxt.regData_Wprtct = memInfo.regData_Wprtct;        // Data Write protect
  memCtxt.segNum = memInfo.segNum;
  memCtxt.regFmt = memInfo.regFmt;

  memCtxt.startAddrToTest = memInfo.startAddrToTest;       // start location index to test
  memCtxt.lengthOfAddressToTest = memInfo.lengthOfAddressToTest; // length of indexes to test
  memCtxt.addressInc = memInfo.addressInc;            // Address increments. If 0 then Auto-inc otherwise write Address for every data.

  for( int i=0; i< NUMOFPAT; i++)
    memCtxt.patternsToTest[i] = memInfo.patternsToTest[i];   // 5a, a5, All_1, All_0, prime13, prime13_not

  memCtxt.numberOfFailsToDlog = memInfo.numberOfFailsToDlog;   //number of fails to datalog.
  memCtxt.numberOfPassesToDlog = memInfo.numberOfPassesToDlog;  //number of passes to datalog.

  uint32_t _prime13Dflt[]= {
                        0x00000000,
                        0x11111111,
                        0x22222222,
                        0x33333333,
                        0x44444444,
                        0x55555555,
                        0x66666666,
                        0x77777777,
                        0x88888888,
                        0x99999999,
                        0xAAAAAAAA,
                        0xBBBBBBBB,
                        0xCCCCCCCC };

  for( int j=0; j< NUMOFPRIME13; j++)
    _prime13Pat[j] = _prime13Dflt[j];

}

// ************************************************************************
dcvMemory::~dcvMemory()
{
  // Nothing to do here.
}

// ************************************************************************
bool dcvMemory::accessMem(
  patToTestEnum patToTest,
  LTXC::Core::Register &reg,
  int slot,
  int channel,
  int addrInc,
  int &numOfFailsPerPin,
  int &numOfTestsPerPin,
  bool isWrite)
{

  bool status=true;
  int dataVal=0, dataRead=0;
  char dlogMsg[128];
  int numOfPrints = 0;

    switch (patToTest){
    case All_1 :
      dataVal=(0xFFFFFFFF & memCtxt.regData_Msk);
      break ;
    case All_0 :
      dataVal=0x0 ;
      break ;
    case ALT_5a  :
      dataVal=(0x5a5a5a5a& memCtxt.regData_Msk) ;
      break ;
    case ALT_a5  :
      dataVal=(0xa5a5a5a5& memCtxt.regData_Msk) ;
      break ;
    default:
      break ;
    }

    if (_autoInc) // if auto increment, then set the start address (once).
      reg.write(memCtxt.regAddress ,(  memCtxt.startAddrToTest& memCtxt.regAddress_Msk) | memCtxt.regAddress_Wprtct);

  // Loop on all address indexes.
  //This loop can support testing of high address to lower address, ie:
  // if addrstart is higher than 0 (ie:4000) and addressInc is negative value(ie:-1) and length is 4000 then the addresses would be (4000, 3988,...,4) .
  for (int idx= memCtxt.startAddrToTest, cnt=0; (cnt < memCtxt.lengthOfAddressToTest) && (idx >= 0); idx+= addrInc, cnt+=abs(addrInc)){

    if (!_autoInc)
      reg.write(memCtxt.regAddress ,(  idx& memCtxt.regAddress_Msk) | memCtxt.regAddress_Wprtct);

    if (patToTest == PRIME13){
      dataVal=(_prime13Pat[idx % NUMOFPRIME13] & memCtxt.regData_Msk);
    }
    else  if (patToTest == PRIME13_not){
      dataVal=((~_prime13Pat[idx % NUMOFPRIME13]) & memCtxt.regData_Msk);
    }

    if (isWrite) {
      reg.write(memCtxt.regData ,dataVal | memCtxt.regData_Wprtct);
      continue; // to next address
    }

    dataRead=reg.read(memCtxt.regData) & memCtxt.regData_Msk;
    numOfTestsPerPin++;

    if (dataVal==dataRead)
    {
      if (numOfPrints++ >= memCtxt.numberOfPassesToDlog)
      {
        continue;
      }
      snprintf(dlogMsg, sizeof(dlogMsg),
        "Testing %s(0x%X) Indx 0x%X",
        memCtxt.memName.c_str(), memCtxt.regData,
        (idx& memCtxt.regAddress_Msk));
      DCV::GenericDlog::DLog(
        /* int testID      */ abs(memCtxt.testID),
        /* int slot        */ slot,
        /* int channel     */ channel,
        /* double value    */ dataRead,
        /* double expected */ dataVal,
        /* double loLimit  */ dataVal,
        /* double hiLimit  */ dataVal,
        /* enum  scaling   */ DCV::DLOG_SCALE_NONE,
        /* enum baseUnit   */ DCV::DLOG_UNIT_HEX32,
        /* char *comment   */ dlogMsg);
      continue;
    }

      // Only dlog fail to the number of fail limits

    if ((numOfFailsPerPin++ >= memCtxt.numberOfFailsToDlog) && (verbose < 2) ) {
      continue;
    }

    snprintf(dlogMsg, sizeof(dlogMsg),
      "Testing %s(0x%X) Indx 0x%X",
      memCtxt.memName.c_str(), memCtxt.regData,
      (idx& memCtxt.regAddress_Msk));
    //dlog fail
    DCV::GenericDlog::DLog(
      /* int testID      */ abs(memCtxt.testID),
      /* int slot        */ slot,
      /* int channel     */ channel,
      /* double value    */ dataRead,
      /* double expected */ dataVal,
      /* double loLimit  */ dataVal,
      /* double hiLimit  */ dataVal,
      /* enum  scaling   */ DCV::DLOG_SCALE_NONE,
      /* enum baseUnit   */ DCV::DLOG_UNIT_HEX32,
      /* char *comment   */ dlogMsg);

  }//for (int idx= memCtxt.startAddrToTest

  return status;
}


// ************************************************************************

bool dcvMemory::doMemTest()
{
  bool status=true;
  char dlogMsg[128];

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  Core::Resource rsrc(memCtxt.pinsToTest.GetFilteredTesterBusResource());

  int addrInc= _autoInc ? 1: memCtxt.addressInc;

  if (verbose)
  {
    snprintf(dlogMsg, sizeof(dlogMsg),
            "Testing %s(0x%X): start=0x%X, length=0x%X, addrInc=0x%X",
    memCtxt.memName.c_str(), memCtxt.regData,
    memCtxt.startAddrToTest,
    memCtxt.lengthOfAddressToTest, addrInc);

    DCV::GenericDlog::DLogSubtitle(dlogMsg);
  }

  if (verbose >= 3) {
    std::cout << "Pgid="
              << memCtxt.pinsToTest.GetPgid()
              << ", numPins="
              <<  memCtxt.pinsToTest.GetNumPins()
              << ", rsrc=" << rsrc << "\n";
  }

  //loop on all resources.
  for(Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    int slot = rItr.getSlotId();
    int channel = getChannelToLog(rItr.getInstrRelativeId());

    // For bus registers: set the right segment
    if (memCtxt.regFmt == 0) {
      Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
      if (instr) {
          Core::RegisterBus &regBus(instr->getRegisterBusByIndex(memCtxt.segNum));
          reg.setRegisterBus(regBus);
      }

    // For resource registers: push resource into the context for access.
    } else {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HWContext::ResourcePusher pushit(hwc,*rItr );
        Core::Resource hwcForThisRsrc = hwc.getResource();
        reg.setResource(hwcForThisRsrc);

    }

    int numFails=0;
    int numTests=0;

    // loop on all patterns
    for (int patNum=0; patNum<NUMOFPAT; patNum++){
      if (memCtxt.patternsToTest[patNum]){
        patToTestEnum patToTest = (patToTestEnum)patNum;
        status&=accessMem(patToTest, reg, slot, channel, addrInc, numFails, numTests, true); // true = write mem
        status&=accessMem(patToTest, reg, slot, channel, addrInc, numFails, numTests, false); // false = read mem and dlog errors
        numFails=0; // reset the num of fails so that it datalogs few failing lines per pattern.
      } //if (memCtxt.patternsToTest[patNum])
    } //for (int i=0; i<N

    // Log the number of passing tests, not the number of failures
    DCV::GenericDlog::DLog(
      /* int testID      */ abs(memCtxt.testID)+20,
      /* int slot        */ slot,
      /* int channel     */ channel,
      /* double value    */ (numTests - numFails),
      /* double expected */ numTests,
      /* double loLimit  */ numTests,
      /* double hiLimit  */ numTests,
      /* enum  scaling   */ DCV::DLOG_SCALE_NONE,
      /* enum baseUnit   */ DCV::DLOG_UNIT_INT,
      /* char *comment   */ "Pass count");

  }

  return status;
}
