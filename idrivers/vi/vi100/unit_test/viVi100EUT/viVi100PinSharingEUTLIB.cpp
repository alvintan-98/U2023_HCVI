/************************************************************************* \
* (c) Copyright 2024-, Cohu Inc.                                          *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viVi100PinSharingEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "../viVi100UT.h"

using namespace VI100_VI_UT;
using namespace LTXC::PHX_VI100;
using namespace SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

// Test blocks that can be disabled
#define TEST_API_ORIENTED                   1
#define TEST_NON_SCALAR_SIMULATED_VALUES    1
#define TEST_NEGATIVE_ADAPTERBOARD          1 // This test should be the last

//------------------------------------------------------------------------------
// Check Adapterboard
//------------------------------------------------------------------------------
TEST(Adapterboard)
{
    PrintTestName();

    // Check if the current active adapterboard is the one needed and set it active if necessary
    const StringS needAdapterboard("AdapterBoard_resource_sharing_lb");
    StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
    const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
    CHECK(desiredAdapterboard.Valid());
    if ( !desiredAdapterboard.Valid() ) {
        VERBOSE_TEXT(std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl);
        return;
    }
    if ( activeAdapterboard != needAdapterboard ) {
        SetActiveAdapterboard(needAdapterboard);
        activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
        if ( activeAdapterboard != desiredAdapterboard.GetName() ) {
            VERBOSE_TEXT(std::cout << "Aborting - Failed to activate required Adapterboard " << needAdapterboard << std::endl);
            return;
        }
    }

    // FIXME: InitInstanceMap(); // Do not by-pass this call (calls UTL_DRIVER_EVENT_PROGRAM_PINMAP)

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, keep the same behavior as HUT,
    // no need to set FCM_CSR.CAL_BYPASS back to 0 after running EUT, because simulator restarts every time.
    LTXC::VI100_SUP_LIB::enableCalBypass();
}

#if TEST_API_ORIENTED
//------------------------------------------------------------------------------
// Test the full sites sharing pins with different APIs.
//------------------------------------------------------------------------------
TEST(APIOriented)
{
    PrintTestName();

    const PinML pinsA      ("full_sharing_pin_A"  );
    const PinML pinsB      ("full_sharing_pin_B"  );
    const PinML pins       ("All_full_sharing_pin");
    const PinML pgMasterA  ("GangableMaster_A"    );
    const PinML pgMasterB  ("GangableMaster_B"    );
    const PinML pgMasterAB ("GangableMaster_AB"   );
    const PinML pinsSlaveA ("GangableSlave_A"     );
    const PinML pinsSlaveB ("GangableSlave_B"     );
    const PinML pinsSlaveAB("GangableSlave_AB"    );

    struct TestPinShareStruct
    {
        const PinML& pinsA;
        const PinML& pinsB;
        const PinML& pins;
        const int    gangFactor;

        TestPinShareStruct(const PinML& pinsA, const PinML& pinsB, const PinML& pins, const int gangFactor) :
            pinsA(pinsA), pinsB(pinsB), pins(pins), gangFactor(gangFactor){}
    };

    const std::vector<TestPinShareStruct> allTestPins = {
        // pinsA           pinsB         pins  gangFactor
        {  pinsA,          pinsB,        pins,          1  },
        {  pgMasterA,  pgMasterB,  pgMasterAB,          2  },
    };

    constexpr unsigned regFVMode(1);
    constexpr unsigned regFIMode(0);
    constexpr double forceV(1.5);
    constexpr double forceVRng(2.5);
    constexpr double measVRng(2.5);
    constexpr double measIRng(500e-6);
    constexpr double clampImax(0.0);
    constexpr double clampImin(0.0);
    constexpr double forceI(500e-6);
    constexpr double forceIRng(500e-6);
    constexpr double clampVmax(0.0);
    constexpr double clampVmin(0.0);
    constexpr uint32_t regFVRNG2p5V (1);
    constexpr uint32_t regMVRNG2p5V (1);
    constexpr uint32_t regFIRNGI500UA(3);
    constexpr uint32_t GATE_ON (1);
    constexpr uint32_t CON_H_REMOTE(2);
    constexpr uint32_t CON_L_REMOTE(1);

    const double maxV(VI100_MAX_CONFIG_V);
    const double maxI(GetGangCurrent(VI100_MAX_CONFIG_I, 2));

    for (TestPinShareStruct test : allTestPins) {
        const int gangFactor(test.gangFactor);   
        const PinML& testPinsA(test.pinsA);
        const PinML& testPinsB(test.pinsB);
        const PinML& testPins (test.pins );

        if (gangFactor > 1) 
            VERBOSE(VI.SetConfig(pgMasterA, VI_CONFIG_CONTINUOUS, maxI, maxV));

        subTestHeader("Long form of the VI.Force() that uses forceControl VI_FORCE_APPLY");
        {
            // FV mode
            VERBOSE(VI.Force(testPinsA, VI_FORCE_V, forceV, forceVRng, measIRng*gangFactor, clampImax*gangFactor, clampImin*gangFactor, VI_FORCE_APPLY));
            VERBOSE_CHECK(checkEqual(testPins,    VI_FORCE_V,          VI.GetForceType(testPins)));
            VERBOSE_CHECK(checkClose(testPins,    forceV,              VI.GetForceV(testPins),        PRECISION));
            VERBOSE_CHECK(checkClose(testPins,    forceVRng,           VI.GetForceVRange(testPins),   PRECISION));
            VERBOSE_CHECK(checkClose(testPins,    measVRng,            VI.GetMeasureVRange(testPins), PRECISION));
            VERBOSE_CHECK(checkClose(testPins,    measIRng*gangFactor, VI.GetMeasureIRange(testPins), PRECISION));
            VERBOSE_CHECK(checkEqual(testPins,    VI_GATE_ON,          VI.GetGateState(testPins)));
            VERBOSE_CHECK(checkEqual(testPinsA,   VI_TO_DUT,           VI.GetConnectPath(testPinsA)));
            VERBOSE_CHECK(checkEqual(testPinsA,   VI_MODE_REMOTE,      VI.GetConnectMode(testPinsA)));
            VERBOSE_CHECK(checkEqual(testPinsB,   VI_DISCONNECTED,     VI.GetConnectPath(testPinsB)));
            VERBOSE_CHECK(checkEqual(testPinsB,   VI_MODE_LOCAL,       VI.GetConnectMode(testPinsB)));
            VERBOSE_CHECK(checkClose(testPins,    clampImax*gangFactor,           VI.GetClampImax(testPins),     PRECISION));
            VERBOSE_CHECK(checkClose(testPins,    clampImin*gangFactor,           VI.GetClampImin(testPins),     PRECISION));
            VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, regFVMode},
                { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , regFVRNG2p5V },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , regMVRNG2p5V },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , GetIrngIndex(measIRng, gangFactor) },
            }));
            VERBOSE_CHECK(checkRegister(testPins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, ForceV::GetForceVREF(forceV, regFVRNG2p5V)));
            VERBOSE_CHECK(checkRegister(testPins, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, ClampsI::GetIclSrc(clampImax, HW_IRANGE[GetIrngIndex(measIRng, gangFactor)]*gangFactor, gangFactor) },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, ClampsI::GetIclSnk(clampImin, HW_IRANGE[GetIrngIndex(measIRng, gangFactor)]*gangFactor, gangFactor) }
            }));
            VERBOSE_CHECK(checkRegister(testPins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
                { DUT_CONNECT_GATE,  DUT_CONNECT_GATE_OFFSET,  GATE_ON },
                { DUT_CONNECT_CON_H, DUT_CONNECT_CON_H_OFFSET, CON_H_REMOTE },
                { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE }
            }));

            VERBOSE(VI.Gate(testPinsA, VI_GATE_OFF_LOZ));
            VERBOSE(VI.Disconnect(testPinsA));

            // FI mode
            VERBOSE(VI.Force(testPinsA, VI_FORCE_I, forceI*gangFactor, forceIRng*gangFactor, measVRng, clampVmax, clampVmin, VI_FORCE_APPLY));
            VERBOSE_CHECK(checkEqual(testPins,  VI_FORCE_I,      VI.GetForceType(testPins)));
            VERBOSE_CHECK(checkClose(testPins,  forceI*gangFactor,          VI.GetForceI(testPins),        PRECISION));
            VERBOSE_CHECK(checkClose(testPins,  forceIRng*gangFactor,       VI.GetForceIRange(testPins),   PRECISION));
            VERBOSE_CHECK(checkClose(testPins,  measIRng*gangFactor,        VI.GetMeasureIRange(testPins), PRECISION));
            VERBOSE_CHECK(checkClose(testPins,  measVRng,        VI.GetMeasureVRange(testPins), PRECISION));
            VERBOSE_CHECK(checkEqual(testPins,  VI_GATE_ON,      VI.GetGateState(testPins)));
            VERBOSE_CHECK(checkEqual(testPinsA, VI_TO_DUT,       VI.GetConnectPath(testPinsA)));
            VERBOSE_CHECK(checkEqual(testPinsA, VI_MODE_REMOTE,  VI.GetConnectMode(testPinsA)));
            VERBOSE_CHECK(checkEqual(testPinsB, VI_DISCONNECTED, VI.GetConnectPath(testPinsB)));
            VERBOSE_CHECK(checkEqual(testPinsB, VI_MODE_LOCAL,   VI.GetConnectMode(testPinsB)));
            VERBOSE_CHECK(checkClose(testPins,  clampVmax,       VI.GetClampVmax(testPins),     PRECISION));
            VERBOSE_CHECK(checkClose(testPins,  clampVmin,       VI.GetClampVmin(testPins),     PRECISION));
            VERBOSE_CHECK(checkRegister(testPins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, regFIMode },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , GetIrngIndex(forceIRng, gangFactor) },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , regMVRNG2p5V },
            }));
            VERBOSE_CHECK(checkRegister(testPins, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET , ForceI::GetForceIREF(forceI, 1, regFIRNGI500UA)));
            VERBOSE_CHECK(checkRegister(testPins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetVclHi(0.0) },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetVclLo(0.0) }
            }));
            VERBOSE_CHECK(checkRegister(testPins, DUT_CONNECT_REG_NAME, DUT_CONNECT, {
                { DUT_CONNECT_GATE,  DUT_CONNECT_GATE_OFFSET,  GATE_ON },
                { DUT_CONNECT_CON_H, DUT_CONNECT_CON_H_OFFSET, CON_H_REMOTE },
                { DUT_CONNECT_CON_L, DUT_CONNECT_CON_L_OFFSET, CON_L_REMOTE }
            }));

            VERBOSE(VI.Initialize(testPinsA));
        }
    }

    subTestHeader("MCL usage");
    {
        constexpr int gangFactor(1);
        {
            // FV mode
            UnitTestSetupObjects setupObjects("VI100_levels_1p5V_500uA");
            VERBOSE_CHECK(setupObjects.Valid());
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,      VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, forceV,          VI.GetForceV(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceVRng,       VI.GetForceVRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, measVRng,        VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, measIRng,        VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, clampImax,       VI.GetClampImax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, clampImin,       VI.GetClampImin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, regFVMode},
                { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , regFVRNG2p5V },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , regMVRNG2p5V },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , GetIrngIndex(measIRng, gangFactor) },
            }));
            VERBOSE_CHECK(checkRegister(pins, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, ForceV::GetForceVREF(forceV, regFVRNG2p5V)));
            VERBOSE_CHECK(checkRegister(pins, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, ClampsI::GetIclSrc(clampImax, HW_IRANGE[GetIrngIndex(measIRng, gangFactor)]*gangFactor, gangFactor) },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, ClampsI::GetIclSnk(clampImin, HW_IRANGE[GetIrngIndex(measIRng, gangFactor)]*gangFactor, gangFactor) }
            }));
        }

        {
            // FI mode
            UnitTestSetupObjects setupObjects("VI100_levels_500uA");
            VERBOSE_CHECK(setupObjects.Valid());
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_I,      VI.GetForceType(pins)));
            VERBOSE_CHECK(checkClose(pins, forceI,          VI.GetForceI(pins),        PRECISION));
            VERBOSE_CHECK(checkClose(pins, forceIRng,       VI.GetForceIRange(pins),   PRECISION));
            VERBOSE_CHECK(checkClose(pins, measIRng,        VI.GetMeasureIRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, measVRng,        VI.GetMeasureVRange(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, clampVmax,       VI.GetClampVmax(pins),     PRECISION));
            VERBOSE_CHECK(checkClose(pins, clampVmin,       VI.GetClampVmin(pins),     PRECISION));
            VERBOSE_CHECK(checkRegister(pins, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, regFIMode },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , GetIrngIndex(forceIRng, gangFactor) },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , regMVRNG2p5V },
            }));
            VERBOSE_CHECK(checkRegister(pins, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET , ForceI::GetForceIREF(forceI, gangFactor, regFIRNGI500UA)));
            VERBOSE_CHECK(checkRegister(pins, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetVclHi(0.0) },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetVclLo(0.0) }
            }));
        }
    }

    subTestHeader("MCL usage for Dynamic ganging");
    {
        constexpr int gangFactor(2);
        const DynamicGangedSlaveResource rsrcDynamicSlave(pgMasterAB, gangFactor); 
        
        VERBOSE(VI.SetConfig(pgMasterA, VI_CONFIG_CONTINUOUS, maxI, maxV));

        {
            // FV mode
            UnitTestSetupObjects setupObjects("VI100_levels_1p5V_500uA_gang_by_2");
            VERBOSE_CHECK(setupObjects.Valid());
            VERBOSE_CHECK(checkEqual(pgMasterAB, VI_FORCE_V,           VI.GetForceType(pgMasterAB)));
            VERBOSE_CHECK(checkClose(pgMasterAB, forceV,               VI.GetForceV(pgMasterAB),        PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, forceVRng,            VI.GetForceVRange(pgMasterAB),   PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, measVRng,             VI.GetMeasureVRange(pgMasterAB), PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, measIRng*gangFactor, VI.GetMeasureIRange(pgMasterAB), PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, clampImax,            VI.GetClampImax(pgMasterAB),     PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, clampImin,            VI.GetClampImin(pgMasterAB),     PRECISION));
            VERBOSE_CHECK(checkRegister(pgMasterAB, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, regFVMode},
                { FCM_CSR_FV_RNG ,  FCM_CSR_FV_RNG_OFFSET , regFVRNG2p5V },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , regMVRNG2p5V },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , GetIrngIndex(measIRng, gangFactor) },
            }));
            VERBOSE_CHECK(checkRegister(pgMasterAB, FV_REF_REG_NAME, FV_REF, FV_REF_SET_VAL, FV_REF_SET_VAL_OFFSET, ForceV::GetForceVREF(forceV, regFVRNG2p5V)));
            VERBOSE_CHECK(checkRegister(pgMasterAB, ICL_REF_REG_NAME, ICL_REF, {
                { ICL_REF_SRC, ICL_REF_SRC_OFFSET, ClampsI::GetIclSrc(clampImax, HW_IRANGE[GetIrngIndex(measIRng, gangFactor)]*gangFactor, gangFactor) },
                { ICL_REF_SNK, ICL_REF_SNK_OFFSET, ClampsI::GetIclSnk(clampImin, HW_IRANGE[GetIrngIndex(measIRng, gangFactor)]*gangFactor, gangFactor) }
            }));

            rsrcDynamicSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMode));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetSlaveVclHi(forceV, VI100_DEF_RAIL_VMAX) },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetSlaveVclLo(forceV, VI100_DEF_RAIL_VMIN) }
                }));
            });
        }

        {
            // FI mode
            UnitTestSetupObjects setupObjects("VI100_levels_500uA_gang_by_2");
            VERBOSE_CHECK(setupObjects.Valid());
            VERBOSE_CHECK(checkEqual(pgMasterAB, VI_FORCE_I,            VI.GetForceType(pgMasterAB)));
            VERBOSE_CHECK(checkClose(pgMasterAB, forceI,                VI.GetForceI(pgMasterAB),        PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, forceIRng*gangFactor, VI.GetForceIRange(pgMasterAB),   PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, measIRng*gangFactor,  VI.GetMeasureIRange(pgMasterAB), PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, measVRng,              VI.GetMeasureVRange(pgMasterAB), PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, clampVmax,             VI.GetClampVmax(pgMasterAB),     PRECISION));
            VERBOSE_CHECK(checkClose(pgMasterAB, clampVmin,             VI.GetClampVmin(pgMasterAB),     PRECISION));
            VERBOSE_CHECK(checkRegister(pgMasterAB, FCM_CSR_REG_NAME, FCM_CSR, {
                { FCM_CSR_FV_MODE,  FCM_CSR_FV_MODE_OFFSET, regFIMode },
                { FCM_CSR_IRNG   ,  FCM_CSR_IRNG_OFFSET   , GetIrngIndex(forceIRng, gangFactor) },
                { FCM_CSR_MV_RNG ,  FCM_CSR_MV_RNG_OFFSET , regMVRNG2p5V },
            }));
            VERBOSE_CHECK(checkRegister(pgMasterAB, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET , ForceI::GetForceIREF(forceI, gangFactor, regFIRNGI500UA)));
            VERBOSE_CHECK(checkRegister(pgMasterAB, VCL_REF_REG_NAME, VCL_REF, {
                { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetVclHi(0.0) },
                { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetVclLo(0.0) }
            }));

            rsrcDynamicSlave.ForEachMaster([&] (SITE site, uint32_t pinMLIndex, ResourceItem const& rsrcMaster, SitelessHwResource const& rsrcSlave) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FCM_CSR_REG_NAME, FCM_CSR, FCM_CSR_FV_MODE, FCM_CSR_FV_MODE_OFFSET, regFIMode));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, FI_REF_REG_NAME, FI_REF, FI_REF_SET_VAL, FI_REF_SET_VAL_OFFSET , ForceI::GetForceIREF(forceI, gangFactor, regFIRNGI500UA)));
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlave, VCL_REF_REG_NAME, VCL_REF, {
                    { VCL_REF_HI, VCL_REF_HI_OFFSET, ClampsV::GetVclHi(0.0) },
                    { VCL_REF_LO, VCL_REF_LO_OFFSET, ClampsV::GetVclLo(0.0) }
                }));
            });
        }
    }

    subTestHeader("VI.GetTestKelvinLimits");
    {
        const PinML& testPins(pinsA);
        const int    numTestPins(testPins.GetNumPins());
        FloatM2D expTestKelvinLoLimitM2D(2, numTestPins, static_cast<double>(UTL_VOID_VALUE));
        FloatM2D expTestKelvinHiLimitM2D(2, numTestPins, static_cast<double>(UTL_VOID_VALUE));
        FloatM2D testKelvinLoLimitM2D   (2, numTestPins, 0);
        FloatM2D testKelvinHiLimitM2D   (2, numTestPins, 0);

        auto clampTestKelvinMeasure = [](double value) {
            static constexpr double testKelvinVClampMax(ClampsV::GetAdjustedClampVmax( 500e-3)); //  500mV
            static constexpr double testKelvinVClampMin(ClampsV::GetAdjustedClampVmin(-500e-3)); // -500mV
            value = std::min(value, testKelvinVClampMax);
            value = std::max(value, testKelvinVClampMin);
            return value;
        };

        subTestHeader("Scalar cases: all parameters are default");
        {
            const double test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS()));
            const double test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls()));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, GetTestKelvinMinLimit(test1Pass)));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, GetTestKelvinMaxLimit(test1Pass)));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, GetTestKelvinMinLimit(test2Pass)));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, GetTestKelvinMaxLimit(test2Pass)));

            VERBOSE(VI.GetTestKelvinLimits(testPins, testKelvinLoLimitM2D, testKelvinHiLimitM2D));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , PRECISION));
        }

        subTestHeader("Scalar cases: Iforce = -10uA");
        {
            constexpr double iForce(-10.0e-6);
            const     double test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS(iForce)));
            const     double test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls(iForce)));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, GetTestKelvinMinLimit(test1Pass)));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, GetTestKelvinMaxLimit(test1Pass)));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, GetTestKelvinMinLimit(test2Pass)));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, GetTestKelvinMaxLimit(test2Pass)));

            VERBOSE(VI.GetTestKelvinLimits(testPins, testKelvinLoLimitM2D, testKelvinHiLimitM2D, FloatM1D(numTestPins, iForce)));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , PRECISION));
        }

        subTestHeader("Scalar cases: Iforce = 100uA, Rloat = 1k ohm");
        {
            constexpr double iForce(100.0e-6);
            constexpr double rLoad (1.0e3);
            const     double test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS(iForce, rLoad)));
            const     double test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls(iForce, rLoad)));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, GetTestKelvinMinLimit(test1Pass)));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, GetTestKelvinMaxLimit(test1Pass)));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, GetTestKelvinMinLimit(test2Pass)));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, GetTestKelvinMaxLimit(test2Pass)));

            VERBOSE(VI.GetTestKelvinLimits(testPins, testKelvinLoLimitM2D, testKelvinHiLimitM2D, FloatM1D(numTestPins, iForce), FloatM1D(numTestPins, rLoad)));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , PRECISION));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , PRECISION));
        }

        subTestHeader("Scalar cases: Iforce = 13.1uA, Rloat = 65k ohm, TestKelvinPath = VI_TEST_KELVIN_HIGHLOW");
        {
            constexpr double iForce(13.1e-6);
            constexpr double rLoad (65.0e3);
            const     VITestKelvinPathS testKelvinPath(VI_TEST_KELVIN_HIGHLOW);
            const     double test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS(iForce, rLoad)));
            const     double test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls(iForce, rLoad)));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, GetTestKelvinMinLimit(test1Pass)));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, GetTestKelvinMaxLimit(test1Pass)));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, UTL_VOID_VALUE));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, UTL_VOID_VALUE));

            VERBOSE(VI.GetTestKelvinLimits(testPins, testKelvinLoLimitM2D, testKelvinHiLimitM2D, FloatM1D(numTestPins, iForce), FloatM1D(numTestPins, rLoad), testKelvinPath));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , 1e-12));
        }

        subTestHeader("Scalar cases: Iforce = 10uA, Rloat = 1M ohm, TestKelvinPath = VI_TEST_KELVIN_HIGH");
        {
            constexpr double iForce(10.0e-6);
            constexpr double rLoad (1.0e6);
            const     VITestKelvinPathS testKelvinPath(VI_TEST_KELVIN_HIGH);
            const     double test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS(iForce, rLoad)));
            const     double test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls(iForce, rLoad)));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, UTL_VOID_VALUE));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, FloatM1D(numTestPins, UTL_VOID_VALUE));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, GetTestKelvinMinLimit(test2Pass)));
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , FloatM1D(numTestPins, GetTestKelvinMaxLimit(test2Pass)));

            VERBOSE(VI.GetTestKelvinLimits(testPins, testKelvinLoLimitM2D, testKelvinHiLimitM2D, FloatM1D(numTestPins, iForce), FloatM1D(numTestPins, rLoad), testKelvinPath));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , 1e-12));
        }

        subTestHeader("Non-scalar cases with TestKelvinPath = VI_TEST_KELVIN_DEFAULT");
        {
            constexpr double case1Iforce(30.0e-6);
            constexpr double case1Rload (10.0e3);
            constexpr double case2Iforce(11.0e-6);
            constexpr double case2Rload (200.0e3);
            const     double case1Test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS(case1Iforce, case1Rload)));
            const     double case1Test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls(case1Iforce, case1Rload)));
            const     double case2Test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS(case2Iforce, case2Rload)));
            const     double case2Test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls(case2Iforce, case2Rload)));
            FloatM1D iForceM1D(numTestPins);
            FloatM1D rLoadM1D (numTestPins);
            FloatM1D expHighLowPathMinLimitM1D(numTestPins, static_cast<double>(UTL_VOID_VALUE));
            FloatM1D expHighLowPathMaxLimitM1D(numTestPins, static_cast<double>(UTL_VOID_VALUE));
            FloatM1D expHighPathMinLimitM1D   (numTestPins, static_cast<double>(UTL_VOID_VALUE));
            FloatM1D expHighPathMaxLimitM1D   (numTestPins, static_cast<double>(UTL_VOID_VALUE));
            FillArrayWith2Values(iForceM1D, 0, numTestPins, case1Iforce, case2Iforce);
            FillArrayWith2Values(rLoadM1D , 0, numTestPins, case1Rload , case2Rload );
            FillArrayWith2Values(expHighLowPathMinLimitM1D, 0, numTestPins, GetTestKelvinMinLimit(case1Test1Pass), GetTestKelvinMinLimit(case2Test1Pass));
            FillArrayWith2Values(expHighLowPathMaxLimitM1D, 0, numTestPins, GetTestKelvinMaxLimit(case1Test1Pass), GetTestKelvinMaxLimit(case2Test1Pass));
            FillArrayWith2Values(expHighPathMinLimitM1D   , 0, numTestPins, GetTestKelvinMinLimit(case1Test2Pass), GetTestKelvinMinLimit(case2Test2Pass));
            FillArrayWith2Values(expHighPathMaxLimitM1D   , 0, numTestPins, GetTestKelvinMaxLimit(case1Test2Pass), GetTestKelvinMaxLimit(case2Test2Pass));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, expHighLowPathMinLimitM1D);
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, expHighLowPathMaxLimitM1D);
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , expHighPathMinLimitM1D);
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , expHighPathMaxLimitM1D);

            VERBOSE(VI.GetTestKelvinLimits(testPins, testKelvinLoLimitM2D, testKelvinHiLimitM2D, iForceM1D, rLoadM1D));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , 1e-12));
        }

        subTestHeader("Non-scalar cases with TestKelvinPath = VI_TEST_KELVIN_HIGHLOW");
        {
            constexpr double case1Iforce(100.0e-6);
            constexpr double case1Rload (1.0e6);
            constexpr double case2Iforce(10.0e-6);
            constexpr double case2Rload (1.0e4);
            const     VITestKelvinPathS testKelvinPath(VI_TEST_KELVIN_HIGHLOW);
            const     double case1Test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS(case1Iforce, case1Rload)));
            const     double case1Test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls(case1Iforce, case1Rload)));
            const     double case2Test1Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_LS(case2Iforce, case2Rload)));
            const     double case2Test2Pass(clampTestKelvinMeasure(KelvinTest::HF_HS_ls(case2Iforce, case2Rload)));
            FloatM1D iForceM1D(numTestPins);
            FloatM1D rLoadM1D (numTestPins);
            FloatM1D expHighLowPathMinLimitM1D(numTestPins, static_cast<double>(UTL_VOID_VALUE));
            FloatM1D expHighLowPathMaxLimitM1D(numTestPins, static_cast<double>(UTL_VOID_VALUE));
            FloatM1D expHighPathMinLimitM1D   (numTestPins, static_cast<double>(UTL_VOID_VALUE));
            FloatM1D expHighPathMaxLimitM1D   (numTestPins, static_cast<double>(UTL_VOID_VALUE));
            FillArrayWith2Values(iForceM1D, 0, numTestPins, case1Iforce, case2Iforce);
            FillArrayWith2Values(rLoadM1D , 0, numTestPins, case1Rload , case2Rload );
            FillArrayWith2Values(expHighLowPathMinLimitM1D, 0, numTestPins, GetTestKelvinMinLimit(case1Test1Pass), GetTestKelvinMinLimit(case2Test1Pass));
            FillArrayWith2Values(expHighLowPathMaxLimitM1D, 0, numTestPins, GetTestKelvinMaxLimit(case1Test1Pass), GetTestKelvinMaxLimit(case2Test1Pass));
            FillArrayWith2Values(expHighPathMinLimitM1D   , 0, numTestPins, static_cast<double>(UTL_VOID_VALUE)  , static_cast<double>(UTL_VOID_VALUE));
            FillArrayWith2Values(expHighPathMaxLimitM1D   , 0, numTestPins, static_cast<double>(UTL_VOID_VALUE)  , static_cast<double>(UTL_VOID_VALUE));
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, expHighLowPathMinLimitM1D);
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, expHighLowPathMaxLimitM1D);
            expTestKelvinLoLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , expHighPathMinLimitM1D);
            expTestKelvinHiLimitM2D.SetValue(VI_TEST_KELVIN_HIGH   , expHighPathMaxLimitM1D);

            VERBOSE(VI.GetTestKelvinLimits(testPins, testKelvinLoLimitM2D, testKelvinHiLimitM2D, iForceM1D, rLoadM1D, testKelvinPath));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGHLOW], 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGHLOW], 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinLoLimitM2D[VI_TEST_KELVIN_HIGH]   , 1e-12));
            VERBOSE_CHECK(checkClose(testPins, expTestKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , testKelvinHiLimitM2D[VI_TEST_KELVIN_HIGH]   , 1e-12));
        }
    }

    subTestHeader("Restore defaults");
    {
        VERBOSE(VI.Initialize(pins));
    }

    VI.SetConfigIndependent(pgMasterAB);
}
#endif

#if TEST_NON_SCALAR_SIMULATED_VALUES
//------------------------------------------------------------------------------
// Test the full sites sharing pins with different APIs.
//------------------------------------------------------------------------------
TEST(NonScalarSimulatedValues)
{
    PrintTestName();

    const PinML pinsA("full_sharing_pin_A");
    const PinML pinsB("full_sharing_pin_B");
    const PinML pinsAB(pinsA+pinsB);

    subTestHeader("VI.TestKelvin");
    {
        struct KelvinTestStruct
        {
            double          setForceIVal;
            double          setRload;
            double          kelvinHighMV;
            double          kelvinPathMV;
            TM_RESULT       expKelvinHighResult;
            TM_RESULT       expKelvinLowResult;
            double          expKelvinHighMV;
            double          expKelvinPathMV;

            KelvinTestStruct(double setForceIVal, double setRload, double kelvinHighMV, double kelvinPathMV, TM_RESULT expKelvinHighResult, TM_RESULT expKelvinLowResult, double expKelvinHighMV, double expKelvinPathMV) :
                setForceIVal(setForceIVal), setRload(setRload), kelvinHighMV(kelvinHighMV), kelvinPathMV(kelvinPathMV), expKelvinHighResult(expKelvinHighResult), expKelvinLowResult(expKelvinLowResult), expKelvinHighMV(expKelvinHighMV), expKelvinPathMV(expKelvinPathMV) {}
        };

        const std::vector<KelvinTestStruct> cases = {
        //      setForceIVal,          etRload,                           kelvinHighMV,                           kelvinPathMV,
        // expKelvinHighResult, expKelvinLowResult,                    expKelvinHighMV,                        expKelvinPathMV,
            {       -10.7e-6,           300001, KelvinTest::HF_hs_ls(-10.7e-6, 300001), KelvinTest::HF_hs_ls(-10.7e-6, 300001),
                     TM_FAIL,          TM_FAIL,    static_cast<double>(UTL_VOID_VALUE), KelvinTest::HF_hs_ls(-10.7e-6, 300001)},
            {         -10e-6,              1e6,      KelvinTest::HF_HS_ls(-10e-6, 1e6),    KelvinTest::HF_HS_ls(-10e-6,   1e6),
                     TM_PASS,          TM_FAIL,      KelvinTest::HF_HS_ls(-10e-6, 1e6),    KelvinTest::HF_HS_ls(-10e-6,   1e6)},
        };

        const PinML& testPins(pinsA);
        const int    numTestPins(testPins.GetNumPins());
        const KelvinTestStruct& case1(cases[0]);
        const KelvinTestStruct& case2(cases[1]);
        // OddPins = case1 setting
        // EvenPins = case2 setting

        // write SimMV data
        FloatM1D simKelvinHighMVM1D(numTestPins);
        FloatM1D simKelvinPathMVM1D(numTestPins);
        FillArrayWith2Values(simKelvinHighMVM1D, 0, numTestPins, case1.kelvinHighMV, case2.kelvinHighMV);
        FillArrayWith2Values(simKelvinPathMVM1D, 0, numTestPins, case1.kelvinPathMV, case2.kelvinPathMV);

        // connect to remote
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE);

        // kelvinTest and check results
        VITestKelvinResultStruct results;
        results.TestResultHigh = TMResultM1D(numTestPins);
        results.TestResultLow = TMResultM1D(numTestPins);
        results.MeasureVoltage = FloatM2D(2, numTestPins);
        FloatM2D simMVM2D(2, numTestPins);
        simMVM2D.SetValue(VI_TEST_KELVIN_HIGH, simKelvinHighMVM1D);
        simMVM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, simKelvinPathMVM1D);

        FloatM1D setForceIValM1D(numTestPins);
        FloatM1D setRloadM1D(numTestPins);
        FillArrayWith2Values(setForceIValM1D, 0, numTestPins, case1.setForceIVal, case2.setForceIVal);
        FillArrayWith2Values(setRloadM1D, 0, numTestPins, case1.setRload, case2.setRload);
        TMResultM1D expKelvinHighResultM1D(numTestPins);
        TMResultM1D expKelvinLowResultM1D(numTestPins);
        FillArrayWith2Values(expKelvinHighResultM1D, 0, numTestPins, case1.expKelvinHighResult, case2.expKelvinHighResult);
        FillArrayWith2Values(expKelvinLowResultM1D , 0, numTestPins, case1.expKelvinLowResult , case2.expKelvinLowResult );
        VERBOSE(VI.TestKelvin(testPins, results, simMVM2D, setForceIValM1D, setRloadM1D, 1));

        // write expected result data
        const FloatM1D &expKelvinPathMVM1D(simKelvinPathMVM1D);
        const FloatM1D &expKelvinHighMVM1D(simKelvinHighMVM1D);
        FillArrayWith2Values(simKelvinPathMVM1D, 0, numTestPins, case1.expKelvinPathMV, case2.expKelvinPathMV);
        FillArrayWith2Values(simKelvinHighMVM1D, 0, numTestPins, case1.expKelvinHighMV, case2.expKelvinHighMV);
        VERBOSE_CHECK(checkEqual(testPins, expKelvinHighResultM1D, results.TestResultHigh));
        VERBOSE_CHECK(checkEqual(testPins, expKelvinLowResultM1D,  results.TestResultLow));
        VERBOSE_CHECK(checkClose(testPins, expKelvinHighMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGH], PRECISION));
        VERBOSE_CHECK(checkClose(testPins, expKelvinPathMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGHLOW], PRECISION));

        VI.Disconnect(testPins);
    }

    subTestHeader("Restore defaults");
    {
        VERBOSE(VI.Initialize(pinsAB));
    }
}
#endif

#if TEST_NEGATIVE_ADAPTERBOARD
//------------------------------------------------------------------------------
// Test a bad adapterboard with various illegal pin resource sharing cases
// Note: This test should be the last
//------------------------------------------------------------------------------
TEST(NegativeAdapterboard)
{
    PrintTestName();

    SetActiveAdapterboard("AdapterBoard_bad_resource_sharing_lb");
}
#endif
