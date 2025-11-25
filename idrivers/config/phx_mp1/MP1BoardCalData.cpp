//
// MP1BoardcalData.cpp
// 
// The classes declared here provide access to the calibration data
// for one MP1 board through the Unison XML infrastructure
// 

//#define CHARACTERIZER_DEBUG

#include "MP1BoardCalData.h"
#include "MP1Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "DpcTable.h"  // driver pre-compensation values

#include <iomanip>
#include <cmath> // for lround()
#include <mutex>

using namespace LTXC;
using namespace LTXC::MP1;
using namespace LTXC::PHX_MP1::SEG1;

namespace {
#ifdef MP1_DEBUG
	int showDebug(1);
#else
	int showDebug(0);
#endif

  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
  const double _CalDataRevision (0.1);

  const Core::CalData::Attribute aFmtPerPin   (Core::InstrCal::getFormatAttrName(), "per pin");
  const Core::CalData::Attribute aFmtPerIrange(Core::InstrCal::getFormatAttrName(), "per irange");
  const Core::CalData::Attribute aFmtPerCVregion(Core::InstrCal::getFormatAttrName(), "per CV region");
  const Core::CalData::Attribute aFmtPerDelay (Core::InstrCal::getFormatAttrName(), "per delay");
  const Core::CalData::Attribute aFmtPerPort  (Core::InstrCal::getFormatAttrName(), "per port");
  const Core::CalData::Attribute aFmtPerAdcGain  (Core::InstrCal::getFormatAttrName(), "per adc gain");
  const Core::CalData::Attribute aFmtPerDataAndClk  (Core::InstrCal::getFormatAttrName(), "per Data and Clk");
  const Core::CalData::Attribute aFmtPerIndx  (Core::InstrCal::getFormatAttrName(), "per indx");
  const Core::CalData::Attribute aFmtPerFreq  (Core::InstrCal::getFormatAttrName(), "per frequency");
  const Core::CalData::Attribute aFmtPerSlot  (Core::InstrCal::getFormatAttrName(), "per Slot");
  const Cosmos::PooledString adcGainNames("adcV,adcI");
  const Cosmos::PooledString irangeNames("r4uA,r40uA,r400uA,r4mA,r40mA");
  const Cosmos::PooledString cvRegionNames("upper,lower");
  const Cosmos::PooledString delayNames("fd,fea");
  const Cosmos::PooledString freqNames("f533MHz,f640MHz,f800MHz,f1066MHz");
	// Numeric freq values corresponding to FREQ_533_MHz, FREQ_640_MHz, FREQ_800_MHz, FREQ_1066_MHz
	double const freqValues[] = {
    1.0/(1.875e-09) /*533333333.33*/,
		640000000.0000,
		800000000.0000,
		1.0/(9.375e-10) /*1066666666.67*/};
  // How many partial vernier LSBs make up one UI for bit cell vernier cal.
  int const partialVernierWeight = 64;

  double const norangeValues[]           = {1.0};
  double const rangeIValues[RANGEI_MAX] = {4.0960e-6, 40.960e-6, 409.60e-6, 4.0960e-3, 40.960e-3};
  double const regionCvValues[CV_REGION_MAX] = {1.0, 1.0};
  const double *rangeValues[] = {
    /* NO_RANGES    */ norangeValues,
    /* PPMUI_RANGES */ rangeIValues,
    /* PPMUCV_REGIONS*/regionCvValues
  };

  // MI and CMM ranges are 20% higher than FI ranges, therefore the LSB is 1.2/0x8000
  double const COEFF_GO_LSB[Core::InstrCal::COEFF_GO_MAX] = {5e-9, 1.0 / 0x8000};
  double const COEFF_LSB       [Core::InstrCal::COEFF_MAX] = {6.0/0x8000, 1.0/0x8000, 1.0/0x40000000, 1.0/0x200000000000LL};
  double const COEFF_LSB_PPMUMV[Core::InstrCal::COEFF_MAX] = {3.0/0x8000, 1.0/0x8000, 1.0/0x40000000, 1.0/0x200000000000LL};
  double const COEFF_LSB_PPMUMI[Core::InstrCal::COEFF_MAX] = {1.2/0x8000, 1.0/0x8000, 1.0/0x40000000, 1.0/0x200000000000LL};
  double const COEFF_LSB_PPMUFI[Core::InstrCal::COEFF_MAX] = {1.0/0x8000, 1.0/0x8000, 1.0/0x40000000, 1.0/0x200000000000LL};
  double const COEFF_LSB_PPMUCV[Core::InstrCal::COEFF_GO_MAX] = {4.0/0x100,  1.0/0x8000};

