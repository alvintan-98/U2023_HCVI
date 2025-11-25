#include <iomanip> // std::setw
#include <vector>
#include "cosmos/cap/area/CapArea.h" // to debug with cap area access
#include "config/phx_vi100/VI100Globals.h"
#include "support_lib/vi100/vi100UnitTestDebug.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100BasicTable.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include <chrono>



#define VI100_CAL_DATA_INITIALIZATION_TEST          1
#define VI100_CAL_DATA_NEGATIVE_TEST                1
#define VI100_CAL_DATA_LOAD_DEFAULT_CAL_TEST        1
#define VI100_CAL_DATA_WRITE_TO_HW_TEST             1
#define VI100_CAL_DATA_DUMP_CAL_TEST                1
#define VI100_CAL_DATA_RESISTOR_TEST                1
#define VI100_CAL_DATA_METER_TYPE_TEST              1
#define VI100_CAL_DATA_TEMPERATURE_TEST             1
#define VI100_CONFIG_SUPPORT_TEST                   1
#define VI100_BASIC_TABLE_INFO_TEST                 1
#define VI100_CAL_DATA_FOCUS_CAL_TEST               1

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// ---------------------------------------------------------------------------

namespace {

    double const VI100C4CalCoeffDefault[Core::InstrCal::COEFF_MAX] = { 0.0, 1.0, 0.0, 0.0 };
    Cosmos::ConstArrayOfDouble const C4CalCoeffDefault(VI100C4CalCoeffDefault, Core::InstrCal::COEFF_MAX, false);
    double const VI100CmrrCalCoeffDefault[1] = { 0.0 };
    Cosmos::ConstArrayOfDouble const CmrrCalCoeffDefault(VI100CmrrCalCoeffDefault, 1, false);
    double const VI100RailDefault [Core::InstrCal::COEFF_GO_MAX] = {0.0, 1.0};
    Cosmos::ConstArrayOfDouble const RailDefault(VI100RailDefault, Core::InstrCal::COEFF_GO_MAX, false);
    //double const COEFF_CAL_VAL_LSB_arr[] = { 16.0e-6, 16.0e-6, 16.0e-6, 16.0e-6 };
    double const ResistorDefault[MAX_RES] = { 1000000.0, 100000.0, 10000.0, 1000.0, 100.0, 10.0, 1.0, 0.5 };
    double const MeterTypeDefault = 0;
    double const TemperatureDefault[1] = { 25.0 };
    
    double computePerChanPerRangeValue(int chan, int range, double chanWeight, double rangeWeight)
    {
        double value = (chan * chanWeight) + (range * rangeWeight);
        return value;
    }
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
    double c1Lsb = 1 / pow(2, 17);
    double const c1LsbClamps = 1 / pow(2, 13);// 2^13 = 8192
    double const m2P5VLsb = DIG_MV_DATA_DATA_LSB_arr[1]/4;
    double const m25VLsb = DIG_MV_DATA_DATA_LSB_arr[4]/4;

    LTXC::Core::Resource GetAllVi100Rsrc()
    {
        LTXC::Core::Resource vi100Rsrc(UTL_PHX_BOARD_NAME_VI100_16);
        vi100Rsrc |= LTXC::Core::Resource(UTL_PHX_BOARD_NAME_VI100_32);
        return vi100Rsrc;
    }

    //==========================================
    //This is a special trick to access the private member of a class.
    //  1. Access checking rules do not apply to names used to specify template explicit instantiation. (standard 14.7.2/12)
    //  2. Friend name injection 
    template <void (VI100_SUP_LIB::BasicTableInfo::* M)(const LTXC::Core::Resource&)>
    struct ProxyCallHelper {
        friend void BasicTableInitalize(VI100_SUP_LIB::BasicTableInfo& obj, const LTXC::Core::Resource& rsrcs) {
            (obj.*M)(rsrcs);
        }
    };
    template struct ProxyCallHelper<&VI100_SUP_LIB::BasicTableInfo::Initialize>; //explicit instantiation
    void BasicTableInitalize(VI100_SUP_LIB::BasicTableInfo&, const LTXC::Core::Resource&); //re-declare in global anonymous namespace.
    //==========================================

    class InstanceToResourceTable: public VI100_SUP_LIB::N_BasicTableDerivative::InstanceTable<Core::Resource> {
    protected:
        void InitElem(const utl_PinSRec& pinSRec) override {
            operator[](pinSRec.GetInstance()) = pinSRec.GetTesterBusResourceItem();
        }
    } instance2Resource;

    class RsrcItemToInstance: public VI100_SUP_LIB::N_BasicTableDerivative::RsrcNumTable<int> {
    protected:
        void InitElem(const Core::ResourceItem& rsrcItem) override {
            operator[](rsrcItem) = VI100_SUP_LIB::BasicTableInfo::GetInstance().fRI(rsrcItem.getRsrcNum());
        }
    } resource2Instance;

    class AbsChnToRsrcItemPtr: public VI100_SUP_LIB::N_BasicTableDerivative::AbsChnIdTable<const Core::ResourceItem *> {
    protected:
        void InitElem(const Core::ResourceItem& rsrcItem) override {
            if (operator[](rsrcItem) != initVal) return;
            operator[](rsrcItem) = &VI100_SUP_LIB::VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem);
        }
    } absChn2RsrcItemPtr;

    using SegUidToSegRsrc = VI100_SUP_LIB::N_BasicTableDerivative::SegUidTable<Core::Resource>;
    SegUidToSegRsrc segUid2SegRsrc;

    
} // namespace
    
/*#ifdef VI100_CAL_DATA_INITIALIZATION_TEST
TEST(calDataIntialization)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC
    PrintTestName();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("VI100");
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        int const slotId(sItr.getSlotId());
        Core::Register &reg(hwc.getRegister());
        if(slotId == 33)
                continue;
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) 
        {
            int const chan((rItr).getInstrRelativeId());
            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            reg.setResource(hwc.getResource());
            
            //FV
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FV_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx <= Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int const defaultvalue(0);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[0]))) & COEFF_CAL_VAL);
                    CHECK_EQUAL(value, defaultvalue);
                }
            }
            //MV
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MV_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4 + 24);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx <= Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int const defaultvalue(0);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[0]))) & COEFF_CAL_VAL);
                    CHECK_EQUAL(value, defaultvalue);
                }
            }
            //FI
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FI_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4 + 52);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx <= Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int const defaultvalue(0);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[0]))) & COEFF_CAL_VAL);
                    CHECK_EQUAL(value, defaultvalue);
                }
            }
            //FI Cmrr
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FICMRR_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx + 80);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                unsigned int const defaultvalue(0);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[0]))) & COEFF_CAL_VAL);
                CHECK_EQUAL(value, defaultvalue);
            }
            //MI
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MI_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4 + 88);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx <= Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int const defaultvalue(0);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[0]))) & COEFF_CAL_VAL);
                    CHECK_EQUAL(value, defaultvalue);
                }
            }
            //MI Cmrr
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MICMRR_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx + 120);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                unsigned int const defaultvalue(0);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[0]))) & COEFF_CAL_VAL);
                CHECK_EQUAL(value, defaultvalue);
            }
            //MVD
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_DIFFMV_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4 + 128);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx <= Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int const defaultvalue(0);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[0]))) & COEFF_CAL_VAL);
                    CHECK_EQUAL(value, defaultvalue);
                }
            }
            //MV Cmrr
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_DIFFMVCMRR_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx + 144);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                unsigned int const defaultvalue(0);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[0]))) & COEFF_CAL_VAL);
                CHECK_EQUAL(value, defaultvalue);
            }
        }
    }

    double expectValOff = 0;
    double expectValGn = 0;
}
#endif // VI100_CAL_DATA_INITIALIZATION_TEST*/

#ifdef VI100_CAL_DATA_NEGATIVE_TEST
TEST(NegativeTest)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("VI100");
    PrintTestName();
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

        std::cout << "    Case #1: IsValid Test" << std::endl;
        if(slot == 34)
            CHECK_EQUAL(false, calData.isValid()); // Should return false since the calfile for Slot 34 does not exist
        //else
        //    CHECK_EQUAL(true, calData.adc.isValid()); // Should return true since calfiles with valid Source data exist for Slots 6 and 7

        std::cout << "    Case #2: Read Only Mode Save Test" << std::endl;
        // Should throw an exception since trying to save while referencing READONLY_CAL
        CHECK_THROW(calData.save(), LTXC::Cosmos::RuntimeError);

        std::cout << "    Case #3: Factory Mode Test" << std::endl;
        //Should thow an exception since Factory Cal is "Disabled" for VI100
        CHECK_THROW(VI100CalData &calData1(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL)), LTXC::Cosmos::RuntimeError);
    }
}
#endif // VI100_CAL_DATA_NEGATIVE_TEST 

#ifdef VI100_CAL_DATA_LOAD_DEFAULT_CAL_TEST
TEST(LoadDefaultCal)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC
    PrintTestName();
    //using namespace LTXC::PHX_VI100::SEG1;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //Core::Resource rsrc("VI100");
    Core::Resource rsrc("Slot3.VI_1_A");
#if 0
    rsrc |= Core::Resource("Slot3.VI_2_A");
    rsrc |= Core::Resource("Slot3.VI_3_A");
    rsrc |= Core::Resource("Slot3.VI_4_A");
    rsrc |= Core::Resource("Slot3.VI_5_A");
    rsrc |= Core::Resource("Slot3.VI_6_A");
    rsrc |= Core::Resource("Slot3.VI_7_A");
    rsrc |= Core::Resource("Slot3.VI_8_A");
    rsrc |= Core::Resource("Slot33.VI_1_A");
    rsrc |= Core::Resource("Slot33.VI_2_A");
    rsrc |= Core::Resource("Slot33.VI_3_A");
    rsrc |= Core::Resource("Slot33.VI_4_A");
    rsrc |= Core::Resource("Slot33.VI_5_A");
    rsrc |= Core::Resource("Slot33.VI_6_A");
    rsrc |= Core::Resource("Slot33.VI_7_A");
    rsrc |= Core::Resource("Slot33.VI_8_A");
