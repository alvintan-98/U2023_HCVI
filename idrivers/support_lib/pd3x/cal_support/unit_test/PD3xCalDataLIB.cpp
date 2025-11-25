////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Cohu Inc.   2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//      Unit test for testing PD3x CalData loading.
//
//
////////////////////////////////////////////////////////////////////////////////

#include "RunTimeData.hxx"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"   // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "unit_test/LtxUtso.h"
#include "dev/UnisonDriver.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h" // registers
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/cal_support/SPIutil.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include <set>

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

#undef GENERATE_CAL_FILE
//#define GENERATE_CAL_FILE

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

    bool isDebug() {
        static bool debug = !!::getenv("CAL_DATA_HW_DEBUG");
        return debug;
    }

    //----------------------------------------------------------------------------
    class TestMsg {
        public:
            TestMsg(std::string msg) : _msg(msg) {
                std::cout << "-----------------------------" << std::endl;
                std::cout << "Entering TEST(" << _msg << ")" << std::endl;
            }

            ~TestMsg() {
                std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
            }
        private:
            const std::string  _msg;
    };

    //----------------------------------------------------------------------------
    // bool IsDebug() {
    //     static bool debug = !!::getenv("DIGITAL_DEBUG");
    //     return debug;
    // }

    // //----------------------------------------------------------------------------
    // bool IsSim() {
    //     static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    //     return isSim;
    // }

    //----------------------------------------------------------------------------
    // bool IsEUT()
    // {
    //     static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    //     return eut;
    // }

    //----------------------------------------------------------------------------
    // bool IsHUT()
    // {
    //     static bool hut(UTL::SYS.GetProgramFileName().Length() != 0);
    //     return hut;
    // }

    //----------------------------------------------------------------------------
    // void Breakpoint (const char* BPName)
    // {
    //     if (RunTime.BreakpointActive(BPName)) {
    //         StringS UserStr = "At Breakpoint: ";
    //         UserStr += BPName;
    //         RunTime.Breakpoint(BPName, UserStr);
    //     }
    // }

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    double const maxPmuCalRegIntCoeff =   32767;
    double const minPmuCalRegIntCoeff =  -32768;
    double const maxPmuCalRegIntGain =    65535;
    double const maxAdcCalRegIntCoeff =  262143;
    double const minAdcCalRegIntCoeff = -262144;
    double const maxAdcCalRegIntGain =   524287;

    // Convert floating-point coefficients to interger.
    // Clamps the result based on the min and max values passed as args
    // and return resulting interger.
    int convertFpToIntCoeffs(double fpCoeff, double clsb, int minIntVal, int maxIntVal)
    {
        int result(0);
        int intCoeff(0);

        intCoeff = lround(fpCoeff / clsb);
        
        if (intCoeff < minIntVal)
            result = minIntVal;
        else if (intCoeff > maxIntVal)
            result = maxIntVal;
        else
            result = intCoeff;

        return result;
    }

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
    double getAdcFullScale(int rail, int mIdx, int rangeIdx)
    {
        double fs = 0.0;
        if (mIdx == 0) {
            // MV, see PD3x func spec, register ADC_CAL.
            if (rail == 0) {
                if (rangeIdx == 0)
                    fs = 25.0;
                else if (rangeIdx == 1)
                    fs = 6.25;
            }
            else if (rail == 1) {
                if (rangeIdx == 0)
                    fs = 27.0;
                else if (rangeIdx == 1)
                    fs = 25.0;
            }
        }
        else if (mIdx == 1) {  // MI
            // Full-scale current value is independent of rail
            // Ranges are 4uA, 40uA, 400uA or 4mA
            if ((rangeIdx >= 0) && (rangeIdx <= 3))
                fs = (pow(10.0, rangeIdx) * 4e-6);
        }

        return fs;
    }

