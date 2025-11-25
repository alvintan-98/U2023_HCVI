/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "calConnect.h"
#include "dev/PinSupport.h" // for utl_IPinML
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/hwaccess/Register.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/ResourceItem.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include <cmath> // Required for fabs()

using namespace LTXC;
using namespace PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

namespace {
  // LF_CAL, HF_CAL, LF_A, LF_B, HF_A, HF_B relay require 3ms delay to settle when closed and opened, and bounce time max is 5ms.
  // LOCAL_LS close time is 50uS, open time is 200uS
  // LOCAL_HS close time is 0.11uS, open time is 0.17uS (In this driver code, the LOCAL_HS delay time will be set to the same as LOCAL_LS.)
  // GND_CAL close time is 50uS, open time is 300uS
  // other relays need 1ms delay to settle
  int const BOUNCE_TIME_DELAY(5000);    // uS
  int const SWITCH_TOGGLE_DELAY(1000);  // uS HWENGR provided

  bool isEqual(double a, double b, double tolerance = 1e-6){
    return std::fabs(a-b) < tolerance;
  }
}

void CalConnect::connectBoardCalResistor(LTXC::Core::HWContext &hwc, double resistor){
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence

  int switchStateHsLs(0), switchStateHfLf(0);
  if (isEqual(resistor, 100e3)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA |
                      DBG_CAL_HSLS_HS_CAL_5UA_WE | DBG_CAL_HSLS_HS_CAL_5UA;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_5UA_WE | DBG_CAL_HFLF_HF_CAL_5UA;
  }
  else if (isEqual(resistor, 10e3)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA |
                      DBG_CAL_HSLS_HS_CAL_50UA_WE | DBG_CAL_HSLS_HS_CAL_50UA;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_50UA_WE | DBG_CAL_HFLF_HF_CAL_50UA;
  }
  else if (isEqual(resistor, 1e3)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA |
                      DBG_CAL_HSLS_HS_CAL_500UA_WE | DBG_CAL_HSLS_HS_CAL_500UA;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_500UA_WE | DBG_CAL_HFLF_HF_CAL_500UA;
  }
  else if (isEqual(resistor, 100.0)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA |
                      DBG_CAL_HSLS_HS_CAL_5MA_WE | DBG_CAL_HSLS_HS_CAL_5MA;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_5MA_WE | DBG_CAL_HFLF_HF_CAL_5MA;
  }
  else if (isEqual(resistor, 10.0)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_LS_CAL_50MA |
                      DBG_CAL_HSLS_HS_CAL_50MA_WE | DBG_CAL_HSLS_HS_CAL_50MA;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_50MA_WE | DBG_CAL_HFLF_HF_CAL_50MA;
  }
  else if (isEqual(resistor, 1.0)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_500MA_WE | DBG_CAL_HSLS_LS_CAL_500MA |
                      DBG_CAL_HSLS_HS_CAL_500MA_WE | DBG_CAL_HSLS_HS_CAL_500MA;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_500MA_WE | DBG_CAL_HFLF_HF_CAL_500MA;
  }
  else if (isEqual(resistor, 0.1)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_5A_WE | DBG_CAL_HSLS_LS_CAL_5A |
                      DBG_CAL_HSLS_HS_CAL_5A_WE | DBG_CAL_HSLS_HS_CAL_5A;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_5A_WE | DBG_CAL_HFLF_HF_CAL_5A;
  }
  else if (isEqual(resistor, 0.0167)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_30A_WE | DBG_CAL_HSLS_LS_CAL_30A |
                      DBG_CAL_HSLS_HS_CAL_30A_WE | DBG_CAL_HSLS_HS_CAL_30A;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_30A_WE | DBG_CAL_HFLF_HF_CAL_30A;
  }

  for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) {
    Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
    reg.setRegisterBus(regBus);
    reg.write(DBG_CAL_HSLS, switchStateHsLs);
    reg.write(DBG_CAL_HFLF, switchStateHfLf);
  }
  if ((switchStateHfLf & DBG_CAL_HFLF_HF_CAL_5A_WE & DBG_CAL_HFLF_HF_CAL_30A_WE) == 0)
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
  else
    hwc.usDelay().wait(reg.getTag(3000 + BOUNCE_TIME_DELAY).get()); // 3ms + bounce time, since HF_CAL 5A and 30A need bounce time to settle
}

