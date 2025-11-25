/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Module : HSIxCalDumper.cpp
// Purpose: AT1xCalibration Applicator
// History: 12/31/2018 Anthony T.  Rev. 1.0  Created

#include "HSIxCalDumper.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#include "XDB/Phoenix/derived/registers/PHX_AT1x.h" // registers
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h" // For Instrument
#include "cosmlib/time/CpuTickTime.h"  // for Cosmos::CpuTickTime
#include <map> // for std::map
#include <iomanip>  // for std::setw()
#include "math.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::Helios;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

namespace {
  int const indent5(5);
  int const indent6(6);
  int const indent10(10);
  int const indent11(11);
  int const indent13(13);
  int const indent18(18);

  // C1
  unsigned int const adcMaxGain(262143);
  unsigned int const pmuMaxGain(65535);
  // C0, C2, C3
  int const adcMaxCoeff(131071);
  int const pmuMaxCoeff(32767);
  // C0, C2, C3
  int const adcMinCoeff(-131072);
  int const pmuMinCoeff(-32768);
}

HSIxCalDumper::HSIxCalDumper(Core::Resource &rsrc, int adcId, int slotId): 
  adcId(adcId), // unique adc index of the CalDumper per ADC per slot
  slotId(slotId),
  adcRsrc(rsrc)
{
}

const std::string HSIxCalDumper::getPadding(int chanNum)
{
  if (chanNum >= 100)
    return "";
  else if (chanNum >= 10)
    return " ";
  else
    return "  ";
}

void HSIxCalDumper::printLine(
  std::string const & preStr,
  std::string const & perColStr,
  int numOfCol,
  std::string const & perColStr2,
  int numOfCol2)
{
  std::cout << preStr;
  for (int colIdx(0); colIdx < numOfCol; ++colIdx)
    std::cout << std::setw(TAB) << perColStr;
  for (int colIdx(0); colIdx < numOfCol2; ++colIdx)
    std::cout << std::setw(TAB) << perColStr2;
  std::cout << std::endl;
}

// software values only for resistor cal
void HSIxCalDumper::displayResistor(HSI2xCalData const & calData)
{
  std::cout.precision(2);
  std::cout << std::right << std::scientific
    << "CalData: SlotId: " << slotId
    << ", AdcId: " << adcId;
  for(int rngIdx(0); rngIdx < LTXC::Helios::RANGEI_MAX; ++rngIdx) {
    double resVal(calData.factoryCal.resistor.getElement()[rngIdx].getD());
    std::cout << ", Resistor (rng" << rngIdx
      << "): " << resVal
      << " Ohms";
  }
  std::cout << std::endl;
}

void HSIxCalDumper::displayAdcMvFvCvCmDacHeader()
{
  std::cout << blankLine;
  std::cout << std::setw(indent18) << "ADC (C0)";
  std::cout << std::setw(indent18) << "ADC (C1)";
  std::cout << std::setw(indent18) << "MV (C0)";
  std::cout << std::setw(indent18) << "MV (C1)";
  std::cout << std::setw(indent18) << "MV (C2)";
  std::cout << std::setw(indent18) << "MV (C3)";
  std::cout << std::setw(indent18) << "FV (C0)";
  std::cout << std::setw(indent18) << "FV (C1)";
  std::cout << std::setw(indent18) << "FV (C2)";
  std::cout << std::setw(indent18) << "FV (C3)";
  std::cout << std::setw(indent18) << "CV (C0)";
  std::cout << std::setw(indent18) << "CV (C1)";
  std::cout << std::setw(indent18) << "CM (C0)";
  std::cout << std::setw(indent18) << "CM (C1)";
  std::cout << std::setw(indent11) << "DAC (F0)";
  std::cout << std::setw(indent11) << "DAC (F1)";
  std::cout << std::setw(indent11) << "DAC (F2)";
  std::cout << std::endl;
  printLine(blankLine, dashLine, 14, dashLine2, 3);
}

