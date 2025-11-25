//
// GX1BoardcalData.cpp
// 
// The classes declared here provide access to the calibration data
// for one GX1 board through the Unison XML infrastructure
// 

#define CHARACTERIZER_DEBUG
#undef  CHARACTERIZER_DEBUG

#define	HW_ACCESS				1

#include <cmath>
#include "GX1BoardCalData.h"
#include "boost/lexical_cast.hpp"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"

#include <iomanip>
#include <mutex>

using namespace LTXC;
using namespace LTXC::PHX_GX1;                                  // for MAX_CHANNELS_PER_BOARD
using namespace LTXC::PHX_GX1::SEG1;
using namespace std;

static const int SOURCE_COUNT  = 64;

namespace {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  bool waitStatus(Core::RegisterBus &regBus, const std::string &statItem, Core::HwStatus::Condition cmplStat, int timeout) {
    Cosmos::MicroSecDelay lvlDly;
    Core::HwStatus::ItemPtr reset(regBus.getStatusItem(statItem).get());
    Core::HwStatus::TagPtr resetTag = regBus.getTag(10).get();
    resetTag->append(Core::HwStatus::Event(reset, cmplStat), timeout); 
    lvlDly |= resetTag.get();
    lvlDly.wait();
    return reset->isClear();
  }

  // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.

  int const MAX_ADCS_PER_BOARD(48);
  const Core::CalData::Attribute aFmtPerIrange	(Core::InstrCal::getFormatAttrName(), "per irange");
  const Core::CalData::Attribute aFmtPerDelay 	(Core::InstrCal::getFormatAttrName(), "per delay");
  const Core::CalData::Attribute aFmtPerADC   	(Core::InstrCal::getFormatAttrName(), "per adc");
  const Core::CalData::Attribute aFmtPerResistor(Core::InstrCal::getFormatAttrName(), "per resistor");
  const Core::CalData::Attribute aFmtPerFreq  	(Core::InstrCal::getFormatAttrName(), "per frequency");

# if (FULL_IRANGE_ENABLE)
  const Cosmos::PooledString mirangeNames("r2uA,r20uA,r200uA,r2mA,r50mA");
  const Cosmos::PooledString firangeNames("r200uA,r2mA,r50mA");
# else
  const Cosmos::PooledString mirangeNames("r2mA,r50mA");
  const Cosmos::PooledString firangeNames("r2mA,r50mA");
# endif
  const Cosmos::PooledString delayNames("fd,fea");
  const Cosmos::PooledString resistorNames("R500K,R125K,R32K,R8K,R2K,R500,R125,R33");

  //double const rangeIValues[RANGEMI_MAX] = {2e-6, 20e-6, 200e-6, 2e-3, 32e-3};
  int const FactoryCalDacOverlapDefaultl[DAC_MAX] = {0};

  double const ADCTransferResistorDefaultl[RESISTOR_MAX] = {499e3, 124e3, 32.4e3, 8.05e3, 2e3, 500, 125, 100.0/3};
  Cosmos::ConstArrayOfDouble ADCTransferResistorDefault(ADCTransferResistorDefaultl, RESISTOR_MAX, false);
 
  double const TimingDeskewSlotOffsetDefault(0.0);

  double const CalCoeffDefaultl[Core::InstrCal::COEFF_MAX] = 
  		{0.0, 1.0, 0.0, 0.0};

# if (RPATH_ENABLE)
// Path Resistance changes from U1703 have been sideways merged into U1709,
// because the path resistance logic has changed due to Cal expiration
// checking.
// This may cause a Clearcase merge conflict during the next project rebase.
// See Ben White to resolve merge issues.
# endif

  int const CalCoeffDimpDefault1[1]     = { 0x01080210};
  int const CalCoeffPreRoutDefault1[1]  = { 0x26004C00};

  int const CalCoeffClampVHDefault1[1]  = { 0x04000000};
  int const CalCoeffClampVLDefault1[1]  = { 0x040001D5};
  int const CalCoeffClampIDefault1[1]   = { 0x00000010};
  int const CalCoeffDacDefault1[1]      = { 0x00005544};
  int const CalCoeffDefault1[1]         = { 0x00000000};

  int const CalCoeffRloadDefault1[32] = 
  		{	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  			0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
		};

  // The Isrc default values will be assigned by Howard later.

