/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "UnisonDriver.h"
#include "vi/support/hcvi/config/hcviCalData.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include <boost/lexical_cast.hpp>
#include <iomanip>
#include <map>
#include <vector>
#include "unit_test/LtxUtso.h" // must include after boost/lexical_cast.hpp otherwise compile error, TODO need root cause

using namespace LTXC;
using namespace LTXC::PHX_HCVI;

namespace {
    int slot(3);
    int channel(1);
    int slot2(33);
    LTXC::Core::Instrument *instr(0);
    LTXC::Core::Instrument *instr2(0);

    bool isDebug() {
        static bool debug = !!::getenv("HCVI_DEBUG");
        return debug;
    }

    void printTitle(std::string const &str) {
        static char const padding[] = "********************";
        // : "----------");
        std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
    void DumpDebug1(std::string const &str) {
        if (isDebug()) {
            static char const padding[] = "----------";
            std::cout << padding << " " << str << " " << padding << std::endl;
        }
    }

}

// Register read/writes tested in DCV so not required to be tested here
TEST(Initialize)
{
    printTitle("Initialize");
    instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    instr2 = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot2);
}

TEST(FieldOnlyCalTest)
{
    printTitle("FieldOnlyCalTest");

    DumpDebug1("reference");
    HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

    DumpDebug1("isValid");
    CHECK_EQUAL(false, calData.isValid());

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Resource myRsrcsToTest("Slot3"); 
    LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
    DumpDebug1("defaultRegisters");
    calData.writeDefaultsToHw(hwc);
    DumpDebug1("writeDataToHw");
    calData.writeDataToHw(hwc);
    DumpDebug1("save");
    calData.save();
}
TEST(NegativeTest)
{
    printTitle("NegativeTest");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc("HCVI");
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int const slot(sItr.getSlotId());
        Core::Instrument *instrL(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        HCVICalData &calData(HCVICalData::reference(instrL->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));

        std::cout << "    Case #1: IsValid Test" << std::endl;
        if(slot != 3)
            CHECK_EQUAL(false, calData.isValid()); // Should return false since the calfile for Slot 33/34 does not exist
        //else
        //    CHECK_EQUAL(true, calData.adc.isValid()); // Should return true since calfiles with valid Source data exist for Slots 3
        
        std::cout << "    Case #2: Read Only Mode Save Test" << std::endl;
        // Should throw an exception since trying to save while referencing READONLY_CAL
        CHECK_THROW(calData.save(), LTXC::Cosmos::RuntimeError);

        std::cout << "    Case #3: Factory Mode Test" << std::endl;
        //Should thow an exception since Factory Cal is "Disabled" for VI100
        CHECK_THROW(HCVICalData &calData1(HCVICalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FACTORY_CAL)), LTXC::Cosmos::RuntimeError);
    }
}

