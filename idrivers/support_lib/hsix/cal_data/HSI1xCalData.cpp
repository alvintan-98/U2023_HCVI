//#include <math.h>
#include "HSI1xCalData.h"
//#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "UnisonPlugin.h"

#include <iomanip>
#include <mutex>

using namespace LTXC;
using namespace LTXC::Helios;

//#define CHARACTERIZER_DEBUG 1

namespace {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

Core::CalData::Attribute const aFmtPerPin (Core::InstrCal::getFormatAttrName(), "per pin");
Core::CalData::Attribute const aFmtPerGroup   (Core::InstrCal::getFormatAttrName(), "per group");
  Core::CalData::Attribute const aFmtPerLane   (Core::InstrCal::getFormatAttrName(), "per lane");
  Core::CalData::Attribute const aFmtPerMode   (Core::InstrCal::getFormatAttrName(), "per mode");
  Core::CalData::Attribute const aFmtPerIrange(Core::InstrCal::getFormatAttrName(), "per irange");
  Core::CalData::Attribute const aFmtPerCVregion(Core::InstrCal::getFormatAttrName(), "per CV region");
  Core::CalData::Attribute const aFmtPerPort  (Core::InstrCal::getFormatAttrName(), "per port");
  Core::CalData::Attribute const aFmtPerBoard (Core::InstrCal::getFormatAttrName(), "per board");

  Cosmos::PooledString const swingModeNames("SWING_CM_OFF,SWING_CM_ON");
  Cosmos::PooledString const irangeNames("r4uA,r40uA,r400uA,r4mA,r25mA");
  Cosmos::PooledString const cvRegionNames("upper,lower");

  const Cosmos::KeyNameToken &tPatGenPN(Cosmos::KeyNameToken::get("PatGenPN", true));
  const Cosmos::KeyNameToken &tPatGenSN(Cosmos::KeyNameToken::get("PatGenSN", true));
  const Cosmos::KeyNameToken &tRelease(Cosmos::KeyNameToken::get("Release", true));
  const Cosmos::KeyNameToken &tPlugIn(Cosmos::KeyNameToken::get("PlugInNum", true));

double const calDataRevision(0.1);
const int NUM_OF_FREQ = 17;
const int NUM_OF_CHANNELS = 32;
const int NUM_OF_GROUPS = 8;
static int     fine[NUM_OF_FREQ*NUM_OF_GROUPS];
static int     coarse[NUM_OF_FREQ*NUM_OF_CHANNELS];

Cosmos::ConstArrayOfInt FaCalFineDefault(fine,NUM_OF_FREQ*NUM_OF_GROUPS, false);
Cosmos::ConstArrayOfInt FaCalCoarseDefault(coarse,NUM_OF_FREQ*NUM_OF_CHANNELS, false);

