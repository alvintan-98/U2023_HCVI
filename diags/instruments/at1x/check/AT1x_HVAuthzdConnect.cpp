///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : AT1x_HVAuthzdConnect.cpp
// Created: 10/05/2017
// Purpose: Implementation of AT1x_HVAuthzdConnect Check task.
//              
// History:
//           10/05/2017   -hmoghada- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_HVAuthzdConnect.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "DCVBase.h"

using namespace LTXC;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::PHX_AT1x; 

AT1x_HVAuthzdConnect::AT1x_HVAuthzdConnect()
{
  verbose = 0;
  regDelay = 0;

  initialBpHVAuthzdDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", initial BackPlane HV Authorize state";
  highSDUBpHVAuthzdDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BackPlane HV Authorize state High";
  lowSDUBpHVAuthzdDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BackPlane HV Authorize state Low";
  
  initialBpHVAuthzdDlogId = 100;
  highSDUBpHVAuthzdDlogId = initialBpHVAuthzdDlogId + 100;
  lowSDUBpHVAuthzdDlogId = highSDUBpHVAuthzdDlogId + 100;
}

bool AT1x_HVAuthzdConnect::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);  

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("RegDelay", regDelay);

  DiagSupportLib::GetTaskLimits("InitialBpHVAuthzd", initialBpHVAuthzdExpect, initialBpHVAuthzdLoLimit, initialBpHVAuthzdHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("HighSDUBpHVAuthzd", highSDUBpHVAuthzdExpect, highSDUBpHVAuthzdLoLimit, highSDUBpHVAuthzdHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("LowSDUBpHVAuthzd", lowSDUBpHVAuthzdExpect, lowSDUBpHVAuthzdLoLimit, lowSDUBpHVAuthzdHiLimit, 0, 0, 0);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();
  
  dcvUtil = AT1xDcvUtil::getInstance();

  dcvUtil->disconnectAll (iPins); // disconnect all relays.
  
  int const seg0(0);
  int const SDUsegment(1);
  //int selHvAuthzdNC(0);
  int setHVAuthzdSDU(0);
  int SDUslot(0);
  int unsetHVAuthzdSDU(0);
  int readBpHVAuthzd(0);
  
  //selHvAuthzdNC = SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD_NC_WE;
  setHVAuthzdSDU = LTXC::SDU::SEG1::SDU::LB_CSR_HVAUTHZD_FRC | LTXC::SDU::SEG1::SDU::LB_CSR_HVAUTHZD_OE | LTXC::SDU::SEG1::SDU::LB_CSR_HVAUTHZD_WE;
  unsetHVAuthzdSDU = LTXC::SDU::SEG1::SDU::LB_CSR_HVAUTHZD_OE | LTXC::SDU::SEG1::SDU::LB_CSR_HVAUTHZD_WE;
   
  // Translate utl_IPinML to Core::Resource
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  
  int useSDUSlot[] = {0,32};
  bool foundSDUSlot[] = {false,false};
  int cage0LastSlot(IMA_BASE_SLOT[0]+30);
  int cage1LastSlot(IMA_BASE_SLOT[1]+30);

  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
    int const cageIdx((*cageItr).first);
    int	startSlot(IMA_BASE_SLOT[cageIdx]);
    int	endSlot(IMA_BASE_SLOT[cageIdx]+30);
    
    for (unsigned int testSlot = startSlot; testSlot <= endSlot; testSlot++){
      if ((UTL_SYSTEMDIAG::GetInstrumentNameForSlot(testSlot) == "PHX_SDU") || (UTL_SYSTEMDIAG::GetInstrumentNameForSlot(testSlot) == "PHX_SDU3")) // this always exist in VTAP
      {
        useSDUSlot[cageIdx] = testSlot;
        foundSDUSlot[cageIdx] = true;
        break;
      }
    } 
  }
  
  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());
    
    int slot = (*sItr).getSlotId();
    int const chan(0);
      
    if (slot < cage0LastSlot){
      SDUslot = useSDUSlot[0];
      if(!foundSDUSlot[0]){
        continue;
      }
    }
    else if(slot < cage1LastSlot){
      SDUslot = useSDUSlot[1];
      if(!foundSDUSlot[1]){
        continue;
      }
    }
      
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
                  "Core::Instrument object not found", detail.str());
    }  // if instr
    
    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );
      
    //-//step0 
    //reg.write(SEG0::CPIN::SEG0_CTL, selHvAuthzdNC);
    //Delay only when turning on HVAUTHZD
    //hwc.usDelay().wait(reg.getTag((int)(regDelay * 1e6)).get()); 
      
    //-//step1
    readBpHVAuthzd = (UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0) & SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD) >> SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD_OFFSET;
    if (verbose & SUPPORT_INFO) {
      int const checkBP_HVOne(UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0));
      std::cout << "SEG0_CTL: 0x" << std::hex << checkBP_HVOne << std::dec << std::endl;
    }
    
    if (TesterBusIf::isSimMode())
      readBpHVAuthzd = initialBpHVAuthzdExpect;
    status &= GenericDlog::DLog(
      /* testID   */ initialBpHVAuthzdDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ readBpHVAuthzd,
      /* expected */ initialBpHVAuthzdExpect,
      /* loLim    */ initialBpHVAuthzdLoLimit,
      /* hiLim    */ initialBpHVAuthzdHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_NONE,
      /* units    */ DCV::DLOG_UNIT_INT,
      /* comment  */ initialBpHVAuthzdDlogMsg.str().c_str());
      
    //-//step2
    //Set HVAUTHZD high on SDU
    UTL_SYSTEMDIAG::WriteRegister( LTXC::SDU::SEG1::SDU::LB_CSR, SDUslot, SDUsegment, setHVAuthzdSDU);
    
    //-//step3
    //Delay only when turning on HVAUTHZD
    hwc.usDelay().wait(reg.getTag((int)(regDelay * 1e6)).get()); 
      
    readBpHVAuthzd = (UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0) & SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD) >> SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD_OFFSET;
    if (verbose & SUPPORT_INFO) {
      int const checkBP_HVTwo(UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0));
      std::cout << "SEG0_CTL: 0x" << std::hex << checkBP_HVTwo << std::dec << std::endl;
    }
    
    if (TesterBusIf::isSimMode())
      readBpHVAuthzd = highSDUBpHVAuthzdExpect;
    status &= GenericDlog::DLog(
      /* testID   */ highSDUBpHVAuthzdDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ readBpHVAuthzd,
      /* expected */ highSDUBpHVAuthzdExpect,
      /* loLim    */ highSDUBpHVAuthzdLoLimit,
      /* hiLim    */ highSDUBpHVAuthzdHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_NONE,
      /* units    */ DCV::DLOG_UNIT_INT,
      /* comment  */ highSDUBpHVAuthzdDlogMsg.str().c_str());
        
    //-//step4
    //Set HVAUTHZD low on SDU      
    UTL_SYSTEMDIAG::WriteRegister( LTXC::SDU::SEG1::SDU::LB_CSR, SDUslot, SDUsegment, unsetHVAuthzdSDU);
        
    //-//step5
    //Delay only when turning on HVAUTHZD
    hwc.usDelay().wait(reg.getTag((int)(regDelay * 1e6)).get()); 
      
    readBpHVAuthzd = (UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0) & SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD) >> SEG0::CPIN::SEG0_CTL_BP_HVAUTHZD_OFFSET;
    if (verbose & SUPPORT_INFO) {
      int const checkBP_HVThree(UTL_SYSTEMDIAG::ReadRegister(SEG0::CPIN::SEG0_CTL,slot,seg0));
      std::cout << "SEG0_CTL: 0x" << std::hex << checkBP_HVThree << std::dec << std::endl;
    }
      
    if (TesterBusIf::isSimMode())
      readBpHVAuthzd = lowSDUBpHVAuthzdExpect;
    status &= GenericDlog::DLog(
      /* testID   */ lowSDUBpHVAuthzdDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ readBpHVAuthzd,
      /* expected */ lowSDUBpHVAuthzdExpect,
      /* loLim    */ lowSDUBpHVAuthzdLoLimit,
      /* hiLim    */ lowSDUBpHVAuthzdHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_NONE,
      /* units    */ DCV::DLOG_UNIT_INT,
      /* comment  */ lowSDUBpHVAuthzdDlogMsg.str().c_str());
  }  // for sItr
     
  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();
    
  return status;
}



/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for HVAUTHZD Connect task:
1. Read BP_HVAUTHZD (bit 7) in the CPIQ SEG0_CTL register and check that it is Low.
2. Force HVAUTHZD High by writing the SDU LB_CSR register HVAUTHZD_FRC bit.
3. Check that BP_HVAUTHZD is High.
4. Unforce HVAUTHZD in the SDU.
5. Check that BP_HVAUTHZD is again Low.

LTXC::DCVAPI::DiagStatus AT1x_HVAuthzdConnect::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_HVAuthzdConnect::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case checker:
  GenericDlog::useRegistry(AT1x_ck_Registry);
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list

  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}