#if 0
    // Return the full-scale voltage or current for the specified range.
    // Args:
    //    mIdx     - 0 = FV, 1 = Vref, etc.
    //    rangeIdx - 0 or 1 (low or high rail select)
    // Return:
    //    minVal   - min value for range
    //    maxVal   - max value for range
    void getPmuFullScale(int mIdx, unsigned rangeIdx,
        double &minVal, double &maxVal)
    {
        double const fvMinval[] = {-12.5, -2};
        double const fvMaxval[] = { 12.5, 25};
        minVal = 0.0;
        maxVal = 0.0;
        if (rangeIdx > 1) {
            return;   // unsupported range
        }

        switch (mIdx) {
        case 0:  // FV
        case 1:  // Vref
            minVal = fvMinval[rangeIdx];
            maxVal = fvMaxval[rangeIdx];
            break;
        default:
            cout << "Warning:  unhandled case in " << __FILE__ << " line " << __LINE__ << endl;
            break;
        }
        return;
    }
#endif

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
    ADC_CAL_CALDAT_LSB_arr[0] * 2.0,    // MV0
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

}; // namespace

TEST(InitializeAdapterBoard)
{
    TestMsg tm("InitializeAdapterBoard");
    bool ABDone(false);
    StringS ABS("dual_site_lb");

    const Core::Resource allPD3xRsrc(PHX_PD3x::UTL_PHX_HWTYPE_PD3x);
    int numOfPD3xSlots(0);
    for (Core::SlotRsrcIter slotItr(allPD3xRsrc); !slotItr.atEnd(); ++slotItr) {
        ++numOfPD3xSlots;
    }

    Adapterboard AB(ABS);
    if (AB.Valid()) {
        BaseSymbol *symb = TR_FindSymbol((const char *)ABS);
        if (symb != NULL) {
            EV_CURTP -> SetActiveLoadboard(symb);
            std::cout << "Setting Adapterboard to " << ABS << std::endl;
            ABDone = true;
        }
    }

    CHECK(ABDone == true);
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
    TestMsg tm("ExtendedValidation");
    PinML pins("AllPins");
    StringS pinName = pins[0].GetName();
    char const IUname[] = "";
    char const drivername[] = "vi";
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
    UTL_AddValidationTypes((const char *)pinName, &hwType, 1);
    dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);

}

// Make sure that a cal data object can be instantiated for each PD3x board
// slot.
TEST(GetReference)
{
    TestMsg tm("GetReference");   // __func__ will not work here
    PinML pins("AllPins");

    utl_IPinML iPins(UTL_GetInternalPinML(pins));
    iPins.DisableInvalidPins();
    Core::HWContext hwc;
    Core::Resource rsrc("PD3x");
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        Core::ResourceItem const & firstRsrcItem(sItr->getFirstResourceItem());
        int const slotId(sItr->getSlotId());

        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*sItr);
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
        CHECK(instr != 0);
        if (instr) {
#ifdef GENERATE_CAL_FILE
            // Un-comment this block to generate an example cal file.
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(),
                Core::InstrCal::FIELD_CAL, true /*isForceReload*/));
            calData.save();
         cout << "Save caldata for slot " << slotId << endl;   // delete this
#else
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(),
                Core::InstrCal::READONLY_CAL, true /*isForceReload*/));
#endif
            cout << "Obtained caldata reference for slot " << slotId << endl;
        }
    }

}

