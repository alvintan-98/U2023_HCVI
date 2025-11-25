/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests all the functionality of the pd3x vi driver.
// EUT requires a unison_config with at least 2 PD3x boards.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "vi/pd3x/pd3xDriver.h"
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "vi/diag/VIDiag.h"

#define ENABLE_NegativeTests               1
#define ENABLE_ForceV                      1
#define ENABLE_ForceI                      1
#define ENABLE_StartMeasureSync            1
#define ENABLE_MeasureIRange               1

using namespace LTXC;
using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace UTL;

namespace {
    UTL_DRIVER_MANAGER* dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());

    //--------------------------------------------------------------------------------
    // This section has the utility functions for the test tracing
    //--------------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t end = colons - begin;
        return prettyFunction.substr(begin, end);
    }

    //--------------------------------------------------------------------------
    class TestMsg 
    {
    private:
        const std::string _test;
        const LTXC::Cosmos::CpuTickTime startTime;

    public:
        TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "Elapsed time = " << LTXC::Cosmos::CpuTickTime().time(startTime) << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    //------------------------------------------------------------------------------
    bool isSim()
    {
        static bool isSim =  LTXC::Core::TesterBusIf().isSimMode();
        return isSim;
    }

    //--------------------------------------------------------------------------------
    // This section has the utility functions set and read the PPMU registers
    //--------------------------------------------------------------------------------

    void readPmuIForce(
        const PinML & pins,
        FloatM1D & forceM1D,
        FloatM1D & vClampLoM1D,
        FloatM1D & vClampHiM1D)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
        utl_IRWFloatM1DIter vClampLoM1DItr(vClampLoM1D, pinItr);
        utl_IRWFloatM1DIter vClampHiM1DItr(vClampHiM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            const int iForceHw(reg.read(PE_FI_REF));
            *forceM1DItr = convertSignInt2Double(iForceHw, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL);
            *vClampHiM1DItr = convertSignInt2Double(reg.read(PE_VCH_REF), PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL); 
            *vClampLoM1DItr = convertSignInt2Double(reg.read(PE_VCL_REF), PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL);
#if 0
            std::cout << "readPmuIForce: iForce=" << (*forceM1DItr)
                << ", vClampHi=" << (*vClampHiM1DItr)
                << ", vClampLo=" << (*vClampLoM1DItr)
                << ", iForceHw=0x" << std::hex << iForceHw
                << ", PE_FI_REF_VAL=0x" << PE_FI_REF_VAL)
                << ", vClampHiHw=0x" << reg.read(PE_VCH_REF)
                << ", vClampLoHw=0x" << reg.read(PE_VCL_REF) << std::dec
                << ", iForceLsb=" << PE_FI_REF_VAL_LSB
                << std::endl;
#endif
        }
    }

    void readPmuIrange(const PinML & pins, FloatM1D & mrangeM1D)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter mrangeM1DItr(mrangeM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            int const rangeBit((reg.read(PE_RNG) & PE_RNG_MI) >> PE_RNG_MI_OFFSET);
            if (rangeBit == BIT_MI_RANGE_4uA)
                *mrangeM1DItr = MI_RANGE_4uA;
            else if (rangeBit == BIT_MI_RANGE_40uA)
                *mrangeM1DItr = MI_RANGE_40uA;
            else if (rangeBit == BIT_MI_RANGE_400uA)
                *mrangeM1DItr = MI_RANGE_400uA;
            else
                *mrangeM1DItr = MI_RANGE_4mA;
#if 0
            std::cout << "readPmuIrange: miRange=" << *mrangeM1DItr
                << ", rangehw=0x" << std::hex << (reg.read(PE_RNG) & PE_RNG_MI) << std::dec
                << std::endl;
#endif
        }
    }

} // namespace

//----------------------------------------------------------------------------
// Check the default compliance mode per slot.
TEST(GlobalInit)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    PinML pins("pgAll");
    CHECK(pins.Valid());
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    ComplianceModeM1D cMode(iPins.GetNumPins());
    RuntimeManager::Reference().getComplianceMode(iPins, cMode);
    CHECK_EQUAL(COMPLIANCE_MODE_12p5V, cMode); 

    // Set to high accuracy mode before using 6.25V range
    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viPD3xEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viPD3xEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
