/*************************************************************************\
* (c) Copyright 2017, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Module : AT1xCalApplicator.cpp
// Purpose: AT1xCalibration Applicator
// History: 04/13/2017 Anthony T.  Rev. 1.0  Created

#include "AT1xCalApplicator.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/RsrcItemIter.h"
#include <map> // for std::map
#include <iomanip>  // for std::setw()
#include "math.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using namespace LTXC::PHX_AT1x;

namespace {
  int const indent1(18);
  int const indent2(10);
  int const indent3(5);
  int const indent4(13);

  bool isDebug() {
    static bool debug = !!::getenv("AT1x_CAL_APPLICATOR_DEBUG");
    return debug;
  }
}

// This code absolutely postively must be thread-safe !!!!
// There are NO private name space and NO static variables!
AT1xCalApplicator::AT1xCalApplicator(HWContext &hwc, int segId, int slotId, int firstChanId, AT1xCalData &calData): 
  segId(segId), // Unique Id of the CalApplicator
  slotId(slotId),
  firstChanId(firstChanId),
  segRsrc(hwc.getResource()),
  instrRsrcList(hwc.getResource().getInstrument().getResourceItemList())
  // Note: All references MUST be intialized
{
  maxChanPerSeg = MAX_RESOURCES_PER_SEGMENT;

  for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
    t_dut2p[chanId] = 0.0;

  loadCalData(hwc, calData);

  dcvHwAccess = AT1x::AT1xDcvHwAccess::getInstance();
  dcvHwAccess->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
}

void AT1xCalApplicator::loadCalData(Core::HWContext &hwc, AT1xCalData &calData)
{ // Load values from CAL file
  const Resource &rsrcs(hwc.getResource());
  for (ResourceItemList::const_iterator rItr(instrRsrcList.begin());rItr != instrRsrcList.end();rItr++) {
    if (!rsrcs.hasIntersect(**rItr))
      continue;

    // Get the rest of the data to operate on from the supplied calData object
    int const calDataChanId((*rItr)->getInstrRelativeId());
    int const calAppChanId(calDataChanId % maxChanPerSeg); // Instrument relative offset for cal file

    // per pin cal data values
    t_digp2dig[calAppChanId] = calData.timingCal.t_digp2dig.getElement()[calDataChanId].getDArray()[0];
    t_dig2ac[calAppChanId] = calData.timingCal.t_dig2ac.getElement()[calDataChanId].getDArray()[0];
    t_dig2wfms[calAppChanId] = calData.timingCal.t_dig2wfms.getElement()[calDataChanId].getDArray()[0];
    t_p2ac[calAppChanId] = calData.timingCal.t_p2ac.getElement()[calDataChanId].getDArray()[0];
    t_wfms2ac[calAppChanId] = calData.timingCal.t_wfms2ac.getElement()[calDataChanId].getDArray()[0];
    t_ch2tref_tc[calAppChanId] = calData.timingCal.t_ch2tref_tc.getElement()[calDataChanId].getDArray()[0];

    r_dc2dut[calAppChanId] = calData.pathResistance.r_dc2dut.getElement()[calDataChanId].getDArray()[0];
    r_dig2dut[calAppChanId] = calData.pathResistance.r_dig2dut.getElement()[calDataChanId].getDArray()[0];

    // per board cal data values
    t_trp2tref = calData.timingCal.t_trp2tref.getElement()[0].getDArray()[0];
    t_wfms2fpga = calData.timingCal.t_wfms2fpga.getElement()[0].getDArray()[0];
    t_tref2fpga = calData.timingCal.t_tref2fpga.getElement()[0].getDArray()[0];

    // intermediate calculated values
    t_p2wfms[calAppChanId] = t_p2ac[calAppChanId] + t_wfms2ac[calAppChanId];
    t_digp2p[calAppChanId] = t_digp2dig[calAppChanId] + t_dig2ac[calAppChanId] + t_p2ac[calAppChanId];

    // values returned to physical driver
    t_dutdrv[calAppChanId] = -t_ch2tref_tc[calAppChanId] - t_dut2p[calAppChanId] - t_trp2tref;
    t_dutrcv[calAppChanId] = -t_ch2tref_tc[calAppChanId]  + t_dut2p[calAppChanId] + 2 * t_p2wfms[calAppChanId] - t_trp2tref;
    t_dut2digp[calAppChanId] = t_dut2p[calAppChanId] + t_digp2p[calAppChanId] - t_digp2dig[calAppChanId];
    t_tmu2dut[calAppChanId] = t_dut2p[calAppChanId] + t_p2ac[calAppChanId] + t_wfms2ac[calAppChanId];
    t_tmu2trep[calAppChanId] = t_ch2tref_tc[calAppChanId] - t_p2ac[calAppChanId] - t_wfms2ac[calAppChanId];
  }

  if (isDebug()) {
    dump(timingCal | dcCal);
  }
}

void AT1xCalApplicator::printLine(std::string const & preStr, std::string const & perChanStr, int numOfChans)
{
  std::cout << preStr;
  for (int chanId(0); chanId < numOfChans; ++chanId)
    std::cout << std::setw(TAB) << perChanStr;
  std::cout << std::endl;
}

void AT1xCalApplicator::displayPerSegHeader()
{
  std::cout << "             ";
  std::cout << std::setw(indent1) << "Pos FV (C0)";
  std::cout << std::setw(indent1) << "Pos FV (C1)";
  std::cout << std::setw(indent1) << "Pos FV (C2)";
  std::cout << std::setw(indent1) << "Pos FV (C3)";
  std::cout << std::setw(indent1) << "Pos Atten (C0)";
  std::cout << std::setw(indent1) << "Pos Atten (C1)";
  std::cout << std::setw(indent1) << "Neg FV (C0)";
  std::cout << std::setw(indent1) << "Neg FV (C1)";
  std::cout << std::setw(indent1) << "Neg FV (C2)";
  std::cout << std::setw(indent1) << "Neg FV (C3)";
  std::cout << std::setw(indent1) << "Neg Atten (C0)";
  std::cout << std::setw(indent1) << "Neg Atten (C1)";
  std::cout << std::endl;
  printLine("             ", " -----------------", 12);
}

void AT1xCalApplicator::displayPerPinMiLinHeader()
{
  std::cout << "             ";
  std::cout << std::setw(indent1) << "Pos MI (C0)";
  std::cout << std::setw(indent1) << "Pos MI (C1)";
  std::cout << std::setw(indent1) << "Pos MI (C2)";
  std::cout << std::setw(indent1) << "Pos MI (C3)";
  std::cout << std::setw(indent1) << "Pos CMR (C0)";
  std::cout << std::setw(indent1) << "Neg MI (C0)";
  std::cout << std::setw(indent1) << "Neg MI (C1)";
  std::cout << std::setw(indent1) << "Neg MI (C2)";
  std::cout << std::setw(indent1) << "Neg MI (C3)";
  std::cout << std::setw(indent1) << "Neg CMR (C0)";
  std::cout << std::setw(indent1) << "LIN (C0)";
  std::cout << std::setw(indent1) << "LIN (C1)";
  std::cout << std::setw(indent1) << "LIN (C2)";
  std::cout << std::setw(indent1) << "LIN (C3)";
  std::cout << std::endl;
  printLine("             ", " -----------------", 14);
}

void AT1xCalApplicator::displayPerPinHwOffsetInVoltHeader()
{
  std::cout << "             ";
  std::cout << std::setw(indent1) << "WFMS Hw Offset";
  std::cout << std::setw(indent1) << "Input Volt (Tp1)";
  std::cout << std::setw(indent1) << "Input Volt (Tp2)";
  std::cout << std::setw(indent1) << "Input Volt (Tp3)";
  std::cout << std::setw(indent1) << "Input Volt (Tp4)";
  std::cout << std::setw(indent1) << "Input Volt (Tp5)";
  std::cout << std::setw(indent1) << "Input Volt (Tp6)";
  std::cout << std::setw(indent1) << "Input Volt (Tp7)";
  std::cout << std::setw(indent1) << "Input Volt (Tp8)";
  std::cout << std::setw(indent1) << "Input Volt (Tp9)";

  std::cout << std::endl;
  printLine("             ", " -----------------", 10);
}

void AT1xCalApplicator::displayPerPinWfmsAdcHeader()
{
  std::cout << "             ";
  std::cout << std::setw(indent1) << "ADC Offset (S0)";
  std::cout << std::setw(indent1) << "ADC Gain (S0)";
  std::cout << std::setw(indent1) << "ADC Offset (S1)";
  std::cout << std::setw(indent1) << "ADC Gain (S1)";
  std::cout << std::setw(indent1) << "ADC Offset (S2)";
  std::cout << std::setw(indent1) << "ADC Gain (S2)";
  std::cout << std::setw(indent1) << "ADC Offset (S3)";
  std::cout << std::setw(indent1) << "ADC Gain (S3)";
  std::cout << std::setw(indent1) << "ADC Offset (S4)";
  std::cout << std::setw(indent1) << "ADC Gain (S4)";
  std::cout << std::setw(indent1) << "ADC Offset (S5)";
  std::cout << std::setw(indent1) << "ADC Gain (S5)";
  std::cout << std::setw(indent1) << "ADC Offset (S6)";
  std::cout << std::setw(indent1) << "ADC Gain (S6)";
  std::cout << std::setw(indent1) << "ADC Offset (S7)";
  std::cout << std::setw(indent1) << "ADC Gain (S7)";
  std::cout << std::endl;
  printLine("             ", " -----------------", 16);
}

void AT1xCalApplicator::displayPerSegSw(int segIdx, AT1x::AT1xCalData const & calData)
{
  AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());

  std::cout << "Slot" << slotId << ".Seg_" << segIdx << "_S ";

  for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
    // FV
    Cosmos::ConstArrayOfDouble const &fvCoeff(calData.ppmu.fv.getElement()[rangeIdx][segIdx].getDArray());
    Cosmos::ConstArrayOfDouble const &attenCoeff(calData.centralCal.attenuator.getElement()[rangeIdx].getDArray());

    for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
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
      
      std::cout << std::right << std::setw(indent2) << coeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << value << std::dec << std::setfill(' ');
    }

    // ATTEN
    std::cout << std::right << std::setw(indent1) << attenCoeff[0];
    std::cout << std::right << std::setw(indent1) << attenCoeff[1];
  }
  std::cout << std::endl;
}

// the caller must set resource
void AT1xCalApplicator::displayPerSegHw(int segIdx, Core::Register & reg)
{
  std::cout << "Slot" << slotId << ".Seg_" << segIdx << "_H ";

  for (int rng = 0; rng < MAX_RANGES; rng++) { // do pos then negative
    // FV
    unsigned int regValue(rng * 4); // 0,4 for C0,C1,C2,C3
    reg.write(BD_DCAL_P, regValue); // auto-increment
    for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
      unsigned int const value(reg.read(BD_DCAL) & BD_DCAL_DATA);
      std::cout << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << value << std::dec << std::setfill(' ');
    }

    // ATTEN (empty since no hardware value
    std::cout << std::right << std::setw(indent1) << "        ";
    std::cout << std::right << std::setw(indent1) << "        ";
  }
  std::cout << std::endl;
}

void AT1xCalApplicator::displayPerPinMiLinSw(int slotId, int chanId, AT1x::AT1xCalData const & calData)
{
  AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
  int const chanNum(firstChanId+chanId+1);
  std::cout << "Slot" << slotId << ".AT_" << chanNum << "_S" << ((chanNum / 10) ? "" : " ");

  // MI and CMR
  for (int rangeIdx(0); rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
    Cosmos::ConstArrayOfDouble const &attenCoeff(calData.centralCal.attenuator.getElement()[rangeIdx].getDArray());
    Cosmos::ConstArrayOfDouble const &miCoeff(calData.ppmu.mi.getElement()[rangeIdx][firstChanId+chanId].getDArray());
    Cosmos::ConstArrayOfDouble const &cmrrCoeff(calData.cmr.cmrr.getElement()[rangeIdx][firstChanId+chanId].getDArray());
    for (int idx(0); idx <= Core::InstrCal::COEFF_MAX; ++idx) {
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
      std::cout << std::right << std::setw(indent2) << coeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << value << std::dec << std::setfill(' ');
    }
  }

  // LIN VTERM
  Cosmos::ConstArrayOfDouble const &vtermCoeff(calData.linVTerm.vterm.getElement()[firstChanId+chanId].getDArray());
  for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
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
    std::cout << std::right << std::setw(indent2) << coeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << value << std::dec << std::setfill(' ');
  }

  std::cout << std::endl;
}

// the caller must set resource
void AT1xCalApplicator::displayPerPinMiLinHw(int slotId, int chanId, Core::HWContext & hwc, Core::Register & reg)
{
  AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
  int const chanNum(firstChanId+chanId+1);
  std::cout << "Slot" << slotId << ".AT_" << chanNum << "_H" << ((chanNum / 10) ? "" : " ");

  // MI and CMR
  for (int rng = 0; rng < MAX_RANGES; rng++) { // do pos then negative
    unsigned int regValue(rng * 5); // 0,5 for C0,C1,C2,C3,CM
    reg.write(BD_ICAL_P, regValue); // auto-increment
    for (int idx(0); idx < 5; ++idx) { // C0,C1,C2,C3,CM
      unsigned int const value(reg.read(BD_ICAL) & BD_ICAL_DATA);
      std::cout << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << value << std::dec << std::setfill(' ');
    }
  }

  // LIN VTERM
  unsigned int regValue(0); // 0 for C0,C1,C2,C3
  reg.write(LDR_DCAL_P, regValue); // auto-increment
  for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
    unsigned int const value(reg.read(LDR_DCAL) & LDR_DCAL_DATA);
    std::cout << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << value << std::dec << std::setfill(' ');
  }

  std::cout << std::endl;
}

void AT1xCalApplicator::displayPerPinHwOffsetInVoltSw(int slotId, int chanId, AT1x::AT1xCalData const & calData)
{
  AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
  int const chanNum(firstChanId+chanId+1);
  std::cout << "Slot" << slotId << ".AT_" << chanNum << "_S" << ((chanNum / 10) ? "" : " ");

  // WFMS Hw Offset
  {
    double const &coeff(calData.wfmsHwOffset.hwOffset.getElement()[firstChanId+chanId].getD(0));
    unsigned int const value(calDataUtil->convertTwosComplement(coeff, AT1x::HW_WF_VCAL_OFFSET_VAL_LSB, AT1x::HW_WF_VCAL_OFFSET_VAL));
    std::cout << std::right << std::setw(indent2) << coeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << value << std::dec << std::setfill(' ');
  }

  // WFMS Input Voltage
  {
    Cosmos::ConstArrayOfDouble const &inputVoltageCoeff(
      calData.wfmsInputVoltage.inputVoltage.getElement()[firstChanId+chanId].getDArray());
    for (int tpIdx(0); tpIdx < AT1x::WFMS_INPUT_VOLTAGE_POINTS; ++tpIdx) {
      double const & coeff(inputVoltageCoeff[tpIdx]);
      std::cout << std::right << std::setw(indent2) << coeff << std::setw(indent3) << "        " << std::setfill(' ');
    }
  }

  std::cout << std::endl;
}

void AT1xCalApplicator::displayPerPinHwOffsetHw(int slotId, int chanId, Core::HWContext & hwc, Core::Register & reg)
{
  AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
  int const chanNum(firstChanId+chanId+1);
  std::cout << "Slot" << slotId << ".AT_" << chanNum << "_H" << ((chanNum / 10) ? "" : " ");

  // WFMS Hw Offset
  {
    unsigned int hwOffsetValue;
    if (TesterBusIf::isSimMode()) {
      // since we cannot read WFMS HWOffset in simulator, we will get the value from CalData
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo()));
      double const &coeff(calData.wfmsHwOffset.hwOffset.getElement()[firstChanId+chanId].getD(0));
      hwOffsetValue = calDataUtil->convertTwosComplement(coeff, AT1x::HW_WF_VCAL_OFFSET_VAL_LSB, AT1x::HW_WF_VCAL_OFFSET_VAL);
    } else {
      hwOffsetValue = calDataUtil->readWfmsHwOffset(chanId, hwc, reg, WF_SPI_CSR, WF_SPI_WR);
    }
    std::cout << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << hwOffsetValue << std::dec << std::setfill(' ');
  }

  std::cout << std::endl;
}

void AT1xCalApplicator::displayPerPinWfmsAdcSw(int slotId, int chanId, AT1x::AT1xCalData const & calData)
{
  AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
  int const chanNum(firstChanId+chanId+1);
  std::cout << "Slot" << slotId << ".AT_" << chanNum << "_S" << ((chanNum / 10) ? "" : " ");

  // WFMS ADC
  for (int secIdx(0); secIdx < AT1x::MAX_ADC_SECTIONS; ++secIdx) {
    Cosmos::ConstArrayOfDouble const &mvCoeff(calData.wfms.mv.getElement()[secIdx][firstChanId+chanId].getDArray());
    double const mvOffsetCoeff(mvCoeff[0]);
    unsigned int const mvOffsetVal(calDataUtil->convertTwosComplement(mvOffsetCoeff, WF_VCAL_OFFSET_VAL_LSB, WF_VCAL_OFFSET_VAL));
    std::cout << std::right << std::setw(indent2) << mvOffsetCoeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << mvOffsetVal << std::dec << std::setfill(' ');
    double const mvGainCoeff(mvCoeff[1]);
    unsigned int mvGainVal(static_cast<unsigned int const>(mvGainCoeff / WF_VCAL_GAIN_VAL_LSB + 0.5));
    if (mvGainVal > WF_VCAL_GAIN_VAL)
      mvGainVal = WF_VCAL_GAIN_VAL;
    mvGainVal &= WF_VCAL_GAIN_VAL;
    std::cout << std::right << std::setw(indent2) << mvGainCoeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << mvGainVal << std::dec << std::setfill(' ');
  }
  std::cout << std::endl;
}

// the caller must set resource
void AT1xCalApplicator::displayPerPinWfmsAdcHw(int slotId, int chanId, Core::Register & reg)
{
  int const chanNum(firstChanId+chanId+1);
  std::cout << "Slot" << slotId << ".AT_" << chanNum << "_H" << ((chanNum / 10) ? "" : " ");

  // WFMS ADC
  for (int secIdx(0); secIdx < AT1x::MAX_ADC_SECTIONS; ++secIdx) {
    unsigned int regValue(secIdx);
    reg.write(WF_VCAL_OFFSET_P, regValue); // auto-increment   
    unsigned int const offsetValue(reg.read(WF_VCAL_OFFSET) & WF_VCAL_OFFSET_VAL);
    reg.write(WF_VCAL_GAIN_P, regValue); // auto-increment
    unsigned int const gainValue(reg.read(WF_VCAL_GAIN) & WF_VCAL_GAIN_VAL);
    std::cout << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << offsetValue << std::dec << std::setfill(' ');
    std::cout << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << gainValue << std::dec << std::setfill(' ');
  }
  std::cout << std::endl;
}

void AT1xCalApplicator::dump(int calTypeBits)
{
  int const segIdx(firstChanId / maxChanPerSeg);

  // Timing Cal
  if (calTypeBits & timingCal) {
    // per slot values
    std::cout.precision(2);
    std::cout << std::right << std::scientific
      << "Timing CalData: SlotId: " << slotId
      << ", SegIdx: " << segIdx 
      << ", T_trp2tref:" << Cosmos::SecondsValue(t_trp2tref)
      << ", T_wfms2fpga: " << Cosmos::SecondsValue(t_wfms2fpga)
      << ", T_tref2fpga: " << Cosmos::SecondsValue(t_tref2fpga)
      << std::endl;
    printLine("-------------", "-----------", maxChanPerSeg);

    // header for per channel values
    std::cout << "             ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << (firstChanId+chanId+1);
    std::cout << std::endl;
    printLine("             ", " ----------", maxChanPerSeg);

    std::cout << "T_digp2dig:  ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_digp2dig[chanId]);
    std::cout << std::endl;

    std::cout << "T_dig2ac:    ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_dig2ac[chanId]);
    std::cout << std::endl;

    std::cout << "T_dig2wfms:  ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_dig2wfms[chanId]);
    std::cout << std::endl;

    std::cout << "T_p2ac:      ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_p2ac[chanId]);
    std::cout << std::endl;

    std::cout << "T_wfms2ac:   ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_wfms2ac[chanId]);
    std::cout << std::endl;

    std::cout << "T_ch2tref_tc:";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_ch2tref_tc[chanId]);
    std::cout << std::endl;

    std::cout << "R_dc2dut:    ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::OhmsValue(r_dc2dut[chanId]);
    std::cout << std::endl;

    std::cout << "R_dig2dut:   ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::OhmsValue(r_dig2dut[chanId]);
    std::cout << std::endl;
    printLine("             ", " ----------", maxChanPerSeg);

    // fixture cal value
    std::cout << "T_dut2p:     ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_dut2p[chanId]);
    std::cout << std::endl;
    printLine("             ", " ----------", maxChanPerSeg);

    // intermediate calculated values
    std::cout << "T_p2wfms:    ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_p2wfms[chanId]);
    std::cout << std::endl;

    std::cout << "T_digp2p:    ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_digp2p[chanId]);
    std::cout << std::endl;
    printLine("             ", " ----------", maxChanPerSeg);

    // values returned to physical driver
    std::cout << "T_dutdrv:    ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_dutdrv[chanId]);
    std::cout << std::endl;

    std::cout << "T_dutrcv:    ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_dutrcv[chanId]);
    std::cout << std::endl;

    std::cout << "T_dut2digp:  ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_dut2digp[chanId]);
    std::cout << std::endl;

    std::cout << "T_tmu2dut:   ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_tmu2dut[chanId]);
    std::cout << std::endl;

    std::cout << "T_tmu2trep:  ";
    for (int chanId(0); chanId < maxChanPerSeg; ++chanId)
      std::cout << std::setw(TAB) << Cosmos::SecondsValue(t_tmu2trep[chanId]);
    std::cout << std::endl;

    printLine("             ", " ----------", maxChanPerSeg);
    std::cout << std::endl;
  }

  // DC Cal
  if (calTypeBits & dcCal) {
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo()));
    Cosmos::ConstArrayOfDouble const &noAttenCoeff(calData.centralCal.noAttenuator.getElement()[0].getDArray());

    // per board data
    std::cout.precision(2);
    std::cout << std::right << std::scientific
      << "DC CalData: SlotId: " << slotId
      << ", SegIdx: " << segIdx 
      << ", NoAttenOffset (C0): " << noAttenCoeff[0]
      << ", NoAttenGain (C1): " << noAttenCoeff[1]
      << std::endl;

    // FV
    displayPerSegHeader();
    Core::RsrcItemIter itr(segRsrc);
    if (!itr.atEnd()) {
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // software section
      displayPerSegSw(segIdx, calData);

      // hardware section
      {
        Core::Resource const & perBoardFirstSegRsrc(perBoardFirstSegRsrcMap[slotId]);
        Core::HWContext::ResourcePusher pushit(hwc, perBoardFirstSegRsrc);
        reg.setResource(hwc.getResource());
        displayPerSegHw(segIdx, reg);
      }
    }
    printLine("             ", " -----------------", 12);
    std::cout << std::endl;

    // MI, CMR, and LIN
    displayPerPinMiLinHeader();
    for (Core::RsrcItemIter itr(segRsrc); !itr.atEnd(); ++itr) {
      int const chanId(itr.getInstrRelativeId() % maxChanPerSeg);
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // software section
      displayPerPinMiLinSw(slotId, chanId, calData);

      // hardware section
      displayPerPinMiLinHw(slotId, chanId, hwc, reg);
    }
    printLine("             ", " -----------------", 14);
    std::cout << std::endl;

    // HwOffset, InputVoltage 
    displayPerPinHwOffsetInVoltHeader();
    for (Core::RsrcItemIter itr(segRsrc); !itr.atEnd(); ++itr) {
      int const chanId(itr.getInstrRelativeId() % maxChanPerSeg);
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // software section
      displayPerPinHwOffsetInVoltSw(slotId, chanId, calData);

      // hardware section
      displayPerPinHwOffsetHw(slotId, chanId, hwc, reg);
    }
    printLine("             ", " -----------------", 10);
    std::cout << std::endl;

    // clean up
    AT1xCalDataUtil::getInstance()->cleanUpWfmsHwOffset(hwc, segRsrc, WF_SPI_CSR, WF_SPI_WR);

    // WFMS ADC
    displayPerPinWfmsAdcHeader();
    for (Core::RsrcItemIter itr(segRsrc); !itr.atEnd(); ++itr) {
      int const chanId(itr.getInstrRelativeId() % maxChanPerSeg);
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // software section
      displayPerPinWfmsAdcSw(slotId, chanId, calData);

      // hardware section
      displayPerPinWfmsAdcHw(slotId, chanId, reg);
    }
    printLine("             ", " -----------------", 16);
    std::cout << std::endl;
  }
}

void AT1xCalApplicator::dump(int chan, int calTypeBits)
{
  int const chanId(chan % maxChanPerSeg);
  int const chanNum(firstChanId+chanId+1);
  int const segIdx(firstChanId / maxChanPerSeg);

  if (calTypeBits & timingCal) {
    // per slot values
    std::cout.precision(2);
    std::cout << std::right << std::scientific
      << "Timing CalData: SlotId: " << slotId
      << ", SegIdx: " << segIdx
      << ", T_trp2tref: " << Cosmos::SecondsValue(t_trp2tref)
      << ", T_wfms2fpga: " << Cosmos::SecondsValue(t_wfms2fpga)
      << ", T_tref2fpga: " << Cosmos::SecondsValue(t_tref2fpga)
      << std::endl;
    printLine("-------------", "-----------", 1);

    // header for per channel values
    std::cout << "             " << std::setw(TAB) << chanNum << std::endl;
    printLine("             ", " ----------", 1);

    std::cout << "T_digp2dig:  " << std::setw(TAB) << Cosmos::SecondsValue(t_digp2dig[chanId]) << std::endl;

    std::cout << "T_dig2ac:    " << std::setw(TAB) << Cosmos::SecondsValue(t_dig2ac[chanId]) << std::endl;

    std::cout << "T_dig2wfms:  " << std::setw(TAB) << Cosmos::SecondsValue(t_dig2wfms[chanId]) << std::endl;

    std::cout << "T_p2ac:      " << std::setw(TAB) << Cosmos::SecondsValue(t_p2ac[chanId]) << std::endl;

    std::cout << "T_wfms2ac:   " << std::setw(TAB) << Cosmos::SecondsValue(t_wfms2ac[chanId]) << std::endl;

    std::cout << "T_ch2tref_tc:" << std::setw(TAB) << Cosmos::SecondsValue(t_ch2tref_tc[chanId]) << std::endl;

    std::cout << "R_dc2dut:    " << std::setw(TAB) << Cosmos::OhmsValue(r_dc2dut[chanId]) << std::endl;

    std::cout << "R_dig2dut:   " << std::setw(TAB) << Cosmos::OhmsValue(r_dig2dut[chanId]) << std::endl;
    printLine("             ", " ----------", 1);

    // fixture cal value
    std::cout << "T_dut2p:     " << std::setw(TAB) << Cosmos::SecondsValue(t_dut2p[chanId]) << std::endl;
    printLine("             ", " ----------", 1);

    // intermediate calculated values
    std::cout << "T_p2wfms:    " << std::setw(TAB) << Cosmos::SecondsValue(t_p2wfms[chanId]) << std::endl;

    std::cout << "T_digp2p:    " << std::setw(TAB) << Cosmos::SecondsValue(t_digp2p[chanId]) << std::endl;
    printLine("             ", " ----------", 1);

    // values returned to physical driver
    std::cout << "T_dutdrv:    " << std::setw(TAB) << Cosmos::SecondsValue(t_dutdrv[chanId]) << std::endl;

    std::cout << "T_dutrcv:    " << std::setw(TAB) << Cosmos::SecondsValue(t_dutrcv[chanId]) << std::endl;

    std::cout << "T_dut2digp:  " << std::setw(TAB) << Cosmos::SecondsValue(t_dut2digp[chanId]) << std::endl;

    std::cout << "T_tmu2dut:   " << std::setw(TAB) << Cosmos::SecondsValue(t_tmu2dut[chanId]) << std::endl;

    std::cout << "T_tmu2trep:  " << std::setw(TAB) << Cosmos::SecondsValue(t_tmu2trep[chanId]) << std::endl;

    printLine("             ", " ----------", 1);
    std::cout << std::endl;
  }

  if (calTypeBits & dcCal) {
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo()));
    Cosmos::ConstArrayOfDouble const &noAttenCoeff(calData.centralCal.noAttenuator.getElement()[0].getDArray());

    // per board data
    std::cout.precision(2);
    std::cout << std::right << std::scientific
      << "DC CalData: SlotId: " << slotId
      << ", SegIdx: " << segIdx
      << ", NoAttenOffset (C0): " << noAttenCoeff[0]
      << ", NoAttenGain (C1): " << noAttenCoeff[1]
      << std::endl;

    // FV, Attenuator
    displayPerSegHeader();
    Core::RsrcItemIter itr(segRsrc);
    if (!itr.atEnd()) {
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // software section
      displayPerSegSw(segIdx, calData);

      // hardware section
      {
        Core::Resource const & perBoardFirstSegRsrc(perBoardFirstSegRsrcMap[slotId]);
        Core::HWContext::ResourcePusher pushit(hwc, perBoardFirstSegRsrc);
        reg.setResource(hwc.getResource());
        displayPerSegHw(segIdx, reg);
      }
    }
    printLine("             ", " -----------------", 12);
    std::cout << std::endl;

    // MI, CMR, LIN
    displayPerPinMiLinHeader();
    for (Core::RsrcItemIter itr(segRsrc); !itr.atEnd(); ++itr) {
      int const chanRelId(itr.getInstrRelativeId() % maxChanPerSeg);
      if (chanRelId != chanId)
        continue;
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // software section
      displayPerPinMiLinSw(slotId, chanId, calData);

      // hardware section
      displayPerPinMiLinHw(slotId, chanId, hwc, reg);
    }
    printLine("             ", " -----------------", 14);
    std::cout << std::endl;

    // HwOffset, InputVoltage
    displayPerPinHwOffsetInVoltHeader();
    for (Core::RsrcItemIter itr(segRsrc); !itr.atEnd(); ++itr) {
      int const chanRelId(itr.getInstrRelativeId() % maxChanPerSeg);
      if (chanRelId != chanId)
        continue;
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // software section
      displayPerPinHwOffsetInVoltSw(slotId, chanId, calData);

      // hardware section
      displayPerPinHwOffsetHw(slotId, chanId, hwc, reg);
    }
    printLine("             ", " -----------------", 10);
    std::cout << std::endl;

    // WFMS ADC
    displayPerPinWfmsAdcHeader();
    for (Core::RsrcItemIter itr(segRsrc); !itr.atEnd(); ++itr) {
      int const chanRelId(itr.getInstrRelativeId() % maxChanPerSeg);
      if (chanRelId != chanId)
        continue;
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());

      // software section
      displayPerPinWfmsAdcSw(slotId, chanId, calData);

      // hardware section
      displayPerPinWfmsAdcHw(slotId, chanId, reg);
    }
    printLine("             ", " -----------------", 16);
    std::cout << std::endl;
  }
}

// This updates the cache of fixture (path length) values. This is required by the timing cal.
void AT1xCalApplicator::setFixtureCalValue(const Core::ResourceItem &rsrcItem, double value)
{
  int const chanId(rsrcItem.getInstrRelativeId() % maxChanPerSeg);
  t_dut2p[chanId] = value;
}

double AT1xCalApplicator::getT_DUTdrv(const Core::ResourceItem & rsrcItem, bool isDifferential)
{
  int const chanId(rsrcItem.getInstrRelativeId() % maxChanPerSeg);
  if (isDifferential) {
    int const diffChanId(chanId % 2 ? (chanId - 1): (chanId + 1));
    return ((t_dutdrv[chanId] + t_dutdrv[diffChanId]) / 2.0); 
  } else {
    return t_dutdrv[chanId];
  }
}

double AT1xCalApplicator::getT_DUTrcv(const Core::ResourceItem & rsrcItem, bool isDifferential)
{
  int const chanId(rsrcItem.getInstrRelativeId() % maxChanPerSeg);
  if (isDifferential) {
    int const diffChanId(chanId % 2 ? (chanId - 1): (chanId + 1));
    return ((t_dutrcv[chanId] + t_dutrcv[diffChanId]) / 2.0); 
  } else {
    return t_dutrcv[chanId];
  }
}

double AT1xCalApplicator::getT_DUT2digP(const Core::ResourceItem & rsrcItem)
{
  int const chanId(rsrcItem.getInstrRelativeId() % maxChanPerSeg);
  return t_dut2digp[chanId];
}

double AT1xCalApplicator::getT_tmu2DUT(const Core::ResourceItem & rsrcItem)
{
  int const chanId(rsrcItem.getInstrRelativeId() % maxChanPerSeg);
  return t_tmu2dut[chanId];
}

double AT1xCalApplicator::getT_tmu2TreP(const Core::ResourceItem & rsrcItem)
{
  int const chanId(rsrcItem.getInstrRelativeId() % maxChanPerSeg);
  return t_tmu2trep[chanId];
}

double AT1xCalApplicator::getR_dc2DUT(const Core::ResourceItem & rsrcItem)
{
  int const chanId(rsrcItem.getInstrRelativeId() % maxChanPerSeg);
  return r_dc2dut[chanId];
}

double AT1xCalApplicator::getR_dig2DUT(const Core::ResourceItem & rsrcItem)
{
  int const chanId(rsrcItem.getInstrRelativeId() % maxChanPerSeg);
  return r_dig2dut[chanId];
}
