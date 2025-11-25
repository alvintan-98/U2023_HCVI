/*************************************************************************\
* (c) Copyright 2015-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//
// DPS1CalData.cpp
// 
// The classes declared here provide access to the calibration data
// for one DPS1x board through the Unison XML infrastructure
// 

//#define CHARACTERIZER_DEBUG

#include "DPS1CalData.h"
#include "DPS1Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <iomanip>
#include <mutex>

using namespace LTXC;
using namespace LTXC::DPS1;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;
namespace {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
  double const calDataRevision(0.1);

  Core::CalData::Attribute const aFmtPerPin    (Core::InstrCal::getFormatAttrName(), "per pin");
  Core::CalData::Attribute const aFmtPerMIrange(Core::InstrCal::getFormatAttrName(), "per mirange");
  Core::CalData::Attribute const aFmtPerMVrange(Core::InstrCal::getFormatAttrName(), "per mvrange");
  Core::CalData::Attribute const aFmtPerFVrange(Core::InstrCal::getFormatAttrName(), "per fvrange");
  Cosmos::PooledString const mirangeNames("r20uA,r200uA,r2mA,r20mA,r200mA,r2A,r8A");
  Cosmos::PooledString const mvrangeNames("r4V,r8V");
  Cosmos::PooledString const fvrangeNames("r1p5V,r6V");
  //double const rangeValuesFV[RANGEFV_MAX] = {1.7, 6.29};

  unsigned int const FuncDataFV[RANGEFV_MAX] = {DAC_V_LO_CAL, DAC_V_HI_CAL};
  unsigned int const FuncDataIC = DAC_I_CAL;
  unsigned int const ValDataMaskFV[RANGEFV_MAX][Core::InstrCal::COEFF_GO_MAX] = {
    {DAC_V_LO_CAL_OFFSET, DAC_V_LO_CAL_GAIN},
    {DAC_V_HI_CAL_OFFSET, DAC_V_HI_CAL_GAIN}};
  unsigned int const ValDataOffsetFV[RANGEFV_MAX][Core::InstrCal::COEFF_GO_MAX] = {
    {DAC_V_LO_CAL_OFFSET_OFFSET, DAC_V_LO_CAL_GAIN_OFFSET},
    {DAC_V_HI_CAL_OFFSET_OFFSET, DAC_V_HI_CAL_GAIN_OFFSET}};

  double const COEFF_LSB_FV[RANGEFV_MAX][Core::InstrCal::COEFF_GO_MAX] = {
    {1.564679/65535.0, 1.0/0x8000},
    {6.159908/65535.0, 1.0/0x8000}
  };

  unsigned int const FuncDataIL(DAC_I_CAL);
  unsigned int const ValDataMaskIL[Core::InstrCal::COEFF_GO_MAX] = {DAC_I_CAL_OFFSET, DAC_I_CAL_GAIN};
  unsigned int const ValDataOffsetIL[Core::InstrCal::COEFF_GO_MAX] = {DAC_I_CAL_OFFSET_OFFSET, DAC_I_CAL_GAIN_OFFSET};
  double const COEFF_LSB_IL[Core::InstrCal::COEFF_GO_MAX] = {8.279566/65535.0, 1.0/0x8000};

  double const CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX] = {0.0, 1.0};
  Cosmos::ConstArrayOfDouble const CalCoeffDefault(CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);

  // Default gain = (DAC_I_REF LSB) / (DAC_I_COR LSB)
  double const CalCoeffDefaultl_IL[Core::InstrCal::COEFF_GO_MAX] = {0.08 + 0.049826, 0.966220};
  Cosmos::ConstArrayOfDouble const CalCoeffDefault_IL(CalCoeffDefaultl_IL, Core::InstrCal::COEFF_GO_MAX, false);

  double const ResistorDefault[RANGEI_MAX] = {3e5,3e4,3e3,3e2,30.0,3.0,0.1875}; // resistor default per mirange

  // Default gain = (DAC_V_REF LSB) / (DAC_V_COR LSB)
  double const CalCoeffDefaultl_FV[RANGEFV_MAX][Core::InstrCal::COEFF_GO_MAX] = { {0.030929, 0.973822}, {0.049328, 0.989425}};
  Cosmos::ConstArrayOfDouble const CalCoeffDefault_FV[RANGEFV_MAX] = {
    Cosmos::ConstArrayOfDouble(CalCoeffDefaultl_FV[RANGEFV_1_5V], Core::InstrCal::COEFF_GO_MAX, false),
    Cosmos::ConstArrayOfDouble(CalCoeffDefaultl_FV[RANGEFV_6V], Core::InstrCal::COEFF_GO_MAX, false)
  };

  class CoeffMemHwProgrFV : public Core::InstrCal::HwProgrammer
  {
    // This class is used for: DAC_V_LO_CAL, DAC_V_HI_CAL
  public:
    CoeffMemHwProgrFV(char const *name, unsigned int funcAddr, unsigned int valAddrWe, unsigned int valAddr,
	  Cosmos::ConstArrayOfDouble const *const defaults = CalCoeffDefault_FV) :

      HwProgrammer(name), funcAddr(funcAddr), valAddrWe(valAddrWe), valAddr(valAddr),
      defaults(defaults)
    {}
    virtual ~CoeffMemHwProgrFV() {}

    void writeDefaultsToHw(Core::HWContext &hwc) {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrFV::writeDefaultsToHw " << getName() << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      Core::Resource allUserVis(UTL_PHX_HWTYPE_DPS1);
      allUserVis &= hwc.getResource();
      for (Core::SegmentRsrcIter segItr(allUserVis); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());
        for (int odx(0); odx < RANGEFV_MAX; ++odx) { // loop 2nd dimension: fvrange...
#ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << FuncDataFV[odx] << std::dec
                    << ", Default[" << std::setw(2) << odx << "][" << std::setw(2) << (*segItr) << ":" << segItr->getName()
                    << "][C0-C1]={";
#endif

          Cosmos::ConstArrayOfDouble const &coeffs(defaults[odx]);
          unsigned int regValue(0);
          for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
            unsigned int const value(static_cast<unsigned int const>(coeffs[idx] / COEFF_LSB_FV[odx][idx] + 0.5));
            regValue |= ValDataMaskFV[odx][idx] & (value << ValDataOffsetFV[odx][idx]);
#ifdef CHARACTERIZER_DEBUG
            std::cout << "0x" << std::hex << value << std::dec << "(" << coeffs[idx] << "/lsb=" << COEFF_LSB_FV[odx][idx] << "), ";
#endif
          }
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            reg.write(funcAddr, valAddrWe | itr.getInstrRelativeId()); // auto-increment but we may skip some channels
            reg.write(FuncDataFV[odx], regValue);
          }
#ifdef CHARACTERIZER_DEBUG
          std::cout << "}=0x" << std::hex << regValue << std::dec << std::endl;
#endif
        }
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element) {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrFV::writeDataToHw " << getName() << ' ' << element.name() << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      Core::Resource allUserVis(UTL_PHX_HWTYPE_DPS1);
      allUserVis &= hwc.getResource();
      for (Core::SegmentRsrcIter segItr(allUserVis); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());
        for (int odx(0); odx < RANGEFV_MAX; ++odx) { // loop 2nd dimension: fvrange...
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            reg.write(funcAddr, valAddrWe | itr.getInstrRelativeId()); // auto-increment but we may skip some channels
#ifdef CHARACTERIZER_DEBUG
            std::cout << "  wr 0x" << std::hex << FuncDataFV[odx] << std::dec
                      << ", " << element.name() << "[" << std::setw(2) << odx << "][" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                      << "][C0-C1]={";
#endif
            Core::CalData::Element const &dataElem(element[odx][itr.getInstrRelativeId()]);
            unsigned int regValue(0);
            for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
              double coeff(dataElem.getD(idx));
			  unsigned int value(0);
			  if (coeff < 0.0)
			  {
				  double temp = -coeff;
              	  value = (static_cast<unsigned int>(static_cast<int>(temp / COEFF_LSB_FV[odx][idx] + 0.5)));
				  value = ~value + 1;
			  }
			  else
			  {
                  value = (static_cast<unsigned int>(static_cast<int>(coeff / COEFF_LSB_FV[odx][idx] + 0.5)));
			  }
              regValue |= ValDataMaskFV[odx][idx] & (value << ValDataOffsetFV[odx][idx]);
#ifdef CHARACTERIZER_DEBUG
              std::cout << "0x" << std::hex << value << std::dec << "(" << coeff << "/lsb=" << COEFF_LSB_FV[odx][idx] << "), ";
#endif
            }
            reg.write(FuncDataFV[odx], regValue);
#ifdef CHARACTERIZER_DEBUG
            std::cout << "}=0x" << std::hex << regValue << std::dec << std::endl;
#endif
          }
        }
      }
    }

  private:
    unsigned int const funcAddr, valAddrWe, valAddr;
    Cosmos::ConstArrayOfDouble const *const defaults;
  };

  class CoeffMemHwProgrIL : public Core::InstrCal::HwProgrammer
  {
    // This class is used for: DAC_I_CAL
  public:
    CoeffMemHwProgrIL(char const *name, unsigned int funcAddr, unsigned int valAddrWe, unsigned int valAddr,
                      Cosmos::ConstArrayOfDouble const &defaults = CalCoeffDefault_IL) :
      HwProgrammer(name), funcAddr(funcAddr), valAddrWe(valAddrWe), valAddr(valAddr),
      defaults(defaults)
    {}
    virtual ~CoeffMemHwProgrIL() {}

    void writeDefaultsToHw(Core::HWContext &hwc) {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrIL::writeDefaultsToHw " << getName() << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      Core::Resource allUserVis(UTL_PHX_HWTYPE_DPS1);
      allUserVis &= hwc.getResource();
      for (Core::SegmentRsrcIter segItr(allUserVis); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
        std::cout << "  wr 0x" << std::hex << FuncDataIL << std::dec
                  << ", Default[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
                  << "][C0-C1]={";
#endif
        Cosmos::ConstArrayOfDouble const &coeffs(defaults);
        unsigned int regValue(0);
        for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
          unsigned int const value(static_cast<unsigned int const>(coeffs[idx] / COEFF_LSB_IL[idx] + 0.5));
          regValue |= ValDataMaskIL[idx] & (value << ValDataOffsetIL[idx]);
#ifdef CHARACTERIZER_DEBUG
          std::cout << "0x" << std::hex << value << std::dec << "(" << coeffs[idx] << "/lsb=" << COEFF_LSB_IL[idx] << "), ";
#endif
        }
        for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
          reg.write(funcAddr, valAddrWe | itr.getInstrRelativeId()); // auto-increment but we may skip some channels
          reg.write(FuncDataIL, regValue);
        }
#ifdef CHARACTERIZER_DEBUG
        std::cout << "}=0x" << std::hex << regValue << std::dec << std::endl;
#endif
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element) {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrIL::writeDataToHw " << getName() << ' ' << element.name() << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      Core::Resource allUserVis(UTL_PHX_HWTYPE_DPS1);
      allUserVis &= hwc.getResource();
      for (Core::SegmentRsrcIter segItr(allUserVis); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());
        for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
          reg.write(funcAddr, valAddrWe | itr.getInstrRelativeId()); // auto-increment but we may skip some channels
#ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << FuncDataIL << std::dec
                    << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                    << "][C0-C1]={";
#endif
          Core::CalData::Element const &dataElem(element[itr.getInstrRelativeId()]);
          unsigned int regValue(0);
          for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx) { // C0-C1
            double coeff(dataElem.getD(idx));
            unsigned int const value(static_cast<unsigned int const>(coeff / COEFF_LSB_IL[idx] + 0.5));
            regValue |= ValDataMaskIL[idx] & (value << ValDataOffsetIL[idx]);
#ifdef CHARACTERIZER_DEBUG
            std::cout << "0x" << std::hex << value << std::dec << "(" << coeff << "/lsb=" << COEFF_LSB_IL[idx] << "), ";
#endif
          }
          reg.write(FuncDataIL, regValue);
#ifdef CHARACTERIZER_DEBUG
          std::cout << "}=0x" << std::hex << regValue << std::dec << std::endl;
#endif
        }
      }
    }

  private:
    unsigned int const funcAddr, valAddrWe, valAddr;
    Cosmos::ConstArrayOfDouble const &defaults;
  };

  CoeffMemHwProgrFV dpsFVHwProgr("DAC_CAL_P,DAC_V_{LO/HI}_CAL{0-15}", DAC_CAL_P, DAC_CAL_P_ADR_WE, 0);
  CoeffMemHwProgrIL dpsILHwProgr("DAC_CAL_P,DAC_I_CAL{0-15}", DAC_CAL_P, DAC_CAL_P_ADR_WE, 0);
}

// singleton instantiation method.
DPS1CalData &DPS1CalData::reference(Core::InstrumentInfo const &info, int calMode, bool isForceReload)
{
  if (!dynamic_cast<Phoenix::DPS1Instrument*>(&info.getInstr()))
    COSMOS_THROW(Cosmos::RuntimeError, "DPS1CalData::reference() error",
                 "Instrument is not a DPS1 instrument: " + info.getName());

  std::lock_guard<std::recursive_mutex> lock(mtx());
  DPS1CalData *mycal(dynamic_cast<DPS1CalData *>(findCalTable(info.getSlotId())));
  bool changed(true);
  if (!mycal)
    mycal = new DPS1CalData(info);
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

double DPS1CalData::getCalDataRevision() const
{
  return calDataRevision;
}

DPS1CalData::DPS1CalData(Core::InstrumentInfo const &iInfo): 
  InstrCal(iInfo),
  resistor(branchList()),
  mv      (branchList(), "MV",       CalCoeffDefault,
           aFmtPerPin,     MAX_RESOURCES_PER_BOARD_DPS1, aFmtPerMVrange, RANGEMV_MAX,
           Core::InstrCal::nullProgrammer(), mvrangeNames),
  mi      (branchList(), "MI",       CalCoeffDefault,
           aFmtPerPin,     MAX_RESOURCES_PER_BOARD_DPS1, aFmtPerMIrange, RANGEI_MAX,
           Core::InstrCal::nullProgrammer(), mirangeNames),
  fv	  (branchList(), "FV",       CalCoeffDefault_FV,
           aFmtPerPin,     MAX_RESOURCES_PER_BOARD_DPS1, aFmtPerFVrange, RANGEFV_MAX,
           dpsFVHwProgr, fvrangeNames),
  ilimit  (branchList(), "Ilimit",   CalCoeffDefault_IL,
           aFmtPerPin,     MAX_RESOURCES_PER_BOARD_DPS1, dpsILHwProgr)
{
  finalizeConstruction();
}

DPS1CalData::~DPS1CalData()
{
}

DPS1CalData::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Double(parent, "Resistor", 0.0, aFmtPerMIrange, RANGEI_MAX, Core::InstrCal::nullProgrammer(), mirangeNames)
{
}

const double &DPS1CalData::Resistor::getDefault(int idx) const
{
  return ResistorDefault[idx];
}