TEST(CompareAdcDataWithHw)
{
    TestMsg tm("CompareAdcDataWithHw");
    PinML pins("AllPins");

    utl_IPinML iPins(UTL_GetInternalPinML(pins));
    iPins.DisableInvalidPins();
    Core::HWContext hwc;
    Core::Resource rsrc("PD3x");
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        Core::ResourceItem const & firstRsrcItem(sItr->getFirstResourceItem());
        int const slotId(sItr->getSlotId());


        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*sItr);
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
        PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));


        for (Core::RsrcItemIter itr(*sItr); !itr.atEnd(); ++itr) {
            int const chanId(itr.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *itr);
            reg.setResource(hwc.getResource());

            // MV, MI, and CMRR
            for (int rail(0); rail < 2; ++rail) {
                for (int mIdx(0); mIdx < 3; ++mIdx) {

                    const char * calNames[] = {"MV", "MI", "CMRR"};
                    const char * mCalName = calNames[mIdx];
                    // Offsets into ADC_CAL hydrant
                    int const offsets[] = {0, 8, 24};
                    int const mCalDataOffset = offsets[mIdx];
                    int const railOffset = 28;
                    int numMvRanges(0);
                    double fullScale(0);  // FS range of measurement, e.g. -2 to +25 = fullScale 27V
                    if (rail == 0) {
                        numMvRanges = PHX_PD3x::ADC_VRANGE_MAX_RAIL0;
                    }
                    else {
                        numMvRanges = PHX_PD3x::ADC_VRANGE_MAX_RAIL1;
                    }
                    int const numRanges = (mIdx == 0) ? numMvRanges : PHX_PD3x::MI_RANGE_MAX ;
                    int numCoeff  = Core::InstrCal::COEFF_MAX;
                    if (mIdx == 2)
                        numCoeff = 1;   // CMRR has only 1 coeff
                    int lsbOffset = 0;
                    // Where to find LSB values in the array
                    switch (mIdx) {
                        case 0:  // MV LSBs
                            lsbOffset = 0; break;
                        case 1:  // MI
                            lsbOffset = 2; break;
                        case 2:  // MI CMRR
                            lsbOffset = 6; break;
                    };
                    for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {

                        double fullScale = getAdcFullScale(rail, mIdx, rangeIdx);
                        // 0-3 for C0,C1,C2,C3
                        unsigned int regValue((rangeIdx * numCoeff + mCalDataOffset) + (rail * railOffset));
                        reg.write(ADC_CAL_P, regValue); // auto-increment
                        Cosmos::ConstArrayOfDouble mCoeff;
                        if (rail == 0) {
                            switch (mIdx) {
                                case 0:
                                    mCoeff = calData.adc.mvRail0.getElement()[rangeIdx][chanId].getDArray(); break;
                                case 1:
                                    mCoeff = calData.adc.miRail0.getElement()[rangeIdx][chanId].getDArray(); break;
                                case 2:
                                    mCoeff = calData.adc.miCmrrRail0.getElement()[rangeIdx][chanId].getDArray(); break;
                            }
                        }
                        else {  // rail1
                            switch (mIdx) {
                                case 0:
                                    mCoeff = calData.adc.mvRail1.getElement()[rangeIdx][chanId].getDArray(); break;
                                case 1:
                                    mCoeff = calData.adc.miRail1.getElement()[rangeIdx][chanId].getDArray(); break;
                                case 2:
                                    mCoeff = calData.adc.miCmrrRail1.getElement()[rangeIdx][chanId].getDArray(); break;
                            }
                        }
                        // Get LSB 0 and 1 (offset, gain) from the bit charts.
                        // Calculate LSB 2 and 3 relative to LSB 0.
                        double ADC_CAL_LSB [4] = {0,0,0,0};
                        ADC_CAL_LSB[0] = local_ADC_CAL_CALDAT_LSB_arr[(rail*10) + rangeIdx + lsbOffset];
                        ADC_CAL_LSB[1] = 1.0 / (pow(2.0, 18));
                        ADC_CAL_LSB[2] = 1.0 / (pow(2.0,36) * ADC_CAL_LSB[0]);
                        ADC_CAL_LSB[3] = 1.0 / (pow(2.0,54) * (ADC_CAL_LSB[0] * ADC_CAL_LSB[0]));
                        for (int idx(0); idx < numCoeff; ++idx) {
                            unsigned int const hwValue(reg.read(ADC_CAL) & ADC_CAL_CALDAT);
                            double const coeff(mCoeff[idx]);
                            unsigned int value(0);
                            if (idx == 1) { // for C1 or gain, it is an unsigned number
                                value = static_cast<unsigned>(lround(coeff / ADC_CAL_LSB[idx]));
                                // handle overflow
                                if (value > ADC_CAL_CALDAT)
                                    value = ADC_CAL_CALDAT;
                                value &= ADC_CAL_CALDAT;
                            } else { // for C0, C2, C3, it is a 2s-comp number
                                double adjCoeff(coeff);
                                value = convertTwosComplement(adjCoeff, ADC_CAL_LSB[idx], ADC_CAL_CALDAT);
                            }
                            if (isDebug()) {
                                cout.precision(5);
                                cout << mCalName
                                    << ": slot=" << slotId
                                    << ", chanId=" << chanId
                                    << ", rail=" << rail
                                    << ", " << mCalName
                                    << ", rangeIdx=" << rangeIdx
                                    << ", C" << idx
                                    << setw(6)
                                    << ", coeff=" << coeff
                                    << hex
                                    << ", swValue=0x" << value
                                    << ", hwValue=0x" << hwValue
                                    << dec << endl;
                            }
                            CHECK_EQUAL(value, hwValue);
                        } // for idx
                    }  // for rangeIdx
                }  // for mIdx
            }  // for rail
        }  // RsrcItemItr


    }
}

