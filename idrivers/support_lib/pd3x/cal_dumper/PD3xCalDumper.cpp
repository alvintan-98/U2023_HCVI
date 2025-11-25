/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, have no license to use or exploit this               *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Module : PD3xCalDumper.cpp
// History: 06/11/2020 Anthony T.  Rev. 1.0  Created

#include "PD3xCalDumper.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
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
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "support_lib/pd3x/cal_support/SPIutil.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

namespace {
    // These are the LSB weights for C0.  C1 is always 1/(2**18), and C2 and
    // C3 are calculated relative to C0.
    const double local_ADC_CAL_CALDAT_LSB_arr[] = {
    // Rail 0
    ADC_CAL_CALDAT_LSB_arr[0],          // MV0
    ADC_CAL_CALDAT_LSB_arr[1],          // MV1
    ADC_CAL_CALDAT_LSB_arr[2],          // MI IR0
    ADC_CAL_CALDAT_LSB_arr[3],          // MI IR1
    ADC_CAL_CALDAT_LSB_arr[4],          // MI IR2
    ADC_CAL_CALDAT_LSB_arr[5],          // MI IR3
    ADC_CAL_CALDAT_LSB_arr[6],          // MI CMRR0
    ADC_CAL_CALDAT_LSB_arr[7],          // MI CMRR1
    ADC_CAL_CALDAT_LSB_arr[8],          // MI CMRR2
    ADC_CAL_CALDAT_LSB_arr[9],          // MI CMRR3
    // Rail 1
    ADC_CAL_CALDAT_LSB_arr[0] * 2,      // MV0
    ADC_CAL_CALDAT_LSB_arr[0],          // MV1
    ADC_CAL_CALDAT_LSB_arr[2],          // MI IR0
    ADC_CAL_CALDAT_LSB_arr[3],          // MI IR1
    ADC_CAL_CALDAT_LSB_arr[4],          // MI IR2
    ADC_CAL_CALDAT_LSB_arr[5],          // MI IR3
    ADC_CAL_CALDAT_LSB_arr[6],          // MI CMRR0
    ADC_CAL_CALDAT_LSB_arr[7],          // MI CMRR1
    ADC_CAL_CALDAT_LSB_arr[8],          // MI CMRR2
    ADC_CAL_CALDAT_LSB_arr[9],          // MI CMRR3
    };

    // These are the LSB weights for C0.  C1 is always 1/(2**17), and C2 and
    // C3 are calculated relative to C0.
    const double local_PE_CAL_VAL_LSB_arr[] = {
    // Rail 0
    PE_CAL_VAL_LSB_arr[1],      // FV
    PE_CAL_VAL_LSB_arr[1],      // VREF
    PE_CAL_VAL_LSB_arr[1],      // VclampHi
    PE_CAL_VAL_LSB_arr[1],      // VclampLo
    PE_CAL_VAL_LSB_arr[0],      // Isnk
    PE_CAL_VAL_LSB_arr[0],      // Isrc
    PE_CAL_VAL_LSB_arr[0],      // Iclamp+
    PE_CAL_VAL_LSB_arr[0],      // Iclamp-
    PE_CAL_VAL_LSB_arr[1],      // Voh
    PE_CAL_VAL_LSB_arr[1],      // Vol
    PE_CAL_VAL_LSB_arr[0],      // IsnkSubRng
    PE_CAL_VAL_LSB_arr[0],      // IsrcSubRng
    PE_CAL_VAL_LSB_arr[0],      // Iclamp+SubRng
    PE_CAL_VAL_LSB_arr[0],      // Iclamp-SubRng
    // Rail 1
    PE_CAL_VAL_LSB_arr[1],      // FV
    PE_CAL_VAL_LSB_arr[1],      // VREF
    PE_CAL_VAL_LSB_arr[1],      // VclampHi
    PE_CAL_VAL_LSB_arr[1],      // VclampLo
    PE_CAL_VAL_LSB_arr[0],      // Isnk
    PE_CAL_VAL_LSB_arr[0],      // Isrc
    PE_CAL_VAL_LSB_arr[0],      // Iclamp+
    PE_CAL_VAL_LSB_arr[0],      // Iclamp-
    PE_CAL_VAL_LSB_arr[1],      // Voh
    PE_CAL_VAL_LSB_arr[1],      // Vol
    PE_CAL_VAL_LSB_arr[0],      // IsnkSubRng
    PE_CAL_VAL_LSB_arr[0],      // IsrcSubRng
    PE_CAL_VAL_LSB_arr[0],      // Iclamp+SubRng
    PE_CAL_VAL_LSB_arr[0],      // Iclamp-SubRng
    };

    // Convert floating-point "coeff" to a 2s-complement integer.  LSB is the
    // bit weight for the integer, and usedBits is the width of the integer,
    // given as a bitmask (e.g. 0x3FFFF means 18 bits).
    unsigned int convertTwosComplement(double coeff, double lsb, unsigned int usedBits)
    {
        signed int value(0);
        if (coeff < 0.0) {
            double temp(-coeff);
            value = lround(temp / lsb);
            // prevent a wrap-around
            unsigned int const negMax((usedBits >> 1) + 1);
            if (static_cast<unsigned int> (value) > negMax)
              value = negMax;
            value = ~value + 1;
        } else {
            value = lround(coeff / lsb);
            // prevent a wrap-around
            unsigned int const posMax(usedBits >> 1);
            if (static_cast<unsigned int> (value) > posMax)
                value = posMax;
        }
        value &= usedBits;
        return value;
    }

    // Return the full-scale voltage or current for the specified range.
    // Args:
    //    Rail     - 0 or 1 (low or high voltage rail)
    //    mIdx     - 0 = MV, 1 = MI
    //    rangeIdx - 0 or 1 for MV, or 0 to 3 for MI (4 current ranges)
    // double getAdcFullScale(int rail, int mIdx, int rangeIdx)
    // {
    //     double fs = 0.0;
    //     if (mIdx == 0) {
    //         // MV, see PD3x func spec, register ADC_CAL.
    //         if (rail == 0) {
    //             if (rangeIdx == 0)
    //                 fs = 25.0;
    //             else if (rangeIdx == 1)
    //                 fs = 6.25;
    //         }
    //         else if (rail == 1) {
    //             if (rangeIdx == 0)
    //                 fs = 27.0;
    //             else if (rangeIdx == 1)
    //                 fs = 25.0;
    //         }
    //     }
    //     else if (mIdx == 1) {  // MI
    //         // Full-scale current value is independent of rail
    //         // Ranges are 4uA, 40uA, 400uA or 4mA
    //         if ((rangeIdx >= 0) && (rangeIdx <= 3))
    //             fs = (pow(10.0, rangeIdx) * 4e-6);
    //     }

    //     return fs;
    // }

    int const indent5(5);
    int const indent6(6);
    int const indent10(10);
    int const indent11(11);
    int const indent13(13);
    int const indent15(15);
    int const indent18(18);

    // bool isDebug() {
    //     static bool debug = !!::getenv("PD3x_CAL_DUMPER_DEBUG");
    //     return debug;
    // }

