/*************************************************************************\
* (c) Copyright 2016-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//
// AT1xCalData.cpp
// 
// The classes declared here provide access to the calibration data
// for one AT1x  board through the Unison XML infrastructure
// 

//#define CHARACTERIZER_DEBUG
//#define CHARACTERIZER_DEBUG_2

#include "AT1xCalData.h"
#include "AT1xDcvHwAccess.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <iomanip>
#include <mutex>

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using namespace LTXC::PHX_AT1x;
namespace {

  unsigned int FIRST_MASK_DATA[8]  = {0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x04, 0x08};
  unsigned int SECOND_MASK_DATA[8] = {0x01, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00, 0x00};
  unsigned int FIRST_MASK_ADDR(0x04);
  unsigned int SECOND_MASK_ADDR(0x05);
  unsigned int DATA_ADDR(0x10);

  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
  double const calDataRevision(0.1);

  Core::CalData::Attribute const aFmtPerPin     (Core::InstrCal::getFormatAttrName(), "per pin");
  Core::CalData::Attribute const aFmtPerRange   (Core::InstrCal::getFormatAttrName(), "per range");
  Core::CalData::Attribute const aFmtPerSeg     (Core::InstrCal::getFormatAttrName(), "per segment");
  Core::CalData::Attribute const aFmtPerBoard   (Core::InstrCal::getFormatAttrName(), "per board");
  Core::CalData::Attribute const aFmtPerResistor(Core::InstrCal::getFormatAttrName(), "per resistor");
  Core::CalData::Attribute const aFmtPerADCSection (Core::InstrCal::getFormatAttrName(), "per ADC section");

  Cosmos::PooledString const rangeNames("Pos,Neg");
  const Cosmos::PooledString resistorName("R980K");
  Cosmos::PooledString const adcSectionNames("Section0,Section1,Section2,Section3,Section4,Section5,Section6,Section7");

  double const PpmuDefault[Core::InstrCal::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};

  Cosmos::ConstArrayOfDouble CalCoeffDefault(PpmuDefault, Core::InstrCal::COEFF_MAX, false);

  double const ResistorDefault = 980.0e3; // resistor default

  // double const CMRDefault = 0.0; // Common mode gain correction. nanoAmp/Volt
  double const CmrDefault[1] = { 0.0 };

  Cosmos::ConstArrayOfDouble CMRDefault(CmrDefault, 1, false);

  double const WfmsHwOffsetDefault[1] = { 0.0 };
  double const WfmsInputVoltageDefault[WFMS_INPUT_VOLTAGE_POINTS] =
    {0.0, 3.12582, 6.75078, 10.37574, 14.0007, 17.62566, 21.25062, 24.87558, 28.0};
  Cosmos::ConstArrayOfDouble WfmsInputVoltageCoefDefault(WfmsInputVoltageDefault, WFMS_INPUT_VOLTAGE_POINTS, false);

  Cosmos::ConstArrayOfDouble WFMSHwOffsetDefault(WfmsHwOffsetDefault, 1, false);

  double const PpmuDefaultGainOff[Core::InstrCal::COEFF_MAX] = {0.0, 1.0 };
  Cosmos::ConstArrayOfDouble CalCoeffDefaultGainOff(PpmuDefaultGainOff, Core::InstrCal::COEFF_GO_MAX, false);

  double const AttenDefaultGainOff[Core::InstrCal::COEFF_MAX] = {0.0, ATTENUATED_DIVIDER };
  Cosmos::ConstArrayOfDouble AttenCalCoeffDefaultGainOff(AttenDefaultGainOff, Core::InstrCal::COEFF_GO_MAX, false);

  const double digp2digDefault[Core::InstrCal::COEFF_MAX] = {1.0e-9, 0.0, 0.0, 0.0};
  const double dig2acDefault[Core::InstrCal::COEFF_MAX] = {0.1e-9, 0.0, 0.0, 0.0};
  const double dig2wfmsDefault[Core::InstrCal::COEFF_MAX] = {0.15e-9, 0.0, 0.0, 0.0};
  const double p2acDefault[Core::InstrCal::COEFF_MAX] = {1e-9, 0.0, 0.0, 0.0};
  const double wfms2acDefault[Core::InstrCal::COEFF_MAX] = {0.1e-9, 0.0, 0.0, 0.0};
  const double ch2tref_tcDefault[Core::InstrCal::COEFF_MAX] = {5e-9, 0.0, 0.0, 0.0};
  const double trp2trefDefault[Core::InstrCal::COEFF_MAX] = {0.5e-9, 0.0, 0.0, 0.0};
  const double wfms2fpgaDefault[Core::InstrCal::COEFF_MAX] = {322e-9, 0.0, 0.0, 0.0};
  const double tref2fpgaDefault[Core::InstrCal::COEFF_MAX] = {323e-9, 0.0, 0.0, 0.0};

  Cosmos::ConstArrayOfDouble Digp2digCoeffDefault(digp2digDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble Dig2acCoeffDefault(dig2acDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble Dig2wfmsCoeffDefault(dig2wfmsDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble P2acCoeffDefault(p2acDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble Wfms2acCoeffDefault(wfms2acDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble Ch2tref_tcCoeffDefault(ch2tref_tcDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble Trp2trefCoeffDefault(trp2trefDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble Wfms2fpgaCoeffDefault(wfms2fpgaDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble Tref2fpgaCoeffDefault(tref2fpgaDefault, Core::InstrCal::COEFF_MAX, false);

  const double dc2dutDefault[Core::InstrCal::COEFF_MAX] = {0.926, 0.0, 0.0, 0.0};
  const double dig2dutDefault[Core::InstrCal::COEFF_MAX] = {1.563, 0.0, 0.0, 0.0};

  Cosmos::ConstArrayOfDouble Dc2dutCoeffDefault(dc2dutDefault, Core::InstrCal::COEFF_MAX, false);
  Cosmos::ConstArrayOfDouble Dig2dutCoeffDefault(dig2dutDefault, Core::InstrCal::COEFF_MAX, false);

  class CoeffMemHwProgrFV : public Core::InstrCal::HwProgrammer
  {
    // This class is used for: BD_DCAL_P
  public:
    CoeffMemHwProgrFV(char const *name, unsigned int funcAddr, unsigned int funcData) :
      HwProgrammer(name), funcAddr(funcAddr), funcData(funcData)
    {
      dcvHwAccess = AT1x::AT1xDcvHwAccess::getInstance();
      dcvHwAccess->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
    }

    virtual ~CoeffMemHwProgrFV() {}

    void writeDefaultsToHw(Core::HWContext &hwc)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrFV::writeDefaultsToHw " << getName() << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          int const slot(segItr.getSlotId());
          Core::Resource rsrc(perBoardFirstSegRsrcMap[slot]);
          rsrc += (*segItr);
          Core::HWContext::ResourcePusher pushit(hwc, rsrc);
          reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
            << ", FVDefault[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
            << "]:" << std::endl;
#endif
          for (int rng = 0; rng < MAX_RANGES; ++rng) { // do pos then negative
            unsigned int regValue(rng * 4); // 0,4 for C0,C1,C2,C3
            reg.write(funcAddr, regValue); // auto-increment
            for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
              unsigned int const value((static_cast<unsigned int const>(PpmuDefault[idx] / BD_DCAL_DATA_LSB_arr[idx] + 0.5)) & BD_DCAL_DATA);
              reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
              std::cout << "[" << rng << "][" << idx << "]="
                << "(" << PpmuDefault[idx] << "/lsb=" << BD_DCAL_DATA_LSB_arr[idx]
                << ")=0x" << std::hex << value
                << std::dec << std::endl;
#endif
           }
         }
        }

#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          int const slot(segItr.getSlotId());
          Core::Resource rsrc(perBoardFirstSegRsrcMap[slot]);
          rsrc += (*segItr);
          Core::HWContext::ResourcePusher pushit(hwc, rsrc);
          reg.setResource(hwc.getResource());
          std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
            << ", FVDefault[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
            << "]:" << std::endl;
          for (int rng = 0; rng < MAX_RANGES; ++rng) { // do pos then negative
            unsigned int regValue(rng * 4); // 0,4 for C0,C1,C2,C3
            reg.write(funcAddr, regValue); // auto-increment
            for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
              unsigned int const value(reg.read(funcData) & BD_DCAL_DATA);
                std::cout << "[" << rng << "][" << idx << "]="
                  << "0x" << std::hex << value << std::dec << std::endl;
            }
          }
        }
#endif
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrFV::writeDataToHw " << getName() << ' ' << element.name() << std::endl;
#endif
      AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          int const segNum(segItr->getFirstResourceItem().getInstrRelativeId() / MAX_RESOURCES_PER_SEGMENT);
          int const slot(segItr.getSlotId());
          Core::Resource rsrc(perBoardFirstSegRsrcMap[slot]);
          rsrc += (*segItr);
          Core::HWContext::ResourcePusher pushit(hwc, rsrc);
          reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
            << ", " << "FVRealCal[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
            << "]:" << std::endl;
#endif
          for (int rng = 0; rng < MAX_RANGES; rng++) { // do pos then negative
            Core::CalData::Element const &dataElem(element[rng][segNum]);
            unsigned int regValue(rng * 4); // 0,4 for C0,C1,C2,C3
            reg.write(funcAddr, regValue); // auto-increment
            for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
              double const coeff(dataElem.getD(idx));
              unsigned int value(0);
              if (idx == 1) { // for C1 or gain, it is an unsigned number
                value = (static_cast<unsigned int>(static_cast<int>(coeff / BD_DCAL_DATA_LSB_arr[idx] + 0.5)));
                if (value > BD_DCAL_DATA)
                  value = BD_DCAL_DATA;
                value &= BD_DCAL_DATA;
              } else { // for C0, C2, C3, it is a 2s-complement
                value = calDataUtil->convertTwosComplement(coeff, BD_DCAL_DATA_LSB_arr[idx], BD_DCAL_DATA);
              }
              reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
              std::cout << "[" << rng << "][" << idx << "]="
                << "(" << coeff << "/lsb=" << BD_DCAL_DATA_LSB_arr[idx]
                << ")=0x" << std::hex << value
                << std::dec << std::endl;
#endif
           }
          }
        }

#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          int const slot(segItr.getSlotId());
          Core::Resource rsrc(perBoardFirstSegRsrcMap[slot]);
          rsrc += (*segItr);
          Core::HWContext::ResourcePusher pushit(hwc, rsrc);
          reg.setResource(hwc.getResource());
          std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
            << ", " << "FVRealCal[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
            << "]:" << std::endl;
          for (int rng = 0; rng < MAX_RANGES; rng++) { // do pos then negative
            unsigned int regValue(rng * 4); // 0,4 for C0,C1,C2,C3
            reg.write(funcAddr, regValue); // auto-increment
            for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
              unsigned int const value(reg.read(funcData) & BD_DCAL_DATA);
              std::cout << "[" << rng << "][" << idx << "]=0x" << std::hex << value << std::dec << std::endl;
            }
          }
        }
#endif
      }
    }
      
    private:
      unsigned int const funcAddr, funcData;
      LTXC::AT1x::AT1xDcvHwAccess * dcvHwAccess;
      std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
  };

  class CoeffMemHwProgrMI : public Core::InstrCal::HwProgrammer
  {
    // This class is used for: BD_ICAL
  public:
    CoeffMemHwProgrMI(char const *name, unsigned int funcAddr, unsigned int funcData) :
      HwProgrammer(name), funcAddr(funcAddr), funcData(funcData) {}
    virtual ~CoeffMemHwProgrMI() {}
    
    void writeDefaultsToHw(Core::HWContext &hwc)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrMI::writeDefaultsToHw " << getName() << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", MIDefault[" << std::setw(2) << (*itr) << ":" << itr->getName()
                << "]:" << std::endl;
            }
#endif
            for (int rng = 0; rng < MAX_RANGES; ++rng) { // do pos then negative
              unsigned int regValue(rng * 5); // 0,5 for C0,C1,C2,C3,CMR
              reg.write(funcAddr, regValue); // auto-increment
              for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
                unsigned int const value((static_cast<unsigned int const>(PpmuDefault[idx] / BD_ICAL_DATA_LSB_arr[idx] + 0.5)) & BD_ICAL_DATA);
                reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
                if (itr.getInstrRelativeId() < 3) {
                  std::cout << "[" << rng << "][" << idx << "]="
                    << "(" << PpmuDefault[idx] << "/lsb=" << BD_ICAL_DATA_LSB_arr[idx]
                    << ")=0x" << std::hex << value
                    << std::dec << std::endl;
                }
#endif
              } //for(idx
            } // for rng pos then negative
          } //for (Core::RsrcItemIter itr(
        }
#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", MIDefault[" << std::setw(2) << (*itr) << ":" << itr->getName()
                << "]:" << std::endl;
              for (int rng = 0; rng < MAX_RANGES; ++rng) { // do pos then negative
                unsigned int regValue(rng * 5); // 0,5 for C0,C1,C2,C3,CMR
                reg.write(funcAddr, regValue); // auto-increment
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
                  unsigned int const value(reg.read(funcData) & BD_ICAL_DATA);
                  std::cout << "[" << rng << "][" << idx << "]="
                    << "0x" << std::hex << value << std::dec << std::endl;
                }
              }
            }
          }
        }
#endif
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrMI::writeDataToHw " << getName() << ' ' << element.name() << std::endl;
#endif
      AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
            }
#endif
            for (int rng = 0; rng < MAX_RANGES; rng++){ // do pos then negative
              Core::CalData::Element const &dataElem(element[rng][itr.getInstrRelativeId()]);
              unsigned int regValue(rng * 5); // 0,5 for C0,C1,C2,C3,CMR
              reg.write(funcAddr, regValue); // auto-increment
              for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
                double const coeff(dataElem.getD(idx));
                unsigned int value(0);
                if (idx == 1) { // for C1 or gain, it is an unsigned number
                  value = (static_cast<unsigned int>(static_cast<int>(coeff / BD_ICAL_DATA_LSB_arr[idx] + 0.5)));
                  if (value > BD_ICAL_DATA)
                    value = BD_ICAL_DATA;
                  value &= BD_ICAL_DATA;
                } else { // for C0, C2, C3, it is a 2s-complement
                  value = calDataUtil->convertTwosComplement(coeff, BD_ICAL_DATA_LSB_arr[idx], BD_ICAL_DATA);
                }
                reg.write(funcData, value);
                
#ifdef CHARACTERIZER_DEBUG
                if (itr.getInstrRelativeId() < 3) {
                  std::cout << "[" << rng << "][" << idx << "]="
                    << "(" << coeff << "/lsb=" << BD_ICAL_DATA_LSB_arr[idx]
                    << ")=0x" << std::hex << value
                    << std::dec << std::endl;
                }
#endif
              }
            } //for(rng=0
          }
        }
#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", " << element.name() << "RealCal[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
              for (int rng = 0; rng < MAX_RANGES; rng++) { // do pos then negative
                unsigned int regValue(rng * 5); // 0,5 for C0,C1,C2,C3,CM
                reg.write(funcAddr, regValue); // auto-increment
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
                  unsigned int const value(reg.read(funcData) & BD_ICAL_DATA);
                  std::cout << "[" << rng << "][" << idx << "]=0x" << std::hex << value << std::dec << std::endl;
                }
              }
            }
          }
        }
#endif
      }
    }

  private:
    unsigned int const funcAddr, funcData;
  };


  class CoeffMemHwProgrCMR : public Core::InstrCal::HwProgrammer
  {
  public:
    CoeffMemHwProgrCMR(char const *name, unsigned int funcAddr, unsigned int funcData) :
      HwProgrammer(name), funcAddr(funcAddr), funcData(funcData) {}
    virtual ~CoeffMemHwProgrCMR() {}
    
    void writeDefaultsToHw(Core::HWContext &hwc)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrCMR::writeDefaultsToHw " << getName() << std::endl;
#endif

      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", CMRDefault[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
                << "]:" << std::endl;
            }
#endif
            for (int rng = 0; rng < MAX_RANGES; rng++) { // do pos then negative
              unsigned int regValue(rng * 5 + 4); // 4,9 for CMR
              reg.write(funcAddr, regValue); // auto-increment
              unsigned int const value((static_cast<unsigned int const>(CmrDefault[0] / BD_ICAL_DATA_LSB_arr[Core::InstrCal::COEFF_MAX] + 0.5)) & BD_ICAL_DATA);
              reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
              if (itr.getInstrRelativeId() < 3) {
                std::cout << "[" << rng << "]="
                  << "(" << CmrDefault[0] << "/lsb=" << BD_ICAL_DATA_LSB_arr[Core::InstrCal::COEFF_MAX]
                  << ")=0x" << std::hex << value
                  << std::dec << std::endl;
              }
#endif
            } // for rng pos then negative
          } //for (Core::RsrcItemIter itr(
        }
#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", CMRDefault[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
                << "]:" << std::endl;
              for (int rng = 0; rng < MAX_RANGES; ++rng) { // do pos then negative
                unsigned int regValue(rng * 5 + 4); // 4,9 for CMR
                reg.write(funcAddr, regValue); // auto-increment
                unsigned int const value(reg.read(funcData) & BD_ICAL_DATA);
                std::cout << "[" << rng << "]=" << "0x" << std::hex << value << std::dec << std::endl;
              }
            }
          }
        }
#endif
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrCMR::writeDataToHw " << getName() << std::endl;
#endif
      AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
            }
#endif
            for (int rng = 0; rng < MAX_RANGES; rng++) { // do pos then negative
              Core::CalData::Element const &dataElem(element[rng][itr.getInstrRelativeId()]);
              unsigned int regValue(rng * 5 + 4); // 4,9 for CMR (2s-complement)
              reg.write(funcAddr, regValue); // auto-increment
              double const coeff(dataElem.getD(0));
              unsigned int const value(calDataUtil->convertTwosComplement(coeff, BD_ICAL_DATA_LSB_arr[Core::InstrCal::COEFF_MAX], BD_ICAL_DATA));
              reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
              if (itr.getInstrRelativeId() < 3) {
                std::cout << "[" << rng << "]="
                  << "(" << coeff << "/lsb=" << BD_ICAL_DATA_LSB_arr[Core::InstrCal::COEFF_MAX]
                  << ")=0x" << std::hex << value
                  << std::dec << std::endl;
              }
#endif
            } //for(rng=0
          }
        }
#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", " << element.name() << "RealCal[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
              for (int rng = 0; rng < MAX_RANGES; rng++) { // do pos then negative
                unsigned int regValue(rng * 5 + 4); // 4,9 for CMR
                reg.write(funcAddr, regValue); // auto-increment
                unsigned int const value(reg.read(funcData) & BD_ICAL_DATA);
                std::cout << "[" << rng << "]=0x" << std::hex << value << std::dec << std::endl;
              }
            }
          }
        }
#endif
      }
    }
  private:
    unsigned int const funcAddr;
    unsigned int const funcData;

  };

  class CoeffMemHwProgrLIN : public Core::InstrCal::HwProgrammer
  {
  public:
    CoeffMemHwProgrLIN(char const *name, unsigned int funcAddr, unsigned int funcData) :
      HwProgrammer(name), funcAddr(funcAddr), funcData(funcData) {}
    virtual ~CoeffMemHwProgrLIN() {}
    
    void writeDefaultsToHw(Core::HWContext &hwc)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrLIN::writeDefaultsToHw " << getName() << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", LINDefault[" << std::setw(2) << (*itr) << ":" << itr->getName()
                << "]:" << std::endl;
            }
#endif
            unsigned int regValue(0); // 0 for C0,C1,C2,C3
            reg.write(funcAddr, regValue); // auto-increment
            for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
              unsigned int const value((static_cast<unsigned int const>(PpmuDefault[idx] / LDR_DCAL_DATA_LSB_arr[idx] + 0.5)) & LDR_DCAL_DATA);
              reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
              if (itr.getInstrRelativeId() < 3) {
                std::cout << "[" << idx << "]="
                  << "(" << PpmuDefault[idx] << "/lsb=" << LDR_DCAL_DATA_LSB_arr[idx]
                  << ")=0x" << std::hex << value
                  << std::dec << std::endl;
              }
#endif
            }
          }
        }

#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", LINDefault[" << std::setw(2) << (*itr) << ":" << itr->getName()
                << "]:" << std::endl;
              unsigned int regValue(0); // 0 for C0,C1,C2,C3
              reg.write(funcAddr, regValue); // auto-increment
              for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
                unsigned int const value(reg.read(funcData) & LDR_DCAL_DATA);
                std::cout << "[" << idx << "]="
                  << "0x" << std::hex << value << std::dec << std::endl;
              }
            }
          }
        }
#endif
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrLIN::writeDataToHw " << getName() << std::endl;
#endif
      AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
            }
#endif
            Core::CalData::Element const &dataElem(element[itr.getInstrRelativeId()]);
            unsigned int regValue(0); // 0 for C0,C1,C2,C3
            reg.write(funcAddr, regValue); // auto-increment
            for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
              double const coeff(dataElem.getD(idx));
              unsigned int value(0);
              if (idx == 1) { // for C1 or gain, it is an unsigned number
                value = (static_cast<unsigned int>(static_cast<int>(coeff / LDR_DCAL_DATA_LSB_arr[idx] + 0.5)));
                if (value > LDR_DCAL_DATA)
                  value = LDR_DCAL_DATA;
                value &= LDR_DCAL_DATA;
              } else { // for C0, C2, C3, it is a 2s-complement
                value = calDataUtil->convertTwosComplement(coeff, LDR_DCAL_DATA_LSB_arr[idx], LDR_DCAL_DATA);
              }
              reg.write(funcData, value);
#ifdef CHARACTERIZER_DEBUG
              if (itr.getInstrRelativeId() < 3) {
                std::cout << "[" << idx << "]="
                  << "(" << coeff << "/lsb=" << LDR_DCAL_DATA_LSB_arr[idx]
                  << ")=0x" << std::hex << value
                  << std::dec << std::endl;
              }
#endif
            }
          }
        }

#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", " << element.name() << "RealCal[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
              unsigned int regValue(0); // 0 for C0,C1,C2,C3
              reg.write(funcAddr, regValue); // auto-increment
              for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) { // C0-C3
                unsigned int const value(reg.read(funcData) & LDR_DCAL_DATA);
                std::cout << "[" << idx << "]=0x" << std::hex << value << std::dec << std::endl;
              }
            }
          }
        }
#endif
      }
    }
  private:
    unsigned int const funcAddr;
    unsigned int const funcData;
  };

  class CoeffMemHwProgrWfmsHwOffset : public Core::InstrCal::HwProgrammer
  {
  public:
    CoeffMemHwProgrWfmsHwOffset(char const *name, unsigned int funcAddr, unsigned int funcData) :
      HwProgrammer(name), funcAddr(funcAddr), funcData(funcData) {}
    virtual ~CoeffMemHwProgrWfmsHwOffset() {}
    
    void writeDefaultsToHw(Core::HWContext &hwc)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrWfmsHwOffset::writeDefaultsToHw " << getName() << std::endl;
#endif
      AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            int const chan(itr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", WfmsHwOffsetDefault[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
                << "]:" << std::endl;
            }
#endif
            unsigned int const value((static_cast<unsigned int const>
              (WfmsHwOffsetDefault[0] / HW_WF_VCAL_OFFSET_VAL_LSB + 0.5)) & HW_WF_VCAL_OFFSET_VAL);
            calDataUtil->writeWfmsHwOffset(chan, value, reg, funcAddr, funcData);

#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "="
                << "(" << WfmsHwOffsetDefault[0] << "/lsb=" << HW_WF_VCAL_OFFSET_VAL_LSB
                << ")=0x" << std::hex << value
                << std::dec << std::endl;
            }
#endif
          } //for (Core::RsrcItemIter itr(
        }

        // clean up
        calDataUtil->cleanUpWfmsHwOffset(hwc, rsrc, funcAddr, funcData);

#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            int const chan(itr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", WfmsHwOffsetDefault[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
                << "]:" << std::endl;
              unsigned int value(0.0);
              if (TesterBusIf::isSimMode()) {
                // since we cannot read WFMS HWOffset in simulator, we will get the value from CalData
                value = ((static_cast<unsigned int const>
                  (WfmsHwOffsetDefault[0] / HW_WF_VCAL_OFFSET_VAL_LSB + 0.5)) & HW_WF_VCAL_OFFSET_VAL);
              } else {
                value = calDataUtil->readWfmsHwOffset(chan, hwc, reg, funcAddr, funcData);
              }
              std::cout << "=0x" << std::hex << value << std::dec << std::endl;
            }
          }
        }
#endif
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwProgrWfmsHwOffset::writeDataToHw " << getName() << std::endl;
#endif
      AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            int const chan(itr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
            }
#endif
            Core::CalData::Element const &dataElem(element[itr.getInstrRelativeId()]);
            double const coeff(dataElem.getD(0));
            unsigned int const value(calDataUtil->convertTwosComplement(coeff, HW_WF_VCAL_OFFSET_VAL_LSB, HW_WF_VCAL_OFFSET_VAL));
            calDataUtil->writeWfmsHwOffset(chan, value, reg, funcAddr, funcData);

#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "="
                << "(" << coeff << "/lsb=" << HW_WF_VCAL_OFFSET_VAL_LSB
                << ")=0x" << std::hex << value
                << std::dec << std::endl;
            }
#endif
          }
        }

        // clean up
        calDataUtil->cleanUpWfmsHwOffset(hwc, rsrc, funcAddr, funcData);

#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            int const chan(itr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcAddr << ", 0x" << funcData << std::dec
                << ", " << element.name() << "RealCal[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
              unsigned int value(0.0);
              if (TesterBusIf::isSimMode()) {
                // since we cannot read WFMS HWOffset in simulator, we will get the value from CalData
                Core::CalData::Element const &dataElem(element[chan]);
                double const coeff(dataElem.getD(0));
                value = calDataUtil->convertTwosComplement(coeff, HW_WF_VCAL_OFFSET_VAL_LSB, HW_WF_VCAL_OFFSET_VAL);
              } else {
                value = calDataUtil->readWfmsHwOffset(chan, hwc, reg, funcAddr, funcData);
              }
              std::cout << "=0x" << std::hex << value << std::dec << std::endl;
            }
          }
        }
#endif
      }
    }
  private:
    unsigned int const funcAddr;
    unsigned int const funcData;

  };

  class CoeffMemHwProgrWFMS : public Core::InstrCal::HwProgrammer
  {
  public:
    CoeffMemHwProgrWFMS(char const *name, unsigned int offAddr, unsigned int offData, unsigned int gainAddr, unsigned int gainData) :
      HwProgrammer(name), funcOffsetAddr(offAddr), funcOffsetData(offData), funcGainAddr(gainAddr), funcGainData(gainData) {}
    virtual ~CoeffMemHwProgrWFMS() {}
    
    void writeDefaultsToHw(Core::HWContext &hwc)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout.precision(5);
      std::cout << " CoeffMemHwProgrWFMS::writeDefaultsToHw " << getName() << std::endl;
#endif

      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcOffsetData << ", 0x" << funcGainData << std::dec
                << ", WFMSDefault[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
                << "]:" << std::endl;
            }
#endif
            // loop through 8 ADC sections
            for (int secIdx(0); secIdx < MAX_ADC_SECTIONS; ++secIdx) {
              unsigned int regValue(secIdx);
              reg.write(funcOffsetAddr, regValue); // auto-increment
              reg.write(funcGainAddr, regValue); // auto-increment

              unsigned int const offsetValue((static_cast<unsigned int const>
                (PpmuDefaultGainOff[0] / WF_VCAL_OFFSET_VAL_LSB + 0.5)) & WF_VCAL_OFFSET_VAL);
              unsigned int const gainValue((static_cast<unsigned int const>
                (PpmuDefaultGainOff[1] / WF_VCAL_GAIN_VAL_LSB + 0.5)) & WF_VCAL_GAIN_VAL);
              reg.write(funcOffsetData, offsetValue | WF_VCAL_OFFSET_VAL_WE);
#ifdef CHARACTERIZER_DEBUG
              if (itr.getInstrRelativeId() < 3) {
                std::cout << "offset="
                  << "(" << PpmuDefaultGainOff[0] << "/lsb=" << WF_VCAL_OFFSET_VAL_LSB
                  << ")=0x" << std::hex << offsetValue
                  << ", regVal=0x" << (reg.read(funcOffsetData) & WF_VCAL_OFFSET_VAL)
                  << std::dec << std::endl;
              }
#endif
              reg.write(funcGainData, gainValue | WF_VCAL_GAIN_VAL_WE);
#ifdef CHARACTERIZER_DEBUG
              if (itr.getInstrRelativeId() < 3) {
                std::cout << "gain="
                  << "(" << PpmuDefaultGainOff[1] << "/lsb=" << WF_VCAL_GAIN_VAL_LSB
                  << ")=0x" << std::hex << gainValue
                  << ", regVal=0x" << (reg.read(funcGainData) & WF_VCAL_GAIN_VAL)
                  << std::dec << std::endl;
              }
#endif
            }
          } //for (Core::RsrcItemIter itr(
        }
#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          reg.setResource(hwc.getResource());
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcOffsetData << ", 0x" << funcGainData << std::dec
                << ", WFMSDefault[" << std::setw(2) << (*segItr) << ":" << segItr->getName()
                << "]:" << std::endl;
              for (int secIdx(0); secIdx < MAX_ADC_SECTIONS; ++secIdx) {
                unsigned int regValue(secIdx);
                reg.write(funcOffsetAddr, regValue); // auto-increment
                reg.write(funcGainAddr, regValue); // auto-increment

                unsigned int const offsetValue(reg.read(funcOffsetData) & WF_VCAL_OFFSET_VAL);
                unsigned int const gainValue(reg.read(funcGainData) & WF_VCAL_GAIN_VAL);
                std::cout << "offset=" << "0x" << std::hex << offsetValue << std::dec << std::endl;
                std::cout << "gain=" << "0x" << std::hex << gainValue << std::dec << std::endl;
              }
            }
          }
        }
#endif
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element)
    {
#ifdef CHARACTERIZER_DEBUG
      std::cout.precision(5);
      std::cout << " CoeffMemHwProgrWFMS::writeDataToHw " << getName() << std::endl;
#endif
      AT1xCalDataUtil *calDataUtil(AT1xCalDataUtil::getInstance());
      Core::Register &reg(hwc.getRegister());
      Core::Resource at1xRsrc(UTL_PHX_HWTYPE_AT1x);
      at1xRsrc &= hwc.getResource();
      for (int hwTypeIdx(0); hwTypeIdx < MAX_HW_TYPES; ++hwTypeIdx) {
        Core::Resource &rsrc(at1xRsrc);
        if (!rsrc.any())
          continue;
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
#ifdef CHARACTERIZER_DEBUG
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  wr 0x" << std::hex << funcOffsetData << ", 0x" << funcGainData << std::dec
                << ", " << element.name() << "[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;
            }
#endif
            // loop through 8 ADC sections
            for (int secIdx(0); secIdx < MAX_ADC_SECTIONS; ++secIdx) {
              Core::CalData::Element const &dataElem(element[secIdx][itr.getInstrRelativeId()]);
              unsigned int regValue(secIdx);
              reg.write(funcOffsetAddr, regValue); // auto-increment
              reg.write(funcGainAddr, regValue); // auto-increment
            
              double offsetCoeff(dataElem.getD(0));
              double gainCoeff(dataElem.getD(1));
              unsigned int offsetValue(calDataUtil->convertTwosComplement(offsetCoeff, WF_VCAL_OFFSET_VAL_LSB, WF_VCAL_OFFSET_VAL));
              reg.write(funcOffsetData, offsetValue | WF_VCAL_OFFSET_VAL_WE);
#ifdef CHARACTERIZER_DEBUG
              if (itr.getInstrRelativeId() < 3) {
                std::cout << "offset="
                  << "(" << offsetCoeff << "/lsb=" << WF_VCAL_OFFSET_VAL_LSB
                  << ")=0x" << std::hex << offsetValue
                  << ", regVal=0x" << (reg.read(funcOffsetData) & WF_VCAL_OFFSET_VAL)
                  << std::dec << std::endl;
              }
#endif

              unsigned int gainValue(static_cast<unsigned int const>(gainCoeff / WF_VCAL_GAIN_VAL_LSB + 0.5));
              // prevent a wrap-around
              if (gainValue > WF_VCAL_GAIN_VAL)
                gainValue = WF_VCAL_GAIN_VAL;
              gainValue &= WF_VCAL_GAIN_VAL;
              reg.write(funcGainData, gainValue | WF_VCAL_GAIN_VAL_WE);
#ifdef CHARACTERIZER_DEBUG
              if (itr.getInstrRelativeId() < 3) {
                std::cout << "gain="
                  << "(" << gainCoeff << "/lsb=" << WF_VCAL_GAIN_VAL_LSB
                  << ")=0x" << std::hex << gainValue
                  << ", regVal=0x" << (reg.read(funcGainData) & WF_VCAL_GAIN_VAL)
                  << std::dec << std::endl;
              }
#endif
            }
          }
        }
#ifdef CHARACTERIZER_DEBUG_2
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());
            if (itr.getInstrRelativeId() < 3) {
              std::cout << "  rd 0x" << std::hex << funcOffsetData << ", 0x" << funcGainData << std::dec
                << ", " << element.name() << "RealCal[" << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName()
                << "]:" << std::endl;

              // loop through 8 ADC sections
              for (int secIdx(0); secIdx < MAX_ADC_SECTIONS; ++secIdx) {
                unsigned int regValue(secIdx);
                reg.write(funcOffsetAddr, regValue); // auto-increment
                reg.write(funcGainAddr, regValue); // auto-increment

                unsigned int const offsetValue(reg.read(funcOffsetData) & WF_VCAL_OFFSET_VAL);
                unsigned int const gainValue(reg.read(funcGainData) & WF_VCAL_GAIN_VAL);
                std::cout << "offset=0x" << std::hex << offsetValue << std::dec << std::endl;
                std::cout << "gain=0x" << std::hex << gainValue << std::dec << std::endl;
              }
            }
          }
        }
#endif
      }
    }
  private:
    unsigned int const funcOffsetAddr;
    unsigned int const funcOffsetData;
    unsigned int const funcGainAddr;
    unsigned int const funcGainData;

  };

  CoeffMemHwProgrMI at1xMIHwProgr("BD_ICAL_P,BD_ICAL", BD_ICAL_P, BD_ICAL);
  CoeffMemHwProgrCMR at1xCMRHwProgr("BD_ICAL_P,BD_ICAL", BD_ICAL_P, BD_ICAL);
  CoeffMemHwProgrFV at1xFVHwProgr("BD_DCAL_P,BD_DCAL", BD_DCAL_P, BD_DCAL);
  CoeffMemHwProgrLIN at1xLINHwProgr("LDR_DCAL_P,LDR_DCAL", LDR_DCAL_P, LDR_DCAL);
  CoeffMemHwProgrWfmsHwOffset at1xWfmsHwOffsetHwProgr("WF_SPI_CSR,WF_SPI_WR", WF_SPI_CSR, WF_SPI_WR);
  CoeffMemHwProgrWFMS at1xWfmsMVHwProgr("WF_VCAL_OFFSET,WF_VCAL_GAIN", WF_VCAL_OFFSET_P, WF_VCAL_OFFSET, WF_VCAL_GAIN_P, WF_VCAL_GAIN);
}

// singleton instantiation method.
AT1xCalData &AT1xCalData::reference(Core::InstrumentInfo const &info, int calMode, bool isForceReload)
{
  std::lock_guard<std::recursive_mutex> lock(mtx());
  AT1xCalData *mycal(dynamic_cast<AT1xCalData *>(findCalTable(info.getSlotId())));
  bool changed(true);
  if (!mycal)
    mycal = new AT1xCalData(info);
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

double AT1xCalData::getCalDataRevision() const
{
  return calDataRevision;
}


AT1xCalData::AT1xCalData(Core::InstrumentInfo const &iInfo): 
  InstrCal(iInfo),
  ppmu(branchList()),
  cmr(branchList()),
  linVTerm(branchList()),
  wfmsHwOffset(branchList()),
  wfmsInputVoltage(branchList()),
  wfmsAdc(branchList()),
  wfms(branchList()),
  centralCal(branchList()),
  timingCal(branchList()),
  pathResistance(branchList())
{
  finalizeConstruction();
}

AT1xCalData::~AT1xCalData()
{
}

AT1xCalData::Ppmu::Ppmu(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Ppmu"),

  mi      (branchList(), "MI",       CalCoeffDefault, aFmtPerPin,     MAX_RESOURCES_PER_BOARD, aFmtPerRange, MAX_RANGES,
           at1xMIHwProgr, rangeNames),
  fv      (branchList(), "FV",       CalCoeffDefault, aFmtPerSeg,     NUM_SEGMENTS,            aFmtPerSeg,   MAX_RANGES,
           at1xFVHwProgr, rangeNames)
{
}

AT1xCalData::Cmr::Cmr(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Cmr"),

  cmrr    (branchList(), "CMRR",     CMRDefault,      aFmtPerPin,     MAX_RESOURCES_PER_BOARD, aFmtPerRange, MAX_RANGES,
           at1xCMRHwProgr, rangeNames)
{
}

AT1xCalData::LinVTerm::LinVTerm(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "LinVTerm"),
  vterm    (branchList(), "VTerm",    CalCoeffDefault, aFmtPerPin,     MAX_RESOURCES_PER_BOARD, at1xLINHwProgr )
{
}

AT1xCalData::WfmsHwOffset::WfmsHwOffset(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "WfmsHwOffset"),
  hwOffset    (branchList(), "HwOffset",    WFMSHwOffsetDefault, aFmtPerPin,     MAX_RESOURCES_PER_BOARD, at1xWfmsHwOffsetHwProgr )
{
}

AT1xCalData::WfmsInputVoltage::WfmsInputVoltage(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "WfmsInputVoltage"),
  inputVoltage    (branchList(), "InputVoltage",    WfmsInputVoltageCoefDefault, aFmtPerPin,     MAX_RESOURCES_PER_BOARD)
{
}

AT1xCalData::WfmsAdc::WfmsAdc(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "WFMSADCTransfer"),
  adc     (branchList(), "ADC",      CalCoeffDefault, aFmtPerPin,     MAX_RESOURCES_PER_BOARD)
{
}

AT1xCalData::Wfms::Wfms(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Wfms"),
  mv      (branchList(), "MV",       CalCoeffDefault, aFmtPerPin,     MAX_RESOURCES_PER_BOARD, aFmtPerADCSection, MAX_ADC_SECTIONS,
           at1xWfmsMVHwProgr, adcSectionNames)
{
}

AT1xCalData::CentralCal::CentralCal(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "CentralCal"),
  attenuator(branchList(),   "Attenuator",   AttenCalCoeffDefaultGainOff, aFmtPerRange, MAX_RANGES),
  noAttenuator(branchList(), "NoAttenuator", CalCoeffDefaultGainOff,      aFmtPerBoard, 1),
  resistor(branchList())
{
}

AT1xCalData::CentralCal::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Double(parent, "Resistor", ResistorDefault, aFmtPerResistor, 1, Core::InstrCal::nullProgrammer(), resistorName)
{
}

const double AT1xCalData::CentralCal::Resistor::getDefault() const
{
  return ResistorDefault;
}

AT1xCalData::TimingCal::TimingCal(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "TimingCal"),
  t_digp2dig(branchList(),   "T_digp2dig",   Digp2digCoeffDefault,   aFmtPerPin,   MAX_RESOURCES_PER_BOARD),
  t_dig2ac(branchList(),     "T_dig2ac",     Dig2acCoeffDefault,     aFmtPerPin,   MAX_RESOURCES_PER_BOARD),
  t_dig2wfms(branchList(),   "T_dig2wfms",   Dig2wfmsCoeffDefault,   aFmtPerPin,   MAX_RESOURCES_PER_BOARD),
  t_p2ac(branchList(),       "T_p2ac",       P2acCoeffDefault,       aFmtPerPin,   MAX_RESOURCES_PER_BOARD),
  t_wfms2ac(branchList(),    "T_wfms2ac",    Wfms2acCoeffDefault,    aFmtPerPin,   MAX_RESOURCES_PER_BOARD),
  t_ch2tref_tc(branchList(), "T_ch2tref_tc", Ch2tref_tcCoeffDefault, aFmtPerPin,   MAX_RESOURCES_PER_BOARD),
  t_trp2tref(branchList(),   "T_trp2tref",   Trp2trefCoeffDefault,   aFmtPerBoard, 1),
  t_wfms2fpga(branchList(),  "T_wfms2fpga",  Wfms2fpgaCoeffDefault,  aFmtPerBoard, 1),
  t_tref2fpga(branchList(),  "T_tref2fpga",  Tref2fpgaCoeffDefault,  aFmtPerBoard, 1)
{
}

AT1xCalData::PathResistance::PathResistance(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "PathResistance"),
  r_dc2dut(branchList(),   "R_dc2dut",   Dc2dutCoeffDefault,   aFmtPerPin,   MAX_RESOURCES_PER_BOARD),
  r_dig2dut(branchList(),  "R_dig2dut",  Dig2dutCoeffDefault,  aFmtPerPin,   MAX_RESOURCES_PER_BOARD)
{
}

AT1xCalDataUtil *AT1xCalDataUtil::getInstance()
{
  static AT1xCalDataUtil *instance = 0;

  if (instance == 0) {
    instance = new AT1xCalDataUtil();
  }
  return instance;
}

AT1xCalDataUtil::~AT1xCalDataUtil()
{
  // Do not delete the singleton instance in the destructor (nor from anywhere
  // else).  As a singleton, it is not a significant memory leak.  More
  // importantly, I suspect that deleting it is not thread-safe.
}

unsigned int AT1xCalDataUtil::convertTwosComplement(double coeff, double lsb, unsigned int usedBits)
{
  unsigned int value(0);
  if (coeff < 0.0) {
    double temp(-coeff);
    value = (static_cast<unsigned int>(static_cast<int>(temp / lsb + 0.5)));
    // prevent a wrap-around
    unsigned int const negMax((usedBits >> 1) + 1);
    if (value > negMax)
      value = negMax;
    value = ~value + 1;
  } else {
    value = (static_cast<unsigned int>(static_cast<int>(coeff / lsb + 0.5)));
    // prevent a wrap-around
    unsigned int const posMax(usedBits >> 1);
    if (value > posMax)
      value = posMax;
  }
  value &= usedBits;
  return value;
}

/*
  Use following sequence to write to the ADC:
  a. write to reg WF_SPI_CSR 0x309D6 (clear error bits, mode 0, output enable, ADC SPI port, 12.5MHz).
     The port selection will need to change once we have individual channel access at the ADC.
  b. write to reg WF_SPI_WR 0
  c. write to reg WF_SPI_WR 0xFXXYY00 (RD reset, CS, shift=3, XX=8-bit data, YY=register addr, reg addr=0x10, byte0=00)
  d. write to reg WF_SPI_WR 0
*/
void AT1xCalDataUtil::writeWfmsHwOffset(int chanId, unsigned int value, Core::Register & reg, unsigned int funcAddr, unsigned int funcData)
{
  // format 0xFXXYY00 (XX = 8 bit mask, YY mask address)
  unsigned int firstHwValue (0xF000000 | (FIRST_MASK_DATA [chanId % 8] << 16) | (FIRST_MASK_ADDR  << 8));
  unsigned int secondHwValue(0xF000000 | (SECOND_MASK_DATA[chanId % 8] << 16) | (SECOND_MASK_ADDR << 8));
  unsigned int dataValue    (0xF000000 | (value                        << 16) | (DATA_ADDR        << 8));
  // write first mask data and address
  reg.write(funcAddr, 0x309D6);
  reg.write(funcData, 0x0);
  reg.write(funcData, firstHwValue);
  reg.write(funcData, 0x0);
  // write second mask data and address
  reg.write(funcAddr, 0x309D6);
  reg.write(funcData, 0x0);
  reg.write(funcData, secondHwValue);
  reg.write(funcData, 0x0);
  // write data value and address
  reg.write(funcAddr, 0x309D6);
  reg.write(funcData, 0x0);
  reg.write(funcData, dataValue);
  reg.write(funcData, 0x0);
}