#if 0
TEST(ProductId)
{
// This is a sanity check for SPI read/write.  It will eventually go away.
    using namespace LTXC::PD3x;
    TestMsg tm("ProductId");
    PinML pins("AllPins");

    utl_IPinML iPins(UTL_GetInternalPinML(pins));

    iPins.DisableInvalidPins();
    Core::HWContext hwc;
    Core::Resource allRsrc("PD3x");
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    rsrc &= allRsrc;

    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        Core::ResourceItem const & firstRsrcItem(sItr->getFirstResourceItem());
        int const slotId(sItr->getSlotId());

        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*sItr);
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
        PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));

        utl_IPinML slotPins(iPins);
        slotPins.FilterToTesterBusRsrc(*sItr);
        utl_IPinMLIter iPinIter = slotPins.Begin();
        for ( ; !iPinIter.End(); ++iPinIter)
        {
            Core::Resource ritem((*iPinIter).GetTesterBusResourceItem());
            int chanId(ritem.getInstrRelativeId());

            if ((chanId % 8) != 0)
                continue;   // Master DAC is 1 per 8 channels
            chanId = chanId / 8;
            Core::HWContext::ResourcePusher pushit(hwc, ritem);
            reg.setResource(ritem);

            // TODO:  Test rails 0 and 1, and change compliance mode to force
            // re-load of the master dac cal values.
            //for (int rail(0); rail < 1; ++rail)
            int rail=0;
            {
                const char * mCalName = "MasterDac";
                int const numRanges = PHX_PD3x::VRANGE_MAX;
                int const numCoeff  = 5;

                // Use product ID code to verify that SPI read is working properly.
                unsigned idCmd = PHX_PD3x::SPIutil::buildPmuCmd(0/*read*/, 0/*parallel*/,
                    1/*regBit*/, 1/*central*/, 0/*channel*/, 3/*dacFunc*/,
                    0x1F/*rsrcAddr*/);
                unsigned prodId = (PHX_PD3x::SPIutil::setPmuCmdRead(ritem, idCmd, 0x0C00)) >> 4;
                cout << " Slot " << slotId << " Rsrc " << (ritem) ;
                cout << " product ID = 0x" << hex << prodId << dec << endl;
                CHECK_EQUAL(0x0C0, prodId);

            }  // for rail
        }  // iPinIter
    }  // SlotRsrcIter
}
#endif

#if 1
TEST(CompareMasterDacDataWithHw)
{
    using namespace LTXC::PD3x;
    PinML pins("AllPins");
    RuntimeManager &runtimeManager(RuntimeManager::Reference());

    utl_IPinML iPins(UTL_GetInternalPinML(pins));
    std::string title;
    for (int rail=0; rail<2; ++rail) {
        // Log the title before changing compliance mode -- there may be messages that come from
        // the runtime manager.
        if (rail == 0) {
            title = "CompareMasterDacDataWithHw - compliance mode 12.5V";
        }
        else  {
            title = "CompareMasterDacDataWithHw - compliance mode 25V";
        }
        TestMsg tm(title);
        if (rail == 0) {
            runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V);
        }
        else  {
            runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_25V);
        }

        iPins.DisableInvalidPins();
        Core::HWContext hwc;
        Core::Resource allRsrc("PD3x");
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        rsrc &= allRsrc;

        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            int const slotId(sItr->getSlotId());

            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*sItr);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));

            for (utl_IPinMLIter iPinIter = iPins.Begin(); !iPinIter.End(); ++iPinIter) {
                Core::Resource ritem((*iPinIter).GetTesterBusResourceItem());
                int chanId(ritem.getInstrRelativeId());
                if ((chanId % 8) != 0)
                    continue;   // Master DAC is 1 per 8 channels
                chanId = chanId / 8;
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(ritem);

                {
                    using namespace PHX_PD3x;  // for SPIutil
                    const char * mCalName = "MasterDac";
                    int const numRanges = PHX_PD3x::VRANGE_MAX;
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
                    unsigned spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                        PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
                        0/*channel*/, 0/*dacFunc*/, 5/*rsrcAddr*/);
                    unsigned data5 = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
                        (Coeff3Lsb[3] << 7 | Coeff3Lsb[4]) /*simval*/);
                    spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                        PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
                        0/*channel*/, 0/*dacFunc*/, 6/*rsrcAddr*/);
                    unsigned data6 = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
                        (Coeff3Lsb[0] << 9 | Coeff3Lsb[1] << 5 | Coeff3Lsb[2] << 0));