    // C1
    unsigned int const adcMaxGain(524287);
    unsigned int const pmuMaxGain(65535);
    // C0, C2, C3
    int const adcMaxCoeff(262143);
    int const pmuMaxCoeff(32767);
    // C0, C2, C3
    int const adcMinCoeff(-262144);
    int const pmuMinCoeff(-32768);
}

PD3xCalDumper::PD3xCalDumper(Core::Resource &rsrc, int adcId, int slotId): 
    adcId(adcId), // unique adc index of the CalDumper per ADC per slot
    slotId(slotId),
    adcRsrc(rsrc)
{
}

const std::string PD3xCalDumper::getPadding(int chanNum)
{
    if (chanNum >= 100)
        return "";
    else if (chanNum >= 10)
        return " ";
    else
        return "  ";
}

void PD3xCalDumper::printLine(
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

const int PD3xCalDumper::getRail(const std::string& rail){
    if (rail.compare(PHX_PD3x::rail_0) == 0) return 0;
    else if (rail.compare(PHX_PD3x::rail_1) == 0) return 1;
    else {
        std::cout<<"Error: Invalid rail option. "<<rail<<" is not valid."<<std::endl;
        return -1;
    }
}

const std::string PD3xCalDumper::rail2String(const int rail){
    switch(rail){
        case 0: return PHX_PD3x::rail_0;
        case 1: return PHX_PD3x::rail_1;
        default:
            std::cout<<std::endl<<"Error: Invalid rail option. "<<rail<<" is not valid."<<std::endl<<std::endl;
            return PHX_PD3x::rail_0;
    }
}

void PD3xCalDumper::displayResistorHeader(){
    PD3xCalDumper::printHeader("Resistors");
    
}

// software values only for resistor cal
void PD3xCalDumper::displayResistor(){
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));
    
    std::cout.precision(2);
    std::cout << std::right << std::scientific
        << "CalData: SlotId: " << slotId
        << ", AdcId: " << adcId;
    for(int rngIdx(0); rngIdx < LTXC::PHX_PD3x::RES_MAX; ++rngIdx) {
        double resVal(calData.resistor.getElement()[rngIdx].getD());
        std::cout << ", Resistor (rng" << rngIdx
            << "): " << resVal
            << " Ohms";
    }
    std::cout << std::endl;
}

void PD3xCalDumper::displayMvCmrrHeader(const int rail)
{
    std::cout.precision(2);
    std::cout << blankLine;

    if (rail == 1) {
        std::cout << std::setw(indent18) << "MV 25.0V (C0)";
        std::cout << std::setw(indent18) << "MV 25.0V (C1)";
        std::cout << std::setw(indent18) << "MV 25.0V (C2)";
        std::cout << std::setw(indent18) << "MV 25.0V (C3)";
        std::cout << std::setw(indent18) << "MV -2.0V (C0)";
        std::cout << std::setw(indent18) << "MV -2.0V (C1)";
        std::cout << std::setw(indent18) << "MV -2.0V (C2)";
        std::cout << std::setw(indent18) << "MV -2.0V (C3)";
    } else {
        std::cout << std::setw(indent18) << "MV 12.5V (C0)";
        std::cout << std::setw(indent18) << "MV 12.5V (C1)";
        std::cout << std::setw(indent18) << "MV 12.5V (C2)";
        std::cout << std::setw(indent18) << "MV 12.5V (C3)";
        std::cout << std::setw(indent18) << "MV 6.25V (C0)";
        std::cout << std::setw(indent18) << "MV 6.25V (C1)";
        std::cout << std::setw(indent18) << "MV 6.25V (C2)";
        std::cout << std::setw(indent18) << "MV 6.25V (C3)";
    }
    std::cout << std::setw(indent18) << "CMRR IR0(C1)";
    std::cout << std::setw(indent18) << "CMRR IR1(C1)";
    std::cout << std::setw(indent18) << "CMRR IR2(C1)";
    std::cout << std::setw(indent18) << "CMRR IR3(C1)";
    std::cout << std::endl;
    printLine(blankLine, dashLine, 12, dashLine2, 0);
}

void PD3xCalDumper::displayMvCmrrSw(const int chanId, const int rail, PD3xCalData const & calData)
{
    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_S" << getPadding(chanNum);

    // MV
    // Compliance 12.5V (or Rail0)
    {
        int const numCoeff(Core::InstrCal::COEFF_MAX);
        int const numRanges(ADC_VRANGE_MAX_RAIL0);
        int lsbOffset = 0; // MV LSBs

        for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {
            // Get LSB 0 and 1 (offset, gain) from the bit charts.
            // Calculate LSB 2 and 3 relative to LSB 0.
            double ADC_CAL_LSB [4] = {0,0,0,0};
            ADC_CAL_LSB[0] = local_ADC_CAL_CALDAT_LSB_arr[(rail*10) + rangeIdx + lsbOffset];
            ADC_CAL_LSB[1] = 1.0 / (pow(2.0, 18));
            ADC_CAL_LSB[2] = 1.0 / (pow(2.0,36) * ADC_CAL_LSB[0]);
            ADC_CAL_LSB[3] = 1.0 / (pow(2.0,54) * (ADC_CAL_LSB[0] * ADC_CAL_LSB[0]));
            
            Cosmos::ConstArrayOfDouble mvCoeff;
            if(rail == 0)
                mvCoeff = calData.adc.mvRail0.getElement()[rangeIdx][chanId].getDArray();
            else
                mvCoeff = calData.adc.mvRail1.getElement()[rangeIdx][chanId].getDArray();
                
            for (int idx(0); idx < numCoeff; ++idx) { // C0-C3
                double const swCoeff(mvCoeff[idx]);
                unsigned int value(0);
                if (idx == 1) { // for C1 or gain, it is an unsigned number
                    value = static_cast<unsigned>(lround(swCoeff / ADC_CAL_LSB[idx]));
                    // handle overflow
                    if (value > ADC_CAL_CALDAT)
                        value = ADC_CAL_CALDAT;
                    value &= ADC_CAL_CALDAT;
                } else { // for C0, C2, C3, it is a 2s-comp number
                    double adjCoeff(swCoeff);
                    value = convertTwosComplement(adjCoeff, ADC_CAL_LSB[idx], ADC_CAL_CALDAT);
                }
                std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
            }
        }
    }
    
    // CMRR
    {
        int const numCoeff(1);
        int const numRanges(MI_RANGE_MAX);
        int lsbOffset = 6; // CMC MI LSBs

        for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {
            // Get LSB 0 and 1 (offset, gain) from the bit charts.
            // Calculate LSB 2 and 3 relative to LSB 0.
            double ADC_CAL_LSB [4] = {0,0,0,0};
            ADC_CAL_LSB[0] = local_ADC_CAL_CALDAT_LSB_arr[(rail*10) + rangeIdx + lsbOffset];
            ADC_CAL_LSB[1] = 1.0 / (pow(2.0, 18));
            ADC_CAL_LSB[2] = 1.0 / (pow(2.0,36) * ADC_CAL_LSB[0]);
            ADC_CAL_LSB[3] = 1.0 / (pow(2.0,54) * (ADC_CAL_LSB[0] * ADC_CAL_LSB[0]));
            
            Cosmos::ConstArrayOfDouble mvCoeff;
            if(rail == 0)
                mvCoeff = calData.adc.miCmrrRail0.getElement()[rangeIdx][chanId].getDArray();
            else
                mvCoeff = calData.adc.miCmrrRail1.getElement()[rangeIdx][chanId].getDArray();
                
            for (int idx(0); idx < numCoeff; ++idx) { // C0-C3
                double const swCoeff(mvCoeff[idx]);
                unsigned int value(0);
                if (idx == 1) { // for C1 or gain, it is an unsigned number
                    value = static_cast<unsigned>(lround(swCoeff / ADC_CAL_LSB[idx]));
                    // handle overflow
                    if (value > ADC_CAL_CALDAT)
                        value = ADC_CAL_CALDAT;
                    value &= ADC_CAL_CALDAT;
                } else { // for C0, C2, C3, it is a 2s-comp number
                    double adjCoeff(swCoeff);
                    value = convertTwosComplement(adjCoeff, ADC_CAL_LSB[idx], ADC_CAL_CALDAT);
                }
                std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
            }
        }
    }
    std::cout << std::endl;
}