  int const CalCoeffFvDefaultl[SOURCE_COUNT]  = 
        {
           0x08000000, 0x08000400, 0x08000800, 0x08000C00, 0x08001000, 0x08001400, 0x08001800, 0x08001C00,
           0x08002000, 0x08002400, 0x08002800, 0x08002C00, 0x08003000, 0x08003400, 0x08003800, 0x08003C00,
           0x08004000, 0x08004400, 0x08004800, 0x08004C00, 0x08005000, 0x08005400, 0x08005800, 0x08005C00,
           0x08006000, 0x08006400, 0x08006800, 0x08006C00, 0x08007000, 0x08007400, 0x08007800, 0x08007C00,
           0x08008000, 0x08008400, 0x08008800, 0x08008C00, 0x08009000, 0x08009400, 0x08009800, 0x08009C00,
           0x0800A000, 0x0800A400, 0x0800A800, 0x0800AC00, 0x0800B000, 0x0800B400, 0x0800B800, 0x0800BC00,
           0x0800C000, 0x0800C400, 0x0800C800, 0x0800CC00, 0x0800D000, 0x0800D400, 0x0800D800, 0x0800DC00,
           0x0800E000, 0x0800E400, 0x0800E800, 0x0800EC00, 0x0800F000, 0x0800F400, 0x0800F800, 0x0800FC00,
        };
  int const CalCoeffFiDefaultl[SOURCE_COUNT]  = 
        {
           0x08000000, 0x08000400, 0x08000800, 0x08000C00, 0x08001000, 0x08001400, 0x08001800, 0x08001C00,
           0x08002000, 0x08002400, 0x08002800, 0x08002C00, 0x08003000, 0x08003400, 0x08003800, 0x08003C00,
           0x08004000, 0x08004400, 0x08004800, 0x08004C00, 0x08005000, 0x08005400, 0x08005800, 0x08005C00,
           0x08006000, 0x08006400, 0x08006800, 0x08006C00, 0x08007000, 0x08007400, 0x08007800, 0x08007C00,
           0x08008000, 0x08008400, 0x08008800, 0x08008C00, 0x08009000, 0x08009400, 0x08009800, 0x08009C00,
           0x0800A000, 0x0800A400, 0x0800A800, 0x0800AC00, 0x0800B000, 0x0800B400, 0x0800B800, 0x0800BC00,
           0x0800C000, 0x0800C400, 0x0800C800, 0x0800CC00, 0x0800D000, 0x0800D400, 0x0800D800, 0x0800DC00,
           0x0800E000, 0x0800E400, 0x0800E800, 0x0800EC00, 0x0800F000, 0x0800F400, 0x0800F800, 0x0800FC00,
        };
  int const CalCoeffDrvDefaultl[SOURCE_COUNT]  = 
        {
           0x08000000, 0x08000400, 0x08000800, 0x08000C00, 0x08001000, 0x08001400, 0x08001800, 0x08001C00,
           0x08002000, 0x08002400, 0x08002800, 0x08002C00, 0x08003000, 0x08003400, 0x08003800, 0x08003C00,
           0x08004000, 0x08004400, 0x08004800, 0x08004C00, 0x08005000, 0x08005400, 0x08005800, 0x08005C00,
           0x08006000, 0x08006400, 0x08006800, 0x08006C00, 0x08007000, 0x08007400, 0x08007800, 0x08007C00,
           0x08008000, 0x08008400, 0x08008800, 0x08008C00, 0x08009000, 0x08009400, 0x08009800, 0x08009C00,
           0x0800A000, 0x0800A400, 0x0800A800, 0x0800AC00, 0x0800B000, 0x0800B400, 0x0800B800, 0x0800BC00,
           0x0800C000, 0x0800C400, 0x0800C800, 0x0800CC00, 0x0800D000, 0x0800D400, 0x0800D800, 0x0800DC00,
           0x0800E000, 0x0800E400, 0x0800E800, 0x0800EC00, 0x0800F000, 0x0800F400, 0x0800F800, 0x0800FC00,
        };
  int const CalCoeffCmpDefaultl[SOURCE_COUNT]  = 
        {
           0x08000000, 0x08000400, 0x08000800, 0x08000C00, 0x08001000, 0x08001400, 0x08001800, 0x08001C00,
           0x08002000, 0x08002400, 0x08002800, 0x08002C00, 0x08003000, 0x08003400, 0x08003800, 0x08003C00,
           0x08004000, 0x08004400, 0x08004800, 0x08004C00, 0x08005000, 0x08005400, 0x08005800, 0x08005C00,
           0x08006000, 0x08006400, 0x08006800, 0x08006C00, 0x08007000, 0x08007400, 0x08007800, 0x08007C00,
           0x08008000, 0x08008400, 0x08008800, 0x08008C00, 0x08009000, 0x08009400, 0x08009800, 0x08009C00,
           0x0800A000, 0x0800A400, 0x0800A800, 0x0800AC00, 0x0800B000, 0x0800B400, 0x0800B800, 0x0800BC00,
           0x0800C000, 0x0800C400, 0x0800C800, 0x0800CC00, 0x0800D000, 0x0800D400, 0x0800D800, 0x0800DC00,
           0x0800E000, 0x0800E400, 0x0800E800, 0x0800EC00, 0x0800F000, 0x0800F400, 0x0800F800, 0x0800FC00,
        };

  // Four coefficients cal factor
  Cosmos::ConstArrayOfDouble CalCoeffDefault(CalCoeffDefaultl, Core::InstrCal::COEFF_MAX, false);
  // lmullen - What are the [4] elements?
  double const COEFF_LSB[Core::InstrCal::COEFF_MAX] = {20.0 / 0x40000, 1.0 / 0x20000, 1.0 / (pow(2.0, 34.0) * (20.0 / 0x40000)),
  							1.0 / (pow(2.0, 51.0) * pow((20.0 / 0x40000), 2)) };
  														
  double const COEFF_LSB_I0[Core::InstrCal::COEFF_MAX] = {8.0e-6 / 0x40000, 1.0 / 0x20000, 1.0 / (pow(2.0, 34.0) * (8.0e-6 / 0x40000)),
  							1.0 / (pow(2.0, 51.0) * pow((8.0e-6 / 0x40000), 2)) };
  double const COEFF_LSB_I1[Core::InstrCal::COEFF_MAX] = {8.0e-5 / 0x40000, 1.0 / 0x20000, 1.0 / (pow(2.0, 34.0) * (8.0e-5 / 0x40000)),
  							1.0 / (pow(2.0, 51.0) * pow((8.0e-5 / 0x40000), 2)) };
  double const COEFF_LSB_I2[Core::InstrCal::COEFF_MAX] = {8.0e-4 / 0x40000, 1.0 / 0x20000, 1.0 / (pow(2.0, 34.0) * (8.0e-4 / 0x40000)),
  							1.0 / (pow(2.0, 51.0) * pow((8.0e-4 / 0x40000), 2)) };
  double const COEFF_LSB_I3[Core::InstrCal::COEFF_MAX] = {8.0e-3 / 0x40000, 1.0 / 0x20000, 1.0 / (pow(2.0, 34.0) * (8.0e-3 / 0x40000)),
  							1.0 / (pow(2.0, 51.0) * pow((8.0e-3 / 0x40000), 2)) };
  double const COEFF_LSB_I4[Core::InstrCal::COEFF_MAX] = {0.2 / 0x40000, 1.0 / 0x20000, 1.0 / (pow(2.0, 34.0) * (0.2 / 0x40000)),
  							1.0 / (pow(2.0, 51.0) * pow((0.2 / 0x40000), 2)) };