  double const LevelsCmDefault[Core::InstrCal::COEFF_MAX] = {CM_DEFAULT_OFFSET, CM_DEFAULT_GAIN, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble LevelsCMDefault(LevelsCmDefault, Core::InstrCal::COEFF_MAX, false);

  double const LevelsSwDefault[Core::InstrCal::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble LevelsSwingDefault(LevelsSwDefault, Core::InstrCal::COEFF_MAX, false);

  double const LevelsVODDefault[6] = {0.0, 1.0, 0.0, 0.0, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble LevelsVodDefault(LevelsVODDefault, 6, false);

  const double *rangeValues[] = {
    /* NO_RANGES    */ norangeValues,
    /* PPMUI_RANGES */ rangeIValues,
    /* PPMUCV_REGIONS*/regionCvValues
  };

  double const CalCoeffDefaultl[Core::InstrCal::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const CalCoeffDefault(CalCoeffDefaultl, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble const CalCoeffGODefault(CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);

  int const FactoryCalDacOverlapDefaultl[DAC_MAX] = {10, 10, 10};
  Cosmos::ConstArrayOfInt const FactoryCalDacOverlapDefault(FactoryCalDacOverlapDefaultl, DAC_MAX, false);

  double const AdcDefault[Core::InstrCal::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};

  Cosmos::ConstArrayOfDouble const AdcCalCoeffDefault(AdcDefault, Core::InstrCal::COEFF_MAX, false);

  double const ResistorDefault[RANGEI_MAX] = {200e3, 10.2e3, 2.37e3, 100.0, 24.9};

  double const PpmuFvDefault[Core::InstrCal::COEFF_MAX]    = {0.0, 1.0, 0.0, 0.0};//{-0.389, 0.9446, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const PpmuFvCalCoeffDefault(PpmuFvDefault, Core::InstrCal::COEFF_MAX, false);
  double const PpmuMiDefault[RANGEI_MAX][Core::InstrCal::COEFF_MAX] = {
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
  };
  Cosmos::ConstArrayOfDouble const PpmuMiCalCoeffDefault[RANGEI_MAX] = {
    Cosmos::ConstArrayOfDouble(PpmuMiDefault[RANGEI_4_uA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuMiDefault[RANGEI_40_uA] , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuMiDefault[RANGEI_400_uA], Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuMiDefault[RANGEI_4_mA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuMiDefault[RANGEI_25_mA] , Core::InstrCal::COEFF_MAX, false)
  };
  double const PpmuFiSrcDefault[RANGEI_MAX][Core::InstrCal::COEFF_MAX] = {
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
  };
  Cosmos::ConstArrayOfDouble const PpmuFiSrcCalCoeffDefault[RANGEI_MAX] = {
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_4_uA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_40_uA] , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_400_uA], Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_4_mA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_25_mA] , Core::InstrCal::COEFF_MAX, false)
  };
  double const PpmuFiSnkDefault[RANGEI_MAX][Core::InstrCal::COEFF_MAX] = {
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0, 0.0},
  };
  Cosmos::ConstArrayOfDouble const PpmuFiSnkCalCoeffDefault[RANGEI_MAX] = {
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_4_uA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_40_uA] , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_400_uA], Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_4_mA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_25_mA] , Core::InstrCal::COEFF_MAX, false)
  };
  double const PpmuCvDefault[Core::InstrCal::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const PpmuCvCalCoeffDefault(PpmuCvDefault, Core::InstrCal::COEFF_MAX, false);

  // Adjuster Hardware accesses
  class FactoryCalDacOverlapHwAccess : public Core::InstrCal::HwProgrammer
  {
  public:
    FactoryCalDacOverlapHwAccess(): HwProgrammer("DAC_F[0-2]_OVERLAP") {}
    virtual ~FactoryCalDacOverlapHwAccess() {}

    void writeDefaultsToHw(Core::HWContext &hwc)
    {
      using namespace LTXC::PHX_HSI2x::SEG1::HS2;
#     ifdef CHARACTERIZER_DEBUG
      std::cout << " FactoryCalDacOverlapHwAccess::writeDefaultsToHw" << std::endl;
#     endif
      Core::Register &reg(hwc.getRegister());
      Core::Resource hsixRsrc(UTL_HWTYPE_HSI2x_TX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_PMU_TX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_RX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_PMU_RX);
      hsixRsrc &= hwc.getResource();
      for(Core::RsrcItemIter itr(hsixRsrc); !itr.atEnd(); ++itr) {
        Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        //reg.write(DAC_F0_OVERLAP, DAC_F0_OVERLAP_VAL_RESET << DAC_F0_OVERLAP_VAL_OFFSET);
        reg.write(DAC_F0_OVERLAP, DAC_F0_OVERLAP_VAL & (FactoryCalDacOverlapDefault[DAC_F0] << DAC_F0_OVERLAP_VAL_OFFSET));
        reg.write(DAC_F1_OVERLAP, DAC_F1_OVERLAP_VAL & (FactoryCalDacOverlapDefault[DAC_F1] << DAC_F1_OVERLAP_VAL_OFFSET));
        reg.write(DAC_F2_OVERLAP, DAC_F2_OVERLAP_VAL & (FactoryCalDacOverlapDefault[DAC_F2] << DAC_F2_OVERLAP_VAL_OFFSET));
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {
      using namespace LTXC::PHX_HSI2x::SEG1::HS2;
#     ifdef CHARACTERIZER_DEBUG
      std::cout << " FactoryCalDacOverlapHwAccess::writeDataToHw " << element.name() << std::endl;
#     endif
    
      Core::Register &reg(hwc.getRegister());
      Core::Resource hsixRsrc(UTL_HWTYPE_HSI2x_TX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_PMU_TX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_RX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_PMU_RX);
      hsixRsrc &= hwc.getResource();
      for (Core::RsrcItemIter itr(hsixRsrc); !itr.atEnd(); ++itr) {
        Cosmos::ConstArrayOfInt const &value(element[itr.getInstrRelativeId()].getIArray());
        Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        unsigned int regValue(DAC_F0_OVERLAP_VAL & (value[DAC_F0] << DAC_F0_OVERLAP_VAL_OFFSET));
        reg.write(DAC_F0_OVERLAP, regValue);
#       ifdef CHARACTERIZER_DEBUG
        std::cout << "  wr DAC_F{0-2}_OVERLAP={0x" << std::hex << DAC_F0_OVERLAP << ",0x" << DAC_F1_OVERLAP << ",0x" << DAC_F2_OVERLAP << std::dec << "}, " << element.name() << "[" << std::setw(2) << (itr.getInstrRelativeId()+1) << ":" << itr->getName() << "][F0-F2]={0x" << std::hex << regValue << std::dec << "(" << value[DAC_F0] << "), 0x";
#       endif
        reg.write(DAC_F1_OVERLAP, regValue = DAC_F1_OVERLAP_VAL & (value[DAC_F1] << DAC_F1_OVERLAP_VAL_OFFSET));
#       ifdef CHARACTERIZER_DEBUG
        std::cout << std::hex << regValue << std::dec << "(" << value[DAC_F1] << "), 0x";
#       endif
        reg.write(DAC_F2_OVERLAP, regValue = DAC_F2_OVERLAP_VAL & (value[DAC_F2] << DAC_F2_OVERLAP_VAL_OFFSET));
#       ifdef CHARACTERIZER_DEBUG
        std::cout << std::hex << regValue << std::dec << "(" << value[DAC_F2] << ")}" << std::endl;
#       endif
      }
    }
  };
  //  FactoryCalDacOverlapHwAccess factoryCalDacOverlapHwAccess;

  class CoeffMemHwAccess : public Core::InstrCal::HwProgrammer
  {
    // This class is used for: ADC_CAL, PMU_CAL, and LVL_CAL
  public:
    CoeffMemHwAccess(
      char const *name,
      unsigned int funcAddr,
      unsigned int funcData,
      unsigned int valAddr,
      unsigned int valDataMask,
      unsigned int valDataOffset,
      unsigned int dimSizeOuter = 0,
      Cosmos::ConstArrayOfDouble const *const defaults = &CalCoeffDefault,
      unsigned int defaultsSize = 1,
      double const lsbs[] = COEFF_LSB,
      RangeType range_type = NO_RANGES,
      unsigned int dimSizeInner = Core::InstrCal::COEFF_MAX)
      :
      HwProgrammer(name),
      funcAddr(funcAddr),
      funcData(funcData),
      valAddr(valAddr),
      valDataMask(valDataMask),
      valDataOffset(valDataOffset),
      dimSizeOuter(dimSizeOuter),
      defaults((!defaults) ? &CalCoeffDefault : defaults),
      defaultsSize(defaultsSize),
      lsbs(lsbs),
      rangeType(range_type),
      dimSizeInner(dimSizeInner)
    {}
    virtual ~CoeffMemHwAccess() {}

    void writeDefaultsToHw(Core::HWContext &hwc)
    {

      using namespace LTXC::PHX_HSI2x::SEG1::HS2;
#     ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwAccess::writeDefaultsToHw " << getName();
      if (rangeType != NO_RANGES) {
        std::cout << " Ranges: " << irangeNames;
      }
      std::cout << std::endl;
#     endif

      unsigned int const addressPMU_CAL = PMU_CAL;
      signed const maxGain = ((funcData == addressPMU_CAL) ? 65535 : 262143);
      int const maxCoeff = ((funcData == addressPMU_CAL) ? 32767 : 131071);   // C0, C2, C3
      int const minCoeff = ((funcData == addressPMU_CAL) ? -32768 : -131072);

      Core::Register &reg(hwc.getRegister());
      const double *rangeArray = rangeValues[rangeType];
      Core::Resource hsixRsrc(UTL_HWTYPE_HSI2x_TX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_PMU_TX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_RX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_PMU_RX);
      hsixRsrc &= hwc.getResource();
      for (Core::RsrcItemIter itr(hsixRsrc); !itr.atEnd(); ++itr) {
        Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        reg.write(funcAddr, valAddr); // auto-increment
        unsigned int odx(0);
        do { // loop 2nd dimension: irange, delay...

          double fullScaleValue = rangeArray[odx];

#         ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcData << std::dec << ", Default[";
          if (dimSizeOuter) {
            std::cout << std::setw(2) << odx << "][";
          }
          std::cout << std::setw(2) << (itr.getInstrRelativeId()+1) << ":" << itr->getName() << "]";
          if (dimSizeInner > 1)
            std::cout << "[C0-C" << (dimSizeInner - 1) << "]";
          std::cout << "={";
#         endif

          Cosmos::ConstArrayOfDouble const &coeffs(defaults[(defaultsSize <= odx) ? 0 : odx]);
          for (unsigned int idx(0); idx < dimSizeInner; ++idx) { // C0-Cx

            double reg_lsb(lsbs[idx]);
            if (idx == 0) {
              reg_lsb *= fullScaleValue;
            }
            double dac_lsb(lsbs[ 0 ] * fullScaleValue);

            double coeff(coeffs[idx]);
            if (idx >= 2) // C2 and C3
              coeff *= dac_lsb;
            if (idx >= 3) // C3
              coeff *= dac_lsb;

            // coeff / (  lsb[idx]         * fullscale)
            // 100.0 / ( 1.0/(6.0*0x8000) * 4.096      ) 
            signed int value = lround(coeff / reg_lsb);                          // 32-bit signed value, -1 = 0xFFFFFFFF

            if (idx == 1) {
              // gain
              if ((value > maxGain) || (value < 0)) {
                int slot = itr.getSlotId();
                std::ostringstream msg;
                msg << "PPMU  CoeffMemHwAccess::writeDefaultsToHw " << getName()
                    << " P=" << (valAddr + odx) << " Math overflow converting coefficient C" << idx << " from "
                    << coeffs[idx]
                    << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                    << " for slot " << slot << ", chan " << (itr.getInstrRelativeId()+1);
#               if defined(DEBUG)
                if (!InitCoeffWarning::x0()[slot]) {
                  std::cout << "Warning: " << msg.str() << std::endl;
                  InitCoeffWarning::x0()[slot] = true;
                }
#               endif
                // COSMOS_THROW(Cosmos::RuntimeError, "Register Coefficient Overflow error", msg.str());
                if (value > maxGain) value = maxGain;
                if (value < 0    ) value = 0;
              }
            }
            else {
              if ((value > maxCoeff) || (value < minCoeff)) {
                int slot = itr.getSlotId();
                std::ostringstream msg;
                msg << "PPMU  CoeffMemHwAccess::writeDefaultsToHw " << getName()
                    << " P=" << (valAddr + odx) << " Math overflow converting coefficient C" << idx << " from " 
                    << coeffs[idx]
                    << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                    << " for slot " << slot << ", chan " << (itr.getInstrRelativeId()+1);
#               if defined(DEBUG)
                if (!InitCoeffWarning::x1()[slot]) {
                  std::cout << "Warning: " << msg.str() << std::endl;
                  InitCoeffWarning::x1()[slot] = true;
                }
#               endif
                // COSMOS_THROW(Cosmos::RuntimeError, "Register Coefficient Overflow error", msg.str());
                if (value >  maxCoeff) value =  maxCoeff;
                if (value < minCoeff) value = minCoeff;
              }
            }

            unsigned int regValue(valDataMask & (value << valDataOffset)); // 16-bit unsigned, -1 = 0x0000FFFF (before shifting)
            reg.write(funcData, regValue);

#           ifdef CHARACTERIZER_DEBUG
            if ((idx == 2) || (idx == 3)) {
              std::cout << "C" << idx << "=" << coeffs[idx] << " ";
            }
            std::cout << "0x" << std::hex << regValue << std::dec << "(" << coeff << "/lsb=" << reg_lsb << ((idx < dimSizeInner - 1) ? "), " : ")");
#           endif
          } // end for(idx)
#         ifdef CHARACTERIZER_DEBUG
          std::cout << "}" << std::endl;
#         endif
        } while (++odx < dimSizeOuter);
      } // end for(itr)
    } // end writeDefaultsToHw()

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {

      using namespace LTXC::PHX_HSI2x::SEG1::HS2;
#     ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwAccess::writeDataToHw " << getName() << ' ' << element.name();
      if (rangeType != NO_RANGES) {
        std::cout << " Ranges: " << irangeNames;
      }
      std::cout << std::endl;
#     endif

      unsigned int const addressPMU_CAL = PMU_CAL;
      signed const maxGain = ((funcData == addressPMU_CAL) ? 65535 : 262143);
      int const maxCoeff = ((funcData == addressPMU_CAL) ? 32767 : 131071);   // C0, C2, C3
      int const minCoeff = ((funcData == addressPMU_CAL) ? -32768 : -131072);

      Core::Register &reg(hwc.getRegister());
      const double *rangeArray = rangeValues[rangeType];
      Core::Resource hsixRsrc(UTL_HWTYPE_HSI2x_TX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_PMU_TX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_RX);
      hsixRsrc += Core::Resource(UTL_HWTYPE_HSI2x_PMU_RX);
      hsixRsrc &= hwc.getResource();
      for (Core::RsrcItemIter itr(hsixRsrc); !itr.atEnd(); ++itr) {
        Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        reg.write(funcAddr, valAddr); // auto-increment
        unsigned int odx(0);
        do { // loop 2nd dimension: irange, delay...

          double fullScaleValue = rangeArray[odx];

#         ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcData << std::dec << ", " << element.name() << "[";
          if (dimSizeOuter) {
            std::cout << std::setw(2) << odx << "][";
          }
          std::cout << std::setw(2) << (itr.getInstrRelativeId()+1) << ":" << itr->getName() << "]";
          if (dimSizeInner > 1)
            std::cout << "[C0-C" << (dimSizeInner - 1) << "]";
          std::cout << "={";
#         endif

          Core::CalData::Element const &dataElem(((dimSizeOuter) ? element[odx] : element)[itr.getInstrRelativeId()]);
          for (unsigned int idx(0); idx < dimSizeInner; ++idx) { // C0-Cx

            double reg_lsb(lsbs[idx]);
            if (idx == 0) {
              reg_lsb *= fullScaleValue;
            }
            double dac_lsb(lsbs[ 0 ] * fullScaleValue);

            double coeff(dataElem.getD(idx));
            if (idx >= 2) // C2 and C3
              coeff *= dac_lsb;
            if (idx >= 3) // C3
              coeff *= dac_lsb;

            signed int value = lround(coeff / reg_lsb);                          // 32-bit signed value, -1 = 0xFFFFFFFF

            if (idx == 1) {
              // gain
              if ((value > maxGain) || (value < 0)) {
                int slot = itr.getSlotId();
                std::ostringstream msg;
                msg << "PPMU  CoeffMemHwAccess::writeDataToHw " << getName()
                    << " P=" << (valAddr + odx) << " Math overflow converting coefficient C" << idx << " from "
                    << dataElem.getD(idx)
                    << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                    << " for slot " << slot << ", chan " << (itr.getInstrRelativeId()+1);
#               if defined(DEBUG)
                if (!InitCoeffWarning::x2()[slot]) {
                  std::cout << "Warning: " << msg.str() << std::endl;
                  InitCoeffWarning::x2()[slot] = true;
                }
#               endif
                // COSMOS_THROW(Cosmos::RuntimeError, "Register Coefficient Overflow error", msg.str());
                if (value > maxGain) value = maxGain;
                if (value < 0    ) value = 0;
              }
            }
            else {
              if ((value > maxCoeff) || (value < minCoeff)) {
                int slot = itr.getSlotId();
                std::ostringstream msg;
                msg << "PPMU  CoeffMemHwAccess::writeDataToHw " << getName()
                    << " P=" << (valAddr + odx) << " Math overflow converting coefficient C" << idx << " from "
                    << dataElem.getD(idx)
                    << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                    << " for slot " << slot << ", chan " << (itr.getInstrRelativeId()+1);
#               if defined(DEBUG)
                if (!InitCoeffWarning::x3()[slot]) {
                  std::cout << "Warning: " << msg.str() << std::endl;
                  InitCoeffWarning::x3()[slot] = true;
                }
#               endif
                // COSMOS_THROW(Cosmos::RuntimeError, "Register Coefficient Overflow error", msg.str());
                if (value >  maxCoeff) value =  maxCoeff;
                if (value < minCoeff) value = minCoeff;
              }
            }

            unsigned int regValue(valDataMask & (value << valDataOffset)); // 16-bit unsigned, -1 = 0x0000FFFF (before shifting)
            reg.write(funcData, regValue);

#           ifdef CHARACTERIZER_DEBUG
            if ((idx == 2) || (idx == 3)) {
              std::cout << "C" << idx << "=" << dataElem.getD(idx) << " ";
            }
            std::cout << "0x" << std::hex << regValue << std::dec << "(" << coeff << "/lsb=" << reg_lsb << ((idx < dimSizeInner - 1) ? "), " : ")");
#           endif
          } // end for (idx)
#         ifdef CHARACTERIZER_DEBUG
          std::cout << "}" << std::endl;
#         endif
        } while (++odx < dimSizeOuter);
      } // end for (itr)
    } // end writeDataToHw()

    // Convert the cal data coefficients to integer representation, and return
    // an array to the caller.
    // Args:
    //  rsrc        - expecing a single-pin PPMU resource.
    //  doubleArray - the cal data (the floating-pt coefficients) for that pin
    //  iRange      - the current range, if applicable, zero otherwise.
    Cosmos::ArrayOfInt getIntegerCoefficients(Core::Resource const &rsrc, Core::InstrCal::DArray const &doubleArray, int iRange)
    {
#     ifdef CHARACTERIZER_DEBUG
      std::cout << __PRETTY_FUNCTION__ << getName();
#     endif

      const double *rangeArray = rangeValues[rangeType];
      Cosmos::ArrayOfInt intArray(Core::InstrCal::COEFF_MAX /*size*/);

      // TODO:  ResourcePusher probably not necessary, because this function
      // does not read/write hardware.
      Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);

      int odx(iRange);
      { // loop 2nd dimension: irange, delay...
        double fullScaleValue = rangeArray[odx];

#       ifdef CHARACTERIZER_DEBUG
        std::cout << "  wr 0x" << std::hex << funcData << std::dec << ", " << "[";
        if (dimSizeOuter) {  // == 0 for single-range, or else # of ranges
          std::cout << std::setw(2) << odx << "][";
        }
        std::cout << std::setw(2) << (rsrc.getInstrRelativeId()+1) << ":" << rsrc.getName() << "]";
        if (dimSizeInner > 1)  // number of coefficients, e.g. C0 - C3
          std::cout << "[C0-C" << (dimSizeInner - 1) << "]";
        std::cout << "={";
#       endif

        Core::CalData::Element const &e(doubleArray.getElement());
        Core::CalData::Element const &dataElem(((dimSizeOuter) ? e[odx] : e)[rsrc.getInstrRelativeId()]);
        // Interate through (up to) 4 coefficients, C0 - C3
        for (unsigned int idx(0); idx < dimSizeInner; ++idx) { // C0-Cx

          double reg_lsb(lsbs[idx]);
          if (idx == 0) {
            reg_lsb *= fullScaleValue;
          }
          double dac_lsb(lsbs[ 0 ] * fullScaleValue);

          double coeff(dataElem.getD(idx));
          if (idx >= 2) // C2 and C3
            coeff *= dac_lsb;
          if (idx >= 3) // C3
            coeff *= dac_lsb;

          signed int value = lround(coeff / reg_lsb);   // 32-bit signed value, -1 = 0xFFFFFFFF
          intArray[idx] = value;

#         ifdef CHARACTERIZER_DEBUG
          unsigned int regValue(valDataMask & (value << valDataOffset)); // 16-bit unsigned, -1 = 0x0000FFFF (before shifting)
          if ((idx == 2) || (idx == 3)) {
            std::cout << "C" << idx << "=" << dataElem.getD(idx) << " ";
          }
          std::cout << "0x" << std::hex << regValue << std::dec << "(" << coeff << "/lsb=" << reg_lsb << ((idx < dimSizeInner - 1) ? "), " : ")");
#         endif
        } // end for (idx)
#       ifdef CHARACTERIZER_DEBUG
        std::cout << "}" << std::endl;
#       endif
      };  // iRange loop

      return intArray;
    } // end getIntegerCoefficients()

    unsigned const getNumCoefficients() { return dimSizeInner; };

  private:
    unsigned int funcAddr, funcData;
    unsigned int valAddr, valDataMask, valDataOffset;
    unsigned int dimSizeOuter;
    Cosmos::ConstArrayOfDouble const *const defaults;
    unsigned int defaultsSize;
    double const *const lsbs;
    enum RangeType rangeType;
    unsigned int dimSizeInner;

  }; // end class CoeffMemHwAccess

  class CoeffMemHwProgrCM : public Core::InstrCal::HwProgrammer
  {
  public:
    CoeffMemHwProgrCM(char const *name, unsigned int offAddr, unsigned int gainAddr) :
      HwProgrammer(name), funcOffsetAddr(offAddr), funcGainAddr(gainAddr) {}
    virtual ~CoeffMemHwProgrCM() {}
    
    void writeDefaultsToHw(Core::HWContext &hwc)
    {
      using namespace LTXC::PHX_HSI2x::SEG1::HS2;
#     ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrCM::writeDefaultsToHw " << getName() << std::endl;
#     endif

      HSIxCalDataUtil *calDataUtil(HSIxCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource hsixRsrc("HSI2x_TXP");
      hsixRsrc &= hwc.getResource();

      Core::Resource &rsrc(hsixRsrc);
      if (!rsrc.any())
        return; ///continue;
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
          Core::HWContext::ResourcePusher pushit(hwc, *itr);
          reg.setResource(hwc.getResource());

#         ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcOffsetAddr << ", 0x" << funcGainAddr << std::dec
            << ", CMDefault" << "[" << std::setw(2) << (itr.getInstrRelativeId()+1) << ":" << itr->getName()
            << "]:" << std::endl;
#         endif

          signed int const offsetValue(calDataUtil->convertTwosComplement(LevelsCMDefault[0], CM_VCAL_OFFSET_VAL_LSB, CM_VCAL_OFFSET_VAL));
          signed int const gainValue(lround(LevelsCMDefault[1] / CM_VCAL_GAIN_VAL_LSB) & CM_VCAL_GAIN_VAL);
          reg.write(funcOffsetAddr, offsetValue);

          reg.write(funcGainAddr, gainValue);
              
#         ifdef CHARACTERIZER_DEBUG
          std::cout << "(" << LevelsCMDefault[0] << "/lsb=" << CM_VCAL_OFFSET_VAL_LSB
            << ")=0x" << std::hex << offsetValue
            << std::dec << std::endl;
                  
          std::cout << "(" << LevelsCMDefault[1] << "/lsb=" << CM_VCAL_GAIN_VAL_LSB
            << ")=0x" << std::hex << gainValue
            << std::dec << std::endl;
#         endif
        } //for (Core::RsrcItemIter itr(
      }
#     ifdef CHARACTERIZER_DEBUG_2
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
          Core::HWContext::ResourcePusher pushit(hwc, *itr);
          reg.setResource(hwc.getResource());
          std::cout << "  rd 0x" << std::hex << funcOffsetAddr << ", 0x" << funcGainAddr << std::dec
            << ", CMDefault[" << std::setw(2) << (itr.getInstrRelativeId()+1) << ":" << itr->getName()
            << "]:" << std::endl;

          unsigned int const value(reg.read(funcOffsetAddr) & CM_VCAL_OFFSET_VAL);
          std::cout << "[" << "offset" << "]="
            << "0x" << std::hex << value << std::dec << std::endl;
                  
          unsigned int const value2(reg.read(funcGainAddr) & CM_VCAL_GAIN_VAL);
          std::cout << "[" << "gain" << "]="
            << "0x" << std::hex << value2 << std::dec << std::endl;
        }
      }
      #endif
   }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {
      using namespace LTXC::PHX_HSI2x::SEG1::HS2;
#     ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrCM::writeDataToHw " << getName() << std::endl;
#     endif

      HSIxCalDataUtil *calDataUtil(HSIxCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource hsixRsrc("HSI2x_TXP");
      hsixRsrc &= hwc.getResource();

      Core::Resource &rsrc(hsixRsrc);
      if (!rsrc.any())
        return;///continue;
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
          Core::HWContext::ResourcePusher pushit(hwc, *itr);
          reg.setResource(hwc.getResource());
            
#         ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcOffsetAddr << ", 0x" << funcGainAddr << std::dec
            << ", " << element.name() << "[" << std::setw(2) << (itr.getInstrRelativeId()+1) << ":" << itr->getName()
            << "]:" << std::endl;
#         endif

          Core::CalData::Element const &dataElem(element[itr.getInstrRelativeId()]);
            
          double offsetCoeff(dataElem.getD(0));
          double gainCoeff(dataElem.getD(1));
          signed int offsetValue(calDataUtil->convertTwosComplement(offsetCoeff, CM_VCAL_OFFSET_VAL_LSB, CM_VCAL_OFFSET_VAL));
          reg.write(funcOffsetAddr, offsetValue);

          signed int gainValue(lround(gainCoeff / CM_VCAL_GAIN_VAL_LSB));
          // prevent a wrap-around
          if (gainValue > ((signed int) CM_VCAL_GAIN_VAL))
            gainValue = CM_VCAL_GAIN_VAL;
          gainValue &= CM_VCAL_GAIN_VAL;
          reg.write(funcGainAddr, gainValue);
#         ifdef CHARACTERIZER_DEBUG
          std::cout << "(" << offsetCoeff << "/lsb=" << CM_VCAL_OFFSET_VAL_LSB
            << ")=0x" << std::hex << offsetValue
            << std::dec << std::endl;
                  
          std::cout << "(" << gainCoeff << "/lsb=" << CM_VCAL_GAIN_VAL_LSB
            << ")=0x" << std::hex << gainValue
            << std::dec << std::endl;
#         endif
        }
      }