// the caller must set resource
void PD3xCalDumper::displayMvCmrrHw(const int chanId, const int rail, Core::Register & reg)
{
    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_H" << getPadding(chanNum);

    // MV
    {
        int const numCoeff(Core::InstrCal::COEFF_MAX);
        int numRanges;
        if(rail == 0)
            numRanges = ADC_VRANGE_MAX_RAIL0;
        else
            numRanges = ADC_VRANGE_MAX_RAIL1;
        int const mCalDataOffset(0); // MV offset
        int const railOffset = 28;
        for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {
            // 0-3 for C0,C1,C2,C3
            unsigned int regValue((rangeIdx * Core::InstrCal::COEFF_MAX + mCalDataOffset) + (rail * railOffset));
            reg.write(ADC_CAL_P, regValue);
            for (int idx(0); idx < numCoeff; ++idx) { // C0-C3
                unsigned int const value(reg.read(ADC_CAL) & ADC_CAL_CALDAT);
                std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
            }
        }
    }
    
    // CMRR
    {
        int const numCoeff(1);
        int const numRanges(MI_RANGE_MAX);
        int const mCalDataOffset(24); // CMC offset
        int const railOffset = 28;

        for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {
            // Get LSB 0 and 1 (offset, gain) from the bit charts.
            // Calculate LSB 2 and 3 relative to LSB 0.
            unsigned int regValue((rangeIdx * numCoeff + mCalDataOffset) + (rail * railOffset));
            reg.write(ADC_CAL_P, regValue);
            for (int idx(0); idx < numCoeff; ++idx) { // C0-C3
                unsigned int const value(reg.read(ADC_CAL) & ADC_CAL_CALDAT);
                std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
            }
        }
    }
    std::cout << std::endl;
}

void PD3xCalDumper::displayMiHeader()
{
    std::cout << blankLine;
    std::cout << std::setw(indent18) << "MI IR0 (C0)";
    std::cout << std::setw(indent18) << "MI IR0 (C1)";
    std::cout << std::setw(indent18) << "MI IR0 (C2)";
    std::cout << std::setw(indent18) << "MI IR0 (C3)";
    std::cout << std::setw(indent18) << "MI IR1 (C0)";
    std::cout << std::setw(indent18) << "MI IR1 (C1)";
    std::cout << std::setw(indent18) << "MI IR1 (C2)";
    std::cout << std::setw(indent18) << "MI IR1 (C3)";
    std::cout << std::setw(indent18) << "MI IR2 (C0)";
    std::cout << std::setw(indent18) << "MI IR2 (C1)";
    std::cout << std::setw(indent18) << "MI IR2 (C2)";
    std::cout << std::setw(indent18) << "MI IR2 (C3)";
    std::cout << std::setw(indent18) << "MI IR3 (C0)";
    std::cout << std::setw(indent18) << "MI IR3 (C1)";
    std::cout << std::setw(indent18) << "MI IR3 (C2)";
    std::cout << std::setw(indent18) << "MI IR3 (C3)";   
    std::cout << std::endl;
    printLine(blankLine, dashLine, 16, dashLine2, 0);
}

void PD3xCalDumper::displayMiSw(const int chanId, const int rail, PD3xCalData const & calData)
{
    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_S" << getPadding(chanNum);

    // MI
    // Compliance 12.5V (or Rail0)
    {
        int const numCoeff(Core::InstrCal::COEFF_MAX);
        int const numRanges(MI_RANGE_MAX);
        int lsbOffset = 2; // MI LSBs

        for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {
            // Get LSB 0 and 1 (offset, gain) from the bit charts.
            // Calculate LSB 2 and 3 relative to LSB 0.
            double ADC_CAL_LSB [4] = {0,0,0,0};
            ADC_CAL_LSB[0] = local_ADC_CAL_CALDAT_LSB_arr[(rail*10) + rangeIdx + lsbOffset];
            ADC_CAL_LSB[1] = 1.0 / (pow(2.0, 18));
            ADC_CAL_LSB[2] = 1.0 / (pow(2.0,36) * ADC_CAL_LSB[0]);
            ADC_CAL_LSB[3] = 1.0 / (pow(2.0,54) * (ADC_CAL_LSB[0] * ADC_CAL_LSB[0]));

            Cosmos::ConstArrayOfDouble miCoeff;
            if(rail == 0)
                miCoeff = calData.adc.miRail0.getElement()[rangeIdx][chanId].getDArray();
            else
                miCoeff = calData.adc.miRail1.getElement()[rangeIdx][chanId].getDArray();

            for (int idx(0); idx < numCoeff; ++idx) { // C0-C3
                double const swCoeff(miCoeff[idx]);
                unsigned int value(0);
                if (idx == 1) { // for C1 or gain, it is an unsigned number
                    value = static_cast<unsigned>(lround(swCoeff / ADC_CAL_LSB[idx]));
                    // handle overflow
                    if (value > ADC_CAL_CALDAT)
                        value = ADC_CAL_CALDAT;
                    value &= ADC_CAL_CALDAT;
                } else { // for C0, C2, C3, it is a 2s-comp number
                    double adjCoeff(swCoeff);
                    value = convertTwosComplement(adjCoeff, ADC_CAL_LSB[idx], ADC_CAL_CALDAT);
                }
                std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
            }
        }
    }
    std::cout << std::endl;
}

void PD3xCalDumper::displayMiHw(const int chanId, const int rail, Core::Register & reg)
{
    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_H" << getPadding(chanNum);

    // MI
    {
        int const numCoeff(Core::InstrCal::COEFF_MAX);
        int const numRanges(MI_RANGE_MAX);
        int const mCalDataOffset(8); // MV offset
        int const railOffset = 28;
        for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {
            // 0-3 for C0,C1,C2,C3
            unsigned int regValue((rangeIdx * Core::InstrCal::COEFF_MAX + mCalDataOffset) + (rail * railOffset));
            reg.write(ADC_CAL_P, regValue);
            for (int idx(0); idx < numCoeff; ++idx) { // C0-C3
                unsigned int const value(reg.read(ADC_CAL) & ADC_CAL_CALDAT);
                std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
            }
        }
    }
    std::cout << std::endl;
}