  double const CalCoeffDefaultl[Core::InstrCal::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const CalCoeffDefault(CalCoeffDefaultl, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble const CalCoeffGODefault(CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);

  int const FactoryCalDacOverlapDefaultl[DAC_MAX] = {25, 25, 25};
  Cosmos::ConstArrayOfInt const FactoryCalDacOverlapDefault(FactoryCalDacOverlapDefaultl, DAC_MAX, false);
  double const FactoryCalImpedanceDefault(0.0);
  unsigned const VernierSpanDacDefault(15);

  double const AdcDefault[ADC_GAIN_MAX][Core::InstrCal::COEFF_GO_MAX] = {
    {0.0, 1.0},
    {0.0, 1.0}
  };
  Cosmos::ConstArrayOfDouble const AdcCalCoeffDefault[ADC_GAIN_MAX] = {
    Cosmos::ConstArrayOfDouble(AdcDefault[ADC_GAIN_V], Core::InstrCal::COEFF_GO_MAX, false),
    Cosmos::ConstArrayOfDouble(AdcDefault[ADC_GAIN_I], Core::InstrCal::COEFF_GO_MAX, false)
  };
  double const ADCTransferResistorDefault[RANGEI_MAX] = {100e3, 10e3, 1e3, 100.0, 10.0};

  double const PpmuFvDefault[Core::InstrCal::COEFF_MAX]    = {-0.4496, 0.9414, 0.0, 0.0};//{-0.389, 0.9446, 0.0, 0.0};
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
    Cosmos::ConstArrayOfDouble(PpmuMiDefault[RANGEI_40_mA] , Core::InstrCal::COEFF_MAX, false)
  };
  double const PpmuFiSrcDefault[RANGEI_MAX][Core::InstrCal::COEFF_MAX] = {
    { -2.0436e-7, 0.823110, 0.0, 0.0},
    { -1.8767e-6, 0.818722, 0.0, 0.0},
    { -1.8673e-5, 0.827460, 0.0, 0.0},
    { -1.8978e-4, 0.815199, 0.0, 0.0},
    { -1.9189e-3, 0.822670, 0.0, 0.0},
  };
  Cosmos::ConstArrayOfDouble const PpmuFiSrcCalCoeffDefault[RANGEI_MAX] = {
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_4_uA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_40_uA] , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_400_uA], Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_4_mA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSrcDefault[RANGEI_40_mA] , Core::InstrCal::COEFF_MAX, false)
  };
  double const PpmuFiSnkDefault[RANGEI_MAX][Core::InstrCal::COEFF_MAX] = {
    { -1.9041e-7, 0.813590, 0.0, 0.0},
    { -1.7712e-6, 0.811348, 0.0, 0.0},
    { -1.7850e-5, 0.819960, 0.0, 0.0},
    { -1.7775e-4, 0.806003, 0.0, 0.0},
    { -1.7841e-3, 0.808660, 0.0, 0.0},
  };
  Cosmos::ConstArrayOfDouble const PpmuFiSnkCalCoeffDefault[RANGEI_MAX] = {
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_4_uA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_40_uA] , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_400_uA], Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_4_mA]  , Core::InstrCal::COEFF_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuFiSnkDefault[RANGEI_40_mA] , Core::InstrCal::COEFF_MAX, false)
  };
  double const PpmuCvDefault[CV_REGION_MAX][Core::InstrCal::COEFF_GO_MAX] = {
     {0.20, 0.89},//upper
     {0.11, 0.86} //lower
  };
  Cosmos::ConstArrayOfDouble const PpmuCvCalCoeffDefault[CV_REGION_MAX] = {
    Cosmos::ConstArrayOfDouble(PpmuCvDefault[CV_UPPER], Core::InstrCal::COEFF_GO_MAX, false),
    Cosmos::ConstArrayOfDouble(PpmuCvDefault[CV_LOWER], Core::InstrCal::COEFF_GO_MAX, false)
  };

  double const LevelsDvhDefault[Core::InstrCal::COEFF_MAX] = {-0.6019, 1.024, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const LevelsDvhCalCoeffDefault(LevelsDvhDefault, Core::InstrCal::COEFF_MAX, false);
  double const LevelsDvlDefault[Core::InstrCal::COEFF_MAX] = {-0.6019, 1.024, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const LevelsDvlCalCoeffDefault(LevelsDvlDefault, Core::InstrCal::COEFF_MAX, false);
  double const LevelsCvDefault[Core::InstrCal::COEFF_MAX]  = {-0.44, 0.95, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const LevelsCvCalCoeffDefault(LevelsCvDefault, Core::InstrCal::COEFF_MAX, false);
  double const LevelsVttDefault[Core::InstrCal::COEFF_MAX] = {-0.6019, 1.024, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const LevelsVttCalCoeffDefault(LevelsVttDefault, Core::InstrCal::COEFF_MAX, false);

  double const TimingDeskewDriveDefault(0.0);

 //Each of these two values cover both FEA and FD.  Default = 0x3CFF or 15615
  double const TimingDeskewEnableDefault((0xF << PAT::PE_CH_EN_DLY_EN_FEA_OFFSET) | (0xFF << PAT::PE_CH_EN_DLY_EN_FD_OFFSET));
  double const TimingDeskewCompareDefault((0xF << PAT::PE_CH_CMP_DLY_CA_FEA_OFFSET) | (0xFF << PAT::PE_CH_CMP_DLY_CA_FD_OFFSET));

  double const TimingDeskewDrivePortDefault(0x800); // clock and data pins. Total 14 per board. Tx Port to port skew
  double const TimingDeskewComparePortDefault(0x800); //Compare adjust for port2port. Total 7 per board. Rx Port to port skew
  double const TimingDeskewSlotOffsetDefault(0.0);
  double const TimingDeskewT0OffsetCmDefault(0.0);
  double const TimingDriveCreepDefault(207.0);

  int const dfltLvlSwingxCMM_FD(0x0);
  int const dfltLvlSwingxCMM_FEA(0xF);
  int const MAX_LVLSWINGXCMM_IDX (128);
  double  dvSwing=((double)(dfltLvlSwingxCMM_FD|(dfltLvlSwingxCMM_FEA<<PAT::LVL_SWINGXCMM_SW_FEA_PP_OFFSET)));
  double const dfltLvlSwingxCMM[MAX_LVLSWINGXCMM_IDX]={dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing, //16
                                                       dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing, //32
                                                       dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing, //48
                                                       dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing, //64
                                                       dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing, //80
                                                       dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing, //96
                                                       dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing, //112
                                                       dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing,dvSwing}; //128
  
  Cosmos::ConstArrayOfDouble const TimingDeskewLVLSWINGXCMM (dfltLvlSwingxCMM, MAX_LVLSWINGXCMM_IDX, false);

  int const fixtureCalPortToPortDefault(0x0);
	int const rxClkDlyOsDefault(0);

  double const TimingClockVernierCalDefaultl[CK_VERN_CAL_MAX] = { 1111.0, 5.0e-12 };  //0x457
  Cosmos::ConstArrayOfDouble const TimingClockVernierCalDefault(TimingClockVernierCalDefaultl, CK_VERN_CAL_MAX, false);

  double const TimingBitCellVern0TxDefaultl[BITCELL_VERN0_MAX] = {1.0, 5.0 };
  Cosmos::ConstArrayOfDouble const TimingBitCellVern0TxDefault(TimingBitCellVern0TxDefaultl, BITCELL_VERN0_MAX, false);

	// Span is measured here in seconds per LSB.
  double const rawDefaultVernierSpan[1] = { 2.5e-12 };
  Cosmos::ConstArrayOfDouble const defaultVernierSpan (rawDefaultVernierSpan, 1 /*size*/, false);

  double const TimingBitCellVern0RxDefaultl[BITCELL_VERN0_MAX] = {9.0, 46.0 };  //0x2E
  Cosmos::ConstArrayOfDouble const TimingBitCellVern0RxDefault(TimingBitCellVern0RxDefaultl, BITCELL_VERN0_MAX, false);

  double const TimingBitCellPhaserModDefaultl[Core::InstrCal::COEFF_GO_MAX] = { 216.0, 0.0 };  //0xD8
  Cosmos::ConstArrayOfDouble const TimingBitCellPhaserModDefault(TimingBitCellPhaserModDefaultl, Core::InstrCal::COEFF_GO_MAX, false);

  double const TimingClkDivOffsetDefault(29.0);  //0x1D

  int const rawDefaultPhaseAlign[1] = { 0 };
  Cosmos::ConstArrayOfInt const defaultPhaseAlign (rawDefaultPhaseAlign, 1, false);

  int const rawDefaultDataAlign[1] = { 0 };
  Cosmos::ConstArrayOfInt const defaultDataAlign (rawDefaultDataAlign, 1, false);

  // Adjuster Hardware accesses
  class FactoryCalDacOverlapHwAccess : public Core::InstrCal::HwProgrammer
  {
  public:
    FactoryCalDacOverlapHwAccess(): HwProgrammer("DAC_F[0-2]_OVERLAP") {}
    virtual ~FactoryCalDacOverlapHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  };
  FactoryCalDacOverlapHwAccess factoryCalDacOverlapHwAccess;

  class VernierSpanDacHwAccess : public Core::InstrCal::HwProgrammer
  {
  public:
    VernierSpanDacHwAccess(): HwProgrammer("PE_CEN_FN_DLY_DAC_CTL") {}
    virtual ~VernierSpanDacHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);

  private:
  };
  VernierSpanDacHwAccess vernierSpanDACHwAccess;

  class FactoryCalImpedanceHwAccess : public Core::InstrCal::HwProgrammer
  {
  public:
    FactoryCalImpedanceHwAccess(): HwProgrammer("PE_CH_ANALOG_CTL") {}
    virtual ~FactoryCalImpedanceHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  };
  FactoryCalImpedanceHwAccess factoryCalImpedanceHwAccess;

  class CoeffMemHwAccess : public Core::InstrCal::HwProgrammer
  {
    // This class is used for: ADC_CAL, PMU_CAL, and LVL_CAL
  public:
    CoeffMemHwAccess(char const *name, unsigned int funcAddr, unsigned int funcData,
                     unsigned int valAddr, unsigned int valDataMask, unsigned int valDataOffset,
                     unsigned int dimSizeOuter = 0, Cosmos::ConstArrayOfDouble const *const defaults = &CalCoeffDefault, unsigned int defaultsSize = 1,
                     double const lsbs[] = COEFF_LSB,
                     MP1::RangeType range_type = MP1::NO_RANGES,
                     unsigned int dimSizeInner = Core::InstrCal::COEFF_MAX) :
      HwProgrammer(name), funcAddr(funcAddr), funcData(funcData),
      valAddr(valAddr), valDataMask(valDataMask), valDataOffset(valDataOffset),
      dimSizeOuter(dimSizeOuter), defaults((!defaults) ? &CalCoeffDefault : defaults), defaultsSize(defaultsSize),
      lsbs(lsbs), rangeType(range_type), dimSizeInner(dimSizeInner)
    {}
    virtual ~CoeffMemHwAccess() {}

    void writeDefaultsToHw(Core::HWContext &hwc) {

#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwAccess::writeDefaultsToHw " << getName();
      if (rangeType != NO_RANGES) {
        std::cout << " Ranges: " << irangeNames;
      }
      std::cout << std::endl;
#endif

      Core::Register &reg(hwc.getRegister());
      const double *rangeArray = rangeValues[rangeType];

      for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
        Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        reg.write(funcAddr, valAddr); // auto-increment
        int odx(0);
        do { // loop 2nd dimension: irange, delay...

          double fullScaleValue = rangeArray[odx];

#ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcData << std::dec << ", Default[";
          if (dimSizeOuter) {
              std::cout << std::setw(2) << odx << "][";
          }
          std::cout << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName() << "]";
          if (dimSizeInner > 1)
            std::cout << "[C0-C" << (dimSizeInner - 1) << "]";
          std::cout << "={";
#endif

          Cosmos::ConstArrayOfDouble const &coeffs(defaults[(defaultsSize <= odx) ? 0 : odx]);
          for (int idx(0); idx < dimSizeInner; ++idx) { // C0-Cx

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
                if ((value > 65535) || (value < 0)) {
                    int slot = itr.getSlotId();
                    std::ostringstream msg;
                    msg << "MP1  CoeffMemHwAccess::writeDefaultsToHw " << getName()
                        << " P=" << (valAddr + odx) << " Math overflow converting coefficient C" << idx << " from "
                        << coeffs[idx]
                        << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                        << " for slot " << slot << ", chan " << itr.getInstrRelativeId();
#if defined(DEBUG)
                    if (!InitCoeffWarning::x0()[slot]) {
                        std::cout << "Warning: " << msg.str() << std::endl;
                        InitCoeffWarning::x0()[slot] = true;
                    }
#endif
                    // COSMOS_THROW(Cosmos::RuntimeError, "Register Coefficient Overflow error", msg.str());
                    if (value > 65535) value = 65535;
                    if (value < 0    ) value = 0;
                }
            }
            else {
                if ((value > 32767) || (value < -32768)) {
                    int slot = itr.getSlotId();
                    std::ostringstream msg;
                    msg << "MP1  CoeffMemHwAccess::writeDefaultsToHw " << getName()
                        << " P=" << (valAddr + odx) << " Math overflow converting coefficient C" << idx << " from " 
                        << coeffs[idx]
                        << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                        << " for slot " << slot << ", chan " << itr.getInstrRelativeId();
#if defined(DEBUG)
                    if (!InitCoeffWarning::x1()[slot]) {
                        std::cout << "Warning: " << msg.str() << std::endl;
                        InitCoeffWarning::x1()[slot] = true;
                    }
#endif
                    // COSMOS_THROW(Cosmos::RuntimeError, "Register Coefficient Overflow error", msg.str());
                    if (value >  32767) value =  32767;
                    if (value < -32768) value = -32768;
                }
            }

            unsigned int regValue(valDataMask & (value << valDataOffset)); // 16-bit unsigned, -1 = 0x0000FFFF (before shifting)
            reg.write(funcData, regValue);

#ifdef CHARACTERIZER_DEBUG
            if ((idx == 2) || (idx == 3)) {
              std::cout << "C" << idx << "=" << coeffs[idx] << " ";
            }
            std::cout << "0x" << std::hex << regValue << std::dec << "(" << coeff << "/lsb=" << reg_lsb << ((idx < dimSizeInner - 1) ? "), " : ")");
#endif
          } // end for(idx)
#ifdef CHARACTERIZER_DEBUG
          std::cout << "}" << std::endl;
#endif
        } while (++odx < dimSizeOuter);
      } // end for(itr)
    } // end writeDefaultsToHw()

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element) {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwAccess::writeDataToHw " << getName() << ' ' << element.name();
      if (rangeType != NO_RANGES) {
        std::cout << " Ranges: " << irangeNames;
      }
      std::cout << std::endl;
#endif

      Core::Register &reg(hwc.getRegister());
      const double *rangeArray = rangeValues[rangeType];

      for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
        Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        reg.write(funcAddr, valAddr); // auto-increment
        int odx(0);
        do { // loop 2nd dimension: irange, delay...

          double fullScaleValue = rangeArray[odx];

#ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcData << std::dec << ", " << element.name() << "[";
          if (dimSizeOuter) {
            std::cout << std::setw(2) << odx << "][";
          }
          std::cout << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName() << "]";
          if (dimSizeInner > 1)
            std::cout << "[C0-C" << (dimSizeInner - 1) << "]";
          std::cout << "={";
#endif

          Core::CalData::Element const &dataElem(((dimSizeOuter) ? element[odx] : element)[itr.getInstrRelativeId()]);
          for (int idx(0); idx < dimSizeInner; ++idx) { // C0-Cx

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
                if ((value > 65535) || (value < 0)) {
                    int slot = itr.getSlotId();
                    std::ostringstream msg;
                    msg << "MP1  CoeffMemHwAccess::writeDataToHw " << getName()
                        << " P=" << (valAddr + odx) << " Math overflow converting coefficient C" << idx << " from "
                        << dataElem.getD(idx)
                        << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                        << " for slot " << slot << ", chan " << itr.getInstrRelativeId();
#if defined(DEBUG)
                    if (!InitCoeffWarning::x2()[slot]) {
                        std::cout << "Warning: " << msg.str() << std::endl;
                        InitCoeffWarning::x2()[slot] = true;
                    }
#endif
                    // COSMOS_THROW(Cosmos::RuntimeError, "Register Coefficient Overflow error", msg.str());
                    if (value > 65535) value = 65535;
                    if (value < 0    ) value = 0;
                }
            }
            else {
                if ((value > 32767) || (value < -32768)) {
                    int slot = itr.getSlotId();
                    std::ostringstream msg;
                    msg << "MP1  CoeffMemHwAccess::writeDataToHw " << getName()
                        << " P=" << (valAddr + odx) << " Math overflow converting coefficient C" << idx << " from "
                        << dataElem.getD(idx)
                        << " to register value 0x" << std::hex << value << std::dec << " (" << value << ")"
                        << " for slot " << slot << ", chan " << itr.getInstrRelativeId();
#if defined(DEBUG)
                    if (!InitCoeffWarning::x3()[slot]) {
                        std::cout << "Warning: " << msg.str() << std::endl;
                        InitCoeffWarning::x3()[slot] = true;
                    }
#endif
                    // COSMOS_THROW(Cosmos::RuntimeError, "Register Coefficient Overflow error", msg.str());
                    if (value >  32767) value =  32767;
                    if (value < -32768) value = -32768;
                }
            }

            unsigned int regValue(valDataMask & (value << valDataOffset)); // 16-bit unsigned, -1 = 0x0000FFFF (before shifting)
            reg.write(funcData, regValue);

#ifdef CHARACTERIZER_DEBUG
            if ((idx == 2) || (idx == 3)) {
              std::cout << "C" << idx << "=" << dataElem.getD(idx) << " ";
            }
            std::cout << "0x" << std::hex << regValue << std::dec << "(" << coeff << "/lsb=" << reg_lsb << ((idx < dimSizeInner - 1) ? "), " : ")");
#endif
          } // end for (idx)
#ifdef CHARACTERIZER_DEBUG
          std::cout << "}" << std::endl;
#endif
        } while (++odx < dimSizeOuter);
      } // end for (itr)
    } // end writeDataToHw()

  // Convert the cal data coefficients to integer representation, and return
  // an array to the caller.
  // Args:
  //  rsrc        - expecing a single-pin MP1 resource.
  //  doubleArray - the cal data (the floating-pt coefficients) for that pin
  //  iRange      - the current range, if applicable, zero otherwise.
  Cosmos::ArrayOfInt getIntegerCoefficients(Core::Resource const &rsrc, Core::InstrCal::DArray const &doubleArray, int iRange)
  {
#ifdef CHARACTERIZER_DEBUG
    std::cout << __PRETTY_FUNCTION__ << getName();
#endif

    const double *rangeArray = rangeValues[rangeType];
    Cosmos::ArrayOfInt intArray(Core::InstrCal::COEFF_MAX /*size*/);

    // TODO:  ResourcePusher probably not necessary, because this function
    // does not read/write hardware.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    int odx(iRange);
    { // loop 2nd dimension: irange, delay...
      double fullScaleValue = rangeArray[odx];

#ifdef CHARACTERIZER_DEBUG
      std::cout << "  wr 0x" << std::hex << funcData << std::dec << ", " << "[";
      if (dimSizeOuter) {  // == 0 for single-range, or else # of ranges
        std::cout << std::setw(2) << odx << "][";
      }
      std::cout << std::setw(2) << rsrc.getInstrRelativeId() << ":" << rsrc->getName() << "]";
      if (dimSizeInner > 1)  // number of coefficients, e.g. C0 - C3
        std::cout << "[C0-C" << (dimSizeInner - 1) << "]";
      std::cout << "={";
#endif

      Core::CalData::Element const &e(doubleArray.getElement());
      Core::CalData::Element const &dataElem(((dimSizeOuter) ? e[odx] : e)[rsrc.getInstrRelativeId()]);
      // Interate through (up to) 4 coefficients, C0 - C3
      for (int idx(0); idx < dimSizeInner; ++idx) { // C0-Cx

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
        unsigned int regValue(valDataMask & (value << valDataOffset)); // 16-bit unsigned, -1 = 0x0000FFFF (before shifting)

#ifdef CHARACTERIZER_DEBUG
        if ((idx == 2) || (idx == 3)) {
          std::cout << "C" << idx << "=" << dataElem.getD(idx) << " ";
        }
        std::cout << "0x" << std::hex << regValue << std::dec << "(" << coeff << "/lsb=" << reg_lsb << ((idx < dimSizeInner - 1) ? "), " : ")");
#endif
      } // end for (idx)
#ifdef CHARACTERIZER_DEBUG
      std::cout << "}" << std::endl;
#endif
    } ;  // iRange loop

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

  //                                           name                func_addr      func_data    PTR      valDataMask             valDataOffset        dimOuter           defaults           def Size         lsbs        rng Type        dimInner
  //                                 --------------------------  --------------  ------------  --- -------------------  -------------------------- -----------  ------------------------  ----------  ----------------  --------        --------
  CoeffMemHwAccess ppmuMVHwAccess(   "ADC_CAL_P,ADC_CAL{0-3}",   PAT::ADC_CAL_P, PAT::ADC_CAL,  0, PAT::ADC_CAL_CALDAT, PAT::ADC_CAL_CALDAT_OFFSET, 0,         &CalCoeffDefault,          1,          COEFF_LSB_PPMUMV);
  CoeffMemHwAccess ppmuFVHwAccess(   "PMU_CAL_P,PMU_CAL{0-3}",   PAT::PMU_CAL_P, PAT::PMU_CAL,  0, PAT::PMU_CAL_CALDAT, PAT::PMU_CAL_CALDAT_OFFSET, 0,         &PpmuFvCalCoeffDefault);
  CoeffMemHwAccess ppmuMIHwAccess(   "ADC_CAL_P,ADC_CAL{4-23}",  PAT::ADC_CAL_P, PAT::ADC_CAL,  4, PAT::ADC_CAL_CALDAT, PAT::ADC_CAL_CALDAT_OFFSET, RANGEI_MAX, PpmuMiCalCoeffDefault,    RANGEI_MAX, COEFF_LSB_PPMUMI,  PPMUI_RANGES);
  CoeffMemHwAccess ppmuFIsrcHwAccess("PMU_CAL_P,PMU_CAL{4-23}",  PAT::PMU_CAL_P, PAT::PMU_CAL,  4, PAT::PMU_CAL_CALDAT, PAT::PMU_CAL_CALDAT_OFFSET, RANGEI_MAX, PpmuFiSrcCalCoeffDefault, RANGEI_MAX, COEFF_LSB_PPMUFI,  PPMUI_RANGES);
  CoeffMemHwAccess ppmuFIsnkHwAccess("PMU_CAL_P,PMU_CAL{24-43}", PAT::PMU_CAL_P, PAT::PMU_CAL, 24, PAT::PMU_CAL_CALDAT, PAT::PMU_CAL_CALDAT_OFFSET, RANGEI_MAX, PpmuFiSnkCalCoeffDefault, RANGEI_MAX, COEFF_LSB_PPMUFI,  PPMUI_RANGES);
  CoeffMemHwAccess ppmuCVHwAccess(   "PMU_CAL_P,PMU_CAL{44-47}", PAT::PMU_CAL_P, PAT::PMU_CAL, 44, PAT::PMU_CAL_CALDAT, PAT::PMU_CAL_CALDAT_OFFSET,CV_REGION_MAX,PpmuCvCalCoeffDefault,   CV_REGION_MAX,   COEFF_LSB_PPMUCV, PPMUCV_REGIONS, Core::InstrCal::COEFF_GO_MAX);

  CoeffMemHwAccess levelDVHHwAccess( "LVL_CAL_P,LVL_CAL{0-3}",   PAT::LVL_CAL_P, PAT::LVL_CAL,  0, PAT::LVL_CAL_CALDAT, PAT::LVL_CAL_CALDAT_OFFSET, 0,         &LevelsDvhCalCoeffDefault);
  CoeffMemHwAccess levelDVLHwAccess( "LVL_CAL_P,LVL_CAL{4-7}",   PAT::LVL_CAL_P, PAT::LVL_CAL,  4, PAT::LVL_CAL_CALDAT, PAT::LVL_CAL_CALDAT_OFFSET, 0,         &LevelsDvlCalCoeffDefault);
  CoeffMemHwAccess levelCVHwAccess(  "LVL_CAL_P,LVL_CAL{12-15}", PAT::LVL_CAL_P, PAT::LVL_CAL, 12, PAT::LVL_CAL_CALDAT, PAT::LVL_CAL_CALDAT_OFFSET, 0,         &LevelsCvCalCoeffDefault);
  CoeffMemHwAccess levelVTTHwAccess( "LVL_CAL_P,LVL_CAL{8-11}",  PAT::LVL_CAL_P, PAT::LVL_CAL,  8, PAT::LVL_CAL_CALDAT, PAT::LVL_CAL_CALDAT_OFFSET, 0,         &LevelsVttCalCoeffDefault);

  class LevelAnalogInHwAccess : public Core::InstrCal::HwProgrammer
  {
  public:
    LevelAnalogInHwAccess(): HwProgrammer("EXT_DAC_C[0-1]") {}
    virtual ~LevelAnalogInHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  };
  LevelAnalogInHwAccess levelAnalogInHwAccess;

  // Adjuster Hardware accesses
  class TimingClockVernierCalHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingClockVernierCalHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regOffs):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regOffs(regOffs) {}
    virtual ~TimingClockVernierCalHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  private:
      unsigned int m_regAddr;
      unsigned int m_regMask;
      unsigned int m_regOffs;
  };

  // Adjuster Hardware accesses
  class TimingDataVernierCalHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingDataVernierCalHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regOffs):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regOffs(regOffs) {}
    virtual ~TimingDataVernierCalHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  private:
      unsigned int m_regAddr;
      unsigned int m_regMask;
      unsigned int m_regOffs;
  };

  TimingDataVernierCalHwAccess timingDataVernierTXHwAccess("TX_PE_CLK_DLY_ADJ", PAT::TX_PE_CLK_DLY_ADJ, PAT::TX_PE_CLK_DLY_ADJ_VAL, PAT::TX_PE_CLK_DLY_ADJ_VAL_OFFSET);
  TimingClockVernierCalHwAccess timingClockVernierATXHwAccess("TX_PE_CLK_DLY_ADJ", PAT::TX_PE_CLK_DLY_ADJ, PAT::TX_PE_CLK_DLY_ADJ_VAL, PAT::TX_PE_CLK_DLY_ADJ_VAL_OFFSET);
  TimingDataVernierCalHwAccess timingDataVernierRXHwAccess("RX_PE_CLK_DLY_ADJ", PAT::RX_PE_CLK_DLY_ADJ, PAT::RX_PE_CLK_DLY_ADJ_VAL, PAT::RX_PE_CLK_DLY_ADJ_VAL_OFFSET);

  class TimingClockVernierTrefHwAccess : public Core::InstrCal::HwProgrammer
  {
  public:
    TimingClockVernierTrefHwAccess(): HwProgrammer("TREF_DLY_GAIN,TREF_DLY_OS") {}
    virtual ~TimingClockVernierTrefHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  };
  TimingClockVernierTrefHwAccess timingClockVernierTrefHwAccess;

  //===============
  //Bit Cell Vernier0 class definitions
  //===============

  // Adjuster Hardware accesses
  class TimingBitCellVern0TxHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingBitCellVern0TxHwAccess(const char *name,
				 unsigned int bitShiftAddr, unsigned int bitShiftMask, unsigned int bitShiftOffs,
				 unsigned int phaseAddr, unsigned int phaseMask, unsigned int phaseOffs):
	  HwProgrammer(name),
	  m_bitShiftAddr(bitShiftAddr),
	  m_bitShiftMask(bitShiftMask),
	  m_bitShiftOffs(bitShiftOffs),
	  m_phaseAddr(phaseAddr),
	  m_phaseMask(phaseMask),
	  m_phaseOffs(phaseOffs)
	  , m_targetFreq(freqValues[FREQ_533_MHz])
		{}
    virtual ~TimingBitCellVern0TxHwAccess() {}
	  void setTargetFrequency(double f) {m_targetFreq = f;}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  private:
      unsigned int m_bitShiftAddr;  //Whole UI part of Vern0
      unsigned int m_bitShiftMask;
      unsigned int m_bitShiftOffs;
      unsigned int m_phaseAddr;  //Partial UI part of Vern0
      unsigned int m_phaseMask;
      unsigned int m_phaseOffs;
      double m_targetFreq;
  };

  // Adjuster Hardware accesses
  class TimingBitCellVern0AtxHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingBitCellVern0AtxHwAccess(const char *name,
				 unsigned int bitShiftAddr, unsigned int bitShiftMask, unsigned int bitShiftOffs,
				 unsigned int phaseAddr, unsigned int phaseMask, unsigned int phaseOffs):
	  HwProgrammer(name),
	  m_bitShiftAddr(bitShiftAddr),
	  m_bitShiftMask(bitShiftMask),
	  m_bitShiftOffs(bitShiftOffs),
	  m_phaseAddr(phaseAddr),
	  m_phaseMask(phaseMask),
	  m_phaseOffs(phaseOffs)
	  , m_targetFreq(freqValues[FREQ_533_MHz])
		{}
    virtual ~TimingBitCellVern0AtxHwAccess() {}
	  void setTargetFrequency(double f) {m_targetFreq = f;}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  private:
      unsigned int m_bitShiftAddr;  //Whole UI part of Vern0
      unsigned int m_bitShiftMask;
      unsigned int m_bitShiftOffs;
      unsigned int m_phaseAddr;  //Partial UI part of Vern0
      unsigned int m_phaseMask;
      unsigned int m_phaseOffs;
      double m_targetFreq;
  };

  // Adjuster Hardware accesses
  class TimingBitCellVern0RxHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingBitCellVern0RxHwAccess(const char *name,
				 unsigned int bitShiftAddr, unsigned int bitShiftMask, unsigned int bitShiftOffs,
				 unsigned int phaseAddr, unsigned int phaseMask, unsigned int phaseOffs):
	  HwProgrammer(name),
	  m_bitShiftAddr(bitShiftAddr),
	  m_bitShiftMask(bitShiftMask),
	  m_bitShiftOffs(bitShiftOffs),
	  m_phaseAddr(phaseAddr),
	  m_phaseMask(phaseMask),
	  m_phaseOffs(phaseOffs)
	  , m_targetFreq(freqValues[FREQ_533_MHz])
		{}
    virtual ~TimingBitCellVern0RxHwAccess() {}
	  void setTargetFrequency(double f) {m_targetFreq = f;}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  private:
      unsigned int m_bitShiftAddr;  //Whole UI part of Vern0
      unsigned int m_bitShiftMask;
      unsigned int m_bitShiftOffs;
      unsigned int m_phaseAddr;  //Partial UI part of Vern0
      unsigned int m_phaseMask;
      unsigned int m_phaseOffs;
      double m_targetFreq;
  };

  TimingBitCellVern0TxHwAccess timingBitCellVern0TxHwAccess("PE_TX_BIT_SHIFT, PE_TX_PHASE",
							  PAT::PE_TX_BIT_SHIFT, PAT::PE_TX_BIT_SHIFT_VAL, PAT::PE_TX_BIT_SHIFT_VAL_OFFSET,
							  PAT::PE_TX_PHASE, PAT::PE_TX_PHASE_VAL, PAT::PE_TX_PHASE_VAL_OFFSET);
  TimingBitCellVern0AtxHwAccess timingBitCellVern0AtxHwAccess("PE_TX_BIT_SHIFT, PE_TX_PHASE",
							  PAT::PE_TX_BIT_SHIFT, PAT::PE_TX_BIT_SHIFT_VAL, PAT::PE_TX_BIT_SHIFT_VAL_OFFSET,
							  PAT::PE_TX_PHASE, PAT::PE_TX_PHASE_VAL, PAT::PE_TX_PHASE_VAL_OFFSET);
  TimingBitCellVern0RxHwAccess timingBitCellVern0RxHwAccess("PE_RX_BIT_SHIFT, PE_RX_PHASE",
							  PAT::PE_RX_BIT_SHIFT, PAT::PE_RX_BIT_SHIFT_VAL, PAT::PE_RX_BIT_SHIFT_VAL_OFFSET,
							  PAT::PE_RX_PHASE, PAT::PE_RX_PHASE_VAL, PAT::PE_RX_PHASE_VAL_OFFSET);

  //===============
  //Bit Cell Phaser Mod class definitions
  //===============

  // Adjuster Hardware accesses
  class TimingBitCellPhaserModTxHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingBitCellPhaserModTxHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regOffs):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regOffs(regOffs)
	  , m_targetFreq(freqValues[FREQ_533_MHz])
		{}
    virtual ~TimingBitCellPhaserModTxHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
	  void setTargetFrequency(double f) {m_targetFreq = f;}
  private:
      unsigned int m_regAddr;
      unsigned int m_regMask;
      unsigned int m_regOffs;
      double m_targetFreq;
  };

  // Adjuster Hardware accesses
  class TimingBitCellPhaserModAtxHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingBitCellPhaserModAtxHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regOffs):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regOffs(regOffs)
	  , m_targetFreq(freqValues[FREQ_533_MHz])
		{}
    virtual ~TimingBitCellPhaserModAtxHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
	  void setTargetFrequency(double f) {m_targetFreq = f;}
  private:
      unsigned int m_regAddr;
      unsigned int m_regMask;
      unsigned int m_regOffs;
      double m_targetFreq;
  };

  // Adjuster Hardware accesses
  class TimingBitCellPhaserModRxHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingBitCellPhaserModRxHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regOffs):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regOffs(regOffs)
	  , m_targetFreq(freqValues[FREQ_533_MHz])
		{}
    virtual ~TimingBitCellPhaserModRxHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
	  void setTargetFrequency(double f) {m_targetFreq = f;}
  private:
      unsigned int m_regAddr;
      unsigned int m_regMask;
      unsigned int m_regOffs;
      double m_targetFreq;
  };

  TimingBitCellPhaserModTxHwAccess timingBitCellPhaserModTxHwAccess("TX_PE_PHASE_ADJ", PAT::TX_PE_PHASE_ADJ, PAT::TX_PE_PHASE_ADJ_VAL, PAT::TX_PE_PHASE_ADJ_VAL_OFFSET);
  TimingBitCellPhaserModAtxHwAccess timingBitCellPhaserModAtxHwAccess("TX_PE_PHASE_ADJ", PAT::TX_PE_PHASE_ADJ, PAT::TX_PE_PHASE_ADJ_VAL, PAT::TX_PE_PHASE_ADJ_VAL_OFFSET);
  TimingBitCellPhaserModRxHwAccess timingBitCellPhaserModRxHwAccess("RX_PE_PHASE_ADJ", PAT::RX_PE_PHASE_ADJ, PAT::RX_PE_PHASE_ADJ_VAL, PAT::RX_PE_PHASE_ADJ_VAL_OFFSET);

  //===============
  //Clock Vernier Divider Offset class definitions
  //===============
  // Adjuster Hardware accesses
  class TimingClkDivOffsetDataHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingClkDivOffsetDataHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regOffs):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regOffs(regOffs) {}
    virtual ~TimingClkDivOffsetDataHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  private:
      unsigned int m_regAddr;
      unsigned int m_regMask;
      unsigned int m_regOffs;
  };

  // Adjuster Hardware accesses
  class TimingClkDivOffsetClockHwAccess  : public Core::InstrCal::HwProgrammer
  {
  public:
      TimingClkDivOffsetClockHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regOffs):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regOffs(regOffs) {}
    virtual ~TimingClkDivOffsetClockHwAccess() {}

    void writeDefaultsToHw(Core::HWContext&);
    void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
  private:
      unsigned int m_regAddr;
      unsigned int m_regMask;
      unsigned int m_regOffs;
  };

  TimingClkDivOffsetDataHwAccess  timingClkDivOffsetTxHwAccess("TX_CLK_DIV_OS", PAT::TX_CLK_DIV_OS, PAT::TX_CLK_DIV_OS_VAL, PAT::TX_CLK_DIV_OS_VAL_OFFSET);
  TimingClkDivOffsetClockHwAccess timingClkDivOffsetAtxHwAccess("TX_CLK_DIV_OS", PAT::TX_CLK_DIV_OS, PAT::TX_CLK_DIV_OS_VAL, PAT::TX_CLK_DIV_OS_VAL_OFFSET);
  TimingClkDivOffsetDataHwAccess  timingClkDivOffsetRxHwAccess("RX_CLK_DIV_OS", PAT::RX_CLK_DIV_OS, PAT::RX_CLK_DIV_OS_VAL, PAT::RX_CLK_DIV_OS_VAL_OFFSET);