#     ifdef CHARACTERIZER_DEBUG_2
      for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
          Core::HWContext::ResourcePusher pushit(hwc, *itr);
          reg.setResource(hwc.getResource());
          std::cout << "  rd 0x" << std::hex << funcOffsetAddr << ", 0x" << funcGainAddr << std::dec
            << ", CMRealCal[" << std::setw(2) << (itr.getInstrRelativeId()+1) << ":" << itr->getName()
            << "]:" << std::endl;

          unsigned int const value(reg.read(funcOffsetAddr) & CM_VCAL_OFFSET_VAL);
          std::cout << "0x" << std::hex << value << std::dec << std::endl;
                  
          unsigned int const value2(reg.read(funcGainAddr) & CM_VCAL_GAIN_VAL);
          std::cout << "0x" << std::hex << value2 << std::dec << std::endl;
        }
      }
#     endif
    }
  private:
    unsigned int const funcOffsetAddr;
    unsigned int const funcGainAddr;

  };
  
  FactoryCalDacOverlapHwAccess factoryCalDacOverlapHwAccess;

  //                                           name                func_addr                            func_data                           PTR      valDataMask                            valDataOffset                                       dimOuter           defaults           def Size         lsbs        rng Type        dimInner
  //                                 --------------------------  --------------                         ------------                        --- -------------------                     --------------------------                              -----------  ------------------------  ----------  ----------------  --------        --------
  CoeffMemHwAccess ppmuMVHwAccess(   "ADC_CAL_P,ADC_CAL{0-3}",   LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL_P, LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL,  0, LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL_CALDAT, LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL_CALDAT_OFFSET, 0,         &CalCoeffDefault,          1,          COEFF_LSB_PPMUMV);
  CoeffMemHwAccess ppmuFVHwAccess(   "PMU_CAL_P,PMU_CAL{0-3}",   LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_P, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL,  0, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT_OFFSET, 0,         &PpmuFvCalCoeffDefault);
  CoeffMemHwAccess ppmuMIHwAccess(   "ADC_CAL_P,ADC_CAL{4-23}",  LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL_P, LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL,  4, LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL_CALDAT, LTXC::PHX_HSI2x::SEG1::HS2::ADC_CAL_CALDAT_OFFSET, RANGEI_MAX, PpmuMiCalCoeffDefault,    RANGEI_MAX, COEFF_LSB_PPMUMI,  PPMUI_RANGES);
  CoeffMemHwAccess ppmuFIsrcHwAccess("PMU_CAL_P,PMU_CAL{4-23}",  LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_P, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL,  4, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT_OFFSET, RANGEI_MAX, PpmuFiSrcCalCoeffDefault, RANGEI_MAX, COEFF_LSB_PPMUFI,  PPMUI_RANGES);
  CoeffMemHwAccess ppmuFIsnkHwAccess("PMU_CAL_P,PMU_CAL{24-43}", LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_P, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL, 24, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT_OFFSET, RANGEI_MAX, PpmuFiSnkCalCoeffDefault, RANGEI_MAX, COEFF_LSB_PPMUFI,  PPMUI_RANGES);
  CoeffMemHwAccess ppmuCVHwAccess(   "PMU_CAL_P,PMU_CAL{44-47}", LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_P, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL, 44, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT, LTXC::PHX_HSI2x::SEG1::HS2::PMU_CAL_CALDAT_OFFSET, 0,         &PpmuCvCalCoeffDefault,    1,          COEFF_LSB_PPMUCV);


  CoeffMemHwProgrCM hsixCMHwProgr("CM_VCAL_OFFSET,CM_VCAL_GAIN", LTXC::PHX_HSI2x::SEG1::HS2::CM_VCAL_OFFSET, LTXC::PHX_HSI2x::SEG1::HS2::CM_VCAL_GAIN);
  ///CoeffMemHwProgrSwing hsixSwingHwProgr("SV3D_SWING_MEM_OFFSET,SV3D_SWING_MEM_GAIN,SV3D_SWING_OFFSET,SV3D_SWING_GAIN", SV3D_SWING_MEM_OFFSET, SV3D_SWING_MEM_GAIN,SV3D_SWING_OFFSET,SV3D_SWING_GAIN);

} // namespace