void CalConnect::disconnectBoardCalResistor(LTXC::Core::HWContext &hwc, double resistor){
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence

  int switchStateHsLs(0), switchStateHfLf(0);
  if (isEqual(resistor, 100e3)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_HS_CAL_5UA_WE;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_5UA_WE;
  }
  else if (isEqual(resistor, 10e3)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE  | DBG_CAL_HSLS_HS_CAL_50UA_WE;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_50UA_WE;
  }
  else if (isEqual(resistor, 1e3)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_HS_CAL_500UA_WE;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_500UA_WE;
  }
  else if (isEqual(resistor, 100.0)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_HS_CAL_5MA_WE;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_5MA_WE;
  }
  else if (isEqual(resistor, 10.0)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_50MA_WE | DBG_CAL_HSLS_HS_CAL_50MA_WE;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_50MA_WE;
  }
  else if (isEqual(resistor, 1.0)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_500MA_WE | DBG_CAL_HSLS_HS_CAL_500MA_WE;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_500MA_WE;
  }
  else if (isEqual(resistor, 0.1)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_5A_WE | DBG_CAL_HSLS_HS_CAL_5A_WE;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_5A_WE;
  }
  else if (isEqual(resistor, 0.0167)){
    switchStateHsLs = DBG_CAL_HSLS_LS_CAL_30A_WE | DBG_CAL_HSLS_HS_CAL_30A_WE;
    switchStateHfLf = DBG_CAL_HFLF_HF_CAL_30A_WE;
  }

  for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) {
    Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
    reg.setRegisterBus(regBus);
    reg.write(DBG_CAL_HSLS, switchStateHsLs);
    reg.write(DBG_CAL_HFLF, switchStateHfLf);
  }
  if ((switchStateHfLf & DBG_CAL_HFLF_HF_CAL_5A_WE & DBG_CAL_HFLF_HF_CAL_30A_WE) == 0)
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
  else
    hwc.usDelay().wait(reg.getTag(3000).get()); // 3ms, since HF_CAL 5A and 30A need 3ms time to settle
}

void CalConnect::connectBoardGndCalRelay(LTXC::Core::HWContext &hwc) {
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
  for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) {
    Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
    reg.setRegisterBus(regBus);
    reg.write(DBG_CAL_HFLF, DBG_CAL_HFLF_GND_CAL_WE | DBG_CAL_HFLF_GND_CAL);
  }   
  hwc.usDelay().wait(reg.getTag(50).get());
}

void CalConnect::disconnectBoardGndCalRelay(LTXC::Core::HWContext &hwc) {
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait(); // do a polling before connect in case the runtime is in the middle of the sequence
  for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) {
    Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(1)); // Resistor cal loads can only be accessed through Seg 1
    reg.setRegisterBus(regBus);
    reg.write(DBG_CAL_HSLS, DBG_CAL_HFLF_GND_CAL_WE);
  }
  hwc.usDelay().wait(reg.getTag(300).get());
}

