////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2017
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:     Anthony Thongkham
// Module:     AT1xCalDataLIB.cpp
//
// Description:
//      Unit test for testing AT1x CalData loading.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <testerbus/manager/TesterBusIf.h>
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"   // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include <unit_test/LtxUtso.h>
#include "dev/UnisonDriver.h"
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using namespace LTXC::PHX_AT1x;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

bool isDebug() {
  static bool debug = !!::getenv("CAL_DATA_HW_DEBUG");
  return debug;
}

//----------------------------------------------------------------------------
class TestMsg 
{
public:
  TestMsg(std::string msg) : _msg(msg) {
    std::cout << "-----------------------------" << std::endl;
    std::cout << "Entering TEST(" << _msg << ")" << std::endl;
  }

  ~TestMsg() {
    std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
  }
private:
  const std::string  _msg;
};

//----------------------------------------------------------------------------

UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

}; // namespace

TEST(InitializeAdapterBoard)
{
  bool DBDone(false);
  StringS DB("my_bd");

  const Core::Resource allAT1xRsrc("AT1x");
  int numOfAt1xSlots(0);
  for (Core::SlotRsrcIter slotItr(allAT1xRsrc); !slotItr.atEnd(); ++slotItr) {
    ++numOfAt1xSlots;
  }
  
  if (numOfAt1xSlots >= 2) {
    DB = "my_bd_2slots";
  }
    
  Adapterboard AB(DB);
  if (AB.Valid()) {
    BaseSymbol *symb = TR_FindSymbol((const char *)DB);
    if (symb != NULL) {
      EV_CURTP -> SetActiveLoadboard(symb);
      std::cout << "Setting Adapterboard to " << DB << std::endl;
      DBDone = true;
    }
  }
  
  CHECK(DBDone == true);
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  TestMsg tm("ExtendedValidation");
  PinML pins("AllPins");
  StringS pinName = pins[0].GetName();
  char const IUname[] = "";
  char const drivername[] = "digital";
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
  UTL_AddValidationTypes((const char *)pinName, &hwType, 1);  
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);

}