void PD3xCalDumper::pmuSwValue(const int index, const int rail, Cosmos::ConstArrayOfDouble const& Coeff, const bool voltage){
    int const numCoeff(Core::InstrCal::COEFF_MAX);
    double PE_CAL_LSB [4] = {0,0,0,0};
    PE_CAL_LSB[0] = local_PE_CAL_VAL_LSB_arr[(index) +(rail*14)];
    PE_CAL_LSB[1] = 1.0 / (pow(2.0, 15));
    if (voltage) {
        PE_CAL_LSB[2] = 1.0 / (pow(2.0, 31) * PE_CAL_LSB[0]);
        PE_CAL_LSB[3] = 1.0 / (pow(2.0, 47) * (PE_CAL_LSB[0] * PE_CAL_LSB[0]));
    }
    else { // current
        PE_CAL_LSB[0] = PE_CAL_VAL_LSB_arr[2]; // TODO: rewrite this line when the FS is updated to remove Triton
        PE_CAL_LSB[2] = 1.0 / (pow(2.0, 30) * PE_CAL_LSB[0]);
        PE_CAL_LSB[3] = 1.0 / (pow(2.0, 45) * (PE_CAL_LSB[0] * PE_CAL_LSB[0]));
    }

    for (int idx(0); idx < numCoeff; ++idx) { // C0-C3
        double const swCoeff(Coeff[idx]);
        unsigned int value(0);
        if (idx == 1) { // for C1 or gain, it is an unsigned number
            value = static_cast<unsigned>(lround(swCoeff / PE_CAL_LSB[idx]));
            // handle overflow
            if (value > PE_CAL_VAL)
                value = PE_CAL_VAL;
            value &= PE_CAL_VAL;
        } else { // for C0, C2, C3, it is a 2s-comp number
            double adjCoeff(swCoeff);
            value = convertTwosComplement(adjCoeff, PE_CAL_LSB[idx], PE_CAL_VAL);
        }

        std::cout << std::right << std::setw(indent10) << swCoeff << "=0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
}

void PD3xCalDumper::pmuHwValue(const int offset, const int rail, Core::Register & reg){
    int const numCoeff(Core::InstrCal::COEFF_MAX);
    int const rangeOffset(pmuCalRailModeOffset);
    
    unsigned int regValue((offset) + (rail * rangeOffset));
    for (int idx(0); idx < numCoeff; ++idx) { // C0-C3
        reg.write(PE_CAL_P, regValue+idx); // auto-increment (work-around firmware issue)
        unsigned int const value(reg.read(PE_CAL) & PE_CAL_VAL);

        std::cout << std::right << std::setw(indent13) << "0x" << std::setfill('0') << std::setw(indent5) << std::hex << value << std::dec << std::setfill(' ');
    }
}

void PD3xCalDumper::displayFvVrfVclmphVclmplHeader(){
    
    std::cout << blankLine;
    std::cout << std::setw(indent18) << "FV (C0)";
    std::cout << std::setw(indent18) << "FV (C1)";
    std::cout << std::setw(indent18) << "FV (C2)";
    std::cout << std::setw(indent18) << "FV (C3)";
    std::cout << std::setw(indent18) << "Vref (C0)";
    std::cout << std::setw(indent18) << "Vref (C1)";
    std::cout << std::setw(indent18) << "Vref (C2)";
    std::cout << std::setw(indent18) << "Vref (C3)";
    std::cout << std::setw(indent18) << "VclampHi (C0)";
    std::cout << std::setw(indent18) << "VclampHi (C1)";
    std::cout << std::setw(indent18) << "VclampHi (C2)";
    std::cout << std::setw(indent18) << "VclampHi (C3)";
    std::cout << std::setw(indent18) << "VclampLo (C0)";
    std::cout << std::setw(indent18) << "VclampLo (C1)";
    std::cout << std::setw(indent18) << "VclampLo (C2)";
    std::cout << std::setw(indent18) << "VclampLo (C3)";   
    std::cout << std::endl;
    printLine(blankLine, dashLine, 16, dashLine2, 0);
}

void PD3xCalDumper::displayFvVrfVclmphVclmplSw(const int chanId, const int rail, PD3xCalData const & calData){
    
    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_S" << getPadding(chanNum);
    const bool voltage = true;
    
    // FV
    PD3xCalDumper::pmuSwValue(0, rail, calData.ppmu.fv.getElement()[rail][chanId].getDArray(), voltage);
    
    //Vref
    PD3xCalDumper::pmuSwValue(1, rail, calData.ppmu.vref.getElement()[rail][chanId].getDArray(), voltage);
    
    //VclampHi
    PD3xCalDumper::pmuSwValue(2, rail, calData.ppmu.vClampH.getElement()[rail][chanId].getDArray(), voltage);
    
    //VclampLo
    PD3xCalDumper::pmuSwValue(3, rail, calData.ppmu.vClampL.getElement()[rail][chanId].getDArray(), voltage);
    
    std::cout << std::endl;
}

void PD3xCalDumper::displayFvVrfVclmphVclmplHw(const int chanId, const int rail, Core::Register & reg){

    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_H" << getPadding(chanNum);
    
    // FV
    PD3xCalDumper::pmuHwValue(0, rail, reg);
    
    // Vref
    PD3xCalDumper::pmuHwValue(4, rail, reg);
    
    // VclampHi
    PD3xCalDumper::pmuHwValue(8, rail, reg);
    
    // VclampLo
    PD3xCalDumper::pmuHwValue(12, rail, reg);
    
    std::cout << std::endl;
}

void PD3xCalDumper::displayIsnkIsrcIclmphIclmpLHeader(){

    std::cout << blankLine;
    std::cout << std::setw(indent18) << "Isrc (C0)";
    std::cout << std::setw(indent18) << "Isrc (C1)";
    std::cout << std::setw(indent18) << "Isrc (C2)";
    std::cout << std::setw(indent18) << "Isrc (C3)";
    std::cout << std::setw(indent18) << "Isnk (C0)";
    std::cout << std::setw(indent18) << "Isnk (C1)";
    std::cout << std::setw(indent18) << "Isnk (C2)";
    std::cout << std::setw(indent18) << "Isnk (C3)";
    std::cout << std::setw(indent18) << "IClamp+ (C0)";
    std::cout << std::setw(indent18) << "IClamp+ (C1)";
    std::cout << std::setw(indent18) << "IClamp+ (C2)";
    std::cout << std::setw(indent18) << "IClamp+ (C3)";
    std::cout << std::setw(indent18) << "Iclamp- (C0)";
    std::cout << std::setw(indent18) << "Iclamp- (C1)";
    std::cout << std::setw(indent18) << "Iclamp- (C2)";
    std::cout << std::setw(indent18) << "Iclamp- (C3)";  
    std::cout << std::endl;
    printLine(blankLine, dashLine, 16, dashLine2, 0);
}

void PD3xCalDumper::displayIsnkIsrcIclmphIclmpLSw(const int chanId, const int rail, PD3xCalData const & calData){

    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_S" << getPadding(chanNum);
    const bool voltage = false;
    
    //fisrc
    PD3xCalDumper::pmuSwValue(5, rail, calData.ppmu.fisrc.getElement()[rail][chanId].getDArray(), voltage);
    
    //Isnk
    PD3xCalDumper::pmuSwValue(4, rail, calData.ppmu.fisnk.getElement()[rail][chanId].getDArray(), voltage);
    
    //iClampSrc
    PD3xCalDumper::pmuSwValue(6, rail, calData.ppmu.iClampSrc.getElement()[rail][chanId].getDArray(), voltage);
    
    //iClampSnk
    PD3xCalDumper::pmuSwValue(7, rail, calData.ppmu.iClampSnk.getElement()[rail][chanId].getDArray(), voltage);

    std::cout << std::endl;
}

void PD3xCalDumper::displayIsnkIsrcIclmphIclmpLHw(const int chanId, const int rail, Core::Register & reg){
    
    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_H" << getPadding(chanNum);
    
    // Isrc
    PD3xCalDumper::pmuHwValue(16, rail, reg);
    
    // Isnk
    PD3xCalDumper::pmuHwValue(20, rail, reg);
    
    // IClamp+
    PD3xCalDumper::pmuHwValue(24, rail, reg);
    
    // Iclamp-
    PD3xCalDumper::pmuHwValue(28, rail, reg);
    
    std::cout << std::endl;
}

void PD3xCalDumper::displayIsnkIsrcIclmphIclmpLSubRngHeader(){

    std::cout << blankLine;
    std::cout << std::setw(indent18) << "IsrcSubRng (C0)";
    std::cout << std::setw(indent18) << "IsrcSubRng (C1)";
    std::cout << std::setw(indent18) << "IsrcSubRng (C2)";
    std::cout << std::setw(indent18) << "IsrcSubRng (C3)";
    std::cout << std::setw(indent18) << "IsnkSubRng (C0)";
    std::cout << std::setw(indent18) << "IsnkSubRng (C1)";
    std::cout << std::setw(indent18) << "IsnkSubRng (C2)";
    std::cout << std::setw(indent18) << "IsnkSubRng (C3)";
    std::cout << std::setw(indent18) << "IClamp+SubRng (C0)";
    std::cout << std::setw(indent18) << "IClamp+SubRng (C1)";
    std::cout << std::setw(indent18) << "IClamp+SubRng (C2)";
    std::cout << std::setw(indent18) << "IClamp+SubRng (C3)";
    std::cout << std::setw(indent18) << "Iclamp-SubRng (C0)";
    std::cout << std::setw(indent18) << "Iclamp-SubRng (C1)";
    std::cout << std::setw(indent18) << "Iclamp-SubRng (C2)";
    std::cout << std::setw(indent18) << "Iclamp-SubRng (C3)";  
    std::cout << std::endl;
    printLine(blankLine, dashLine, 16, dashLine2, 0);
}

void PD3xCalDumper::displayIsnkIsrcIclmphIclmpLSubRngSw(const int chanId, const int rail, PD3xCalData const & calData){

    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_S" << getPadding(chanNum);
    const bool voltage = false;
    
    //fisrc
    PD3xCalDumper::pmuSwValue(10, rail, calData.ppmu.fisrcSubRng.getElement()[rail][chanId].getDArray(), voltage);
    
    //Isnk
    PD3xCalDumper::pmuSwValue(11, rail, calData.ppmu.fisnkSubRng.getElement()[rail][chanId].getDArray(), voltage);
    
    //iClampSrc
    PD3xCalDumper::pmuSwValue(12, rail, calData.ppmu.iClampSrcSubRng.getElement()[rail][chanId].getDArray(), voltage);
    
    //iClampSnk
    PD3xCalDumper::pmuSwValue(13, rail, calData.ppmu.iClampSnkSubRng.getElement()[rail][chanId].getDArray(), voltage);

    std::cout << std::endl;
}

void PD3xCalDumper::displayIsnkIsrcIclmphIclmpLSubRngHw(const int chanId, const int rail, Core::Register & reg){
    
    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_H" << getPadding(chanNum);
    
    // Isrc SubRng
    PD3xCalDumper::pmuHwValue(56, rail, reg);
    
    // Isnk SubRng
    PD3xCalDumper::pmuHwValue(60, rail, reg);
    
    // IClamp+ SubRng
    PD3xCalDumper::pmuHwValue(64, rail, reg);
    
    // Iclamp- SubRng
    PD3xCalDumper::pmuHwValue(68, rail, reg);
    
    std::cout << std::endl;
}

void PD3xCalDumper::displayVohVolHeader(){
    
    std::cout << blankLine;
    std::cout << std::setw(indent18) << "Voh (C0)";
    std::cout << std::setw(indent18) << "Voh (C1)";
    std::cout << std::setw(indent18) << "Voh (C2)";
    std::cout << std::setw(indent18) << "Voh (C3)"; 
    std::cout << std::setw(indent18) << "Vol (C0)";
    std::cout << std::setw(indent18) << "Vol (C1)";
    std::cout << std::setw(indent18) << "Vol (C2)";
    std::cout << std::setw(indent18) << "Vol (C3)";  
    std::cout << std::endl;
    printLine(blankLine, dashLine, 8, dashLine2, 0);
}

void PD3xCalDumper::displayVohVolSw(const int chanId, const int rail, PD3xCalData const & calData){

    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_S" << getPadding(chanNum);
    const bool voltage = true;
    
    //vohsssas
    PD3xCalDumper::pmuSwValue(8, rail, calData.ppmu.voh.getElement()[rail][chanId].getDArray(), voltage);
    
    //vol
    PD3xCalDumper::pmuSwValue(9, rail, calData.ppmu.vol.getElement()[rail][chanId].getDArray(), voltage);
    
    std::cout << std::endl;
}

void PD3xCalDumper::displayVohVolHw(const int chanId, const int rail, Core::Register & reg){

    int const chanNum(chanId + 1);
    std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_H" << getPadding(chanNum);
    
    // Voh
    PD3xCalDumper::pmuHwValue(32, rail, reg);
    
    // Vol
    PD3xCalDumper::pmuHwValue(36, rail, reg);
    
    std::cout << std::endl;
}

void PD3xCalDumper::displayMasterDacHeader(){
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());

    Core::RsrcItemIter rItr(adcRsrc);
    Core::Resource ritem((*rItr));
    reg.setResource(ritem);

    const unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);
    
    PD3xCalDumper::printHeader("Rail: "+std::to_string(rail));
    PD3xCalDumper::printHeader("Master DAC");
    
    std::cout << blankLine;
    std::cout << std::setw(indent15) << "SW (C0)";
    std::cout << std::setw(indent15) << "SW w/ LSB (C0)";
    std::cout << std::setw(indent15) << "HW (C0)";
    std::cout << std::setw(indent15) << "SW (C1)";
    std::cout << std::setw(indent15) << "SW w/ LSB (C1)";
    std::cout << std::setw(indent15) << "HW (C1)"; 
    std::cout << std::setw(indent15) << "SW (C2)";
    std::cout << std::setw(indent15) << "SW w/ LSB (C2)";
    std::cout << std::setw(indent15) << "HW (C2)";
    std::cout << std::setw(indent15) << "SW (C3)";
    std::cout << std::setw(indent15) << "SW w/ LSB (C3)";
    std::cout << std::setw(indent15) << "HW (C3)";  
    std::cout << std::setw(indent15) << "SW (C4)";
    std::cout << std::setw(indent15) << "SW w/ LSB (C4)";
    std::cout << std::setw(indent15) << "HW (C4)";  
    std::cout << std::endl;
    printLine(blankLine, dashLine3, 15, dashLine2, 0);
}