void HSIxCalDumper::displayAdcMvFvCvCmDacSw(int chanId, HSI2xCalData const & calData)
{
  int const chanNum(chanId + 1);
  std::cout << "Slot" << slotId << ".HSI_" << chanNum << "_S" << getPadding(chanNum);

  // ADC
  Cosmos::ConstArrayOfDouble const &adcCoeff(calData.factoryCal.adc.getElement()[chanId].getDArray());
  for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
    double coeff(adcCoeff[idx]);
    double regLsb(COEFF_LSB_PPMUMV[idx]);
    signed int value(lround(coeff / regLsb) & ADC_CAL_CALDAT); // 32-bit signed value, -1 = 0xFFFFFFFF
 
    std::cout << std::right << std::setw(indent10) << coeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }

  // MV
  Cosmos::ConstArrayOfDouble const &mvCoeff(calData.factoryCal.mv.getElement()[chanId].getDArray());
  for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
    double coeff(mvCoeff[idx]);
    double const swCoeff(coeff);
    double regLsb(COEFF_LSB_PPMUMV[idx]);
    double dacLsb(COEFF_LSB_PPMUMV[0]);
    if (idx >= 2) // C2 and C3
      coeff *= dacLsb;
    if (idx >= 3) // C3
      coeff *= dacLsb;
    signed int value(lround(coeff / regLsb)); // 32-bit signed value, -1 = 0xFFFFFFFF
    if (idx == 1) { // C1
      value = (value > ((signed int)adcMaxGain)) ? adcMaxGain : ((value < 0) ? 0 : value);
    } else { // C0, C2, C3
      value = (value > adcMaxCoeff) ? adcMaxCoeff : ((value < adcMinCoeff) ? adcMinCoeff : value);
    }
    value &= ADC_CAL_CALDAT;
      
    std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }

  // FV
  Cosmos::ConstArrayOfDouble const &fvCoeff(calData.factoryCal.fv.getElement()[chanId].getDArray());
  for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
    double coeff(fvCoeff[idx]);
    double const swCoeff(coeff);
    double regLsb(COEFF_LSB[idx]);
    double dacLsb(COEFF_LSB[0]);
    if (idx >= 2) // C2 and C3
      coeff *= dacLsb;
    if (idx >= 3) // C3
      coeff *= dacLsb;
    signed int value(lround(coeff / regLsb)); // 32-bit signed value, -1 = 0xFFFFFFFF
    if (idx == 1) { // C1
      value = (value > ((signed int) pmuMaxGain)) ? pmuMaxGain : ((value < 0) ? 0 : value);
    } else { // C0, C2, C3
      value = (value > pmuMaxCoeff) ? pmuMaxCoeff : ((value < pmuMinCoeff) ? pmuMinCoeff : value);
    }
    value &= PMU_CAL_CALDAT;
      
    std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }

  // CV
  Cosmos::ConstArrayOfDouble const &cvCoeff(calData.factoryCal.cv.getElement()[chanId].getDArray());
  for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
    double coeff(cvCoeff[idx]);
    double regLsb(COEFF_LSB_PPMUCV[idx]);
    signed int value(lround(coeff / regLsb)); // 32-bit signed value, -1 = 0xFFFFFFFF
    if (idx == 1) { // C1
      value = (value > ((signed int)pmuMaxGain)) ? pmuMaxGain : ((value < 0) ? 0 : value);
    } else { // C0, C2, C3
      value = (value > pmuMaxCoeff) ? pmuMaxCoeff : ((value < pmuMinCoeff) ? pmuMinCoeff : value);
    }
    value &= PMU_CAL_CALDAT;
      
    std::cout << std::right << std::setw(indent10) << coeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }

  // CM
  if (chanId < 32) { // only first 32 channels have common mode cal data
    Cosmos::ConstArrayOfDouble const &cmCoeff(calData.factoryCal.cm.getElement()[chanId].getDArray());
    for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
      double coeff(cmCoeff[idx]);
      signed int value(0);
      if (idx == Core::InstrCal::COEFF_C0) {
        value = HSIxCalDataUtil::getInstance()->convertTwosComplement(coeff, CM_VCAL_OFFSET_VAL_LSB, CM_VCAL_OFFSET_VAL);
      } else {
        value = lround(coeff / CM_VCAL_GAIN_VAL_LSB);
        if (value > ((signed int)CM_VCAL_GAIN_VAL)) // prevent a wrap-around
          value = CM_VCAL_GAIN_VAL;
        value &= CM_VCAL_GAIN_VAL;
      }

      std::cout << std::right << std::setw(indent10) << coeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
  } else { // Output 0 for offset and 1 for gain for the rest of channels
    for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
      double coeff(0.0);
      signed int value(0);
      if (idx == Core::InstrCal::COEFF_C1) {
        coeff = 1.0;
        value = lround(coeff / CM_VCAL_GAIN_VAL_LSB);
      }

      std::cout << std::right << std::setw(indent10) << coeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
  }

  // DAC
  Cosmos::ConstArrayOfInt const &dacCoeff(calData.factoryCal.dacOverlap.getElement()[chanId].getIArray());
  for (int idx(0); idx < Helios::DAC_MAX; ++idx) {
    std::cout << std::right << std::setw(indent6) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << dacCoeff[idx] << std::dec << std::setfill(' ');
  }
  std::cout << std::endl;
}