// Adjuster Hardware accesses
class TimingSkewHwAccess : public Core::InstrCal::HwProgrammer
{
public:
  TimingSkewHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regWe, double defaultVal):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regWe(regWe),
    m_default(defaultVal) {}
  virtual ~TimingSkewHwAccess() {}
  
  void writeDefaultsToHw(Core::HWContext&);
  void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
private:
  unsigned int m_regAddr;
  unsigned int m_regMask;
  unsigned int m_regWe;
  double       m_default;  
};

TimingSkewHwAccess timingSkewTxHwAccess("TX_PIN2PIN_DESKEW",
                                        PAT::TX_PIN2PIN_DESKEW,
                                        PAT::TX_PIN2PIN_DESKEW_VAL,  //regMask
                                        0,                      // regWe
                                        TimingDeskewDriveDefault );

TimingSkewHwAccess timingSkewEnHwAccess("PE_CH_EN_DLY",
                                        PAT::PE_CH_EN_DLY,
                                        PAT::PE_CH_EN_DLY_EN_FD    | PAT::PE_CH_EN_DLY_EN_FEA,  //regMask
                                        PAT::PE_CH_EN_DLY_EN_FD_WE | PAT::PE_CH_EN_DLY_EN_FEA_WE, // regWe
                                        TimingDeskewEnableDefault);

TimingSkewHwAccess timingSkewRxHwAccess("PE_CH_CMP_DLY",
                                        PAT::PE_CH_CMP_DLY,
                                        PAT::PE_CH_CMP_DLY_CA_FD    | PAT::PE_CH_CMP_DLY_CA_FEA,  //regMask
                                        PAT::PE_CH_CMP_DLY_CA_FD_WE | PAT::PE_CH_CMP_DLY_CA_FEA_WE, // regWe
                                        TimingDeskewCompareDefault);



// Adjuster Hardware accesses
class TimingPortSkewHwAccess : public Core::InstrCal::HwProgrammer
{
public:
  TimingPortSkewHwAccess(const char *name, unsigned int regAddr, unsigned int regMask, unsigned int regOffs, double defaultVal, bool isTx):
	  HwProgrammer(name),
	  m_regAddr(regAddr),
	  m_regMask(regMask),
	  m_regOffs(regOffs),
    m_default(defaultVal),
    m_isTx(isTx) {}
  virtual ~TimingPortSkewHwAccess() {}
  
  void writeDefaultsToHw(Core::HWContext&);
  void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
private:
  unsigned int m_regAddr;
  unsigned int m_regMask;
  unsigned int m_regOffs;
  double       m_default;
  bool         m_isTx;
  
};

TimingPortSkewHwAccess timingPortSkewTxHwAccess("TX_PORT2PORT_DESKEW", 
                                                PAT::TX_PORT2PORT_DESKEW, 
                                                PAT::TX_PORT2PORT_DESKEW_VAL, 
                                                PAT::TX_PORT2PORT_DESKEW_VAL_OFFSET, 
                                                TimingDeskewDrivePortDefault, true /*isTx?*/);
TimingPortSkewHwAccess timingPortSkewRxHwAccess("RX_PORT2PORT_DESKEW", PAT::RX_PORT2PORT_DESKEW, 
                                                PAT::RX_PORT2PORT_DESKEW_VAL,
                                                PAT::RX_PORT2PORT_DESKEW_VAL_OFFSET,
                                                TimingDeskewComparePortDefault, false /*isTx?*/);


// Adjuster Hardware accesses
// This HwAccess class controls not only "timing swing" as the name suggests,
// but also DPC (driver pre-compensation).  That's because somebody decided to
// sandwich both controls into the same hardware register, and not provide
// individual write-enable bits.
class TimingSwingSkewHwAccess : public Core::InstrCal::HwProgrammer
{
public:
  TimingSwingSkewHwAccess(const char *name):
    HwProgrammer(name){}
  virtual ~TimingSwingSkewHwAccess() {}
  
  void writeDefaultsToHw(Core::HWContext&);
  void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);      
};
TimingSwingSkewHwAccess timingSwingSkewHwAccess("LVL_SWINGXCMM_P, LVL_SWINGXCMM");

  class TimingSkewT0OffsetCmHwAccess : public Core::InstrCal::HwProgrammer
  {
  public:
    TimingSkewT0OffsetCmHwAccess(char const *name, unsigned int regAddr, unsigned int regMask, double valDefault) :
      HwProgrammer(name), regAddr(regAddr), regMask(regMask), valDefault(valDefault) {}
    virtual ~TimingSkewT0OffsetCmHwAccess() {}

    void writeDefaultsToHw(Core::HWContext &hwc);
    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element);
  private:
    unsigned int const regAddr;
    unsigned int const regMask;
    double const valDefault;
  };
  TimingSkewT0OffsetCmHwAccess timingSkewRxT0OffsetCmHwAccess("RX_T0_OFFSET_CM", PAT::RX_T0_OFFSET_CM, PAT::RX_T0_OFFSET_CM_VAL, TimingDeskewT0OffsetCmDefault);

// Adjuster Hardware accesses
class TimingSlotSkewHwAccess : public Core::InstrCal::HwProgrammer
{
public:
  TimingSlotSkewHwAccess(const char *name, double defaultVal):
	  HwProgrammer(name),
    m_default(defaultVal) {}
  virtual ~TimingSlotSkewHwAccess() {}
  
  void writeDefaultsToHw(Core::HWContext&);
  void writeDataToHw(Core::HWContext&, const Core::CalData::Element&);
private:
  double       m_default;  
};

TimingSlotSkewHwAccess timingSlotSkewHwAccess("STARTUP_DLY",
                                         TimingDeskewSlotOffsetDefault);

const Cosmos::KeyNameToken &tMpatRev(Cosmos::KeyNameToken::get("MpatRev", true));
const Cosmos::KeyNameToken &tXpatRev(Cosmos::KeyNameToken::get("XpatRev", true));
const Cosmos::KeyNameToken &tRelease(Cosmos::KeyNameToken::get("Release", true));



// The real implementation of interpolate (local to this translation unit).
// Given a target MP1 frequency, find the two calibrated frequency points
// that bracket the desired test frequency.  If target frequency
// happens to == one of the cal frequencies, this still works correctly.
// Args:
//  targetFreq (input) - requested DUT frequency, in Hz
//  freqIdx1 (output)  - lower cal point index (0 ... 3)
//  freqIdx2 (output)  - upper cal point index (0 ... 3)
//  delta_x (output)   - interpolation point (0 ... 1)
void _interpolate(
  double const targetFreq,
  int &freqIdx1, int &freqIdx2, 
  double &delta_x)
{
  // Choose the two calibrated frequencies that bracket the desired test
  // frequency.
  // Interpolate between calibrated frequencies.  If target frequency
  // happens to == one of the cal frequencies, this still works correctly.
  double freqLower=0.0, freqUpper=0.0;
  if ((targetFreq >= freqValues[FREQ_533_MHz]) && (targetFreq <= freqValues[FREQ_640_MHz])) {
    freqIdx1 = FREQ_533_MHz;
    freqIdx2 = FREQ_640_MHz;
    freqLower = freqValues[FREQ_533_MHz];
    freqUpper = freqValues[FREQ_640_MHz];
  }
  else 
  if ((targetFreq <= freqValues[FREQ_800_MHz])) {
    freqIdx1 = FREQ_640_MHz;
    freqIdx2 = FREQ_800_MHz;
    freqLower = freqValues[FREQ_640_MHz];
    freqUpper = freqValues[FREQ_800_MHz];
  }
  else
  if ((targetFreq <= freqValues[FREQ_1066_MHz])) {
    freqIdx1 = FREQ_800_MHz;
    freqIdx2 = FREQ_1066_MHz;
    freqLower = freqValues[FREQ_800_MHz];
    freqUpper = freqValues[FREQ_1066_MHz];
  }
  else {
    std::ostringstream msg;
    msg << targetFreq;
    COSMOS_THROW(Cosmos::RuntimeError, "Cal frequency out of range", msg.str());
  }
  // Calcuate the X-axis interpolation point to be used for each pair of cal
  // values.  0 <= delta <= 1
	// Interpolation calculation must be done in the time domain.
	double targetPeriod =  1.0 / targetFreq;
	double periodUpper  = 1.0 / freqUpper;
	double periodLower  = 1.0 / freqLower;
  delta_x = (periodLower - targetPeriod) / (periodLower - periodUpper);
}


	// Convert character values from the DPC rising edge table to hex data for
	// programming the hardware registers.
	unsigned getRisingEdgeDpcValue(unsigned drh, unsigned drl)
	{
		using namespace PHX_MP1::SEG1::PAT;
		unsigned data = 0;
		unsigned char value = dpcRiseValues[drh][drl];
		if (showDebug) {
			std::cout << "(drh,drl) = " << drh << "," << drl << ", code = " << value << std::endl;
		}
		switch (value) {
			case 'X':
				// X = Don't care:  enable = 1, with pre-comp strength = 0;
				data |= ((1 << LVL_SWINGXCMM_DPC_RS_EN_OFFSET) & LVL_SWINGXCMM_DPC_RS_EN);
				data |= ((0 << LVL_SWINGXCMM_DPC_RS_OFFSET)    & LVL_SWINGXCMM_DPC_RS);
				break;
			case 'D':
				// D = Disable:  enable=0, strengh bits = don't care.
				data |= ((0 << LVL_SWINGXCMM_DPC_RS_EN_OFFSET) & LVL_SWINGXCMM_DPC_RS_EN);
				break;
			case '0':
			case '1':
			case '2':
				// Numbers 0-2:  Enable=1, set strength bits accordingly.
				data |= ((1             << LVL_SWINGXCMM_DPC_RS_EN_OFFSET) & LVL_SWINGXCMM_DPC_RS_EN);
				data |= (((value - '0') << LVL_SWINGXCMM_DPC_RS_OFFSET)    & LVL_SWINGXCMM_DPC_RS);
				break;
			default: {
					std::stringstream detail;
					detail << value ;
					COSMOS_THROW(Cosmos::RuntimeError,
						 "Unexpected DPC rising edge character found: ", detail.str());
				}
				break;
		}  // switch value
		return data;
	}

	// Convert character values from the DPC falling edge table to hex data for
	// programming the hardware registers.
	unsigned getFallingEdgeDpcValue(unsigned drh, unsigned drl)
	{
		using namespace PHX_MP1::SEG1::PAT;
		unsigned data = 0;
		unsigned char value = dpcFallValues[drh][drl];
		if (showDebug) {
			std::cout << "(drh,drl) = " << drh << "," << drl << ", code = " << value << std::endl;
		}
		switch (value) {
			case 'X':
				// X = Don't care:  enable = 1, with pre-comp strength = 0;
				data |= ((1 << LVL_SWINGXCMM_DPC_FL_EN_OFFSET) & LVL_SWINGXCMM_DPC_FL_EN);
				data |= ((0 << LVL_SWINGXCMM_DPC_FL_OFFSET)    & LVL_SWINGXCMM_DPC_FL);
				break;
			case 'D':
				// D = Disable:  enable=0, strengh bits = don't care.
				data |= ((0 << LVL_SWINGXCMM_DPC_FL_EN_OFFSET) & LVL_SWINGXCMM_DPC_FL_EN);
				break;
			case '0':
			case '1':
			case '2':
				// Numbers 0-2:  Enable=1, set strength bits accordingly.
				data |= ((1             << LVL_SWINGXCMM_DPC_FL_EN_OFFSET) & LVL_SWINGXCMM_DPC_FL_EN);
				data |= (((value - '0') << LVL_SWINGXCMM_DPC_FL_OFFSET)    & LVL_SWINGXCMM_DPC_FL);
				break;
			default: {
					std::stringstream detail;
					detail << value ;
					COSMOS_THROW(Cosmos::RuntimeError,
						 "Unexpected DPC falling edge character found: ", detail.str());
				}
				break;
		}  // switch value
		return data;
	}

}  // namespace