FactoryCalHSI1X::FactoryCalHSI1X(Core::InstrCal::Characterizer::List &parent, bool loadXml) :
   Core::InstrCal::Branch(parent, "FactoryCal"),
   LoadXml(loadXml),
   FineAdjust(branchList(), "FineAdjust", FaCalFineDefault , aFmtPerGroup, 1 , Core::InstrCal::nullProgrammer()),
   CoarseAdjust(branchList(), "CoarseAdjust", FaCalCoarseDefault, aFmtPerPin, 1, Core::InstrCal::nullProgrammer())
{
}
bool FactoryCalHSI1X::isFactoryCal() const
{
   if(LoadXml)
      return false;
   return true;

}



FactoryCalHSI2X::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Double(parent, "Resistor", 0.0, aFmtPerIrange, RANGEI_MAX, Core::InstrCal::nullProgrammer(), irangeNames)
{
}

const double &FactoryCalHSI2X::Resistor::getDefault(int idx) const
{
  return ResistorDefault[idx];
}

FactoryCalHSI2X::FactoryCalHSI2X(Core::InstrCal::Characterizer::List &parent, bool loadXml) :
  FactoryCalHSI1X(parent, loadXml),
  FineAdjust2(branchList(), "FineAdjust2", FaCalFineDefault , aFmtPerGroup, 1 , Core::InstrCal::nullProgrammer()),
  CoarseAdjust2(branchList(), "CoarseAdjust2", FaCalCoarseDefault, aFmtPerPin, 1, Core::InstrCal::nullProgrammer()),
  dacOverlap     (branchList(), "DacOverlap",      FactoryCalDacOverlapDefault,      aFmtPerPin,  MAX_DUTCHANNELS_PER_BOARD, factoryCalDacOverlapHwAccess),
  adc (branchList(), "Adc", AdcCalCoeffDefault, aFmtPerPin, MAX_DUTCHANNELS_PER_BOARD, Core::InstrCal::nullProgrammer()),
  resistor (branchList()),
  mv (branchList(), "MV",    CalCoeffDefault,          aFmtPerPin, MAX_DUTCHANNELS_PER_BOARD, ppmuMVHwAccess),
  fv (branchList(), "FV",    PpmuFvCalCoeffDefault,    aFmtPerPin, MAX_DUTCHANNELS_PER_BOARD, ppmuFVHwAccess),
  mi (branchList(), "MI",    PpmuMiCalCoeffDefault,    aFmtPerPin, MAX_DUTCHANNELS_PER_BOARD, aFmtPerIrange, RANGEI_MAX, ppmuMIHwAccess,    irangeNames),
  fisrc (branchList(), "FISRC", PpmuFiSrcCalCoeffDefault, aFmtPerPin, MAX_DUTCHANNELS_PER_BOARD, aFmtPerIrange, RANGEI_MAX, ppmuFIsrcHwAccess, irangeNames),
  fisnk (branchList(), "FISNK", PpmuFiSnkCalCoeffDefault, aFmtPerPin, MAX_DUTCHANNELS_PER_BOARD, aFmtPerIrange, RANGEI_MAX, ppmuFIsnkHwAccess, irangeNames),
  cv(branchList(), "CV",    PpmuCvCalCoeffDefault,    aFmtPerPin, MAX_DUTCHANNELS_PER_BOARD, ppmuCVHwAccess),

  cm (branchList(), "CM", LevelsCMDefault, aFmtPerLane, MAX_SERDES_LANES_PER_BOARD, hsixCMHwProgr),
  cmcphy (branchList(), "CMCPHY", LevelsCMDefault, aFmtPerLane, MAX_SERDES_LANES_PER_BOARD, Core::InstrCal::nullProgrammer()),
  swing (branchList(), "Swing", LevelsSwingDefault, aFmtPerLane, MAX_SERDES_LANES_PER_BOARD, aFmtPerMode, 2/*Swing CM Modes*/, Core::InstrCal::nullProgrammer(), swingModeNames),
  vod(branchList(), "Vod", LevelsVodDefault , aFmtPerLane, MAX_SERDES_LANES_PER_BOARD , Core::InstrCal::nullProgrammer()),
  preCal (branchList(), "PreCal", LevelsCMDefault, aFmtPerLane, MAX_SERDES_LANES_PER_BOARD, Core::InstrCal::nullProgrammer()),
  preCalcmcphy (branchList(), "PreCalCMCPHY", LevelsCMDefault, aFmtPerLane, MAX_SERDES_LANES_PER_BOARD, Core::InstrCal::nullProgrammer())
{
}