void CalConnect::connectBoardCalBusToBackplane(LTXC::Core::HWContext &hwc, int calbusRly) {
  using namespace LTXC::PHX_HCVI::SEG0::CPIN;
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait();     // do a polling before connect in case the runtime is in the middle of the sequence
  int switchState(0);

  //Check which relay should change
  switchState =
    ((calbusRly & CAL_HF)    ? CALBUS_HF | CALBUS_HF_WE : 0 ) |
    ((calbusRly & CAL_LF)    ? CALBUS_LF | CALBUS_LF_WE : 0 ) |
    ((calbusRly & CAL_HS)    ? CALBUS_HS | CALBUS_HS_WE : 0 ) |
    ((calbusRly & CAL_LS)    ? CALBUS_LS | CALBUS_LS_WE : 0 ) |
    ((calbusRly & CAL_GUARD) ? CALBUS_G  | CALBUS_G_WE  : 0 ) ;

  // Loop through all selected boards and write the CPIN register
  for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) {
    Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(0));
    reg.setRegisterBus(regBus);
    reg.write(CALBUS, switchState);
  }  // for sItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void CalConnect::disconnectBoardCalBusToBackplane(LTXC::Core::HWContext &hwc, int calbusRly) {
  using namespace LTXC::PHX_HCVI::SEG0::CPIN;
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait();     // do a polling before connect in case the runtime is in the middle of the sequence
  int switchState(0);

  //Check which relay should change
  switchState =
    ((calbusRly & CAL_HF)    ? CALBUS_HF_WE : 0 ) |
    ((calbusRly & CAL_LF)    ? CALBUS_LF_WE : 0 ) |
    ((calbusRly & CAL_HS)    ? CALBUS_HS_WE : 0 ) |
    ((calbusRly & CAL_LS)    ? CALBUS_LS_WE : 0 ) |
    ((calbusRly & CAL_GUARD) ? CALBUS_G_WE  : 0 ) ;

  // Loop through all selected boards and write the CPIN register
  for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) {
    Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(0));
    reg.setRegisterBus(regBus);
    reg.write(CALBUS, switchState);
  }  // for sItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
}

void CalConnect::connectChanHsLsRelays(LTXC::Core::HWContext &hwc, int rly){
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait();     // do a polling before connect in case the runtime is in the middle of the sequence
  int switchStateDbgIoHsLs(0);
  int switchStateChCsr2(0);

  //Check which relay should change
  switchStateDbgIoHsLs =
    ((rly & HS_A)     ? DBG_IO_HSLS_HS_A_WE | DBG_IO_HSLS_HS_A: 0 ) |
    ((rly & LS_A)     ? DBG_IO_HSLS_LS_A_WE | DBG_IO_HSLS_LS_A: 0 ) |
    ((rly & HS_B)     ? DBG_IO_HSLS_HS_B_WE | DBG_IO_HSLS_HS_B: 0 ) |
    ((rly & LS_B)     ? DBG_IO_HSLS_LS_B_WE | DBG_IO_HSLS_LS_B: 0 ) |
    ((rly & HS_LS)    ? DBG_IO_HSLS_HS_LS_WE | DBG_IO_HSLS_HS_LS : 0 ) |
    ((rly & GND_COMM) ? DBG_IO_HSLS_GND_COMM_WE | DBG_IO_HSLS_GND_COMM: 0 ) |
    ((rly & HS_CAL)   ? DBG_IO_HSLS_HS_CAL_WE | DBG_IO_HSLS_HS_CAL: 0 ) |
    ((rly & LS_CAL)   ? DBG_IO_HSLS_LS_CAL_WE | DBG_IO_HSLS_LS_CAL: 0 ) ;

   switchStateChCsr2 =
    ((rly & LOCAL_LS)  ? CH_CSR2_LLS_WE | CH_CSR2_LLS : 0 )  |
    ((rly & LOCAL_HS)  ? CH_CSR2_HS_RLY_WE | CH_CSR2_HS_RLY : 0 );
  
  // Loop through all selected channels
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    if (switchStateDbgIoHsLs != 0)
      reg.write(DBG_IO_HSLS, switchStateDbgIoHsLs);
    if (switchStateChCsr2 != 0)
      reg.write(CH_CSR2, switchStateChCsr2);
  }  // for rItr
  if (switchStateDbgIoHsLs != 0)
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
  else
    hwc.usDelay().wait(reg.getTag(50).get());
}