// The class member function for interpolate -- for use by other libraries, e.g. MP1SetPeriod.
void MP1BoardCalData::interpolate(
  double const targetFreq,
  int &freqIdx1, int &freqIdx2, 
  double &delta_x) const
{
	_interpolate(targetFreq, freqIdx1, freqIdx2, delta_x);
}

// Read the current firmware revisions from hardware.
// The function returns the revision info as an array of integers, where the
// order of the array is implied by the fpga names in expFpgas, below.
void MP1BoardCalData::readFpgaRevs(
	int slot,
	unsigned fpgaRevs[] ) const
{
		char const *expFpgas[] = { "XPAT", "MPAT", 0 };  // the FPGA's of interest
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());
		//int  slot = instrInfo.getSlotId();
		std::ostringstream buff;
		buff << "Slot" << slot;
		Core::Resource slotRsrc(buff.str());
		for (Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
			reg.setResource(*slotItr);
			{
				Core::FpgaList fpgas; // Container for installed FPGA's
				Core::Instrument &inst(slotItr.getInstrument());
				inst.gatherFpgas(hwc, fpgas, "*");  // TODO:  try "*PAT" as the regexp
				int i=0;
				for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr, ++i) {
					Core::Fpga *fpga(0);
					for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr) {
						if ((*itr)->getName() == *nptr) {
							fpga = *itr;
							fpgas.erase(itr); // Remove from list once it's been seen.
							break;
						}
					}
					if (!fpga) {
						COSMOS_THROW(Cosmos::RuntimeError, "MP1BoardCalData:  FPGA not found ",
												 (*nptr));
					}
					else {
							fpgaRevs[i] = fpga->getDesignRev();
							if (showDebug) {
								std::cout << "Slot " << slotItr.getSlotId() << " " << *nptr
									<< " FPGA firmware rev = 0x"
									<< std::hex << fpgaRevs[i] << std::dec << std::endl;
							}
						}
				}  // for nptr
			}
		}  // for slotItr
}

// Save the current firmware revisions as attributes in the XML tree root.
void MP1BoardCalData::saveFpgaRevs(
	unsigned const xpatRevHw,
	unsigned const mpatRevHw)
{
	// Set the XpatRev and MpatRev to dummy values so that the actual
	// firmware revs will be saved
	char dXpatBuff[32] = "0x00000";  
	Core::CalData::Attribute dXpatRevAttr(tXpatRev, dXpatBuff);
	setRootAttribute(dXpatRevAttr);
	char dMpatBuff[32] = "0x00000";
	Core::CalData::Attribute dMpatRevAttr(tMpatRev, dMpatBuff);
	setRootAttribute(dMpatRevAttr);
	
	// Store FPGA firmware revision levels as XML root attributes.
	std::ostringstream xpatBuff;
	std::ostringstream mpatBuff;
	xpatBuff << std::hex << "0x" << xpatRevHw;
	mpatBuff << std::hex << "0x" << mpatRevHw;
	Core::CalData::Attribute xpatRevAttr(tXpatRev, xpatBuff.str().c_str());
	Core::CalData::Attribute mpatRevAttr(tMpatRev, mpatBuff.str().c_str());
#if 0
	std::cout << "saveFpgaRevs MpatRev = " << mpatBuff.str().c_str() << std::endl;
	std::cout << "saveFpgaRevs MpatRevAttr = " << mpatRevAttr.value() << std::endl;
#endif
	setRootAttribute(xpatRevAttr);
	setRootAttribute(mpatRevAttr);
	
	// Store build name (software version) also.
	const char *tgt = getenv("TARGET_NAME");
	if (tgt && *tgt) {
		Core::CalData::Attribute targetAttr(tRelease, tgt);
		setRootAttribute(targetAttr);
	}
	else {
		Core::CalData::Attribute targetAttr(tRelease, "Unison");
		setRootAttribute(targetAttr);
	}

}

// singleton instantiation method.
MP1BoardCalData &MP1BoardCalData::reference(const Core::InstrumentInfo &info, int calMode, bool isForceReload)
{
	Phoenix::MP1Instr::MP1CPI * mp1Instr = dynamic_cast<Phoenix::MP1Instr::MP1CPI*>(&info.getInstr());
  if (!mp1Instr)
    COSMOS_THROW(Cosmos::RuntimeError, "MP1BoardCalData::reference() error",
                 "Instrument is not a MP1 instrument: " + info.getName());

#if 0
  if (showDebug) {
    using namespace std;
    cout << "MP1BoardCalData::reference() slot " << info.getSlotId() << " calMode == ";
    switch (calMode) {
      case PREVIOUS_CALMODE:  cout << "PREVIOUS_CALMODE" ; break;
      case READONLY_CAL:      cout << "READONLY_CAL" ; break;
      case FIELD_CAL:         cout << "FIELD_CAL" ; break;
      case FACTORY_CAL:       cout << "FACTORY_CAL" ; break;
    }
    cout << endl;
  }
#endif

  std::lock_guard<std::recursive_mutex> lock(mtx());
  MP1BoardCalData *mycal(dynamic_cast<MP1BoardCalData*>(findCalTable(info.getSlotId())));
  bool changed(true);
  if (!mycal)
    mycal = new MP1BoardCalData(info);
  else {
    if (PREVIOUS_CALMODE == calMode)
      calMode = mycal->getCalMode();
    changed = (mycal->getCalMode() != calMode);
  }

  if (changed || isForceReload) { // <Re>load cal to enter selected calMode.
    mycal->load(calMode); // Read and fill calData structure.


		// Write new FPGA rev attributes to the XML tree root, if we are running
		// in non-read-only mode.  No need to save the data in FACTORY mode,
		// because there is no save to disk file in that case (EEPROM only).
		// David Lam has said that getCalMode will never return PREVIOUS_CALMODE,
		// so this code handles the one case that it needs to.
		if ((mycal->getCalMode() == FIELD_CAL)) {
				unsigned fpgaRevs[2] {0};  // expected array order: XPAT, MPAT
				std::string moduleName("MP1");
				Core::InstrumentModule &mp1Mod(mp1Instr->getModule(moduleName));
				Phoenix::MP1Instr::MP1Module *modPtr = dynamic_cast<Phoenix::MP1Instr::MP1Module*>(&mp1Mod);
				if (!modPtr) {
					COSMOS_THROW(Cosmos::RuntimeError, "MP1BoardCalData::reference() error",
											 "Module instance not found: " + moduleName);
				}

				Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
				modPtr->readFpgaRevs(hwc, /*info.getSlotId(),*/ fpgaRevs);
		    mycal->saveFpgaRevs(fpgaRevs[0], fpgaRevs[1]);

		    //Copy port-to-port into fixture cache
		    mycal->timing.fixtureCalCache.getCurrentPort2PortSkew(mycal);
		}


#ifdef CHARACTERIZER_DEBUG
    std::cout<<std::endl;
    mycal->displayInfo(std::cout);
    std::cout<<std::endl;
#endif
  }

  return *mycal;
}

double MP1BoardCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}

MP1BoardCalData::MP1BoardCalData(const Core::InstrumentInfo &iInfo): 
  InstrCal(iInfo, MP1_APPEND_CALFILE_STRING),// Append this cal revision to the cal file name for this instrument. LTXC_PHX_MP1_SN<serial_number>_CR<cal revision>.xml
  factoryCal(branchList()),
  adcTransfer(branchList()),
  ppmu(branchList()),
  levels(branchList()),
  timing(branchList())
{
  finalizeConstruction();
  int const slot = iInfo.getSlotId();
  InitCoeffWarning::x0()[slot] = false;
  InitCoeffWarning::x1()[slot] = false;
  InitCoeffWarning::x2()[slot] = false;
  InitCoeffWarning::x3()[slot] = false;
}

MP1BoardCalData::~MP1BoardCalData()
{
}

MP1BoardCalData::FactoryCal::FactoryCal(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "FactoryCal"),
  dacOverlap     (branchList(), "DacOverlap",      FactoryCalDacOverlapDefault,      aFmtPerPin,  MAX_CHANNELS_PER_BOARD_MP1, factoryCalDacOverlapHwAccess),
  impedance      (branchList(), "Impedance",       FactoryCalImpedanceDefault,       aFmtPerPin,  MAX_CHANNELS_PER_BOARD_MP1, factoryCalImpedanceHwAccess)
{
}

MP1BoardCalData::ADCTransfer::ADCTransfer(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "ADCTransfer"),
  adc(branchList(), "Adc", AdcCalCoeffDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, aFmtPerAdcGain, ADC_GAIN_MAX, Core::InstrCal::nullProgrammer(), adcGainNames),
  resistor(branchList())
{
}

MP1BoardCalData::ADCTransfer::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Double(parent, "Resistor", 0.0, aFmtPerIrange, RANGEI_MAX, Core::InstrCal::nullProgrammer(), irangeNames)
{
}

const double &MP1BoardCalData::ADCTransfer::Resistor::getDefault(int idx) const
{
  return ADCTransferResistorDefault[idx];
}

MP1BoardCalData::Ppmu::Ppmu(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Ppmu"),
  mv   (branchList(), "MV",    CalCoeffDefault,          aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, ppmuMVHwAccess),
  fv   (branchList(), "FV",    PpmuFvCalCoeffDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, ppmuFVHwAccess),
  mi   (branchList(), "MI",    PpmuMiCalCoeffDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, aFmtPerIrange, RANGEI_MAX, ppmuMIHwAccess,    irangeNames),
  fisrc(branchList(), "FISRC", PpmuFiSrcCalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, aFmtPerIrange, RANGEI_MAX, ppmuFIsrcHwAccess, irangeNames),
  fisnk(branchList(), "FISNK", PpmuFiSnkCalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, aFmtPerIrange, RANGEI_MAX, ppmuFIsnkHwAccess, irangeNames),
  cv   (branchList(), "CV",    PpmuCvCalCoeffDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, aFmtPerCVregion,CV_REGION_MAX,ppmuCVHwAccess, cvRegionNames)
{
}

// Convert the cal data coefficients to integer representation, and return an
// array to the caller.
MP1ArrayOfInt MP1BoardCalData::Ppmu::Ppmu::getMvCoefficients(Core::Resource &rsrc)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(ppmuMVHwAccess.getNumCoefficients());
	arr.setArray(ppmuMVHwAccess.getIntegerCoefficients(rsrc, mv, 0));
	return arr;
}
MP1ArrayOfInt
MP1BoardCalData::Ppmu::Ppmu::getFvCoefficients(Core::Resource &rsrc)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(ppmuFVHwAccess.getNumCoefficients());
	arr.setArray(ppmuFVHwAccess.getIntegerCoefficients(rsrc, fv, 0));
	return arr;
}
MP1ArrayOfInt
MP1BoardCalData::Ppmu::Ppmu::getMiCoefficients(Core::Resource &rsrc, int iRange)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(ppmuMIHwAccess.getNumCoefficients());
	arr.setArray(ppmuMIHwAccess.getIntegerCoefficients(rsrc, mi, 0));
	return arr;
}
MP1ArrayOfInt
MP1BoardCalData::Ppmu::Ppmu::getFisrcCoefficients(Core::Resource &rsrc, int iRange)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(ppmuFIsrcHwAccess.getNumCoefficients());
	arr.setArray(ppmuFIsrcHwAccess.getIntegerCoefficients(rsrc, fisrc, 0));
	return arr;
}
MP1ArrayOfInt MP1BoardCalData::Ppmu::Ppmu::getFisnkCoefficients(Core::Resource &rsrc, int iRange)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(ppmuFIsnkHwAccess.getNumCoefficients());
	arr.setArray(ppmuFIsnkHwAccess.getIntegerCoefficients(rsrc, fisnk, 0));
	return arr;
}
MP1ArrayOfInt
MP1BoardCalData::Ppmu::Ppmu::getCvCoefficients(Core::Resource &rsrc)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(ppmuCVHwAccess.getNumCoefficients());
	arr.setArray(ppmuCVHwAccess.getIntegerCoefficients(rsrc, cv, 0));
	return arr;
}

MP1BoardCalData::Levels::Levels(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Levels"),
  dvh     (branchList(), "DVH",      LevelsDvhCalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, levelDVHHwAccess),
  dvl     (branchList(), "DVL",      LevelsDvlCalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, levelDVLHwAccess),
  cv      (branchList(), "CV",       LevelsCvCalCoeffDefault,  aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, levelCVHwAccess),
  vtt     (branchList(), "VTT",      LevelsVttCalCoeffDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, levelVTTHwAccess),
  analogIn(branchList(), "AnalogIn", CalCoeffDefault, levelAnalogInHwAccess)
{
}

// Convert the cal data coefficients to integer representation, and return an
// array to the caller.
MP1ArrayOfInt
MP1BoardCalData::Levels::Levels::getDvhCoefficients(Core::Resource &rsrc)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(levelDVHHwAccess.getNumCoefficients());
	arr.setArray(levelDVHHwAccess.getIntegerCoefficients(rsrc, dvh, 0));
	return arr;
}
MP1ArrayOfInt
MP1BoardCalData::Levels::Levels::getDvlCoefficients(Core::Resource &rsrc)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(levelDVLHwAccess.getNumCoefficients());
	arr.setArray(levelDVLHwAccess.getIntegerCoefficients(rsrc, dvl, 0));
	return arr;
}
MP1ArrayOfInt
MP1BoardCalData::Levels::Levels::getCvCoefficients(Core::Resource &rsrc)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(levelCVHwAccess.getNumCoefficients());
	arr.setArray(levelCVHwAccess.getIntegerCoefficients(rsrc, cv, 0));
	return arr;
}
MP1ArrayOfInt
MP1BoardCalData::Levels::Levels::getVttCoefficients(Core::Resource &rsrc)
{
	MP1ArrayOfInt arr;
	arr.setNumCoefficients(levelVTTHwAccess.getNumCoefficients());
	arr.setArray(levelVTTHwAccess.getIntegerCoefficients(rsrc, vtt, 0));
	return arr;
}

MP1BoardCalData::Timing::ClockVernier::ClockVernier(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "ClockVernier"),
  tx  (branchList(), "TX",   TimingClockVernierCalDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, timingDataVernierTXHwAccess),
  atx (branchList(), "ATX",  TimingClockVernierCalDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, timingClockVernierATXHwAccess),
  rx  (branchList(), "RX",   TimingClockVernierCalDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, timingDataVernierRXHwAccess),
  tref(branchList(), "Tref", CalCoeffGODefault, timingClockVernierTrefHwAccess)
{
}

MP1BoardCalData::Timing::ClockDivOffset::ClockDivOffset(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "ClockDividerOffset"),
  tx  (branchList(), "TX",   TimingClkDivOffsetDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, timingClkDivOffsetTxHwAccess),
  atx (branchList(), "ATX",  TimingClkDivOffsetDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, timingClkDivOffsetAtxHwAccess),
  rx  (branchList(), "RX",   0, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, timingClkDivOffsetRxHwAccess)
{
}