HSI1xCalData &HSI1xCalData::reference(
  Core::InstrumentInfo const &info,
  int calMode,
  bool isForceReload,
  bool loadXml,
  bool rstCalStruct,
  std::string const & loadFromFileName)
{
  std::lock_guard<std::recursive_mutex> lock(mtx());
  HSI1xCalData *mycal(dynamic_cast<HSI1xCalData *>(findCalTable(info.getSlotId())));
  if (!loadFromFileName.empty()) {
    mycal->loadFromFile(loadFromFileName);
  } else {
  bool changed(true);
  if (!mycal || loadXml || rstCalStruct){
    if(mycal) delete mycal;
    mycal = new HSI1xCalData(info, loadXml);
  }
  else {
    if (PREVIOUS_CALMODE == calMode)
      calMode = mycal->getCalMode();
    changed = (mycal->getCalMode() != calMode);
  }
   
  if (changed || isForceReload) { // <Re>load cal to enter selected calMode.
    mycal->load(calMode); // Read and fill calData structure.
#   ifdef CHARACTERIZER_DEBUG
    std::cout<<std::endl;
    mycal->displayInfo(std::cout);
    std::cout<<std::endl;
#   endif
  }
  }
  return *mycal;
}

double HSI1xCalData::getCalDataRevision() const
{
  return calDataRevision;
}