// the caller must set resource
void HSIxCalDumper::displayAdcMvFvCvCmDacHw(int chanId, Core::Register & reg)
{
  int const chanNum(chanId + 1);
  std::cout << "Slot" << slotId << ".HSI_" << chanNum << "_H" << getPadding(chanNum);

  // ADC (empty since no hardware value
  std::cout << std::right << std::setw(indent18) << "        ";
  std::cout << std::right << std::setw(indent18) << "        ";
  std::cout << std::setfill(' ');

  // MV
  reg.write(ADC_CAL_P, 0); // auto-increment
  for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
    unsigned int const value(reg.read(ADC_CAL) & ADC_CAL_CALDAT);
    std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }

  // FV
  reg.write(PMU_CAL_P, 0); // auto-increment
  for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
    unsigned int const value(reg.read(PMU_CAL) & PMU_CAL_CALDAT);
    std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }

  // CV
  reg.write(PMU_CAL_P, 44); // auto-increment
  for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
    unsigned int const value(reg.read(PMU_CAL) & PMU_CAL_CALDAT);
    std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }

  // CM
  for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
    unsigned int value(0);
    if (chanId < 32) {
      if (idx == Core::InstrCal::COEFF_C0)
        value = reg.read(CM_VCAL_OFFSET) & CM_VCAL_OFFSET_VAL;
      else
        value = reg.read(CM_VCAL_GAIN) & CM_VCAL_GAIN_VAL;
    } else {
      if (idx == Core::InstrCal::COEFF_C1)
        value = lround(1.0 / CM_VCAL_GAIN_VAL_LSB);
    } 

    std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }

  // DAC
  for (int idx(0); idx < Helios::DAC_MAX; ++idx) {
    unsigned int value;
    if (idx == DAC_F0) {
      value = (reg.read(DAC_F0_OVERLAP) >> DAC_F0_OVERLAP_VAL_OFFSET) & DAC_F0_OVERLAP_VAL;
    } else if (idx == DAC_F1) {
      value = (reg.read(DAC_F1_OVERLAP) >> DAC_F1_OVERLAP_VAL_OFFSET) & DAC_F1_OVERLAP_VAL;
    } else {
      value = (reg.read(DAC_F2_OVERLAP) >> DAC_F2_OVERLAP_VAL_OFFSET) & DAC_F2_OVERLAP_VAL;
    }
    std::cout << std::right << std::setw(indent6) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
  }
  std::cout << std::endl;
}