// TODO Deskew per Vthreshold
MP1BoardCalData::Timing::Deskew::Deskew(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Deskew"),
  drive  (branchList(), "Drive",   TimingDeskewDriveDefault,   aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, timingSkewTxHwAccess),
  enable (branchList(), "Enable",  TimingDeskewEnableDefault,  aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, timingSkewEnHwAccess),
  compare(branchList(), "Compare", TimingDeskewCompareDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, timingSkewRxHwAccess),
  drivePort (branchList(), "DrivePort", TimingDeskewDrivePortDefault, aFmtPerDataAndClk, MAX_PORT_PER_BOARD_MP1+MAX_ATX_PORT_PER_BOARD_MP1/*14*/,timingPortSkewTxHwAccess),
  comparePort (branchList(), "ComparePort", TimingDeskewComparePortDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1/*7*/,timingPortSkewRxHwAccess),
  driveLvlSwing(branchList(),"LVL_SWINGXCMM", TimingDeskewLVLSWINGXCMM, aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1, aFmtPerIndx, 0,timingSwingSkewHwAccess ),
  rxT0OffsetCm(branchList(), "RxT0Offset", TimingDeskewT0OffsetCmDefault, timingSkewRxT0OffsetCmHwAccess)
{
}

MP1BoardCalData::Timing::BitCellVern0::BitCellVern0(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "BitCellVern0"),
  tx (branchList(), "TX",  TimingBitCellVern0TxDefault, aFmtPerPort, MAX_TX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, timingBitCellVern0TxHwAccess,  freqNames),
  atx(branchList(), "ATX", TimingBitCellVern0TxDefault, aFmtPerPort, MAX_ATX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, timingBitCellVern0AtxHwAccess, freqNames),
  rx (branchList(), "RX",  TimingBitCellVern0RxDefault, aFmtPerPort, MAX_RX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, timingBitCellVern0RxHwAccess,  freqNames)
{
}

void MP1BoardCalData::Timing::BitCellVern0::setTargetFrequency(double f)
{
	timingBitCellVern0TxHwAccess.setTargetFrequency(f);
	timingBitCellVern0AtxHwAccess.setTargetFrequency(f);
	timingBitCellVern0RxHwAccess.setTargetFrequency(f);
}

MP1BoardCalData::Timing::BitCellPhaserMod::BitCellPhaserMod(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "BitCellPhaserMod"),
  tx (branchList(), "TX",  TimingBitCellPhaserModDefault, aFmtPerPort, MAX_TX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, timingBitCellPhaserModTxHwAccess,  freqNames),
  atx(branchList(), "ATX", TimingBitCellPhaserModDefault, aFmtPerPort, MAX_ATX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, timingBitCellPhaserModAtxHwAccess, freqNames),
  rx (branchList(), "RX",  TimingBitCellPhaserModDefault, aFmtPerPort, MAX_RX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, timingBitCellPhaserModRxHwAccess,  freqNames)
{
}

void MP1BoardCalData::Timing::BitCellPhaserMod::setTargetFrequency(double f)
{
	timingBitCellPhaserModTxHwAccess.setTargetFrequency(f);
	timingBitCellPhaserModAtxHwAccess.setTargetFrequency(f);
	timingBitCellPhaserModRxHwAccess.setTargetFrequency(f);
}

MP1BoardCalData::Timing::VernierSpan::VernierSpan(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "VernierSpan0"),
  drive  (branchList(), "Drive",   rawDefaultVernierSpan[0], aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1 ),
  enable (branchList(), "Enable",  rawDefaultVernierSpan[0], aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1 ),
  compare(branchList(), "Compare", rawDefaultVernierSpan[0], aFmtPerPin, MAX_CHANNELS_PER_BOARD_MP1 )
{
}

MP1BoardCalData::Timing::VernierSpanDac::VernierSpanDac(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "VernierSpanDac"),
  tMaxDac(branchList(), "VernSpanDAC", VernierSpanDacDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, vernierSpanDACHwAccess)
{
}

MP1BoardCalData::Timing::PipeStageAlign::PipeStageAlign(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "PipeStageAlign"),
  txPhaseAlign (branchList(), "TxPhase",       defaultPhaseAlign, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, Core::InstrCal::nullProgrammer(),  freqNames),
  atxPhaseAlign(branchList(), "AtxPhase",      defaultPhaseAlign, aFmtPerPort, MAX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, Core::InstrCal::nullProgrammer(), freqNames),
  txDataAlign  (branchList(), "TxData",        defaultDataAlign,  aFmtPerPort, MAX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, Core::InstrCal::nullProgrammer(),   freqNames),
  atxDataAlign (branchList(), "AtxData",       defaultDataAlign,  aFmtPerPort, MAX_PORT_PER_BOARD_MP1, aFmtPerFreq, FREQ_MAX, Core::InstrCal::nullProgrammer(),  freqNames),
  txRxClkDlyOs (branchList(), "TxRxClkDlyOs",  rxClkDlyOsDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1),
  atxRxClkDlyOs(branchList(), "AtxRxClkDlyOs", rxClkDlyOsDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1)
{
}

MP1BoardCalData::Timing::FixtureCalCache::FixtureCalCache(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "FixtureCalCache"),
  fixtureTxPortToPort (branchList(), "TxPortToPort",  fixtureCalPortToPortDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1),
  fixtureAtxPortToPort(branchList(), "AtxPortToPort", fixtureCalPortToPortDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1),
  fixtureRxPortToPort (branchList(), "RxPortToPort",  fixtureCalPortToPortDefault, aFmtPerPort, MAX_PORT_PER_BOARD_MP1)
{
}


MP1BoardCalData::Timing::Timing(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Timing"),
  clockVernier    (branchList()),
  clockDivOffset  (branchList()),
  deskew          (branchList()),
  bitCellVern0    (branchList()),
  bitCellPhaserMod(branchList()),
  deskewSlotOffset(branchList(), "DeskewSlotOffset", TimingDeskewSlotOffsetDefault, timingSlotSkewHwAccess),
  driveCreepFactor(branchList(), "DriveCreepFactor", TimingDriveCreepDefault), //uses default HwProgrammer of nullProgrammer
  vernierSpan     (branchList()),
  vernierSpanDac  (branchList()),
  pipeStageAlign  (branchList()),
  fixtureCalCache (branchList())
{
}

void MP1BoardCalData::Timing::setTargetFrequency(double f)
{
	bitCellVern0.setTargetFrequency(f);
	bitCellPhaserMod.setTargetFrequency(f);
}

void FactoryCalDacOverlapHwAccess::writeDefaultsToHw(Core::HWContext &hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " FactoryCalDacOverlapHwAccess::writeDefaultsToHw" << std::endl;
#endif
  Core::Register &reg(hwc.getRegister());
  for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
    Core::HWContext::ResourcePusher pushit(hwc, *itr);
    reg.setResource(hwc.getResource());
//    reg.write(PAT::DAC_F0_OVERLAP, PAT::DAC_F0_OVERLAP_VAL_RESET << PAT::DAC_F0_OVERLAP_VAL_OFFSET);
    reg.write(PAT::DAC_F0_OVERLAP, PAT::DAC_F0_OVERLAP_VAL & (FactoryCalDacOverlapDefault[DAC_F0] << PAT::DAC_F0_OVERLAP_VAL_OFFSET));
    reg.write(PAT::DAC_F1_OVERLAP, PAT::DAC_F1_OVERLAP_VAL & (FactoryCalDacOverlapDefault[DAC_F1] << PAT::DAC_F1_OVERLAP_VAL_OFFSET));
    reg.write(PAT::DAC_F2_OVERLAP, PAT::DAC_F2_OVERLAP_VAL & (FactoryCalDacOverlapDefault[DAC_F2] << PAT::DAC_F2_OVERLAP_VAL_OFFSET));
  }
}

void FactoryCalDacOverlapHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " FactoryCalDacOverlapHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Register &reg(hwc.getRegister());
  for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
    Cosmos::ConstArrayOfInt const &value(element[itr.getInstrRelativeId()].getIArray());
    Core::HWContext::ResourcePusher pushit(hwc, *itr);
    reg.setResource(hwc.getResource());
    unsigned int regValue(PAT::DAC_F0_OVERLAP_VAL & (value[DAC_F0] << PAT::DAC_F0_OVERLAP_VAL_OFFSET));
    reg.write(PAT::DAC_F0_OVERLAP, regValue);
#ifdef CHARACTERIZER_DEBUG
    std::cout << "  wr DAC_F{0-2}_OVERLAP={0x" << std::hex << PAT::DAC_F0_OVERLAP << ",0x" << PAT::DAC_F1_OVERLAP << ",0x" << PAT::DAC_F2_OVERLAP << std::dec << "}, " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName() << "][F0-F2]={0x" << std::hex << regValue << std::dec << "(" << value[DAC_F0] << "), 0x";
#endif
    reg.write(PAT::DAC_F1_OVERLAP, regValue = PAT::DAC_F1_OVERLAP_VAL & (value[DAC_F1] << PAT::DAC_F1_OVERLAP_VAL_OFFSET));
#ifdef CHARACTERIZER_DEBUG
    std::cout << std::hex << regValue << std::dec << "(" << value[DAC_F1] << "), 0x";
#endif
    reg.write(PAT::DAC_F2_OVERLAP, regValue = PAT::DAC_F2_OVERLAP_VAL & (value[DAC_F2] << PAT::DAC_F2_OVERLAP_VAL_OFFSET));
#ifdef CHARACTERIZER_DEBUG
    std::cout << std::hex << regValue << std::dec << "(" << value[DAC_F2] << ")}" << std::endl;
#endif
  }
}

void VernierSpanDacHwAccess::writeDefaultsToHw(Core::HWContext &hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " VernierSpanDacHwAccess::writeDefaultsToHw" << std::endl;
#endif
  static unsigned int regValue(PAT::PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE | (PAT::PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC & ((VernierSpanDacDefault) << PAT::PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_OFFSET)));

  Core::Register &reg(hwc.getRegister());
  for (PortRsrcIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    reg.write(PAT::PE_CEN_FN_DLY_DAC_CTL, regValue);
  }
}

void VernierSpanDacHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " VernierSpanDacHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Register &reg(hwc.getRegister());
  for (PortRsrcIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
    unsigned int value(element[itr.getInstrRelativeId()].getI());
    Core::HWContext::ResourcePusher pushit(hwc, *itr);
    reg.setResource(hwc.getResource());
    unsigned int regValue(PAT::PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE | (PAT::PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC & (value << PAT::PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_OFFSET)));
    reg.write(PAT::PE_CEN_FN_DLY_DAC_CTL, regValue);
#ifdef CHARACTERIZER_DEBUG
    std::cout << "  wr PE_CEN_FN_DLY_DAC_CTL=0x" << std::hex << PAT::PE_CEN_FN_DLY_DAC_CTL << std::dec << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName() << "]=0x" << std::hex << regValue << std::dec << "(" << value << ")" << std::endl;
#endif
  }
}

void FactoryCalImpedanceHwAccess::writeDefaultsToHw(Core::HWContext &hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " FactoryCalImpedanceHwAccess::writeDefaultsToHw" << std::endl;
#endif
  Core::Register &reg(hwc.getRegister());
  for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
    Core::HWContext::ResourcePusher pushit(hwc, *itr);
    reg.setResource(hwc.getResource());

    int peicRev((reg.read(PAT::PE_CEN_CHIP_ID) & PAT::PE_CEN_CHIP_ID_DIE_REV) >> PAT::PE_CEN_CHIP_ID_DIE_REV_OFFSET);
    if (peicRev == 7)
	reg.write(PAT::PE_CH_ANALOG_CTL_REV7, PAT::PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_WE | (PAT::PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ & (static_cast<unsigned int>(static_cast<int>(FactoryCalImpedanceDefault + 0.5)) << PAT::PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_OFFSET)));
    else
	reg.write(PAT::PE_CH_ANALOG_CTL, PAT::PE_CH_ANALOG_CTL_R_OUT_ADJ_WE | (PAT::PE_CH_ANALOG_CTL_R_OUT_ADJ & (static_cast<unsigned int>(static_cast<int>(FactoryCalImpedanceDefault + 0.5)) << PAT::PE_CH_ANALOG_CTL_R_OUT_ADJ_OFFSET)));
  }
}

void FactoryCalImpedanceHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " FactoryCalImpedanceHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Register &reg(hwc.getRegister());
  for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
    unsigned int value(static_cast<unsigned int>(static_cast<int>(element[itr.getInstrRelativeId()].getD() + 0.5)));
    Core::HWContext::ResourcePusher pushit(hwc, *itr);
    reg.setResource(hwc.getResource());

    int peicRev((reg.read(PAT::PE_CEN_CHIP_ID) & PAT::PE_CEN_CHIP_ID_DIE_REV) >> PAT::PE_CEN_CHIP_ID_DIE_REV_OFFSET);
    if (peicRev == 7)
    {
	unsigned int regValue(PAT::PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_WE | (PAT::PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ & (value << PAT::PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_OFFSET)));
	reg.write(PAT::PE_CH_ANALOG_CTL_REV7, regValue);
    }
    else
    {
	unsigned int regValue(PAT::PE_CH_ANALOG_CTL_R_OUT_ADJ_WE | (PAT::PE_CH_ANALOG_CTL_R_OUT_ADJ & (value << PAT::PE_CH_ANALOG_CTL_R_OUT_ADJ_OFFSET)));
	reg.write(PAT::PE_CH_ANALOG_CTL, regValue);
    }

#ifdef CHARACTERIZER_DEBUG
    if (peicRev == 7)
	sstd::cout << "  wr PE_CH_ANALOG_CTL_REV7=0x" << std::hex << PAT::PE_CH_ANALOG_CTL_REV7 << std::dec << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName() << "]=0x" << std::hex << regValue << std::dec << "(" << value << ")" << std::endl;
    else
	std::cout << "  wr PE_CH_ANALOG_CTL=0x" << std::hex << PAT::PE_CH_ANALOG_CTL << std::dec << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName() << "]=0x" << std::hex << regValue << std::dec << "(" << value << ")" << std::endl;
#endif
  }
}

void LevelAnalogInHwAccess::writeDefaultsToHw(Core::HWContext &hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " LevelAnalogInHwAccess::writeDefaultsToHw" << std::endl;
#endif
  Core::Register &reg(hwc.getRegister());
  Core::RsrcItemIter itr(hwc.getResource()); // per board: use first resource
  Core::HWContext::ResourcePusher pushit(hwc, *itr);
  reg.setResource(hwc.getResource());
  reg.write(PAT::EXT_DAC_C0, PAT::EXT_DAC_C0_CALDAT_RESET << PAT::EXT_DAC_C0_CALDAT_OFFSET);
  reg.write(PAT::EXT_DAC_C1, PAT::EXT_DAC_C1_CALDAT_RESET << PAT::EXT_DAC_C1_CALDAT_OFFSET);
}

void LevelAnalogInHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " LevelAnalogInHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Register &reg(hwc.getRegister());
  Core::RsrcItemIter itr(hwc.getResource()); // per board: use first resource
  Cosmos::ConstArrayOfDouble const &coeffs(element[0].getDArray());
  Core::HWContext::ResourcePusher pushit(hwc, *itr);
  reg.setResource(hwc.getResource());
  unsigned int regValue(PAT::EXT_DAC_C0_CALDAT & (static_cast<unsigned int>(static_cast<int>(coeffs[Core::InstrCal::COEFF_C0] / COEFF_LSB[Core::InstrCal::COEFF_C0] + 0.5)) << PAT::EXT_DAC_C0_CALDAT_OFFSET));
  reg.write(PAT::EXT_DAC_C0, regValue);
#ifdef CHARACTERIZER_DEBUG
  std::cout << "  wr EXT_DAC_C{0-1}={0x" << std::hex << PAT::EXT_DAC_C0 << ",0x" << PAT::EXT_DAC_C1 << std::dec << "}, " << element.name() << "[" << itr.getInstrRelativeId() << ":" << itr->getName() << "][C0-C1]={0x" << std::hex << regValue << std::dec << "(" << coeffs[Core::InstrCal::COEFF_C0] << "), 0x";
#endif
  regValue = PAT::EXT_DAC_C1_CALDAT & (static_cast<unsigned int>(static_cast<int>(coeffs[Core::InstrCal::COEFF_C1] / COEFF_LSB[Core::InstrCal::COEFF_C1] + 0.5)) << PAT::EXT_DAC_C1_CALDAT_OFFSET);
  reg.write(PAT::EXT_DAC_C1, regValue);
#ifdef CHARACTERIZER_DEBUG
  std::cout << std::hex << regValue << std::dec << "(" << coeffs[Core::InstrCal::COEFF_C1] << ")}" << std::endl;
#endif
}

void TimingClockVernierTrefHwAccess::writeDefaultsToHw(Core::HWContext &hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingClockVernierTrefHwAccess::writeDefaultsToHw" << std::endl;
#endif
  Core::Register &reg(hwc.getRegister());
  Core::RsrcItemIter itr(hwc.getResource()); // per board: use first resource
  Core::HWContext::ResourcePusher pushit(hwc, *itr);
  reg.setResource(hwc.getResource());
  reg.write(PAT::TREF_DLY_OS, PAT::TREF_DLY_OS_CALDAT_RESET << PAT::TREF_DLY_OS_CALDAT_OFFSET);
  reg.write(PAT::TREF_DLY_GAIN, PAT::TREF_DLY_GAIN_CALDAT_RESET << PAT::TREF_DLY_GAIN_CALDAT_OFFSET);
}

void TimingClockVernierTrefHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingClockVernierTrefHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Register &reg(hwc.getRegister());
  Core::RsrcItemIter itr(hwc.getResource()); // per board: use first resource
  Cosmos::ConstArrayOfDouble const &coeffs(element[0].getDArray());
  Core::HWContext::ResourcePusher pushit(hwc, *itr);
  reg.setResource(hwc.getResource());
  unsigned int regValue(PAT::TREF_DLY_OS_CALDAT & (static_cast<unsigned int>(static_cast<int>(coeffs[Core::InstrCal::COEFF_C0] / COEFF_GO_LSB[Core::InstrCal::COEFF_C0] + 0.5)) << PAT::TREF_DLY_OS_CALDAT_OFFSET));
  reg.write(PAT::TREF_DLY_OS, regValue);
#ifdef CHARACTERIZER_DEBUG
  std::cout << "  wr TREF_DLY_{OFFSET,GAIN}={0x" << std::hex << PAT::TREF_DLY_OS << ",0x" << PAT::TREF_DLY_GAIN << std::dec << "}, " << element.name() << "[" << itr.getInstrRelativeId() << ":" << itr->getName() << "][C0-C1]={0x" << std::hex << regValue << std::dec << "(" << coeffs[Core::InstrCal::COEFF_C0] << "), 0x";
#endif
  regValue = PAT::TREF_DLY_GAIN_CALDAT & (static_cast<unsigned int>(static_cast<int>(coeffs[Core::InstrCal::COEFF_C1] / COEFF_GO_LSB[Core::InstrCal::COEFF_C1] + 0.5)) << PAT::TREF_DLY_GAIN_CALDAT_OFFSET);
  reg.write(PAT::TREF_DLY_GAIN, regValue);
#ifdef CHARACTERIZER_DEBUG
  std::cout << std::hex << regValue << std::dec << "(" << coeffs[Core::InstrCal::COEFF_C1] << ")}" << std::endl;
#endif
}



//Port Skew for TX is pins  0, 12, 24, 36, 48, 60, 72
//                         10, 22, 34, 46, 58, 70, 82
void TimingPortSkewHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingPortSkewHwAccess::writeDefaultsToHw" << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());
  Core::Resource allClocksRsrcs("MP1_CLOCK");  // Diff pin pairs (10, 11), (22, 23), etc.

  //Loop over pin 0 of all ports
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int pModValue(m_regMask & (static_cast<unsigned int>(static_cast<int>(m_default)) << m_regOffs));
    reg.write(m_regAddr, pModValue);

#ifdef CHARACTERIZER_DEBUG
    std::cout << "TimingPortSkewHwAccess::writeDataToHw Slot= "<<portItr.getSlotId() <<", fpgaPort=" << portItr.getInstrRelativeId() <<
      "reg.Write=0x"<<std::hex<<m_regAddr<<" ,0x"<< pModValue <<std::dec<<std::endl;
#endif
  }  //Port loop

  if (m_isTx){
    //Loop over pin 10 of all ports
    for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
      Core::Resource chanRsrcs(*portItr);
      chanRsrcs &= allClocksRsrcs;
      Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
      reg.setResource(hwc.getResource());
      
      unsigned int pModValue(m_regMask & (static_cast<unsigned int>(static_cast<int>(m_default)) << m_regOffs));
      reg.write(m_regAddr, pModValue);
      
      #ifdef CHARACTERIZER_DEBUG
     std::cout << "TimingPortSkewHwAccess::writeDataToHw ATX Slot= "<<portItr.getSlotId() <<", fpgaPort=" <<  portItr.getInstrRelativeId()<<
        "reg.Write=0x"<<std::hex<<m_regAddr<<" ,0x"<<pModValue <<std::dec<<std::endl;
     #endif
    }  //Port loop
  }
}

void TimingPortSkewHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingPortSkewHwAccess::writeDataToHw" << std::endl;
#endif 
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  //Loop over pin 0 of all ports
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int fpgaPort;
    if (m_isTx)    
       fpgaPort = portItr.getInstrRelativeId() * 2;
    else
       fpgaPort = portItr.getInstrRelativeId();
     
    unsigned int pModValue(static_cast<unsigned int>(static_cast<int>(element[fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    unsigned int regValue(m_regMask & (pModValue << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    std::cout << "TimingPortSkewHwAccess::writeDataToHw Slot= "<<portItr.getSlotId() <<", fpgaPort=" << fpgaPort <<
      ", reg.Write=0x"<<std::hex<<m_regAddr<<", 0x"<<regValue <<std::dec<<std::endl;
#endif
  }  //port loop

  if (m_isTx){
    //Loop over pin 10 and 11 of all ports
    for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
      Core::Resource chanRsrcs(*portItr);
      chanRsrcs &= allClocksRsrcs;
      Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
      reg.setResource(hwc.getResource());
      int freqIdx(FREQ_533_MHz);
      int fpgaPort = (portItr.getInstrRelativeId() * 2) + 1;
      
      
      unsigned int pModValue(static_cast<unsigned int>(static_cast<int>(element[fpgaPort][Core::InstrCal::COEFF_C0].getD())));
      unsigned int regValue(m_regMask & (pModValue << m_regOffs));
      reg.write(m_regAddr, regValue);
      
      #ifdef CHARACTERIZER_DEBUG
     std::cout << "TimingPortSkewHwAccess::writeDataToHw ATX Slot= "<<portItr.getSlotId() <<", fpgaPort=" << fpgaPort <<
        ", reg.Write=0x"<<std::hex<<m_regAddr<<", 0x"<<regValue <<std::dec<<std::endl;

     #endif
    }  //port loop
  }
}

void TimingSwingSkewHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingSwingSkewHwAccess::writeDefaultsToHw" << std::endl;
#endif 
  //std::string  seg1Name("Seg1");
  Core::Register &reg(hwc.getRegister());
  //for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) { // to support boardcast write.
  for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
    
    //std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
    //  if (rsrcSegName!=seg1Name) // Do it for seg1 only.
    //  continue;
    
    Core::HWContext::ResourcePusher pushit(hwc, *itr);
    reg.setResource(hwc.getResource()); 

    for (int idxDrh=0; idxDrh<=PAT::LVL_SWINGXCMM_P_DRL_INDEX; idxDrh++){
      reg.write(PAT::LVL_SWINGXCMM_P,PAT:: LVL_SWINGXCMM_P_DRH_INDEX_WE |(idxDrh << PAT::LVL_SWINGXCMM_P_DRH_INDEX_WE_OFFSET)); // DRH
      for (int idxDrl=0; idxDrl<=PAT::LVL_SWINGXCMM_P_DRL_INDEX; idxDrl++){
        reg.write(PAT::LVL_SWINGXCMM_P, PAT::LVL_SWINGXCMM_P_DRL_INDEX_WE | idxDrl);    // DRL   
				unsigned deskewData = dfltLvlSwingxCMM[0];  // array has 128 elements; only element 0 is used
				unsigned dpcData    = getRisingEdgeDpcValue(idxDrh, idxDrl) | getFallingEdgeDpcValue(idxDrh, idxDrl);
        reg.write(PAT::LVL_SWINGXCMM, (deskewData | dpcData));       
      }
    }
  } 
}

//TODO: write all the elements from the file to HW instead of just using the first element value of the file to write to all elments on the HW.
void TimingSwingSkewHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
  if (showDebug) {
		std::cout << " TimingSwingSkewHwAccess::writeDataToHw" << std::endl;
	}
  std::string  thisRegSegName("Seg1");
  Core::Register &reg(hwc.getRegister());
  for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {   
    Core::HWContext::ResourcePusher pushit(hwc, *itr);
    reg.setResource(hwc.getResource()); 

		if (showDebug) {
				std::cout << "  Slot= "<<itr.getSlotId() <<", chan=" << itr.getInstrRelativeId() << std::endl;
		}
    Cosmos::ConstArrayOfDouble const &swing(element[itr.getInstrRelativeId()].getDArray());
    unsigned int regValue( (static_cast<unsigned int>(static_cast<int>(swing[0] + 0.5))));
    
    for (int idxDrh=0; idxDrh<=PAT::LVL_SWINGXCMM_P_DRL_INDEX; idxDrh++){ // length of 0x1f
      reg.write(PAT::LVL_SWINGXCMM_P,PAT:: LVL_SWINGXCMM_P_DRH_INDEX_WE |(idxDrh << PAT::LVL_SWINGXCMM_P_DRH_INDEX_OFFSET)); // DRH
      for (int idxDrl=0; idxDrl<=PAT::LVL_SWINGXCMM_P_DRL_INDEX; idxDrl++){ // length of 0x1f
        reg.write(PAT::LVL_SWINGXCMM_P, PAT::LVL_SWINGXCMM_P_DRL_INDEX_WE | idxDrl);    // DRL  
				// For DPC, the calibrated values are the same as the default values.
				// They both come from a table of constants.
				unsigned dpcData = getRisingEdgeDpcValue(idxDrh, idxDrl) | getFallingEdgeDpcValue(idxDrh, idxDrl);
				if (showDebug) {
        if (itr.getInstrRelativeId()<1) {
					std::cout << "   reg.Write=0x"<<std::hex<<PAT::LVL_SWINGXCMM<<" ,0x"<< (regValue|dpcData)<<std::dec<<std::endl;
          std::cout <<"   PAT::LVL_SWINGXCMM_P_DRH_INDEX_WE | idxDrh =0x "<<std::hex<<  (idxDrh << PAT::LVL_SWINGXCMM_P_DRH_INDEX_OFFSET)<<
            " PAT::LVL_SWINGXCMM_P_DRL_INDEX_WE | idxDrl =0x "<<std::hex<<  (PAT::LVL_SWINGXCMM_P_DRL_INDEX_WE | idxDrl)<<std::dec<<std::endl;
				}
				}
        reg.write(PAT::LVL_SWINGXCMM, (regValue | dpcData));
      }
    }
  }
  
}

void TimingSkewHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingSkewHwAccess::writeDefaultsToHw" << std::endl;
#endif 

  std::string  seg1Name("Seg1");

  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) { // to support boardcast write.
  // for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {

    std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName!=seg1Name) // Do it for seg1 only.
      continue;

    //Core::HWContext::ResourcePusher pushit(hwc, *itr);

    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    unsigned int pModValue(m_regMask & (static_cast<unsigned int>(static_cast<int>(m_default))));
    reg.write(m_regAddr, pModValue | m_regWe);

#ifdef CHARACTERIZER_DEBUG
    std::cout << "TimingSkewHwAccess::writeDataToHw Slot= "<<segItr.getSlotId() <<", rsrcSegName=" <<  rsrcSegName<<
      " reg.Write=0x"<<std::hex<<m_regAddr<<" ,0x"<< pModValue <<std::dec<<std::endl;
#endif
  }  //Pin loop
}

void TimingSkewHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingSkewHwAccess::writeDataToHw" << std::endl;
#endif 
  int chan;
  Core::Register &reg(hwc.getRegister());

  //Loop on all pins
  for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
    Core::HWContext::ResourcePusher pushit(hwc, *itr);
    reg.setResource(hwc.getResource());
    chan = itr.getInstrRelativeId();
    unsigned int pModValue(static_cast<unsigned int>(static_cast<int>(element[chan][Core::InstrCal::COEFF_C0].getD())));
    unsigned int regValue((m_regMask & pModValue)| m_regWe);
    reg.write(m_regAddr, regValue);
#ifdef CHARACTERIZER_DEBUG
    if (chan<10)
      std::cout << "TimingSkewHwAccess::writeDataToHw Slot= "<<itr.getSlotId() <<", chan=" <<chan  <<
        " reg.Write=0x"<<std::hex<<m_regAddr<<", 0x"<<regValue <<std::dec<<std::endl;
#endif 

  }
}

void TimingSkewT0OffsetCmHwAccess::writeDefaultsToHw(Core::HWContext &hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << "TimingSkewT0OffsetCmHwAccess::writeDefaultsToHw" << std::endl;
#endif 

  static unsigned int regValue(valDefault);
  std::string const seg1Name("Seg1");
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    std::string const &rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName != seg1Name) // Do it for seg1 only.
      continue;

    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());
    reg.write(regAddr, regValue);
#ifdef CHARACTERIZER_DEBUG
    std::cout << "  Slot"<<segItr.getSlotId()<<": rsrcSegName="<<rsrcSegName
              << "val="<<valDefault<<" -> reg.Write=0x"<<std::hex<<regAddr<<" ,0x"<<regValue<<std::dec<<std::endl;
#endif
  }
}

void TimingSkewT0OffsetCmHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
  #ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingSkewT0OffsetCmHwAccess::writeDataToHw" << std::endl;
  #endif 

  std::string const seg1Name("Seg1");
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    std::string const &rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName != seg1Name) // Do it for seg1 only.
      continue;

    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());
    unsigned int regValue(static_cast<unsigned int>(static_cast<int>(element.getD())));
    regValue &= regMask;
    reg.write(regAddr, regValue);
    #ifdef CHARACTERIZER_DEBUG
    std::cout << "  Slot"<<segItr.getSlotId()<<": rsrcSegName="<<rsrcSegName
              << "val="<<element.getD()<<" -> reg.Write=0x"<<std::hex<<regAddr<<" ,0x"<<regValue<<std::dec<<std::endl;
    #endif
  }
}

//TODO implement the correct one
void TimingSlotSkewHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << "TimingSlotSkewHwAccess::writeDefaultsToHw" << std::endl;
#endif 

  std::string  seg1Name("Seg1");
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) { // to support boardcast write.

    std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName!=seg1Name) // Do it for seg1 only.
      continue;

    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    unsigned int pModValue(PAT::STARTUP_DLY_VAL & (static_cast<unsigned int>(static_cast<int>(m_default))));
    reg.write(PAT::STARTUP_DLY, pModValue);

#ifdef CHARACTERIZER_DEBUG
    std::cout << "TimingSlotSkewHwAccess::writeDataToHw Slot= "<<segItr.getSlotId() <<", rsrcSegName=" << rsrcSegName <<
      " reg.Write=0x"<<std::hex<<PAT::STARTUP_DLY<<" ,0x"<< pModValue <<std::dec<<std::endl;
#endif
  }  //Seg loop
}

void TimingSlotSkewHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingSlotSkewHwAccess::writeDataToHw" << std::endl;
#endif 

  std::string  seg1Name("Seg1");
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) { // to support boardcast write.

    std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName!=seg1Name) // Do it for seg1 only.
      continue;

    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());
    unsigned int pModValue(PAT::STARTUP_DLY_VAL &(static_cast<unsigned int>(static_cast<int>(element.getD()))));
    reg.write(PAT::STARTUP_DLY, pModValue);

#ifdef CHARACTERIZER_DEBUG
    std::cout << "TimingSlotSkewHwAccess::writeDataToHw Slot= "<<segItr.getSlotId() <<", rsrcSegName=" << rsrcSegName  <<
      " reg.Write=0x"<<std::hex<<PAT::STARTUP_DLY<<" ,0x"<< pModValue <<std::dec<<std::endl;
#endif
  }  //Seg loop

}

void TimingClockVernierCalHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingClockVernCalHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT Vernier ADJ = " << TimingClockVernierCalDefault[Core::InstrCal::COEFF_C0] << std::endl;
#endif 
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource clockRsrcs(*portItr);
    clockRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int regValue(m_regMask & ((static_cast<unsigned int>(static_cast<int>(TimingClockVernierCalDefault[Core::InstrCal::COEFF_C0]))) << m_regOffs));
    reg.write(m_regAddr, regValue);
  }
}

void TimingClockVernierCalHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingClockVernCalHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource clockRsrcs(*portItr);
    clockRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
    reg.setResource(hwc.getResource());
    unsigned int value(static_cast<unsigned int>(static_cast<int>(element[portItr.getInstrRelativeId()][Core::InstrCal::COEFF_C0].getD())));
    unsigned int regValue(m_regMask & (value << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    std::cout << " port " << portNum << " Vernier ADJ = " << element[portItr.getInstrRelativeId()][Core::InstrCal::COEFF_C0].getD() << std::endl;
#endif
  }

}

void TimingDataVernierCalHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingDataVernCalHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT Vernier ADJ = " << TimingClockVernierCalDefault[Core::InstrCal::COEFF_C0] << std::endl;
#endif 
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource clockRsrcs(*portItr);
    clockRsrcs -= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int regValue(m_regMask & ((static_cast<unsigned int>(static_cast<int>(TimingClockVernierCalDefault[Core::InstrCal::COEFF_C0]))) << m_regOffs));
    reg.write(m_regAddr, regValue);
  }
}

void TimingDataVernierCalHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingDataVernCalHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource clockRsrcs(*portItr);
    clockRsrcs -= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int value(static_cast<unsigned int>(static_cast<int>(element[portItr.getInstrRelativeId()][Core::InstrCal::COEFF_C0].getD())));
    unsigned int regValue(m_regMask & (value << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    std::cout << " port " << portNum << " Vernier ADJ = " << element[portItr.getInstrRelativeId()][Core::InstrCal::COEFF_C0].getD() << std::endl;
#endif
  }  //port loop

}