  // Two coefficients cal factor
  Cosmos::ConstArrayOfDouble CalCoeffGODefault(CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);
  // Hard code for path resistance
  // Long coefficients to handle the cases of 64 voltage/current sources.
  Cosmos::ConstArrayOfInt CalCoeffFvDefault(CalCoeffFvDefaultl,           SOURCE_COUNT, false);
  Cosmos::ConstArrayOfInt CalCoeffFiDefault(CalCoeffFiDefaultl,           SOURCE_COUNT, false);
  Cosmos::ConstArrayOfInt CalCoeffDrvDefault(CalCoeffDrvDefaultl,         SOURCE_COUNT, false);
  Cosmos::ConstArrayOfInt CalCoeffCmpDefault(CalCoeffCmpDefaultl,         SOURCE_COUNT, false);
  Cosmos::ConstArrayOfInt CalCoeffDimpDefault(CalCoeffDimpDefault1,       1,            false);
  Cosmos::ConstArrayOfInt CalCoeffPreRoutDefault(CalCoeffPreRoutDefault1, 1,            false);
  Cosmos::ConstArrayOfInt CalCoeffRloadDefault(CalCoeffRloadDefault1,     32,           false);
  Cosmos::ConstArrayOfInt CalCoeffDACDefault(CalCoeffDacDefault1,         1,            false);
  Cosmos::ConstArrayOfInt CalCoeffClampVHDefault(CalCoeffClampVHDefault1, 1,            false);
  Cosmos::ConstArrayOfInt CalCoeffClampVLDefault(CalCoeffClampVLDefault1, 1,            false);
  Cosmos::ConstArrayOfInt CalCoeffClampIDefault(CalCoeffClampIDefault1,   1,            false);
  double const COEFF_GO_LSB[Core::InstrCal::COEFF_GO_MAX] = {24e-3, 1.0 / 0x400};

  template<typename ITR>
  class CoeffMemHwAccess : public Core::InstrCal::HwProgrammer
  {
  public:
    CoeffMemHwAccess(const char *name, unsigned int funcAddr, unsigned int funcData, unsigned int valAddr, unsigned int valDataMask, unsigned int valDataOffset, unsigned int dim2size = 0, unsigned int dim1size = Core::InstrCal::COEFF_MAX, double const lsb[] = COEFF_LSB) :
	  HwProgrammer(name), funcAddr(funcAddr), funcData(funcData),
      valAddr(valAddr), valDataMask(valDataMask), valDataOffset(valDataOffset),
      dim2size(dim2size), dim1size(dim1size), lsb(lsb)
    {}
    virtual ~CoeffMemHwAccess() {}

    void writeDefaultsToHw(Core::HWContext &hwc) {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwAccess::writeDefaultsToHw" << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      for (ITR itr(hwc.getResource()); !itr.atEnd(); ++itr) {
		Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        reg.write(funcAddr, valAddr); // auto-increment
        int jdx(0);
        do {
          for (int idx(0); idx < dim1size; ++idx)
            reg.write(funcData, ((idx == Core::InstrCal::COEFF_C1) ? 0x20000 : 0) << valDataOffset);
        } while (++jdx < dim2size);
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element) {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwAccess::writeDataToHw " << element.name() << std::endl;
#endif

      Core::Register &reg(hwc.getRegister());
      for (ITR itr(hwc.getResource()); !itr.atEnd(); ++itr) {
        Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        reg.write(funcAddr, valAddr); // auto-increment
        int jdx(0);
        do { // loop 2nd dimension: irange, delay...
#ifdef CHARACTERIZER_DEBUG
          std::cout << "  wr 0x" << std::hex << funcData << std::dec << ", " << element.name() << "[";
          if (dim2size) {

#			if (FULL_IRANGE_ENABLE)
            static std::string const iranges[RANGEMI_MAX] = {"r2uA  ", "r20uA ", "r200uA", "r2mA  ", "r50mA "};
#			else
            static std::string const iranges[RANGEMI_MAX] = {"r2mA  ", "r50mA "};
#			endif
          }
          std::cout << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName() << "]";
          if (dim1size > 1)
            std::cout << "[C0-C" << (dim1size - 1) << "]";
          std::cout << "={";
#endif
          Core::CalData::Element const &dataElem(((dim2size) ? element[jdx] : element)[itr.getInstrRelativeId()]);

		  if (dim1size == Core::InstrCal::COEFF_GO_MAX) // For Clamp High and Clamp Low
		  {
			  int			sign = 0;
			  double		offset;
			  unsigned int	gain;
			  unsigned int 	data;

			  //******************************************************************
			  // Expected register format for cal factor 
			  //                 23            16          10 9 8 7 6 5 4 3 2 1 0
			  // |_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|_|
			  // |               |               |         |                     |
			  // | Reserved      |8 bits offset  |Reserved |   11 bits gain      |
			  // |               | 2'completement|         |  1       ---> 0x400 |
			  // |               |               |         |  2 - lsb ---> 0x7FF |
			  //******************************************************************

			  offset = dataElem.getD(0);
			  if (offset < 0.0)
			  {
				  sign = 1;
				  offset = offset * (-1.0);
			  }
			  data = offset / lsb[0] + 0.5;
			  if (sign == 1)	// Convert to 2's complement
			  {
				  data = ~data + 1;
			  }
			  data = (data & 0xff) << 16;
			  gain = dataElem.getD(1) / lsb[1] + 0.5;
			  data = data | (gain & 0x7FF);
           	  reg.write(funcData, data);
		  }
		  else		// For general polynomial cal factors
		  {
			if (dim2size)
			{
#				if (FULL_IRANGE_ENABLE)

				switch (jdx)
				{
					case 0: lsb = COEFF_LSB_I0;
							break;
					case 1: lsb = COEFF_LSB_I1;
							break;
					case 2: lsb = COEFF_LSB_I2;
							break;
					case 3: lsb = COEFF_LSB_I3;
							break;
					case 4: lsb = COEFF_LSB_I4;
							break;
				}
#				else
				switch (jdx)
				{
					case 0: lsb = COEFF_LSB_I3;
							break;
					case 1: lsb = COEFF_LSB_I4;
							break;
				}
#				endif
			}

          	for (int idx(0); idx < dim1size; ++idx) { // C0-Cx

            	double coeff(dataElem.getD(idx));
            	unsigned int regValue(valDataMask & (static_cast<unsigned int>(static_cast<int>(coeff / lsb[idx] + 0.5)) << valDataOffset));
            	reg.write(funcData, regValue);
#               ifdef CHARACTERIZER_DEBUG
            	std::cout << "0x" << std::hex << regValue << std::dec << "(" << coeff << ((idx < dim1size - 1) ? "), " : ")");
#               endif
          	}
		  }
#         ifdef CHARACTERIZER_DEBUG
          std::cout << "}" << std::endl;
#         endif
        } while (++jdx < dim2size);
      }
    }