// Cleanup: write all channel mask to ADC (0x0F to register 0x04 and 0x3F to register 0x05
void AT1xCalDataUtil::cleanUpWfmsHwOffset(Core::HWContext &hwc, Core::Resource &rsrc, unsigned int funcAddr, unsigned int funcData)
{
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    for (Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
      Core::HWContext::ResourcePusher pushit(hwc, *itr);
      reg.setResource(hwc.getResource());
      // write first mask data and address
      reg.write(funcAddr, 0x309D6);
      reg.write(funcData, 0x0);
      reg.write(funcData, 0x0F);
      reg.write(funcData, 0x0);
      // write second mask data and address
      reg.write(funcAddr, 0x309D6);
      reg.write(funcData, 0x0);
      reg.write(funcData, 0x3F);
      reg.write(funcData, 0x0);
    }
  }
}

/*
  Use following sequence to read from the ADC (need to first set mask for desired channel):
  a. read reg WF_SPI_CSR and check that bit 31 (busy) is not set.  If set, wait until  clear.  After 1 second, abort.
  b. write to reg WF_SPI_CSR 0x1D6 (mode 0, output enable, ADC SPI port, 12.5MHz).
     The port selection will need to change once we have individual channel access at the ADC.
  c. write to reg WF_SPI_WR 0x4000000 (chip select)
  d. write to reg WF_SPI_WR 0x600YY80 (CS, shift=2, YY=register addr which is 0x10 for HWoffset)
  e. write to reg WF_SPI_WR 0xD000000 (RD_RST=1, CS, Shift Cnt=1)
  f. write to reg WF_SPI_WR 0x0
  g. read reg WF_SPI_RD, lower 8 bits is data

  h. restore mask to default (see Clean up above) when done with read.
*/
unsigned int AT1xCalDataUtil::readWfmsHwOffset(int chanId, Core::HWContext & hwc, Core::Register & reg, unsigned int funcAddr, unsigned int funcData)
{
  // format 0xFXXYY00 (XX = 8 bit mask, YY mask address)
  unsigned int firstHwValue (0xF000000 | (FIRST_MASK_DATA [chanId % 8] << 16) | (FIRST_MASK_ADDR  << 8));
  unsigned int secondHwValue(0xF000000 | (SECOND_MASK_DATA[chanId % 8] << 16) | (SECOND_MASK_ADDR << 8));
  unsigned int dataValue    (0x6000080 | (0                            << 16) | (DATA_ADDR        << 8));
  // write first mask data and address
  reg.write(funcAddr, 0x309D6);
  reg.write(funcData, 0x0);
  reg.write(funcData, firstHwValue);
  reg.write(funcData, 0x0);
  // write second mask data and address
  reg.write(funcAddr, 0x309D6);
  reg.write(funcData, 0x0);
  reg.write(funcData, secondHwValue);
  reg.write(funcData, 0x0);

  // read the HwOffset data
  unsigned int hwOffsetValue(0xFF);
  bool isDone(false);
  bool isBusy(true);
  int count(0);
  int const maxCount(1000);
  // wait 1 second total
  while (!isDone) {
    unsigned int spiCsrStatus(reg.read(funcAddr));
    if (spiCsrStatus & 0x80000000) { // check bit 31 for busy status
      hwc.usDelay().wait(reg.getTag((int)(0.001 * 1e6)).get()); // wait 1 ms step
    } else {
      isDone = true;
      isBusy = false;
    }
    ++count;
    if (count > maxCount)
      isDone = true;
  }
  if (isBusy) {
    std::cout << "ERROR: WF_SPI_CSR is busy" << std::endl;
  } else {
    reg.write(funcAddr, 0x1D6);
    reg.write(funcData, 0x4000000);
    reg.write(funcData, dataValue);
    reg.write(funcData, 0xD000000);
    reg.write(funcData, 0x0);
    hwOffsetValue = reg.read(WF_SPI_RD) & 0xFF;
  }
  return hwOffsetValue;
}