//Vernier0 for TX is pins 0, 12, 24, 36, 48, 60, 72 + 69 & 81
void TimingBitCellVern0TxHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellVern0TxHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT TX whole Vern0 UI = " << TimingBitCellVern0TxDefault[BITCELL_VERN0_UI] << std::endl;
  std::cout << " DEFAULT TX partial Vern0 UI = " << TimingBitCellVern0TxDefault[BITCELL_VERN0_PARTIAL] << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());
  Core::Resource allClocksRsrcs("MP1_CLOCK");

  //Loop over all ports updating the 'normal' pin set 0, 12, 24, 36, 48, 60, 72
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs -= allClocksRsrcs;  //remove clock resources
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    int fpgaPort = (portNum == 6) ? 7 : portNum;

    unsigned int wholeVern0(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0TxDefault[BITCELL_VERN0_UI]))) << m_bitShiftOffs));
    reg.write(m_bitShiftAddr, wholeVern0);

    unsigned int partVern0(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0TxDefault[BITCELL_VERN0_PARTIAL]))) << m_phaseOffs));
    reg.write(m_phaseAddr, partVern0);
  }  //port loop

  //Loop over all ports updating the 'special' pin set 69 & 81
  Core::Resource specialClockRsrcs("MP1_CLOCK_SPECIAL");
  Core::Resource tmpRsrcs(hwc.getResource());
  tmpRsrcs &= specialClockRsrcs;
  for (PortRsrcIter portItr(tmpRsrcs); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    int fpgaPort = (portNum == 5) ? 6 : 8;

    unsigned int wholeVern0(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0TxDefault[BITCELL_VERN0_UI]))) << m_bitShiftOffs));
    reg.write(m_bitShiftAddr, wholeVern0);

    unsigned int partVern0(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0TxDefault[BITCELL_VERN0_PARTIAL]))) << m_phaseOffs));
    reg.write(m_phaseAddr, partVern0);
  }  //port loop
}

namespace {
    // This struct defines the adjustment to be applied to bit cell alignment
    // at the higher frequencies.  The first element is the threshold
    // frequency, and the second is the adjustment to be applied at that
    // frequency, and all other frequencies up to the next threshold.
    struct BitCellAdj {
      double frequency;
      int adjustment;
    };
    BitCellAdj adjustmentsRX[] = {
      {533.333333e+6,  0},
      //{800.0000e+6,  0},
      {829.118647e+6,  0},  //was -4
      {860.511144e+6, -3},  //was -9
      {1036.00004e+6, -1},  //was -7
      {1058.00004e+6,  0},  //was -3
    };
    unsigned const NUM_PNTS_RX = sizeof(adjustmentsRX) / sizeof(*adjustmentsRX);

    BitCellAdj adjustmentsTX[] = {
      {533.333333e+6,  0},
      {970.00004e+6,   0},  //was -5},
      {1000.00004e+6, -4}, //was -10},
    };
    unsigned const NUM_PNTS_TX = sizeof(adjustmentsTX) / sizeof(*adjustmentsTX);
}

void TimingBitCellVern0TxHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellVern0TxHwAccess::writeDataToHw " << element.name() << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());
  Core::Resource allClocksRsrcs("MP1_CLOCK");

  // Choose the two calibrated frequencies that bracket the desired test
  // frequency.
  int freqIdx1=0, freqIdx2=0;
  double delta_x;
  _interpolate(m_targetFreq, freqIdx1, freqIdx2, delta_x);

  // For periods less than 1.25 nsec (freq > 800 MHz), an additional non-linear
  // adjustment to the phaser value must be applied.
  int adjustment = 0;
  for (int i=NUM_PNTS_TX-1; i >= 0; --i) {
    if (m_targetFreq >= adjustmentsTX[i].frequency) {
      adjustment = adjustmentsTX[i].adjustment;
      break;
    }
  }

  //Loop over all ports updating the 'normal' pin set 0, 12, 24, 36, 48, 60, 72
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs -= allClocksRsrcs;  //remove clock resources (pins 10,11, etc.)
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    int fpgaPort = (portNum == 6) ? 7 : portNum;

    // Retrieve the cal values corresponding to the two "bracket"
    // frequencies.

    // TODO:  Interpolation must be done before shifting bits left.  This code
    // works only because the bit shift for these registers happens to be
    // zero.
    int wholeVern0Lower(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int wholeVern0Upper(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int partVern0Lower(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));
    int partVern0Upper(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));

    // Interpolate between calibrated frequencies.  If target frequency
    // happens to == one of the cal frequencies, this still works correctly.
    double vernCompositeUpper  = wholeVern0Upper + (static_cast<double>(partVern0Upper)/partialVernierWeight);
    double vernCompositeLower  = wholeVern0Lower + (static_cast<double>(partVern0Lower)/partialVernierWeight);
    double vernCompositeInterp = (delta_x * (vernCompositeUpper - vernCompositeLower)) + vernCompositeLower;
    int wholeVern0 = static_cast<int>(vernCompositeInterp);   // truncate
    int partVern0  = static_cast<int>((vernCompositeInterp - wholeVern0) * partialVernierWeight);

    if (adjustment != 0) {
      if (showDebug) {
        std::cout << "Applying TX bit cell non-linearity adjustment of " << adjustment
                  << " to partVern0 for fpga port " << fpgaPort << std::endl;
      }
      partVern0 += adjustment;
      if (partVern0 < 0) {
        if (showDebug) {
          std::cout << "Applying TX bit cell non-linearity adjustment of " << -1
                    << " to wholeVern0 " << std::endl;
        }
        wholeVern0 -= 1;
        partVern0 += 64;
      }
      if (partVern0 > 63) {
        if (showDebug) {
          std::cout << "Applying TX bit cell non-linearity adjustment of " <<  1
                    << " to wholeVern0 " << std::endl;
        }
        wholeVern0 += 1;
        partVern0 -= 64;
      }
    }

    // Write the interpolated values to hardware.
    reg.write(m_bitShiftAddr, wholeVern0);
    reg.write(m_phaseAddr, partVern0);

    if (showDebug) {
      std::cout << " TX FPGA port " << fpgaPort << " freq " << m_targetFreq << " TX whole Vern0 UI = " << wholeVern0 << std::endl;
      std::cout << " TX FPGA port " << fpgaPort << " freq " << m_targetFreq << " TX partial Vern0 UI = " << partVern0 << std::endl;
    }
  }  //Port loop

  //Loop over all ports updating the 'special' pin set 69 & 81
  Core::Resource specialClockRsrcs("MP1_CLOCK_SPECIAL");
  Core::Resource tmpRsrcs(hwc.getResource());
  tmpRsrcs &= specialClockRsrcs;
  for (PortRsrcIter portItr(tmpRsrcs); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    int fpgaPort = (portNum == 5) ? 6 : 8;

    // Retrieve the cal values corresponding to the two "bracket"
    // frequencies.
    int wholeVern0Lower(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int wholeVern0Upper(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int partVern0Lower(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));
    int partVern0Upper(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));

    // Interpolate between calibrated frequencies.  If target frequency
    // happens to == one of the cal frequencies, this still works correctly.
    double vernCompositeUpper  = wholeVern0Upper + (static_cast<double>(partVern0Upper)/partialVernierWeight);
    double vernCompositeLower  = wholeVern0Lower + (static_cast<double>(partVern0Lower)/partialVernierWeight);
    double vernCompositeInterp = (delta_x * (vernCompositeUpper - vernCompositeLower)) + vernCompositeLower;
    int wholeVern0 = static_cast<int>(vernCompositeInterp);   // truncate
    int partVern0  = static_cast<int>((vernCompositeInterp - wholeVern0) * partialVernierWeight);

    // Write the interpolated values to hardware.
    reg.write(m_bitShiftAddr, wholeVern0);
    reg.write(m_phaseAddr, partVern0);

    if (showDebug) {
      std::cout << " TX Spec FPGA port " << fpgaPort << " freq " << m_targetFreq << " TX whole Vern0 UI = " << wholeVern0 << std::endl;
      std::cout << " TX Spec FPGA port " << fpgaPort << " freq " << m_targetFreq << " TX partial Vern0 UI = " << partVern0 << std::endl;
    }
  }  //Port loop
}


//Vernier0 for ATX is pins 10, 22, 34, 46, 58, 70, 82
void TimingBitCellVern0AtxHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellVern0AtxHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT ATX whole Vern0 UI = " << TimingBitCellVern0TxDefault[BITCELL_VERN0_UI] << std::endl;
  std::cout << " DEFAULT ATX partial Vern0 UI = " << TimingBitCellVern0TxDefault[BITCELL_VERN0_PARTIAL] << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());
  Core::Resource allClocksRsrcs("MP1_CLOCK");

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int wholeVern0(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0TxDefault[BITCELL_VERN0_UI]))) << m_bitShiftOffs));
    reg.write(m_bitShiftAddr, wholeVern0);

    unsigned int partVern0(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0TxDefault[BITCELL_VERN0_PARTIAL]))) << m_phaseOffs));
    reg.write(m_phaseAddr, partVern0);
  }
}


void TimingBitCellVern0AtxHwAccess::writeDataToHw(Core::HWContext& hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellVern0AtxHwAccess::writeDataToHw" << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());
  Core::Resource allClocksRsrcs("MP1_CLOCK");

  // Choose the two calibrated frequencies that bracket the desired test
  // frequency.
  int freqIdx1=0, freqIdx2=0;
  double delta_x;
  _interpolate(m_targetFreq, freqIdx1, freqIdx2, delta_x);

  // For periods less than 1.25 nsec (freq > 800 MHz), an additional non-linear
  // adjustment to the phaser value must be applied.
  int adjustment = 0;
  for (int i=NUM_PNTS_TX-1; i >= 0; --i) {
    if (m_targetFreq >= adjustmentsTX[i].frequency) {
      adjustment = adjustmentsTX[i].adjustment;
      break;
    }
  }

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    int fpgaPort = (portNum == 6) ? 7 : portNum;

    int wholeVern0Lower(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][portItr.getInstrRelativeId()].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int wholeVern0Upper(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][portItr.getInstrRelativeId()].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int partVern0Lower(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][portItr.getInstrRelativeId()].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));
    int partVern0Upper(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][portItr.getInstrRelativeId()].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));

    // Interpolate between calibrated frequencies.
    double vernCompositeUpper  = wholeVern0Upper + (static_cast<double>(partVern0Upper)/partialVernierWeight);
    double vernCompositeLower  = wholeVern0Lower + (static_cast<double>(partVern0Lower)/partialVernierWeight);
    double vernCompositeInterp = (delta_x * (vernCompositeUpper - vernCompositeLower)) + vernCompositeLower;
    int wholeVern0 = static_cast<int>(vernCompositeInterp);   // truncate
    int partVern0  = static_cast<int>((vernCompositeInterp - wholeVern0) * partialVernierWeight);

    if (adjustment != 0) {
      if (showDebug) {
        std::cout << "Applying ATX bit cell non-linearity adjustment of " << adjustment
                  << " to partVern0 for fpga port " << fpgaPort << std::endl;
      }
      partVern0 += adjustment;
      if (partVern0 < 0) {
        if (showDebug) {
          std::cout << "Applying ATX bit cell non-linearity adjustment of " << -1
                    << " to wholeVern0 " << std::endl;
        }
        wholeVern0 -= 1;
        partVern0 += 64;
      }
      if (partVern0 > 63) {
        if (showDebug) {
          std::cout << "Applying ATX bit cell non-linearity adjustment of " <<  1
                    << " to wholeVern0 " << std::endl;
        }
        wholeVern0 += 1;
        partVern0 -= 64;
      }
    }

    // Write the interpolated values to hardware.
    reg.write(m_bitShiftAddr, wholeVern0);
    reg.write(m_phaseAddr, partVern0);

    if (showDebug) {
      std::cout << " ATX port " << portItr.getInstrRelativeId() << " freq " << m_targetFreq << " ATX whole Vern0 UI = " << wholeVern0 << std::endl;
      std::cout << " ATX port " << portItr.getInstrRelativeId() << " freq " << m_targetFreq << " ATX partial Vern0 UI = " << partVern0 << std::endl;
    }
  }
}

//Vernier0 for RX is pins  0, 12, 24, 36, 48, 60, 72
//                         10, 22, 34, 46, 58, 70, 82
void TimingBitCellVern0RxHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellVern0RxHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT RX whole Vern0 UI = " << TimingBitCellVern0RxDefault[BITCELL_VERN0_UI] << std::endl;
  std::cout << " DEFAULT RX partial Vern0 UI = " << TimingBitCellVern0RxDefault[BITCELL_VERN0_PARTIAL] << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());
  //Loop over pin 0 of all ports
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int freqIdx(FREQ_533_MHz);
    int fpgaPort = portItr.getInstrRelativeId() * 2;

    unsigned int wholeVern0(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0RxDefault[BITCELL_VERN0_UI]))) << m_bitShiftOffs));
    reg.write(m_bitShiftAddr, wholeVern0);

    unsigned int partVern0(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0RxDefault[BITCELL_VERN0_PARTIAL]))) << m_phaseOffs));
    reg.write(m_phaseAddr, partVern0);
  }  //Port loop

  //Loop over pin 10 of all ports
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int freqIdx(FREQ_533_MHz);
    int fpgaPort = (portItr.getInstrRelativeId() * 2) + 1;

    unsigned int wholeVern0(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0RxDefault[BITCELL_VERN0_UI]))) << m_bitShiftOffs));
    reg.write(m_bitShiftAddr, wholeVern0);

    unsigned int partVern0(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(TimingBitCellVern0RxDefault[BITCELL_VERN0_PARTIAL]))) << m_phaseOffs));
    reg.write(m_phaseAddr, partVern0);

#ifdef CHARACTERIZER_DEBUG
    std::cout << " FPGA port " << fpgaPort << " DEFAULT RX whole Vern0 UI = " << TimingBitCellVern0RxDefault[BITCELL_VERN0_UI] << std::endl;
    std::cout << " FPGA port " << fpgaPort << " DEFAULT RX partial Vern0 UI = " << TimingBitCellVern0RxDefault[BITCELL_VERN0_PARTIAL] << std::endl;

    //Need to fill out
#endif
  }  //port loop
}


void TimingBitCellVern0RxHwAccess::writeDataToHw(Core::HWContext& hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellVern0RxHwAccess::writeDataToHw" << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());

  // Choose the two calibrated frequencies that bracket the desired test
  // frequency.
  int freqIdx1=0, freqIdx2=0;
  double delta_x;
  _interpolate(m_targetFreq, freqIdx1, freqIdx2, delta_x);

  // For periods less than 1.25 nsec (freq > 800 MHz), an additional non-linear
  // adjustment to the phaser value must be applied.
  int adjustment = 0;
  for (int i=NUM_PNTS_RX-1; i >= 0; --i) {
    if (m_targetFreq >= adjustmentsRX[i].frequency) {
      adjustment = adjustmentsRX[i].adjustment;
      break;
    }
  }

  //Loop over pin 0 of all ports
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int fpgaPort = portItr.getInstrRelativeId() * 2;

    // Retrieve the cal values corresponding to the two "bracket"
    // frequencies.
    int wholeVern0Lower(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int wholeVern0Upper(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int partVern0Lower(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));
    int partVern0Upper(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));

    // Interpolate between calibrated frequencies.
    double vernCompositeUpper  = wholeVern0Upper + (static_cast<double>(partVern0Upper)/partialVernierWeight);
    double vernCompositeLower  = wholeVern0Lower + (static_cast<double>(partVern0Lower)/partialVernierWeight);
    double vernCompositeInterp = (delta_x * (vernCompositeUpper - vernCompositeLower)) + vernCompositeLower;
    int wholeVern0 = static_cast<int>(vernCompositeInterp);   // truncate
    int partVern0  = static_cast<int>((vernCompositeInterp - wholeVern0) * partialVernierWeight);

    if (adjustment != 0) {
      if (showDebug) {
        std::cout << "Applying RX bit cell non-linearity adjustment of " << adjustment
                  << " to partVern0 for fpga port " << fpgaPort << std::endl;
      }
      partVern0 += adjustment;
      if (partVern0 < 0) {
        if (showDebug) {
          std::cout << "Applying RX bit cell non-linearity adjustment of " << -1
                    << " to wholeVern0 " << std::endl;
        }
        wholeVern0 -= 1;
        partVern0 += 64;
      }
      if (partVern0 > 63) {
        if (showDebug) {
          std::cout << "Applying RX bit cell non-linearity adjustment of " <<  1
                    << " to wholeVern0 " << std::endl;
        }
        wholeVern0 += 1;
        partVern0 -= 64;
      }
    }

    reg.write(m_bitShiftAddr, wholeVern0);
    reg.write(m_phaseAddr, partVern0);

    if (showDebug) {
      std::cout << " RX FPGA port " << fpgaPort << " RX whole Vern0 UI = " << wholeVern0 << std::endl;
      std::cout << " RX FPGA port " << fpgaPort << " RX partial Vern0 UI = " << partVern0 << std::endl;
    }
  }  //Port loop

  //Loop over pin 10 of all ports
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int fpgaPort = (portItr.getInstrRelativeId() * 2) + 1;

    int wholeVern0Lower(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int wholeVern0Upper(m_bitShiftMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort].getD(BITCELL_VERN0_UI)))) << m_bitShiftOffs));
    int partVern0Lower(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));
    int partVern0Upper(m_phaseMask & ((static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort].getD(BITCELL_VERN0_PARTIAL)))) << m_phaseOffs));

    // Interpolate between calibrated frequencies.
    double vernCompositeUpper  = wholeVern0Upper + (static_cast<double>(partVern0Upper)/partialVernierWeight);
    double vernCompositeLower  = wholeVern0Lower + (static_cast<double>(partVern0Lower)/partialVernierWeight);
    double vernCompositeInterp = (delta_x * (vernCompositeUpper - vernCompositeLower)) + vernCompositeLower;
    int wholeVern0 = static_cast<int>(vernCompositeInterp);   // truncate
    int partVern0  = static_cast<int>((vernCompositeInterp - wholeVern0) * partialVernierWeight);

    reg.write(m_bitShiftAddr, wholeVern0);
    reg.write(m_phaseAddr, partVern0);

    if (adjustment != 0) {
      if (showDebug) {
        std::cout << "Applying bit cell non-linearity adjustment of " << adjustment
                  << " to partVern0 for fpga port " << fpgaPort << std::endl;
      }
      partVern0 += adjustment;
      if (partVern0 < 0) {
        if (showDebug) {
          std::cout << "Applying bit cell non-linearity adjustment of " << -1
                    << " to wholeVern0 " << std::endl;
        }
        wholeVern0 -= 1;
        partVern0 += 64;
      }
      if (partVern0 > 63) {
        if (showDebug) {
          std::cout << "Applying bit cell non-linearity adjustment of " <<  1
                    << " to wholeVern0 " << std::endl;
        }
        wholeVern0 += 1;
        partVern0 -= 64;
      }
    }

    if (showDebug) {
      std::cout << " RX FPGA port " << fpgaPort << " RX whole Vern0 UI = " << wholeVern0 << std::endl;
      std::cout << " RX FPGA port " << fpgaPort << " RX partial Vern0 UI = " << partVern0 << std::endl;
    }
  }  //port loop
}