HSI1xCalData::HSI1xCalData(Core::InstrumentInfo const &iInfo, bool loadXml):
  InstrCal(iInfo),
  factoryCal(branchList(), loadXml)
{
  finalizeConstruction();
}

HSI1xCalData::~HSI1xCalData()
{
}

HSI2xCalData &HSI2xCalData::reference(
  Core::InstrumentInfo const &info,
  int calMode,
  bool isForceReload,
  bool loadXml,
  bool rstCalStruct,
  std::string const & loadFromFileName)
{
  std::lock_guard<std::recursive_mutex> lock(mtx());
  HSI2xCalData *mycal(dynamic_cast<HSI2xCalData *>(findCalTable(info.getSlotId())));
  if (!loadFromFileName.empty()) {
    mycal->loadFromFile(loadFromFileName);
  } else {
  bool changed(true);
  if (!mycal || loadXml || rstCalStruct){
    if(mycal) delete mycal;
    mycal = new HSI2xCalData(info, loadXml);
  }
  else {
    if (PREVIOUS_CALMODE == calMode)
      calMode = mycal->getCalMode();
    changed = (mycal->getCalMode() != calMode);
  }
   
  if (changed || isForceReload) { // <Re>load cal to enter selected calMode.
    mycal->load(calMode); // Read and fill calData structure.
#   ifdef CHARACTERIZER_DEBUG
    std::cout<<std::endl;
    mycal->displayInfo(std::cout);
    std::cout<<std::endl;
#   endif
    }
  }
  return *mycal;
}