void PD3xCalDumper::displayMasterDac(){
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo()));

    for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
        Core::Resource ritem((*rItr));
        int chanId(ritem.getInstrRelativeId());
        if ((chanId % 8) != 0)
            continue;   // Master DAC is 1 per 8 channels
        int const chanNum(chanId + 1);
        chanId = chanId / 8;
        Core::HWContext::ResourcePusher pushit(hwc, ritem);
        reg.setResource(ritem);

        //Get current compliance mode
        const unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);
        
        int const numCoeff  = 5;
        unsigned const signBits[5] = {0x02, 0x04, 0x08, 0x10, 0x20};
        // Read from cal data struct
        Cosmos::ArrayOfInt iCoeff(5);
        Cosmos::ArrayOfInt Coeff3Lsb(5);
        iCoeff = calData.dac.masterDac.getElement()[rail][chanId].getIArray();
        
        for (int idx(0); idx < numCoeff; ++idx) {
            // If the value from calfile is greater than what the PEIC
            // register can hold, limit the value.
            int const maxVal[] = {3, 9, 21, 45, 93};
            if (iCoeff[idx] > maxVal[idx])
                iCoeff[idx] = maxVal[idx];
            else if (iCoeff[idx] < (-1*maxVal[idx]))
                iCoeff[idx] = (-1 * maxVal[idx]);

            // Convert from 1-LSB weighted values (as saved in
            // calfile) to 3-LSB weighted values (as stored in PEIC).
            // Add 1 before division so 2 rounds to 3.
            if (iCoeff[idx] >= 0) {
                Coeff3Lsb[idx] = ((iCoeff[idx] + 1) / 3);
            }
            else {
                // First convert to a positive 2s-comp number,
                // then OR the sign bit.
                Coeff3Lsb[idx]  = (((-1 * iCoeff[idx]) + 1) / 3);
                Coeff3Lsb[idx] |= signBits[idx];
            }
        }
        // Read from PEIC
        unsigned spiCmd = LTXC::PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
            PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
            0/*channel*/, 0/*dacFunc*/, 5/*rsrcAddr*/);
        unsigned data5 = LTXC::PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
            (Coeff3Lsb[3] << 7 | Coeff3Lsb[4]) /*simval*/);
        spiCmd = LTXC::PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
            PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
            0/*channel*/, 0/*dacFunc*/, 6/*rsrcAddr*/);
        unsigned data6 = LTXC::PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
            (Coeff3Lsb[0] << 9 | Coeff3Lsb[1] << 5 | Coeff3Lsb[2] << 0));

        // Unpack data from PEIC.  Hardware values are 2s-comp
        // signed integers.  Refer to Triton / Mt Evans data
        // sheet, central registers table.
        int hwValue[5] = {0,0,0,0,0};
        hwValue[0] = (data6 & 0x0600) >> 9;
        hwValue[1] = (data6 & 0x00E0) >> 5;
        hwValue[2] = (data6 & 0x000F) >> 0;
        hwValue[3] = (data5 & 0x0F80) >> 7;
        hwValue[4] = (data5 & 0x003F) >> 0;
        
        for (int idx(0); idx < numCoeff; ++idx) {
            // If it's a negative number (in sign-mag format), convert
            // to a positive sign-mag number, and then convert to a
            // negative number in 2s-comp format.  See tables 32-36 of
            // the PEIC data sheet.
            if (hwValue[idx] & signBits[idx]) {
                hwValue[idx] = hwValue[idx] ^ signBits[idx];  // clear sign bit
                hwValue[idx] *= -1;
                
                Coeff3Lsb[idx] = Coeff3Lsb[idx] ^ signBits[idx];  // clear sign bit
                Coeff3Lsb[idx] *= -1;
            }
        }
         
        std::cout << "Slot" << slotId << ".PD3_" << chanNum << getPadding(slotId) << getPadding(chanNum);
        for (int idx(0); idx < numCoeff; ++idx) {
            std::cout
            << std::setw(15) << iCoeff[idx]
            << std::setfill(' ') << std::setw(7) << "0x" << std::setfill('0')
            << std::setw(8)  << std::hex << Coeff3Lsb[idx]
            << std::setfill(' ') << std::setw(7) << "0x" << std::setfill('0')
            << std::setw(8)  << hwValue[idx] << std::setfill(' ') << std::dec;
        } // for idx
        std::cout << std::endl;
    }// RsrcItemIter
}