#if 0
                    cout << "data5 = 0x" << hex << data5 << dec << endl;
                    cout << "data6 = 0x" << hex << data6 << dec << endl;
#endif

                    // Unpack data from PEIC.  Hardware values are 2s-comp
                    // signed integers.  Refer to Triton / Mt Evans data
                    // sheet, central registers table.
                    int hwValue[5] = {0,0,0,0,0};
                    hwValue[0] = (data6 & 0x0600) >> 9;
                    hwValue[1] = (data6 & 0x00E0) >> 5;
                    hwValue[2] = (data6 & 0x000F) >> 0;
                    hwValue[3] = (data5 & 0x0F80) >> 7;
                    hwValue[4] = (data5 & 0x003F) >> 0;
                    // 
                    for (int idx(0); idx < numCoeff; ++idx) {
                        // If it's a negative number (in sign-mag format), convert
                        // to a positive sign-mag number, and then convert to a
                        // negative number in 2s-comp format.  See tables 32-36 of
                        // the PEIC data sheet.
                        if (hwValue[idx] & signBits[idx]) {
                            hwValue[idx] = hwValue[idx] ^ signBits[idx];  // clear sign bit
                            hwValue[idx] *= -1;
                        }
                    }

                    for (int idx(0); idx < numCoeff; ++idx) {
                        if (isDebug())
                        {
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId%8=" << chanId
                                << ", rail=" << rail
                                << ", " << mCalName
                                << ", C" << idx
                                << ", calValue=" << iCoeff[idx]
                                << ", Coeff3Lsb=" << Coeff3Lsb[idx]
                                << ", hwValue=" << hwValue[idx]
                                << dec << endl;
                        }
                        if (iCoeff[idx] >= 0)
                            CHECK_EQUAL(Coeff3Lsb[idx], hwValue[idx]);
                        else
                            CHECK_EQUAL(-1 * (Coeff3Lsb[idx] ^ signBits[idx]), hwValue[idx]);
                    } // for idx
                }
            }  // RsrcItemIter MasterDac

            for (utl_IPinMLIter iPinIter = iPins.Begin(); !iPinIter.End(); ++iPinIter) {
                Core::Resource ritem((*iPinIter).GetTesterBusResourceItem());
                int chanId(ritem.getInstrRelativeId());
                if ((chanId % 8) != 0)
                    continue;   // Master DAC is 1 per 8 channels
                chanId = chanId / 8;
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(ritem);

                {
                    using namespace PHX_PD3x;  // for SPIutil
                    const char * mCalName = "MasterDacLUT";
                    int const numRanges = PHX_PD3x::VRANGE_MAX;
                    int const numCoeff  = 2048;

                    // Read from cal data struct
                    Cosmos::ArrayOfInt iCoeff(numCoeff);
                    iCoeff = calData.dac.masterDacLUT.getElement()[rail][chanId].getIArray();

                    for (int idx(0); idx < numCoeff; idx+=0x10) {

                        unsigned int setAddr = PE_MSTR_DAC_LOOKUP_P_ADR_WE | (idx << PE_MSTR_DAC_LOOKUP_P_ADR_OFFSET);
                        reg.write(PE_MSTR_DAC_LOOKUP_P, setAddr);//auto-increment

                        unsigned int const value(reg.read(PE_MSTR_DAC_LOOKUP) & PE_MSTR_DAC_LOOKUP_VAL);

                        if (isDebug())
                        {
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId%8=" << chanId
                                << ", rail=" << rail
                                << ", " << mCalName
                                << ", C" << idx << hex
                                << ", calValue=" << iCoeff[idx]
                                << ", hwValue=" << value
                                << dec << endl;
                        }

                        CHECK_EQUAL(iCoeff[idx], value);

                    }
                }
            }  // RsrcItemIter MasterDacLUT

            for (utl_IPinMLIter iPinIter = iPins.Begin(); !iPinIter.End(); ++iPinIter) {
                Core::Resource ritem((*iPinIter).GetTesterBusResourceItem());
                int chanId(ritem.getInstrRelativeId());
                if ((chanId % 8) != 0)
                    continue;   // Master DAC is 1 per 8 channels
                chanId = chanId / 8;
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(ritem);

                {
                    using namespace PHX_PD3x;  // for SPIutil
                    const char * mCalName = "MasterDacLSB";
                    int const numRanges = PHX_PD3x::VRANGE_MAX;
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
                    unsigned spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                        PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
                        0/*channel*/, 0/*dacFunc*/, 3/*rsrcAddr*/);
                    unsigned dataPN = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
                        ((swValue[MDAC_LSB_DAC_N] << 8) | swValue[MDAC_LSB_DAC_P]) /*simval*/);