void CalConnect::disconnectChanHsLsRelays(LTXC::Core::HWContext &hwc, int rly){
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait();     // do a polling before connect in case the runtime is in the middle of the sequence
  int switchStateDbgIoHsLs(0);
  int switchStateChCsr2(0);

  //Check which relay should change
  switchStateDbgIoHsLs =
    ((rly & HS_A)     ? DBG_IO_HSLS_HS_A_WE : 0 ) |
    ((rly & LS_A)     ? DBG_IO_HSLS_LS_A_WE : 0 ) |
    ((rly & HS_B)     ? DBG_IO_HSLS_HS_B_WE : 0 ) |
    ((rly & LS_B)     ? DBG_IO_HSLS_LS_B_WE : 0 ) |
    ((rly & HS_LS)    ? DBG_IO_HSLS_HS_LS_WE : 0 ) |
    ((rly & GND_COMM) ? DBG_IO_HSLS_GND_COMM_WE : 0 ) |
    ((rly & HS_CAL)   ? DBG_IO_HSLS_HS_CAL_WE : 0 ) |
    ((rly & LS_CAL)   ? DBG_IO_HSLS_LS_CAL_WE  : 0 ) ;
  
  switchStateChCsr2 =
    ((rly & LOCAL_LS)  ? CH_CSR2_LLS_WE : 0 )  |
    ((rly & LOCAL_HS)  ? CH_CSR2_HS_RLY_WE : 0 );
 
  // Loop through all selected channels
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    if (switchStateDbgIoHsLs != 0)
        reg.write(DBG_IO_HSLS, switchStateDbgIoHsLs);
    if (switchStateChCsr2 != 0)
        reg.write(CH_CSR2, switchStateChCsr2);
  } // for rItr
  if (switchStateDbgIoHsLs != 0)
    hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());
  else
    hwc.usDelay().wait(reg.getTag(200).get());
}

void CalConnect::connectChanHfLfRelays(LTXC::Core::HWContext &hwc, int rly){
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait();     // do a polling before connect in case the runtime is in the middle of the sequence
  
  // Loop through all selected channels
  for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    // Since there are shared WEs, need to do read modified writes
    int switchState = reg.read(DBG_IO_HFLF);
    // Check which relay should change
    // ---- Group A: HF_A + LF_A share WE ----
    if (rly & HF_A) switchState |= DBG_IO_HFLF_HFLF_A_WE | DBG_IO_HFLF_HF_A;
    if (rly & LF_A) switchState |= DBG_IO_HFLF_HFLF_A_WE | DBG_IO_HFLF_LF_A;
    // ---- Group B: HF_B + LF_B share WE ----
    if (rly & HF_B) switchState |= DBG_IO_HFLF_HFLF_B_WE | DBG_IO_HFLF_HF_B;
    if (rly & LF_B) switchState |= DBG_IO_HFLF_HFLF_B_WE | DBG_IO_HFLF_LF_B;
    // ---- Individual: HF_CAL ----
    if (rly & HF_CAL) switchState |= DBG_IO_HFLF_HF_CAL_WE | DBG_IO_HFLF_HF_CAL;
    // ---- Individual: LF_CAL ----
    if (rly & LF_CAL) switchState |= DBG_IO_HFLF_LF_CAL_WE | DBG_IO_HFLF_LF_CAL;

    reg.write(DBG_IO_HFLF, switchState);
  }  // for rItr
  hwc.usDelay().wait(reg.getTag(3000 + BOUNCE_TIME_DELAY).get()); // 3ms + bounce time, since HF_CAL 5A and 30A need bounce time to settle
}