#endif


    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        calData.writeDefaultsToHw(hwc);
    }
    
    //using namespace LTXC::PHX_VI100::SEG1::VIC
    //PrintTestName();
    //Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //Core::Resource rsrc("VI100");
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        int const slotId(sItr.getSlotId());
        Core::Register &reg(hwc.getRegister());
        if(slotId == 33)
                continue;
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) 
        {
            int const chan((rItr).getInstrRelativeId());
            //Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            //reg.setResource(hwc.getResource());
            reg.setResource(*rItr);
#if 0
            unsigned int regValue(0);
            reg.write(COEFF_CAL_P, regValue);
            for(int addr = 0; addr < 203; ++ addr)
            {
                int value = reg.read(COEFF_CAL);
                std::cout << "addr:" << std::dec << addr << std::hex << "value:0x" << value << std::endl;
            }
#endif
            //FV
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FV_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4 + 0);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    //reg.write(COEFF_CAL_P, regValue);
                    //reg.write(COEFF_CAL, idx);
                    //reg.write(COEFF_CAL_P, regValue);
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1Lsb))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], COEFF_CAL_CALDAT)) + 2;//C0 is needed to add 2. 
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }
                    //std::cout << "FV slotId:" << slotId << "chan:" << chan << "rangeIdx:" << rangeIdx << "idx:" << idx;
                    //std::cout << "Value:" << value << "default:" << defaultvalue << std::endl;
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //MV
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MV_RANGES; ++rangeIdx)
            {
                unsigned int regValue((rangeIdx * 4) + 24);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1Lsb))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx], COEFF_CAL_CALDAT)) + 2;//C0 is needed to add 2. 
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }
                    //std::cout << "MV slotId:" << slotId << "chan:" << chan << "rangeIdx:" << rangeIdx << "idx:" << idx;
                    //std::cout << "Value:" << value << "default:" << defaultvalue << std::endl;
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //FI
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FI_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4 + 52);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1Lsb))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx], COEFF_CAL_CALDAT)) + 2;//C0 is needed to add 2. 
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }
                    //std::cout << "FI slotId:" << slotId << "chan:" << chan << "rangeIdx:" << rangeIdx;
                    //std::cout << "rangeIdx" << rangeIdx << "Value:" << value << "default:" << defaultvalue << std::endl;
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //FI Cmrr L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FICMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx] / (m2P5VLsb * pow(2, 19));
                unsigned int regValue(rangeIdx + 80);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                //unsigned int const defaultvalue((static_cast<unsigned int const>(round(VI100CmrrCalCoeffDefault[0] / COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]))) & COEFF_CAL_CALDAT);
                unsigned int const defaultvalue(convertTwosComplement(VI100CmrrCalCoeffDefault[0], cmrrLsb, COEFF_CAL_CALDAT));
                //std::cout << "slotId:" << slotId << "chan:" << chan << "rangeIdx:" << rangeIdx;
                //std::cout << "Value:" << value << "default:" << defaultvalue << std::endl;
                CHECK_EQUAL(defaultvalue, value);
            }
            //FI Cmrr H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FICMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx] / (m25VLsb * pow(2, 19));
                unsigned int regValue(rangeIdx + 88);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                //unsigned int const defaultvalue((static_cast<unsigned int const>(round(VI100CmrrCalCoeffDefault[0] / COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]))) & COEFF_CAL_CALDAT);
                unsigned int const defaultvalue(convertTwosComplement(VI100CmrrCalCoeffDefault[0], cmrrLsb, COEFF_CAL_CALDAT));
                //std::cout << "slotId:" << slotId << "chan:" << chan << "rangeIdx:" << rangeIdx;
                //std::cout << "Value:" << value << "default:" << defaultvalue << std::endl;
                CHECK_EQUAL(defaultvalue, value);
            }
            //MI
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MI_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4 + 96);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1Lsb))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx], COEFF_CAL_CALDAT)) + 2;//C0 is needed to add 2. 
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //MI Cmrr L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MICMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx] / (m2P5VLsb * pow(2, 19));
                unsigned int regValue(rangeIdx + 128);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                //unsigned int const defaultvalue((static_cast<unsigned int const>(round(VI100CmrrCalCoeffDefault[0] / COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx]))) & COEFF_CAL_CALDAT);
                unsigned int const defaultvalue(convertTwosComplement(VI100CmrrCalCoeffDefault[0], cmrrLsb, COEFF_CAL_CALDAT));
                CHECK_EQUAL(defaultvalue, value);
            }
            //MI Cmrr H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MICMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx] / (m25VLsb * pow(2, 19));
                unsigned int regValue(rangeIdx + 136);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                //unsigned int const defaultvalue((static_cast<unsigned int const>(round(VI100CmrrCalCoeffDefault[0] / COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx]))) & COEFF_CAL_CALDAT);
                unsigned int const defaultvalue(convertTwosComplement(VI100CmrrCalCoeffDefault[0], cmrrLsb, COEFF_CAL_CALDAT));
                CHECK_EQUAL(defaultvalue, value);
            }
            //MVD
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_DIFFMV_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 4 + 144);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1Lsb))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx], COEFF_CAL_CALDAT));
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //MVD Cmrr L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_DIFFMVCMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx] / (m2P5VLsb * pow(2, 17));
                unsigned int regValue(rangeIdx + 160);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                //unsigned int const defaultvalue((static_cast<unsigned int const>(round(VI100CmrrCalCoeffDefault[0] / COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx]))) & COEFF_CAL_CALDAT);
                unsigned int const defaultvalue(convertTwosComplement(VI100CmrrCalCoeffDefault[0], cmrrLsb, COEFF_CAL_CALDAT));
                CHECK_EQUAL(defaultvalue, value);
            }
            //MVD Cmrr H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_DIFFMVCMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx] / (m25VLsb * pow(2, 17));
                unsigned int regValue(rangeIdx + 168);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                //unsigned int const defaultvalue((static_cast<unsigned int const>(round(VI100CmrrCalCoeffDefault[0] / COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx]))) & COEFF_CAL_CALDAT);
                unsigned int const defaultvalue(convertTwosComplement(VI100CmrrCalCoeffDefault[0], cmrrLsb, COEFF_CAL_CALDAT));
                CHECK_EQUAL(defaultvalue, value);
            }
            //VClamp H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_VCLAMP_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx + 172);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1LsbClamps))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx]))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    /*else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx], COEFF_CAL_CALDAT));
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }*/
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //VClamp L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_VCLAMP_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx + 174);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1LsbClamps))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx]))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    /*else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx], COEFF_CAL_CALDAT));
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }*/
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //IClamp SRC
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_ICLAMP_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 2 + 176);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1LsbClamps))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx]))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    /*else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx], COEFF_CAL_CALDAT));
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }*/
                    //std::cout << "Value:" << value << "default:" << defaultvalue << std::endl;
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //IClamp SNK
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_ICLAMP_RANGES; ++rangeIdx)
            {
                unsigned int regValue(rangeIdx * 2 + 192);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / c1LsbClamps))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    else {
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx]))));
                        if(defaultvalue > COEFF_CAL_CALDAT)
                            defaultvalue = COEFF_CAL_CALDAT;
                        defaultvalue &= COEFF_CAL_CALDAT;
                    }
                    /*else {
                        if(idx == 0)
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx], COEFF_CAL_CALDAT));
                        else
                            defaultvalue = (convertTwosComplement(VI100C4CalCoeffDefault[idx], pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx], idx-1), COEFF_CAL_CALDAT));
                    }*/
                    //std::cout << "Value:" << value << "default:" << defaultvalue << std::endl;
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //IClamp Cmrr L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_ICLAMPCMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx] / (m2P5VLsb * pow(2, 15));
                unsigned int regValue(rangeIdx + 208);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                //unsigned int const defaultvalue((static_cast<unsigned int const>(round(VI100CmrrCalCoeffDefault[0] / COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]))) & COEFF_CAL_CALDAT);
                unsigned int const defaultvalue(convertTwosComplement(VI100CmrrCalCoeffDefault[0], cmrrLsb, COEFF_CAL_CALDAT));
                //std::cout << "slotId:" << slotId << "chan:" << chan << "rangeIdx:" << rangeIdx;
                //std::cout << "Value:" << value << "default:" << defaultvalue << std::endl;
                CHECK_EQUAL(defaultvalue, value);
            }
            //IClamp Cmrr H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_ICLAMPCMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx] / (m25VLsb * pow(2, 15));
                unsigned int regValue(rangeIdx + 216);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                //unsigned int const defaultvalue((static_cast<unsigned int const>(round(VI100CmrrCalCoeffDefault[0] / COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]))) & COEFF_CAL_CALDAT);
                unsigned int const defaultvalue(convertTwosComplement(VI100CmrrCalCoeffDefault[0], cmrrLsb, COEFF_CAL_CALDAT));
                //std::cout << "slotId:" << slotId << "chan:" << chan << "rangeIdx:" << rangeIdx;
                //std::cout << "Value:" << value << "default:" << defaultvalue << std::endl;
                CHECK_EQUAL(defaultvalue, value);
            }
            //Rail Positive Gain & Offset
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_RAIL_RANGES; ++rangeIdx)
            {
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(RAIL_POS_COEFF);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        value = (value & RAIL_POS_COEFF_GAIN) >> RAIL_POS_COEFF_GAIN_OFFSET;
                        defaultvalue = (static_cast<unsigned int>(static_cast<int>(round(-1 * pow(2, 14)))));
                        defaultvalue &= RAIL_POS_COEFF_GAIN >> RAIL_POS_COEFF_GAIN_OFFSET;
                    }
                    else {
                        value = (value & RAIL_POS_COEFF_OFFSET) >> RAIL_POS_COEFF_OFFSET_OFFSET;
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100RailDefault[idx] / fabs(RAIL_COR_POS_LSB)))));
                        defaultvalue = defaultvalue + RAIL_POS_COEFF_OFFSET_RESET;
                        defaultvalue &= RAIL_POS_COEFF_OFFSET >> RAIL_POS_COEFF_OFFSET_OFFSET;
                    }
                    //std::cout << "defaultvalue: " << defaultvalue << " value: " << value << std::endl;
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
            //Rail Negative Gain & Offset
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_RAIL_RANGES; ++rangeIdx)
            {
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(RAIL_NEG_COEFF);
                    unsigned int defaultvalue(0);
                    if(idx == 1) {
                        value = (value & RAIL_NEG_COEFF_GAIN) >> RAIL_NEG_COEFF_GAIN_OFFSET;
                        defaultvalue = (static_cast<unsigned int>(static_cast<int>(round(-1 * pow(2, 14)))));
                        defaultvalue &= RAIL_NEG_COEFF_GAIN >> RAIL_NEG_COEFF_GAIN_OFFSET;
                    }
                    else {
                        value = (value & RAIL_NEG_COEFF_OFFSET) >> RAIL_NEG_COEFF_OFFSET_OFFSET;
                        defaultvalue = (static_cast<unsigned int const>(static_cast<int>(round(VI100RailDefault[idx] / fabs(RAIL_COR_NEG_LSB)))));
                        defaultvalue = defaultvalue + RAIL_NEG_COEFF_OFFSET_RESET;
                        defaultvalue &= RAIL_NEG_COEFF_OFFSET >> RAIL_NEG_COEFF_OFFSET_OFFSET;
                    }
                    //std::cout << "defaultvalue: " << defaultvalue << " value: " << value << std::endl;
                    CHECK_EQUAL(defaultvalue, value);
                }
            }
        }
    }
}
#endif //VI100_CAL_DATA_LOAD_DEFAULT_CAL_TEST

#ifdef VI100_CAL_DATA_WRITE_TO_HW_TEST
TEST(WriteCalData)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC
    
    PrintTestName();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //Core::Resource rsrc("VI100");
    Core::Resource rsrc("Slot3.VI_1_A");
#if 0
    rsrc |= Core::Resource("Slot3.VI_2_A");
    rsrc |= Core::Resource("Slot3.VI_3_A");
    rsrc |= Core::Resource("Slot3.VI_4_A");
    rsrc |= Core::Resource("Slot3.VI_5_A");
    rsrc |= Core::Resource("Slot3.VI_6_A");
    rsrc |= Core::Resource("Slot3.VI_7_A");
    rsrc |= Core::Resource("Slot3.VI_8_A");
    rsrc |= Core::Resource("Slot33.VI_1_A");
    rsrc |= Core::Resource("Slot33.VI_2_A");
    rsrc |= Core::Resource("Slot33.VI_3_A");
    rsrc |= Core::Resource("Slot33.VI_4_A");
    rsrc |= Core::Resource("Slot33.VI_5_A");
    rsrc |= Core::Resource("Slot33.VI_6_A");
    rsrc |= Core::Resource("Slot33.VI_7_A");
    rsrc |= Core::Resource("Slot33.VI_8_A");