void HSIxCalDumper::displayFiSrcFiSnkHeader()
{
  std::cout << blankLine;
  std::cout << std::setw(indent18) << "RngA FI Src (C0)";
  std::cout << std::setw(indent18) << "RngA FI Src (C1)";
  std::cout << std::setw(indent18) << "RngA FI Src (C2)";
  std::cout << std::setw(indent18) << "RngA FI Src (C3)";
  std::cout << std::setw(indent18) << "RngB FI Src (C0)";
  std::cout << std::setw(indent18) << "RngB FI Src (C1)";
  std::cout << std::setw(indent18) << "RngB FI Src (C2)";
  std::cout << std::setw(indent18) << "RngB FI Src (C3)";
  std::cout << std::setw(indent18) << "RngA FI Snk (C0)";
  std::cout << std::setw(indent18) << "RngA FI Snk (C1)";
  std::cout << std::setw(indent18) << "RngA FI Snk (C2)";
  std::cout << std::setw(indent18) << "RngA FI Snk (C3)";
  std::cout << std::setw(indent18) << "RngB FI Snk (C0)";
  std::cout << std::setw(indent18) << "RngB FI Snk (C1)";
  std::cout << std::setw(indent18) << "RngB FI Snk (C2)";
  std::cout << std::setw(indent18) << "RngB FI Snk (C3)";
  std::cout << std::endl;
  printLine(blankLine, dashLine, 16);
}

void HSIxCalDumper::displayFiSrcFiSnkSw(int chanId, HSI2xCalData const & calData)
{
  int const chanNum(chanId + 1);
  std::cout << "Slot" << slotId << ".HSI_" << chanNum << "_S" << getPadding(chanNum);

  // FI source for range A and B
  for (int rng(RANGEI_25_mA); rng >= RANGEI_4_mA; --rng) { 
    Cosmos::ConstArrayOfDouble const &fiSrcCoeff(calData.factoryCal.fisrc.getElement()[rng][chanId].getDArray());
    double const fullScaleValue(rangeIValues[rng]);
    for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
      double coeff(fiSrcCoeff[idx]);
      double const swCoeff(coeff);
      double regLsb(COEFF_LSB_PPMUFI[idx]);
      if (idx == 0)
        regLsb *= fullScaleValue;
      double dacLsb(COEFF_LSB_PPMUFI[0] * fullScaleValue);
      if (idx >= 2) // C2 and C3
        coeff *= dacLsb;
      if (idx >= 3) // C3
        coeff *= dacLsb;
      signed int value(lround(coeff / regLsb)); // 32-bit signed value, -1 = 0xFFFFFFFF
      if (idx == 1) { // C1
        value = (value > ((signed int) pmuMaxGain)) ? pmuMaxGain : ((value < 0) ? 0 : value);
      } else { // C0, C2, C3
        value = (value > pmuMaxCoeff) ? pmuMaxCoeff : ((value < pmuMinCoeff) ? pmuMinCoeff : value);
      }
      value &= PMU_CAL_CALDAT;
      
      std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
  }

  // FI sink for range A and B
  for (int rng(RANGEI_25_mA); rng >= RANGEI_4_mA; --rng) { 
    Cosmos::ConstArrayOfDouble const &fiSnkCoeff(calData.factoryCal.fisnk.getElement()[rng][chanId].getDArray());
    double const fullScaleValue(rangeIValues[rng]);
    for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
      double coeff(fiSnkCoeff[idx]);
      double const swCoeff(coeff);
      double regLsb(COEFF_LSB_PPMUFI[idx]);
      if (idx == 0)
        regLsb *= fullScaleValue;
      double dacLsb(COEFF_LSB_PPMUFI[0] * fullScaleValue);
      if (idx >= 2) // C2 and C3
        coeff *= dacLsb;
      if (idx >= 3) // C3
        coeff *= dacLsb;
      signed int value(lround(coeff / regLsb)); // 32-bit signed value, -1 = 0xFFFFFFFF
      if (idx == 1) { // C1
        value = (value > ((signed int)pmuMaxGain)) ? pmuMaxGain : ((value < 0) ? 0 : value);
      } else { // C0, C2, C3
        value = (value > pmuMaxCoeff) ? pmuMaxCoeff : ((value < pmuMinCoeff) ? pmuMinCoeff : value);
      }
      value &= PMU_CAL_CALDAT;
      
      std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
  }
  std::cout << std::endl;
}