  private:
    unsigned int funcAddr, funcData;
    unsigned int valAddr, valDataMask, valDataOffset;
    unsigned int dim2size, dim1size;
    double const *lsb;
  };  // end of class CoeffMemHwAccess


  template<typename ITR>
  class CoeffMemHwAccessInt : public Core::InstrCal::HwProgrammer
  {
  public:
    CoeffMemHwAccessInt(const char *name, unsigned int funcAddr, unsigned int funcData, unsigned int valAddr, unsigned int valDataMask, unsigned int valDataOffset, unsigned int dim2size = 0, unsigned int dim1size = 64, int const defaults[] = CalCoeffDefault1) : 
	  HwProgrammer(name), funcAddr(funcAddr), funcData(funcData),
      valAddr(valAddr), valDataMask(valDataMask), valDataOffset(valDataOffset),
      dim2size(dim2size), dim1size(dim1size), defaults(defaults)
    {}
    virtual ~CoeffMemHwAccessInt() {}

    void writeDefaultsToHw(Core::HWContext &hwc) {
#ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwAccessInt::writeDefaultsToHw" << std::endl;
#endif
      Core::Register &reg(hwc.getRegister());
      for (ITR itr(hwc.getResource()); !itr.atEnd(); ++itr) {
		Core::HWContext::ResourcePusher pushit(hwc, *itr);
        reg.setResource(hwc.getResource());
        reg.write(funcAddr, valAddr); // auto-increment
        int jdx(0);
        do {
          for (int idx(0); idx < dim1size; ++idx) {
            if (dim1size == 1) {
               reg.write(funcData, defaults[0]);
			}
			else if (dim1size == SOURCE_COUNT) {
               reg.write(funcData, 0x8000000 + 0x400 * idx);
			}
			else {
               reg.write(funcData, 0x8000000);
			}
		  }
        } while (++jdx < dim2size);
      }
    }

    void writeDataToHw(Core::HWContext &hwc, Core::CalData::Element const &element) {

#     ifdef CHARACTERIZER_DEBUG
      std::cout << " CoeffMemHwAccessInt::writeDataToHw " << element.name() << std::endl;
#     endif

      Core::Register &reg(hwc.getRegister());
      for (Core::SegmentRsrcIter segIter(hwc.getResource()); !segIter.atEnd(); ++segIter) {
	for (ITR itr(*segIter); !itr.atEnd(); ++itr) {
	  reg.setResource(*itr);
	  reg.write(funcAddr, valAddr); // auto-increment
	  int jdx(0);
	  do { // loop 2nd dimension: irange, delay...
#       ifdef CHARACTERIZER_DEBUG
	    std::cout << "  wr 0x" << std::hex << funcData << std::dec << ", " << element.name() << "[";
	    if (dim2size) {

#		  if (FULL_IRANGE_ENABLE)
	      static std::string const iranges[RANGEFI_MAX] = {"r200uA", "r2mA  ", "r50mA "};
#		  else
	      static std::string const iranges[RANGEFI_MAX] = {"r2mA  ", "r50mA "};
#		  endif
	    }
	    std::cout << std::setw(2) << itr.getInstrRelativeId() << ":" << itr->getName() << "]";
	    if (dim1size > 1)
	      std::cout << "[C0-C" << (dim1size - 1) << "]";
	    std::cout << "={";
#       endif
	    Core::CalData::Element const &dataElem(((dim2size) ? element[jdx] : element)[itr.getInstrRelativeId()]);
	    if (dim1size == 1)
        {
            if (!strcmp(dataElem.name().c_str(), "PREROUTSS")|| !strcmp(dataElem.name().c_str(), "DIMPSS"))
            {
	            reg.write(funcData,dataElem.getI(0) >> STG::ROUT_CAL_HS_RO_SRC_OFFSET);
            }
            else
            {
	      reg.write(funcData,dataElem.getI(0));
            }
        }
	    else
        {
	      reg.postDmaWrite(funcData,dataElem.getIArray());
        }
	    waitStatus((*itr).getRegisterBus(), "LEVEL_BUSY", Core::HwStatus::IsClear, 10000);
	    //          for (int idx(0); idx < dim1size; idx++) {
	    //            unsigned int coeff(dataElem.getI(idx));
	    //            reg.write(funcData, coeff);
	    //          }
	  } while (++jdx < dim2size);
	}
      }
    }