#endif
    
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        int const slot(sItr.getSlotId());
        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        //calData.writeDefaultsToHw(hwc);
        if(slot == 3)
        {
            std::vector<double> coeffs1D;
            coeffs1D.clear();
            double valC0 = 0;
            double valC1 = 0;
            double valC2 = 0;
            double valC3 = 0;
            
            //for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) 
            //{
            //    int const chan((rItr).getInstrRelativeId());
            
            for(int chan = 0; chan <= 7; ++chan)
            {
                //FV
                for(int range = 0; range < PHX_VI100::MAX_FV_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[0 + range], COEFF_CAL_CALDAT_LSB_arr[0 + range]*2);
                    valC1 = computePerChanPerRangeValue(chan, range, c1Lsb, c1Lsb*2);
                    valC2 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + range], 1), pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + range], 1)*2);
                    valC3 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + range], 2), pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + range], 2)*2);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.dac.fv.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                    
                    /*Cosmos::ConstArrayOfDouble const &fvCoeff(calData.dac.fv.getElement()[range][chan].getDArray());
                      std::cout << "FV Cal: rng=" << range
                        << ", chan=" << chan
                        << ", fvOffset=" << fvCoeff[Core::InstrCal::COEFF_C0]
                        << ", fvGain=" << fvCoeff[Core::InstrCal::COEFF_C1]
                        << ", fvC2=" << fvCoeff[Core::InstrCal::COEFF_C2]
                        << ", fvC3=" << fvCoeff[Core::InstrCal::COEFF_C3]
                        << std::endl;*/
                }
                //MV
                for(int range = 0; range < PHX_VI100::MAX_MV_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[13 + range]*3, COEFF_CAL_CALDAT_LSB_arr[13 + range]*4);
                    valC1 = computePerChanPerRangeValue(chan, range, c1Lsb*3, c1Lsb*4);
                    valC2 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + range], 1)*3, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + range], 1)*4);
                    valC3 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + range], 2)*3, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + range], 2)*4);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.adc.mv.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                    
                    /*Cosmos::ConstArrayOfDouble const &mvCoeff(calData.adc.mv.getElement()[range][chan].getDArray());
                      std::cout << "MV Cal: rng=" << range
                        << ", chan=" << chan
                        << ", mvOffset=" << mvCoeff[Core::InstrCal::COEFF_C0]
                        << ", mvGain=" << mvCoeff[Core::InstrCal::COEFF_C1]
                        << ", mvC2=" << mvCoeff[Core::InstrCal::COEFF_C2]
                        << ", mvC3=" << mvCoeff[Core::InstrCal::COEFF_C3]
                        << std::endl;*/
                }
                //FI
                for(int range = 0; range < PHX_VI100::MAX_FI_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[6 + range]*5, COEFF_CAL_CALDAT_LSB_arr[6 + range]*6);
                    valC1 = computePerChanPerRangeValue(chan, range, c1Lsb*5, c1Lsb*6);
                    valC2 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + range], 1)*5, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + range], 1)*6);
                    valC3 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + range], 2)*5, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + range], 2)*6);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.dac.fi.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                //FI Cmrr L
                for(int range = 0; range < PHX_VI100::MAX_FICMRR_RANGES; ++range)
                {
                    double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[6 + range] / (m2P5VLsb * pow(2, 19));
                    valC0 = computePerChanPerRangeValue(chan, range, cmrrLsb*7, cmrrLsb*8);
                    valC1 = computePerChanPerRangeValue(chan, range, cmrrLsb*7, cmrrLsb*8);
                    valC2 = computePerChanPerRangeValue(chan, range, cmrrLsb*7, cmrrLsb*8);
                    valC3 = computePerChanPerRangeValue(chan, range, cmrrLsb*7, cmrrLsb*8);
                    //coeffs1D.push_back((valC0));
                    //coeffs1D.push_back((valC1));
                    //coeffs1D.push_back((valC2));
                    //coeffs1D.push_back((valC3));
                    //Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.dac.fiCmrrL.accessElement()[range][chan].setD(valC0);
                    coeffs1D.clear();
                }
                //FI Cmrr H
                for(int range = 0; range < PHX_VI100::MAX_FICMRR_RANGES; ++range)
                {
                    double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[6 + range] / (m25VLsb * pow(2, 19));
                    valC0 = computePerChanPerRangeValue(chan, range, cmrrLsb*9, cmrrLsb*10);
                    valC1 = computePerChanPerRangeValue(chan, range, cmrrLsb*9, cmrrLsb*10);
                    valC2 = computePerChanPerRangeValue(chan, range, cmrrLsb*9, cmrrLsb*10);
                    valC3 = computePerChanPerRangeValue(chan, range, cmrrLsb*9, cmrrLsb*10);
                    //coeffs1D.push_back((valC0));
                    //coeffs1D.push_back((valC1));
                    //coeffs1D.push_back((valC2));
                    //coeffs1D.push_back((valC3));
                    //Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.dac.fiCmrrH.accessElement()[range][chan].setD(valC0);
                    coeffs1D.clear();
                }
                //MI
                for(int range = 0; range < PHX_VI100::MAX_MI_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[23 + range]*11, COEFF_CAL_CALDAT_LSB_arr[23 + range]*12);
                    valC1 = computePerChanPerRangeValue(chan, range, c1Lsb*11, c1Lsb*12);
                    valC2 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + range], 1)*11, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + range], 1)*12);
                    valC3 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + range], 2)*11, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + range], 2)*12);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.adc.mi.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                //MI Cmrr L
                for(int range = 0; range < PHX_VI100::MAX_MICMRR_RANGES; ++range)
                {
                    double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[23 + range] / (m2P5VLsb * pow(2, 19));
                    valC0 = computePerChanPerRangeValue(chan, range, cmrrLsb*13, cmrrLsb*14);
                    valC1 = computePerChanPerRangeValue(chan, range, cmrrLsb*13, cmrrLsb*14);
                    valC2 = computePerChanPerRangeValue(chan, range, cmrrLsb*13, cmrrLsb*14);
                    valC3 = computePerChanPerRangeValue(chan, range, cmrrLsb*13, cmrrLsb*14);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.adc.miCmrrL.accessElement()[range][chan].setD(valC0);
                    coeffs1D.clear();
                }
                //MI Cmrr H
                for(int range = 0; range < PHX_VI100::MAX_MICMRR_RANGES; ++range)
                {
                    double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[23 + range] / (m25VLsb * pow(2, 19));
                    valC0 = computePerChanPerRangeValue(chan, range, cmrrLsb*15, cmrrLsb*16);
                    valC1 = computePerChanPerRangeValue(chan, range, cmrrLsb*15, cmrrLsb*16);
                    valC2 = computePerChanPerRangeValue(chan, range, cmrrLsb*15, cmrrLsb*16);
                    valC3 = computePerChanPerRangeValue(chan, range, cmrrLsb*15, cmrrLsb*16);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.adc.miCmrrH.accessElement()[range][chan].setD(valC0);
                    coeffs1D.clear();
                }
                //MVD
                for(int range = 0; range < PHX_VI100::MAX_DIFFMV_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[20 + range]*17, COEFF_CAL_CALDAT_LSB_arr[20 + range]*18);
                    valC1 = computePerChanPerRangeValue(chan, range, c1Lsb*17, c1Lsb*18);
                    valC2 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + range], 1)*17, pow(c1Lsb, 2) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + range], 1)*18);
                    valC3 = computePerChanPerRangeValue(chan, range, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + range], 2)*17, pow(c1Lsb, 3) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + range], 2)*18);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.adc.diffmv.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                //MVD Cmrr L
                for(int range = 0; range < PHX_VI100::MAX_DIFFMVCMRR_RANGES; ++range)
                {
                    double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[20 + range] / (m2P5VLsb * pow(2, 19));
                    valC0 = computePerChanPerRangeValue(chan, range, cmrrLsb*19, cmrrLsb*20);
                    valC1 = computePerChanPerRangeValue(chan, range, cmrrLsb*19, cmrrLsb*20);
                    valC2 = computePerChanPerRangeValue(chan, range, cmrrLsb*19, cmrrLsb*20);
                    valC3 = computePerChanPerRangeValue(chan, range, cmrrLsb*19, cmrrLsb*20);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.adc.diffmvCmrrL.accessElement()[range][chan].setD(valC0);
                    coeffs1D.clear();
                }
                //MVD Cmrr H
                for(int range = 0; range < PHX_VI100::MAX_DIFFMVCMRR_RANGES; ++range)
                {
                    double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[20 + range] / (m25VLsb * pow(2, 19));
                    valC0 = computePerChanPerRangeValue(chan, range, cmrrLsb*21, cmrrLsb*22);
                    valC1 = computePerChanPerRangeValue(chan, range, cmrrLsb*21, cmrrLsb*22);
                    valC2 = computePerChanPerRangeValue(chan, range, cmrrLsb*21, cmrrLsb*22);
                    valC3 = computePerChanPerRangeValue(chan, range, cmrrLsb*21, cmrrLsb*22);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    coeffs1D.push_back((valC2));
                    coeffs1D.push_back((valC3));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.adc.diffmvCmrrH.accessElement()[range][chan].setD(valC0);
                    coeffs1D.clear();
                }
                //VClamp H
                for(int range = 0; range < PHX_VI100::MAX_VCLAMP_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[30 + range]*23, COEFF_CAL_CALDAT_LSB_arr[30 + range]*24);
                    valC1 = computePerChanPerRangeValue(chan, range, c1LsbClamps*23, c1LsbClamps*24);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.dac.vClampH.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                //VClamp L
                for(int range = 0; range < PHX_VI100::MAX_VCLAMP_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[30 + range]*25, COEFF_CAL_CALDAT_LSB_arr[30 + range]*26);
                    valC1 = computePerChanPerRangeValue(chan, range, c1LsbClamps*25, c1LsbClamps*26);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.dac.vClampL.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                //IClamp SRC
                for(int range = 0; range < PHX_VI100::MAX_ICLAMP_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[31 + range]*27, COEFF_CAL_CALDAT_LSB_arr[31 + range]*28);
                    valC1 = computePerChanPerRangeValue(chan, range, c1LsbClamps*27, c1LsbClamps*28);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.dac.iClampSrc.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                //IClamp SNK
                for(int range = 0; range < PHX_VI100::MAX_ICLAMP_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(chan, range, COEFF_CAL_CALDAT_LSB_arr[31 + range]*29, COEFF_CAL_CALDAT_LSB_arr[31 + range]*30);
                    valC1 = computePerChanPerRangeValue(chan, range, c1LsbClamps*29, c1LsbClamps*30);
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.dac.iClampSnk.accessElement()[range][chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                //IClamp Cmrr L
                for(int range = 0; range < PHX_VI100::MAX_ICLAMPCMRR_RANGES; ++range)
                {
                    double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[31 + range] / (m2P5VLsb * pow(2, 17));
                    valC0 = computePerChanPerRangeValue(chan, range, cmrrLsb*31, cmrrLsb*32);
                    valC1 = computePerChanPerRangeValue(chan, range, cmrrLsb*31, cmrrLsb*32);
                    valC2 = computePerChanPerRangeValue(chan, range, cmrrLsb*31, cmrrLsb*32);
                    valC3 = computePerChanPerRangeValue(chan, range, cmrrLsb*31, cmrrLsb*32);
                    calData.dac.iClampCmrrL.accessElement()[range][chan].setD(valC0);
                    coeffs1D.clear();
                }
                //IClamp Cmrr H
                for(int range = 0; range < PHX_VI100::MAX_ICLAMPCMRR_RANGES; ++range)
                {
                    double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[31 + range] / (m25VLsb * pow(2, 17));
                    valC0 = computePerChanPerRangeValue(chan, range, cmrrLsb*33, cmrrLsb*34);
                    valC1 = computePerChanPerRangeValue(chan, range, cmrrLsb*33, cmrrLsb*34);
                    valC2 = computePerChanPerRangeValue(chan, range, cmrrLsb*33, cmrrLsb*34);
                    valC3 = computePerChanPerRangeValue(chan, range, cmrrLsb*33, cmrrLsb*34);
                    calData.dac.iClampCmrrH.accessElement()[range][chan].setD(valC0);
                    coeffs1D.clear();
                }
                //Rail Positive Gain & Offset
                for(int range = 0; range < PHX_VI100::MAX_RAIL_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(2, range, fabs(RAIL_COR_POS_LSB)*35, fabs(RAIL_COR_POS_LSB)*36);
                    valC1 = computePerChanPerRangeValue(2, range, 1/pow(2, 14)*35, 1/pow(2, 14)*36);
                    //std::cout << "valC0: " << valC0 << " valC1: " << valC1 << std::endl;
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.rail.railPos.accessElement()[chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
                //Rail Negative Gain & Offset
                for(int range = 0; range < PHX_VI100::MAX_RAIL_RANGES; ++range)
                {
                    valC0 = computePerChanPerRangeValue(2, range, fabs(RAIL_COR_NEG_LSB)*37, fabs(RAIL_COR_NEG_LSB)*38);
                    valC1 = computePerChanPerRangeValue(2, range, 1/pow(2, 14)*37, 1/pow(2, 14)*38);
                    //std::cout << "valC0: " << valC0 << " valC1: " << valC1 << std::endl;
                    coeffs1D.push_back((valC0));
                    coeffs1D.push_back((valC1));
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
                    calData.rail.railNeg.accessElement()[chan].setDArray(coeffs);
                    coeffs1D.clear();
                }
            }
            calData.save();
        }
        calData.writeDataToHw(hwc);//Write data from cal data structure to hardware
    }
    double expectValOff = 0;
    double expectValGn = 0;
    //double tolerance(COEFF_CAL_CALDAT_LSB_arr[0]/2);
    
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        int const slotId(sItr.getSlotId());
        Core::Register &reg(hwc.getRegister());
        if(slotId == 33)
                continue;
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) 
        {
            int const chan(((rItr).getInstrRelativeId())/2);
            //Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            //reg.setResource(hwc.getResource());
            reg.setResource(*rItr);
            
#if 0
            unsigned int regValue(0);
            reg.write(COEFF_CAL_P, regValue);
            for(int addr = 0; addr < 147; ++ addr)
            {
                int value = reg.read(COEFF_CAL);
                std::cout << "addr:0x" << std::dec << addr << std::hex << "value:0x" << value << std::endl;
            }
#endif
            //FV
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FV_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx]/2);
                unsigned int regValue(rangeIdx * Core::InstrCal::COEFF_MAX);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx]*2);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                    double realValue(0);
                    if(idx == 0) {
                        value -= 2;//C0 has been added 2, so it needs minus 2 from coeff cal.
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx]*2);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1Lsb, c1Lsb*2);
                        tolerance = (c1Lsb/2);
                        realValue = value*c1Lsb;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], idx-1), pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], idx-1)*2);
                        tolerance = ((pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], idx-1))/2);
                        realValue = value*(pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], idx-1));
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  real Value:" << std::dec << realValue << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[0 + rangeIdx], tolerance);
                }
            }
            //MV
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MV_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx]/2);
                unsigned int regValue((rangeIdx * Core::InstrCal::COEFF_MAX) + 24);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx]*3, COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx]*4);
                    double realValue(0);
                    if(idx == 0) {
                        value -= 2;//C0 has been added 2, so it needs minus 2 from coeff cal.
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx]*3, COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx]*4);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1Lsb*3, c1Lsb*4);
                        tolerance = (c1Lsb/2);
                        realValue = value*c1Lsb;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx], idx-1)*3, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx], idx-1)*4);
                        tolerance = ((pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx], idx-1))/2);
                        realValue = value*(pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx], idx-1));
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "MV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  real Value:" << std::dec << realValue << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[13 + rangeIdx], tolerance);
                }
            }
            //FI
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FI_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]/2);
                unsigned int regValue(rangeIdx * Core::InstrCal::COEFF_MAX + 52);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]*5, COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]*6);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                    double realValue(0);
                    if(idx == 0) {
                        value -= 2;//C0 has been added 2, so it needs minus 2 from coeff cal.
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]*5, COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]*6);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1Lsb*5, c1Lsb*6);
                        tolerance = (c1Lsb/2);
                        realValue = value*c1Lsb;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx], idx-1)*5, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx], idx-1)*6);
                        tolerance = ((pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx], idx-1))/2);
                        realValue = value*(pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx], idx-1));
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "FI slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx], tolerance);
                }
            }
            //FI Cmrr L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FICMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx] / (m2P5VLsb * pow(2, 19));
                double tolerance = (cmrrLsb/2);
                unsigned int regValue(rangeIdx + 80);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                double expValue = computePerChanPerRangeValue(chan, rangeIdx, cmrrLsb*7, cmrrLsb*8);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * c1Lsb << "  default:" << expValue << std::endl;
                //CHECK_EQUAL(value, defaultvalue);
                CHECK_CLOSE(expValue, value*cmrrLsb, tolerance);
            }
            //FI Cmrr H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_FICMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[6 + rangeIdx] / (m25VLsb * pow(2, 19));
                double tolerance(cmrrLsb/2);
                unsigned int regValue(rangeIdx + 88);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                double expValue = computePerChanPerRangeValue(chan, rangeIdx, cmrrLsb*9, cmrrLsb*10);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                //CHECK_EQUAL(value, defaultvalue);
                CHECK_CLOSE(expValue, value*cmrrLsb, tolerance);
            }
            //MI
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MI_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx]/2);
                unsigned int regValue(rangeIdx * Core::InstrCal::COEFF_MAX + 96);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx]*11, COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx]*12);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                    double realValue(0);
                    if(idx == 0) {
                        value -= 2;//C0 has been added 2, so it needs minus 2 from coeff cal.
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx]*11, COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx]*12);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1Lsb*11, c1Lsb*12);
                        tolerance = (c1Lsb/2);
                        realValue = value*c1Lsb;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx], idx-1)*11, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx], idx-1)*12);
                        tolerance = ((pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx], idx-1))/2);
                        realValue = value*(pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx], idx-1));
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx], tolerance);
                }
            }
            //MI Cmrr L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MICMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx] / (m2P5VLsb * pow(2, 19));
                double tolerance(cmrrLsb/2);
                unsigned int regValue(rangeIdx + 128);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                double expValue = computePerChanPerRangeValue(chan, rangeIdx, cmrrLsb*13, cmrrLsb*14);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx] << "  default:" << expValue << std::endl;
                //CHECK_EQUAL(value, defaultvalue);
                CHECK_CLOSE(expValue, value*cmrrLsb, tolerance);
            }
            //MI Cmrr H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_MICMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[23 + rangeIdx] / (m25VLsb * pow(2, 19));
                double tolerance(cmrrLsb/2);
                unsigned int regValue(rangeIdx + 136);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                double expValue = computePerChanPerRangeValue(chan, rangeIdx, cmrrLsb*15, cmrrLsb*16);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                //CHECK_EQUAL(value, defaultvalue);
                CHECK_CLOSE(expValue, value*cmrrLsb, tolerance);
            }
            //MVD
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_DIFFMV_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx]/2);
                unsigned int regValue(rangeIdx * Core::InstrCal::COEFF_MAX + 144);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx]*17, COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx]*18);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                    double realValue(0);
                    if(idx == 0) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx]*17, COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx]*18);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1Lsb*17, c1Lsb*18);
                        tolerance = (c1Lsb/2);
                        realValue = value*c1Lsb;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx], idx-1)*17, pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx], idx-1)*18);
                        tolerance = ((pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx], idx-1))/2);
                        realValue = value*(pow(c1Lsb, idx) * pow(COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx], idx-1));
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "MVD slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx], tolerance);
                }
            }
            //MVD Cmrr L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_DIFFMVCMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx] / (m2P5VLsb * pow(2, 19));
                double tolerance(cmrrLsb/2);
                unsigned int regValue(rangeIdx + 160);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                double expValue = computePerChanPerRangeValue(chan, rangeIdx, cmrrLsb*19, cmrrLsb*20);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                //CHECK_EQUAL(value, defaultvalue);
                CHECK_CLOSE(expValue, value*cmrrLsb, tolerance);
            }
            //MVD Cmrr H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_DIFFMVCMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[20 + rangeIdx] / (m25VLsb * pow(2, 19));
                double tolerance(cmrrLsb/2);
                unsigned int regValue(rangeIdx + 168);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                double expValue = computePerChanPerRangeValue(chan, rangeIdx, cmrrLsb*21, cmrrLsb*22);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                //CHECK_EQUAL(value, defaultvalue);
                CHECK_CLOSE(expValue, value*cmrrLsb, tolerance);
            }
            //VClamp H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_VCLAMP_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx]/2);
                unsigned int regValue(rangeIdx * Core::InstrCal::COEFF_GO_MAX + 172);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx]*23, COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx]*24);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                    double realValue(0);
                    if(idx == 0) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx]*23, COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx]*24);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1Lsb*23, c1Lsb*24);
                        tolerance = (c1Lsb/2);
                        realValue = value*c1Lsb;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "MVD slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx], tolerance);
                }
            }
            //VClamp L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_VCLAMP_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx]/2);
                unsigned int regValue(rangeIdx * Core::InstrCal::COEFF_GO_MAX + 174);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx]*25, COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx]*26);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                    double realValue(0);
                    if(idx == 0) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx]*25, COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx]*26);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[30 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1Lsb*25, c1Lsb*26);
                        tolerance = (c1Lsb/2);
                        realValue = value*c1Lsb;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "MVD slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[32 + rangeIdx], tolerance);
                }
            }
            //ICLamp SRC
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_ICLAMP_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx]/2);
                unsigned int regValue(rangeIdx * Core::InstrCal::COEFF_GO_MAX + 176);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx]*27, COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx]*28);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                    double realValue(0);
                    if(idx == 0) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx]*27, COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx]*28);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1LsbClamps*27, c1LsbClamps*28);
                        tolerance = (c1LsbClamps/2);
                        realValue = value*c1LsbClamps;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "MVD slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx] << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx], tolerance);
                }
            }
            //ICLamp SNK
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_ICLAMP_RANGES; ++rangeIdx)
            {
                double tolerance(0);//(COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx]/2);
                unsigned int regValue(rangeIdx * Core::InstrCal::COEFF_GO_MAX + 192);
                reg.write(COEFF_CAL_P, regValue);
                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
                {
                    int value = reg.read(COEFF_CAL);
                    double expValue(0);// = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx]*29, COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx]*30);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                    double realValue(0);
                    if(idx == 0) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx]*29, COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx]*30);
                        tolerance = (COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx]/2);
                        realValue = value*COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx];
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    else if(idx == 1) {
                        expValue = computePerChanPerRangeValue(chan, rangeIdx, c1LsbClamps*29, c1LsbClamps*30);
                        tolerance = (c1LsbClamps/2);
                        realValue = value*c1LsbClamps;
                        CHECK_CLOSE(expValue, realValue, tolerance);
                    }
                    //std::cout << "MVD slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                    //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                    //CHECK_EQUAL(value, defaultvalue);
                    //CHECK_CLOSE(expValue, value*COEFF_CAL_CALDAT_LSB_arr[33 + rangeIdx], tolerance);
                }
            }
            //ICLamp Cmrr L
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_ICLAMPCMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx] / (m2P5VLsb * pow(2, 17));
                double tolerance = (cmrrLsb/2);
                unsigned int regValue(rangeIdx + 208);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                double expValue = computePerChanPerRangeValue(chan, rangeIdx, cmrrLsb*31, cmrrLsb*32);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * c1Lsb << "  default:" << expValue << std::endl;
                //CHECK_EQUAL(value, defaultvalue);
                CHECK_CLOSE(expValue, value*cmrrLsb, tolerance);
            }
            //ICLamp Cmrr H
            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_ICLAMPCMRR_RANGES; ++rangeIdx)
            {
                double cmrrLsb = COEFF_CAL_CALDAT_LSB_arr[31 + rangeIdx] / (m25VLsb * pow(2, 17));
                double tolerance(cmrrLsb/2);
                unsigned int regValue(rangeIdx + 216);
                reg.write(COEFF_CAL_P, regValue);

                int value = reg.read(COEFF_CAL);
                double expValue = computePerChanPerRangeValue(chan, rangeIdx, cmrrLsb*33, cmrrLsb*34);//((static_cast<unsigned int const>(round(VI100C4CalCoeffDefault[idx] / COEFF_CAL_VAL_LSB_arr[0]))) & COEFF_CAL_VAL);
                //std::cout << "FV slotId:" << slotId << "  chan:" << chan << "  rangeIdx:" << rangeIdx << "  idx:" << idx;
                //std::cout << "  Value:0x" << std::hex << value << "  Expectation Value:" << std::dec << value * COEFF_CAL_CALDAT_LSB_arr[0] << "  default:" << expValue << std::endl;
                //CHECK_EQUAL(value, defaultvalue);
                CHECK_CLOSE(expValue, value*cmrrLsb, tolerance);
            }
            //Rail Positive Gain & Offset
            // After the rail register in CalData.cpp can be written to HW, this line will be uncommented.
