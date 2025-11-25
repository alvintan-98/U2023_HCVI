/*************************************************************************\
* (c) Copyright 2021-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// vi100CalData.cpp
//
// The classes declared here provide access to the calibration data
// for one VI100 board through the Unison XML infrastructure

#include "vi100CalData.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/phx_vi100/VI100Globals.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"

#include <iomanip>
#include <mutex>
#include <cmath>
#include <iostream>

//#define CHARACTERIZER_DEBUG

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace std;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;


namespace {
    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx() {
      static std::recursive_mutex *instance(new std::recursive_mutex);
      return *instance;
    }

    // Singleton pattern for thread safety and destruction safety for Focus Cal:
    std::recursive_mutex &fcalMtx() {
      static std::recursive_mutex *instance(new std::recursive_mutex);
      return *instance;
    }

    // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
    double const calDataRevision(0.1);
    
    int const maxChannels = 32;
    int const railBanks = 8;
    
    Core::CalData::Attribute const aFmtPerPin	     (Core::InstrCal::getFormatAttrName(), "per pin");
    Core::CalData::Attribute const aFmtPerBank	    (Core::InstrCal::getFormatAttrName(), "per bank");
    Core::CalData::Attribute const aFmtPerResistor (Core::InstrCal::getFormatAttrName(), "per resistor");
    Core::CalData::Attribute const aFmtPerIrange	  (Core::InstrCal::getFormatAttrName(), "per irange");
    Core::CalData::Attribute const aFmtPerVrange	  (Core::InstrCal::getFormatAttrName(), "per vrange");
    Core::CalData::Attribute const aFmtMeterType   (Core::InstrCal::getFormatAttrName(), "meter type");
    Core::CalData::Attribute const aFmtTemperatureType    (Core::InstrCal::getFormatAttrName(), "per temp sensor");
    Core::CalData::Attribute const aFmtSegmentType    (Core::InstrCal::getFormatAttrName(), "per segment");
    
    Cosmos::PooledString const meterTypeNames("meter type");
    Cosmos::PooledString const temperatureTypeNames("outlet, inletMotherBoard, inletRiderCard, power, dutIO");
    Cosmos::PooledString const resistorNames("r1M, r100k, r10k, r1k, r100, r10, r1, r0p5");
    Cosmos::PooledString const miRangeNames("r500nA, r5uA, r50uA, r500uA, r5mA, r50mA, r500mA");
    Cosmos::PooledString const miCmrrRangeNames("r500nA, r5uA, r50uA, r500uA, r5mA, r50mA, r500mA");
    Cosmos::PooledString const mvRangeNames("r1p25V, r2p5V, r5V, r10V, r25V, r50V, r100V");
    Cosmos::PooledString const diffMvRangeNames("r3VUni, r3V, r6V");
    Cosmos::PooledString const diffMvCmrrRangeNames("r3VUni, r3V, r6V");
    Cosmos::PooledString const fiRangeNames("r500nA, r5uA, r50uA, r500uA, r5mA, r50mA, r500mA");
    Cosmos::PooledString const fiCmrrRangeNames("r500nA, r5uA, r50uA, r500uA, r5mA, r50mA, r500mA");
    Cosmos::PooledString const fvRangeNames("r2p5V, r5V, r10V, r25V, r50V, r100V");
    Cosmos::PooledString const vClampRangeNames("r100V");
    Cosmos::PooledString const iClampRangeNames("r500nA, r5uA, r50uA, r500uA, r5mA, r50mA, r500mA");
    Cosmos::PooledString const iClampCmrrRangeNames("r500nA, r5uA, r50uA, r500uA, r5mA, r50mA, r500mA");
    Cosmos::PooledString const railRangeNames("rail");
    Cosmos::PooledString const cpinRangeNames("cpin");
    Cosmos::PooledString const pa164RangeNames("pa164");
    Cosmos::PooledString const fdacRangeNames("fdac");
    Cosmos::PooledString const vicRangeNames("vic");
    
    double const VI100C4CalCoeffDefault[Core::InstrCal::COEFF_MAX] = { 0.0, 1.0, 0.0, 0.0 };
    Cosmos::ConstArrayOfDouble const C4CalCoeffDefault(VI100C4CalCoeffDefault, Core::InstrCal::COEFF_MAX, false);
    double const VI100CmrrCalCoeffDefault[1] = { 0.0 };
    Cosmos::ConstArrayOfDouble const CmrrCalCoeffDefault(VI100CmrrCalCoeffDefault, 1, false);
    double const VI100RailDefault[Core::InstrCal::COEFF_GO_MAX] = {0.0, -1.0};
    Cosmos::ConstArrayOfDouble const RailDefault(VI100RailDefault, Core::InstrCal::COEFF_GO_MAX, false);
    double const VI100TempDefault[1] = { 0.0 };
    Cosmos::ConstArrayOfDouble const TempDefault(VI100TempDefault, 1, false);
    
    double const ResistorDefault[] = {
        1000000.0,
        100000.0,
        10000.0,
        1000.0,
        100.0,
        10.0,
        1.0,
        0.5,
    };
    
    double const TemperatureDefault[] = {
        0.0,
        0.0,
        0.0,
        0.0,
        0.0,
    };
    
    double const MeterTypeDefault = 0;
    
    double const c1Lsb = 1 / pow(2, 17);// 2^17 = 131072
    double const c1LsbClamps = 1 / pow(2, 13);// 2^13 = 8192
    //double const COEFF_CAL_VAL_LSB_arr[] = { 16.0e-6 , 16.0e-6, 16.0e-6, 16.0e-6};
    double const m2P5VLsb = DIG_MV_DATA_DATA_LSB_arr[1]/4;
    double const m25VLsb = DIG_MV_DATA_DATA_LSB_arr[4]/4;
    
    unsigned int convertTwosComplement(double coeff, double lsb, unsigned int usedBits)
    {
        unsigned int value(0);
        if (coeff < 0.0) {
            double temp(-coeff);
            value = (static_cast<unsigned int>(static_cast<int>(round(temp / lsb))));
            // prevent a wrap-around, >>1 is to mask sign bit
            unsigned int const negMax((usedBits >> 1) + 1);
            if (value > negMax)
                value = negMax;
            value = ~value + 1;
        }
        else {
            value = (static_cast<unsigned int>(static_cast<int>(round(coeff / lsb))));
            // prevent a wrap-around
            unsigned int const posMax(usedBits >> 1);
            if (value > posMax)
                value = posMax;
        }
        value &= usedBits;
        return value;
    }
    
    int const indent1(18);
    int const indent2(10);
    int const indent3(5);
    int const indent4(13);
    
    static std::string fvRangeNameDisplay[] = { "r2p5V", "r5V", "r10V", "r25V", "r50V", "r100V"};
    static std::string mvRangeNameDisplay[] = { "r1p25V", "r2p5V", "r5V", "r10V", "r25V", "r50V", "r100V"};
    static std::string fiRangeNameDisplay[] = { "r500nA", "r5uA", "r50uA", "r500uA", "r5mA", "r50mA", "r500mA"};
    static std::string fiCmrrRangeNameDisplay[] = { "r500nA", "r5uA", "r50uA", "r500uA", "r5mA", "r50mA", "r500mA"};
    static std::string miRangeNameDisplay[] = { "r500nA", "r5uA", "r50uA", "r500uA", "r5mA", "r50mA", "r500mA"};
    static std::string miCmrrRangeNameDisplay[] = { "r500nA", "r5uA", "r50uA", "r500uA", "r5mA", "r50mA", "r500mA"};
    static std::string diffMvRangeNameDisplay[] = { "r3VUni", "r3V", "r6V"};
    static std::string diffMvCmrrRangeNameDisplay[] = { "r3VUni", "r3V", "r6V"};
    static std::string vClampRangeNameDisplay[] = { "r100V"};
    static std::string iClampRangeNameDisplay[] = { "r500nA", "r5uA", "r50uA", "r500uA", "r5mA", "r50mA", "r500mA"};
    
    // The following functions are used to support the calDump() method in the HWProgrammer
    void printLine(std::ostream &str, std::string const & preStr, std::string const & perChanStr, int numOfChans)
    {
        str << preStr;
        for (int chanId(0); chanId < numOfChans; ++chanId)
            str << std::setw(indent3) << perChanStr;
        str << std::endl;
    }
    
    void displayRailCalHeader(std::ostream &str, std::string const & regName, int range)
    {
        std::ostringstream rangeC0;
        std::ostringstream rangeC1;

        str << std::left  << std::setfill(' ') << std::setw(indent1) << regName;
        
        for(int rangeidx = 0; rangeidx < range; ++rangeidx)
        {
            if(regName == "RAIL_POS_COEFF") 
            {
                rangeC0 << " Rail C0";
                rangeC1 << " Rail C1";
            }
            else if(regName == "RAIL_NEG_COEFF")
            {
                rangeC0 << " Rail C0";
                rangeC1 << " Rail C1";
            }
            if(regName == "RAIL_POS_COEFF" || regName == "RAIL_NEG_COEFF") {
                str << std::right << std::setw(indent1) << rangeC0.str();
                str << std::setw(indent1) << rangeC1.str();
            }
            rangeC0.str("");
            rangeC1.str("");
        }
        str << std::endl;
        if(regName == "RAIL_POS_COEFF" || regName == "RAIL_NEG_COEFF") {
            printLine(str, "                  ", " -----------------", Core::InstrCal::COEFF_GO_MAX*range);
        }
    }
    
    void displayC4CalHeader(std::ostream &str, std::string const & regName, int range)
    {
        std::ostringstream rangeC0;
        std::ostringstream rangeC1;
        std::ostringstream rangeC2;
        std::ostringstream rangeC3;

        str << std::left  << std::setfill(' ') << std::setw(indent1) << regName;
        
        for(int rangeidx = 0; rangeidx < range; ++rangeidx)
        {
            if(regName == "COEFF_CAL FV") 
            {
                rangeC0 << fvRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << fvRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << fvRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << fvRangeNameDisplay[rangeidx] << " C3";
            }
            else if(regName == "COEFF_CAL MV")
            {
                rangeC0 << mvRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << mvRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << mvRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << mvRangeNameDisplay[rangeidx] << " C3";
            }
            else if(regName == "COEFF_CAL FI")
            {
                rangeC0 << fiRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << fiRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << fiRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << fiRangeNameDisplay[rangeidx] << " C3";
            }
            else if(regName == "COEFF_CAL MI")
            {
                rangeC0 << miRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << miRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << miRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << miRangeNameDisplay[rangeidx] << " C3";
            }
            else if(regName == "COEFF_CAL DIFF MV")
            {
                rangeC0 << diffMvRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << diffMvRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << diffMvRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << diffMvRangeNameDisplay[rangeidx] << " C3";
            }
            else if(regName == "COEFF_CAL VCLAMP H")
            {
                rangeC0 << vClampRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << vClampRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << vClampRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << vClampRangeNameDisplay[rangeidx] << " C3";
            }
            else if(regName == "COEFF_CAL VCLAMP L")
            {
                rangeC0 << vClampRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << vClampRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << vClampRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << vClampRangeNameDisplay[rangeidx] << " C3";
            }
            else if(regName == "COEFF_CAL ICLAMP SRC")
            {
                rangeC0 << iClampRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << iClampRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << iClampRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << iClampRangeNameDisplay[rangeidx] << " C3";
            }
            else if(regName == "COEFF_CAL ICLAMP SNK")
            {
                rangeC0 << iClampRangeNameDisplay[rangeidx] << " C0";
                rangeC1 << iClampRangeNameDisplay[rangeidx] << " C1";
                rangeC2 << iClampRangeNameDisplay[rangeidx] << " C2";
                rangeC3 << iClampRangeNameDisplay[rangeidx] << " C3";
            }
            if(regName == "COEFF_CAL VCLAMP H" || regName == "COEFF_CAL VCLAMP L" || regName == "COEFF_CAL ICLAMP SRC" || regName == "COEFF_CAL ICLAMP SNK") {
                str << std::right << std::setw(indent1) << rangeC0.str();
                str << std::setw(indent1) << rangeC1.str();
            }
            else {
                str << std::right << std::setw(indent1) << rangeC0.str();
                str << std::setw(indent1) << rangeC1.str();
                str << std::setw(indent1) << rangeC2.str();
                str << std::setw(indent1) << rangeC3.str();
            }
            rangeC0.str("");
            rangeC1.str("");
            rangeC2.str("");
            rangeC3.str("");
        }
        str << std::endl;
        if(regName == "COEFF_CAL VCLAMP H" || regName == "COEFF_CAL VCLAMP L" || regName == "COEFF_CAL ICLAMP SRC" || regName == "COEFF_CAL ICLAMP SNK") {
            printLine(str, "                  ", " -----------------", Core::InstrCal::COEFF_GO_MAX*range);
        }
        else {
            printLine(str, "                  ", " -----------------", Core::InstrCal::COEFF_MAX*range);
        }
    }
    
    void displayCmrrCalHeader(std::ostream &str, std::string const & regName, int range)
    {
        std::ostringstream rangeCmrr;
        str << std::left  << std::setw(indent1) << regName;
        
        for(int rangeidx = 0; rangeidx < range; ++rangeidx)
        {
            if(regName == "COEFF_CAL FI CMRR L") 
            {
                rangeCmrr << fiCmrrRangeNameDisplay[rangeidx] << "Cmrr C0";
            }
            else if(regName == "COEFF_CAL FI CMRR H") 
            {
                rangeCmrr << fiCmrrRangeNameDisplay[rangeidx] << "Cmrr C0";
            }
            else if(regName == "COEFF_CAL MI CMRR L")
            {
                rangeCmrr << miCmrrRangeNameDisplay[rangeidx] << "Cmrr C0";
            }
            else if(regName == "COEFF_CAL MI CMRR H")
            {
                rangeCmrr << miCmrrRangeNameDisplay[rangeidx] << "Cmrr C0";
            }
            else if(regName == "COEFF_CAL DIFF MV CMRR L")
            {
                rangeCmrr << diffMvCmrrRangeNameDisplay[rangeidx] << "Cmrr C0";
            }
            else if(regName == "COEFF_CAL DIFF MV CMRR H")
            {
                rangeCmrr << diffMvCmrrRangeNameDisplay[rangeidx] << "Cmrr C0";
            }
            else if(regName == "COEFF_CAL ICLAMP CMRR L")
            {
                rangeCmrr << iClampCmrrRangeNames[rangeidx] << "Cmrr C0";
            }
            else if(regName == "COEFF_CAL ICLAMP CMRR H")
            {
                rangeCmrr << iClampCmrrRangeNames[rangeidx] << "Cmrr C0";
            }
            str << std::right << std::setw(indent1) << rangeCmrr.str();
            rangeCmrr.str("");
        }
        str << std::endl;
        printLine(str, "                  ", " -----------------", range);
    }
    
    Core::InstrCal::CheckStatus validateRailCalPerCh(std::ostream &str, int slot, int chan, int range, Core::Register & reg, Core::CalData::Element const &element, unsigned int addrPtr,
                                                    unsigned int addrFunc, unsigned int dataFunc,  unsigned int mask, unsigned int lsbIdx, double const lsb[], unsigned int coeffIdx)
    {
        std::ostringstream rsrcNameSw, rsrcNameHw;
        std::ostringstream strSw, strHw;
        int status(Core::InstrCal::NullCheck);

        rsrcNameSw << "Slot" << slot << ".Bank_" << chan << "_S ";
        rsrcNameHw << "Slot" << slot << ".Bank_" << chan << "_H ";
        
        Core::CalData::Element const &dataElem(element[chan]);
        for(unsigned idx(0); idx < coeffIdx; ++idx) {
            double const coeff(dataElem.getD(idx));
            unsigned int valueSw(0);
            if(idx == 0) {
                if(dataFunc == RAIL_POS_COEFF) { // rail positive offset
                    valueSw = (static_cast<unsigned int>(static_cast<int>(round(coeff / fabs(RAIL_COR_POS_LSB)))));
								 
                    valueSw = (RAIL_POS_COEFF_OFFSET_RESET - valueSw) & 0x3fff;
						
																				   
                    valueSw = RAIL_POS_COEFF_OFFSET_WE | (valueSw << RAIL_POS_COEFF_OFFSET_OFFSET);
                }
                else { // rail negative offset
                    valueSw = (static_cast<unsigned int>(static_cast<int>(round(coeff / fabs(RAIL_COR_NEG_LSB)))));
								 
																				   
						
                    valueSw = (RAIL_NEG_COEFF_OFFSET_RESET + valueSw) & 0x3fff;
                    valueSw = RAIL_NEG_COEFF_OFFSET_WE | (valueSw << RAIL_NEG_COEFF_OFFSET_OFFSET);
                }
            }
            else {
                valueSw = (static_cast<unsigned int>(static_cast<int>(round(coeff * pow(2, 14)))));
                valueSw &= 0xffff;
                if(dataFunc == RAIL_POS_COEFF) // rail positive gain
                    valueSw = RAIL_POS_COEFF_GAIN_WE | (valueSw << RAIL_POS_COEFF_GAIN_OFFSET);
                else // rail negative gain
                    valueSw = RAIL_NEG_COEFF_GAIN_WE | (valueSw << RAIL_NEG_COEFF_GAIN_OFFSET);
            }
            //reg.write(dataFunc, valueSw);
            unsigned int valueHw(0);
            if(dataFunc == RAIL_POS_COEFF) {
                if(idx == 1) {
                    valueHw = reg.read(dataFunc) & RAIL_POS_COEFF_GAIN;
                    valueSw &= RAIL_POS_COEFF_GAIN;
                }
                else {
                    valueHw = reg.read(dataFunc) & RAIL_POS_COEFF_OFFSET;
                    valueSw &= RAIL_POS_COEFF_OFFSET;
                }
            }
            else {
                if(idx == 1) {
                    valueHw = reg.read(dataFunc) & RAIL_NEG_COEFF_GAIN;
                    valueSw &= RAIL_NEG_COEFF_GAIN;
                }
                else {
                    valueHw = reg.read(dataFunc) & RAIL_NEG_COEFF_OFFSET;
                    valueSw &= RAIL_NEG_COEFF_OFFSET;
                }
            }
            if (valueSw == valueHw) status |= Core::InstrCal::CheckPassed;
            else status |= Core::InstrCal::CheckFailed;

            strSw << std::right << std::setw(indent2) << std::setprecision(4) << coeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueSw << std::dec << std::setfill(' ');
            if (valueSw != valueHw)
            {
                strHw << std::right << std::setw(indent4) << "*0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueHw << std::dec << std::setfill(' ');
                rsrcNameHw.str("");
                rsrcNameHw << "*Slot" << slot << ".Ch_" << chan << "_H ";
            }
            else strHw << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueHw << std::dec << std::setfill(' ');
        }
        str  << std::left << std::setw(indent1) << rsrcNameSw.str() << strSw.str() << std::endl << std::left << std::setw(indent1) << rsrcNameHw.str() << strHw.str() << std::endl;
        status |= Core::InstrCal::CheckFull; // Since all cal values for all ranges are checked, this function will always return CheckFull
        return static_cast<Core::InstrCal::CheckStatus> (status);
    }
    
    Core::InstrCal::CheckStatus validateC4CalPerCh(std::ostream &str, int slot, int chan, int range, Core::Register & reg, Core::CalData::Element const &element, unsigned int addrPtr,
                                                    unsigned int addrFunc, unsigned int dataFunc,  unsigned int mask, unsigned int lsbIdx, double const lsb[], unsigned int coeffIdx)
    {
        std::ostringstream rsrcNameSw, rsrcNameHw;
        std::ostringstream strSw, strHw;
        int status(Core::InstrCal::NullCheck);

        rsrcNameSw << "Slot" << slot << ".Ch_" << chan << "_S ";
        rsrcNameHw << "Slot" << slot << ".Ch_" << chan << "_H ";

        reg.write(addrFunc, addrPtr);//auto-incrment
        for (int rangeIdx = 0; rangeIdx < range; ++rangeIdx) {
            Core::CalData::Element const &dataElem(element[rangeIdx][chan]);
            for (unsigned idx(0); idx < coeffIdx; ++idx) {
                double const coeff(dataElem.getD(idx));
                unsigned int valueSw(0);
                if (idx == 1) { // for C1 or gain, it is an unsigned number
                    double gainLsb(c1Lsb);
                    if( addrPtr >= 172 && addrPtr <= 205)
                        gainLsb = c1LsbClamps;
                    valueSw = (static_cast<unsigned int const>(static_cast<int>(round(coeff/gainLsb))));
                    if(valueSw > mask)
                        valueSw = mask;
                    valueSw &= valueSw;
                }
                else { // for C0,C2,C3  it is a 2s-complement
                    if(idx == 0)
                        valueSw = (convertTwosComplement(coeff, lsb[lsbIdx + rangeIdx], mask));
                    else //C2_LSB = 1/2^34*C0_LSB    C3_LSB = 1/2^51*C0_LSB^2
                        valueSw = (convertTwosComplement(coeff, pow(c1Lsb, idx) * pow(lsb[lsbIdx + rangeIdx], idx-1), mask));
                    if(idx == 0 && (addrPtr == 0 || addrPtr == 24 || addrPtr == 52 || addrPtr == 96))
                        valueSw += 2;//C0 is needed to add 2.
                }
                unsigned int const valueHw(reg.read(dataFunc) & mask);
                if (valueSw == valueHw) status |= Core::InstrCal::CheckPassed;
                else status |= Core::InstrCal::CheckFailed;

                strSw << std::right << std::setw(indent2) << std::setprecision(4) << coeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueSw << std::dec << std::setfill(' ');
                if (valueSw != valueHw)
                {
                    strHw << std::right << std::setw(indent4) << "*0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueHw << std::dec << std::setfill(' ');
                    rsrcNameHw.str("");
                    rsrcNameHw << "*Slot" << slot << ".Ch_" << chan << "_H ";
                }
                else strHw << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueHw << std::dec << std::setfill(' ');
            }
        }
        str  << std::left << std::setw(indent1) << rsrcNameSw.str() << strSw.str() << std::endl << std::left << std::setw(indent1) << rsrcNameHw.str() << strHw.str() << std::endl;
        status |= Core::InstrCal::CheckFull; // Since all cal values for all ranges are checked, this function will always return CheckFull
        return static_cast<Core::InstrCal::CheckStatus> (status);
    }
    
    Core::InstrCal::CheckStatus validateCmrrCalPerCh(std::ostream &str, int slot, int chan, int range, Core::Register & reg, Core::CalData::Element const &element, unsigned int addrPtr,
                                                    unsigned int addrFunc, unsigned int dataFunc,  unsigned int mask, unsigned int lsbIdx, double const lsb[])
    {
        std::ostringstream rsrcNameSw, rsrcNameHw;
        std::ostringstream strSw, strHw;
        int status(Core::InstrCal::NullCheck);

        rsrcNameSw << "Slot" << slot << ".Ch_" << chan << "_S ";
        rsrcNameHw << "Slot" << slot << ".Ch_" << chan << "_H ";

        reg.write(addrFunc, addrPtr);//auto-incrment
        for (int rangeIdx = 0; rangeIdx < range; ++rangeIdx) {
            Core::CalData::Element const &dataElem(element[rangeIdx][chan]);
            double const coeff(dataElem.getD(0));
            unsigned int valueSw(0);
            // for Cmrr  it is a 2s-complement
            //valueSw = (static_cast<unsigned int const>(round(coeff/c1Lsb)));
            //if(valueSw > mask)
            //    valueSw = mask;
            //valueSw &= valueSw;
            double newLsb = lsb[lsbIdx + rangeIdx];
            if((addrPtr == 80) || (addrPtr == 128)) //FI Cmrr L and MI CmrrL
                newLsb = lsb[lsbIdx + rangeIdx] / (m2P5VLsb * pow(2, 19));
            else if((addrPtr == 88) || (addrPtr == 136)) //FI Cmrr H and MI Cmrr H
                newLsb = lsb[lsbIdx + rangeIdx] / (m25VLsb * pow(2, 19));
            else if(addrPtr == 160)//MVD Cmrr L
                newLsb = lsb[lsbIdx + rangeIdx] / (m2P5VLsb* pow(2, 19));
            else if(addrPtr == 168)//MVD Cmrr H
                newLsb = lsb[lsbIdx + rangeIdx] / (m25VLsb * pow(2, 19));
            else if(addrPtr == 208)//ICLAMP Cmrr L
                newLsb = lsb[lsbIdx + rangeIdx] / (m2P5VLsb * pow(2, 17));
            else if(addrPtr == 216)//ICLAMP Cmrr H
                newLsb = lsb[lsbIdx + rangeIdx] / (m25VLsb * pow(2, 17));
            valueSw = convertTwosComplement(coeff, newLsb, mask);
            unsigned int const valueHw(reg.read(dataFunc) & mask);
            if (valueSw == valueHw) status |= Core::InstrCal::CheckPassed;
            else status |= Core::InstrCal::CheckFailed;

            strSw << std::right << std::setw(indent2) << std::setprecision(4) << coeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueSw << std::dec << std::setfill(' ');
            if (valueSw != valueHw)
            {
                strHw << std::right << std::setw(indent4) << "*0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueHw << std::dec << std::setfill(' ');
                rsrcNameHw.str("");
                rsrcNameHw << "*Slot" << slot << ".Ch_" << chan << "_H ";
            }
            else strHw << std::right << std::setw(indent4) << "0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueHw << std::dec << std::setfill(' ');
        }
        str  << std::left << std::setw(indent1) << rsrcNameSw.str() << strSw.str() << std::endl << std::left << std::setw(indent1) << rsrcNameHw.str() << strHw.str() << std::endl;
        status |= Core::InstrCal::CheckFull; // Since all cal values for all ranges are checked, this function will always return CheckFull
        return static_cast<Core::InstrCal::CheckStatus> (status);
    }
    
    class RailHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            RailHwAccess(char const *name, 
                        unsigned int range,
                        unsigned int funcAddr, 
                        unsigned int funcData,
                        unsigned int valAddr,
                        unsigned int valDataMask,
                        unsigned int valDataOffset,
                        unsigned int lsbIdx,
                        double const * lsb,
                        unsigned int coeffIdx) : 
            HwProgrammer(name), range(range), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
            valDataMask(valDataMask), valDataOffset(valDataOffset), lsbIdx(lsbIdx), lsb(lsb), coeffIdx(coeffIdx) {}
            virtual ~RailHwAccess() {}
            
            void writeDefaultsToHw(Core::HWContext &hwc)
            {
                Core::Register &reg(hwc.getRegister());
                
                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(RAIL_CSR, RAIL_CSR_BYPASS_WE | RAIL_CSR_BYPASS);
                }

                // Load the calfactors
                int bank = -1;
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    int chan = (rItr.getInstrRelativeId()/2);
                    if(bank == (chan/4))
                        continue;
                    if(funcData == RAIL_POS_COEFF || funcData == RAIL_NEG_COEFF) {
                        for(unsigned idx(0); idx < coeffIdx; ++idx) {
                            unsigned int value(0);
                            if(idx == 0) {
                                if(funcData == RAIL_POS_COEFF) { // rail positive offset
                                    value = (static_cast<unsigned int>(static_cast<int>(round(VI100RailDefault[idx] / fabs(RAIL_COR_POS_LSB)))));
																 
                                    value = (RAIL_POS_COEFF_OFFSET_RESET - value) & 0x3fff;
										
																							   
                                    value = RAIL_POS_COEFF_OFFSET_WE | (value << RAIL_POS_COEFF_OFFSET_OFFSET);
                                }
                                else { // rail negative offset
                                    value = (static_cast<unsigned int>(static_cast<int>(round(VI100RailDefault[idx] / fabs(RAIL_COR_NEG_LSB)))));
																 
                                    value = (RAIL_NEG_COEFF_OFFSET_RESET + value) & 0x3fff; 
										
																								
                                    value = RAIL_NEG_COEFF_OFFSET_WE | (value << RAIL_NEG_COEFF_OFFSET_OFFSET);
                                }
                            }
                            else {
                                value = (static_cast<unsigned int>(static_cast<int>(round(-1 * pow(2, 14)))));//rail gain default is -1
                                value &= 0xffff;
                                if(funcData == RAIL_POS_COEFF) // rail positive gain
                                    value = RAIL_POS_COEFF_GAIN_WE | (value << RAIL_POS_COEFF_GAIN_OFFSET);
                                else // rail negative gain
                                    value = RAIL_NEG_COEFF_GAIN_WE | (value << RAIL_NEG_COEFF_GAIN_OFFSET);
                            }
                            reg.write(funcData, value);
                            bank = chan/4;
                        }
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(RAIL_CSR, RAIL_CSR_BYPASS_WE);
                }

            }//writeDefaultToHw
            
            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                Core::Register &reg(hwc.getRegister());
                
                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(RAIL_CSR, RAIL_CSR_BYPASS_WE | RAIL_CSR_BYPASS);
                }

                int bank = -1;
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    int chan = (rItr.getInstrRelativeId()/2);
                    if(bank == (chan/4))
                        continue;
                    if(funcData == RAIL_POS_COEFF || funcData == RAIL_NEG_COEFF) {
                        Core::CalData::Element const &dataElem(element[chan/4]);
                        for(unsigned idx(0); idx < coeffIdx; ++idx) {
                            double const coeff(dataElem.getD(idx));
                            unsigned int value(0);
                            if(idx == 0) {
                                if(funcData == RAIL_POS_COEFF) { // rail positive offset
                                    value = (static_cast<unsigned int>(static_cast<int>(round(coeff / fabs(RAIL_COR_POS_LSB)))));
                                    //std::cout << "rail positive offset: " << coeff << std::endl;
                                    //std::cout << "rail positive offset: " << value << std::endl;
										
                                    value = (RAIL_POS_COEFF_OFFSET_RESET - value) & 0x3fff;
                                    value = RAIL_POS_COEFF_OFFSET_WE | (value << RAIL_POS_COEFF_OFFSET_OFFSET);
                                }
                                else { // rail negative offset
                                    value = (static_cast<unsigned int>(static_cast<int>(round(coeff / fabs(RAIL_COR_NEG_LSB)))));
                                    //std::cout << "rail negative offset: " << coeff << std::endl;
                                    //std::cout << "rail negative offset: " << value << std::endl;
										
                                    value = (RAIL_NEG_COEFF_OFFSET_RESET + value) & 0x3fff;
                                    value = RAIL_NEG_COEFF_OFFSET_WE | (value << RAIL_NEG_COEFF_OFFSET_OFFSET);
                                }
                            }
                            else {
                                value = (static_cast<unsigned int>(static_cast<int>(round(coeff * pow(2, 14)))));
                                value &= 0xffff;
                                if(funcData == RAIL_POS_COEFF) // rail positive gain
                                    value = RAIL_POS_COEFF_GAIN_WE | (value << RAIL_POS_COEFF_GAIN_OFFSET);
                                else // rail negative gain
                                    value = RAIL_NEG_COEFF_GAIN_WE | (value << RAIL_NEG_COEFF_GAIN_OFFSET);
                            }
                            //if(idx == 0) {
                            //    if(funcData == RAIL_POS_COEFF)
                            //        std::cout << "ch: " << chan << " pos rail offset: " << std::hex << value << std::endl;
                            //    else
                            //        std::cout << "ch: " << chan << " neg rail offset: " << std::hex << value << std::endl;
                            //}
                            //else {
                            //    if(funcData == RAIL_POS_COEFF)
                            //        std::cout << "ch: " << chan << " pos rail gain: " << std::hex << value << std::endl;
                            //    else
                            //        std::cout << "ch: " << chan << " neg rail gain: " << std::hex << value << std::endl;
                            //}
                            reg.write(funcData, value);
                            bank = chan/4;
                        }
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(RAIL_CSR, RAIL_CSR_BYPASS_WE);
                }

            }//writeDataToHw
            
            Core::InstrCal::CheckStatus displayHwCal(std::ostream &str, bool checkFlags, Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                int status(Core::InstrCal::NullCheck);

                if (funcData == RAIL_POS_COEFF) displayRailCalHeader(str, "RAIL_POS_COEFF", MAX_RAIL_RANGES);
                else if (funcData == RAIL_NEG_COEFF) displayRailCalHeader(str, "RAIL_NEG_COEFF", MAX_RAIL_RANGES);
                
                int bank = -1;
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(rItr.getFirstResourceItem());
                    Core::HWContext::ResourcePusher pushit(hwc, chanRsrc);
                    Core::Register &reg(hwc.getRegister());
                    reg.setResource(chanRsrc);
                    int slot = rItr.getSlotId();
                    //int chan = rItr.getInstrRelativeId();
                    int chan = (rItr.getInstrRelativeId()/2);
                    if(bank == (chan/4))
                        continue;
                    if(rItr.getInstrRelativeId()%2 == 0)
                        status |= validateRailCalPerCh(str, slot, chan/4, range, reg, element, valAddr, funcAddr, funcData, valDataMask, lsbIdx, lsb, coeffIdx);
                    bank = chan/4;
                }
                
                if (funcData == RAIL_POS_COEFF) printLine(str, "                  ", " -----------------", coeffIdx*MAX_RAIL_RANGES);
                else if (funcData == RAIL_POS_COEFF) printLine(str, "                  ", " -----------------", coeffIdx*MAX_RAIL_RANGES);

                str << std::endl;
                if (!checkFlags) return Core::InstrCal::NoCheck;
                else return static_cast<Core::InstrCal::CheckStatus> (status);
            }
        private:
            unsigned int const range, funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset, lsbIdx, coeffIdx;
            double const * const lsb;
    };

    class DacHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            DacHwAccess(char const *name, 
                        unsigned int range,
                        unsigned int funcAddr, 
                        unsigned int funcData,
                        unsigned int valAddr,
                        unsigned int valDataMask,
                        unsigned int valDataOffset,
                        unsigned int lsbIdx,
                        double const * lsb,
                        unsigned int coeffIdx) : 
            HwProgrammer(name), range(range), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
            valDataMask(valDataMask), valDataOffset(valDataOffset), lsbIdx(lsbIdx), lsb(lsb), coeffIdx(coeffIdx) {}
            virtual ~DacHwAccess() {}
            
            void writeDefaultsToHw(Core::HWContext &hwc)
            {
                Core::Register &reg(hwc.getRegister());
                
                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
                }

                // Load the calfactors
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    reg.write(funcAddr, valAddr);//auto-incrment
                    
                    for(unsigned rngIdx(0); rngIdx < range; rngIdx++) {
                        for(unsigned idx(0); idx < coeffIdx; ++idx) {
                            //std::cout << "valAddr:" << valAddr << "lsb idx:" << lsb[lsbIdx + rngIdx] << " lsb range:" << lsbIdx << std::endl;
                            unsigned int value(0);
                            if(idx == 1) {
                                double gainLsb(c1Lsb);
                                if((valAddr >=172 && valAddr <= 205))
                                    gainLsb = c1LsbClamps;
                                value = (static_cast<unsigned int>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / gainLsb))));
                                if(value > valDataMask)
                                    value = valDataMask;
                                value &= valDataMask;
                            }
                            else
                            {
                                if(idx == 0)
                                    value = (convertTwosComplement(VI100C4CalCoeffDefault[idx], lsb[lsbIdx + rngIdx], valDataMask));
                                else //C2_LSB = 1/2^34*C0_LSB    C3_LSB = 1/2^51*C0_LSB^2
                                    value = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(lsb[lsbIdx + rngIdx], idx-1), valDataMask));
                                if(idx == 0 && (valAddr == 0 || valAddr == 24 || valAddr == 52 || valAddr == 96))
                                    value += 2;//C0 is needed to add 2.
                            }
                            //std::cout << "lsbIdx:" << lsbIdx << "rngIdx:" << rngIdx << "valAddr:" << valAddr << "value:" << value << std::endl;  
                            //if(idx == 1 &&  (valAddr == 176 || valAddr == 192 || valAddr == 172 || valAddr == 174))
                            //  value = 0x200;
                            reg.write(funcData, value);
                        }
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
                }

            }//writeDefaultToHw
            
            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                Core::Register &reg(hwc.getRegister());
                
                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
                }

                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    unsigned chan = (rItr.getInstrRelativeId()/2);
                    reg.write(funcAddr, valAddr);//auto-incrment
                    
                    for(unsigned rngIdx(0); rngIdx < range; rngIdx++) {
                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);
                        for(unsigned idx(0); idx < coeffIdx; ++idx) {
                            double const coeff(dataElem.getD(idx));
                            unsigned int value(0);
                            if(idx == 1) 
                            {
                                double gainLsb(c1Lsb);
                                if(valAddr >= 172 && valAddr <= 205)
                                    gainLsb = c1LsbClamps;
                                value = (static_cast<unsigned int>(static_cast<int>(round(coeff / gainLsb))));
                                if(value > valDataMask)
                                    value = valDataMask;
                                value &= valDataMask;
                            }
                            else
                            {
                                if(idx == 0)
                                    value = convertTwosComplement(coeff, lsb[lsbIdx + rngIdx], valDataMask);
                                else //C2_LSB = 1/2^34*C0_LSB    C3_LSB = 1/2^51*C0_LSB^2
                                    value = convertTwosComplement(coeff, pow(c1Lsb, idx) * pow(lsb[lsbIdx + rngIdx], idx-1), valDataMask);
                                if(idx == 0 && (valAddr == 0 || valAddr == 24 || valAddr == 52 || valAddr == 96))
                                    value += 2;//C0 is needed to add 2.
                            }
                            reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
               std::cout << "chan:" << chan << "[" << rngIdx << "][" << idx << "]="
                << "(" << VI100C4CalCoeffDefault[idx] << "/lsb=" << lsb[lsbIdx + rngIdx]
                << ")=0x" << std::hex << value
                << std::dec << "  Value:" << value<< std::endl;
#endif
                        }
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
                }

            }//writeDataToHw
            
            void writeDefaultCalFactorToHw(Core::Register &reg, Core::CalData::Element const &calfactor, unsigned rngIdx)
            {
                // Bypass the cal when loading calfactors
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
                reg.write(funcAddr, valAddr+rngIdx*coeffIdx);//auto-incrment

                for(unsigned idx(0); idx < coeffIdx; ++idx) {
                    unsigned int value(0);
                    if(idx == 1) 
                    {
                        double gainLsb(c1Lsb);
                        if(valAddr >= 172 && valAddr <= 205)
                            gainLsb = c1LsbClamps;
                        value = (static_cast<unsigned int>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / gainLsb))));
                        if(value > valDataMask)
                            value = valDataMask;
                        value &= valDataMask;
                    }
                    else
                    {
                        if(idx == 0)
                            value = convertTwosComplement(VI100C4CalCoeffDefault[idx], lsb[lsbIdx + rngIdx], valDataMask);
                        else //C2_LSB = 1/2^34*C0_LSB    C3_LSB = 1/2^51*C0_LSB^2
                            value = convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(lsb[lsbIdx + rngIdx], idx-1), valDataMask);
                        if(idx == 0 && (valAddr == 0 || valAddr == 24 || valAddr == 52 || valAddr == 96))
                            value += 2;//C0 is needed to add 2.
                    }
                    reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
                    std::cout << "writeDefaultCalFactorToHw(): " << "[rng:" << rngIdx << "][idx:" << idx << "]="
                        << "(" << VI100C4CalCoeffDefault[idx] << "/lsb=" << lsb[lsbIdx + rngIdx]
                        << ")=0x" << std::hex << value
                        << std::dec << "  coeff:" << VI100C4CalCoeffDefault[idx] << std::endl;
#endif
                }

                // Disable the CAL_BYPASS after loading calfactors
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
            } //writeDefaultCalFactorToHw
            
            void writeCalFactorToHw(Core::Register &reg, Core::CalData::Element const &calfactor, unsigned rngIdx)
            {
                // Bypass the cal when loading calfactors
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
                reg.write(funcAddr, valAddr+rngIdx*coeffIdx);//auto-incrment

                for(unsigned idx(0); idx < coeffIdx; ++idx) {
                    double const coeff(calfactor.getD(idx));
                    unsigned int value(0);
                    if(idx == 1) 
                    {
                        double gainLsb(c1Lsb);
                        if(valAddr >= 172 && valAddr <= 205)
                            gainLsb = c1LsbClamps;
                        value = (static_cast<unsigned int>(static_cast<int>(round(coeff / gainLsb))));
                        if(value > valDataMask)
                            value = valDataMask;
                        value &= valDataMask;
                    }
                    else
                    {
                        if(idx == 0)
                            value = convertTwosComplement(coeff, lsb[lsbIdx + rngIdx], valDataMask);
                        else //C2_LSB = 1/2^34*C0_LSB    C3_LSB = 1/2^51*C0_LSB^2
                            value = convertTwosComplement(coeff, pow(c1Lsb, idx) * pow(lsb[lsbIdx + rngIdx], idx-1), valDataMask);
                        if(idx == 0 && (valAddr == 0 || valAddr == 24 || valAddr == 52 || valAddr == 96))
                            value += 2;//C0 is needed to add 2.
                    }
                    reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
                    std::cout << "writeCalFactorToHw(): [rng:" << rngIdx << "][idx" << idx << "]="
                        << "(" << VI100C4CalCoeffDefault[idx] << "/lsb=" << lsb[lsbIdx + rngIdx]
                        << ")=0x" << std::hex << value
                        << std::dec << "  coeff:" << coeff <<  std::endl;
#endif
                }

                // Disable the CAL_BYPASS after loading calfactors
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
            } //writeCalFactorToHw
            
            Core::InstrCal::CheckStatus displayHwCal(std::ostream &str, bool checkFlags, Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                int status(Core::InstrCal::NullCheck);
                if (funcData == COEFF_CAL) 
                {
                    if (valAddr == 0) displayC4CalHeader(str, "COEFF_CAL FV", MAX_FV_RANGES);
                    else if (valAddr == 52) displayC4CalHeader(str, "COEFF_CAL FI", MAX_FI_RANGES);
                    else if (valAddr == 172) displayC4CalHeader(str, "COEFF_CAL VCLAMP H" , MAX_VCLAMP_RANGES);
                    else if (valAddr == 174) displayC4CalHeader(str, "COEFF_CAL VCLAMP L" , MAX_VCLAMP_RANGES);
                    else if (valAddr == 176) displayC4CalHeader(str, "COEFF_CAL ICLAMP SRC" , MAX_ICLAMP_RANGES);
                    else if (valAddr == 192) displayC4CalHeader(str, "COEFF_CAL ICLAMP SNK" , MAX_ICLAMP_RANGES);
                }
                
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(rItr.getFirstResourceItem());
                    Core::HWContext::ResourcePusher pushit(hwc, chanRsrc);
                    Core::Register &reg(hwc.getRegister());
                    reg.setResource(chanRsrc);
                    int slot = rItr.getSlotId();
                    //int chan = rItr.getInstrRelativeId();
                    int chan = (rItr.getInstrRelativeId()/2);
                    if(rItr.getInstrRelativeId()%2 == 0)
                        status |= validateC4CalPerCh(str, slot, chan, range, reg, element, valAddr, funcAddr, funcData, valDataMask, lsbIdx, lsb, coeffIdx);
                }
                
                if (valAddr == 0) printLine(str, "                  ", " -----------------", coeffIdx*MAX_FV_RANGES);
                else if (valAddr == 52) printLine(str, "                  ", " -----------------", coeffIdx*MAX_FI_RANGES);
                else if (valAddr == 172) printLine(str, "                  ", " -----------------", coeffIdx*MAX_VCLAMP_RANGES);
                else if (valAddr == 174) printLine(str, "                  ", " -----------------", coeffIdx*MAX_VCLAMP_RANGES);
                else if (valAddr == 176) printLine(str, "                  ", " -----------------", coeffIdx*MAX_ICLAMP_RANGES);
                else if (valAddr == 192) printLine(str, "                  ", " -----------------", coeffIdx*MAX_ICLAMP_RANGES);

                str << std::endl;
                if (!checkFlags) return Core::InstrCal::NoCheck;
                else return static_cast<Core::InstrCal::CheckStatus> (status);
            }
        private:
            unsigned int const range, funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset, lsbIdx, coeffIdx;
            double const * const lsb;
    };

    class AdcHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            AdcHwAccess(char const *name, 
                        unsigned int range,
                        unsigned int funcAddr, 
                        unsigned int funcData,
                        unsigned int valAddr,
                        unsigned int valDataMask,
                        unsigned int valDataOffset,
                        unsigned int lsbIdx,
                        double const * lsb,
                        unsigned int coeffIdx) : 
            HwProgrammer(name), range(range), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
            valDataMask(valDataMask), valDataOffset(valDataOffset), lsbIdx(lsbIdx), lsb(lsb), coeffIdx(coeffIdx) {}
            virtual ~AdcHwAccess() {}
            
            void writeDefaultsToHw(Core::HWContext &hwc)
            {
                Core::Register &reg(hwc.getRegister());
                
                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
                }

                // Load the calfactors
                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    reg.write(funcAddr, valAddr);//auto-incrment
                    
                    for(unsigned rngIdx(0); rngIdx < range; rngIdx++) {
                        for(unsigned idx(0); idx < coeffIdx; ++idx) {
                            //std::cout << "valAddr:" << valAddr << "lsb idx:" << lsb[lsbIdx + rngIdx] << " lsb range:" << lsbIdx << std::endl;
                            unsigned int value(0);
                            if(idx == 1) {
                                double gainLsb(c1Lsb);
                                if((valAddr >=172 && valAddr <= 205))
                                    gainLsb = c1LsbClamps;
                                value = (static_cast<unsigned int>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / gainLsb))));
                                if(value > valDataMask)
                                    value = valDataMask;
                                value &= valDataMask;
                            }
                            else
                            {
                                if(idx == 0)
                                    value = (convertTwosComplement(VI100C4CalCoeffDefault[idx], lsb[lsbIdx + rngIdx], valDataMask));
                                else //C2_LSB = 1/2^34*C0_LSB    C3_LSB = 1/2^51*C0_LSB^2
                                    value = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(lsb[lsbIdx + rngIdx], idx-1), valDataMask));
                                if(idx == 0 && (valAddr == 0 || valAddr == 24 || valAddr == 52 || valAddr == 96))
                                    value += 2;//C0 is needed to add 2.
                            }
                            //std::cout << "lsbIdx:" << lsbIdx << "rngIdx:" << rngIdx << "valAddr:" << valAddr << "value:" << value << std::endl;  
                            //if(idx == 1 &&  (valAddr == 176 || valAddr == 192 || valAddr == 172 || valAddr == 174))
                            //  value = 0x200;
                            reg.write(funcData, value);
                        }
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
                }

            }//writeDefaultToHw
            
            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                Core::Register &reg(hwc.getRegister());
                
                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
                }

                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    unsigned chan = (rItr.getInstrRelativeId()/2);
                    reg.write(funcAddr, valAddr);//auto-incrment
                    
                    for(unsigned rngIdx(0); rngIdx < range; rngIdx++) {
                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);
                        for(unsigned idx(0); idx < coeffIdx; ++idx) {
                            double const coeff(dataElem.getD(idx));
                            unsigned int value(0);
                            if(idx == 1) 
                            {
                                double gainLsb(c1Lsb);
                                if(valAddr >= 172 && valAddr <= 205)
                                    gainLsb = c1LsbClamps;
                                value = (static_cast<unsigned int>(static_cast<int>(round(coeff / gainLsb))));
                                if(value > valDataMask)
                                    value = valDataMask;
                                value &= valDataMask;
                            }
                            else
                            {
                                if(idx == 0)
                                    value = convertTwosComplement(coeff, lsb[lsbIdx + rngIdx], valDataMask);
                                else //C2_LSB = 1/2^34*C0_LSB    C3_LSB = 1/2^51*C0_LSB^2
                                    value = convertTwosComplement(coeff, pow(c1Lsb, idx) * pow(lsb[lsbIdx + rngIdx], idx-1), valDataMask);
                                if(idx == 0 && (valAddr == 0 || valAddr == 24 || valAddr == 52 || valAddr == 96))
                                    value += 2;//C0 is needed to add 2.
                            }
                            reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
               std::cout << "chan:" << chan << "[" << rngIdx << "][" << idx << "]="
                << "(" << VI100C4CalCoeffDefault[idx] << "/lsb=" << lsb[lsbIdx + rngIdx]
                << ")=0x" << std::hex << value
                << std::dec << "  Value:" << value<< std::endl;
#endif
                        }
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
                }

            }//writeDataToHw
            
            Core::InstrCal::CheckStatus displayHwCal(std::ostream &str, bool checkFlags, Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                int status(Core::InstrCal::NullCheck);
                if (funcData == COEFF_CAL) 
                {
                    if (valAddr == 24) displayC4CalHeader(str, "COEFF_CAL MV", MAX_MV_RANGES);
                    else if (valAddr == 96) displayC4CalHeader(str, "COEFF_CAL MI", MAX_MI_RANGES);
                    else if (valAddr == 144) displayC4CalHeader(str, "COEFF_CAL DIFF MV", MAX_DIFFMV_RANGES);
                }
                
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(rItr.getFirstResourceItem());
                    Core::HWContext::ResourcePusher pushit(hwc, chanRsrc);
                    Core::Register &reg(hwc.getRegister());
                    reg.setResource(chanRsrc);
                    int slot = rItr.getSlotId();
                    //int chan = rItr.getInstrRelativeId();
                    int chan = (rItr.getInstrRelativeId()/2);
                    if(rItr.getInstrRelativeId()%2 == 0)
                        status |= validateC4CalPerCh(str, slot, chan, range, reg, element, valAddr, funcAddr, funcData, valDataMask, lsbIdx, lsb, coeffIdx);
                }
                
                if (valAddr == 24) printLine(str, "                  ", " -----------------", coeffIdx*MAX_MV_RANGES);
                else if (valAddr == 96) printLine(str, "                  ", " -----------------", coeffIdx*MAX_MI_RANGES);
                else if (valAddr == 144) printLine(str, "                  ", " -----------------", coeffIdx*MAX_DIFFMV_RANGES);

                str << std::endl;
                if (!checkFlags) return Core::InstrCal::NoCheck;
                else return static_cast<Core::InstrCal::CheckStatus> (status);
            }
        private:
            unsigned int const range, funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset, lsbIdx, coeffIdx;
            double const * const lsb;
    };
    
    class CmrrHwAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            CmrrHwAccess(char const *name, 
                        unsigned int range,
                        unsigned int funcAddr, 
                        unsigned int funcData,
                        unsigned int valAddr,
                        unsigned int valDataMask,
                        unsigned int valDataOffset,
                        unsigned int lsbIdx,
                        double const * lsb) :
            HwProgrammer(name), range(range), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
            valDataMask(valDataMask), valDataOffset(valDataOffset), lsbIdx(lsbIdx), lsb(lsb) {}
            virtual ~CmrrHwAccess() {}
            
            void writeDefaultsToHw(Core::HWContext &hwc)
            {
                Core::Register &reg(hwc.getRegister());

                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
                }

                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    reg.write(funcAddr, valAddr);//auto-incrment
                    
                    for(unsigned rngIdx(0); rngIdx < range; rngIdx++) {
                        double newLsb = lsb[lsbIdx + rngIdx];
                        if((valAddr == 80) || (valAddr == 128))
                            newLsb = lsb[lsbIdx + rngIdx] / (m2P5VLsb * pow(2, 19));
                        else if((valAddr == 88) || (valAddr == 136))
                            newLsb = lsb[lsbIdx + rngIdx] / (m25VLsb * pow(2, 19));
                        else if(valAddr == 160)
                            newLsb = lsb[lsbIdx + rngIdx] / (m2P5VLsb * pow(2, 19));
                        else if(valAddr == 168)
                            newLsb = lsb[lsbIdx + rngIdx] / (m25VLsb * pow(2, 19));
                        else if(valAddr == 208)
                            newLsb = lsb[lsbIdx + rngIdx] / (m2P5VLsb * pow(2, 17));
                        else if(valAddr == 216)
                            newLsb = lsb[lsbIdx + rngIdx] / (m25VLsb * pow(2, 17));
                        //unsigned int value(static_cast<unsigned int>(round(VI100CmrrCalCoeffDefault[0] / c1Lsb)));
                        unsigned int const value(convertTwosComplement(VI100CmrrCalCoeffDefault[0], newLsb, valDataMask));
                        //if(value > valDataMask)
                        //    value = valDataMask;
                        //value &= valDataMask;
                        reg.write(funcData, value);
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
                }

            }//writeDefaultToHw
            
            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                Core::Register &reg(hwc.getRegister());

                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | FCM_CSR_CAL_BYPASS);
                }

                for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    reg.setResource(rItr.getFirstResourceItem());
                    unsigned chan = (rItr.getInstrRelativeId()/2);
                    reg.write(funcAddr, valAddr);//auto-incrment
                    
                    for(unsigned rngIdx(0); rngIdx < range; rngIdx++) {
                        double newLsb = lsb[lsbIdx + rngIdx];
                        if((valAddr == 80) || (valAddr == 128))
                            newLsb = lsb[lsbIdx + rngIdx] / (m2P5VLsb * pow(2, 19));
                        else if((valAddr == 88) || (valAddr == 136))
                            newLsb = lsb[lsbIdx + rngIdx] / (m25VLsb * pow(2, 19));
                        else if(valAddr == 160)
                            newLsb = lsb[lsbIdx + rngIdx] / (m2P5VLsb * pow(2, 19));
                        else if(valAddr == 168)
                            newLsb = lsb[lsbIdx + rngIdx] / (m25VLsb * pow(2, 19));
                        else if(valAddr == 208)
                            newLsb = lsb[lsbIdx + rngIdx] / (m2P5VLsb * pow(2, 17));
                        else if(valAddr == 216)
                            newLsb = lsb[lsbIdx + rngIdx] / (m25VLsb * pow(2, 17));

                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);
                        double const coeff(dataElem.getD(0));
                        unsigned int value(convertTwosComplement(coeff, newLsb, valDataMask));
                        //unsigned int value(static_cast<unsigned int>(round(coeff / c1Lsb)));
                        //if(value > valDataMask)
                        //    value = valDataMask;
                        //value &= valDataMask;
                        reg.write(funcData, value);
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE);
                }

            }//writeDataToHw
            
            Core::InstrCal::CheckStatus displayHwCal(std::ostream &str, bool checkFlags, Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                int status(Core::InstrCal::NullCheck);
                if (funcData == COEFF_CAL) 
                {
                    if (valAddr == 80) displayCmrrCalHeader(str, "COEFF_CAL FI CMRR L", MAX_FICMRR_RANGES);
                    else if (valAddr == 88) displayCmrrCalHeader(str, "COEFF_CAL FI CMRR H", MAX_FICMRR_RANGES);
                    else if (valAddr == 128) displayCmrrCalHeader(str, "COEFF_CAL MI CMRR L", MAX_MICMRR_RANGES);
                    else if (valAddr == 136) displayCmrrCalHeader(str, "COEFF_CAL MI CMRR H", MAX_MICMRR_RANGES);
                    else if (valAddr == 160) displayCmrrCalHeader(str, "COEFF_CAL DIFF MV CMRR L", MAX_DIFFMVCMRR_RANGES);
                    else if (valAddr == 168) displayCmrrCalHeader(str, "COEFF_CAL DIFF MV CMRR H", MAX_DIFFMVCMRR_RANGES);
                    else if (valAddr == 208) displayCmrrCalHeader(str, "COEFF_CAL ICLAMP CMRR L", MAX_ICLAMPCMRR_RANGES);
                    else if (valAddr == 216) displayCmrrCalHeader(str, "COEFF_CAL ICLAMP CMRR H", MAX_ICLAMPCMRR_RANGES);
                }
                
                for (Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
                    Core::Resource const &chanRsrc(rItr.getFirstResourceItem());
                    Core::HWContext::ResourcePusher pushit(hwc, chanRsrc);
                    Core::Register &reg(hwc.getRegister());
                    reg.setResource(chanRsrc);
                    int slot = rItr.getSlotId();
                    //int chan = rItr.getInstrRelativeId();
                    int chan = (rItr.getInstrRelativeId()/2);
                    if(rItr.getInstrRelativeId()%2 == 0)
                        status |= validateCmrrCalPerCh(str, slot, chan, range, reg, element, valAddr, funcAddr, funcData, valDataMask, lsbIdx, lsb);                }
                if (valAddr == 80) printLine(str, "                  ", " -----------------", MAX_FICMRR_RANGES);
                else if (valAddr == 88) printLine(str, "                  ", " -----------------", MAX_FICMRR_RANGES);
                else if (valAddr == 128) printLine(str, "                  ", " -----------------", MAX_MICMRR_RANGES);
                else if (valAddr == 136) printLine(str, "                  ", " -----------------", MAX_MICMRR_RANGES);
                else if (valAddr == 160) printLine(str, "                  ", " -----------------", MAX_DIFFMVCMRR_RANGES);
                else if (valAddr == 168) printLine(str, "                  ", " -----------------", MAX_DIFFMVCMRR_RANGES);
                else if (valAddr == 208) printLine(str, "                  ", " -----------------", MAX_ICLAMPCMRR_RANGES);
                else if (valAddr == 216) printLine(str, "                  ", " -----------------", MAX_ICLAMPCMRR_RANGES);

                str << std::endl;
                if (!checkFlags) return Core::InstrCal::NoCheck;
                else return static_cast<Core::InstrCal::CheckStatus> (status);
            }
        private:
            unsigned int const range, funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset, lsbIdx;
            double const * const lsb;
    };

//                                                name                 range              func_addr   func_data    valAddr PTR    valDataMask          valDataOffset      lsbIdx           lsb
//                                      ------------------------   -------------         -----------  ---------    -----------  ---------------   ----------------------- ------ -------------------------
    DacHwAccess  VI100FVHwProgr          ("COEFF_CAL_P, COEFF_CAL", MAX_FV_RANGES         , COEFF_CAL_P, COEFF_CAL,      00    , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,    0, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_MAX);
    AdcHwAccess  VI100MVHwProgr          ("COEFF_CAL_P, COEFF_CAL", MAX_MV_RANGES         , COEFF_CAL_P, COEFF_CAL,      24    , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   13, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_MAX);
    DacHwAccess  VI100FIHwProgr          ("COEFF_CAL_P, COEFF_CAL", MAX_FI_RANGES         , COEFF_CAL_P, COEFF_CAL,      52    , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,    6, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_MAX);
    CmrrHwAccess VI100FICMRLHwProgr      ("COEFF_CAL_P, COEFF_CAL", MAX_FICMRR_RANGES     , COEFF_CAL_P, COEFF_CAL,      80    , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,    6, COEFF_CAL_CALDAT_LSB_arr);
    CmrrHwAccess VI100FICMRHHwProgr      ("COEFF_CAL_P, COEFF_CAL", MAX_FICMRR_RANGES     , COEFF_CAL_P, COEFF_CAL,      88    , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,    6, COEFF_CAL_CALDAT_LSB_arr);
    AdcHwAccess  VI100MIHwProgr          ("COEFF_CAL_P, COEFF_CAL", MAX_MI_RANGES         , COEFF_CAL_P, COEFF_CAL,      96    , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   23, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_MAX);
    CmrrHwAccess VI100MICMRRLHwProgr     ("COEFF_CAL_P, COEFF_CAL", MAX_MICMRR_RANGES     , COEFF_CAL_P, COEFF_CAL,      128   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   23, COEFF_CAL_CALDAT_LSB_arr);
    CmrrHwAccess VI100MICMRRHHwProgr     ("COEFF_CAL_P, COEFF_CAL", MAX_MICMRR_RANGES     , COEFF_CAL_P, COEFF_CAL,      136   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   23, COEFF_CAL_CALDAT_LSB_arr);
    AdcHwAccess  VI100DIFFMVHwProgr      ("COEFF_CAL_P, COEFF_CAL", MAX_DIFFMV_RANGES     , COEFF_CAL_P, COEFF_CAL,      144   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   20, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_MAX);
    CmrrHwAccess VI100DIFFMVCMRRLHwProgr ("COEFF_CAL_P, COEFF_CAL", MAX_DIFFMVCMRR_RANGES , COEFF_CAL_P, COEFF_CAL,      160   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   20, COEFF_CAL_CALDAT_LSB_arr);
    CmrrHwAccess VI100DIFFMVCMRRHHwProgr ("COEFF_CAL_P, COEFF_CAL", MAX_DIFFMVCMRR_RANGES , COEFF_CAL_P, COEFF_CAL,      168   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   20, COEFF_CAL_CALDAT_LSB_arr);
    DacHwAccess  VI100VCLAMPHHwProgr     ("COEFF_CAL_P, COEFF_CAL", MAX_VCLAMP_RANGES     , COEFF_CAL_P, COEFF_CAL,      172   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   30, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_GO_MAX);
    DacHwAccess  VI100VCLAMPLHwProgr     ("COEFF_CAL_P, COEFF_CAL", MAX_VCLAMP_RANGES     , COEFF_CAL_P, COEFF_CAL,      174   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   30, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_GO_MAX);
    DacHwAccess  VI100ICLAMPSRCHwProgr   ("COEFF_CAL_P, COEFF_CAL", MAX_ICLAMP_RANGES     , COEFF_CAL_P, COEFF_CAL,      176   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   31, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_GO_MAX);
    DacHwAccess  VI100ICLAMPSNKHwProgr   ("COEFF_CAL_P, COEFF_CAL", MAX_ICLAMP_RANGES     , COEFF_CAL_P, COEFF_CAL,      192   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   31, COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_GO_MAX);
    CmrrHwAccess VI100ICLAMPCMRLHwProgr  ("COEFF_CAL_P, COEFF_CAL", MAX_ICLAMPCMRR_RANGES , COEFF_CAL_P, COEFF_CAL,      208   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   31, COEFF_CAL_CALDAT_LSB_arr);
    CmrrHwAccess VI100ICLAMPCMRHHwProgr  ("COEFF_CAL_P, COEFF_CAL", MAX_ICLAMPCMRR_RANGES , COEFF_CAL_P, COEFF_CAL,      216   , COEFF_CAL_CALDAT, COEFF_CAL_CALDAT_OFFSET,   31, COEFF_CAL_CALDAT_LSB_arr);
    RailHwAccess VI100RAILPOSHwProgr     ("RAIL_POS_COEFF"        , MAX_RAIL_RANGES       , 0,      RAIL_POS_COEFF,      00    ,                0,                       0,    0,        &RAIL_REF_POS_LSB, Core::InstrCal::COEFF_GO_MAX);
    RailHwAccess VI100RAILNEGHwProgr     ("RAIL_NEG_COEFF"        , MAX_RAIL_RANGES       , 0,      RAIL_NEG_COEFF,      00    ,                0,                       0,    0,        &RAIL_REF_NEG_LSB, Core::InstrCal::COEFF_GO_MAX);
}

// singleton instantiation method for system cal
VI100CalData &VI100CalData::reference(Core::InstrumentInfo const &info, int calMode, bool isForceReload)
{
    if (calMode == FACTORY_CAL) // Factory Cal is not supported
        COSMOS_THROW(Cosmos::RuntimeError, "VI100CalData::reference() error", "FACTORY_CAL is not supported for VI100 Instruments");
    
    std::lock_guard<std::recursive_mutex> lock(mtx());
    VI100CalData *mycal(dynamic_cast<VI100CalData *>(findCalTable(info.getSlotId())));
    bool changed(true);
    if (!mycal)
      mycal = new VI100CalData(info);
    else {
      if (PREVIOUS_CALMODE == calMode)
        calMode = mycal->getCalMode();
      changed = (mycal->getCalMode() != calMode);
    }

    if (changed || isForceReload) { // <Re>load cal to enter selected calMode.
      mycal->load(calMode); // Read and fill calData structure.
#ifdef CHARACTERIZER_DEBUG
    std::cout<<std::endl;
    mycal->displayInfo(std::cout);
    std::cout<<std::endl;
#endif
    }
    return *mycal;
}

// singleton instantiation method for focus cal
VI100CalData *VI100CalData::referenceFocusCal(const std::string &context, Core::InstrumentInfo const &info)
{
    std::lock_guard<std::recursive_mutex> lock(fcalMtx());
    VI100CalData *mycal(dynamic_cast<VI100CalData *>(findFocusCalTable(info.getSlotId(),context)));
    if (!mycal){
      mycal = new VI100CalData(context,info);
      mycal->load(FIELD_CAL); // Read and fill calData structure with system cal
    }
#ifdef CHARACTERIZER_DEBUG
    std::cout<<std::endl;
    mycal->displayInfo(std::cout);
    std::cout<<std::endl;
#endif
    return mycal;
}


double VI100CalData::getCalDataRevision() const
{
    return calDataRevision;
}

VI100CalData::VI100CalData(Core::InstrumentInfo const &iInfo):
    InstrCal(iInfo),
    adc(branchList()),
    dac(branchList()),
    rail(branchList()),
    resistor(branchList()),
    meter(branchList()),
    temperature(branchList())
{
    finalizeConstruction();
}
VI100CalData::VI100CalData(const std::string& context, Core::InstrumentInfo const &iInfo):
    InstrCal(context, iInfo),
    adc(branchList()),
    dac(branchList()),
    rail(branchList()),
    resistor(branchList()),
    meter(branchList()),
    temperature(branchList())
{
    finalizeConstruction();
}

VI100CalData::~VI100CalData()
{
}

VI100CalData::Adc::Adc(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Branch(parent, "Adc"),
    
    mi          (branchList(), "MI",          C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerIrange, MAX_MI_RANGES,         VI100MIHwProgr,          miRangeNames),
    miCmrrL     (branchList(), "MICMRRL",     CmrrCalCoeffDefault, aFmtPerPin, maxChannels, aFmtPerIrange, MAX_MICMRR_RANGES,     VI100MICMRRLHwProgr,     miCmrrRangeNames),
    miCmrrH     (branchList(), "MICMRRH",     CmrrCalCoeffDefault, aFmtPerPin, maxChannels, aFmtPerIrange, MAX_MICMRR_RANGES,     VI100MICMRRHHwProgr,     miCmrrRangeNames),
    mv          (branchList(), "MV",          C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerVrange, MAX_MV_RANGES,         VI100MVHwProgr,          mvRangeNames),
    diffmv      (branchList(), "DIFFMV",      C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerVrange, MAX_DIFFMV_RANGES,     VI100DIFFMVHwProgr,      diffMvRangeNames),
    diffmvCmrrL (branchList(), "DIFFMVCMRRL", CmrrCalCoeffDefault, aFmtPerPin, maxChannels, aFmtPerVrange, MAX_DIFFMVCMRR_RANGES, VI100DIFFMVCMRRLHwProgr, diffMvCmrrRangeNames),
    diffmvCmrrH (branchList(), "DIFFMVCMRRH", CmrrCalCoeffDefault, aFmtPerPin, maxChannels, aFmtPerVrange, MAX_DIFFMVCMRR_RANGES, VI100DIFFMVCMRRHHwProgr, diffMvCmrrRangeNames),
    miCmrrSlope (branchList(), "MICMRRSLOPE", CmrrCalCoeffDefault, aFmtPerPin, maxChannels, aFmtPerVrange, MAX_MICMRR_RANGES,     Core::InstrCal::nullProgrammer(), miCmrrRangeNames)
             
{
}

VI100CalData::Dac::Dac(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Branch(parent, "Dac"),
    
    fi         (branchList(), "FI",        C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerIrange, MAX_FI_RANGES,     VI100FIHwProgr,        fiRangeNames),
    fiCmrrL    (branchList(), "FICMRRL",   CmrrCalCoeffDefault, aFmtPerPin, maxChannels, aFmtPerIrange, MAX_FICMRR_RANGES, VI100FICMRLHwProgr,    fiCmrrRangeNames),
    fiCmrrH    (branchList(), "FICMRRH",   CmrrCalCoeffDefault, aFmtPerPin, maxChannels, aFmtPerIrange, MAX_FICMRR_RANGES, VI100FICMRHHwProgr,    fiCmrrRangeNames),
    fv         (branchList(), "FV",        C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerVrange, MAX_FV_RANGES,     VI100FVHwProgr,        fvRangeNames),
    vClampH    (branchList(), "VCLAMPH",   C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerVrange, MAX_VCLAMP_RANGES, VI100VCLAMPHHwProgr,   vClampRangeNames),
    vClampL    (branchList(), "VCLAMPL",   C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerVrange, MAX_VCLAMP_RANGES, VI100VCLAMPLHwProgr,   vClampRangeNames),
    iClampSrc  (branchList(), "ICLAMPSRC", C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerIrange, MAX_ICLAMP_RANGES, VI100ICLAMPSRCHwProgr, iClampRangeNames),
    iClampSnk  (branchList(), "ICLAMPSNK", C4CalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerIrange, MAX_ICLAMP_RANGES, VI100ICLAMPSNKHwProgr, iClampRangeNames),
    iClampCmrrL(branchList(), "ICLAMPCMRRL", CmrrCalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerIrange, MAX_ICLAMPCMRR_RANGES, VI100ICLAMPCMRLHwProgr, iClampCmrrRangeNames),
    iClampCmrrH(branchList(), "ICLAMPCMRRH", CmrrCalCoeffDefault,   aFmtPerPin, maxChannels, aFmtPerIrange, MAX_ICLAMPCMRR_RANGES, VI100ICLAMPCMRHHwProgr, iClampCmrrRangeNames)
{
}

VI100CalData::Temperature::Temperature(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Branch(parent, "Temperature"),
    
    cpin     (branchList(), "CPIN",   TempDefault,   aFmtTemperatureType, MAX_CPINTEMPERATURE, aFmtTemperatureType, 1,   Core::InstrCal::nullProgrammer(),  cpinRangeNames),
    pa164    (branchList(), "PA164",  TempDefault,   aFmtPerPin,         MAX_PA164TEMPERATURE, aFmtTemperatureType, 1,   Core::InstrCal::nullProgrammer(), pa164RangeNames),
    fdac     (branchList(), "FDAC",   TempDefault,   aFmtPerBank,         MAX_FDACTEMPERATURE, aFmtTemperatureType, 1,   Core::InstrCal::nullProgrammer(),  fdacRangeNames),
    vic      (branchList(), "VIC",    TempDefault,   aFmtSegmentType,      MAX_VICTEMPERATURE, aFmtTemperatureType, 1,   Core::InstrCal::nullProgrammer(),   vicRangeNames)
             
{
}

VI100CalData::Rail::Rail(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Branch(parent, "Rail"),
    
    railPos    (branchList(), "RAILPOS", RailDefault, aFmtPerBank, railBanks, VI100RAILPOSHwProgr),
    railNeg    (branchList(), "RAILNEG", RailDefault, aFmtPerBank, railBanks, VI100RAILNEGHwProgr)
{
}

VI100CalData::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::DArray(parent, "Resistor", 0, aFmtPerResistor, MAX_RES, aFmtPerPin, 0, Core::InstrCal::nullProgrammer(), resistorNames)
{
}

Cosmos::ConstArrayOfDouble &VI100CalData::Resistor::getDefault(int idx) const
{
    static double array[2];
    for(int valIdx = 0; valIdx < 2; ++valIdx)
        array[valIdx] = ResistorDefault[idx];
    static Cosmos::ConstArrayOfDouble test(array, 2, false);
    
    return (test);
}

VI100CalData::Meter::Meter(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Double(parent, "Meter", 0, aFmtMeterType, 1, Core::InstrCal::nullProgrammer(), meterTypeNames)
{
}

const double &VI100CalData::Meter::getDefault(int idx) const
{
    return MeterTypeDefault;
}
    