#if 0
                    cout << "dataPN = 0x" << hex << dataPN << dec << endl;
#endif

                    // Unpack data from PEIC.  Hardware values are 2s-comp
                    // signed integers.  Refer to Triton / Mt Evans data
                    // sheet, central registers table.
                    int hwValue[numCoeff] = {0,0};
                    hwValue[MDAC_LSB_DAC_N] = (dataPN >> 8) & hwBitMask;
                    hwValue[MDAC_LSB_DAC_P] = (dataPN >> 0) & hwBitMask;

                    for (int idx(0); idx < numCoeff; ++idx) {
                        if (isDebug())
                        {
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId%8=" << chanId
                                << ", rail=" << rail
                                << ", " << mCalName
                                << ", C" << idx
                                << ", calValue=" << iCoeff[idx]
                                << ", swValue=" << swValue[idx]
                                << ", hwValue=" << hwValue[idx]
                                << dec << endl;
                        }
                        CHECK_EQUAL(swValue[idx], hwValue[idx]);
                    } // for idx
                }
            }  // RsrcItemIter

        }  // SlotRsrcIter
    }  // compliance mode
}
#endif

#if 1
TEST(CompareChannelDacsWithHw)
{
    using namespace LTXC::PD3x;
    PinML pins("AllPins");
    RuntimeManager &runtimeManager(RuntimeManager::Reference());

    utl_IPinML iPins(UTL_GetInternalPinML(pins));
    for (int rail=0; rail<2; ++rail)
    {
        std::string title;
        // Log the title before changing compliance mode -- there may be messages that come from
        // the runtime manager.
        if (rail == 0) {
            title = "CompareChannelDacsWithHw - compliance mode 12.5V";
        }
        else  {
            title = "CompareChannelDacsWithHw - compliance mode 25V";
        }
        TestMsg tm(title);
        if (rail == 0) {
            runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V);
        }
        else  {
            runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_25V);
        }

        iPins.DisableInvalidPins();
        Core::HWContext hwc;
        Core::Resource allRsrc("PD3x");
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        rsrc &= allRsrc;

        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            int const slotId(sItr->getSlotId());

            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*sItr);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));

            utl_IPinMLIter iPinIter = iPins.Begin();
            for ( ; !iPinIter.End(); ++iPinIter) {
                Core::Resource ritem((*iPinIter).GetTesterBusResourceItem());
                int chanId(ritem.getInstrRelativeId());
                int peicChan = chanId % 8;
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(ritem);


                std::vector<std::string> calNames = {"ChanDacFv0", "ChanDacFv1",
                    "ChanDacIol", "ChanDacIoh", "ChanDacVol", "ChanDacVoh"};
                int const numCalNames = calNames.size();
                // Address bits A0 - A4 for each of the above-named DACs.
                unsigned const dacRsrcAddr[] = {0, 1, 2, 3, 5, 4};

                // TODO:  Skip Vol and Voh until we have Mt Evans PEIC.
                //for (int mIdx=0; mIdx < numCalNames; ++mIdx)
                for (int mIdx=0; mIdx < numCalNames-2; ++mIdx)
                {
                    using namespace PHX_PD3x;  // for SPIutil
                    std::string const & mCalName = calNames[mIdx];
                    int const numCoeff  = 2;

                    // Read from cal data struct
                    Cosmos::ArrayOfDouble dCoeff(numCoeff);
                    int iCoeff[numCoeff] = {0, 0};
                    int hwValue[numCoeff]  = {0, 0};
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
                        cout << "Warning: unhandled case in " << __FILE__ << " line " << __LINE__ << endl;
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
                    hwValue[0] = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd, iCoeff[0] /*simval*/);
                    spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                        PMU_SEQUENTIAL, PMU_RAM, PMU_PERPIN,
                        peicChan, 2/*dacFunc = gain*/, dacRsrcAddr[mIdx]);
                    hwValue[1] = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd, iCoeff[1] /*simval*/);