//            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_RAIL_RANGES; ++rangeIdx)
//            {
//                double tolerance(0);
//                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
//                {
//                    int value = reg.read(RAIL_POS_COEFF);
//                    double expValue(0);
//                    double realValue(0);
//                    if(idx == 0) {
//                        expValue = computePerChanPerRangeValue(2, rangeIdx, fabs(RAIL_COR_POS_LSB)*35, fabs(RAIL_COR_POS_LSB)*36);
//                        tolerance = (fabs(RAIL_COR_POS_LSB)/2);
//                        realValue = (value & RAIL_POS_COEFF_OFFSET) >> RAIL_POS_COEFF_OFFSET_OFFSET;
//                        realValue = realValue - RAIL_POS_COEFF_OFFSET_RESET;
//                        realValue *= fabs(RAIL_COR_POS_LSB);
//                        CHECK_CLOSE(expValue, realValue, tolerance);
//                    }
//                    else if(idx == 1) {
//                        expValue = computePerChanPerRangeValue(2, rangeIdx, 1/pow(2, 14)*35, 1/pow(2, 14)*36);
//                        tolerance = (1/pow(2, 14)/2);
//                        realValue = (value & RAIL_POS_COEFF_GAIN) >> RAIL_POS_COEFF_GAIN_OFFSET;
//                        realValue *= 1/pow(2, 14);
//                        CHECK_CLOSE(expValue, realValue, tolerance);
//                    }
//                    //std::cout << "expValue: " << expValue << " realValue: " << realValue << std::endl;
//                }
//            }
            //Rail Negative Gain & Offset
            // After the rail register in CalData.cpp can be written to HW, this line will be uncommented.