#if ENABLE_NegativeTests
TEST(NegativeTests)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    PinML pins("pgAll");
    CHECK(pins.Valid());

    // Force
    VIDIAG.ForceVDCV(pins, 12.55); // ErrMsg5
    CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
    VIDIAG.ForceVDCV(pins, 12.0, 12.6); // ErrMsg7
    CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
    VIDIAG.ForceIDCV(pins, 4.48e-3); // ErrMsg33, ErrMsg35
    CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
    VIDIAG.ForceIDCV(pins, 4.4e-3, 4.32e-3); // ErrMsg33
    CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    VIDIAG.ForceIDCV(pins, -4.4e-3, -4.32e-3); // ErrMsg33
    CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    {
        FloatM1D iForce(pins.GetNumPins(), 4.48e-3);
        FloatM1D iRange(pins.GetNumPins(), 4.32e-3);
        iForce[SITE_1][1] = 3e-3;
        iRange[SITE_1][1] = 4e-3;
        VIDIAG.ForceIDCV(pins, iForce, iRange); // ErrMsg34
        CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
        CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    }
    {
        FloatM1D iForce(pins.GetNumPins(), -4.48e-3);
        FloatM1D iRange(pins.GetNumPins(), -4.32e-3);
        iForce[SITE_1][1] = 3e-3;
        iRange[SITE_1][1] = 4e-3;
        VIDIAG.ForceIDCV(pins, iForce, iRange); // ErrMsg34
        CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
        CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    }
    VIDIAG.ForceIDCV(pins, 4.24e-3, 4.4e-3); // ErrMsg35
    CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    VIDIAG.ForceIDCV(pins, -4.24e-3, -4.4e-3); // ErrMsg35
    CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    {
        FloatM1D iForce(pins.GetNumPins(), 4.16e-3);
        FloatM1D iRange(pins.GetNumPins(), 4.48e-3);
        iForce[SITE_1][1] = 3e-3;
        iRange[SITE_1][1] = 4e-3;
        VIDIAG.ForceIDCV(pins, iForce, iRange); // ErrMsg36
        CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
        CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    }
    {
        FloatM1D iForce(pins.GetNumPins(), -4.16e-3);
        FloatM1D iRange(pins.GetNumPins(), -4.48e-3);
        iForce[SITE_1][1] = 3e-3;
        iRange[SITE_1][1] = 4e-3;
        VIDIAG.ForceIDCV(pins, iForce, iRange); // ErrMsg36
        CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
        CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    }
    VIDIAG.ForceIDCV(pins, 4.24e-3, 4.16e-3); // ErrMsg31: must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
    VIDIAG.ForceIDCV(pins, -4.24e-3, -4.16e-3); // ErrMsg31: must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
    {
        FloatM1D iForce(pins.GetNumPins(), 4.16e-3);
        FloatM1D iRange(pins.GetNumPins(), 4.08e-3);
        iForce[SITE_1][1] = 3e-3;
        iRange[SITE_1][1] = 4e-3;
        VIDIAG.ForceIDCV(pins, iForce, iRange); // ErrMsg32
        CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
        CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    }
    {
        FloatM1D iForce(pins.GetNumPins(), -4.16e-3);
        FloatM1D iRange(pins.GetNumPins(), -4.08e-3);
        iForce[SITE_1][1] = 3e-3;
        iRange[SITE_1][1] = 4e-3;
        VIDIAG.ForceIDCV(pins, iForce, iRange); // ErrMsg32
        CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
        CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
    }

    // Clamps 
    VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, 4.24e-3, 4.4e-3, -4.32e-3); // ErrMsg14
    CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
    VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, 4.24e-3, 4.32e-3, -4.4e-3); // ErrMsg14
    CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
    VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, 4.24e-3, -4.32e-3, 4.32e-3); // ErrMsg15
    CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
    VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, 4.24e-3, 4.48e-3, -4.48e-3); // ErrMsg16
    CHECK_CLOSE(-DEF_ICLAMP, VI.GetClampImin(pins), 1e-10);
    {
        FloatM1D vForce(pins.GetNumPins(), 0.0);
        FloatM1D vRange(pins.GetNumPins(), 12.5);
        FloatM1D iClampMax(pins.GetNumPins(), 4.48e-3);
        FloatM1D iClampMin(pins.GetNumPins(), -4.32e-3);
        iClampMax[SITE_1][1] = 4.24e-3;
        iClampMin[SITE_1][1] = -4.24e-3;
        VIDIAG.ForceDCV(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin); // ErrMsg17
        CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
    }
    {
        FloatM1D vForce(pins.GetNumPins(), 0.0);
        FloatM1D vRange(pins.GetNumPins(), 12.5);
        FloatM1D iClampMax(pins.GetNumPins(), 4.32e-3);
        FloatM1D iClampMin(pins.GetNumPins(), -4.48e-3);
        iClampMax[SITE_1][1] = 4.24e-3;
        iClampMin[SITE_1][1] = -4.24e-3;
        VIDIAG.ForceDCV(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin); // ErrMsg17
        CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
    }
    {
        FloatM1D vForce(pins.GetNumPins(), 0.0);
        FloatM1D vRange(pins.GetNumPins(), 12.5);
        FloatM1D iClampMax(pins.GetNumPins(), -4.32e-3);
        FloatM1D iClampMin(pins.GetNumPins(), 4.32e-3);
        iClampMax[SITE_1][1] = 4.24e-3;
        iClampMin[SITE_1][1] = -4.24e-3;
        VIDIAG.ForceDCV(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin); // ErrMsg18
        CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
    }
    {
        FloatM1D vForce(pins.GetNumPins(), 0.0);
        FloatM1D vRange(pins.GetNumPins(), 12.5);
        FloatM1D iClampMax(pins.GetNumPins(), 4.64e-3);
        FloatM1D iClampMin(pins.GetNumPins(), -4.64e-3);
        iClampMax[SITE_1][1] = 4.24e-3;
        iClampMin[SITE_1][1] = -4.24e-3;
        VIDIAG.ForceDCV(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin); // ErrMsg19
        CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
    }
    {
        const int numPins(pins.GetNumPins());
        VIMeasureModeM1D modeM1D    (numPins, VI_MEASURE_AVERAGE);
        FloatM1D         rangeM1D   (numPins, 12.5);
        UnsignedM1D      samplesM1D (numPins, 4);
        FloatM1D         delayM1D   (numPins, 10e-6);
        ConnectStateM1D  trigConnectStateM1D(numPins, CONNECT_ON);
        trigConnectStateM1D[SITE_1][1] = CONNECT_OFF;
        UnsignedM1D      syncLinesM1D (numPins, 1);

        VIDIAG.StartMeasureSync( // ErrMsg43
            pins,
            VI_MEASURE_V,
            modeM1D,
            rangeM1D,
            samplesM1D,
            delayM1D,
            VI_TRIGGER_START,
            trigConnectStateM1D,
            syncLinesM1D);
    }
}
#endif