void CalConnect::disconnectChanHfLfRelays(LTXC::Core::HWContext &hwc, int rly){
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait();     // do a polling before connect in case the runtime is in the middle of the sequence
  
  // Loop through all selected channels
  for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    // Since there are shared WEs, need to do read modified writes
    int switchState = reg.read(DBG_IO_HFLF);
    // Check which relay should change
    // ---- Group A: HF_A + LF_A share WE ----
    if (rly & HF_A) {
      switchState |= DBG_IO_HFLF_HFLF_A_WE;
      switchState &= ~DBG_IO_HFLF_HF_A;
    }
    if (rly & LF_A) {
      switchState |= DBG_IO_HFLF_HFLF_A_WE;
      switchState &= ~DBG_IO_HFLF_LF_A;
    }
    // ---- Group B: HF_B + LF_B share WE ----
    if (rly & HF_B) {
      switchState |= DBG_IO_HFLF_HFLF_B_WE;
      switchState &= ~DBG_IO_HFLF_HF_B;
    }
    if (rly & LF_B) {
      switchState |= DBG_IO_HFLF_HFLF_B_WE;
      switchState &= ~DBG_IO_HFLF_LF_B;
    }
    // ---- Individual: HF_CAL ----
    if (rly & HF_CAL) {
      switchState |= DBG_IO_HFLF_HF_CAL_WE;
      switchState &= ~DBG_IO_HFLF_HF_CAL;
    }
    // ---- Individual: LF_CAL ----
    if (rly & LF_CAL) {
      switchState |= DBG_IO_HFLF_LF_CAL_WE;
      switchState &= ~DBG_IO_HFLF_LF_CAL;
    }
    reg.write(DBG_IO_HFLF, switchState);
  }  // for rItr
  hwc.usDelay().wait(reg.getTag(3000).get()); // 3ms delay
}

void CalConnect::connectChanHexSenseRelays(LTXC::Core::HWContext &hwc, int rly){
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait();     // do a polling before connect in case the runtime is in the middle of the sequence
  
  // Loop through all selected channels
  for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    // Since there are shared WEs, need to do read modified writes
    int switchState = reg.read(DBG_IO_HSLS);
    // Check which relay should change
    // ---- Group HHS: HHS_A_CAL + HHS_B_CAL share WE ----
    if (rly & HHS_A_CAL) switchState |= DBG_IO_HSLS_HHS_CAL_WE | DBG_IO_HSLS_HHS_A_CAL;
    if (rly & HHS_B_CAL) switchState |= DBG_IO_HSLS_HHS_CAL_WE | DBG_IO_HSLS_HHS_B_CAL;
    // ---- Group LHS: LHS_A_CAL + LHS_B_CAL share WE ----
    if (rly & LHS_A_CAL) switchState |= DBG_IO_HSLS_LHS_CAL_WE | DBG_IO_HSLS_LHS_A_CAL;
    if (rly & LHS_B_CAL) switchState |= DBG_IO_HSLS_LHS_CAL_WE | DBG_IO_HSLS_LHS_B_CAL;
    // ---- Individual: HHS_A ----
    if (rly & HHS_A) switchState |= DBG_IO_HSLS_HHS_A_WE | DBG_IO_HSLS_HHS_A;
    // ---- Individual: LHS_A ----
    if (rly & LHS_A) switchState |= DBG_IO_HSLS_LHS_A_WE | DBG_IO_HSLS_LHS_A;
    // ---- Individual: HHS_B ----
    if (rly & HHS_B) switchState |= DBG_IO_HSLS_HHS_B_WE | DBG_IO_HSLS_HHS_B;
    // ---- Individual: LHS_B ----
    if (rly & LHS_B) switchState |= DBG_IO_HSLS_LHS_B_WE | DBG_IO_HSLS_LHS_B;
    reg.write(DBG_IO_HSLS, switchState);
  }  // for rItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());       
}