//            for (int rangeIdx(0); rangeIdx < PHX_VI100::MAX_RAIL_RANGES; ++rangeIdx)
//            {
//                double tolerance(0);
//                for (int idx(0); idx < Core::InstrCal::COEFF_GO_MAX; ++idx)
//                {
//                    int value = reg.read(RAIL_NEG_COEFF);
//                    double expValue(0);
//                    double realValue(0);
//                    if(idx == 0) {
//                        expValue = computePerChanPerRangeValue(2, rangeIdx, fabs(RAIL_COR_NEG_LSB)*37, fabs(RAIL_COR_NEG_LSB)*38);
//                        tolerance = (fabs(RAIL_COR_NEG_LSB)/2);
//                        realValue = (value & RAIL_NEG_COEFF_OFFSET) >> RAIL_NEG_COEFF_OFFSET_OFFSET;
//                        realValue = realValue - RAIL_NEG_COEFF_OFFSET_RESET;
//                        realValue *= fabs(RAIL_COR_NEG_LSB);
//                        CHECK_CLOSE(expValue, realValue, tolerance);
//                    }
//                    else if(idx == 1) {
//                        expValue = computePerChanPerRangeValue(2, rangeIdx, 1/pow(2, 14)*37, 1/pow(2, 14)*38);
//                        tolerance = (1/pow(2, 14)/2);
//                        realValue = (value & RAIL_NEG_COEFF_GAIN) >> RAIL_NEG_COEFF_GAIN_OFFSET;
//                        realValue *= 1/pow(2, 14);
//                        CHECK_CLOSE(expValue, realValue, tolerance);
//                    }
//                    //std::cout << "expValue: " << expValue << " realValue: " << realValue << std::endl;
//                }
//            }
        }
    }
}
#endif // VI100_CAL_DATA_WRITE_TO_HW_TEST

#ifdef VI100_CAL_DATA_DUMP_CAL_TEST
TEST(DumpCal)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //Core::Resource rsrc("VI100");
    Core::Resource rsrc("Slot3.VI_1_A");
#if 0
    rsrc |= Core::Resource("Slot3.VI_2_A");
    rsrc |= Core::Resource("Slot3.VI_3_A");
    rsrc |= Core::Resource("Slot3.VI_4_A");
    rsrc |= Core::Resource("Slot3.VI_5_A");
    rsrc |= Core::Resource("Slot3.VI_6_A");
    rsrc |= Core::Resource("Slot3.VI_7_A");
    rsrc |= Core::Resource("Slot3.VI_8_A");
    rsrc |= Core::Resource("Slot33.VI_1_A");
    rsrc |= Core::Resource("Slot33.VI_2_A");
    rsrc |= Core::Resource("Slot33.VI_3_A");
    rsrc |= Core::Resource("Slot33.VI_4_A");
    rsrc |= Core::Resource("Slot33.VI_5_A");
    rsrc |= Core::Resource("Slot33.VI_6_A");
    rsrc |= Core::Resource("Slot33.VI_7_A");
    rsrc |= Core::Resource("Slot33.VI_8_A");
#endif
    PrintTestName();
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr)
    {
        int status (Core::InstrCal::NullCheck);
        int const slot(sItr.getSlotId());
        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        if (slot == 3)
        {
            subTestHeader("Case #1: Check Pass");
            status = calData.displayHwCal(std::cout, true /*checkFlags*/, hwc);
            CHECK_EQUAL(Core::InstrCal::CheckPassed, (status & (1 << 1)));
        }
        else if (slot == 4)
        {
            subTestHeader("Case #2: Check Fail");
            std::vector<double> coeffs1D;
            coeffs1D.push_back((5));
            coeffs1D.push_back((6));
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.dac.fv.accessElement()[0][0].setDArray(coeffs);
            status = calData.dac.fv.displayHwCal(std::cout, true /*checkFlags*/, hwc);
            CHECK_EQUAL(Core::InstrCal::CheckFailed, (status & (1 << 0)));
        }
        else if (slot == 33)
        {
            subTestHeader("Case #3: No Check");
            status = calData.dac.fi.displayHwCal(std::cout, false /*checkFlags*/, hwc);
            CHECK_EQUAL(Core::InstrCal::NoCheck, status);
        }
    }
    if (isGcov()) {
        Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
        subTestHeader("CalCapDriver::help");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "help"));
        subTestHeader("CalCapDriver::all");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "all"));
        subTestHeader("CalCapDriver::slot=3");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "slot=3"));
        subTestHeader("CalCapDriver::branch=dac");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=dac"));
        subTestHeader("CalCapDriver::branch=dac.fv");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=dac.fv"));
        subTestHeader("CalCapDriver::branch=dac.fi");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=dac.fi"));
        subTestHeader("CalCapDriver::branch=dac.fiCmrr");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=dac.fiCmrr"));
        subTestHeader("CalCapDriver::branch=dac.iClampCmrrL");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=dac.iClampCmrrL"));
        subTestHeader("CalCapDriver::branch=dac.iClampCmrrH");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=dac.iClampCmrrH"));
        subTestHeader("CalCapDriver::branch=adc.mi");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=adc.mi"));
        subTestHeader("CalCapDriver::branch=adc.miCmrr");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=adc.miCmrr"));
        subTestHeader("CalCapDriver::branch=adc.mv");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=adc.mv"));
        subTestHeader("CalCapDriver::branch=adc.diffmv");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=adc.diffmv"));
        subTestHeader("CalCapDriver::branch=adc.diffmvCmrr");
        VERBOSE(cap->setS("Hw.VI100.CAL.execCmd", "branch=adc.diffmvCmrr"));
    }
}
#endif //VI100_CAL_DATA_DUMP_CAL_TEST

#ifdef VI100_CAL_DATA_RESISTOR_TEST
TEST(ResistorTest)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC
    
    PrintTestName();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //Core::Resource rsrc("VI100");
    Core::Resource rsrc("Slot3.VI_1_A");
#if 0
    rsrc |= Core::Resource("Slot3.VI_2_A");
    rsrc |= Core::Resource("Slot3.VI_3_A");
    rsrc |= Core::Resource("Slot3.VI_4_A");
    rsrc |= Core::Resource("Slot3.VI_5_A");
    rsrc |= Core::Resource("Slot3.VI_6_A");
    rsrc |= Core::Resource("Slot3.VI_7_A");
    rsrc |= Core::Resource("Slot3.VI_8_A");
    rsrc |= Core::Resource("Slot33.VI_1_A");
    rsrc |= Core::Resource("Slot33.VI_2_A");
    rsrc |= Core::Resource("Slot33.VI_3_A");
    rsrc |= Core::Resource("Slot33.VI_4_A");
    rsrc |= Core::Resource("Slot33.VI_5_A");
    rsrc |= Core::Resource("Slot33.VI_6_A");
    rsrc |= Core::Resource("Slot33.VI_7_A");
    rsrc |= Core::Resource("Slot33.VI_8_A");
#endif
    
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        if(slot == 3) {
            std::vector<double> coeffs1D;
            coeffs1D.clear();
            double expResistor = 0.0;
            
            for(int seg = 0; seg < 2; ++seg) {
                //Resistor
                for(int range = 0; range < MAX_RES; ++range) {
                    expResistor = ResistorDefault[range] *(0.98+0.04*seg);
                    calData.resistor.accessElement()[range].setD(expResistor, seg);
                }
            }
            calData.save();
        }
    }
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        for(int seg = 0; seg < 2; ++seg) {
            //Resistor
            for(int range = 0; range < MAX_RES; ++range) {
                double expResistor = ResistorDefault[range] * (0.98+0.04*seg);
                double tolerance((ResistorDefault[range]*1.01)/2); 
                double readResistor = 0.0;
                readResistor = calData.resistor.getElement()[range].getD(seg);
                CHECK_CLOSE(expResistor, readResistor, tolerance);
            }
        }
    }
}
#endif //VI100_CAL_DATA_RESISTOR_TEST

#ifdef VI100_CAL_DATA_METER_TYPE_TEST
TEST(MeterTypeTest)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC
    
    PrintTestName();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //Core::Resource rsrc("VI100");
    Core::Resource rsrc("Slot3.VI_1_A");
#if 0
    rsrc |= Core::Resource("Slot3.VI_2_A");
    rsrc |= Core::Resource("Slot3.VI_3_A");
    rsrc |= Core::Resource("Slot3.VI_4_A");
    rsrc |= Core::Resource("Slot3.VI_5_A");
    rsrc |= Core::Resource("Slot3.VI_6_A");
    rsrc |= Core::Resource("Slot3.VI_7_A");
    rsrc |= Core::Resource("Slot3.VI_8_A");
    rsrc |= Core::Resource("Slot33.VI_1_A");
    rsrc |= Core::Resource("Slot33.VI_2_A");
    rsrc |= Core::Resource("Slot33.VI_3_A");
    rsrc |= Core::Resource("Slot33.VI_4_A");
    rsrc |= Core::Resource("Slot33.VI_5_A");
    rsrc |= Core::Resource("Slot33.VI_6_A");
    rsrc |= Core::Resource("Slot33.VI_7_A");
    rsrc |= Core::Resource("Slot33.VI_8_A");