// Test the ForceV/ClampsI routines
#if ENABLE_ForceV
TEST(ForceV)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    PinML pins("pgAll");
    CHECK(pins.Valid());
    utl_IPinML iPins = UTL_GetInternalPinML(pins);

    int const forceControlLen(6);
    VIForceControlS forceControls[forceControlLen] = {
        VI_FORCE_APPLY,
        VI_FORCE_CONNECT,
        VI_FORCE_ENABLE,
        VI_FORCE_REMOVE,
        VI_FORCE_DISABLE,
        UTL_VOID};

    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID;

    enum { cpmSize = 2, vrangeLen = 4, iclampLen = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double vforces[cpmSize][vrangeLen] = {{ -11.5, 0.0,  11.5, 7.0  }, { 12.5, 0.0,  23.5, 16.5 }};
    const double vranges[cpmSize][vrangeLen] = {{ -11.6, 0.1,  11.6, 7.1  }, { 12.7, 0.2,  23.7, 16.7 }};
    const double vrangeshw[cpmSize] = { 12.5, 25.0     };
    const double iclamps[iclampLen] = { 2.7e-3, 4.32e-3 };
    const double imRange(3.5e-3);

    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    for (int cpmIdx(0); cpmIdx < cpmSize; ++cpmIdx) {
        const ComplianceModeS cpm(cpms[cpmIdx]);
        if (runtimeManager.setComplianceMode(iPins, cpm))
            VI.Initialize(pins);

        double const vrangehw(vrangeshw[cpmIdx]);

        // Seq 1:

        // Test forcing voltage for scalar values

        for (int vdx = 0; vdx < vrangeLen; ++vdx) {
            double const force(vforces[cpmIdx][vdx]);
            double const vrange(vranges[cpmIdx][vdx]);

            for (int idx = 0; idx < iclampLen; ++idx) {
                // test normal VI.ForceV API for GCOV when switching compliance mode
                VI.ForceV(pins, force, vrange);
                CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
                CHECK_EQUAL(force, VI.GetForceV(pins));
                CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
                VI.ForceV(pins, 0.0);
                CHECK_EQUAL(0.0, VI.GetForceV(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
                VIDIAG.ForceDCV(pins, VI_FORCE_V, force, vrange, iclamps[idx]);
                CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
                CHECK_EQUAL(force, VI.GetForceV(pins));
                CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
                CHECK_EQUAL(iclamps[idx], VI.GetClampImax(pins));
                CHECK_EQUAL(-iclamps[idx], VI.GetClampImin(pins));

                for (int jdx = 0; jdx < iclampLen; ++jdx) {
                    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                    VIDIAG.ForceDCV(pins, VI_FORCE_V, force, vrange, iclamps[jdx], -iclamps[jdx]);
                    CHECK_EQUAL(force, VI.GetForceV(pins));
                    CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
                    CHECK_EQUAL(iclamps[jdx], VI.GetClampImax(pins));
                    CHECK_EQUAL(-iclamps[jdx], VI.GetClampImin(pins));

                    for (int kdx = 0; kdx < forceControlLen; ++kdx) {
                        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
                        VIDIAG.ForceDCV(
                            pins,
                            VI_FORCE_V,
                            force,
                            vrange, // voltage force range
                            imRange, // current measure range
                            iclamps[idx],
                            -iclamps[idx],
                            forceControls[kdx]);
                        CHECK_EQUAL(force, VI.GetForceV(pins));
                        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
                        CHECK_EQUAL(iclamps[idx], VI.GetClampImax(pins));
                        CHECK_EQUAL(-iclamps[idx], VI.GetClampImin(pins));
                    }
                    // restore back the default values before the next loop
                    VIDIAG.ForceDCV(
                        pins,
                        VI_FORCE_V,
                        force,
                        vrangehw, // voltage force range
                        DEF_MI_RANGE, // current measure range
                        DEF_ICLAMP,
                        -DEF_ICLAMP,
                        forceControls[0]);
                }
            }
        }

        // Seq 2:
        // Test forcing voltage for multisite values

        FloatM1D vforceM1D(pins.GetNumPins());
        FloatM1D vrangeM1D(pins.GetNumPins());
        FloatM1D irangeM1D(pins.GetNumPins());
        FloatM1D iclampM1D(pins.GetNumPins());
        vforceM1D[SITE_1] = cpm == COMPLIANCE_MODE_12p5V ? -11.5 : 1.5;
        vforceM1D[SITE_2] = cpm == COMPLIANCE_MODE_12p5V ?  11.5 : 23.5;

        vrangeM1D[SITE_1] = cpm == COMPLIANCE_MODE_12p5V ? 12.4 : 10.5;
        vrangeM1D[SITE_2] = cpm == COMPLIANCE_MODE_12p5V ? 11.9 : 24.5;

        irangeM1D[SITE_1] = 2.4e-3;
        irangeM1D[SITE_2] = 2.5e-3;

        iclampM1D[SITE_1] = 3.92e-3;
        iclampM1D[SITE_2] = 4.31e-3;
        VIForceControlS forceControl(VI_FORCE_APPLY);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
        CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
        VIDIAG.ForceDCV(pins, VI_FORCE_V, DEF_VOLTAGE, MAX_FV_RANGE_CPM_12p5V, DEF_ICLAMP);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
        CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
        VIDIAG.ForceDCV(pins, VI_FORCE_V, DEF_VOLTAGE, MAX_FV_RANGE_CPM_12p5V, DEF_ICLAMP);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
        VIDIAG.ForceDCV(
            pins,
            VI_FORCE_V,
            vforceM1D,
            vrangeM1D, // voltage force range
            irangeM1D, // current measure range
            iclampM1D,
            -iclampM1D,
            forceControl);
        CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    }
    // restore the default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);
}
#endif

// Test the ForceI/ClampsV routines
#if ENABLE_ForceI
TEST(ForceI)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    PinML pins("pgAll");
    CHECK(pins.Valid());
    utl_IPinML iPins = UTL_GetInternalPinML(pins);

    int const forceControlLen(6);
    VIForceControlS forceControls[forceControlLen] = {
        VI_FORCE_APPLY,
        VI_FORCE_CONNECT,
        VI_FORCE_ENABLE,
        VI_FORCE_REMOVE,
        VI_FORCE_DISABLE,
        UTL_VOID};

    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID;

    enum { cpmSize = 2, irangeLen = 3 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    double iforces[irangeLen] =      {-4.3e-3, 4.3e-3,  3e-3 };
    double irangeshw[irangeLen] =    { 4.32e-3,  4.31e-3,  MAX_FI_RANGE};
    double expectForces[irangeLen] = {-4.3e-3, 4.3e-3,  3e-3 };
    double expectRanges[irangeLen] = { 4e-3,    4e-3,     4e-3 };

    const double defVclampsMax[cpmSize] = {  12.5,  25.0 };
    const double defVclampsMin[cpmSize] = { -12.5, -2.0  };
    const double defVranges[cpmSize]    = {  12.5,  25.0 };

    RuntimeManager &runtimeManager(RuntimeManager::Reference());
    for (int cpmIdx(0); cpmIdx < cpmSize; ++cpmIdx) {
        const ComplianceModeS cpm(cpms[cpmIdx]);
        if (runtimeManager.setComplianceMode(iPins, cpm))
            VI.Initialize(pins);

        const double defVclampMax(defVclampsMax[cpmIdx]);
        const double defVclampMin(defVclampsMin[cpmIdx]);
        const double defVrange(defVranges[cpmIdx]);

        // Test forcing current for scalar values

        for (int idx = 0; idx < irangeLen; ++idx) {
            double force = iforces[idx];
            double rangehw = irangeshw[idx];
            double expectForce = expectForces[idx];
            double expectRange = expectRanges[idx];

            // Test SetClampsV and ForceI(PinML, FloatM1D)
            VI.SetClampsV(pins, defVclampMax, defVclampMin);
            VIDIAG.ForceIDCV(pins, force, rangehw);
            CHECK_EQUAL(expectForce, VI.GetForceI(pins));
            CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            CHECK_EQUAL(defVclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(defVclampMin, VI.GetClampVmin(pins));

            int const numPins(pins.GetNumPins());
            FloatM1D iForceReadM1D(numPins);
            FloatM1D vClampLoReadM1D(numPins);
            FloatM1D vClampHiReadM1D(numPins);
            readPmuIForce(pins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
            CHECK_CLOSE(force, iForceReadM1D, PE_FI_REF_VAL_LSB);
            CHECK_CLOSE(defVclampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
            CHECK_CLOSE(defVclampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);

            // Test SetClampsV and ForceI (PinML, FloatM1D)
            double vclampMax(cpm == COMPLIANCE_MODE_12p5V ? 7.5 : 15.5);
            double vclampMin(cpm == COMPLIANCE_MODE_12p5V ? -11.5 : -1.5);
            VI.SetClampsV(pins, vclampMax, UTL_VOID);
            VIDIAG.ForceIDCV(pins, force, rangehw);
            CHECK_EQUAL(expectForce, VI.GetForceI(pins));
            CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(defVclampMin, VI.GetClampVmin(pins));

            // Test SetClampsV and ForceI (PinML, FloatM1D)
            VI.SetClampsV(pins, UTL_VOID, vclampMin);
            VIDIAG.ForceIDCV(pins, force, rangehw);
            CHECK_EQUAL(expectForce, VI.GetForceI(pins));
            CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

            // Test SetClampsV and ForceI (PinML, FloatM1D)
            VI.SetClampsV(pins, utlVoidM1D, utlVoidM1D);
            VIDIAG.ForceIDCV(pins, force, rangehw);
            CHECK_EQUAL(expectForce, VI.GetForceI(pins));
            CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

            if (force) { // no need to test -0, it is the same as 0
                VIDIAG.ForceIDCV(pins, -force);
                CHECK_EQUAL(-expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            }

            for (int vdx = 1; --vdx >= 0;) { // inverse: no clampV restore
                int jdx = (vdx == 0 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
                force = iforces[jdx];
                rangehw = irangeshw[jdx];
                double expectForce = expectForces[jdx];
                double expectRange = expectRanges[jdx];

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
                vclampMax = cpm == COMPLIANCE_MODE_12p5V ? 6.5 : 1.8;
                vclampMin = cpm == COMPLIANCE_MODE_12p5V ? -6.5 : -1.8;
                double const ifrange(force >= 0.0 ? (force + 10e-9) : (force - 10e-9));
                VIDIAG.ForceDCV(pins, VI_FORCE_I, force, ifrange, vclampMax);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                vclampMax = cpm == COMPLIANCE_MODE_12p5V ? 5.5 : 13.5;
                vclampMin = cpm == COMPLIANCE_MODE_12p5V ? -10.5 : -1.0;
                VIDIAG.ForceDCV(pins, VI_FORCE_I, force, ifrange, vclampMax, vclampMin);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                vclampMax = cpm == COMPLIANCE_MODE_12p5V ? 4.5 : 12.5;
                VIDIAG.ForceDCV(pins, VI_FORCE_I, force, ifrange, vclampMax, UTL_VOID);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                vclampMin = cpm == COMPLIANCE_MODE_12p5V ? -9.5 : -0.5;
                VIDIAG.ForceDCV(pins, VI_FORCE_I, force, ifrange, UTL_VOID, vclampMin);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                VIDIAG.ForceDCV(pins, VI_FORCE_I, force, ifrange, UTL_VOID, UTL_VOID);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                vclampMax = cpm == COMPLIANCE_MODE_12p5V ? 11.5 : 24.5;
                for (int kdx = 0; kdx < forceControlLen; ++kdx) {
                    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
                    VIDIAG.ForceDCV(
                        pins,
                        VI_FORCE_I,
                        force,
                        ifrange, // current force range
                        3.5,     // voltage measure range
                        vclampMax,
                        UTL_VOID,
                        forceControls[kdx]);

                    CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                    CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                    CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                    CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));
                }
            }
        }

        // Test forcing current for multsite values

        int const numOfPins(pins.GetNumPins());
        FloatM1D iforceM1D(numOfPins);
        FloatM1D irangeM1D(numOfPins);
        FloatM1D vrangeM1D(numOfPins);
        FloatM1D vclampM1D(numOfPins);
        iforceM1D[SITE_1] = -4.24e-3;
        iforceM1D[SITE_2] = 4.28e-3;

        irangeM1D[SITE_1] = 4.3e-3;
        irangeM1D[SITE_2] = 4.32e-3;

        vrangeM1D[SITE_1] = defVrange;
        vrangeM1D[SITE_2] = defVrange;

        vclampM1D[SITE_1] = cpm == COMPLIANCE_MODE_12p5V ? 11.6 : 1.6;
        vclampM1D[SITE_2] = cpm == COMPLIANCE_MODE_12p5V ? 11.9 : 1.9;
        FloatM1D iExpectForceM1D(numOfPins);
        FloatM1D iExpectRangeM1D(numOfPins);
        iExpectForceM1D[SITE_1] = -4.24e-3;
        iExpectForceM1D[SITE_2] = 4.28e-3;

        iExpectRangeM1D[SITE_1] = MAX_FI_RANGE;
        iExpectRangeM1D[SITE_2] = MAX_FI_RANGE;
        VIForceControlS forceControl(VI_FORCE_APPLY);

        // Test ForceI(PinML, FloatM1D, FloatM1D)
        VI.SetClampsV(pins, vclampM1D, -vclampM1D);
        VIDIAG.ForceIDCV(pins, iforceM1D);
        CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
        CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
        CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));
        VIDIAG.ForceIDCV(pins, DEF_CURRENT);
        VI.SetClampsV(pins, vclampM1D, -vclampM1D);

        // Test ForceI(PinML, FloatM1D, FloatM1D)
        VIDIAG.ForceIDCV(pins, iforceM1D, irangeM1D);
        CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
        CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
        VIDIAG.ForceIDCV(pins, DEF_CURRENT, DEF_FI_RANGE);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        // Cannot test this VI statement since the vclamp is not symetrical
        //VIDIAG.ForceDCV(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D, -vclampM1D);
        CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
        CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
        CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
        VIDIAG.ForceDCV(
            pins,
            VI_FORCE_I,
            iforceM1D,
            irangeM1D, // voltage force range
            vrangeM1D, // current measure range
            vclampM1D,
            -vclampM1D,
            forceControl);
        CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
        CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
        CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

        VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, defVrange, MAX_ICLAMP);
        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    }
    // restore the default compliance mode
    if (runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V))
        VI.Initialize(pins);
}
#endif

#if ENABLE_StartMeasureSync
TEST(StartMeasureSync)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    PinML pins("pgAll");
    CHECK(pins.Valid());

    const int numPins(pins.GetNumPins());
    VIMeasureModeM1D modeM1D    (numPins, VI_MEASURE_AVERAGE);
    FloatM1D         rangeM1D   (numPins, 12.5);
    UnsignedM1D      samplesM1D (numPins, 4);
    FloatM1D         delayM1D   (numPins, 10e-6);
    ConnectStateM1D  trigConnectStateM1D(numPins, CONNECT_ON);
    UnsignedM1D      syncLinesM1D (numPins, 1);

    VIDIAG.StartMeasureSync(
        pins,
        VI_MEASURE_V,
        modeM1D,
        rangeM1D,
        samplesM1D,
        delayM1D,
        VI_TRIGGER_START,
        trigConnectStateM1D,
        syncLinesM1D);

    trigConnectStateM1D = CONNECT_OFF;
    VIDIAG.StartMeasureSync(
        pins,
        VI_MEASURE_V,
        modeM1D,
        rangeM1D,
        samplesM1D,
        delayM1D,
        VI_TRIGGER_START,
        trigConnectStateM1D,
        syncLinesM1D);

    
    modeM1D = VI_MEASURE_SAMPLES;
    trigConnectStateM1D = CONNECT_ON;
    VIDIAG.StartMeasureSync(
        pins,
        VI_MEASURE_V,
        modeM1D,
        rangeM1D,
        samplesM1D,
        delayM1D,
        VI_TRIGGER_STEP,
        trigConnectStateM1D,
        syncLinesM1D);

    trigConnectStateM1D = CONNECT_OFF;
    VIDIAG.StartMeasureSync(
        pins,
        VI_MEASURE_V,
        modeM1D,
        rangeM1D,
        samplesM1D,
        delayM1D,
        VI_TRIGGER_STEP,
        trigConnectStateM1D,
        syncLinesM1D);
}
#endif