TEST(UseDefaults)
{
    printTitle("UseDefaults");
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Resource myRsrcsToTest("Slot3");
    LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);

    // Test setup (will be done in DCV Code)
    HCVICalData &calData(HCVICalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
    int range = 1; // 5V FV Range / 50uA FI Range / Negative Rail
    int chan = 0; // Channel 1 (0-Based)
    double testOffsetC0(0.58);
    double testGainC1(1.25);
    std::vector<double> coeffs1D;
    coeffs1D.push_back((testOffsetC0));
    coeffs1D.push_back((testGainC1));
    coeffs1D.push_back((0));
    coeffs1D.push_back((0));

    Cosmos::ConstArrayOfDouble coeffsMax(&coeffs1D[0], coeffs1D.size(), false); // take ownership of existing array
    calData.dac.fv.accessElement()[range][chan].setDArray(coeffsMax); // Change testpoint to non-default values for fv
    calData.dac.fi.accessElement()[range][chan].setDArray(coeffsMax); // Change testpoint to non-default values for fi

    coeffs1D.clear();
    coeffs1D.push_back((testOffsetC0));
    coeffs1D.push_back((testGainC1));
    Cosmos::ConstArrayOfDouble coeffsGO(&coeffs1D[0], coeffs1D.size(), false); // take ownership of existing array
    calData.rail.accessElement()[0][chan].setDArray(coeffsGO); // Change testpoint to non-default values for pos rail
    calData.rail.accessElement()[1][chan].setDArray(coeffsGO); // Change testpoint to non-default values for neg rail
    
    calData.useDefaults = (1 << HCVICalData::HCVI_FV) | (1 << HCVICalData::HCVI_FI) | (1 << HCVICalData::HCVI_RAILS);; // FV/FI/Rails are defaulted
    calData.save(); // Save the calData to the cal file

    // How the idriver is expected to access/use the useDefaults()
    HCVICalData &calData1(HCVICalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));
    CHECK_EQUAL(1, calData1.useDefaults[HCVICalData::HCVI_FV]); // FV should be defaulted
    CHECK_EQUAL(1, calData1.useDefaults[HCVICalData::HCVI_FI]); // FI should be defaulted
    CHECK_EQUAL(1, calData1.useDefaults[HCVICalData::HCVI_RAILS]); // Rails should be defaulted
    
    const Core::InstrCal::DArray &fv(calData1.dac.fv);
    const Core::InstrCal::DArray &fi(calData1.dac.fi);
    const Core::InstrCal::DArray &rails(calData1.rail);

    Cosmos::ConstArrayOfDouble const calCoeffFv= (calData1.useDefaults[HCVICalData::HCVI_FV]) ? fv.getDefault() : fv.getElement()[range][chan].getDArray();
    Cosmos::ConstArrayOfDouble const calCoeffFi= (calData1.useDefaults[HCVICalData::HCVI_FI]) ? fi.getDefault() : fi.getElement()[range][chan].getDArray();
    Cosmos::ConstArrayOfDouble const calCoeffRailPos= (calData1.useDefaults[HCVICalData::HCVI_RAILS]) ? rails.getDefault() : rails.getElement()[0][chan].getDArray();
    Cosmos::ConstArrayOfDouble const calCoeffRailNeg= (calData1.useDefaults[HCVICalData::HCVI_RAILS]) ? rails.getDefault() : rails.getElement()[1][chan].getDArray();

    // Check that FV/FI/Rails are defaulted
    CHECK_EQUAL(0.0, calCoeffFv[0]);
    CHECK_EQUAL(1.0, calCoeffFv[1]);
    CHECK_EQUAL(0.0, calCoeffFv[2]);
    CHECK_EQUAL(0.0, calCoeffFv[3]);
    CHECK_EQUAL(0.0, calCoeffFi[0]);
    CHECK_EQUAL(1.0, calCoeffFi[1]);
    CHECK_EQUAL(0.0, calCoeffFi[2]);
    CHECK_EQUAL(0.0, calCoeffFi[3]);
    CHECK_EQUAL(0.0, calCoeffRailPos[0]);
    CHECK_EQUAL(1.0, calCoeffRailPos[1]);
    CHECK_EQUAL(0.0, calCoeffRailNeg[0]);
    CHECK_EQUAL(1.0, calCoeffRailNeg[1]);

    // Clear the defaults
    calData1.useDefaults = ~((1 << HCVICalData::HCVI_FV) | 
                            (1 << HCVICalData::HCVI_FI) | 
                            (1 << HCVICalData::HCVI_RAILS));
    Cosmos::ConstArrayOfDouble const calCoeffFv1= (calData1.useDefaults[HCVICalData::HCVI_FV]) ? fv.getDefault() : fv.getElement()[range][chan].getDArray();
    Cosmos::ConstArrayOfDouble const calCoeffFi1= (calData1.useDefaults[HCVICalData::HCVI_FI]) ? fi.getDefault() : fi.getElement()[range][chan].getDArray();
    Cosmos::ConstArrayOfDouble const calCoeffRailPos1= (calData1.useDefaults[HCVICalData::HCVI_RAILS]) ? rails.getDefault() : rails.getElement()[0][chan].getDArray();
    Cosmos::ConstArrayOfDouble const calCoeffRailNeg1= (calData1.useDefaults[HCVICalData::HCVI_RAILS]) ? rails.getDefault() : rails.getElement()[1][chan].getDArray();

    // Check that FV/FI/Rails are not defaulted
    CHECK_EQUAL(testOffsetC0, calCoeffFv1[0]);
    CHECK_EQUAL(testGainC1, calCoeffFv1[1]);
    CHECK_EQUAL(0.0, calCoeffFv1[2]);
    CHECK_EQUAL(0.0, calCoeffFv1[3]);
    CHECK_EQUAL(testOffsetC0, calCoeffFi1[0]);
    CHECK_EQUAL(testGainC1, calCoeffFi1[1]);
    CHECK_EQUAL(0.0, calCoeffFi1[2]);
    CHECK_EQUAL(0.0, calCoeffFi1[3]);
    CHECK_EQUAL(testOffsetC0, calCoeffRailPos1[0]);
    CHECK_EQUAL(testGainC1, calCoeffRailPos1[1]);
    CHECK_EQUAL(testOffsetC0, calCoeffRailNeg1[0]);
    CHECK_EQUAL(testGainC1, calCoeffRailNeg1[1]);
}
TEST(FullElementCoverage)
{
    printTitle("FullElementCoverage");
    double tolerance = 1e-6;
    HCVICalData &calData(HCVICalData::reference(instr2->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

    // 1. Check all default values
    std::cout << "\t\tTest 1: Validate Default Values" << std::endl;
    // ADC MI
    for (int range = 0; range < MAX_MI_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &miCoeffs = calData.adc.mi.getElement()[range][chan].getDArray();
            for (unsigned i = 0; i < miCoeffs.size(); ++i)
            {
                CHECK_CLOSE(calData.adc.mi.getDefault()[i], miCoeffs[i], tolerance);
            }
        }
    }
    // ADC MV
    for (int range = 0; range < MAX_MV_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &mvCoeffs = calData.adc.mv.getElement()[range][chan].getDArray();
            for (unsigned i = 0; i < mvCoeffs.size(); ++i)
            {
                CHECK_CLOSE(calData.adc.mv.getDefault()[i], mvCoeffs[i], tolerance);
            }
        }
    }
    // DAC FI
    for (int range = 0; range < MAX_FI_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &fiCoeffs = calData.dac.fi.getElement()[range][chan].getDArray();
            for (unsigned i = 0; i < fiCoeffs.size(); ++i)
            {
                CHECK_CLOSE(calData.dac.fi.getDefault()[i], fiCoeffs[i], tolerance);
            }
        }
    }
    // DAC FV
    for (int range = 0; range < MAX_FV_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &fvCoeffs = calData.dac.fv.getElement()[range][chan].getDArray();
            for (unsigned i = 0; i < fvCoeffs.size(); ++i)
            {
                CHECK_CLOSE(calData.dac.fv.getDefault()[i], fvCoeffs[i], tolerance);
            }
        }
    }
    // Resistor
    for (int res = 0; res < MAX_RES; ++res)
    {
        CHECK_CLOSE(calData.resistor.getDefault(res), calData.resistor.getElement()[res].getD(), tolerance);
    }
    // Rail
    for (int rail = 0; rail < MAX_RAILS; ++rail)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &railCoeffs = calData.rail.getElement()[rail][chan].getDArray();
            for (unsigned i = 0; i < railCoeffs.size(); ++i)
            {
                CHECK_CLOSE(calData.rail.getDefault()[i], railCoeffs[i], tolerance);
            }
        }
    }

    // 2. Set test values for all elements
    std::cout << "\t\tTest 2: Updating all Elements to Unique Test Values" << std::endl;
    double testValBase = 0.123;
    // ADC MI
    for (int range = 0; range < MAX_MI_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            std::vector<double> vals;
            for (unsigned i = 0; i < calData.adc.mi.getDefault().size(); ++i)
                vals.push_back(testValBase + i + range + chan);
            Cosmos::ConstArrayOfDouble arr(&vals[0], vals.size(), false);
            calData.adc.mi.accessElement()[range][chan].setDArray(arr);
        }
    }
    // ADC MV
    for (int range = 0; range < MAX_MV_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            std::vector<double> vals;
            for (unsigned i = 0; i < calData.adc.mv.getDefault().size(); ++i)
                vals.push_back(testValBase + 10 + i + range + chan);
            Cosmos::ConstArrayOfDouble arr(&vals[0], vals.size(), false);
            calData.adc.mv.accessElement()[range][chan].setDArray(arr);
        }
    }
    // DAC FI
    for (int range = 0; range < MAX_FI_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            std::vector<double> vals;
            for (unsigned i = 0; i < calData.dac.fi.getDefault().size(); ++i)
                vals.push_back(testValBase + 20 + i + range + chan);
            Cosmos::ConstArrayOfDouble arr(&vals[0], vals.size(), false);
            calData.dac.fi.accessElement()[range][chan].setDArray(arr);
        }
    }
    // DAC FV
    for (int range = 0; range < MAX_FV_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            std::vector<double> vals;
            for (unsigned i = 0; i < calData.dac.fv.getDefault().size(); ++i)
                vals.push_back(testValBase + 30 + i + range + chan);
            Cosmos::ConstArrayOfDouble arr(&vals[0], vals.size(), false);
            calData.dac.fv.accessElement()[range][chan].setDArray(arr);
        }
    }
    // Resistor
    for (int res = 0; res < MAX_RES; ++res)
    {
        calData.resistor.accessElement()[res].setD(testValBase + 40 + res);
    }
    // Rail
    for (int rail = 0; rail < MAX_RAILS; ++rail)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            std::vector<double> vals;
            for (unsigned i = 0; i < calData.rail.getDefault().size(); ++i)
                vals.push_back(testValBase + 50 + i + rail + chan);
            Cosmos::ConstArrayOfDouble arr(&vals[0], vals.size(), false);
            calData.rail.accessElement()[rail][chan].setDArray(arr);
        }
    }
    calData.save();

    // 3. Reload and verify test values
    HCVICalData &calData2(HCVICalData::reference(instr2->getInstrInfo(), LTXC::Core::InstrCal::READONLY_CAL));
    std::cout << "\t\tTest 3: Reload and Verify Test Values" << std::endl;
    // ADC MI
    for (int range = 0; range < MAX_MI_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &miCoeffs = calData2.adc.mi.getElement()[range][chan].getDArray();
            for (unsigned i = 0; i < miCoeffs.size(); ++i)
            {
                CHECK_CLOSE(testValBase + i + range + chan, miCoeffs[i], tolerance);
            }
        }
    }
    // ADC MV
    for (int range = 0; range < MAX_MV_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &mvCoeffs = calData2.adc.mv.getElement()[range][chan].getDArray();
            for (unsigned i = 0; i < mvCoeffs.size(); ++i)
            {
                CHECK_CLOSE(testValBase + 10 + i + range + chan, mvCoeffs[i], tolerance);
            }
        }
    }
    // DAC FI
    for (int range = 0; range < MAX_FI_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &fiCoeffs = calData2.dac.fi.getElement()[range][chan].getDArray();
            for (unsigned i = 0; i < fiCoeffs.size(); ++i)
            {
                CHECK_CLOSE(testValBase + 20 + i + range + chan, fiCoeffs[i], tolerance);
            }
        }
    }
    // DAC FV
    for (int range = 0; range < MAX_FV_RANGES; ++range)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &fvCoeffs = calData2.dac.fv.getElement()[range][chan].getDArray();
            for (unsigned i = 0; i < fvCoeffs.size(); ++i)
            {
                CHECK_CLOSE(testValBase + 30 + i + range + chan, fvCoeffs[i], tolerance);
            }
        }
    }
    // Resistor
    for (int res = 0; res < MAX_RES; ++res)
    {
        CHECK_CLOSE(testValBase + 40 + res, calData2.resistor.getElement()[res].getD(), tolerance);
    }
    // Rail
    for (int rail = 0; rail < MAX_RAILS; ++rail)
    {
        for (int chan = 0; chan < NUM_CHANNELS_PER_BOARD_HCVI; ++chan)
        {
            const Cosmos::ConstArrayOfDouble &railCoeffs = calData2.rail.getElement()[rail][chan].getDArray();
            for (unsigned i = 0; i < railCoeffs.size(); ++i)
            {
                CHECK_CLOSE(testValBase + 50 + i + rail + chan, railCoeffs[i], tolerance);
            }
        }
    }
}