  private:
    unsigned int funcAddr, funcData;
    unsigned int valAddr, valDataMask, valDataOffset;
    unsigned int dim2size, dim1size;
    int const 	*defaults;
  };	// end of class CoeffMemHwAccessInt

  // CWLEE: Is this timing cal only type? 
  // According to the bit chart, I believe ADC cal is software cal, there is no hardware access issue.
  // typedef CoeffMemHwAccess<Core::SlotRsrcIter> CoeffMemHwAcessForAdc;
  typedef CoeffMemHwAccess<Core::RsrcItemIter> CoeffMemHwAccessPerPin;
  typedef CoeffMemHwAccessInt<Core::RsrcItemIter> CoeffMemHwAccessPerPinInt;

																																								//**********************************************************
																																								//  int const CalCoeffDimpDefault1[1]     = { 0x01080210};
																																								//  int const CalCoeffPreRoutDefault1[1]  = { 0x26004C00};
																																								//
																																								//  int const CalCoeffClampVHDefault1[1]  = { 0x04000000};
																																								//  int const CalCoeffClampVLDefault1[1]  = { 0x040001D5};
																																								//  int const CalCoeffClampIDefault1[1]   = { 0x00000010};
																																								//  int const CalCoeffDacDefault1[1]      = { 0x00005544};
																																								//  int const CalCoeffDefault1[1]         = { 0x00000000};
																																								//**********************************************************




  //                                                   Name                  Cal Data Pointer     Cal Data                 Offset                    Cal Data Mask,       Cal Data Bit Offset        2nd Dimension   1st Dimension,                LSB value/Defaults 
  //                                         ============================== ==================  ===============   ===============================  ===================   =========================== =============   ===========================   ==================
  CoeffMemHwAccessPerPin ppmuMVHwAccess(       "ADC_CAL_P,ADC_CAL{0-3}",    STG::PMU_ADC_CAL_P, STG::PMU_ADC_CAL, STG::PMU_ADC_CAL_P_ADR_RESET,   STG::PMU_ADC_CAL_CN,  STG::PMU_ADC_CAL_CN_OFFSET);
# if (FULL_IRANGE_ENABLE)
  CoeffMemHwAccessPerPin ppmuMIHwAccess(       "ADC_CAL_P,ADC_CAL{4-23}",   STG::PMU_ADC_CAL_P, STG::PMU_ADC_CAL, STG::PMU_ADC_CAL_P_ADR_RESET+4, STG::PMU_ADC_CAL_CN,  STG::PMU_ADC_CAL_CN_OFFSET, RANGEMI_MAX);
# else
  CoeffMemHwAccessPerPin ppmuMIHwAccess(       "ADC_CAL_P,ADC_CAL{16-23}",  STG::PMU_ADC_CAL_P, STG::PMU_ADC_CAL, STG::PMU_ADC_CAL_P_ADR_RESET+16,STG::PMU_ADC_CAL_CN,  STG::PMU_ADC_CAL_CN_OFFSET, RANGEMI_MAX);
# endif
  // CWLEE: Waing for STGPAT to update the bit chart for clamp hi and clamp lo cal coefficients
  CoeffMemHwAccessPerPinInt ppmuCVHHwAccess(   "PMU_CAL_P,PMU_CAL{256}",    STG::PMU_CAL_P,     STG::PMU_CAL,     STG::PMU_CAL_P_ADR_RESET+256,   0,                    0,                          0,              1,                             CalCoeffClampVHDefault1 );
  CoeffMemHwAccessPerPinInt ppmuCVLHwAccess(   "PMU_CAL_P,PMU_CAL{257}",    STG::PMU_CAL_P,     STG::PMU_CAL,     STG::PMU_CAL_P_ADR_RESET+257,   0,                    0,                          0,              1,                             CalCoeffClampVLDefault1 );
  CoeffMemHwAccessPerPinInt ppmuCIHwAccess(    "PMU_FV_ICLMP",              PE::PMU_FV_ICLMP,   PE::PMU_FV_ICLMP, 0,                              0,                    0,                          0,              1,                             CalCoeffClampIDefault1  );