#if 0
                    cout << "hwValue[0] = 0x" << hex << hwValue[0] << dec << endl;
                    cout << "hwValue[1] = 0x" << hex << hwValue[1] << dec << endl;
#endif
                    for (int idx(0); idx < numCoeff; ++idx) {
                        if (isDebug())
                        {
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId=" << chanId
                                << ", rail=" << rail
                                << ", " << mCalName
                                << ", C" << idx
                                << ", calValue=" << dCoeff[idx]
                                << ", iCoeff=" << iCoeff[idx]
                                << ", hwValue=" << hwValue[idx]
                                << dec << endl;
                        }
                        CHECK_EQUAL(iCoeff[idx], hwValue[idx]);
                    } // for idx
                }  // for mIdx
            }  // iPinIter
        }  // SlotRsrcIter
    }  // compliance mode
}
#endif

#if 1
TEST(ComparePmuDataWithHw)
{
    TestMsg tm("ComparePmuDataWithHw");
    PinML pins("AllPins");

    utl_IPinML iPins(UTL_GetInternalPinML(pins));
    iPins.DisableInvalidPins();
    Core::HWContext hwc;
    Core::Resource rsrc("PD3x");
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slotId(sItr->getSlotId());

        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*sItr);
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
        PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));

        for (Core::RsrcItemIter itr(*sItr); !itr.atEnd(); ++itr) {
            Core::Resource const & ritem(itr->getFirstResourceItem());
            int const chanId(ritem.getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, ritem);
            reg.setResource(hwc.getResource());

            std::vector<std::string> calNames = {"FV", "Vref", "VclampHi", "VclampLo",
                "Isnk", "Isrc", "IClamp+", "Iclamp-", "Voh", "Vol", "IsnkSubRng", "IsrcSubRng", "IClamp+SubRng", "Iclamp-SubRng" };
            int const numCalNames = calNames.size();

            for (int mIdx(0); mIdx < numCalNames; ++mIdx)
            {
                std::string mCalName = calNames[mIdx];
                // Offsets into ADC_CAL hydrant
                // Offsets (as well as the names above) come from the func
                // spec.  See register PE_CAL.
                int const offsets[] = {0, 4, 8, 12, 20, 16, 24, 28, 32, 36, 60, 56, 64, 68};
                int const calDataOffset = offsets[mIdx];
                int const rangeOffset = PHX_PD3x::pmuCalRailModeOffset;
                int const numRanges = PHX_PD3x::VRANGE_MAX ;
                int numCoeff  = Core::InstrCal::COEFF_MAX;
                // Where to find LSB values in the array?  There is one
                // entry in the LSB array per measurement type.
                int lsbOffset = mIdx;
                for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {

                    //double fsMin=0.0, fsMax=0.0;
                    //getPmuFullScale(mIdx, rangeIdx, fsMin, fsMax);
                    // 0-3 for C0,C1,C2,C3
                    unsigned int regValue((calDataOffset) + (rangeIdx * rangeOffset));
                    Cosmos::ConstArrayOfDouble mCoeff;
                    bool voltage = true;
                    switch (mIdx) {
                    case 0:
                        mCoeff = calData.ppmu.fv.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 1:
                        mCoeff = calData.ppmu.vref.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 2:
                        mCoeff = calData.ppmu.vClampH.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 3:
                        mCoeff = calData.ppmu.vClampL.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 4:
                        mCoeff = calData.ppmu.fisnk.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 5:
                        mCoeff = calData.ppmu.fisrc.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 6:
                        mCoeff = calData.ppmu.iClampSrc.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 7:
                        mCoeff = calData.ppmu.iClampSnk.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 8:
                        mCoeff = calData.ppmu.voh.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 9:
                        mCoeff = calData.ppmu.vol.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 10:
                        mCoeff = calData.ppmu.fisnkSubRng.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 11:
                        mCoeff = calData.ppmu.fisrcSubRng.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 12:
                        mCoeff = calData.ppmu.iClampSrcSubRng.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 13:
                        mCoeff = calData.ppmu.iClampSnkSubRng.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    default:
                        cout << "Warning: unhandled case in " << __FILE__ << " line " << __LINE__ << endl;
                    }
                    // Get LSB 0 and 1 (offset, gain) from the bit charts.
                    // Calculate LSB 2 and 3 relative to LSB 0.
                    double PE_CAL_LSB [4] = {0,0,0,0};
                    PE_CAL_LSB[0] = local_PE_CAL_VAL_LSB_arr[(mIdx) +(rangeIdx*14)];
                    PE_CAL_LSB[1] = 1.0 / (pow(2.0, 15));
                    if (voltage) {
                        PE_CAL_LSB[2] = 1.0 / (pow(2.0, 31) * PE_CAL_LSB[0]);
                        PE_CAL_LSB[3] = 1.0 / (pow(2.0, 47) * (PE_CAL_LSB[0] * PE_CAL_LSB[0]));
                    }
                    else { // current
                        PE_CAL_LSB[0] = PE_CAL_VAL_LSB_arr[2]; // TODO: rewrite when FS is udpated to remove Triton
                        PE_CAL_LSB[2] = 1.0 / (pow(2.0, 30) * PE_CAL_LSB[0]);
                        PE_CAL_LSB[3] = 1.0 / (pow(2.0, 45) * (PE_CAL_LSB[0] * PE_CAL_LSB[0]));
                    }
                    reg.write(PE_CAL_P, regValue); // auto-increment
                    for (int idx(0); idx < numCoeff; ++idx) {
                        unsigned int const hwValue(reg.read(PE_CAL) & PE_CAL_VAL);
                        double const coeff(mCoeff[idx]);
                        unsigned int value(0);
                        if (idx == 1) { // for C1 or gain, it is an unsigned number
                            value = static_cast<unsigned>(lround(coeff / PE_CAL_LSB[idx]));
                            // handle overflow
                            if (value > maxPmuCalRegIntGain)
                                value = maxPmuCalRegIntGain;
                            value &= PE_CAL_VAL;
                        } else { // for C0, C2, C3, it is a 2s-comp number
                            double const adjCoeff(coeff);
                            value = convertFpToIntCoeffs(adjCoeff, PE_CAL_LSB[idx], minPmuCalRegIntCoeff, maxPmuCalRegIntCoeff);
                            value &= PE_CAL_VAL;
                        }
                        if (isDebug())
                        {
                            cout.precision(5);
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId=" << chanId
                                << ", PE_CAL regValue=" << regValue
                                << ", rangeIdx=" << rangeIdx
                                << ", C" << idx
                                << setw(6)
                                << ", coeff=" << coeff
                                << hex
                                << ", swValue=0x" << value
                                << ", hwValue=0x" << hwValue
                                << dec << endl;
                        }
                        CHECK_EQUAL(value, hwValue);

                    } // for idx
                } // for rangeIdx
            }  // for mIdx
        }  // RsrcItemItr
    }  // SlotRsrcIter
}
#endif