// Test the mi range that will not be changed to follow the fi range (4mA) in the FI mode
// when using the diag API (StartMeasureDCV()).
#if ENABLE_MeasureIRange
TEST(MeasureIRange)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    PinML pins("pgAll");
    CHECK(pins.Valid());

    const int numPins(pins.GetNumPins());
    FloatM1D miRangeM1D(numPins, 0.0);
    FloatM1D measM1D(numPins, 0.0);
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID;

    VI.InitializeMeasure(pins);
    VI.Disconnect(pins);
    VI.ForceV(pins, 0.0);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

    // set the mi range to 400uA in the FV mode
    double miRange(400e-6);
    const double measDelay(10e-6);
    const int sample(16);
    VIDIAG.StartMeasureDCV(
        pins,
        VI_MEASURE_I,
        VI_MEASURE_AVERAGE,
        miRange,
        sample,
        measDelay);
    VI.Wait(pins);
    CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
    readPmuIrange(pins, miRangeM1D);
    CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
    VI.SetMeasureSamples(pins, sample);

    // go to FIMI mode and mi range is still 400uA
    VIDIAG.ForceIDCV(pins, 0.0);
    VI.SetClampsV(pins, 12.5, -12.5);
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
    readPmuIrange(pins, miRangeM1D);
    CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));

    // In Diag, check if mi range can be changed to other range (40uA) besides 4mA in FI mode
    miRange = 40e-6;
    VIDIAG.StartMeasureDCV(
        pins,
        VI_MEASURE_I,
        VI_MEASURE_AVERAGE,
        miRange,
        sample,
        measDelay);
    VI.Wait(pins);
    CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
    readPmuIrange(pins, miRangeM1D);
    CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(pins, measM1D, utlVoidM1D);
    CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
    readPmuIrange(pins, miRangeM1D);
    CHECK_CLOSE(miRange, miRangeM1D, 1e-10);

    // do start measure using 4uA mi range in the FI mode
    miRange = 4e-6;
    VIDIAG.StartMeasureDCV(
        pins,
        VI_MEASURE_I,
        VI_MEASURE_AVERAGE,
        miRange,
        sample,
        measDelay);
    CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
    readPmuIrange(pins, miRangeM1D);
    CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
    VI.ReadMeasureAverage(pins, measM1D, utlVoidM1D);

    // go to FVMI mode and mi range should still be 4uA
    VIDIAG.ForceVDCV(pins, 0.0);
    VI.SetClampsI(pins, MAX_ICLAMP);
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
    readPmuIrange(pins, miRangeM1D);
    CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    VI.ReadMeasureAverage(pins, measM1D, utlVoidM1D);
}
#endif