// the caller must set resource
void HSIxCalDumper::displayFiSrcFiSnkHw(int chanId, Core::Register & reg)
{
  int const chanNum(chanId + 1);
  std::cout << "Slot" << slotId << ".HSI_" << chanNum << "_H" << getPadding(chanNum);

  // FI source for range A and B
  for (int rng(RANGEI_25_mA); rng >= RANGEI_4_mA; --rng) {
    reg.write(PMU_CAL_P, 4 + 4 * rng); // auto-increment
    for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
      unsigned int const value(reg.read(PMU_CAL) & PMU_CAL_CALDAT);
      std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
  }

  // FI sink for range A and B
  for (int rng(RANGEI_25_mA); rng >= RANGEI_4_mA; --rng) {
    reg.write(PMU_CAL_P, 24 + 4 * rng); // auto-increment
    for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
      unsigned int const value(reg.read(PMU_CAL) & PMU_CAL_CALDAT);
      std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
  }
  std::cout << std::endl;
}

void HSIxCalDumper::displayMiHeader()
{
  std::cout << blankLine;
  std::cout << std::setw(indent18) << "RngA MI (C0)";
  std::cout << std::setw(indent18) << "RngA MI (C1)";
  std::cout << std::setw(indent18) << "RngA MI (C2)";
  std::cout << std::setw(indent18) << "RngA MI (C3)";
  std::cout << std::setw(indent18) << "RngB MI (C0)";
  std::cout << std::setw(indent18) << "RngB MI (C1)";
  std::cout << std::setw(indent18) << "RngB MI (C2)";
  std::cout << std::setw(indent18) << "RngB MI (C3)";
  std::cout << std::setw(indent18) << "RngC MI (C0)";
  std::cout << std::setw(indent18) << "RngC MI (C1)";
  std::cout << std::setw(indent18) << "RngC MI (C2)";
  std::cout << std::setw(indent18) << "RngC MI (C3)";
  std::cout << std::setw(indent18) << "RngD MI (C0)";
  std::cout << std::setw(indent18) << "RngD MI (C1)";
  std::cout << std::setw(indent18) << "RngD MI (C2)";
  std::cout << std::setw(indent18) << "RngD MI (C3)";
  std::cout << std::setw(indent18) << "RngE MI (C0)";
  std::cout << std::setw(indent18) << "RngE MI (C1)";
  std::cout << std::setw(indent18) << "RngE MI (C2)";
  std::cout << std::setw(indent18) << "RngE MI (C3)";
  std::cout << std::endl;
  printLine(blankLine, dashLine, 20);
}