void PD3xCalDumper::displayMasterDacLSBHeader(){
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());

    Core::RsrcItemIter rItr(adcRsrc);
    Core::Resource ritem((*rItr));
    reg.setResource(ritem);

    const unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);
    
    PD3xCalDumper::printHeader("Rail: "+std::to_string(rail));
    PD3xCalDumper::printHeader("Master DAC LSB");
    
    std::cout << blankLine;
    std::cout << std::setw(indent15) << "SW (C0)";
    std::cout << std::setw(indent15) << "SW w/ LSB (C0)";
    std::cout << std::setw(indent15) << "HW (C0)";
    std::cout << std::setw(indent15) << "SW (C1)";
    std::cout << std::setw(indent15) << "SW w/ LSB (C1)";
    std::cout << std::setw(indent15) << "HW (C1)";  
    std::cout << std::endl;
    printLine(blankLine, dashLine3, 6, dashLine2, 0);
}

void PD3xCalDumper::displayMasterDacLSB(){
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo()));

    for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
        Core::Resource ritem((*rItr));
        int chanId(ritem.getInstrRelativeId());
        if ((chanId % 8) != 0)
            continue;   // Master DAC is 1 per 8 channels
        int const chanNum(chanId + 1);
        chanId = chanId / 8;
        Core::HWContext::ResourcePusher pushit(hwc, ritem);
        reg.setResource(ritem);

        //Get current compliance mode
        const unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);
        
        int const numCoeff  = MDAC_LSB_DAC_MAX;
        // Read from cal data struct
        Cosmos::ArrayOfInt iCoeff(numCoeff);
        Cosmos::ArrayOfInt swValue(numCoeff);
        const int hwBitMask(0x7F);
        iCoeff = calData.dac.masterDacLSB.getElement()[rail][chanId].getIArray();
        
        for (int idx(0); idx < numCoeff; ++idx) {
            // If the value from calfile is greater than what the PEIC
            // register can hold, limit the value.
            if (iCoeff[idx] > 63)
                iCoeff[idx] = 63;
            else if (iCoeff[idx] < -64)
                iCoeff[idx] = -64;

            swValue[idx] = iCoeff[idx] & hwBitMask;
        }
        // Read from PEIC
        unsigned spiCmd = LTXC::PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
            PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
            0/*channel*/, 0/*dacFunc*/, 3/*rsrcAddr*/);
        unsigned dataPN = LTXC::PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
            ((swValue[MDAC_LSB_DAC_N] << 8) | swValue[MDAC_LSB_DAC_P]) /*simval*/);

        // Unpack data from PEIC.  Hardware values are 2s-comp
        // signed integers.  Refer to Triton / Mt Evans data
        // sheet, central registers table.
        int hwValue[numCoeff] = {0,0};
        hwValue[MDAC_LSB_DAC_N] = (dataPN >> 8) & hwBitMask;
        hwValue[MDAC_LSB_DAC_P] = (dataPN >> 0) & hwBitMask;
         
        std::cout << "Slot" << slotId << ".PD3_" << chanNum << getPadding(slotId) << getPadding(chanNum);
        for (int idx(0); idx < numCoeff; ++idx) {
            std::cout
            << std::setw(15) << iCoeff[idx]
            << std::setfill(' ') << std::setw(7) << "0x" << std::setfill('0')
            << std::setw(8)  << std::hex << swValue[idx]
            << std::setfill(' ') << std::setw(7) << "0x" << std::setfill('0')
            << std::setw(8)  << hwValue[idx] << std::setfill(' ') << std::dec;
        } // for idx
        std::cout << std::endl;
    }// RsrcItemIter
}