  CoeffMemHwAccessPerPinInt ppmuFVHwAccess(    "PMU_CAL_P,PMU_CAL{0-63}",   STG::PMU_CAL_P,     STG::PMU_CAL,     STG::PMU_CAL_P_ADR_RESET,       0,                    0,                          0,              SOURCE_COUNT);
# if (FULL_IRANGE_ENABLE)
  CoeffMemHwAccessPerPinInt ppmuFIHwAccess(    "PMU_CAL_P,PMU_CAL{64-255}", STG::PMU_CAL_P,     STG::PMU_CAL,     STG::PMU_CAL_P_ADR_RESET+64,    0,                    0,                          RANGEFI_MAX,    SOURCE_COUNT);
# else
  CoeffMemHwAccessPerPinInt ppmuFIHwAccess(    "PMU_CAL_P,PMU_CAL{128-255}", STG::PMU_CAL_P,     STG::PMU_CAL,     STG::PMU_CAL_P_ADR_RESET+128,  0,                    0,                          RANGEFI_MAX,    SOURCE_COUNT);
# endif
  CoeffMemHwAccessPerPinInt levelDVHHvHwAccess("LVL_CAL_P,LVL_CAL{0-63}",   STG::LVL_CAL_P,     STG::LVL_CAL,     STG::LVL_CAL_P_ADR_RESET,       0,                    0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelDVLHvHwAccess("LVL_CAL_P,LVL_CAL{64-127}", STG::LVL_CAL_P,     STG::LVL_CAL,     STG::LVL_CAL_P_ADR_RESET+64,    0,                    0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelVTTHvHwAccess("LVL_CAL_P,LVL_CAL{128-191}",STG::LVL_CAL_P,     STG::LVL_CAL,     STG::LVL_CAL_P_ADR_RESET+128,   0,                    0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelDVHHsHwAccess("LVL_CAL_P,LVL_CAL{192-255}",STG::LVL_CAL_P,     STG::LVL_CAL,     STG::LVL_CAL_P_ADR_RESET+192,   0,                    0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelDVLHsHwAccess("LVL_CAL_P,LVL_CAL{256-319}",STG::LVL_CAL_P,     STG::LVL_CAL,     STG::LVL_CAL_P_ADR_RESET+256,   0,                    0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelVTTHsHwAccess("LVL_CAL_P,LVL_CAL{320-383}",STG::LVL_CAL_P,     STG::LVL_CAL,     STG::LVL_CAL_P_ADR_RESET+320,   0,                    0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelDacHwAccess(  "DAC_CTRL",                  PE::DAC_CTRL,       PE::DAC_CTRL,     0,                              0,                    0,                          0,              1,                             CalCoeffDacDefault1     );

  CoeffMemHwAccessPerPinInt levelCmpHHwAccess("LVL_CAL_P,LVL_CAL{384-447}", STG::LVL_CAL_P,     STG::LVL_CAL,     STG::LVL_CAL_P_ADR_RESET+384,   0,                    0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelCmpLHwAccess("LVL_CAL_P,LVL_CAL{448-511}", STG::LVL_CAL_P,     STG::LVL_CAL,     STG::LVL_CAL_P_ADR_RESET+448,   0,                    0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelDimpHwAccess("ROUT_CAL",                   STG::ROUT_CAL,      STG::ROUT_CAL,    0,                              0,                    0,                          0,              1,                             CalCoeffDimpDefault1    );
  CoeffMemHwAccessPerPinInt levelPreRoutHwAccess("ROUT_CAL",                STG::ROUT_CAL,      STG::ROUT_CAL,    0,                              0,                    0,                          0,              1,                             CalCoeffPreRoutDefault1 );
  CoeffMemHwAccessPerPinInt levelRloadHwAccess("RLOAD_CAL{0-31}",           STG::RLOAD_CAL_P,   STG::RLOAD_CAL,   0,                              0,                    0,                          0,              32          );

  // Super speed section
  //                                                         Name                     Cal Data Pointer        Cal Data                     Offset                    Cal Data Mask,        Cal Data Bit Offset           2nd Dimension         1st Dimension,        
  //                                               ==============================    ==================     ===============      ===============================  ===================   ===========================      =============   ===========================
  CoeffMemHwAccessPerPinInt levelDVHSsHwAccess     ("LVL_CAL_SS_P,LVL_CAL{0-63}",    STG::LVL_CAL_SS_P,     STG::LVL_CAL_SS,     STG::LVL_CAL_SS_P_ADR_RESET,               0,                      0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelDVLSsHwAccess     ("LVL_CAL_SS_P,LVL_CAL{64-127}",  STG::LVL_CAL_SS_P,     STG::LVL_CAL_SS,     STG::LVL_CAL_SS_P_ADR_RESET+64,            0,                      0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelVTTSsHwAccess     ("LVL_CAL_SS_P,LVL_CAL{128-191}", STG::LVL_CAL_SS_P,     STG::LVL_CAL_SS,     STG::LVL_CAL_SS_P_ADR_RESET+128,           0,                      0,                          0,              SOURCE_COUNT);
  CoeffMemHwAccessPerPinInt levelDimpSsHwAccess    ("ROUT_CAL_SS",                   STG::ROUT_CAL_SS,      STG::ROUT_CAL_SS,    0,                                         0,                      0,                          0,              1,                             CalCoeffDimpDefault1    );
  CoeffMemHwAccessPerPinInt levelPreRoutSsHwAccess ("ROUT_CAL_SS",                   STG::ROUT_CAL_SS,      STG::ROUT_CAL_SS,    0,                                         0,                      0,                          0,              1,                             CalCoeffPreRoutDefault1 );
  CoeffMemHwAccessPerPinInt levelRloadSsHwAccess   ("RLOAD_CAL{32-61}",              STG::RLOAD_CAL_P,      STG::RLOAD_CAL,      STG::RLOAD_CAL_P_ADR_RESET +32,           0,                      0,                          0,              32          );
  CoeffMemHwAccessPerPinInt noHwAccess             ("NoHwAccess",                    0,                     0,                   0,                                         0,                      0,                          0,              0           );

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Timing Calibration - private namespace definitions

} // end (unnamed) namespace

// singleton instantiation method.
GX1BoardCalData &GX1BoardCalData::reference(const Core::InstrumentInfo &info, int calMode)
{

#if 0
	// TODO: Restore this when Spearlet has its own cal data structure
	if (!dynamic_cast<Phoenix::GX1Instr::GX1Base*>(&info.getInstr())) 
		COSMOS_THROW(Cosmos::RuntimeError, "GX1BoardCalData::reference() error", 
					 ("Instrument is not a GX1 instrument: "+info.getName()));
#endif /* 0 */

	std::lock_guard<std::recursive_mutex> lock(mtx());
	GX1BoardCalData *mycal(dynamic_cast<GX1BoardCalData*>(findCalTable(info.getSlotId())));
	bool changed(true);
	if (!mycal)
		mycal = new GX1BoardCalData(info);
	else  {
		if (PREVIOUS_CALMODE == calMode)
			calMode = mycal->getCalMode();
		changed = (mycal->getCalMode() != calMode);
	}

	if (changed) { // <Re>load cal to enter selected calMode.
		mycal->load(calMode); // Read and fill calData structure.

#ifdef CHARACTERIZER_DEBUG
		std::cout<<std::endl;
		mycal->displayInfo(std::cout);
		std::cout<<std::endl;
#endif
	}
	// const Cosmos::ConstArrayOfDouble &data1(mycal->ppmu.fv.accessElement()[0].getDArray());
	// std::cout << "chan 0, element[8] = " << data1[8] << std::endl;

	return *mycal;
}

GX1BoardCalData::GX1BoardCalData(const Core::InstrumentInfo &Info) :
        GX1BoardBaseCalData(Info),
		adcTransfer(branchList()),
		ppmu(branchList()),
        levels(branchList()),
        pathRes(branchList())
{
	finalizeConstruction();
}

GX1BoardCalData::~GX1BoardCalData()
{
}

GX1BoardCalData::ADCTransfer::ADCTransfer(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "ADCTransfer"),
  adc(branchList(), "Adc", CalCoeffGODefault, aFmtPerADC, MAX_ADCS_PER_BOARD),
  resistor(branchList())
{
}

Cosmos::ConstArrayOfDouble const &GX1BoardCalData::ADCTransfer::getDefaultResistor() const
{
#ifdef CHARACTERIZER_DEBUG
  std::cout << "GX1BoardCalData::ADCTransfer::getDefaultResistor" << std::endl;
#endif
  return ADCTransferResistorDefault;
}

GX1BoardCalData::ADCTransfer::Resistor::Resistor(Core::InstrCal::Characterizer::List &parent) :
	Core::InstrCal::Double(parent, "Resistor", 0.0, aFmtPerResistor, RESISTOR_MAX, Core::InstrCal::nullProgrammer(), resistorNames)
{
}

const double &GX1BoardCalData::ADCTransfer::Resistor::getDefault(int idx) const
{
	return ADCTransferResistorDefaultl[idx];
}

GX1BoardCalData::PathRes::PathRes(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Double(parent, "PathRes", 0.0, aFmtPerPin, MAX_CHANNELS_PER_BOARD)
{
}

// TODO create a std::map with part number, variation, and
// revision as the key, and an array of resistance values as the second.
double const pathResDefaults[] = {
  1.272,
  1.271,
  1.241,
  1.241,
  1.323,
  1.323,
  1.320,
  1.321,
  1.060,
  1.060,
  1.152,
  1.153,
  1.162,
  1.162,
  1.157,
  1.157,
  1.391,
  1.390,
  1.465,
  1.465,
  1.458,
  1.457,
  1.458,
  1.458,
  1.644,
  1.643,
  1.624,
  1.624,
  1.628,
  1.628,
  1.625,
  1.625,
  1.571,
  1.570,
  1.563,
  1.562,
  1.557,
  1.557,
  1.642,
  1.641,
  1.375,
  1.373,
  1.369,
  1.367,
  1.477,
  1.477,
  1.480,
  1.479,
  1.052,
  1.052,
  1.039,
  1.038,
  1.119,
  1.117,
  1.116,
  1.116,
  1.185,
  1.184,
  1.282,
  1.281,
  1.281,
  1.283,
  1.281,
  1.281,
  1.603,
  1.602,
  1.582,
  1.582,
  1.569,
  1.568,
  1.656,
  1.656,
  1.706,
  1.705,
  1.690,
  1.690,
  1.796,
  1.797,
  1.796,
  1.796,
  1.372,
  1.371,
  1.359,
  1.358,
  1.435,
  1.434,
  1.430,
  1.428,
  1.451,
  1.450,
  1.549,
  1.550,
  1.545,
  1.544,
  1.539,
  1.539,
  1.167,
  1.166,
  1.237,
  1.237,
  1.224,
  1.223,
  1.221,
  1.220,
  1.354,
  1.358,
  1.358,
  1.358,
  1.334,
  1.334,
  1.335,
  1.336,
  1.069,
  1.068,
  1.048,
  1.047,
  1.029,
  1.028,
  1.134,
  1.135,
  1.205,
  1.204,
  1.197,
  1.196,
  1.199,
  1.200,
  1.260,
  1.259,
  1.798,
  1.797,
  1.763,
  1.763,
  1.814,
  1.814,
  1.885,
  1.885,
  1.608,
  1.607,
  1.588,
  1.587,
  1.624,
  1.624,
  1.691,
  1.692,
  1.857,
  1.857,
  1.844,
  1.843,
  1.826,
  1.826,
  1.914,
  1.914,
  1.906,
  1.904,
  1.896,
  1.896,
  1.995,
  1.995,
  1.976,
  1.977,
  1.627,
  1.626,
  1.614,
  1.614,
  1.689,
  1.689,
  1.684,
  1.684,
  1.713,
  1.712,
  1.804,
  1.804,
  1.810,
  1.810,
  1.809,
  1.808,
  1.428,
  1.427,
  1.495,
  1.496,
  1.488,
  1.488,
  1.481,
  1.481,
  1.601,
  1.600,
  1.597,
  1.597,
  1.594,
  1.593,
  1.592,
  1.593
};

const double &GX1BoardCalData::PathRes::getDefault(int idx) const
{
	double const &r = pathResDefaults[idx];
#ifdef CHARACTERIZER_DEBUG
	cout << "GX1 PathRes for chan " << idx << " = " << r << endl;
#endif
  return (pathResDefaults[idx]);
}


GX1BoardCalData::Ppmu::Ppmu(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Ppmu"),
#if (HW_ACCESS)
  mv   (branchList(), "MV",   CalCoeffDefault,       aFmtPerPin, MAX_CHANNELS_PER_BOARD, ppmuMVHwAccess ),
  fv   (branchList(), "FV",   CalCoeffFvDefault,     aFmtPerPin, MAX_CHANNELS_PER_BOARD, ppmuFVHwAccess ),
  cvh  (branchList(), "CVH",  CalCoeffClampVHDefault,aFmtPerPin, MAX_CHANNELS_PER_BOARD, ppmuCVHHwAccess),
  cvl  (branchList(), "CVL",  CalCoeffClampVLDefault,aFmtPerPin, MAX_CHANNELS_PER_BOARD, ppmuCVLHwAccess),
  ci   (branchList(), "CI",   CalCoeffClampIDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, ppmuCIHwAccess),
  mi   (branchList(), "MI",   CalCoeffDefault,       aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerIrange,   RANGEMI_MAX, ppmuMIHwAccess, mirangeNames),
  fi   (branchList(), "FI",   CalCoeffFiDefault,     aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerIrange,   RANGEFI_MAX, ppmuFIHwAccess, firangeNames)
#else                        
  mv   (branchList(), "MV",   CalCoeffDefault,       aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  fv   (branchList(), "FV",   CalCoeffFvDefault,     aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  cvh  (branchList(), "CVH",  CalCoeffClampVHDefault,aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  cvl  (branchList(), "CVL",  CalCoeffClampLVDefault,aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  cvl  (branchList(), "CVL",  CalCoeffClampIDefault, aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  mi   (branchList(), "MI",   CalCoeffDefault,       aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerIrange,   RANGEMI_MAX, noHwAccess,     mirangeNames),
  fi   (branchList(), "FI",   CalCoeffFiDefault,     aFmtPerPin, MAX_CHANNELS_PER_BOARD, aFmtPerIrange,   RANGEFI_MAX, noHwAccess,     firangeNames)
#endif
{
}

GX1BoardCalData::Levels::Levels(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Levels"),
#if (HW_ACCESS)
  dvhssu  (branchList(),  "DVHSSU",   CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDVHSsHwAccess),
  dvlssu  (branchList(),  "DVLSSU",   CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDVLSsHwAccess),
  vttssu  (branchList(),  "VTTSSU",   CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelVTTSsHwAccess),
  dvhss  (branchList(),   "DVHSS",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  dvlss  (branchList(),   "DVLSS",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  vttss  (branchList(),   "VTTSS",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  preroutss(branchList(), "PREROUTSS",CalCoeffPreRoutDefault,aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelPreRoutSsHwAccess),
  dimpss (branchList(),   "DIMPSS",   CalCoeffDimpDefault,   aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDimpSsHwAccess),
  rloadss(branchList(),   "RLOADSS",  CalCoeffRloadDefault,  aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelRloadSsHwAccess ),

  dvhhv  (branchList(),   "DVHHV",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDVHHvHwAccess ),
  dvhhs  (branchList(),   "DVHHS",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDVHHsHwAccess ),
  dvlhv  (branchList(),   "DVLHV",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDVLHvHwAccess ),
  dvlhs  (branchList(),   "DVLHS",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDVLHsHwAccess ),
  vtthv  (branchList(),   "VTTHV",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelVTTHvHwAccess ),
  vtths  (branchList(),   "VTTHS",    CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelVTTHsHwAccess ),
  prerout(branchList(),   "PREROUT",  CalCoeffPreRoutDefault,aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelPreRoutHwAccess),
  dimp   (branchList(),   "DIMP",     CalCoeffDimpDefault,   aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDimpHwAccess),
  rload  (branchList(),   "RLOAD",    CalCoeffRloadDefault,  aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelRloadHwAccess),
  cmph   (branchList(),   "CMPH",     CalCoeffCmpDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelCmpHHwAccess),
  cmpl   (branchList(),   "CMPL",     CalCoeffCmpDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelCmpLHwAccess),
  dacctl (branchList(),   "DACCTL",   CalCoeffDACDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, levelDacHwAccess)
#else
  dvhhv  (branchList(), "DVHHV",  CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  dvhhs  (branchList(), "DVHHS",  CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  dvlhv  (branchList(), "DVLHV",  CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  dvlhs  (branchList(), "DVLHS",  CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  vtthv  (branchList(), "VTTHV",  CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  vtths  (branchList(), "VTTHS",  CalCoeffDrvDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  prerout(branchList(), "PREROUT",CalCoeffPreRoutDefault,aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  dimp   (branchList(), "DIMP",   CalCoeffDimpDefault,   aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  rload  (branchList(), "RLOAD",  CalCoeffRloadDefault,  aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  cmph   (branchList(), "CMPH",   CalCoeffCmpDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  cmpl   (branchList(), "CMPL",   CalCoeffCmpDefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess),
  dacctl (branchList(), "DACCTL", CalCoeffDACdefault,    aFmtPerPin, MAX_CHANNELS_PER_BOARD, noHwAccess)
#endif
{
}