double HSI2xCalData::getCalDataRevision() const
{
  return calDataRevision;
}

HSI2xCalData::HSI2xCalData(Core::InstrumentInfo const &iInfo, bool loadXml):
  InstrCal(iInfo),
  factoryCal(branchList(), loadXml)
{
  finalizeConstruction();
}

HSI2xCalData::~HSI2xCalData()
{
}

//Save the Serdes Module relevant data in calfile
void HSI2xCalData::savePatGenModuleData(Core::InstrumentInfo const &info)
{
  Core::Instrument &inst(info.getInstr());
  std::string moduleName(Helios::UTL_HSI_PATTERN_GENERATOR);
  Core::InstrumentModule &module(inst.getModule(moduleName));

  std::string patGenPNHw(module.getId().partName());
  std::string patGenSNHw(module.getId().serialNum());

  // Set dummy values so that the actual PatGen(Serdes Module) part and serial number will be saved
  char dPatGenPNBuff[32] = "0x00000";  
  Core::CalData::Attribute dPatGenPNAttr(tPatGenPN, dPatGenPNBuff);
  factoryCal.FineAdjust.accessElement().setAttribute(dPatGenPNAttr);
  factoryCal.FineAdjust2.accessElement().setAttribute(dPatGenPNAttr);
  char dPatGenSNBuff[32] = "0x00000";
  Core::CalData::Attribute dPatGenSNAttr(tPatGenSN, dPatGenSNBuff);
  factoryCal.FineAdjust.accessElement().setAttribute(dPatGenSNAttr);
  factoryCal.FineAdjust2.accessElement().setAttribute(dPatGenSNAttr);
  char dPlugInBuff[32] = "0x00000";
  Core::CalData::Attribute dPlugInAttr(tPlugIn, dPlugInBuff);
  factoryCal.FineAdjust.accessElement().setAttribute(dPlugInAttr);
  factoryCal.FineAdjust2.accessElement().setAttribute(dPlugInAttr);

  Core::CalData::Attribute patGenPNAttr(tPatGenPN, patGenPNHw.c_str());
  Core::CalData::Attribute patGenSNAttr(tPatGenSN, patGenSNHw.c_str());

  factoryCal.FineAdjust.accessElement().setAttribute(patGenPNAttr);
  factoryCal.FineAdjust.accessElement().setAttribute(patGenSNAttr);
  factoryCal.FineAdjust2.accessElement().setAttribute(patGenPNAttr);
  factoryCal.FineAdjust2.accessElement().setAttribute(patGenSNAttr);

  // Store build name (software version) also.
  const char *tgt = getenv("TARGET_NAME");
  if (tgt && *tgt) {
    Core::CalData::Attribute targetAttr(tRelease, tgt);
      factoryCal.FineAdjust.accessElement().setAttribute(targetAttr);
      factoryCal.FineAdjust2.accessElement().setAttribute(targetAttr);
  }
  else {
    Core::CalData::Attribute targetAttr(tRelease, "Unison");
      factoryCal.FineAdjust.accessElement().setAttribute(targetAttr);
      factoryCal.FineAdjust2.accessElement().setAttribute(targetAttr);
  }

  std::string plugInName = "/diagnostics/tasklibs/hsi1x/";
  std::string plugInNum = "0.0";
  std::vector<std::string> strPlugIns = UTL::Plugin::GetDiagnosticTasklibPaths("hsi1x");

  for (std::vector<std::string>::iterator it = strPlugIns.begin(); it != strPlugIns.end(); ++it) {
    if ((it->find(plugInName) != std::string::npos)) {
      plugInNum = it->substr(it->find(plugInName)+plugInName.length());
      break;
    }
  }

  Core::CalData::Attribute plugInAttr(tPlugIn, plugInNum.c_str());
  factoryCal.FineAdjust.accessElement().setAttribute(plugInAttr);
  factoryCal.FineAdjust2.accessElement().setAttribute(plugInAttr);
}