void HSIxCalDumper::displayMiSw(int chanId, HSI2xCalData const & calData)
{
  int const chanNum(chanId + 1);
  std::cout << "Slot" << slotId << ".HSI_" << chanNum << "_S" << getPadding(chanNum);

  // MI for ranges: A, B, C, D, and E
  for (int rng(RANGEI_25_mA); rng >= RANGEI_4_uA; --rng) { 
    Cosmos::ConstArrayOfDouble const &miCoeff(calData.factoryCal.mi.getElement()[rng][chanId].getDArray());
    double const fullScaleValue(rangeIValues[rng]);
    for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {
      double coeff(miCoeff[idx]);
      double const swCoeff(coeff);
      double regLsb(COEFF_LSB_PPMUMI[idx]);
      if (idx == 0)
        regLsb *= fullScaleValue;
      double dacLsb(COEFF_LSB_PPMUMI[0] * fullScaleValue);
      if (idx >= 2) // C2 and C3
        coeff *= dacLsb;
      if (idx >= 3) // C3
        coeff *= dacLsb;
      signed int value(lround(coeff / regLsb)); // 32-bit signed value, -1 = 0xFFFFFFFF
      if (idx == 1) { // C1
        value = (value > ((signed int)adcMaxGain)) ? adcMaxGain : ((value < 0) ? 0 : value);
      } else { // C0, C2, C3
        value = (value > adcMaxCoeff) ? adcMaxCoeff : ((value < adcMinCoeff) ? adcMinCoeff : value);
      }
      value &= ADC_CAL_CALDAT;
      
      std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
  }
  std::cout << std::endl;
}

void HSIxCalDumper::displayMiHw(int chanId, Core::Register & reg)
{
  int const chanNum(chanId + 1);
  std::cout << "Slot" << slotId << ".HSI_" << chanNum << "_H" << getPadding(chanNum);

  // MI for ranges: A, B, C, D, and E
  for (int rng(RANGEI_25_mA); rng >= RANGEI_4_uA; --rng) {
    reg.write(ADC_CAL_P, 4 + 4 * rng); // auto-increment
    for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
      unsigned int const value(reg.read(ADC_CAL) & ADC_CAL_CALDAT);
      std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
  }
  std::cout << std::endl;
}

void HSIxCalDumper::dump()
{
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
  HSI2xCalData &calData(HSI2xCalData::reference(instr->getInstrInfo()));

  // per board data
  displayResistor(calData);

  // ADC, MV, FV, CV, CM, and DAC
  displayAdcMvFvCvCmDacHeader();
  
  for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
    int const chanId(rItr.getInstrRelativeId());
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());

    // software section
    displayAdcMvFvCvCmDacSw(chanId, calData);

    // hardware section
    displayAdcMvFvCvCmDacHw(chanId, reg);
  }
  printLine(blankLine, dashLine, 14, dashLine2, 3);

  // FI source and FI sink
  displayFiSrcFiSnkHeader();
  
  for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
    int const chanId(rItr.getInstrRelativeId());
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());

    // software section
    displayFiSrcFiSnkSw(chanId, calData);

    // hardware section
    displayFiSrcFiSnkHw(chanId, reg);
  }
  printLine(blankLine, dashLine, 16);

  // MI for ranges A, B, C, D, and E 
  displayMiHeader();
  
  for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
    int const chanId(rItr.getInstrRelativeId());
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());

    // software section
    displayMiSw(chanId, calData);

    // hardware section
    displayMiHw(chanId, reg);
  }
  printLine(blankLine, dashLine, 20);

  std::cout << std::endl;
}

void HSIxCalDumper::dump(const Core::Resource & rsrc)
{
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    if (adcRsrc.hasIntersect(*rItr)) {
      int const chanNum((*rItr).getInstrRelativeId() + 1);
      dump(chanNum);
    }
  }
}

void HSIxCalDumper::dump(int chanNum)
{
  for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
    int const chanId((*rItr).getInstrRelativeId());
    if ((chanId + 1) != chanNum)
      continue;

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    HSI2xCalData &calData(HSI2xCalData::reference(instr->getInstrInfo()));

    // per board data
    displayResistor(calData);

    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());

    // ADC, MV, FV, CV, CM, and DAC
    displayAdcMvFvCvCmDacHeader();
    // software section
    displayAdcMvFvCvCmDacSw(chanId, calData);
    // hardware section
    displayAdcMvFvCvCmDacHw(chanId, reg);
    printLine(blankLine, dashLine, 14, dashLine2, 3);

    // FI source and FI sink
    displayFiSrcFiSnkHeader();
    // software section
    displayFiSrcFiSnkSw(chanId, calData);
    // hardware section
    displayFiSrcFiSnkHw(chanId, reg);
    printLine(blankLine, dashLine, 16);

    // MI for ranges A, B, C, D, and E 
    displayMiHeader();
    // software section
    displayMiSw(chanId, calData);
    // hardware section
    displayMiHw(chanId, reg);
    printLine(blankLine, dashLine, 20);

    std::cout << std::endl;
  }
}