void PD3xCalDumper::displayChannelDacHeader(){
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());
    const unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);
    
    PD3xCalDumper::printHeader("Rail: "+std::to_string(rail));
    PD3xCalDumper::printHeader("Channel DACs");
    
    std::cout << blankLine;
    std::cout << std::setw(indent18) << "Offset Fv0 ";
    std::cout << std::setw(indent18) << "Gain Fv0 ";
    std::cout << std::setw(indent18) << "Offset Fv1 ";
    std::cout << std::setw(indent18) << "Gain Fv1 ";
    std::cout << std::setw(indent18) << "Offset Iol ";
    std::cout << std::setw(indent18) << "Gain Iol ";
    std::cout << std::setw(indent18) << "Offset Ioh ";
    std::cout << std::setw(indent18) << "Gain Ioh ";
    std::cout << std::setw(indent18) << "Offset Vol ";
    std::cout << std::setw(indent18) << "Gain Vol ";
    std::cout << std::setw(indent18) << "Offset Voh ";
    std::cout << std::setw(indent18) << "Gain Voh ";
    std::cout << std::endl;
    printLine(blankLine, dashLine, 12, dashLine2, 0);
}

void PD3xCalDumper::displayChannelDac(const int channelSelect){
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo()));

    for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
        Core::Resource ritem((*rItr));
        int chanId(ritem.getInstrRelativeId());
        if (((chanId+1) != channelSelect) && channelSelect > 0)
            continue;   //Don't dump unwanted channels
        int peicChan = chanId % 8;
        if ((peicChan == 0 && channelSelect < 1) || ((chanId+1) == channelSelect && channelSelect > 0)) displayChannelDacHeader();
        Core::HWContext::ResourcePusher pushit(hwc, ritem);
        reg.setResource(ritem);

        //Get current compliance mode
        const unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);
        
        std::vector<std::string> calNames = {"ChanDacFv0", "ChanDacFv1", "ChanDacIol", "ChanDacIoh", "ChanDacVol", "ChanDacVoh"};
        int const numCalNames = calNames.size();
        // Address bits A0 - A4 for each of the above-named DACs.
        unsigned const dacRsrcAddr[] = {0, 1, 2, 3, 5, 4};
        
        int const numCoeff  = 2;
        int hwValue[(numCoeff*numCalNames)];
        
        int const chanNum(chanId + 1);
        std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_S" << getPadding(chanNum);

        for (int mIdx=0; mIdx < numCalNames; ++mIdx)
        {
//            using namespace PHX_PD3x;  // for SPIutil

            // Read from cal data struct
            Cosmos::ArrayOfDouble dCoeff(numCoeff);
            int iCoeff[numCoeff] = {0, 0};
            switch (mIdx) {
            case 0:
                dCoeff = calData.dac.chanDacFv0.getElement()[rail][chanId].getDArray(); break;
            case 1:
                dCoeff = calData.dac.chanDacFv1.getElement()[rail][chanId].getDArray(); break;  // currently unused
            case 2:
                dCoeff = calData.dac.chanDacIol.getElement()[rail][chanId].getDArray(); break;
            case 3:
                dCoeff = calData.dac.chanDacIoh.getElement()[rail][chanId].getDArray(); break;
            case 4:
                dCoeff = calData.dac.chanDacVol.getElement()[rail][chanId].getDArray(); break;  // Mt Evans only
            case 5:
                dCoeff = calData.dac.chanDacVoh.getElement()[rail][chanId].getDArray(); break;  // Mt Evans only
            default:
                std::cout << "Warning: unhandled case in " << __FILE__ << " line " << __LINE__ << std::endl;
            }
            for (int idx(0); idx < numCoeff; ++idx) {
                // If the gain value from calfile is greater than what the PEIC register
                // can hold, limit the value.
                // Offset conversion:
                if ((mIdx >1) && (mIdx < 4)) {
                    // current DAC
                    iCoeff[0] = static_cast<unsigned>(lround(32767 + (dCoeff[0] / FI_DAC_LSB_arr[0])));
                }
                else {
                    // voltage DAC
                    iCoeff[0] = static_cast<unsigned>(lround(32767 + (dCoeff[0] / FV_DAC_LSB_arr[0])));
                }
                if (iCoeff[0] > maxChanDacRegCode)
                    iCoeff[0] = maxChanDacRegCode;
                else if (iCoeff[0] < minChanDacRegCode)
                    iCoeff[0] = minChanDacRegCode;

                // Gain conversion:
                if (dCoeff[1] > maxChanDacRegGain)
                    dCoeff[idx] = maxChanDacRegGain;
                else if (dCoeff[1] < minChanDacRegGain)
                    dCoeff[idx] = minChanDacRegGain;
                if ((mIdx >1) && (mIdx < 4)) {
                    // current DAC
                    iCoeff[1] = static_cast<unsigned>(lround(32767 + ((dCoeff[1]-1.0) / FI_DAC_LSB_arr[1])));
                }
                else {
                    // voltage DAC
                    iCoeff[1] = static_cast<unsigned>(lround(32767 + ((dCoeff[1]-1.0) / FV_DAC_LSB_arr[1])));
                }
            }

            // Read from PEIC
            unsigned spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                PMU_SEQUENTIAL, PMU_RAM, PMU_PERPIN,
                peicChan, 1/*dacFunc = offset*/, dacRsrcAddr[mIdx]);
            hwValue[2*mIdx] = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd, iCoeff[0] /*simval*/);
            spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                PMU_SEQUENTIAL, PMU_RAM, PMU_PERPIN,
                peicChan, 2/*dacFunc = gain*/, dacRsrcAddr[mIdx]);
            hwValue[2*mIdx+1] = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd, iCoeff[1] /*simval*/);
            
            for (int idx(0); idx < numCoeff; ++idx) {
                std::cout
                    << std::right << std::setw(10) << dCoeff[idx]
                    << "=0x" << std::setfill('0')
                    << std::setw(5) << std::hex << iCoeff[idx] 
                    << std::dec<< std::setfill(' ');
            } // for idx
        }  // for mIdx
        std::cout << std::endl;
        
        //print hardware values
        std::cout << "Slot" << slotId << ".PD3_" << chanNum << "_H" << getPadding(chanNum);

        for (int mIdx=0; mIdx < numCalNames; ++mIdx)
        {
            for (int idx(0); idx < numCoeff; ++idx) {
                std::cout
                    << std::right 
                    << std::setw(13) << "0x=" << std::setfill('0')
                    << std::setw(5) << std::hex << hwValue[2*mIdx+idx]
                    << std::dec<< std::setfill(' ');
            } // for idx
        }
        std::cout << std::endl;
    }
}

