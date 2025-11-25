/*************************************************************************\
* (c) Copyright 2018, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*                                                                         *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: SD_PpmuUtil.cpp
//
// Purpose: Utility functions for use by HSI2x diags.
//
// History:
//   10/03/2018 H. Moghadam     Created
//
//////////////////////////////////////////////////////////////////////////

// Linux system header files
#include <math.h>
#include <ostream>
#include <map>
#include <set>
#include <string.h>   // memcmp

// Unison & LTXC header files
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.
#include "common/SD_PpmuUtil.h"
#include "cosmos/cosmlib/time/CpuTickTime.h"

#include "PinSupport.h"
#include "dev/PinGroupFilter.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "genericDlog.h"                  // for GenericDlog::
///#include "hwaccess/HWContext.h" // for HWContext and Register
#include "instrument_generic/generic/Instrument.h" // for Instrument
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "SD1_DiagUtil.h"
#include "config/phx_hsi1x/HeliosGlobals.h"

#define DISPLAY_SAMPLES    0

using std::vector;
using namespace LTXC;
using namespace Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

PpmuDcvUtil *PpmuDcvUtil::getInstance()
{
  static PpmuDcvUtil *instance = 0;

  if (instance == 0) {
    instance = new PpmuDcvUtil();
  }

  return instance;
}

PpmuDcvUtil::~PpmuDcvUtil()
{
  // Do not delete the singleton instance in the destructor (nor from anywhere
  // else).  As a singleton, it is not a significant memory leak.  More
  // importantly, I suspect that deleting it is not thread-safe.

}

bool PpmuDcvUtil::init(utl_IPinML pins)
{
  bool status = true;
  status &= connectCalBusToBackplane(pins, CAL_BUS_DISCONNECT );
  status &= connectResistorToCalBus(pins, CAL_RESISTOR_DISCONNECT, RESISTOR_LOW_DEFAULT);
  status &= connectPpmutoCalBus(pins, PPMU_DISCONNECT);
  status &= connectPpmuBustoPeCalBus(pins, PPMU_DISCONNECT_EF_AND_ES);
  status &= connectPpmuInternaltoPpmuBus(pins, PPMU_DISCONNECT_INT_EF_AND_ES);
  status &= resetAdcInput(pins);
  return(status);
}

///HSI2x there are more resistors than in HSI2x and the ratio of the current ranges to resistors do not match
///connectlow option for HSI2x needs to be revised to ensure if its neccesary or compatible with HSI2x usage
///This function is to be used primerely for FI/MI diag tests. There are separate instruction for ADC
// For function description, see the header file (class declaration).
bool PpmuDcvUtil::connectResistorToCalBus(utl_IPinML ipins,
  PpmuResistorHighConnections r,
  PpmuResistorLowConnections connectLow)
{
  // Iterate through each board represented in the pin list.
  // Translate utl_IPinML to Core::Resource
  ///const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

  // Define HWContext and register once, before writing to registers.
  ///Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  ///Core::Register &reg(hwc.getRegister());

  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin
  // (resource) list.  That's appropriate, because the cal resistors, and the
  // cal bus relays, are per-board resources.
  ///for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
  // Push resource into the hardware context for access.
  ///Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
  ///reg.setResource(hwc.getResource());

  // Connect the resistor low side (LF and LS) as directed by the caller.
  //unsigned int data = 0; // keep it for debugging
  switch (connectLow) {
  case BD_CAL_LF_GND_AND_BD_CAL_LS://resistor low side to board cal bus LF and LS
  case BD_CAL_LF_GND_AND_SENSE_FLOAT:// I dont know what this does
  case VREF2_AND_BD_CAL_LS://vref2 is a voltage of 4.096/2 connected to board cal to lf (technically ls is also connected, at least that what schematics imply)
  case VREF2_AND_SENSE_FLOAT://resistor low side, board cal bus LF and LS connected to vref2
    SD1DcvUtil::connectSwitchtoCalbus(ipins, VLOW_GND, OTHER_TYPE, CONNECT);
    break;
  default:
    std::ostringstream buff;
    buff << "Illegal connect state (" << connectLow <<
      ") requested -- must be a member of enum PpmuResistorLowConnections";
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
    break;
  }
  ///reg.write(CAL_LOAD_CTL, data);

  // Note that the bit field names in the CAL_LOAD_CTL register reflect the
  // intended current range.  For example, the 40MA load is the same as the
  // 10 ohm resistor.
  ///HSI2x has more resistors than ranges. For that reason, selected resistors
  ///have been assigned for specific ranges since this function is used for FI/MI diags.
  ///The names will have to be changed. maybe to reference current ranges instead.
  switch (r) {
  case CAL_RESISTOR_10_OHM://for HSI2x this for 25mA range 
    ///data = CAL_LOAD_CTL_RCAL_40MA_WE |
    ///  (CAL_LOAD_CTL_RCAL_HF_40MA ) | (CAL_LOAD_CTL_RCAL_HS_40MA );
    SD1DcvUtil::connectSwitchtoCalbus(ipins, R24P9, FORCE | SENSE, CONNECT);
    break;
  case CAL_RESISTOR_100_OHM:
    ///data = CAL_LOAD_CTL_RCAL_4MA_WE |
    ///  (CAL_LOAD_CTL_RCAL_HF_4MA) | (CAL_LOAD_CTL_RCAL_HS_4MA);
    SD1DcvUtil::connectSwitchtoCalbus(ipins, R100, FORCE | SENSE, CONNECT);
    break;
  case CAL_RESISTOR_1000_OHM:
    ///data = CAL_LOAD_CTL_RCAL_400UA_WE |
    ///  (CAL_LOAD_CTL_RCAL_HF_400UA) | (CAL_LOAD_CTL_RCAL_HS_400UA);
    SD1DcvUtil::connectSwitchtoCalbus(ipins, R2K37, FORCE | SENSE, CONNECT);
    break;
  case CAL_RESISTOR_10000_OHM:
    ///data = CAL_LOAD_CTL_RCAL_40UA_WE |
    ///  (CAL_LOAD_CTL_RCAL_HF_40UA) | (CAL_LOAD_CTL_RCAL_HS_40UA);
    SD1DcvUtil::connectSwitchtoCalbus(ipins, R10K2, FORCE | SENSE, CONNECT);
    break;
  case CAL_RESISTOR_100000_OHM:
    ///data = CAL_LOAD_CTL_RCAL_4UA_WE |
    ///  (CAL_LOAD_CTL_RCAL_HF_4UA) | (CAL_LOAD_CTL_RCAL_HS_4UA);
    SD1DcvUtil::connectSwitchtoCalbus(ipins, R200K, FORCE | SENSE, CONNECT);
    break;
  case CAL_RESISTOR_DISCONNECT:
    // Disconnect all resistors at once.
    ///data = (CAL_LOAD_CTL_RCAL_40MA_WE |
    ///  CAL_LOAD_CTL_RCAL_4MA_WE   |
    ///  CAL_LOAD_CTL_RCAL_400UA_WE |
    ///  CAL_LOAD_CTL_RCAL_40UA_WE  |
    ///  CAL_LOAD_CTL_RCAL_4UA_WE)  |
    ///  (0);
    SD1DcvUtil::connectSwitchtoCalbus(ipins, R24P9 | R100 | R2K37 | R10K2 | R200K, FORCE | SENSE, DISCONNECT);
    break;
  default:
    std::ostringstream buff;
    buff << "Illegal resistor name requested (" << r <<
      ") -- must be 10, 100, 1K, 10K, 100K or 'DISCONNECT'." ;
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
    break;
  }

  // Insert one relay settling delay after all relays have been switched (1
  // msec).
  checkLevelsBusy(ipins, 1e3);

  return true;
}

bool PpmuDcvUtil::connectCalBusToBackplane(utl_IPinML ipins,
  HSI2xCalBusConnections state)
{

  // Iterate through each board represented in the pin list.
  // Translate utl_IPinML to Core::Resource
  const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
  const unsigned seg0 = 0;

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  // That's appropriate, because the cal bus relays, are per-board resources.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    reg.setResource(hwc.getResource());

    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
           "Core::Instrument object not found", detail.str());
    }  // if instr
    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );

    switch (state) {
    case CAL_BUS_CONNECT:
    case CAL_BUS_DISCONNECT:
      // The enum values are defined in the header file as a set of constants,
      // whose values correspond to the CALBUS register values for all relays
      // closed, or all relays open.  No further masking of bits is required
      // here.
      reg.write(LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS, state);
      break;
    default:
      std::ostringstream buff;
      buff << "Illegal Cal Bus connect state requested (" << state << ") ." ;
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return false;
      break;
    };
  };  // for sItr

  return true;
}

namespace {
  // This maps resistor names (enum constants) to floating-point resistor
  // values.  The map implementation should be efficient, even if the enum
  // constants happen to be large integers.
  std::map<int,double> resistorValues;
};

double PpmuDcvUtil::nominalResistorValue(PpmuResistorHighConnections rname)
{
  static bool mapInitialized = false;
  if (! mapInitialized)
  {
    // Must initialize the map the first time.
    resistorValues[CAL_RESISTOR_10_OHM]     = 10;
    resistorValues[CAL_RESISTOR_100_OHM]    = 100;
    resistorValues[CAL_RESISTOR_1000_OHM]   = 1000;
    resistorValues[CAL_RESISTOR_10000_OHM]  = 10000;
    resistorValues[CAL_RESISTOR_100000_OHM] = 100000;
    // Note do not add "DISCONNECT" to the map.  The map should contain only
    // actual resistor values, not all enum members.
    // resistorValues[CAL_RESISTOR_DISCONNECT] = n/a

    mapInitialized = true;
  }

  // check for valid resistor name
  if (resistorValues.find(rname) == resistorValues.end()) {
    std::ostringstream buff;
    buff << "Unknown resistor value requested for index [" << rname << "] ." ;
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return -1.0;
  }
  else {
    // valid resistor
    return resistorValues[rname];
  }
}

bool PpmuDcvUtil::connectPpmutoCalBus(utl_IPinML pins,
  PpmuPpmuConnections state)
{
  PpmuPpmuInternalConnections EF_ES_state(PPMU_DISCONNECT_EF_AND_ES);

  // Error checking / parameter validation.
  // The caller specifies relay state using the user-friendly enum names.  The
  // new state for the HF / HS relays, as well as the EF / ES switches will be
  // set accordingly in this method.  In both cases, the enum values are
  // defined in the header file as a set of constants, whose values correspond
  // to the hardware register values for both relays closed, or both relays
  // open.  No further masking of bits is required here.
  switch (state) {
  case PPMU_DISCONNECT :
    EF_ES_state = PPMU_DISCONNECT_EF_AND_ES;
    break;
  case PPMU_CONNECT :
    EF_ES_state = PPMU_CONNECT_EF_AND_ES;
    break;
  default:
    std::ostringstream buff;
    buff << "Illegal Cal Bus connect state requested (" << state << ") ." ;
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
    break;
  };

  // Iterate through each board represented in the pin list.
  // Translate utl_IPinML to Core::Resource

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected PPMU's.
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    int chan = (*rItr).getInstrRelativeId();
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    // To reduce the possibility of hot-switching relays, control relays first
    // when closing (turning on).  Control relays last when opening.
    if (state == PPMU_CONNECT) {
      // Set the BD_CHF and BD_CHS relays.
      SD1DcvUtil::connectSwitchtoCalbus(pins, SD1DcvUtil::getPpmuEFSwitch(chan), FORCE | SENSE, CONNECT);///reg.write(CAL_SWITCH_CTL, state);
      // Set the E_F and E_S switches to connect the PEIC PMU bus to the PMU bus
      // segment between PPMU and ADC.
      reg.write(PE_CEN_MON_CTL, EF_ES_state);
    }
    else {  // DISCONNECT
      SD1DcvUtil::connectSwitchtoCalbus(pins, SD1DcvUtil::getPpmuEFSwitch(chan), FORCE | SENSE, DISCONNECT);///reg.write(CAL_SWITCH_CTL, state);
      reg.write(PE_CEN_MON_CTL, EF_ES_state);
    }
  };  // for rItr

  return true;
}

///the internal work on this register seems complet to work on HSI2x, only have to remove the enum name references to Ppmu
bool PpmuDcvUtil::connectPpmuBustoPeCalBus(utl_IPinML pins,
   PpmuPpmuInternalConnections state)
{
  ///PpmuPpmuInternalConnections EF_ES_state(PPMU_DISCONNECT_EF_AND_ES);

  // Error checking / parameter validation.
  // The caller specifies relay state using the user-friendly enum names.  The
  // new state for the HF / HS relays, as well as the EF / ES switches will be
  // set accordingly in this method.  In both cases, the enum values are
  // defined in the header file as a set of constants, whose values correspond
  // to the hardware register values for both relays closed, or both relays
  // open.  No further masking of bits is required here.
  switch (state) {
  case PPMU_DISCONNECT_EF_AND_ES:
  case PPMU_DISCONNECT_EF:
  case PPMU_DISCONNECT_ES:
  case PPMU_CONNECT_EF_AND_ES:
  case PPMU_CONNECT_EF:
  case PPMU_CONNECT_ES:
    break;
  default:
    std::ostringstream buff;
    buff << "Illegal Cal Bus connect state requested (" << state << ") ." ;
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  };

  // Iterate through each board represented in the pin list.
  // Translate utl_IPinML to Core::Resource

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected PPMU's.
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());
    // To reduce the possibility of hot-switching relays, control relays first
    // when closing (turning on).  Control relays last when opening.

    // Set the E_F and E_S switches to connect the PEIC PMU bus to the PMU bus
    // segment between PPMU and ADC.
    reg.write(PE_CEN_MON_CTL, state);
  };  // for sItr
  return true;
}

///the internal work on this register seems complet to work on HSI2x, only have to remove the enum name references to Ppmu
bool PpmuDcvUtil::connectPpmuInternaltoPpmuBus(utl_IPinML pins, PpmuPpmuInternalConnections state)
{
  ///PpmuPpmuInternalConnections EF_ES_state(PPMU_DISCONNECT_INT_EF_AND_ES);

  // Error checking / parameter validation.
  // The caller specifies relay state using "user-friendly" enum names.  The
  // new state for the PMU internal EF / ES switches will be set accordingly
  // to the requested state in this method.  The enum values are defined in
  // the header file as a set of constants, whose values correspond to the
  // hardware register values for both relays closed, or both relays open.  No
  // further masking of bits is required here.

  switch (state) {
  case PPMU_DISCONNECT_INT_EF_AND_ES:
  case PPMU_DISCONNECT_INT_EF:
  case PPMU_DISCONNECT_INT_ES:
  case PPMU_CONNECT_INT_EF_AND_ES:
  case PPMU_CONNECT_INT_EF:
  case PPMU_CONNECT_INT_ES:
    break;
  default:
    std::ostringstream buff;
    buff << "Illegal Internal Cal Bus connect state requested (" << state << ") ." ;
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  };

  // Iterate through each board represented in the pin list.
  // Translate utl_IPinML to Core::Resource
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  // The INT_EF / ES switches are one per pin.  No pin list filtering is
  // necessary.

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected PPMU's.

  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());
    // Set the CON_PMU_INT_EF and CON_PMU_INT_ES switches (one per pin).
    reg.write(PE_CH_DIAG, state);
  };  // for rItr

  return true;
}

// Convert bit weight from string to floating point representation.
double PpmuDcvUtil::getAdcLsbWeight(void)
{
  return ADC_ACCUM_ADC_READ_LSB;
}

// Define the "key" type for the set used in checkDuplicatePins(), and the
// comparison operator to compare two keys for less than (<).  The key is the
// type of element that the set contains.  "Slice" means a PE chip here, but
// generally, could be any subsection / partition of the board.
typedef struct {int slot; int slice;} keyStruct;

struct keyComp {
  bool operator() (const keyStruct& k1, const keyStruct& k2) const
  {return (memcmp(&k1, &k2, sizeof(keyStruct)) < 0);}
};

typedef std::set<keyStruct, keyComp> PEsetType;

bool PpmuDcvUtil::waitForMeasure(
  const LTXC::Core::Resource &rsrc,
  double timeout)
{
  bool timeoutStatus(false);
  Core::HWContext hwc;

  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd() && !timeoutStatus; ++segItr) {
    hwc.getRegister().setResource(*segItr);  // Assure HWC references our instrument.
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::Register &reg(hwc.getRegister());

    reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.
    Core::RegisterBus &regBus((*segItr).getRegisterBus());

    Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 1 sec timeout.
    if (!hwc.isSimMode()){
      int  timeOutInUSec(timeout * 1000000);
      adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), timeOutInUSec);
    }
    reg.waitForTag(adcTag);

    if (adcBusy->isSet()) {
      if (!hwc.isSimMode())
        timeoutStatus = true;
      reg.write(ADC_CSR, ADC_CSR_ABORT);
      reg.read(ADC_CSR);
      hwc.usDelay().wait(reg.getTag(10000).get()); // 10 msec
    } else {
      if (!(reg.read(ADC_ACCUM) & ADC_ACCUM_TRIGGERED)) {
        if (!hwc.isSimMode())
          timeoutStatus = true;
        reg.write(ADC_CSR, ADC_CSR_ABORT);
        reg.read(ADC_CSR);
        hwc.usDelay().wait(reg.getTag(10000).get()); // 10 msec
      }
    }
  }
  return timeoutStatus;
}

bool PpmuDcvUtil::waitForMeasure(
  utl_IPinML const & pins,
  double timeout)
{
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  return waitForMeasure(rsrc, timeout);
}

void PpmuDcvUtil::setDutsafe(utl_IPinML const & iPins, bool state)
{
  // Get HW context
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());
    //std::cout << "segRsrc=" << hwc.getResource() << std::endl;
    //int const hwVal(state ? DUT_CONNECT_DUT_SAFE : 0);
    //std::cout << "state=" << state
    //  << ", hwVal=0x" << std::hex << (state ? DUT_CONNECT_DUT_SAFE : 0)
    //  << std::dec << std::endl;
    reg.write(DUT_CONNECT, DUT_CONNECT_DUT_SAFE_WE | (state ? DUT_CONNECT_DUT_SAFE : 0));

    // check for busy status
    {
      Core::RegisterBus &regBus((*sItr).getRegisterBus());
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(10000)); // Get tag and add ADC Busy == 0, with 1sec timeout.
      if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }
  }
}

void PpmuDcvUtil::outputDutsafe(utl_IPinML const & iPins, std::string const & msg)
{
  // Get HW context
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      int const chan((*rItr).getInstrRelativeId());
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());
      //std::cout << "rsrcItem=" << hwc.getResource() << std::endl;
      int const dutsafe(reg.read(DUT_CONNECT));
      int const dbgDutsafe(reg.read(DBG_DUT_CONNECT));
      std::cout << msg << ": chan=" << (chan+1)
        << ", dbgDutConReg=0x"  << std::hex << dbgDutsafe
        << ", dutConReg=0x"  << std::hex << dutsafe
        << ", pmuCon=0x"  << (dutsafe & DUT_CONNECT_PMU_CON)
        << ", drvCon=0x"  << (dutsafe & DUT_CONNECT_DRV_CON)
        << ", vcom=0x"    << (dutsafe & DUT_CONNECT_VCOM_MODE)
        << ", dutsafe=0x" << (dutsafe & DUT_CONNECT_DUT_SAFE) << std::dec
        << ", dbgDutsafe=0x" << (dbgDutsafe & DBG_DUT_CONNECT_DUT_SAFE) << std::dec
        << ", state=" << ((dutsafe & DUT_CONNECT_DUT_SAFE) == 0 ? "disable" : "enable") << std::endl;
    }
  }
}

void PpmuDcvUtil::readADCVoltageMeasure(
  utl_IPinML pins,
  unsigned  numSamples,
  FloatS1D& results,
  FloatS1D  simValue,
  double    settlingDelay,
  bool      relayControlActive,
  int writePE_CEN_MON,
  int writePE_CH_DIAG,
  int writePE_CH_MON,
  bool useRealCal)
{
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected pins (ADC's).
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    // Set number of samples.
    if (numSamples > Helios::MAX_ADC_SAMPLES) {
      std::ostringstream buff;
      buff << "Unacceptable number of samples requested from ADC (" << numSamples << ") ." ;
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }

    // setup for measure voltage
    reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | 0));

    unsigned int data(0);
    data = (ADC_CSR_SMPL_WE | (((numSamples - 1) << ADC_CSR_SMPL_OFFSET) & ADC_CSR_SMPL));
    reg.write(ADC_CSR, data);

    // reset the measure register
    reg.write(ADC_ACCUM, ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE);


    // Start ADC conversion simultaneously, on all selected ADC's.  There is no
    // broadcast write in the PCIe bus architecture.  You can write to all
    // instances (resources) on a single board, but multiple boards must be
    // handled sequentially.  With that said, iterating through all selected
    // boards should be fairly quick.  For slot iteration purposes, rsrc
    // should be just as good as an "all pins" resource.

    // disable the MV calfactor use in the FPGA
    reg.write(ADC_CAL_MODE,
      ADC_CAL_MODE_ADC_CAL_INH_WE    | ADC_CAL_MODE_ADC_CAL_INH   |
      ADC_CAL_MODE_ADC_CAL_CM_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH);

    // TBD: add a work-around fix for the glitch issue. Need to remove when FPGA is fixed.
    if (writePE_CEN_MON != -1)
      reg.write(PE_CEN_MON_CTL, writePE_CEN_MON);
    if (writePE_CH_DIAG != -1)
      reg.write(PE_CH_DIAG, writePE_CH_DIAG);
    if (writePE_CH_MON != -1)
      reg.write(PE_CH_MON_CTL, writePE_CH_MON);

    reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory -- CWLEE

    // check for busy status
    {
      Core::RegisterBus &regBus((*sItr).getRegisterBus());
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      int  settlingDelayInUSec(settlingDelay * 1000000);
      Core::HwStatus::TagPtr adcTag(reg.getTag(settlingDelayInUSec)); // Get tag and add ADC Busy == 0, with 1sec timeout.
      if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }

    reg.write(ADC_CSR, ADC_CSR_GO);
  }

  // max wait is 1 second
  if (waitForMeasure(pins, 1.0)) {
    std::ostringstream buff;
    buff << "Timeout when waiting for ADC measurement to be completed.";
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  // If running in sim, copy the caller-supplied simulated value to the
  // results.  Do not attempt to read the ADC convert complete status.
  if (Core::TesterBusIf::isSimMode()) {
    results = simValue;
    return;
  }

  // Check for ADC conversion complete on all selected ADC's (Tag read).
  // The register to poll is LVL_STATUS, bit field ADC_BUSY.  Then, read the
  // ADC results data.
  UTL::RWFloatS1DIter resultsItr = results.Begin();

  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {

    // Read samples from each ADC sequentially.  This will push data onto
    // the vector in the same order that resources appear in the resource
    // list, which should be the same order that pins appear in the filtered
    // utl_IPinML pin list.  This is why the API description says
    //    "Specifying more than one pin on the same PE is considered an error."
    // Read from register PMU_ADC, LSB weight is read from file PHX_HSI2x.h.

    int thisSlot = sItr.getSlotId();

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
    Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

    //bool isFirstChan(true);
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      int chan = (*rItr).getInstrRelativeId();

      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());
      unsigned int data (reg.read(ADC_ACCUM) & ADC_ACCUM_ADC_READ);
      double float_data = 0.0;
      Cosmos::ConstArrayOfDouble const &adcCoeff(
        useRealCal ?
        calData.factoryCal.adc.getElement()[chan].getDArray() :
        calData.factoryCal.adc.getDefault());
      double const offset(adcCoeff[Core::InstrCal::COEFF_C0]);
      double const gain(adcCoeff[Core::InstrCal::COEFF_C1]);

      float_data = SD1DcvUtil::convertSignInt2Double(data, ADC_ACCUM_ADC_READ_LSB, ADC_ACCUM_ADC_READ);
      float_data /= numSamples;

#     if (DISPLAY_SAMPLES)
        std::cout<<"-------------------------------------"<<std::endl;
        std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
        std::cout<<"-------------------------------------"<<std::endl;

        std::cout<<"ADC Meas Mem"<<std::endl;
        reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory

        for(int ii = 0; ii < numSamples; ii++){
          unsigned int rdData = reg.read(ADC_MEAS) & ADC_MEAS_DAT;
          double vMeas(SD1DcvUtil::convertSignInt2Double(rdData, ADC_MEAS_DAT_LSB, ADC_MEAS_DAT));
          std::cout<<"sample "<<ii+1<<" = 0x"<<std::hex<<rdData<<std::dec<<" = "<<vMeas<<std::endl;
        }
        std::cout<<"offset="<<offset<<" gain="<<gain<<std::endl;
        std::cout<<"data=(meas-offset)/gain"<<std::endl;
#     endif

      ///Array_Index++;
      float_data = float_data * gain + offset;

      *resultsItr = float_data;
      ++resultsItr;
    }  // for rItr
  }  // for sItr

  // Do not open/restore the ADC input relays.  That's the responsibility of
  // the diag "cleanup" function.  We want to leave the hardware settings in a
  // suitable state for debugging at a datalog breakpoint.

  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    // sItr represents a resource group for the current slot.  Therefore, the
    // ResourcePusher will address all resources on the current slot/board.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    // enable the MV calfactor use in the FPGA
    reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH_WE);
  }

  return;
}

void PpmuDcvUtil::readADCCurrentMeasure(
  utl_IPinML pins,
  unsigned numSamples,
  FloatS1D& results,
  FloatS1D simValue,
  PpmuIRanges Irange,
  double settlingDelay,
  int writePE_CEN_MON,
  int writePE_CH_DIAG,
  int writePE_CH_MON,
  bool useRealCal)
{
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected pins (ADC's).
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    // Set number of samples.
    if (numSamples > Helios::MAX_ADC_SAMPLES) {
      std::ostringstream buff;
      buff << "Unacceptable number of samples requested from ADC (" << numSamples << ") ." ;
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }

    // setup for measure current 
    reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | PMU_CFG_MVMI));

    unsigned int data(0);
    data = (ADC_CSR_SMPL_WE | (((numSamples - 1) << ADC_CSR_SMPL_OFFSET) & ADC_CSR_SMPL));
    reg.write(ADC_CSR, data);

    // reset the measure register
    reg.write(ADC_ACCUM, ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE);


    // Start ADC conversion simultaneously, on all selected ADC's.  There is no
    // broadcast write in the PCIe bus architecture.  You can write to all
    // instances (resources) on a single board, but multiple boards must be
    // handled sequentially.  With that said, iterating through all selected
    // boards should be fairly quick.  For slot iteration purposes, rsrc
    // should be just as good as an "all pins" resource.

    // disable the MV calfactor use in the FPGA
    reg.write(ADC_CAL_MODE,
      ADC_CAL_MODE_ADC_CAL_INH_WE    | ADC_CAL_MODE_ADC_CAL_INH   |
      ADC_CAL_MODE_ADC_CAL_CM_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH);

    if (writePE_CEN_MON != 1)
      reg.write(PE_CEN_MON_CTL, writePE_CEN_MON);
    if (writePE_CH_DIAG != -1)
      reg.write(PE_CH_DIAG, writePE_CH_DIAG);
    if (writePE_CH_MON != -1)
      reg.write(PE_CH_MON_CTL, writePE_CH_MON);

    reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory -- CWLEE

    // check for busy status
    Core::RegisterBus &regBus((*sItr).getRegisterBus());
    Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
    int  settlingInUSec(settlingDelay * 1000000);
    Core::HwStatus::TagPtr adcTag(reg.getTag(settlingInUSec)); // Get tag and add ADC Busy == 0, with 1sec timeout.
    if (!hwc.isSimMode())
      adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
    reg.waitForTag(adcTag);

    reg.write(ADC_CSR, ADC_CSR_GO);
  }

  // max wait is 1 second
  if (waitForMeasure(pins, 1.0)) {
    std::ostringstream buff;
    buff << "Timeout when waiting for ADC measurement to be completed.";
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  // If running in sim, copy the caller-supplied simulated value to the
  // results.  Do not attempt to read the ADC convert complete status.
  if (Core::TesterBusIf::isSimMode()) {
    results = simValue;
    return;
  }

  // Check for ADC conversion complete on all selected ADC's (Tag read).
  // The register to poll is LVL_STATUS, bit field ADC_BUSY.  Then, read the
  // ADC results data.
  UTL::RWFloatS1DIter resultsItr = results.Begin();

  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {

    // Read samples from each ADC sequentially.  This will push data onto
    // the vector in the same order that resources appear in the resource
    // list, which should be the same order that pins appear in the filtered
    // utl_IPinML pin list.  This is why the API description says
    //    "Specifying more than one pin on the same PE is considered an error."
    // Read from register PMU_ADC, LSB weight is read from file PHX_HSI2x.h.

    int thisSlot = sItr.getSlotId();

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
    Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
    
    //bool isFirstChan(true);
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      int chan = (*rItr).getInstrRelativeId();

      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());
      unsigned int data (reg.read(ADC_ACCUM) & ADC_ACCUM_ADC_READ);
      double float_data = 0.0;
      Cosmos::ConstArrayOfDouble const &adcCoeff(
        useRealCal ?
        calData.factoryCal.adc.getElement()[chan].getDArray() :
        calData.factoryCal.adc.getDefault());
      double const offset(adcCoeff[Core::InstrCal::COEFF_C0] / ADC_ACCUM_ADC_READ_LSB * ADC_ACCUM_ADC_READ_LSB_arr[Irange]);
      double const gain(adcCoeff[Core::InstrCal::COEFF_C1]);

      float_data = SD1DcvUtil::convertSignInt2Double(data, ADC_ACCUM_ADC_READ_LSB_arr[Irange], ADC_ACCUM_ADC_READ);
      float_data /= numSamples;

#     if (DISPLAY_SAMPLES)
        std::cout<<"-------------------------------------"<<std::endl;
        std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
        std::cout<<"-------------------------------------"<<std::endl;

        std::cout<<"ADC Meas Mem"<<std::endl;
        reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory

        for(int ii = 0; ii < numSamples; ii++){
          unsigned int rdData = reg.read(ADC_MEAS) & ADC_MEAS_DAT;
          double vMeas(SD1DcvUtil::convertSignInt2Double(rdData, ADC_MEAS_DAT_LSB, ADC_MEAS_DAT));
          //std::cout<<"sample "<<ii+1<<" = 0x"<<std::hex<<rdData<<std::dec<<" = "<<vMeas<<std::endl;
        }
        std::cout<<"offset="<<offset<<" gain="<<gain<<std::endl;
        std::cout<<"data=(meas-offset)/gain"<<std::endl;
#     endif

      ///Array_Index++;
      float_data = float_data * gain + offset;

      *resultsItr = float_data;
      ++resultsItr;
    }  // for rItr
  }  // for sItr

  // Do not open/restore the ADC input relays.  That's the responsibility of
  // the diag "cleanup" function.  We want to leave the hardware settings in a
  // suitable state for debugging at a datalog breakpoint.

  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    // sItr represents a resource group for the current slot.  Therefore, the
    // ResourcePusher will address all resources on the current slot/board.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    // enable the MV calfactor use in the FPGA
    reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH_WE);
  }

  return;
}

void PpmuDcvUtil::readADCVoltageMeasureAndMaxMin(
  utl_IPinML pins,
  int  numSamples,
  FloatS1D& results,
  FloatS1D  simValue,
  FloatS1D& maxSample,
  FloatS1D& minSample,
  double    settlingDelay,
  bool      relayControlActive,
  int writePE_CH_MON,
  bool useRealCal)
{
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected pins (ADC's).
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    // Set number of samples.
    if (numSamples > Helios::MAX_ADC_SAMPLES) {
      std::ostringstream buff;
      buff << "Unacceptable number of samples requested from ADC (" << numSamples << ") ." ;
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }

    // setup for measure voltage
    reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | 0));

    unsigned int data(0);
    data = (ADC_CSR_SMPL_WE | (((numSamples - 1) << ADC_CSR_SMPL_OFFSET) & ADC_CSR_SMPL));
    reg.write(ADC_CSR, data);

    // reset the measure register
    reg.write(ADC_ACCUM, ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE);

    // Start ADC conversion simultaneously, on all selected ADC's.  There is no
    // broadcast write in the PCIe bus architecture.  You can write to all
    // instances (resources) on a single board, but multiple boards must be
    // handled sequentially.  With that said, iterating through all selected
    // boards should be fairly quick.  For slot iteration purposes, rsrc
    // should be just as good as an "all pins" resource.

    // disable the MV calfactor use in the FPGA
    reg.write(ADC_CAL_MODE,
      ADC_CAL_MODE_ADC_CAL_INH_WE    | ADC_CAL_MODE_ADC_CAL_INH   |
      ADC_CAL_MODE_ADC_CAL_CM_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH);

    if (writePE_CH_MON != -1)
      reg.write(PE_CH_MON_CTL, writePE_CH_MON);

    reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory -- CWLEE

    // check for busy status
    Core::RegisterBus &regBus((*sItr).getRegisterBus());
    Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
    int  settlingDelayInUSec(settlingDelay * 1000000);
    Core::HwStatus::TagPtr adcTag(reg.getTag(settlingDelayInUSec)); // Get tag and add ADC Busy == 0, with 1sec timeout.
    if (!hwc.isSimMode())
      adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
    reg.waitForTag(adcTag);

    reg.write(ADC_CSR, ADC_CSR_GO);
  }

  // max wait is 1 second
  if (waitForMeasure(pins, 1.0)) {
    std::ostringstream buff;
    buff << "Timeout when waiting for ADC measurement to be completed.";
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  // If running in sim, copy the caller-supplied simulated value to the
  // results.  Do not attempt to read the ADC convert complete status.
  if (Core::TesterBusIf::isSimMode()) {
    FloatS1D maxValue(pins.GetNumPins(), 0.006);
    FloatS1D minValue(pins.GetNumPins(), 0.002);

    results   = simValue;
    maxSample = maxValue;
    minSample = minValue;
    return;
  }

  // Check for ADC conversion complete on all selected ADC's (Tag read).
  // The register to poll is LVL_STATUS, bit field ADC_BUSY.  Then, read the
  // ADC results data.
  UTL::RWFloatS1DIter resultsItr = results.Begin();
  UTL::RWFloatS1DIter maxItr     = maxSample.Begin();
  UTL::RWFloatS1DIter minItr     = minSample.Begin();

  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {

    // Read samples from each ADC sequentially.  This will push data onto
    // the vector in the same order that resources appear in the resource
    // list, which should be the same order that pins appear in the filtered
    // utl_IPinML pin list.  This is why the API description says
    //    "Specifying more than one pin on the same PE is considered an error."
    // Read from register PMU_ADC, LSB weight is read from file PHX_HSI2x.h.

    int thisSlot = sItr.getSlotId();

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
    Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

    //bool isFirstChan(true);
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      int chan = (*rItr).getInstrRelativeId();

      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());
      unsigned int data (reg.read(ADC_ACCUM) & ADC_ACCUM_ADC_READ);
      double float_data = 0.0;
      Cosmos::ConstArrayOfDouble const &adcCoeff(
        useRealCal ?
        calData.factoryCal.adc.getElement()[chan].getDArray() :
        calData.factoryCal.adc.getDefault());
      double const offset(adcCoeff[Core::InstrCal::COEFF_C0]);
      double const gain(adcCoeff[Core::InstrCal::COEFF_C1]);

      float_data = SD1DcvUtil::convertSignInt2Double(data, ADC_ACCUM_ADC_READ_LSB, ADC_ACCUM_ADC_READ);
      float_data /= numSamples;

#     if (DISPLAY_SAMPLES)
        std::cout<<"-------------------------------------"<<std::endl;
        std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
        std::cout<<"-------------------------------------"<<std::endl;

        std::cout<<"ADC Meas Mem"<<std::endl;
#     endif
      reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory

      double max = -999999.0;
      double min =  999999.0;
      for(int ii = 0; ii < numSamples; ii++){
        double vMeas(SD1DcvUtil::convertSignInt2Double(data, ADC_MEAS_DAT_LSB, ADC_MEAS_DAT));

        vMeas = (vMeas - offset) / gain;

        if (vMeas > max)
          max = vMeas;
        if (vMeas < min)
          min = vMeas;
#       if (DISPLAY_SAMPLES)
          unsigned int rdData = reg.read(ADC_MEAS) & ADC_MEAS_DAT;
          std::cout<<"sample "<<ii+1<<" = 0x"<<std::hex<<rdData<<std::dec<<" = "<<vMeas<<std::endl;
#       endif
      }

#     if (DISPLAY_SAMPLES)
        std::cout<<"offset="<<offset<<" gain="<<gain<<std::endl;
        std::cout<<"data=(meas-offset)/gain"<<std::endl;
#     endif

      ///Array_Index++;
      float_data = float_data * gain + offset;

      *resultsItr = float_data;
      *maxItr = max;
      *minItr = min;

      ++resultsItr;
      ++maxItr;
      ++minItr;
    }  // for rItr
  }  // for sItr

  // Do not open/restore the ADC input relays.  That's the responsibility of
  // the diag "cleanup" function.  We want to leave the hardware settings in a
  // suitable state for debugging at a datalog breakpoint.

  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    // sItr represents a resource group for the current slot.  Therefore, the
    // ResourcePusher will address all resources on the current slot/board.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    // enable the MV calfactor use in the FPGA
    reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH_WE);
  }

  return;
}

//Reset ADC relays to system default values. To be used to cleanup after readADCVoltageMeasure()
bool  PpmuDcvUtil::resetAdcInput(utl_IPinML pins){
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Translate utl_IPinML to Core::Resource
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    // enable the MV calfactor use in the FPGA - this is disabled in readADCVoltageMeasure
    reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH_WE);
  }
  return(true);
}

// Returns true if hardware is busy, false if not busy.
// delay is in second
bool PpmuDcvUtil::checkLevelsBusy(const utl_IPinML &pins, double delay)
{
  // Translate utl_IPinML to Core::Resource
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  return(checkLevelsBusy(rsrc, delay));
}

// Returns true if hardware is busy, false if not busy.
// delay is in second
bool PpmuDcvUtil::checkLevelsBusy(const LTXC::Core::Resource &rsrc, double delay)
{
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // If running in sim, return false (not busy)
  if (UTL_SYSTEMDIAG::IsSimulationMode()) {
    return false;
  }

  // Check for ADC/DAC/PE/RLY busy status. The register to poll
  // is LVL_STATUS, bit field ADC_BUSY, DAC_BUSY, PE_BUSY, RLY_BUSY.

  // Loop through all slots.
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::Resource res(*sItr);
    Core::RegisterBus& regBus(*res.currRegisterBus());
    // Tie the register obj to the Register bus for the current slot/board.
    // 'reg' serves here as an access point into the RegisterBus object.
    // The register address (function code) is irrelevant.
    reg.setRegisterBus(regBus);

    // Create a status item (i.e. object) that looks at the status bit in
    // the CSR.  LVLBSY is defined in HSI2xInstrument.cpp (config driver).
    Core::HwStatus::ItemPtr statusItem = regBus.getStatusItem("LVLBSY");

    // Define a tag associated with the CSR bits of interest.  This will be
    // an event tag, where the event is "all bits clear".  The tag mechanism
    // will wait up to 'timeout' usec for the bits to clear.  This will work
    // in regular execution, or in a sequence.
    unsigned int timeout = 1000000; // in microseconds
    int  delayInUSec(delay * 1000000);
    Core::HwStatus::TagPtr tag(reg.getTag(delayInUSec));
    tag->append(Core::HwStatus::Event(statusItem, Core::HwStatus::IsClear), timeout);

    // This will wait for each tag (i.e. each slot) sequentially.  I'm not
    // sure how to wait for all slots in parallel.
    //Cosmos::CpuTickTime startTime;
    reg.waitForTag(tag);
    //Cosmos::CpuTickTime endTime;
    //double measTime(endTime.time(startTime));
    //std::cout << "delay=" << delay << ", measTime=" << measTime << std::endl;

    // Check timeout
    if (statusItem->isSet()) {
      return true;  // timeout
    }

  }  // for sItr

  return false;
}

unsigned int PpmuDcvUtil::getNumPpmuChannelsPerBoard(void)
{
  return Helios::MAX_DUTCHANNELS_PER_BOARD;  // from HeliosGlobals.h
}

unsigned int PpmuDcvUtil::getNumPpmuResourcesPerBoard(unsigned int slot)
{
  // Compose a resource name of the form "Slot7".  TesterBus does not expect
  // leading zeroes, and the default stream operators do not insert them.
  ostringstream buff;
  buff << "Slot" << slot;
  Core::Resource groupRsrc(buff.str());

  // Loop through all selected boards (there should be just one).
  unsigned int arraySize = 0;
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    arraySize = (*sItr).getArraySize();
    break;
  }

  return arraySize;
}

unsigned int PpmuDcvUtil::getNumPpmuChannelsPerSystem(void)
{
  bool rsrcValid;
  Core::Resource AllHsi2xRsrc("HSI2x", &rsrcValid);

  return AllHsi2xRsrc.getArraySize();
}