//----------------------------------------------------------------------------
TEST(CompareCalDataWithHw)
{
  TestMsg tm("CompareCalDataWithHw");
  PinML pins("AllPins");

  AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
  utl_IPinML iPins(UTL_GetInternalPinML(pins));
  iPins.DisableInvalidPins();
  Core::HWContext hwc;
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::ResourceItem const & firstRsrcItem(sItr->getFirstResourceItem());
    int const slotId(firstRsrcItem.getSlotId());
    int const segIdx(firstRsrcItem.getInstrRelativeId() / MAX_RESOURCES_PER_SEGMENT);
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*sItr);
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo()));

    // per segment values

    for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
      // FV
      Cosmos::ConstArrayOfDouble const &fvCoeff(calData.ppmu.fv.getElement()[rangeIdx][segIdx].getDArray());

      unsigned int regValue(rangeIdx * 4); // 0,4 for C0,C1,C2,C3
      reg.write(BD_DCAL_P, regValue); // auto-increment

      for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
        unsigned int const hwValue(reg.read(BD_DCAL) & BD_DCAL_DATA);
        double const coeff(fvCoeff[idx]);
        unsigned int value(0);
        if (idx == 1) { // for C1 or gain, it is an unsigned number
          value = (static_cast<unsigned int>(static_cast<int>(coeff / BD_DCAL_DATA_LSB_arr[idx] + 0.5)));
          if (value > BD_DCAL_DATA)
            value = BD_DCAL_DATA;
          value &= BD_DCAL_DATA;
        } else { // for C0, C2, C3, it is a 2s-complement
          value = calDataUtil->convertTwosComplement(coeff, BD_DCAL_DATA_LSB_arr[idx], BD_DCAL_DATA);
        }
        
        if (isDebug()) {
          std::cout << "FV: slot=" << slotId
            << ", segIdx=" << segIdx
            << ", coeff=" << coeff
            << std::hex
            << ", swValue=0x" << value
            << ", hwValue=0x" << hwValue
            << std::dec << std::endl;
        }
        CHECK_EQUAL(value, hwValue);
      }
    }

    // per pin values

    for (Core::RsrcItemIter itr(*sItr); !itr.atEnd(); ++itr) {
      int const chanId(itr.getInstrRelativeId());
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // MI and CMR
      for (int rangeIdx(0); rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
        unsigned int regValue(rangeIdx * 5); // 0,5 for C0,C1,C2,C3,CM
        reg.write(BD_ICAL_P, regValue); // auto-increment
        Cosmos::ConstArrayOfDouble const &miCoeff(calData.ppmu.mi.getElement()[rangeIdx][chanId].getDArray());
        Cosmos::ConstArrayOfDouble const &cmrrCoeff(calData.cmr.cmrr.getElement()[rangeIdx][chanId].getDArray());
        for (int idx(0); idx <= Core::InstrCal::COEFF_MAX; ++idx) {
          unsigned int const hwValue(reg.read(BD_ICAL) & BD_ICAL_DATA);
          double const coeff(idx < Core::InstrCal::COEFF_MAX ? miCoeff[idx] : cmrrCoeff[0]);
          unsigned int value(0);
          if (idx == 1) { // for C1 or gain, it is an unsigned number
            value = (static_cast<unsigned int>(static_cast<int>(coeff / BD_ICAL_DATA_LSB_arr[idx] + 0.5)));
            if (value > BD_ICAL_DATA)
              value = BD_ICAL_DATA;
            value &= BD_ICAL_DATA;
          } else { // for C0, C2, C3, it is a 2s-complement
            value = calDataUtil->convertTwosComplement(coeff, BD_ICAL_DATA_LSB_arr[idx], BD_ICAL_DATA);
          }
          if (isDebug()) {
            std::cout << "MI/CMR: slot=" << slotId
              << ", segIdx=" << segIdx
              << ", rangeIdx=" << rangeIdx
              << ", chanId=" << chanId
              << ", coeff=" << coeff
              << std::hex
              << ", swValue=0x" << value
              << ", hwValue=0x" << hwValue
              << std::dec << std::endl;
          }
          CHECK_EQUAL(value, hwValue);
        }
      }

      // LIN VTERM
      {
        Cosmos::ConstArrayOfDouble const &vtermCoeff(calData.linVTerm.vterm.getElement()[chanId].getDArray());
        unsigned int regValue(0); // 0 for C0,C1,C2,C3
        reg.write(LDR_DCAL_P, regValue); // auto-increment
        for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
          unsigned int const hwValue(reg.read(LDR_DCAL) & LDR_DCAL_DATA);
          double const coeff(vtermCoeff[idx]);
          unsigned int value(0);
          if (idx == 1) { // for C1 or gain, it is an unsigned number
            value = (static_cast<unsigned int>(static_cast<int>(coeff / LDR_DCAL_DATA_LSB_arr[idx] + 0.5)));
            if (value > LDR_DCAL_DATA)
              value = LDR_DCAL_DATA;
            value &= LDR_DCAL_DATA;
          } else { // for C0, C2, C3, it is a 2s-complement
            value = calDataUtil->convertTwosComplement(coeff, LDR_DCAL_DATA_LSB_arr[idx], LDR_DCAL_DATA);
          }
          if (isDebug()) {
            std::cout << "LIN VTERM: slot=" << slotId
              << ", segIdx=" << segIdx
              << ", chanId=" << chanId
              << ", coeff=" << coeff
              << std::hex
              << ", swValue=0x" << value
              << ", hwValue=0x" << hwValue
              << std::dec << std::endl;
          }
          CHECK_EQUAL(value, hwValue);
        }
      }

      // WFMS Hw Offset
      {
        double const &coeff(calData.wfmsHwOffset.hwOffset.getElement()[chanId].getD(0));
        unsigned int value(calDataUtil->convertTwosComplement(coeff, AT1x::HW_WF_VCAL_OFFSET_VAL_LSB, AT1x::HW_WF_VCAL_OFFSET_VAL));
        unsigned int hwValue;
        if (TesterBusIf::isSimMode()) {
          // since we cannot read WFMS HWOffset in simulator, we will get the value from CalData
          hwValue = value;
        } else {
          hwValue = calDataUtil->readWfmsHwOffset(chanId, hwc, reg, WF_SPI_CSR, WF_SPI_WR);
        }
        if (isDebug()) {
          std::cout << "Hw Offset: slot=" << slotId
            << ", segIdx=" << segIdx
            << ", chanId=" << chanId
            << ", coeff=" << coeff
            << std::hex
            << ", swValue=0x" << value
            << ", hwValue=0x" << hwValue
            << std::dec << std::endl;
        }
        CHECK_EQUAL(value, hwValue);
      }

      // WFMS ADC
      for (int secIdx(0); secIdx < AT1x::MAX_ADC_SECTIONS; ++secIdx) {
        unsigned int regValue(secIdx);
        reg.write(WF_VCAL_OFFSET_P, regValue); // auto-increment
        unsigned int const hwOffsetVal(reg.read(WF_VCAL_OFFSET) & WF_VCAL_OFFSET_VAL);
        reg.write(WF_VCAL_GAIN_P, regValue); // auto-increment
        unsigned int const hwGainVal(reg.read(WF_VCAL_GAIN) & WF_VCAL_GAIN_VAL);

        Cosmos::ConstArrayOfDouble const &mvCoeff(calData.wfms.mv.getElement()[secIdx][chanId].getDArray());
        double const mvOffsetCoeff(mvCoeff[0]);
        unsigned int mvOffsetVal(calDataUtil->convertTwosComplement(mvOffsetCoeff, WF_VCAL_OFFSET_VAL_LSB, WF_VCAL_OFFSET_VAL));
        if (isDebug()) {
          std::cout << "MV Offset: slot=" << slotId
            << ", segIdx=" << segIdx
            << ", secIdx=" << secIdx
            << ", chanId=" << chanId
            << ", coeff=" << mvOffsetCoeff
            << std::hex
            << ", swValue=0x" << mvOffsetVal
            << ", hwValue=0x" << hwOffsetVal
            << std::dec << std::endl;
        }
        CHECK_EQUAL(mvOffsetVal, hwOffsetVal);

        double const mvGainCoeff(mvCoeff[1]);
        unsigned int mvGainVal(static_cast<unsigned int const>(mvGainCoeff / WF_VCAL_GAIN_VAL_LSB + 0.5));
        if (mvGainVal > WF_VCAL_GAIN_VAL)
          mvGainVal = WF_VCAL_GAIN_VAL;
        mvGainVal &= WF_VCAL_GAIN_VAL;
        if (isDebug()) {
          std::cout << "MV Gain: slot=" << slotId
            << ", segIdx=" << segIdx
            << ", secIdx=" << secIdx
            << ", chanId=" << chanId
            << ", coeff=" << mvGainCoeff
            << std::hex
            << ", swValue=0x" << mvGainVal
            << ", hwValue=0x" << hwGainVal
            << std::dec << std::endl;
        }
        CHECK_EQUAL(mvGainVal, hwGainVal);
      }

    }
  }
}
