/****************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/

// PRISMBoardCalData.cpp
//
// The classes declared here provide access to the calibration data
// for one PRISM board through the Unison XML infrastructure

#include "prismBoardCalData.h"
#include "prismConfigSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include "prismChannelIter.h"
#include <iomanip>
#include <mutex>
#include <cmath>
#include <iostream>

using namespace LTXC;
using namespace LTXC::PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

//#define CHARACTERIZER_DEBUG
//#define CHARACTERIZER_DEBUG_2


namespace {
    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx()
    {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }

    // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
    double const calDataRevision(0.1);

    const Core::CalData::Attribute aFmtPerChan   (Core::InstrCal::getFormatAttrName(), "per channel");
    const Core::CalData::Attribute aFmtPerRange  (Core::InstrCal::getFormatAttrName(), "per Vrange");
    const Cosmos::PooledString digRangeNames("r2V, r1V, r400mV, r200mV");
    const Cosmos::PooledString srcRangeNames("r1V, r500mV, r100mV");
    const int MAX_SRC_RANGES = 3;
    const int MAX_DIG_RANGES = 4;
    double const CalDefault1 [Core::InstrCal::COEFF_GO_MAX] = {0.0, 1.0};
    Cosmos::ConstArrayOfDouble const CalDefault(CalDefault1, Core::InstrCal::COEFF_GO_MAX, false);
    const int gainLsb = 0;
    const int offsetLsb = 1;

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

    // The following functions are used to support the calDump() method in the HWProgrammer
    void printLine(std::ostream &str, std::string const & preStr, std::string const & perChanStr, int numOfChans)
    {
        str << preStr;
        for (int chanId(0); chanId < numOfChans; ++chanId)
            str << std::setw(indent3) << perChanStr;
        str << std::endl;
    }

    void displaySrcCalHeader(std::ostream &str, std::string const & regName)
    {
        str << std::left  << std::setw(indent1) << regName;
        str << std::right << std::setw(indent1) << "20dB Offset";
        str << std::setw(indent1) << "20dB Gain";
        str << std::setw(indent1) << "6dB Offset";
        str << std::setw(indent1) << "6dB Gain";
        str << std::setw(indent1) << "Bypass Offset";
        str << std::setw(indent1) << "Bypass Gain";
        str << std::endl;
        printLine(str, "                  ", " -----------------", 6);
    }

    void displayDigCalHeader(std::ostream &str, std::string const & regName, std::string const & connectType)
    {
        std::ostringstream range1xOff;
        std::ostringstream range1xGn;
        std::ostringstream range2xOff;
        std::ostringstream range2xGn;
        std::ostringstream range5xOff;
        std::ostringstream range5xGn;
        std::ostringstream range10xOff;
        std::ostringstream range10xGn;

        range1xOff << "1x " << connectType << " Offset";
        range1xGn  << "1x " << connectType << " Gain";
        range2xOff << "2x " << connectType << " Offset";
        range2xGn  << "2x " << connectType << " Gain";
        range5xOff << "5x " << connectType << " Offset";
        range5xGn  << "5x " << connectType << " Gain";
        range10xOff << "10x " << connectType << " Offset";
        range10xGn  << "10x " << connectType << " Gain";

        str << std::left  << std::setw(indent1) << regName << std::right;
        str << std::setw(indent1) << range1xOff.str();
        str << std::setw(indent1) << range1xGn.str();
        str << std::setw(indent1) << range2xOff.str();
        str << std::setw(indent1) << range2xGn.str();
        str << std::setw(indent1) << range5xOff.str();
        str << std::setw(indent1) << range5xGn.str();
        str << std::setw(indent1) << range10xOff.str();
        str << std::setw(indent1) << range10xGn.str();
        str << std::endl;
        printLine(str, "                  ", " -----------------", 8);
    }

    Core::InstrCal::CheckStatus validateDigCalPerCh(std::ostream &str, int slot, int chan, Core::Register & reg, Core::CalData::Element const &element, unsigned int addrPtr,
                                                    unsigned int addrFunc, unsigned int dataFunc,  unsigned int mask, double const lsb[])
    {
        std::ostringstream rsrcNameSw, rsrcNameHw;
        std::ostringstream strSw, strHw;
        int status(Core::InstrCal::NullCheck);

        rsrcNameSw << "Slot" << slot << ".Ch_" << chan << "_S ";
        rsrcNameHw << "Slot" << slot << ".Ch_" << chan << "_H ";

        reg.write(addrFunc, addrPtr);//auto-incrment
        for (int rangeIdx = 0; rangeIdx < MAX_DIG_RANGES; ++rangeIdx) {
            Core::CalData::Element const &dataElem(element[rangeIdx][chan]);
            for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) {
                double const coeff(dataElem.getD(idx));
                unsigned int valueSw(0);
                if (idx == 1) { // for C1 or gain, it is an unsigned number
                    valueSw = mask & (static_cast<unsigned int const>(round(coeff/lsb[gainLsb])));
                }
                else { // for C0  it is a 2s-complement
                    valueSw = convertTwosComplement(coeff, lsb[offsetLsb], mask);
                }
                unsigned int const valueHw(reg.read(dataFunc) & mask);
                if (valueSw == valueHw) status |= Core::InstrCal::CheckPassed;
                else status |= Core::InstrCal::CheckFailed;

                strSw << std::right << std::setw(indent2) << coeff << "=0x" << std::setfill('0') << std::setw(indent3) << std::hex << valueSw << std::dec << std::setfill(' ');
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

    Core::InstrCal::CheckStatus validateSrcCalPerCh(std::ostream &str, int slot, int chan, Core::Register & reg, Core::CalData::Element const &element, unsigned int addrPtr,
                                                    unsigned int addrFunc, unsigned int dataFunc,  unsigned int mask, double const lsb[])
    {
        std::ostringstream rsrcNameSw, rsrcNameHw;
        std::ostringstream strSw, strHw;
        int status(Core::InstrCal::NullCheck);

        rsrcNameSw << "Slot" << slot << ".Ch_" << chan << "_S ";
        rsrcNameHw << "Slot" << slot << ".Ch_" << chan << "_H ";

        reg.write(addrFunc, addrPtr);//auto-incrment
        for (int rangeIdx = MAX_SRC_RANGES-1; rangeIdx >= 0; --rangeIdx) {
            Core::CalData::Element const &dataElem(element[rangeIdx][chan]);
            for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) {
                double const coeff(dataElem.getD(idx));
                unsigned int valueSw(0);
                if (idx == 1) { // for C1 or gain, it is an unsigned number
                    valueSw = mask & (static_cast<unsigned int const>(round(coeff/lsb[gainLsb])));
                }
                else { // for C0  it is a 2s-complement
                    valueSw = convertTwosComplement(coeff, lsb[offsetLsb], mask);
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

    // The following class is to program the Dig hydrant cal registers with the data from
    // the cal data structure
    class DigPrismHWAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            DigPrismHWAccess(char const *name, unsigned int funcAddr, unsigned int funcData, unsigned int valAddr,
                             unsigned int valDataMask, unsigned int valDataOffset, double const lsb[]) :
                HwProgrammer(name), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
                valDataMask(valDataMask), valDataOffset(valDataOffset), lsb(lsb) {}
            virtual ~DigPrismHWAccess() {}

            void writeDefaultsToHw(Core::HWContext &hwc)
            {
#ifdef CHARACTERIZER_DEBUG
                std::cout << "DigPrismHWAccess::writeDefaultsToHw" << std::endl;
#endif
                Core::Register &reg(hwc.getRegister());
                unsigned int value;
                if (funcData == DIG_ADC_CAL)
                    value = CAL_CSR_DIG_ADC_CAL_DIS_WE | CAL_CSR_DIG_ADC_CAL_DIS;
                else // DIG_VCM_CAL
                    value = CAL_CSR_DIG_VCM_CAL_DIS_WE | CAL_CSR_DIG_VCM_CAL_DIS;

                for(DigChannelGroupIter digItr(hwc.getResource()); !digItr.atEnd(); ++digItr) {
                    reg.setResource(digItr.getFirstResourceItem());
                    reg.write(CAL_CSR, value); // Disable Cal per Channel
#ifdef CHARACTERIZER_DEBUG
                            std::cout << "  wr 0x" << std::hex << funcData << ", value: 0x" << regValue << std::dec << ", Pointer: "
                                      << reg.read(funcAddr) - 1 << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                      << ", CalDefault[" << std::setw(2) << (*itr) << "]" << std::endl;
#endif
                }
#ifdef CHARACTERIZER_DEBUG_2
                Core::Resource rsrc("PRISM_DSP");
                for (DigChannelGroupIter digItr(rsrc); !digItr.atEnd(); ++digItr)
                {
                    Core::Resource const &chanRsrc(digItr.getFirstResourceItem());
                    reg.setResource(chanRsrc);
                    std::cout << "rd: 0x" << std::hex << funcData << " Addr:" << valAddr << std::dec
                              << ", " << "Read[" << std::setw(2) << (digItr.getFirstResourceItem()) << "]:" << std::endl;
                    reg.write(funcAddr, valAddr);//auto-incrment
                    for (int rng = 0; rng < MAX_DIG_RANGES; rng++) {
                        for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) {
                            unsigned int const value(reg.read(funcData) & valDataMask);
                            std::cout << "Rng[" << rng << "][" << idx << "]=0x" << std::hex << value << std::dec << std::endl;
                        }
                    }
                }
#endif
            }

            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
            {
#ifdef CHARACTERIZER_DEBUG
                std::cout.precision(5);
                std::cout << " DigPrismHWAccess::writeDataToHw " << getName() << std::endl;
#endif
                Core::Register &reg(hwc.getRegister());
                for(DigChannelGroupIter digItr(hwc.getResource()); !digItr.atEnd(); ++digItr) {
                    reg.setResource(digItr.getFirstResourceItem());
                    Core::Register &reg(hwc.getRegister());
                    unsigned int enableBits;
                    if (funcData == DIG_ADC_CAL)
                        enableBits = CAL_CSR_DIG_ADC_CAL_DIS_WE;
                    else // DIG_VCM_CAL
                        enableBits = CAL_CSR_DIG_VCM_CAL_DIS_WE;
                    reg.write(funcAddr, valAddr);//auto-incrment
                    // loop through all 4 Ranges (1x,2x,5x,10x)
                    for (int rngIdx(0); rngIdx < MAX_DIG_RANGES; ++rngIdx) {
                        Core::CalData::Element const &dataElem(element[rngIdx][PrismConfigSupport::getDspRelChannelId(digItr.getFirstResourceItem())]);
                        for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // idx(0) = Off/ idx(1) = Gain
                            unsigned int value(0);
                            double const coeff(dataElem.getD(idx));
                            if (idx == 0) { // Register format for Offset is a 2s-complement number
                                value = convertTwosComplement(coeff, lsb[offsetLsb], valDataMask);
                            }
                            else // Gain is an unsigned number
                                value = valDataMask & (static_cast<unsigned int const>(round(coeff/lsb[gainLsb])));
                            reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
                            std::cout << "  wr 0x" << std::hex << funcData << ", value: 0x" << value << std::dec << ", Pointer: "
                                      << reg.read(funcAddr) - 1 << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                      << ", DigPrismHWAccess[" << std::setw(2) << (*digItr) << "]" << std::endl;
#endif
                        }
                    }
                    reg.write(CAL_CSR, enableBits); // Enable Cal per Channel
                }
#ifdef CHARACTERIZER_DEBUG_2
                Core::Resource rsrc("PRISM_DSP");
                for (DigChannelGroupIter digItr(rsrc); !digItr.atEnd(); ++digItr)
                {
                    Core::Resource const &chanRsrc(digItr.getFirstResourceItem());
                    reg.setResource(chanRsrc);
                    std::cout << "rd: 0x" << std::hex << funcData << " Addr:" << valAddr << std::dec
                              << ", " << "Read[" << std::setw(2) << (digItr.getFirstResourceItem()) << "]:" << std::endl;
                    reg.write(funcAddr, valAddr);//auto-incrment
                    for (int rng = 0; rng < MAX_DIG_RANGES; rng++) {
                        for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) {
                            unsigned int const value(reg.read(funcData) & valDataMask);
                            std::cout << "Rng[" << rng << "][" << idx << "]=0x" << std::hex << value << std::dec << std::endl;
                        }
                    }
                }
#endif
           }

            Core::InstrCal::CheckStatus displayHwCal(std::ostream &str,  bool checkFlags, Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                int status(Core::InstrCal::NullCheck);
                if (funcData == DIG_ADC_CAL)
                {
                    if (valAddr == 0x00) displayDigCalHeader(str, "DIG_ADC_CAL Hi-Z", "SE-");
                    else if (valAddr == 0x08) displayDigCalHeader(str, "DIG_ADC_CAL Term", "SE-");
                    else if (valAddr == 0x10) displayDigCalHeader(str, "DIG_ADC_CAL Hi-Z", "SE+");
                    else if (valAddr == 0x18) displayDigCalHeader(str, "DIG_ADC_CAL Term", "SE+");
                    else if (valAddr == 0x20) displayDigCalHeader(str, "DIG_ADC_CAL Hi-Z", "Diff");
                    else if (valAddr == 0x28) displayDigCalHeader(str, "DIG_ADC_CAL Term", "Diff");
                }
                else if (funcData == DIG_VCM_CAL)
                {
                    if (valAddr == 0x00) displayDigCalHeader(str, "DIG_VCM_CAL Hi-Z", "SE-");
                    else if (valAddr == 0x08) displayDigCalHeader(str, "DIG_VCM_CAL Term", "SE-");
                    else if (valAddr == 0x10) displayDigCalHeader(str, "DIG_VCM_CAL Hi-Z", "SE+");
                    else if (valAddr == 0x18) displayDigCalHeader(str, "DIG_VCM_CAL Term", "SE+");
                    else if (valAddr == 0x20) displayDigCalHeader(str, "DIG_VCM_CAL Hi-Z", "Diff");
                    else if (valAddr == 0x28) displayDigCalHeader(str, "DIG_VCM_CAL Term", "Diff");
                }

                for(DigChannelGroupIter digItr(hwc.getResource()); !digItr.atEnd(); ++digItr) {
                    Core::Resource const &chanRsrc(digItr.getFirstResourceItem());
                    Core::HWContext::ResourcePusher pushit(hwc, chanRsrc);
                    Core::Register &reg(hwc.getRegister());
                    reg.setResource(chanRsrc);
                    int slot = digItr.getSlotId();
                    int chan = PrismConfigSupport::getDspRelChannelId(digItr.getFirstResourceItem());
                    status |= validateDigCalPerCh(str, slot, chan, reg, element, valAddr, funcAddr, funcData, valDataMask, lsb);
                }

                printLine(str, "                  ", " -----------------", 8);
                str << std::endl;

                if (!checkFlags) return Core::InstrCal::NoCheck;
                else return static_cast<Core::InstrCal::CheckStatus> (status);
            }

        private:
            unsigned int const funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset;
            double const *const lsb;
    };


    // This class is to program the Source hydrant cal registers with the data from
    // the cal data structure
    class SrcPrismHWAccess : public Core::InstrCal::HwProgrammer
    {
        public:
            SrcPrismHWAccess(char const *name, unsigned int funcAddr, unsigned int funcData, unsigned int valAddr,
                             unsigned int valDataMask, unsigned int valDataOffset, double const lsb[]) :
                HwProgrammer(name), funcAddr(funcAddr), funcData(funcData), valAddr(valAddr),
                valDataMask(valDataMask), valDataOffset(valDataOffset), lsb(lsb) {}
            virtual ~SrcPrismHWAccess() {}

            void writeDefaultsToHw(Core::HWContext &hwc)
            {
#ifdef CHARACTERIZER_DEBUG
                std::cout << "SrcPrismHWAccess::writeDefaultsToHw" << std::endl;
#endif
                Core::Register &reg(hwc.getRegister());
                unsigned int value, regAddr;
                if (funcData == SRC_VOS_CAL) {
                    regAddr = CAL_CSR;
                    value = CAL_CSR_SRC_VOS_CAL_DIS_WE | CAL_CSR_SRC_VOS_CAL_DIS;
                }
                else if (funcData == SRC_VCM_CAL) {
                    regAddr = CAL_CSR;
                    value = CAL_CSR_SRC_VCM_CAL_DIS_WE | CAL_CSR_SRC_VCM_CAL_DIS;
                }
                else { // SRC_DDS_ASF_CAL
                    regAddr = SRC_CSR;
                    value = SRC_CSR_DDS_ASF_CAL_DIS_WE | SRC_CSR_DDS_ASF_CAL_DIS;
                }

                for (AwgChannelGroupIter awgItr(hwc.getResource()); !awgItr.atEnd(); ++awgItr) {
                    reg.setResource(awgItr.getFirstResourceItem());
                    reg.write(regAddr, value); // Disable Cal per Channel
#ifdef CHARACTERIZER_DEBUG
                            std::cout << "  wr 0x" << std::hex << funcData << ", value: 0x" << regValue << std::dec << ", Pointer: "
                                      << reg.read(funcAddr) - 1 << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                      << ", CalDefault[" << std::setw(2) << (*itr) << "]" << std::endl;
#endif
                }
#ifdef CHARACTERIZER_DEBUG_2
                Core::Resource rsrc("PRISM_DSP");
                for (AwgChannelGroupIter awgItr(rsrc); !awgItr.atEnd(); ++awgItr)
                {
                    Core::Resource const &chanRsrc(awgItr.getFirstResourceItem());
                    reg.setResource(chanRsrc);
                    std::cout << "rd: 0x" << std::hex << funcData << " Addr:" << valAddr << std::dec
                              << ", " << "Read[" << std::setw(2) << (awgItr.getFirstResourceItem()) << "]:" << std::endl;
                    reg.write(funcAddr, valAddr);//auto-incrment
                    for (int rng = MAX_SRC_RANGES-1; rng >= 0; --rng) {
                        for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) {
                            unsigned int const value(reg.read(funcData) & valDataMask);
                            std::cout << "Rng[" << rng << "][" << idx << "]=0x" << std::hex << value << std::dec << std::endl;
                        }
                    }
                }
#endif
            }

            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
            {
#ifdef CHARACTERIZER_DEBUG
                std::cout.precision(5);
                std::cout << " SrcPrismHWAccess::writeDataToHw " << getName() << std::endl;
#endif
                Core::Register &reg(hwc.getRegister());
                unsigned int enableBits, regAddr;
                if (funcData == SRC_VOS_CAL) {
                    regAddr = CAL_CSR;
                    enableBits = CAL_CSR_SRC_VOS_CAL_DIS_WE;
                }
                else if (funcData == SRC_VCM_CAL) {
                    regAddr = CAL_CSR;
                    enableBits = CAL_CSR_SRC_VCM_CAL_DIS_WE;
                }
                else { // SRC_DDS_ASF_CAL
                    regAddr = SRC_CSR;
                    enableBits = SRC_CSR_DDS_ASF_CAL_DIS_WE;
                }
                for (AwgChannelGroupIter awgItr(hwc.getResource()); !awgItr.atEnd(); ++awgItr) {
                    reg.setResource(awgItr.getFirstResourceItem());
                    reg.write(funcAddr, valAddr);//auto-incrment
                    // loop through all 3 Ranges (20dB, 6dB, Bypass)
                    for (int rngIdx(MAX_SRC_RANGES - 1); rngIdx >= 0; --rngIdx) {
                        Core::CalData::Element const &dataElem(element[rngIdx][PrismConfigSupport::getDspRelChannelId(awgItr.getFirstResourceItem())]);
                        for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // idx(0) = Off/ idx(1) = Gain
                            unsigned int value(0);
                            double const coeff(dataElem.getD(idx));
                            if (idx == 0) { // Register format for Offset is a 2s-complement number
                                value = convertTwosComplement(coeff, lsb[offsetLsb], valDataMask);
                            }
                            else // Gain is an unsigned number
                                value = valDataMask & (static_cast<unsigned int const>(round(coeff/lsb[gainLsb])));
                            reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
                        std::cout << "  wr 0x" << std::hex << funcData << ", value: 0x" << value << std::dec << ", Pointer: "
                                  << reg.read(funcAddr) - 1 << " Rng[" << rngIdx << "] Idx[" << idx << "]"
                                  << ", SrcPrismHWAccess[" << std::setw(2) << (*awgItr) << "]" << std::endl;
#endif
                        }
                    }
                    // Initialize addr 6 and 7 to default for SRC regs. Do not
                    // want to store these values in calfile
                    reg.write(funcAddr, 0x6);
                    reg.write(funcData, 0); // offset
                    reg.write(funcData, valDataMask & (static_cast<unsigned int const>(round(1.0/lsb[gainLsb])))); // gain
                    // Enable Cal per Channel
                    reg.write(regAddr, enableBits);
                }
#ifdef CHARACTERIZER_DEBUG_2
                Core::Resource rsrc("PRISM_DSP");
                for (AwgChannelGroupIter awgItr(rsrc); !awgItr.atEnd(); ++awgItr)
                {
                    Core::Resource const &chanRsrc(awgItr.getFirstResourceItem());
                    reg.setResource(chanRsrc);
                    std::cout << "rd: 0x" << std::hex << funcData << " Addr:" << valAddr << std::dec
                              << ", " << "Read[" << std::setw(2) << (awgItr.getFirstResourceItem()) << "]:" << std::endl;
                    reg.write(funcAddr, valAddr);//auto-incrment
                    for (int rng = MAX_SRC_RANGES-1; rng >= 0; --rng) {
                        for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) {
                            unsigned int const value(reg.read(funcData) & valDataMask);
                            std::cout << "Rng[" << rng << "][" << idx << "]=0x" << std::hex << value << std::dec << std::endl;
                        }
                    }
                }
#endif
            }

            Core::InstrCal::CheckStatus displayHwCal(std::ostream &str, bool checkFlags, Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                int status(Core::InstrCal::NullCheck);
                if (funcData == SRC_VCM_CAL) displaySrcCalHeader(str, "SRC_VCM_CAL");
                else if (funcData == SRC_VOS_CAL) displaySrcCalHeader(str, "SRC_VOS_CAL");
                else if (funcData == SRC_DDS_ASF_CAL) displaySrcCalHeader(str, "SRC_DDS_ASF_CAL");

                for (AwgChannelGroupIter awgItr(hwc.getResource()); !awgItr.atEnd(); ++awgItr) {
                    Core::Resource const &chanRsrc(awgItr.getFirstResourceItem());
                    Core::HWContext::ResourcePusher pushit(hwc, chanRsrc);
                    Core::Register &reg(hwc.getRegister());
                    reg.setResource(chanRsrc);
                    int slot = awgItr.getSlotId();
                    int chan = PrismConfigSupport::getDspRelChannelId(awgItr.getFirstResourceItem());
                    status |= validateSrcCalPerCh(str, slot, chan, reg, element, valAddr, funcAddr, funcData, valDataMask, lsb);
                }

                printLine(str, "                  ", " -----------------", 6);
                str << std::endl;
                if (!checkFlags) return Core::InstrCal::NoCheck;
                else return static_cast<Core::InstrCal::CheckStatus> (status);
            }


        private:
            unsigned int const funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset;
            double const *const lsb;

    };

//                                                   name                           func_addr           func_data        PTR    valDataMask               valDataOffset                   lsb
//                                          ---------------------------           -------------        -----------      ----  ----------------      -----------------------      --------------------
    DigPrismHWAccess senHiZHwProgr        ("DIG_ADC_CAL_P,DIG_ADC_CAL",           DIG_ADC_CAL_P,       DIG_ADC_CAL,     0x00, DIG_ADC_CAL_DATA,     DIG_ADC_CAL_DATA_OFFSET,     DIG_ADC_CAL_DATA_LSB_arr);
    DigPrismHWAccess senLoZHwProgr        ("DIG_ADC_CAL_P,DIG_ADC_CAL",           DIG_ADC_CAL_P,       DIG_ADC_CAL,     0x08, DIG_ADC_CAL_DATA,     DIG_ADC_CAL_DATA_OFFSET,     DIG_ADC_CAL_DATA_LSB_arr);
    DigPrismHWAccess sepHiZHwProgr        ("DIG_ADC_CAL_P,DIG_ADC_CAL",           DIG_ADC_CAL_P,       DIG_ADC_CAL,     0x10, DIG_ADC_CAL_DATA,     DIG_ADC_CAL_DATA_OFFSET,     DIG_ADC_CAL_DATA_LSB_arr);
    DigPrismHWAccess sepLoZHwProgr        ("DIG_ADC_CAL_P,DIG_ADC_CAL",           DIG_ADC_CAL_P,       DIG_ADC_CAL,     0x18, DIG_ADC_CAL_DATA,     DIG_ADC_CAL_DATA_OFFSET,     DIG_ADC_CAL_DATA_LSB_arr);
    DigPrismHWAccess diffHiZHwProgr       ("DIG_ADC_CAL_P,DIG_ADC_CAL",           DIG_ADC_CAL_P,       DIG_ADC_CAL,     0x20, DIG_ADC_CAL_DATA,     DIG_ADC_CAL_DATA_OFFSET,     DIG_ADC_CAL_DATA_LSB_arr);
    DigPrismHWAccess diffLoZHwProgr       ("DIG_ADC_CAL_P,DIG_ADC_CAL",           DIG_ADC_CAL_P,       DIG_ADC_CAL,     0x28, DIG_ADC_CAL_DATA,     DIG_ADC_CAL_DATA_OFFSET,     DIG_ADC_CAL_DATA_LSB_arr);

    DigPrismHWAccess senVcmHiZHwProgr     ("DIG_VCM_CAL_P,DIG_VCM_CAL",           DIG_VCM_CAL_P,       DIG_VCM_CAL,     0x00, DIG_VCM_CAL_DATA,     DIG_VCM_CAL_DATA_OFFSET,     DIG_VCM_CAL_DATA_LSB_arr);
    DigPrismHWAccess senVcmLoZHwProgr     ("DIG_VCM_CAL_P,DIG_VCM_CAL",           DIG_VCM_CAL_P,       DIG_VCM_CAL,     0x08, DIG_VCM_CAL_DATA,     DIG_VCM_CAL_DATA_OFFSET,     DIG_VCM_CAL_DATA_LSB_arr);
    DigPrismHWAccess sepVcmHiZHwProgr     ("DIG_VCM_CAL_P,DIG_VCM_CAL",           DIG_VCM_CAL_P,       DIG_VCM_CAL,     0x10, DIG_VCM_CAL_DATA,     DIG_VCM_CAL_DATA_OFFSET,     DIG_VCM_CAL_DATA_LSB_arr);
    DigPrismHWAccess sepVcmLoZHwProgr     ("DIG_VCM_CAL_P,DIG_VCM_CAL",           DIG_VCM_CAL_P,       DIG_VCM_CAL,     0x18, DIG_VCM_CAL_DATA,     DIG_VCM_CAL_DATA_OFFSET,     DIG_VCM_CAL_DATA_LSB_arr);
    DigPrismHWAccess diffVcmHiZHwProgr    ("DIG_VCM_CAL_P,DIG_VCM_CAL",           DIG_VCM_CAL_P,       DIG_VCM_CAL,     0x20, DIG_VCM_CAL_DATA,     DIG_VCM_CAL_DATA_OFFSET,     DIG_VCM_CAL_DATA_LSB_arr);
    DigPrismHWAccess diffVcmLoZHwProgr    ("DIG_VCM_CAL_P,DIG_VCM_CAL",           DIG_VCM_CAL_P,       DIG_VCM_CAL,     0x28, DIG_VCM_CAL_DATA,     DIG_VCM_CAL_DATA_OFFSET,     DIG_VCM_CAL_DATA_LSB_arr);

    SrcPrismHWAccess srcDiffHiZHwProgr    ("SRC_VOS_CAL_P,SRC_VOS_CAL",           SRC_VOS_CAL_P,       SRC_VOS_CAL,     0x00, SRC_VOS_CAL_DATA,     SRC_VOS_CAL_DATA_OFFSET,     SRC_VOS_CAL_DATA_LSB_arr);
    SrcPrismHWAccess srcDiffVcmHiZHwProgr ("SRC_VCM_CAL_P,SRC_VCM_CAL",           SRC_VCM_CAL_P,       SRC_VCM_CAL,     0x00, SRC_VCM_CAL_DATA,     SRC_VCM_CAL_DATA_OFFSET,     SRC_VCM_CAL_DATA_LSB_arr);
    SrcPrismHWAccess srcDdsAsfHwProgr     ("SRC_DDS_ASF_CAL_P,SRC_DDS_ASF_CAL",   SRC_DDS_ASF_CAL_P,   SRC_DDS_ASF_CAL, 0x00, SRC_DDS_ASF_CAL_DATA, SRC_DDS_ASF_CAL_DATA_OFFSET, SRC_DDS_ASF_CAL_DATA_LSB_arr);


} // end (unnamed) namespace

// singleton instantiation method
PRISMBoardCalData &PRISMBoardCalData::reference(Core::InstrumentInfo const &info, int calMode, bool isForceReload)
{
    if (calMode == FACTORY_CAL) // Factory Cal is not supported
        COSMOS_THROW(Cosmos::RuntimeError, "PRISMBoardCalData::reference() error", "FACTORY_CAL is not supported for Prism Instruments");

    std::lock_guard<std::recursive_mutex> lock(mtx());
    PRISMBoardCalData *mycal(dynamic_cast<PRISMBoardCalData*>(findCalTable(info.getSlotId())));
    bool changed(true);
    if (!mycal)
        mycal = new PRISMBoardCalData(info);
    else {
        if (PREVIOUS_CALMODE == calMode)
            calMode = mycal->getCalMode();
        changed = (mycal->getCalMode() != calMode);
    }

    if (changed || isForceReload) { // <Re>load cal to enter selected calMode.
        mycal->load(calMode); // Read and fill calData structure.

#ifdef CHARACTERIZER_DEBUG
        std::cout << std::endl;
        mycal->displayInfo(std::cout);
        std::cout << std::endl;
#endif
    }
    return *mycal;
}

double PRISMBoardCalData::getCalDataRevision() const
{
    return calDataRevision;
}

PRISMBoardCalData::PRISMBoardCalData(Core::InstrumentInfo const &iInfo):
    InstrCal(iInfo),
    digitizer(branchList()),
    source(branchList())
{
    finalizeConstruction();
}

PRISMBoardCalData::~PRISMBoardCalData()
{
    // Intentionally left blank
}

PRISMBoardCalData::Digitizer::Digitizer(Core::InstrCal::Characterizer::List & parent):
    Core::InstrCal::Branch(parent, "Digitizer"),
    dc    (branchList())
{
    // Intentionally left blank
}

PRISMBoardCalData::Digitizer::DC::DC(Core::InstrCal::Characterizer::List & parent):
    Core::InstrCal::Branch(parent, "DC"),
    adc    (branchList()),
    vcm    (branchList())
{
    // Intentionally left blank
}

PRISMBoardCalData::Digitizer::DC::ADC::ADC(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, "ADC"),
    hizsen     (branchList(),  "HiZSEn",   CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  senHiZHwProgr,     digRangeNames),
    termsen    (branchList(),  "TermSEn",  CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  senLoZHwProgr,     digRangeNames),
    hizsep     (branchList(),  "HiZSEp",   CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  sepHiZHwProgr,     digRangeNames),
    termsep    (branchList(),  "TermSEp",  CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  sepLoZHwProgr,     digRangeNames),
    hizdiff    (branchList(),  "HiZDiff",  CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  diffHiZHwProgr,    digRangeNames),
    termdiff   (branchList(),  "TermDiff", CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  diffLoZHwProgr,    digRangeNames)
{
    // Intentionally left blank
}

PRISMBoardCalData::Digitizer::DC::VCM::VCM(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, "VCM"),
    hizsen     (branchList(),  "HiZSEn",   CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  senVcmHiZHwProgr,  digRangeNames),
    termsen    (branchList(),  "TermSEn",  CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  senVcmLoZHwProgr,  digRangeNames),
    hizsep     (branchList(),  "HiZSEp",   CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  sepVcmHiZHwProgr,  digRangeNames),
    termsep    (branchList(),  "TermSEp",  CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  sepVcmLoZHwProgr,  digRangeNames),
    hizdiff    (branchList(),  "HiZDiff",  CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  diffVcmHiZHwProgr, digRangeNames),
    termdiff   (branchList(),  "TermDiff", CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_DIGPRISM,  aFmtPerRange, MAX_DIG_RANGES,  diffVcmLoZHwProgr, digRangeNames)
{
    // Intentionally left blank
}

PRISMBoardCalData::Source::Source(Core::InstrCal::Characterizer::List & parent):
    Core::InstrCal::Branch(parent, "Source"),
    dc    (branchList())
{
    // Intentionally left blank
}

PRISMBoardCalData::Source::DC::DC(Core::InstrCal::Characterizer::List & parent):
    Core::InstrCal::Branch(parent, "DC"),
    vos   (branchList()),
    asf   (branchList()),
    vcm   (branchList())
{
    // Intentionally left blank
}

PRISMBoardCalData::Source::DC::VOS::VOS(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, "VOS"),
    data   (branchList(),  "VosData",    CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_AWGPRISM,  aFmtPerRange, MAX_SRC_RANGES,  srcDiffHiZHwProgr,    srcRangeNames)
{
    // Intentionally left blank
}

PRISMBoardCalData::Source::DC::ASF::ASF(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, "ASF"),
    data    (branchList(),  "AsfData",    CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_AWGPRISM,  aFmtPerRange, MAX_SRC_RANGES,  srcDdsAsfHwProgr,     srcRangeNames)
{
    // Intentionally left blank
}

PRISMBoardCalData::Source::DC::VCM::VCM(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, "VCM"),
    data    (branchList(),  "VcmData",   CalDefault,  aFmtPerChan, MAX_CHANNELS_PER_BOARD_AWGPRISM,  aFmtPerRange, MAX_SRC_RANGES,  srcDiffVcmHiZHwProgr, srcRangeNames)
{
    // Intentionally left blank
}