void PD3xCalDumper::printHeader(std::string const& header){
    printLine(blankLine, blankLine + "   ", 7, dashLine, 1);
    std::cout << std::setw(indent18 * 7) <<""<< std::setw(15) <<""<< std::setw(18) << header << std::endl;
    printLine(blankLine, blankLine + "   ", 7, dashLine, 1);
}

void PD3xCalDumper::dump()
{
    for(int rail(0); rail < 2; ++rail){
        dump(rail2String(rail));
    }
}

void PD3xCalDumper::dump(const Core::Resource & rsrc)
{
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        if (adcRsrc.hasIntersect(*rItr)) {
            int const chanNum((*rItr).getInstrRelativeId() + 1);
            dump(chanNum);
        }
    }
}

void PD3xCalDumper::dump(const int chanNum)
{
    for(int rail(0); rail < 2; ++rail){
        dump(chanNum, rail2String(rail));
    }
}

void PD3xCalDumper::dump(const int chanNum, const std::string& railId){
    const int& rail = getRail(railId);
    for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
        int const chanId((*rItr).getInstrRelativeId());
        if ((chanId + 1) != chanNum)
            continue;
            
        PD3xCalDumper::printHeader("Rail: "+std::to_string(rail));

        HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
        PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

        Core::HWContext::ResourcePusher pushit(hwc, *rItr);
        reg.setResource(hwc.getResource());

        {//ADC
            PD3xCalDumper::printHeader("ADC");
        
            // ADC, MV, CMRR
            displayMvCmrrHeader(rail);
    
            // software section
            //Return vector of values for comparison?
            displayMvCmrrSw(chanId, rail, calData);
            // hardware section
            displayMvCmrrHw(chanId, rail, reg);
            printLine(blankLine, dashLine, 12, dashLine2, 0);
    
            // MI 
            displayMiHeader();
            // software section
            displayMiSw(chanId, rail, calData);
            // hardware section
            displayMiHw(chanId, rail, reg);
            printLine(blankLine, dashLine, 16, dashLine2, 0);
        }
        
        {//PMU
            PD3xCalDumper::printHeader("PMU");
        
            displayFvVrfVclmphVclmplHeader();
            // software section
            displayFvVrfVclmphVclmplSw(chanId, rail, calData);
            // hardware section
            displayFvVrfVclmphVclmplHw(chanId, rail, reg);
            printLine(blankLine, dashLine, 16, dashLine2, 0);
            
            displayIsnkIsrcIclmphIclmpLHeader();
            // software section
            displayIsnkIsrcIclmphIclmpLSw(chanId, rail, calData);
            // hardware section
            displayIsnkIsrcIclmphIclmpLHw(chanId, rail, reg);
            printLine(blankLine, dashLine, 16, dashLine2, 0);

            displayIsnkIsrcIclmphIclmpLSubRngHeader();
            // software section
            displayIsnkIsrcIclmphIclmpLSubRngSw(chanId, rail, calData);
            // hardware section
            displayIsnkIsrcIclmphIclmpLSubRngHw(chanId, rail, reg);
            printLine(blankLine, dashLine, 16, dashLine2, 0);

            displayVohVolHeader();
            // software section
            displayVohVolSw(chanId, rail, calData);
            // hardware section
            displayVohVolHw(chanId, rail, reg);
            printLine(blankLine, dashLine, 8, dashLine2, 0);
        }
        std::cout << std::endl;
    }
}

void PD3xCalDumper::dump(const std::string& railId){
    const int& rail = getRail(railId);
    PD3xCalDumper::printHeader("Rail: "+std::to_string(rail));
        
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));
    
    {//ADC
        PD3xCalDumper::printHeader("ADC");
    
        // MV, CMRR
        displayMvCmrrHeader(rail);
      
        for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
            int const chanId(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());
    
            // software section
            displayMvCmrrSw(chanId, rail, calData);
    
            // hardware section
            displayMvCmrrHw(chanId, rail, reg);
        }
        printLine(blankLine, dashLine, 12, dashLine2, 0);
    
        // MI
        displayMiHeader();
      
        for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
            int const chanId(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());
    
            // software section
            displayMiSw(chanId, rail, calData);
    
            // hardware section
            displayMiHw(chanId, rail, reg);
        }
        printLine(blankLine, dashLine, 16, dashLine2, 0);
    }
    
    {//PMU
        PD3xCalDumper::printHeader("PMU");
        
        // "FV", "Vref", "VclampHi", "VclampLo"
        displayFvVrfVclmphVclmplHeader();
      
        for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
            int const chanId(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());
    
            // software section
            displayFvVrfVclmphVclmplSw(chanId, rail, calData);
    
            // hardware section
            displayFvVrfVclmphVclmplHw(chanId, rail, reg);
        }
        printLine(blankLine, dashLine, 16, dashLine2, 0);
        
        // "Isnk", "Isrc", "IClamp+", "Iclamp-"
        displayIsnkIsrcIclmphIclmpLHeader();
      
        for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
            int const chanId(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());
    
            // software section
            displayIsnkIsrcIclmphIclmpLSw(chanId, rail, calData);
    
            // hardware section
            displayIsnkIsrcIclmphIclmpLHw(chanId, rail, reg);
        }
        printLine(blankLine, dashLine, 16, dashLine2, 0);

        // "IsnkSubRng", "IsrcSubRng", "IClamp+SubRng", "Iclamp-SubRng"
        displayIsnkIsrcIclmphIclmpLSubRngHeader();
      
        for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
            int const chanId(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());
    
            // software section
            displayIsnkIsrcIclmphIclmpLSubRngSw(chanId, rail, calData);
    
            // hardware section
            displayIsnkIsrcIclmphIclmpLSubRngHw(chanId, rail, reg);
        }
        printLine(blankLine, dashLine, 16, dashLine2, 0);

        // "Voh", "Vol"
        displayVohVolHeader();
      
        for (Core::RsrcItemIter rItr(adcRsrc); !rItr.atEnd(); ++rItr) {
            int const chanId(rItr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());
    
            // software section
            displayVohVolSw(chanId, rail, calData);
    
            // hardware section
            displayVohVolHw(chanId, rail, reg);
        }
        printLine(blankLine, dashLine, 8, dashLine2, 0);
    }
    std::cout << std::endl;
}