#endif
    
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        if(slot == 3) {
            double expMeterType = 0.0;
            
            //MeterType
            expMeterType = MeterTypeDefault + 100;
            calData.meter.accessElement()[0].setD(expMeterType, 0);
            calData.save();
        }
    }
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        //MeterType
        double expMeterType = MeterTypeDefault + 100;
        double tolerance(MeterTypeDefault + 1);
        double readMeterType = 0.0;
        readMeterType = calData.meter.getElement()[0].getD(0);
        //std::cout << "readMeterType:" << readMeterType << std::endl;
        CHECK_CLOSE(expMeterType, readMeterType, tolerance);
    }
}
#endif //VI100_CAL_DATA_METER_TYPE_TEST

#ifdef VI100_CAL_DATA_TEMPERATURE_TEST
TEST(TemperatureTest)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC
    
    PrintTestName();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //Core::Resource rsrc("VI100");
    Core::Resource rsrc("Slot3.VI_1_A");
#if 0
    rsrc |= Core::Resource("Slot3.VI_2_A");
    rsrc |= Core::Resource("Slot3.VI_3_A");
    rsrc |= Core::Resource("Slot3.VI_4_A");
    rsrc |= Core::Resource("Slot3.VI_5_A");
    rsrc |= Core::Resource("Slot3.VI_6_A");
    rsrc |= Core::Resource("Slot3.VI_7_A");
    rsrc |= Core::Resource("Slot3.VI_8_A");
    rsrc |= Core::Resource("Slot33.VI_1_A");
    rsrc |= Core::Resource("Slot33.VI_2_A");
    rsrc |= Core::Resource("Slot33.VI_3_A");
    rsrc |= Core::Resource("Slot33.VI_4_A");
    rsrc |= Core::Resource("Slot33.VI_5_A");
    rsrc |= Core::Resource("Slot33.VI_6_A");
    rsrc |= Core::Resource("Slot33.VI_7_A");
    rsrc |= Core::Resource("Slot33.VI_8_A");
#endif
    
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        if(slot == 3) {
            std::vector<double> temps1D;
            temps1D.clear();
            double expTemperature = 0.0;
            //CPIN Temperature
            for(int idx = 0; idx < MAX_CPINTEMPERATURE; ++idx) {
                expTemperature = TemperatureDefault[0] + 2 * idx;
                temps1D.push_back(expTemperature);
                Cosmos::ConstArrayOfDouble cpinTemps(&temps1D[0], temps1D.size(), false);
                calData.temperature.cpin.accessElement()[0][idx].setDArray(cpinTemps);
                temps1D.clear();
            }
            //PA164 Temperature
            for(int idx = 0; idx < MAX_PA164TEMPERATURE; ++idx) {
                expTemperature = TemperatureDefault[0] + 2 * idx;
                temps1D.push_back(expTemperature);
                Cosmos::ConstArrayOfDouble pa164Temps(&temps1D[0], temps1D.size(), false);
                calData.temperature.pa164.accessElement()[0][idx].setDArray(pa164Temps);
                temps1D.clear();
            }
            //FDAC Temperature
            for(int idx = 0; idx < MAX_FDACTEMPERATURE; ++idx) {
                expTemperature = TemperatureDefault[0] + 2 * idx;
                temps1D.push_back(expTemperature);
                Cosmos::ConstArrayOfDouble fdacTemps(&temps1D[0], temps1D.size(), false);
                calData.temperature.fdac.accessElement()[0][idx].setDArray(fdacTemps);
                temps1D.clear();
            }
            //VIC Temperature
            for(int idx = 0; idx < MAX_VICTEMPERATURE; ++idx) {
                expTemperature = TemperatureDefault[0] + 2 * idx;
                temps1D.push_back(expTemperature);
                Cosmos::ConstArrayOfDouble vicTemps(&temps1D[0], temps1D.size(), false);
                calData.temperature.vic.accessElement()[0][idx].setDArray(vicTemps);
                temps1D.clear();
            }
            calData.save();
        }
    }
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        //CPIN Temperature
        for(int idx = 0; idx < MAX_CPINTEMPERATURE; ++idx) {
            double expTemperature = TemperatureDefault[0] + 2 * idx;
            double tolerance(TemperatureDefault[0]*0.01); 
            double readTemperature = 0.0;
            readTemperature = calData.temperature.cpin.getElement()[0][idx].getD(0);
            CHECK_CLOSE(expTemperature, readTemperature, tolerance);
        }
        //PA164 Temperature
        for(int idx = 0; idx < MAX_PA164TEMPERATURE; ++idx) {
            double expTemperature = TemperatureDefault[0] + 2 * idx;
            double tolerance(TemperatureDefault[0]*0.01); 
            double readTemperature = 0.0;
            readTemperature = calData.temperature.pa164.getElement()[0][idx].getD(0);
            CHECK_CLOSE(expTemperature, readTemperature, tolerance);
        }
        //FDAC Temperature
        for(int idx = 0; idx < MAX_FDACTEMPERATURE; ++idx) {
            double expTemperature = TemperatureDefault[0] + 2 * idx;
            double tolerance(TemperatureDefault[0]*0.01); 
            double readTemperature = 0.0;
            readTemperature = calData.temperature.fdac.getElement()[0][idx].getD(0);
            CHECK_CLOSE(expTemperature, readTemperature, tolerance);
        }
        //VIC Temperature
        for(int idx = 0; idx < MAX_VICTEMPERATURE; ++idx) {
            double expTemperature = TemperatureDefault[0] + 2 * idx;
            double tolerance(TemperatureDefault[0]*0.01); 
            double readTemperature = 0.0;
            readTemperature = calData.temperature.vic.getElement()[0][idx].getD(0);
            CHECK_CLOSE(expTemperature, readTemperature, tolerance);
        }
    }
}
#endif //VI100_CAL_DATA_TEMPERATURE_TEST

