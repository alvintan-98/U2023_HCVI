/****************************************************************************\
* (c) Copyright 2021, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/


//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_PCIeCableTest.cpp
//
// Purpose: Tests PCI Express cables from the Wdsp to the workstation. 
//
// History:
//          01/14/2021 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include "WDSP_PCIeCableTest.h"
#include "include/dev/PinGroupFilter.h"
#include "instrument_generic/generic/Instrument.h"  // for LTXC::Core::Resource
#include "WDSP_Check_TestID_Registry.h"             // for WDSP_ck_Registry
#include "UDSDiagSupport.h"                         // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                            // for GenericDlog::
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h" // WDSP registers
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "instrument_generic/eeprom/Eeprom.h"


using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace DCVAPI; // for PinGroupFilter
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

DCVAPI::DiagStatus WDSP_PCIeCableTest::Execute(const utl_IPinML &iPins)
{
  bool testPassed = true;    
  const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());  
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());  

  int wrSize(0xFFFF); // DMA read/write size
  int loops(100); // Number of times to perform the DMA read/write transactions
  bool checkPlxStatus(true); // Check if the Plx eeprom is programmed
  DiagSupportLib::GetCharParameter("WriteSize", wrSize);  
  DiagSupportLib::GetCharParameter("Loops", loops);  
  DiagSupportLib::GetCharParameter("CheckPLXStatus", checkPlxStatus);  

  // Override masking of non-fatal, correctable PCIe errors
  const char *envName = "CORE_PCIE_SOFTERR_WARNING";
  LTXC::Cosmos::EnvAccess::putStr("1", envName);  

  int rdSize = wrSize;            
  int wrBuff[wrSize];
  int rdBuff[rdSize];            
  for (int i(0); i < wrSize; ++i) 
    wrBuff[i] = i;

  const Cosmos::ConstArrayOfInt wrData(wrBuff,wrSize,false);
  Cosmos::ArrayOfInt rdData(rdBuff, rdSize, false);    

  for (int i(0); i < loops; ++i) {
    // Perform a write transaction from the PC to Wdsp mem
    for(Core::SegmentRsrcIter sItr(gRsrc); !sItr.atEnd(); ++sItr) {
      reg.setResource(*sItr);
      reg.write(SEG1::SAIL::DIG_MEMDAT_P, 0);
      reg.dmaWrite(SEG1::SAIL::DIG_MEMDAT, wrData);      
    }

    // Perform a read transaction from Wdsp mem to PC
    for(Core::SegmentRsrcIter sItr(gRsrc); !sItr.atEnd(); ++sItr) {
      reg.setResource(*sItr);
      reg.write(SEG1::SAIL::DIG_MEMDAT_P, 0);
      reg.dmaRead(SEG1::SAIL::DIG_MEMDAT, rdData);      
    }
  }

  // Check for any PCIe errors
  int testID(0);
  Core::TesterBus::ErrorStatus estat;
  bool hasError(false);      
  for (Core::InstrItemRsrcIter itr(gRsrc); !itr.atEnd(); ++itr) {
    Core::Instrument &instr(itr.getInstrument());
    int slot = itr.getSlotId();

    if(checkPlxStatus) {
      // On a programmed Plx switch eeprom, the first entry will be the code 0x5a(90). 
      Core::Eeprom &calEep(instr.getEeprom("PlxConfig"));
      char buff[1];
      calEep.read( hwc, 0, (unsigned char *)buff, 1);
      int code = (int)buff[0];
      //std::cout << "Code: " << code << std::endl;
      if((code & 0xffff) == 0x005a)
        DCV::GenericDlog::DLogPassMessage(slot, 0, ++testID, "", "Plx Swith Eeprom Configured");
      else
        DCV::GenericDlog::DLogFailMessage(slot, 0, ++testID, "", "Plx Switch Eeprom Not Configured. May need to run ScrubBootConfig");
    }

    // Check and clear the error status bits 
    hasError = instr.checkAndClearStatus(estat); 
    // Build the error message for reporting ErrorStatus
    std::ostringstream ostr;    
    if(hasError) {
      for (Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
        for (Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
          if (sitr->first < 0) ostr <<" System: 0x";
          else ostr <<" Slot[" << sitr->first << "]: 0x";
          ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
        }
      }
      if(ostr.str().find("WDSPFE") != std::string::npos)
        DCV::GenericDlog::DLogFailMessage(slot, 0, ++testID, "", ostr.str().c_str());
      else
        hasError = false;
    }
    if(!hasError)
      DCV::GenericDlog::DLogPassMessage(slot, 0, ++testID, "", "No PCIe Errors Detected");
  }

  // Revert the setup back
  LTXC::Cosmos::EnvAccess::putStr("0", envName);    

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;  
}

void WDSP_PCIeCableTest::TaskCleanup(const utl_IPinML &iPins)
{
  // Restore the default setup back in case of reset
  LTXC::Cosmos::EnvAccess::putStr("0", "CORE_PCIE_SOFTERR_WARNING");  
}