void CalConnect::disconnectChanHexSenseRelays(LTXC::Core::HWContext &hwc, int rly){
  Core::Register &reg(hwc.getRegister());
  hwc.usDelay().wait();     // do a polling before connect in case the runtime is in the middle of the sequence
  
  // Loop through all selected channels
  for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    // Since there are shared WEs, need to do read modified writes
    int switchState = reg.read(DBG_IO_HSLS);
    // Check which relay should change
    // ---- Group HHS: HHS_A_CAL + HHS_B_CAL share WE ----
    if (rly & HHS_A_CAL) {
      switchState |= DBG_IO_HSLS_HHS_CAL_WE;
      switchState &= ~DBG_IO_HSLS_HHS_A_CAL;
    } 
    if (rly & HHS_B_CAL) { 
      switchState |= DBG_IO_HSLS_HHS_CAL_WE;
      switchState &= ~DBG_IO_HSLS_HHS_B_CAL;
    }
    // ---- Group LHS: LHS_A_CAL + LHS_B_CAL share WE ----
    if (rly & LHS_A_CAL) { 
      switchState |= DBG_IO_HSLS_LHS_CAL_WE;
      switchState &= ~DBG_IO_HSLS_LHS_A_CAL;
    }
    if (rly & LHS_B_CAL) {
      switchState |= DBG_IO_HSLS_LHS_CAL_WE;
      switchState &= ~DBG_IO_HSLS_LHS_B_CAL;
    }
    // ---- Individual: HHS_A ----
    if (rly & HHS_A) {
      switchState |= DBG_IO_HSLS_HHS_A_WE;
      switchState &= ~DBG_IO_HSLS_HHS_A;
    }
    // ---- Individual: LHS_A ----
    if (rly & LHS_A) {
      switchState |= DBG_IO_HSLS_LHS_A_WE;
      switchState &= ~DBG_IO_HSLS_LHS_A;
    }
    // ---- Individual: HHS_B ----
    if (rly & HHS_B) {
      switchState |= DBG_IO_HSLS_HHS_B_WE;
      switchState &= ~DBG_IO_HSLS_HHS_B;
    }
    // ---- Individual: LHS_B ----
    if (rly & LHS_B) {
      switchState |= DBG_IO_HSLS_LHS_B_WE;
      switchState &= ~DBG_IO_HSLS_LHS_B;
    }
    reg.write(DBG_IO_HSLS, switchState);
  }  // for rItr
  hwc.usDelay().wait(reg.getTag(SWITCH_TOGGLE_DELAY).get());       
}

void CalConnect::connectBoardCalResistor(utl_IPinML const &iPins, double resistor) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    connectBoardCalResistor(hwc, resistor);
}

void CalConnect::disconnectBoardCalResistor(utl_IPinML const &iPins, double resistor) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    disconnectBoardCalResistor(hwc, resistor);
}

void CalConnect::connectBoardGndCalRelay(utl_IPinML const &iPins) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    connectBoardGndCalRelay(hwc);
}

void CalConnect::disconnectBoardGndCalRelay(utl_IPinML const &iPins) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    disconnectBoardGndCalRelay(hwc);
}

void CalConnect::connectBoardCalBusToBackplane(utl_IPinML const &iPins, int calbusRly) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    connectBoardCalBusToBackplane(hwc, calbusRly);
}

void CalConnect::disconnectBoardCalBusToBackplane(utl_IPinML const &iPins, int calbusRly) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    disconnectBoardCalBusToBackplane(hwc, calbusRly);
}

void CalConnect::connectChanHsLsRelays(utl_IPinML const &iPins, int rly) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    connectChanHsLsRelays(hwc, rly);
}

void CalConnect::disconnectChanHsLsRelays(utl_IPinML const &iPins, int rly) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    disconnectChanHsLsRelays(hwc, rly);
}

void CalConnect::connectChanHfLfRelays(utl_IPinML const &iPins, int rly) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    connectChanHfLfRelays(hwc, rly);
}

void CalConnect::disconnectChanHfLfRelays(utl_IPinML const &iPins, int rly) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    disconnectChanHfLfRelays(hwc, rly);
}

void CalConnect::connectChanHexSenseRelays(utl_IPinML const &iPins, int rly) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    connectChanHexSenseRelays(hwc, rly);
}

void CalConnect::disconnectChanHexSenseRelays(utl_IPinML const &iPins, int rly) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
    disconnectChanHexSenseRelays(hwc, rly);
}