#ifdef VI100_CONFIG_SUPPORT_TEST
TEST(Vi100ConfigSupport_Test)
{
    PrintTestName();

    using namespace VI100_SUP_LIB;

    struct TestStruct {
        int rsrcNum;      // Tester bus resource number (relative on the instrument)
        int ch1RsrcNum;   // Tester bus channel group first resource number (VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem))
        int relChnId;     // Relative ChannelId (VI100ConfigSupport::getRelChannelIdByCal(rsrcItem))
    };

    subTestHeader("Case #1: Single Channel pins (A+B)");
    {
        TestStruct expectArray[] = {
            //#define TWO_SLOTS_8CHAN_BOARD
//#define ONE_SLOT_HALF_A_FULL_BOARD
#define ONE_SLOT_FULL_BOARD
#ifdef ONE_SLOT_FULL_BOARD //32 channel            
            //rsrcNum, 
            //  first rsrcNum of the channel,
            //    channelId,
            {0,   0,   1},   //  VI_1_A
            {1,   0,   1},   //  VI_1_B
            {2,   2,   2},   //  VI_2_A
            {3,   2,   2},   //  VI_2_B
            {4,   4,   3},   //  VI_3_A
            {5,   4,   3},   //  VI_3_B
            {6,   6,   4},   //  VI_4_A
            {7,   6,   4},   //  VI_4_B
            {8,   8,   5},   //  VI_5_A
            {9,   8,   5},   //  VI_5_B
            {10,  10,  6},   //  VI_6_A
            {11,  10,  6},   //  VI_6_B
            {12,  12,  7},   //  VI_7_A
            {13,  12,  7},   //  VI_7_B
            {14,  14,  8},   //  VI_8_A
            {15,  14,  8},   //  VI_8_B
            {16,  16,  9},   //  VI_9_A
            {17,  16,  9},   //  VI_9_B
            {18,  18,  10},  //  VI_10_A
            {19,  18,  10},  //  VI_10_B
            {20,  20,  11},  //  VI_11_A
            {21,  20,  11},  //  VI_11_B
            {22,  22,  12},  //  VI_12_A
            {23,  22,  12},  //  VI_12_B
            {24,  24,  13},  //  VI_13_A
            {25,  24,  13},  //  VI_13_B
            {26,  26,  14},  //  VI_14_A
            {27,  26,  14},  //  VI_14_B
            {28,  28,  15},  //  VI_15_A
            {29,  28,  15},  //  VI_15_B
            {30,  30,  16},  //  VI_16_A
            {31,  30,  16},  //  VI_16_B            
            {32,  32,  17},  //  VI_17_A
            {33,  32,  17},  //  VI_17_B
            {34,  34,  18},  //  VI_18_A
            {35,  34,  18},  //  VI_18_B
            {36,  36,  19},  //  VI_19_A
            {37,  36,  19},  //  VI_19_B
            {38,  38,  20},  //  VI_20_A
            {39,  38,  20},  //  VI_20_B
            {40,  40,  21},  //  VI_21_A
            {41,  40,  21},  //  VI_21_B
            {42,  42,  22},  //  VI_22_A
            {43,  42,  22},  //  VI_22_B
            {44,  44,  23},  //  VI_23_A
            {45,  44,  23},  //  VI_23_B
            {46,  46,  24},  //  VI_24_A
            {47,  46,  24},  //  VI_24_B
            {48,  48,  25},  //  VI_25_A
            {49,  48,  25},  //  VI_25_B
            {50,  50,  26},  //  VI_26_A
            {51,  50,  26},  //  VI_26_B
            {52,  52,  27},  //  VI_27_A
            {53,  52,  27},  //  VI_27_B
            {54,  54,  28},  //  VI_28_A
            {55,  54,  28},  //  VI_28_B
            {56,  56,  29},  //  VI_29_A
            {57,  56,  29},  //  VI_29_B
            {58,  58,  30},  //  VI_30_A
            {59,  58,  30},  //  VI_30_B
            {60,  60,  31},  //  VI_31_A
            {61,  60,  31},  //  VI_31_B
            {62,  62,  32},  //  VI_32_A
            {63,  62,  32},  //  VI_32_B
            
#elif defined ONE_SLOT_HALF_A_FULL_BOARD
            //rsrcNum, 
            //  first rsrcNum of the channel,
            //    channelId,
            {0,   0,   1},   //  VI_1_A
            {1,   0,   1},   //  VI_1_B
            {2,   2,   2},   //  VI_2_A
            {3,   2,   2},   //  VI_2_B
            {4,   4,   3},   //  VI_3_A
            {5,   4,   3},   //  VI_3_B
            {6,   6,   4},   //  VI_4_A
            {7,   6,   4},   //  VI_4_B
            {8,   8,   5},   //  VI_5_A
            {9,   8,   5},   //  VI_5_B
            {10,  10,  6},   //  VI_6_A
            {11,  10,  6},   //  VI_6_B
            {12,  12,  7},   //  VI_7_A
            {13,  12,  7},   //  VI_7_B
            {14,  14,  8},   //  VI_8_A
            {15,  14,  8},   //  VI_8_B
            {16,  16,  9},   //  VI_9_A
            {17,  16,  9},   //  VI_9_B
            {18,  18,  10},  //  VI_10_A
            {19,  18,  10},  //  VI_10_B
            {20,  20,  11},  //  VI_11_A
            {21,  20,  11},  //  VI_11_B
            {22,  22,  12},  //  VI_12_A
            {23,  22,  12},  //  VI_12_B
            {24,  24,  13},  //  VI_13_A
            {25,  24,  13},  //  VI_13_B
            {26,  26,  14},  //  VI_14_A
            {27,  26,  14},  //  VI_14_B
            {28,  28,  15},  //  VI_15_A
            {29,  28,  15},  //  VI_15_B
            {30,  30,  16},  //  VI_16_A
            {31,  30,  16},  //  VI_16_B            
#endif
        };
        
        Core::ResourceManager &rMgr(Core::ResourceManager::Reference());

        bool rsrcValid;
        Core::Resource vi100Rsrc_16(UTL_PHX_HWTYPE_VI100_16, &rsrcValid);
        CHECK(rsrcValid);
        Core::Resource vi100Rsrc_32(UTL_PHX_HWTYPE_VI100_32, &rsrcValid);
        CHECK(rsrcValid);
        Core::Resource vi100RsrcAll (vi100Rsrc_16);
        vi100RsrcAll += vi100Rsrc_32;

        for (Core::SlotRsrcIter slotItr(vi100RsrcAll); !slotItr.atEnd(); ++slotItr) {
            int idx(0);
            const int slotId    (slotItr->getSlotId());
            const int numExpect (BoardType::VI100_16_BOARD == VI100ConfigSupport::getBoardTypeBySlotId(slotId) ?
                                 MAX_RESOURCES_PER_BOARD_16                                                    :
                                 MAX_RESOURCES_PER_BOARD_32                                                    );
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd() && idx < numExpect; ++rItr, ++idx) { // go through all resources of the slot
                Core::ResourceItem const &rsrcItem(rItr.getResourceItem());
                int baseRsrcNum(rsrcItem.getInstrInfo().getBaseRsrc());
                int channel(VI100ConfigSupport::getRelChannelIdByCal(rsrcItem));

                std::cout << "idx="        << std::setw(2) << idx
                        << ", *rItr="     << *rItr
                        << ", rItem="    << rsrcItem
                        << ", rsrcNum="  << (rsrcItem.getRsrcNum() - baseRsrcNum)
                        << ", ch1rItem=" << VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem)
                        << ", relChnIdr="   << VI100ConfigSupport::getRelChannelIdByCal(rsrcItem)
                        << ", relChnIdn="  << VI100ConfigSupport::getRelChannelId(rsrcItem.getInstrRelativeId())
                        << std::endl;

                CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcItem.getRsrcNum() - baseRsrcNum);
                CHECK_EQUAL(expectArray[idx].ch1RsrcNum, VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem).getRsrcNum() - baseRsrcNum);
                CHECK_EQUAL(expectArray[idx].relChnId, VI100ConfigSupport::getRelChannelIdByCal(rsrcItem));
                CHECK_EQUAL(expectArray[idx].relChnId, VI100ConfigSupport::getRelChannelId(rsrcItem.getInstrRelativeId()));
                
                // channels offset
                //FIXME_PORTING
                const int MAX_CHANNELS_PER_BOARD = numExpect / NUM_RESOURCES_PER_CHANNEL;
                int *offsets = new int[MAX_CHANNELS_PER_BOARD + 1];
                for (int i = 1; i < MAX_CHANNELS_PER_BOARD + 1; ++i)
                    offsets[i] = i - channel;                
                    
                // test getPort, rsrcName: ex. pin1_A.site1
                std::cout << rsrcItem.getName() << std::endl;
                if (rsrcItem.getName().find("_A.") != std::string::npos) // port A
                    CHECK_EQUAL(UTL::MATRIX_PATH::MATRIX_PATH_A_HF, VI100ConfigSupport::getPort(rsrcItem));
                else if (rsrcItem.getName().find("_B.") != std::string::npos) // port B
                    CHECK_EQUAL(UTL::MATRIX_PATH::MATRIX_PATH_B_HF, VI100ConfigSupport::getPort(rsrcItem));
                else
                    VERBOSE_CHECK(false);
                
                // test getChannelOffsetRsrcItemByCal           
                for (int i = 1; i < MAX_CHANNELS_PER_BOARD + 1; ++i){
                    Core::ResourceItem const &targetRsrcItem(VI100ConfigSupport::getChannelOffsetRsrcItemByCal(rsrcItem, offsets[i]));
                    std::cout << offsets[i] << ", " << rsrcItem << ", " << targetRsrcItem << std::endl;
                    int targetChannel(VI100ConfigSupport::getRelChannelIdByCal(targetRsrcItem));
                    CHECK_EQUAL(rsrcItem.getSlotId(), targetRsrcItem.getSlotId());
                    CHECK_EQUAL(VI100ConfigSupport::getPort(rsrcItem), VI100ConfigSupport::getPort(targetRsrcItem));
                    CHECK_EQUAL(channel, targetChannel - offsets[i]);
                }
                
                // test getAllRsrcNumsOfSameChannel with and without offset
                int rsrcIds[NUM_RESOURCES_PER_CHANNEL];
                for (int i = 1; i < MAX_CHANNELS_PER_BOARD + 1; ++i){
                    bool ret = 0 == offsets[i] ?
                            VI100ConfigSupport::getAllRsrcNumsOfSameChannel(rsrcItem, rsrcIds) :
                            VI100ConfigSupport::getAllRsrcNumsOfSameChannel(rsrcItem, offsets[i], rsrcIds);
                    if (ret){
                        int baseRsrcNum(rsrcItem.getInstrInfo().getBaseRsrc());
                        std::cout << rsrcItem << ", " << rsrcIds[0] << ", " << rsrcIds[1] << std::endl;
                        for (int j = 0; j < NUM_RESOURCES_PER_CHANNEL; ++j){
                            const Core::ResourceItem &targetRsrcItem(rMgr.getResourceItem(rsrcIds[j]));
                            int targetChannel(VI100ConfigSupport::getRelChannelIdByCal(targetRsrcItem));
                            CHECK_EQUAL(rsrcItem.getSlotId(), targetRsrcItem.getSlotId());
                            CHECK_EQUAL(channel, targetChannel - offsets[i]);
                            if (0 == j) // port A
                                CHECK_EQUAL(UTL::MATRIX_PATH::MATRIX_PATH_A_HF, VI100ConfigSupport::getPort(targetRsrcItem));
                            else if (1 == j) // port B
                                CHECK_EQUAL(UTL::MATRIX_PATH::MATRIX_PATH_B_HF, VI100ConfigSupport::getPort(targetRsrcItem));
                            else
                                VERBOSE_CHECK(false);
                        }
                    }
                }

                delete []offsets;
                
                // test getChannelPortRsrcItem
                for (int i = 0; i < NUM_RESOURCES_PER_CHANNEL; ++i){
                    UTL::MATRIX_PATH port;
                    if (0 == i) // port A
                        port = UTL::MATRIX_PATH::MATRIX_PATH_A_HF;
                    else if (1 == i) // port B
                        port = UTL::MATRIX_PATH::MATRIX_PATH_B_HF;
                    else
                        VERBOSE_CHECK(false);
                    
                    const Core::ResourceItem &targetRsrcItem(VI100ConfigSupport::getChannelPortRsrcItem(rsrcItem, port));
                    int targetChannel(VI100ConfigSupport::getRelChannelIdByCal(targetRsrcItem));
                    CHECK_EQUAL(rsrcItem.getSlotId(), targetRsrcItem.getSlotId());
                    CHECK_EQUAL(channel, targetChannel);
                    CHECK_EQUAL(port, VI100ConfigSupport::getPort(targetRsrcItem));
                }
            }
        }

    } //end of Case #1

    subTestHeader("Case #2: Validate handling of invalid resource item");
    {
        Core::ResourceItem &rsrcItem(Core::ResourceManager::Reference().getNullResourceItem());

        TestStruct expectArray[] = {
            //rsrcNum, 
            //  first rsrcNum of the channel,
            //    channelId,            
            {  -1,  -1,  -1}, //   NullResourceItem
        };

        int idx(0);
        std::cout << "idx,"        << std::setw(2) << idx
                  << ", rItem,"    << rsrcItem
                  << ", rsrcNum,"  << rsrcItem.getRsrcNum()
                  << ", ch1rItem," << VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem)
                  << ", relChnIdr,"   << VI100ConfigSupport::getRelChannelIdByCal(rsrcItem)
                  << ", relChnIdn: "  << VI100ConfigSupport::getRelChannelId(rsrcItem.getInstrRelativeId())
                  << std::endl;

        CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcItem.getRsrcNum());
        CHECK_EQUAL(expectArray[idx].ch1RsrcNum, VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem).getRsrcNum());
        CHECK_EQUAL(expectArray[idx].relChnId, VI100ConfigSupport::getRelChannelIdByCal(rsrcItem));
        CHECK_EQUAL(expectArray[idx].relChnId, VI100ConfigSupport::getRelChannelId(rsrcItem.getInstrRelativeId()));
 

    } //end of Case #2

    subTestHeader("Case #3: Validate correct Adc Rsrc and RegBus is returned from instrRelativeId()");
    {
    } //end of Case #3

    subTestHeader("Validate CalBypass");
    {
        bool isBypass(isCalBypass());
        VERBOSE_CHECK(isBypass == static_cast<bool>(LTXC::PHX_VI100::SEG1::VIC::FCM_CSR_CAL_BYPASS_RESET));
    }

    subTestHeader("Test BoardType");
    {
        const int VI100_16_Slots[2] = { 3, 33 }; // unison_config slot 3 and 33 are PHX_VI100_16
        const int VI100_32_Slots[2] = { 4, 34 }; // unison_config slot 4 and 34 are PHX_VI100_32
        for (int i = 0; i < 2; ++i) {
            CHECK_EQUAL(VI100_SUP_LIB::BoardType::VI100_16_BOARD, VI100ConfigSupport::getBoardTypeBySlotId(VI100_16_Slots[i]));
            CHECK_EQUAL(VI100_SUP_LIB::BoardType::VI100_32_BOARD, VI100ConfigSupport::getBoardTypeBySlotId(VI100_32_Slots[i]));
        }
    }
}
#endif //VI100_CONFIG_SUPPORT_TEST