//PhaserMod for TX is pins 0, 12, 24, 36, 48, 60, 72 + 69 & 81
void TimingBitCellPhaserModTxHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellPhaserModTxHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT TX Phaser Mod = " << TimingBitCellPhaserModDefault[Core::InstrCal::COEFF_C0] << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());

  //Loop over all ports updating the 'normal' pin set 0, 12, 24, 36, 48, 60, 72
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int pModValue(m_regMask & (static_cast<unsigned int>(static_cast<int>(TimingBitCellPhaserModDefault[Core::InstrCal::COEFF_C0])) << m_regOffs));
    reg.write(m_regAddr, pModValue);
  }  //port loop

  //Loop over all ports updating the 'special' pin set 69 & 81
  Core::Resource specialClockRsrcs("MP1_CLOCK_SPECIAL");
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= specialClockRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int pModValue(m_regMask & (static_cast<unsigned int>(static_cast<int>(TimingBitCellPhaserModDefault[Core::InstrCal::COEFF_C0])) << m_regOffs));
    reg.write(m_regAddr, pModValue);
  }  //port loop
}

void TimingBitCellPhaserModTxHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellPhaserModTxHwAccess::writeDataToHw" << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());

  // Choose the two calibrated frequencies that bracket the desired test
  // frequency.
  int freqIdx1=0, freqIdx2=0;
  double delta_x;
  _interpolate(m_targetFreq, freqIdx1, freqIdx2, delta_x);

  //Loop over all ports updating the 'normal' pin set 0, 12, 24, 36, 48, 60, 72
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    int fpgaPort = (portNum == 6) ? 7 : portNum;

//    std::cout << "TimingBitCellPhaserModTxHwAccess::writeDataToHw Getting element for FPGA port " << fpgaPort << " channel " << chanRsrcs.getFirstResourceItem().getInstrRelativeId() << std::endl;

    int pModValue_lower(static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    int pModValue_upper(static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    // Interpolate between calibrated frequencies.
    int pModValue = rint((delta_x * (pModValue_upper - pModValue_lower))) + pModValue_lower;

    int regValue(m_regMask & (pModValue << m_regOffs));
    reg.write(m_regAddr, regValue);

    if (showDebug) {
      std::cout << " FPGA port " << fpgaPort << " TX Phaser Mod = " << pModValue << std::endl;
    }
  }  //port loop

  //Loop over all ports updating the 'special' pin set 69 & 81
  Core::Resource specialClockRsrcs("MP1_CLOCK_SPECIAL");
  Core::Resource tmpRsrcs(hwc.getResource());
  tmpRsrcs &= specialClockRsrcs;
  for (PortRsrcIter portItr(tmpRsrcs); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int portNum = portItr.getFirstResourceItem().getInstrRelativeId() / LTXC::MAX_CHANNELS_PER_PORT_MP1;
    int fpgaPort = (portNum == 5) ? 6 : 8;

    int pModValue_lower(static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    int pModValue_upper(static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    // Interpolate between calibrated frequencies.
    int pModValue = rint((delta_x * (pModValue_upper - pModValue_lower))) + pModValue_lower;
    int regValue(m_regMask & (pModValue << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    std::cout << " FPGA port " << fpgaPort << " TX Phaser Mod = " << pModValue << std::endl;
#endif
  }  //port loop
}

//PhaserMod for ATX is pins 10, 22, 34, 46, 58, 70, 82
void TimingBitCellPhaserModAtxHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellPhaserModAtxHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT ATX Phaser Mod = " << TimingBitCellPhaserModDefault[Core::InstrCal::COEFF_C0] << std::endl;
#endif 
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int pModValue(m_regMask & (static_cast<unsigned int>(static_cast<int>(TimingBitCellPhaserModDefault[Core::InstrCal::COEFF_C0])) << m_regOffs));
    reg.write(m_regAddr, pModValue);
  }  //port loop
}

void TimingBitCellPhaserModAtxHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellPhaserModAtxHwAccess::writeDataToHw" << std::endl;
#endif 
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  // Choose the two calibrated frequencies that bracket the desired test
  // frequency.
  int freqIdx1=0, freqIdx2=0;
  double delta_x;
  _interpolate(m_targetFreq, freqIdx1, freqIdx2, delta_x);

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());

//    std::cout << " Getting element for FPGA port " << portItr.getInstrRelativeId() << " channel " << chanRsrcs.getFirstResourceItem().getInstrRelativeId() << std::endl;

    int pModValue_lower(static_cast<unsigned int>(static_cast<int>(element[freqIdx1][portItr.getInstrRelativeId()][Core::InstrCal::COEFF_C0].getD())));
    int pModValue_upper(static_cast<unsigned int>(static_cast<int>(element[freqIdx2][portItr.getInstrRelativeId()][Core::InstrCal::COEFF_C0].getD())));
    // Interpolate between calibrated frequencies.
    int pModValue = rint((delta_x * (pModValue_upper - pModValue_lower))) + pModValue_lower;

    int regValue(m_regMask & (pModValue << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
     if (showDebug) {
       std::cout << " Port " << portItr.getInstrRelativeId() << " ATX Phaser Mod = " << pModValue << std::endl;
     }
    //Need to fill out
#endif
  }  //port loop
}

//PhaserMod for RX is pins  0, 12, 24, 36, 48, 60, 72
//                         10, 22, 34, 46, 58, 70, 82
void TimingBitCellPhaserModRxHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellPhaserModRxHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT RX Phaser Mod = " << TimingBitCellPhaserModDefault[Core::InstrCal::COEFF_C0] << std::endl;
#endif 
  Core::Register &reg(hwc.getRegister());
  Core::Resource allClocksRsrcs("MP1_CLOCK");

  //Loop over pin 0 of all ports
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int pModValue(m_regMask & (static_cast<unsigned int>(static_cast<int>(TimingBitCellPhaserModDefault[Core::InstrCal::COEFF_C0]) << m_regOffs)));
    reg.write(m_regAddr, pModValue);
  }  //Port loop

  //Loop over pin 10 of all ports
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int pModValue(m_regMask & (static_cast<unsigned int>(static_cast<int>(TimingBitCellPhaserModDefault[Core::InstrCal::COEFF_C0]) << m_regOffs)));
    reg.write(m_regAddr, pModValue);
  }  //Port loop
}

void TimingBitCellPhaserModRxHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingBitCellPhaserModRxHwAccess::writeDataToHw" << std::endl;
#endif 
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  // Choose the two calibrated frequencies that bracket the desired test
  // frequency.
  int freqIdx1=0, freqIdx2=0;
  double delta_x;
  _interpolate(m_targetFreq, freqIdx1, freqIdx2, delta_x);

  //Loop over pin 0 of all ports
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int fpgaPort = portItr.getInstrRelativeId() * 2;

    int pModValue_lower(static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    int pModValue_upper(static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    // Interpolate between calibrated frequencies.
    int pModValue = rint((delta_x * (pModValue_upper - pModValue_lower))) + pModValue_lower;

    int regValue(m_regMask & (pModValue << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    if (showDebug) {
      std::cout << " FPGA port " << fpgaPort << " RX Phaser Mod = " << pModValue << std::endl;
    }
#endif
  }  //port loop

  //Loop over pin 10 of all ports
  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    chanRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
    reg.setResource(hwc.getResource());
    int fpgaPort = (portItr.getInstrRelativeId() * 2) + 1;

    int pModValue_lower(static_cast<unsigned int>(static_cast<int>(element[freqIdx1][fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    int pModValue_upper(static_cast<unsigned int>(static_cast<int>(element[freqIdx2][fpgaPort][Core::InstrCal::COEFF_C0].getD())));
    // Interpolate between calibrated frequencies.
    int pModValue = rint((delta_x * (pModValue_upper - pModValue_lower))) + pModValue_lower;

    int regValue(m_regMask & (pModValue << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    if (showDebug) {
      std::cout << " FPGA port " << fpgaPort << " RX Phaser Mod = " << pModValue << std::endl;
    }
#endif
  }  //port loop

}


void TimingClkDivOffsetClockHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingClkDivOffsetClockHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT Clock Div Offset = " << TimingClkDivOffsetDefault << std::endl;
#endif 
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource clockRsrcs(*portItr);
    clockRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int regValue(m_regMask & ((static_cast<unsigned int>(static_cast<int>(TimingClkDivOffsetDefault))) << m_regOffs));
    reg.write(m_regAddr, regValue);
  }
}


void TimingClkDivOffsetClockHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingClkDivOffsetClockHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource clockRsrcs(*portItr);
    clockRsrcs &= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
    reg.setResource(hwc.getResource());
    unsigned int value(static_cast<unsigned int>(static_cast<int>(element[portItr.getInstrRelativeId()].getD())));
    unsigned int regValue(m_regMask & (value << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    std::cout << " port " << portItr.getInstrRelativeId() << " Clock Div Offset = " << element[portItr.getInstrRelativeId()].getD() << std::endl;
#endif
  }

}

void TimingClkDivOffsetDataHwAccess::writeDefaultsToHw(Core::HWContext& hwc)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingClkDivOffsetDataHwAccess::writeDefaultsToHw" << std::endl;
  std::cout << " DEFAULT Clock Div Offset = " << TimingClkDivOffsetDefault << std::endl;
#endif 
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource clockRsrcs(*portItr);
    clockRsrcs -= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int regValue(m_regMask & ((static_cast<unsigned int>(static_cast<int>(TimingClkDivOffsetDefault))) << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    //Need to fill out
#endif
  }
}

void TimingClkDivOffsetDataHwAccess::writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << " TimingClkDivOffsetDataHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
    Core::Resource clockRsrcs(*portItr);
    clockRsrcs -= allClocksRsrcs;
    Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
    reg.setResource(hwc.getResource());

    unsigned int value(static_cast<unsigned int>(static_cast<int>(element[portItr.getInstrRelativeId()].getD())));
    unsigned int regValue(m_regMask & (value << m_regOffs));
    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
    std::cout << " port " << portItr.getInstrRelativeId() << " Clock Div Offset = " << element[portItr.getInstrRelativeId()].getD() << std::endl;
#endif
  }  //port loop

}

//Port Skew for TX is pins  0, 12, 24, 36, 48, 60, 72
//                         10, 22, 34, 46, 58, 70, 82
void MP1BoardCalData::Timing::FixtureCalCache::writeFixtureDataToHw(Core::HWContext &hwc)

{
    m_regAddr = PAT::TX_PORT2PORT_DESKEW; 
    m_regMask = PAT::TX_PORT2PORT_DESKEW_VAL;
    m_regOffs = PAT::TX_PORT2PORT_DESKEW_VAL_OFFSET;
    m_default = fixtureCalPortToPortDefault;

    writeFixtureDataToHw(hwc, fixtureTxPortToPort.getElement());
    writeFixtureDataToHw(hwc, fixtureAtxPortToPort.getElement(), true);

    m_regAddr = PAT::RX_PORT2PORT_DESKEW; 
    m_regMask = PAT::RX_PORT2PORT_DESKEW_VAL;
    m_regOffs = PAT::RX_PORT2PORT_DESKEW_VAL_OFFSET;
    m_default = fixtureCalPortToPortDefault;

    writeFixtureDataToHw(hwc, fixtureRxPortToPort.getElement());
}

void MP1BoardCalData::Timing::FixtureCalCache::writeFixtureDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element, bool isAtx)
{
#ifdef CHARACTERIZER_DEBUG
    std::cout << " FixtureCalPortSkewHwAccess::writeDataToHw" << std::endl;
#endif 
    Core::Resource allClocksRsrcs("MP1_CLOCK");
    Core::Register &reg(hwc.getRegister());

    if (isAtx)
    {
	//Loop over pin 10 and 11 of all ports
	for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr)
	{
	    Core::Resource chanRsrcs(*portItr);
	    chanRsrcs &= allClocksRsrcs;
	    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
	    reg.setResource(hwc.getResource());
	    int freqIdx(FREQ_533_MHz);
	    int fpgaPort = portItr.getInstrRelativeId();

	    unsigned int pModValue(static_cast<unsigned int>(static_cast<int>(element[fpgaPort][Core::InstrCal::COEFF_C0].getD())));
	    unsigned int regValue(m_regMask & (pModValue << m_regOffs));
	    reg.write(m_regAddr, regValue);
      
#ifdef CHARACTERIZER_DEBUG
	    std::cout << "FixtureCalPortSkewHwAccess::writeDataToHw ATX Slot= "<<portItr.getSlotId() <<", fpgaPort=" << fpgaPort <<
		", reg.Write=0x"<<std::hex<<m_regAddr<<", 0x"<<regValue <<std::dec<<std::endl;

#endif
	}  //port loop
    }
    else
    {
	//Loop over pin 0 of all ports
	for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr)
	{
	    Core::Resource chanRsrcs(*portItr);
	    Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
	    reg.setResource(hwc.getResource());
	    int fpgaPort;
	    fpgaPort = portItr.getInstrRelativeId();
     
	    unsigned int pModValue(static_cast<unsigned int>(static_cast<int>(element[fpgaPort][Core::InstrCal::COEFF_C0].getD())));
	    unsigned int regValue(m_regMask & (pModValue << m_regOffs));
	    reg.write(m_regAddr, regValue);

#ifdef CHARACTERIZER_DEBUG
	    std::cout << "FixtureCalPortSkewHwAccess::writeDataToHw Slot= "<<portItr.getSlotId() <<", fpgaPort=" << fpgaPort <<
		", reg.Write Addr = 0x" << std::hex << m_regAddr << ",  value = " << std::dec << regValue << ",  0x" << std::hex << regValue << std::dec << std::endl;
#endif
	}  //port loop

    }
}

void MP1BoardCalData::Timing::FixtureCalCache::getCurrentPort2PortSkew(MP1BoardCalData *myCal)
{
    for (int portNum = 0; portNum < MAX_PORT_PER_BOARD_MP1; portNum++)
    {
	int fpgaPort = portNum * 2;  //for reading out of drive port info
	double portCal = myCal->timing.deskew.drivePort.getElement()[fpgaPort].getD();
	myCal->timing.fixtureCalCache.fixtureTxPortToPort.accessElement()[portNum].setI(static_cast<unsigned int>(static_cast<int>(portCal)));
#ifdef CHARACTERIZER_DEBUG
	    std::cout << "FixtureCalCache::getCurrentPort2PortSkew -- Port = "<< portNum << " TX skew =" <<
		static_cast<unsigned int>(static_cast<int>(portCal)) << std::endl;
#endif

	fpgaPort++;
	portCal = myCal->timing.deskew.drivePort.getElement()[fpgaPort].getD();
	myCal->timing.fixtureCalCache.fixtureAtxPortToPort.accessElement()[portNum].setI(static_cast<unsigned int>(static_cast<int>(portCal)));
#ifdef CHARACTERIZER_DEBUG
	    std::cout << "FixtureCalCache::getCurrentPort2PortSkew -- Port = "<< portNum << " ATX skew =" <<
		static_cast<unsigned int>(static_cast<int>(portCal)) << std::endl;
#endif

	portCal = myCal->timing.deskew.comparePort.getElement()[portNum].getD();
	myCal->timing.fixtureCalCache.fixtureRxPortToPort.accessElement()[portNum].setI(static_cast<unsigned int>(static_cast<int>(portCal)));

#ifdef CHARACTERIZER_DEBUG
	    std::cout << "FixtureCalCache::getCurrentPort2PortSkew -- Port = "<< portNum << " RX skew =" <<
		static_cast<unsigned int>(static_cast<int>(portCal)) << std::endl;
#endif
    }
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