// Convert the cal data coefficients to integer representation, and return an
// array to the caller.
PPMUArrayOfInt FactoryCalHSI2X::FactoryCalHSI2X::getMvCoefficients(Core::Resource &rsrc)
{
  PPMUArrayOfInt arr;
  arr.setNumCoefficients(ppmuMVHwAccess.getNumCoefficients());
  arr.setArray(ppmuMVHwAccess.getIntegerCoefficients(rsrc, mv, 0));
  return arr;
}
PPMUArrayOfInt FactoryCalHSI2X::FactoryCalHSI2X::getFvCoefficients(Core::Resource &rsrc)
{
  PPMUArrayOfInt arr;
  arr.setNumCoefficients(ppmuFVHwAccess.getNumCoefficients());
  arr.setArray(ppmuFVHwAccess.getIntegerCoefficients(rsrc, fv, 0));
  return arr;
}
PPMUArrayOfInt FactoryCalHSI2X::FactoryCalHSI2X::getMiCoefficients(Core::Resource &rsrc, int iRange)
{
  PPMUArrayOfInt arr;
  arr.setNumCoefficients(ppmuMIHwAccess.getNumCoefficients());
  arr.setArray(ppmuMIHwAccess.getIntegerCoefficients(rsrc, mi, 0));
  return arr;
}
PPMUArrayOfInt FactoryCalHSI2X::FactoryCalHSI2X::getFisrcCoefficients(Core::Resource &rsrc, int iRange)
{
  PPMUArrayOfInt arr;
  arr.setNumCoefficients(ppmuFIsrcHwAccess.getNumCoefficients());
  arr.setArray(ppmuFIsrcHwAccess.getIntegerCoefficients(rsrc, fisrc, 0));
  return arr;
}
PPMUArrayOfInt FactoryCalHSI2X::FactoryCalHSI2X::getFisnkCoefficients(Core::Resource &rsrc, int iRange)
{
  PPMUArrayOfInt arr;
  arr.setNumCoefficients(ppmuFIsnkHwAccess.getNumCoefficients());
  arr.setArray(ppmuFIsnkHwAccess.getIntegerCoefficients(rsrc, fisnk, 0));
  return arr;
}
PPMUArrayOfInt FactoryCalHSI2X::FactoryCalHSI2X::getCvCoefficients(Core::Resource &rsrc)
{
  PPMUArrayOfInt arr;
  arr.setNumCoefficients(ppmuCVHwAccess.getNumCoefficients());
  arr.setArray(ppmuCVHwAccess.getIntegerCoefficients(rsrc, cv, 0));
  return arr;
}

// Coefficient Warning Flag
coeffWarningPrinted& InitCoeffWarning::x0()
{
  static coeffWarningPrinted* coeffWarning0Printed = new coeffWarningPrinted();
  return *coeffWarning0Printed;
}
coeffWarningPrinted& InitCoeffWarning::x1()
{
  static coeffWarningPrinted* coeffWarning1Printed = new coeffWarningPrinted();
  return *coeffWarning1Printed;
}
coeffWarningPrinted& InitCoeffWarning::x2()
{
  static coeffWarningPrinted* coeffWarning2Printed = new coeffWarningPrinted();
  return *coeffWarning2Printed;
}
coeffWarningPrinted& InitCoeffWarning::x3()
{
  static coeffWarningPrinted* coeffWarning3Printed = new coeffWarningPrinted();
  return *coeffWarning3Printed;
}

HSIxCalDataUtil *HSIxCalDataUtil::getInstance()
{
  static HSIxCalDataUtil *instance = 0;

  if (instance == 0) {
    instance = new HSIxCalDataUtil();
  }
  return instance;
}

HSIxCalDataUtil::~HSIxCalDataUtil()
{
  // Do not delete the singleton instance in the destructor (nor from anywhere
  // else).  As a singleton, it is not a significant memory leak.  More
  // importantly, I suspect that deleting it is not thread-safe.
}

unsigned int HSIxCalDataUtil::convertTwosComplement(double coeff, double lsb, unsigned int usedBits)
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

void HSI2xCalData::writePreCalDatatoHw(Core::HWContext &hwc, Core::CalData::Element const &element, HSI2xPreCalBlocksID calId)
{
    switch (calId)
    {
        case SERDES_CM:
            hsixCMHwProgr.writeDataToHw(hwc, element); break;
        default:
            break;
    }
}