#ifdef VI100_BASIC_TABLE_INFO_TEST
TEST(Vi100BasicTableInfo_Test)
{
    PrintTestName();

    using namespace VI100_SUP_LIB;
    const Core::Resource& vi100Rsrcs = GetAllVi100Rsrc();
    auto& basicTable = VI100_SUP_LIB::BasicTableInfo::GetInstanceNC();
    BasicTableInitalize(basicTable, vi100Rsrcs);

    for (Core::RsrcItemIter rItr(vi100Rsrcs); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
        const Core::ResourceItem& chnFirstRsrcItem = VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem);
        const int rsrcNum = rsrcItem.getRsrcNum();
        const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rsrcItem);
        const int instance(pinSRec.GetInstance());
        const int relChannelId = VI100ConfigSupport::getRelChannelIdByCal(rsrcItem);
        const int absChannelId = rsrcItem.getSlotId() * LTXC::PHX_VI100::MAX_CHANNELS_PER_BOARD_32 + relChannelId - 1;
        const int absBankId    = absChannelId / PHX_VI100::NUM_CHANNEL_PER_BANK;
        const int absSegId     = absChannelId / PHX_VI100::MAX_CHANNELS_PER_SEGMENT;

        //[native] check rsrcNum -> channelId
        int chnV1 = relChannelId;
        int chnV2 = basicTable.AbsChn2RelChn(absChannelId);
        CHECK_EQUAL(chnV1, chnV2);

        //[native] check rsrcNum <-> instance
        CHECK_EQUAL(instance, basicTable.fRI(rsrcNum));
        CHECK_EQUAL(rsrcNum,  basicTable.fIR(instance));

        //[native] absChnId <-> channel first resource item
        CHECK_EQUAL(chnFirstRsrcItem.getRsrcNum(), basicTable.fCR(absChannelId));
        CHECK_EQUAL(absChannelId,                  basicTable.fRC(rsrcNum));

        //[native] instance <-> channel first resource item
        CHECK_EQUAL(absChannelId, basicTable.fIC(instance));
        if (UTL::MATRIX_PATH::MATRIX_PATH_A_HF == VI100ConfigSupport::getPort(rsrcItem))
            CHECK_EQUAL(instance, basicTable.fCI(absChannelId));

        //[native] absBankId <-> absChannelId
        CHECK_EQUAL(absBankId, basicTable.fCB(absChannelId));
        CHECK_EQUAL((absChannelId / PHX_VI100::NUM_CHANNEL_PER_BANK) * PHX_VI100::NUM_CHANNEL_PER_BANK, basicTable.fBC(absBankId));
        
        //[native] absSegId <-> absChannelId
        CHECK_EQUAL(absSegId, basicTable.fCS(absChannelId));
        CHECK_EQUAL((absChannelId / PHX_VI100::MAX_CHANNELS_PER_SEGMENT) * PHX_VI100::MAX_CHANNELS_PER_SEGMENT, basicTable.fSC(absSegId));

        //[derived] check rsrc <-> instance
        CHECK_EQUAL(*rItr, instance2Resource[instance]);
        CHECK_EQUAL(instance, resource2Instance[*rItr]);

        //[derived] absChn -> first resource item of the channel
        CHECK_EQUAL(&chnFirstRsrcItem, absChn2RsrcItemPtr[rItr.getFirstResourceItem()]);

        //[application] uniqNdx -> resource item ptr
        CHECK_EQUAL(&rsrcItem, basicTable.fNRsrcItemPtr(basicTable.fRN(rsrcNum)));

        //verify the elements of table with the result calulcated in time
        CHECK_EQUAL(VI100ConfigSupport::getRelChannelIdByCal(rsrcItem), VI100ConfigSupport::getRelChannelId(rsrcItem));
        CHECK_EQUAL(&VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem), &VI100ConfigSupport::getChannelFirstRsrcItem(rsrcItem));
    }

    //[derived] segUid -> segRsrcs
    //fill in 
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) 
        segUid2SegRsrc[segItr.getRegisterBus().getUid()] = segItr.getRsrcId();

    //look up
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        Core::Resource segRsrc = segItr.getRsrcId();
        CHECK_EQUAL(segRsrc, segUid2SegRsrc[segItr.getRegisterBus().getUid()]);
    }

    if (1) {
        subTestHeader("(Profiling) VI100ConfigSupport::getChannelFirstRsrcItem(): comparison between calculation in-time v.s. table lookup");
        std::cout << "number of vi100 resource item: " << basicTable.GetMaxUniqNdx() + 1 << std::endl;
        Core::ResourceItem const *prsrcItem;
        double period;
        TIME.StartTimer();
        for (Core::RsrcItemIter rItr(vi100Rsrcs); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
            prsrcItem = &VI100ConfigSupport::getChannelFirstRsrcItemByCal(rsrcItem);
        }
        period = TIME.StopTimer();
        printf("Calculation in time: %e s\n", period);

        TIME.StartTimer();
        for (Core::RsrcItemIter rItr(vi100Rsrcs); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
            prsrcItem = &VI100ConfigSupport::getChannelFirstRsrcItem(rsrcItem);
        }
        period = TIME.StopTimer();
        printf("Table lookup: %e s\n", period);

        TIME.StartTimer();
        for (Core::RsrcItemIter rItr(vi100Rsrcs); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
            prsrcItem = &(rsrcItem);
        }
        period = TIME.StopTimer();
        printf("Rsrc-looping overhead: %e s\n", period);

        std::cout << "dummy..." << *prsrcItem << std::endl;
    }

    if (1) {
        subTestHeader("(Profiling) VI100ConfigSupport::getRelChannelId(): comparison between calculation in-time v.s. table lookup");
        std::cout << "number of vi100 resource item: " << basicTable.GetMaxUniqNdx() + 1 << std::endl;
        double period;
        int relId;
        Core::ResourceItem const *prsrcItem;
        TIME.StartTimer();
        for (Core::RsrcItemIter rItr(vi100Rsrcs); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
            relId = VI100ConfigSupport::getRelChannelIdByCal(rsrcItem);
        }
        period = TIME.StopTimer();
        printf("Calculation in time: %e s\n", period);

        TIME.StartTimer();
        for (Core::RsrcItemIter rItr(vi100Rsrcs); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
            relId = VI100ConfigSupport::getRelChannelId(rsrcItem);
        }
        period = TIME.StopTimer();
        printf("Table lookup: %e s\n", period);

        TIME.StartTimer();
        for (Core::RsrcItemIter rItr(vi100Rsrcs); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
            prsrcItem = &(rsrcItem);
        }
        period = TIME.StopTimer();
        printf("Rsrc-looping overhead: %e s\n", period);

        std::cout << "dummy..." << relId << *prsrcItem << std::endl;
    }

    if (1) {
        //verify the elements of table with the result calulcated in time from I100ConfigSupport::getChannelOffsetRsrcItem();
        for (LTXC::Core::SlotRsrcIter slotItr(vi100Rsrcs); !slotItr.atEnd(); ++slotItr) {
            const int maxChn = slotItr.getInstrument().getResourceItemList().size() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL;
            CHECK_EQUAL(maxChn == 16 || maxChn == 32, true);
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
                const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
                const int chn = VI100ConfigSupport::getRelChannelId(rsrcItem);
                for (int i = 1; i <= maxChn; ++i) {
                    int ofs = i - chn;
                    const Core::ResourceItem *pItem, *pItemByCal;
                    pItem      = &VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, ofs);
                    pItemByCal = &VI100ConfigSupport::getChannelOffsetRsrcItemByCal(rsrcItem, ofs);
                    CHECK_EQUAL(pItemByCal, pItem);
                }
            }
        }

        subTestHeader("(Profiling) VI100ConfigSupport::getChannelOffsetRsrcItem(): comparison between calculation in-time v.s. table lookup");
        const Core::ResourceItem *pItem;
        double period;
        TIME.StartTimer();
        for (LTXC::Core::SlotRsrcIter slotItr(vi100Rsrcs); !slotItr.atEnd(); ++slotItr) {
            const int maxChn = slotItr.getInstrument().getResourceItemList().size() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL;
            CHECK_EQUAL(maxChn == 16 || maxChn == 32, true);
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
                const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
                const int chn = VI100ConfigSupport::getRelChannelId(rsrcItem);
                for (int i = 1; i <= maxChn; ++i) {
                    int ofs = i - chn;
                    pItem      = &VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, ofs);
                }
            }
        }
        period = TIME.StopTimer();
        printf("Table lookup: %e s\n", period);

        TIME.StartTimer();
        for (LTXC::Core::SlotRsrcIter slotItr(vi100Rsrcs); !slotItr.atEnd(); ++slotItr) {
            const int maxChn = slotItr.getInstrument().getResourceItemList().size() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL;
            CHECK_EQUAL(maxChn == 16 || maxChn == 32, true);
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
                const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
                const int chn = VI100ConfigSupport::getRelChannelId(rsrcItem);
                for (int i = 1; i <= maxChn; ++i) {
                    int ofs = i - chn;
                    pItem      = &VI100ConfigSupport::getChannelOffsetRsrcItemByCal(rsrcItem, ofs);
                }
            }
        }
        period = TIME.StopTimer();
        printf("Calculation in time: %e s\n", period);

        TIME.StartTimer();
        for (LTXC::Core::SlotRsrcIter slotItr(vi100Rsrcs); !slotItr.atEnd(); ++slotItr) {
            const int maxChn = slotItr.getInstrument().getResourceItemList().size() / PHX_VI100::NUM_RESOURCES_PER_CHANNEL;
            CHECK_EQUAL(maxChn == 16 || maxChn == 32, true);
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
                const Core::ResourceItem& rsrcItem = rItr.getFirstResourceItem();
                const int chn = VI100ConfigSupport::getRelChannelId(rsrcItem);
                for (int i = 1; i <= maxChn; ++i) {
                    int ofs = i - chn;
                    pItem  = &rsrcItem;
                }
            }
        }
        period = TIME.StopTimer();
        printf("Rsrc-looping overhead: %e s\n", period);
        std::cout << "dummy... " << *pItem << std::endl;

    }
}
#endif //VI100_BASIC_TABLE_INFO_TEST

#ifdef VI100_CAL_DATA_FOCUS_CAL_TEST
TEST(FocusCal)
{
    PrintTestName();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("Slot4.VI_1_A");
    std::string context1("context1");
    std::string context2("context2");
    double testOffset(0.9);
    double testGain(1.25);
    double tolerance(0.01);
    std::vector<double> coeffs1D;
    coeffs1D.push_back(testOffset);
    coeffs1D.push_back(testGain);
    coeffs1D.push_back(0);
    coeffs1D.push_back(0);
    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.

    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        // Create new Focus Cal instance for "context1" and set one field to the test points defined above
        VI100CalData *calData(VI100CalData::referenceFocusCal(context1,instr->getInstrInfo()));
        calData->dac.fv.accessElement()[0][0].setDArray(coeffs);
        // Save the FocusCal calfile
        calData->saveFocusCal();

        // Verify the calfile was created with correct name
        ifstream calFile1;
        calFile1.open("LTXC_PHX_VI100_32_SN0_Slot4_context1.xml");
        CHECK_EQUAL(calFile1.good(), true);

        // Create a second Focus Cal instance and save it
        VI100CalData *calData2(VI100CalData::referenceFocusCal(context2,instr->getInstrInfo()));
        calData2->saveFocusCal();
        // Verify the calfile was created with correct name
        ifstream calFile2;
        calFile2.open("LTXC_PHX_VI100_32_SN0_Slot4_context2.xml");
        CHECK_EQUAL(calFile2.good(), true);

        // Verify that the values for context1 are what we programmed
        double c0 = calData->dac.fv.getElement()[0][0].getD(0);
        CHECK_CLOSE(testOffset, c0, tolerance);
        double c1 = calData->dac.fv.getElement()[0][0].getD(1);
        CHECK_CLOSE(testGain, c1, tolerance);
        
        // Verify that the values for context2 are the system calfactors
        c0 = calData2->dac.fv.getElement()[0][0].getD(0);
        CHECK_CLOSE(0.0, c0, tolerance);
        c1 = calData2->dac.fv.getElement()[0][0].getD(1);
        CHECK_CLOSE(1.0, c1, tolerance);
        
        // Verify no error when referencing an existing context and verify
        // values are what we programmed for context1
        VI100CalData *calData3(VI100CalData::referenceFocusCal(context1,instr->getInstrInfo()));
        c0 = calData3->dac.fv.getElement()[0][0].getD(0);
        CHECK_CLOSE(testOffset, c0, tolerance);
        c1 = calData3->dac.fv.getElement()[0][0].getD(1);
        CHECK_CLOSE(testGain, c1, tolerance);
    }

    // Verify an instance to the previously created context is still available
    // after the original reference went out of scope
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        VI100CalData *calData3(VI100CalData::referenceFocusCal(context1,instr->getInstrInfo()));
        double c0 = calData3->dac.fv.getElement()[0][0].getD(0);
        CHECK_CLOSE(testOffset, c0, tolerance);
        double c1 = calData3->dac.fv.getElement()[0][0].getD(1);
        CHECK_CLOSE(testGain, c1, tolerance);
        delete calData3;

        // Verify delete. Should be default calfactors on next load
        VI100CalData *calData4(VI100CalData::referenceFocusCal(context1,instr->getInstrInfo()));
        c0 = calData4->dac.fv.getElement()[0][0].getD(0);
        CHECK_CLOSE(0.0, c0, tolerance);
        c1 = calData4->dac.fv.getElement()[0][0].getD(1);
        CHECK_CLOSE(1.0, c1, tolerance);
    }

}
#endif // VI100_CAL_DATA_FOCUS_CAL_TEST 
