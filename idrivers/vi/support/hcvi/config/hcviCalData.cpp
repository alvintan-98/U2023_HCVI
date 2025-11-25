/*************************************************************************\
* (c) Copyright 2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// hcviCalData.cpp
//
// The classes declared here provide access to the calibration data
// for one HCVI board through the Unison XML infrastructure

#include "hcviCalData.h"
#include "hcviConfigSupport.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"

#include <iomanip>
#include <mutex>
#include <cmath>
#include <iostream>

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace std;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

namespace {
    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx() {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }

    // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
    double const calDataRevision(0.1);

    Core::CalData::Attribute const aFmtPerPin	   (Core::InstrCal::getFormatAttrName(), "per pin");
    Core::CalData::Attribute const aFmtPerIrange   (Core::InstrCal::getFormatAttrName(), "per irange");
    Core::CalData::Attribute const aFmtPerVrange   (Core::InstrCal::getFormatAttrName(), "per vrange");
    Core::CalData::Attribute const aFmtPerResistor (Core::InstrCal::getFormatAttrName(), "per resistor");
    Core::CalData::Attribute const aFmtPerRail     (Core::InstrCal::getFormatAttrName(), "per rail");
    Core::CalData::Attribute const aFmtTemperature (Core::InstrCal::getFormatAttrName(), "per temp sensor");
    
    Cosmos::PooledString const miRangeNames("r5uA, r50uA, r500uA, r5mA, r50mA, r500mA, r5A, r30A");
    Cosmos::PooledString const mvRangeNames("r0p1V, r1V, r2p5V, r5V, r10V, r25V, r60V");
    Cosmos::PooledString const fiRangeNames("r5uA, r50uA, r500uA, r5mA, r50mA, r500mA, r5A, r30A");
    Cosmos::PooledString const fvRangeNames("r2p5V, r5V, r10V, r25V, r60V");
    Cosmos::PooledString const resistorNames("r100k, r10k, r1k, r100, r10, r1, r0p1, r16p7m");
    Cosmos::PooledString const railNames("pos, neg");
    Cosmos::PooledString const cpinSensorNames("outlet, inlet, power, dutIo");

    double const calCoeffDefaultMaxL[Core::InstrCal::COEFF_MAX] = { 0.0, 1.0, 0.0, 0.0 };
    Cosmos::ConstArrayOfDouble const calCoeffDefaultMax(calCoeffDefaultMaxL, Core::InstrCal::COEFF_MAX, false);
    double const calCoeffDefaultFirstOrderL[Core::InstrCal::COEFF_GO_MAX] = {0.0, 1.0};
    Cosmos::ConstArrayOfDouble const calCoeffDefaultFirstOrder(calCoeffDefaultFirstOrderL, Core::InstrCal::COEFF_GO_MAX, false);
    
    double const ResistorDefault[MAX_RES] = {100e3, 10e3, 1e3, 100, 10, 1, 0.1, 16.7e-3}; // resistor default per load
    double const c1Lsb = 1 / pow(2, 15);// 16-bit ADCs, Gain of 1 = 0x8000

    double const tempDefaultL[1] = {-273.15}; // Absolute zero as default
    Cosmos::ConstArrayOfDouble const tempDefault(tempDefaultL, 1, false);
    
    // Helper function to convert float to Twos Complement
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
                Core::Resource rsrc(hwc.getResource());

                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(DIG_CSR, DIG_CSR_CAL_BYPASS_WE | DIG_CSR_CAL_BYPASS);
                }

                // Load the calfactors
                for(Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                    reg.setResource(*rItr);
                    reg.write(funcAddr, valAddr);//auto-incrment
                    
                    for(unsigned rngIdx(0); rngIdx < range; rngIdx++) {
                        for(unsigned idx(0); idx < coeffIdx; ++idx) {
                            //std::cout << "valAddr:" << valAddr << "lsb idx:" << lsb[lsbIdx + rngIdx] << " lsb range:" << lsbIdx << std::endl;
                            unsigned int value(0);
                            if(idx == 1) {
                                value = (static_cast<unsigned int>(static_cast<int>(round(calCoeffDefaultMax[idx] / c1Lsb))));
                                if(value > valDataMask)
                                    value = valDataMask;
                                value &= valDataMask;
                            }
                            else
                            {
                                if(idx == 0)
                                    value = (convertTwosComplement(calCoeffDefaultMax[idx], lsb[lsbIdx + rngIdx], valDataMask));
                                else //C2_LSB = 1/2^34*C0_LSB    C3_LSB = 1/2^51*C0_LSB^2
                                    value = (convertTwosComplement(calCoeffDefaultMax[idx], pow(c1Lsb, idx) * pow(lsb[lsbIdx + rngIdx], idx-1), valDataMask));
                            }
                            //std::cout << "lsbIdx:" << lsbIdx << "rngIdx:" << rngIdx << "valAddr:" << valAddr << "value:" << value << std::endl;
                            reg.write(funcData, value);
                        }
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(DIG_CSR, DIG_CSR_CAL_BYPASS_WE);
                }
            } // writeDefaultToHw

            void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                Core::Register &reg(hwc.getRegister());
                Core::Resource rsrc(hwc.getResource());
                // Enable the CAL_BYPASS when loading calfactors
                for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(DIG_CSR, DIG_CSR_CAL_BYPASS_WE | DIG_CSR_CAL_BYPASS);
                }

                for(Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
                    reg.setResource(*rItr);
                    unsigned chan = rsrcItem2RelativeChannel(rItr.getFirstResourceItem());
                    reg.write(funcAddr, valAddr);//auto-incrment
                    
                    for(unsigned rngIdx(0); rngIdx < range; rngIdx++) {
                        Core::CalData::Element const &dataElem(element[rngIdx][chan]);
                        for(unsigned idx(0); idx < coeffIdx; ++idx) {
                            double const coeff(dataElem.getD(idx));
                            unsigned int value(0);
                            if(idx == 1) 
                            {
                                value = (static_cast<unsigned int>(static_cast<int>(round(coeff / c1Lsb))));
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
                            }
                            reg.write(funcData, value);
#if 0
               std::cout << "chan:" << chan << "[" << rngIdx << "][" << idx << "]="
                << "(" << coeff << "/lsb=" << lsb[lsbIdx + rngIdx]
                << ")=0x" << std::hex << value
                << std::dec << "  Value:" << value<< std::endl;
#endif
                        }
                    }
                }

                // Disable the CAL_BYPASS after loading calfactors
                for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(DIG_CSR, DIG_CSR_CAL_BYPASS_WE);
                }
            } // writeDataToHw

            Core::InstrCal::CheckStatus displayHwCal(std::ostream &str, bool checkFlags, Core::HWContext &hwc, Core::CalData::Element const &element)
            {
                // Implement this function if the python cal dump utility is to be supported
                return Core::InstrCal::NoCheck;
            } // displayHwCal
        private:
            unsigned int const range, funcAddr, funcData;
            unsigned int const valAddr, valDataMask, valDataOffset, lsbIdx, coeffIdx;
            double const * const lsb;
    };

    //                                     name                 range        func_addr   func_data   valAddrPtr   valDataMask          valDataOffset        lsbIdx           lsb                      NumCoeff
    //                            ------------------------   -------------   -----------  ---------  ----------- -----------------   -----------------------  ------ ------------------------- -------------------------
    AdcHwAccess  VI100MVHwProgr  ("COEFF_CAL_P, COEFF_CAL",  MAX_MV_RANGES,  COEFF_CAL_P, COEFF_CAL,     0,       COEFF_CAL_CALDAT,  COEFF_CAL_CALDAT_OFFSET,   0,   COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_MAX);
    AdcHwAccess  VI100MIHwProgr  ("COEFF_CAL_P, COEFF_CAL",  MAX_MI_RANGES,  COEFF_CAL_P, COEFF_CAL,    96,       COEFF_CAL_CALDAT,  COEFF_CAL_CALDAT_OFFSET,   7,   COEFF_CAL_CALDAT_LSB_arr, Core::InstrCal::COEFF_MAX);
} // namespace

// singleton instantiation method for system cal
HCVICalData &HCVICalData::reference(Core::InstrumentInfo const &info, int calMode, bool isForceReload)
{
    if (calMode == FACTORY_CAL) // Factory Cal is not supported
        COSMOS_THROW(Cosmos::RuntimeError, "HCVICalData::reference() error", "FACTORY_CAL is not supported for HCVI Instruments");

    std::lock_guard<std::recursive_mutex> lock(mtx());
    HCVICalData *mycal(dynamic_cast<HCVICalData *>(findCalTable(info.getSlotId())));
    bool changed(true);
    if (!mycal)
        mycal = new HCVICalData(info);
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

double HCVICalData::getCalDataRevision() const
{
    return calDataRevision;
}

HCVICalData::HCVICalData(Core::InstrumentInfo const &iInfo):
    InstrCal(iInfo),
    adc(branchList()),
    dac(branchList()),
    resistor(branchList()),
    rail (branchList(), "Rail", calCoeffDefaultFirstOrder, aFmtPerPin, NUM_CHANNELS_PER_BOARD_HCVI, aFmtPerRail, MAX_RAILS, Core::InstrCal::nullProgrammer(), railNames),
    temperature(branchList())
{
    finalizeConstruction();
}

HCVICalData::~HCVICalData()
{
    // Intentionally left blank    
}

HCVICalData::Adc::Adc(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Branch(parent, "Adc"),
    mi (branchList(), "MI", calCoeffDefaultMax, aFmtPerPin, NUM_CHANNELS_PER_BOARD_HCVI, aFmtPerIrange, MAX_MI_RANGES, VI100MIHwProgr, miRangeNames),
    mv (branchList(), "MV", calCoeffDefaultMax, aFmtPerPin, NUM_CHANNELS_PER_BOARD_HCVI, aFmtPerVrange, MAX_MV_RANGES, VI100MVHwProgr, mvRangeNames)
{
    // Intentionally left blank    
}

HCVICalData::Dac::Dac(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Branch(parent, "Dac"),
    fi (branchList(), "FI", calCoeffDefaultMax, aFmtPerPin, NUM_CHANNELS_PER_BOARD_HCVI, aFmtPerIrange, MAX_FI_RANGES, Core::InstrCal::nullProgrammer(), fiRangeNames),
    fv (branchList(), "FV", calCoeffDefaultMax, aFmtPerPin, NUM_CHANNELS_PER_BOARD_HCVI, aFmtPerVrange, MAX_FV_RANGES, Core::InstrCal::nullProgrammer(), fvRangeNames)
{
    // Intentionally left blank    
}

HCVICalData::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Double(parent, "Resistor", 0.0, aFmtPerResistor, MAX_RES, Core::InstrCal::nullProgrammer(), resistorNames)
{
    // Intentionally left blank    
}

const double &HCVICalData::Resistor::getDefault(int idx) const
{
  return ResistorDefault[idx];
}

HCVICalData::Temperature::Temperature(Core::InstrCal::Characterizer::List &parent) :
    Core::InstrCal::Branch(parent, "Temperature"),
    cpin (branchList(), "CPIN", tempDefault, aFmtTemperature, MAX_CPINTEMPERATURE, Core::InstrCal::nullProgrammer(), cpinSensorNames)
{
    // Intentionally left blank    
}

