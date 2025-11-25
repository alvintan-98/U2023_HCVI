#include <unit_test/LtxUtso.h>
#include "utl_PinML.h"
#include "PatSetup.hxx"
#include "TestProg_Stage3.hxx"
#include <stdio.h>
#include <stdexcept>
using namespace UTL;
using namespace std;

TEST(periodException)
{
    // Execute pattern setup
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSA", EV_PAT_SETUP );
    CHECK(psetup_obj != NULL);
    if (!psetup_obj) return;
    
    EV_Cpgid cpgid = psetup_obj->GetCpgid ();
    EV_WFTNameId nameId("TS01", cpgid);
    VDoubleArray WFTNameIdPeriods;
    {
        UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
        CHECK(setupObjects.Valid());
        // Read back period to be exceptioned (should be original programmed value)
        FloatM period = DIGITAL.GetPeriod("MSDI_TS01.T0");
        CHECK_CLOSE(period, FloatM(100e-9), 1e-12);
        CHECK_EQUAL(SV_SCALAR_S, period.GetDataConfig());
        CHECK_CLOSE(DIGITAL.GetFrequency("MSDI_TS01.T0"), FloatM(10e6), 1e3);
        // Read back period using debug tools API (should be original programmed value)
        psetup_obj->GetPeriodsForWFTNameId(-1, nameId, WFTNameIdPeriods);
        CHECK_CLOSE(WFTNameIdPeriods[0], 100e-9, 1e-12);
        // Execute period exception
        DIGITAL.AdjustPeriod ("MSDI_TS01.T0", FloatM(90e-9));
        // Read back period exception (should be new value 1)
        FloatM newPeriod = DIGITAL.GetPeriod("MSDI_TS01.T0");
        CHECK_CLOSE(newPeriod, FloatM(90e-9), 1e-12);
        CHECK_EQUAL(SV_SCALAR_S, newPeriod.GetDataConfig());
        FloatM newFrequency = DIGITAL.GetFrequency("MSDI_TS01.T0");
        CHECK_CLOSE(newFrequency, FloatM(1.0/90e-9), 1e3);
        CHECK_EQUAL(SV_SCALAR_S, newFrequency.GetDataConfig());
        // Read back period using debug tools API (should be new value 1)
        psetup_obj->GetPeriodsForWFTNameId(-1, nameId, WFTNameIdPeriods);
        CHECK_CLOSE(WFTNameIdPeriods[0], 90e-9, 1e-9);
        // Modify same period to a different value 
        DIGITAL.AdjustFrequency ("MSDI_TS01.T0", FloatM(1.0/95e-9));
        // Read back period exception (should be new value 2)
        CHECK_CLOSE(DIGITAL.GetPeriod("MSDI_TS01.T0"), FloatM(95e-9), 1e-12);
        CHECK_CLOSE(DIGITAL.GetFrequency("MSDI_TS01.T0"), FloatM(1.0/95e-9), 1e3);
        // Read back period using debug tools API (should be new value 2)
        psetup_obj->GetPeriodsForWFTNameId(-1, nameId, WFTNameIdPeriods);
        CHECK_CLOSE(WFTNameIdPeriods[0], 95e-9, 1e-9);
    }
    {
        // Execute same pattern setup, should not affect exceptions
        UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
        CHECK(setupObjects.Valid());
        // Read back period exception (should be new value 2)
        DIGITAL.AdjustPeriod ("MSDI_TS01.T0", FloatM(95e-9));
        // Read back period using debug tools API (should be new value 2)
        psetup_obj->GetPeriodsForWFTNameId(-1, nameId, WFTNameIdPeriods);
        CHECK_CLOSE(WFTNameIdPeriods[0], 95e-9, 1e-9);
    }

    // Execute different pattern setup (change context, should clear exceptions)
    {
        UnitTestSetupObjects setupObjects("Simple_Tests2", "MPSB");
    }
    {
        UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
        CHECK (setupObjects.Valid());
        // Read back period exception (should be original programmed value)
        CHECK_CLOSE(DIGITAL.GetPeriod("MSDI_TS01.T0"), FloatM(100e-9), 1e-12);
        // Read back period using debug tools API (should be original programmed value)
        psetup_obj->GetPeriodsForWFTNameId(-1, nameId, WFTNameIdPeriods);
        CHECK_CLOSE(WFTNameIdPeriods[0], 100e-9, 1e-9);
    }
    // Mucking about with sites
    {
        UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
        Sites SaveSites = ActiveSites;
        double value = 95e-9;
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            RunTime.SetActiveSites(*siteIter);
            DIGITAL.AdjustPeriod ("MSDI_TS01.T0", FloatM(value));
            CHECK_CLOSE(FloatM(value), DIGITAL.GetPeriod("MSDI_TS01.T0"), 1e-10);
            RunTime.SetActiveSites(SaveSites);
            CHECK_CLOSE(FloatM(value), DIGITAL.GetPeriod("MSDI_TS01.T0"), 1e-10);
            value += 1e-9;
        }
        CHECK_CLOSE(FloatM(value - 1e-9), DIGITAL.GetPeriod("MSDI_TS01.T0"), 1e-10);
    }
    // Note: can we get at the hardware value?
}

EVP_GCellID GetGCell (int pin, const char* wftrefName, char alias, EVO_PatSetup* psetup_obj)
{
    try
    {
        if (!psetup_obj) throw runtime_error("");
        EV_Cpgid cpgid = psetup_obj->GetCpgid ();
        EV_WFTNameId nameId(wftrefName, cpgid);
        if (!nameId.Valid()) throw runtime_error("");
        const UNO_AliasMap *alias_map = psetup_obj->GetAliasMap (pin);
        int aliasId = (alias_map) ? alias_map->AliasToAliasId(alias) : -1;
        if (aliasId == -1) throw runtime_error("");
        return EVP_GCellID (pin, aliasId, nameId);
    }
    catch (...)
    {
    }
    return EVP_GCellID ();
}

TEST(markerException)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSA", EV_PAT_SETUP );
    CHECK(psetup_obj);
    PinML allIns("AllIns");
    StringS driveEdge("MSDI_TS01.TSR1.Drive.Data");
    StringS returnEdge("MSDI_TS01.TSR1.Drive.Return");
    bool status = true;
    int pin = utl_PinMCast(UTL::PinM("P008")).GetPgid();
    VIntArray pin_gcells;
    EVw_TimesetArray pin_timesets;
    {
        UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
        CHECK (setupObjects.Valid());
        // Read back marker to be exceptioned (should be original programmed value)
        CHECK_CLOSE (DIGITAL.GetTiming (PinML("AllIns"), "MSDI_TS01.TSR1.Drive.Data"), UTL::FloatM1D(8, 20e-9), 1e-12);

        // Read back marker using debug tools API (should be original programmed value)
        EVP_GCellID gcell = GetGCell (pin, "TS01", '0', psetup_obj);
        CHECK(gcell.Valid());
        pin_gcells[0] = gcell;
        status = psetup_obj->GetTimingInfoPerGCell (pin, pin_gcells, pin_timesets);
        CHECK(status);
        if (status)
        {
            EVw_TimesetData *tsData = pin_timesets.GetTimeset(0);
            double time = EV_CURTP->Stage3()->TicksToTime(tsData->TSDrive[0].Time);
            CHECK_CLOSE (time, 20e-9, 1e-12);
        }
        // Execute marker exception
        DIGITAL.AdjustTiming (allIns, driveEdge, FloatM(21e-9));
        // Read back marker exception (should be new value 1)
        CHECK_CLOSE (DIGITAL.GetTiming (allIns, driveEdge), UTL::FloatM1D(8, 21e-9), 1e-12);

        // Read back marker using debug tools API (should be new value 1)
        status = psetup_obj->GetTimingInfoPerGCell (pin, pin_gcells, pin_timesets);
        CHECK(status);
        if (status)
        {
            EVw_TimesetData *tsData = pin_timesets.GetTimeset(0);
            double time = EV_CURTP->Stage3()->TicksToTime(tsData->TSDrive[0].Time);
            CHECK_CLOSE (time, 21e-9, 1e-12);
        }
        // Modify same marker to a different value 
        DIGITAL.AdjustTiming (allIns, driveEdge, FloatM(22e-9));
        // Read back marker exception (should be new value 2)
        CHECK_CLOSE (DIGITAL.GetTiming (allIns, driveEdge), UTL::FloatM1D(8, 22e-9), 1e-12);
        // Read back marker using debug tools API (should be new value 2)
        status = psetup_obj->GetTimingInfoPerGCell (pin, pin_gcells, pin_timesets);
        CHECK(status);
        if (status)
        {
            EVw_TimesetData *tsData = pin_timesets.GetTimeset(0);
            double time = EV_CURTP->Stage3()->TicksToTime(tsData->TSDrive[0].Time);
            CHECK_CLOSE (time, 22e-9, 1e-12);
        }
        // Modify a different marker in the same waveform set
        DIGITAL.AdjustTiming (allIns, returnEdge, FloatM(71e-9));
        // Read back different marker exception (should be new value)
        CHECK_CLOSE (DIGITAL.GetTiming (allIns, returnEdge), UTL::FloatM1D(8, 71e-9), 1e-12);
        // Read back different marker using debug tools API (should be new value)
        status = psetup_obj->GetTimingInfoPerGCell (pin, pin_gcells, pin_timesets);
        CHECK(status);
        if (status)
        {
            EVw_TimesetData *tsData = pin_timesets.GetTimeset(0);
            double time = EV_CURTP->Stage3()->TicksToTime(tsData->TSDrive[1].Time);
            CHECK_CLOSE (time, 71e-9, 1e-12);
        }
        // Read back original marker exception (should be new value 2)
        DIGITAL.AdjustTiming (allIns, driveEdge, FloatM(22e-9));
        // Read back original marker using debug tools API (should be new value 2)
        status = psetup_obj->GetTimingInfoPerGCell (pin, pin_gcells, pin_timesets);
        CHECK(status);
        if (status)
        {
            EVw_TimesetData *tsData = pin_timesets.GetTimeset(0);
            double time = EV_CURTP->Stage3()->TicksToTime(tsData->TSDrive[0].Time);
            CHECK_CLOSE (time, 22e-9, 1e-12);
        }
        // Execute same pattern setup 
    }
    {
        UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
        CHECK (setupObjects.Valid());

        // Read back marker exception (should be new value 2)
        DIGITAL.AdjustTiming (allIns, driveEdge, FloatM(22e-9));
        // Read back marker using debug tools API (should be new value 2)
        status = psetup_obj->GetTimingInfoPerGCell (pin, pin_gcells, pin_timesets);
        CHECK(status);
        if (status)
        {
            EVw_TimesetData *tsData = pin_timesets.GetTimeset(0);
            double time = EV_CURTP->Stage3()->TicksToTime(tsData->TSDrive[0].Time);
            CHECK_CLOSE (time, 22e-9, 1e-12);
        }
    }
    // Execute different pattern setup
    {
        UnitTestSetupObjects setupObjects("Simple_Tests2", "MPSB");
    }
    {
        UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
        CHECK (setupObjects.Valid());
        // Read back marker exception (should be original programmed value)
        CHECK_CLOSE(DIGITAL.GetTiming (allIns, driveEdge), FloatM(20e-9), 1e-12);
        // Read back marker using debug tools API (should be original programmed value)
        status = psetup_obj->GetTimingInfoPerGCell (pin, pin_gcells, pin_timesets);
        CHECK(status);
        if (status)
        {
            EVw_TimesetData *tsData = pin_timesets.GetTimeset(0);
            double time = EV_CURTP->Stage3()->TicksToTime(tsData->TSDrive[0].Time);
            CHECK_CLOSE (time, 20e-9, 1e-12);
        }
    }
    // test marker expressions with multiple dependencies
    {
        StringS driveOnEdge("MSDI_TS01.TSR3.Drive.On");
        StringS driveDataEdge("MSDI_TS01.TSR3.Drive.Data");
        UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
        CHECK (setupObjects.Valid());
        PinML allbids("AllBids");
        // Read back original marker exception (should be original programmed value)
        CHECK_CLOSE(DIGITAL.GetTiming (allbids, driveOnEdge), FloatM(10e-9), 1e-12);
        CHECK_CLOSE(DIGITAL.GetTiming (allbids, driveDataEdge), FloatM(20e-9), 1e-12);
        // change T0 and C0 
        DIGITAL.AdjustPeriod ("MSDI_TS01.T0", FloatM(90e-9));
        DIGITAL.AdjustPeriod ("MSDI_TS01.C0", FloatM(180e-9));
        // Read back period exceptions (should be new values)
        FloatM newT0 = DIGITAL.GetPeriod("MSDI_TS01.T0");
        CHECK_CLOSE(newT0, FloatM(90e-9), 1e-12);
        FloatM newC0 = DIGITAL.GetPeriod("MSDI_TS01.C0");
        CHECK_CLOSE(newC0, FloatM(180e-9), 1e-12);
        // Read back marker exceptions (expressions should get updated correctly)
        CHECK_CLOSE(DIGITAL.GetTiming (allbids, driveOnEdge), FloatM(9e-9), 1e-12);
        CHECK_CLOSE(DIGITAL.GetTiming (allbids, driveDataEdge), FloatM(18e-9), 1e-12);
    }
    // Note: can we get at the hardware value?
}

TEST (markerExeptionPinML)
{
    // note: need to reset exceptions here...
    // Execute pattern setup
    UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
    CHECK(setupObjects.Valid());
    EVO_PatSetup *psetup_obj = (EVO_PatSetup *)TR_FindSymbol("MPSA", EV_PAT_SETUP);
    // Exception marker using pinlist subset
    StringS driveEdge("MSDI_TS01.TSR1.Drive.Data");
    PinML allIns("P008+P009+P010+P011+P012+P013+P014+P015");
    PinML someIns("P008+P009+P010");
    PinML otherIns("P010+P011+P012");
    DIGITAL.AdjustTiming(someIns, driveEdge, FloatM(21e-9));
    // Exception marker using pinlist subset 2 (overlapping subset)
    DIGITAL.AdjustTiming(otherIns, driveEdge, FloatM(22e-9));
    // Read back marker exceptions
    const char *pins[] = { "P008", "P009", "P010", "P011", "P012", "P013", "P014", "P015" };
    double expectData[] = { 21e-9, 21e-9, 22e-9, 22e-9, 22e-9, 20e-9, 20e-9, 20e-9 };
    CHECK_CLOSE(DIGITAL.GetTiming(allIns, driveEdge), FloatM1D(expectData), 1e-12);
    // Read back marker using debug tools API
    int numPin = sizeof(pins) / sizeof(const char *);
    for (int idx = 0; idx < numPin; idx++)
    {
        VIntArray pin_gcells;
        int pin = utl_PinMCast(UTL::PinM(pins[idx])).GetPgid();
        EVP_GCellID gcell = GetGCell(pin, "TS01", '0', psetup_obj);
        CHECK(gcell.Valid());
        pin_gcells[0] = gcell;
        EVw_TimesetArray pin_timesets;
        bool status = psetup_obj->GetTimingInfoPerGCell(pin, pin_gcells, pin_timesets);
        CHECK(status);
        if (status)
        {
            EVw_TimesetData *tsData = pin_timesets.GetTimeset(0);
            double time = EV_CURTP->Stage3()->TicksToTime(tsData->TSDrive[0].Time);
            CHECK_CLOSE(time, expectData[idx], 1e-12);
        }
    }
    //
    // Adjust timing with an M1D argument
    double expectData2[] = { 22e-9, 23e-9, 24e-9, 25e-9, 26e-9, 20e-9, 20e-9, 20e-9 };
    DIGITAL.AdjustTiming(allIns, driveEdge, FloatM1D(expectData2));
    CHECK_CLOSE(DIGITAL.GetTiming(allIns, driveEdge), FloatM1D(expectData2), 1e-12);
    //
    // Adjust timing on a waveform row with subrows
    StringS compareEdge("MSDI_TS01.TSR2.Compare.Data");
    StringS compareEdgeP0("MSDI_TS01.TSR2_0.Compare.Data");

    PinML allOutsMinusP0("P001+P002+P003+P004+P005+P006+P007");
    PinML P0("P000");
    DIGITAL.AdjustTiming(allOutsMinusP0, compareEdge, FloatM(21e-9));
    DIGITAL.AdjustTiming(P0, compareEdgeP0, FloatM(22e-9));
    double expectData3[] = { 21e-9, 21e-9, 21e-9, 21e-9, 21e-9, 21e-9, 21e-9 };
    double expectData4[] = { 22e-9 };
    CHECK_CLOSE(DIGITAL.GetTiming(allOutsMinusP0, compareEdge), FloatM1D(expectData3), 1e-12);
    CHECK_CLOSE(DIGITAL.GetTiming(P0, compareEdgeP0), FloatM1D(expectData4), 1e-12);

    //
    // Restore using object access API
    UTL::PatternSetup("MPSA").Restore();
    CHECK_CLOSE(DIGITAL.GetTiming(allIns, driveEdge), 20e-9, 1e-12);
}

//
// Test of the mcl and PinGroupExpr caches in PatSetup
TEST (patSetupCaches)
{
    // Execute pattern setup
    UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
    CHECK(setupObjects.Valid());

    Expr* drive_expr = BaseSymbol::ExprLookup("MSDI_TS01.TSR1.Drive.Data");
    Expr* compare_expr = BaseSymbol::ExprLookup("MSDI_TS01.TSR2.Compare.Data");
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSA", EV_PAT_SETUP );
    PinML allIns("AllIns");
    PinML allOuts("AllOuts");

    EVO_PinGroupExpr *allInsExpr = psetup_obj->GetPinFilterExpr(allIns);
    CHECK_EQUAL (UTL_GetPgidFromPinML(allIns), (int)allInsExpr->GetPgid());
    EVO_PinGroupExpr *allOutsExpr = psetup_obj->GetPinFilterExpr(allOuts);
    CHECK_EQUAL (UTL_GetPgidFromPinML(allOuts), (int)allOutsExpr->GetPgid());
    // Check that we have two unique expression pointers
    CHECK (allInsExpr != allOutsExpr);
    // Check that we are re-using the same expression for the same input
    CHECK_EQUAL (allInsExpr, psetup_obj->GetPinFilterExpr(allIns));
    CHECK_EQUAL (allOutsExpr, psetup_obj->GetPinFilterExpr(allOuts));

    EV_Mcl &mcl = psetup_obj->GetReducedMcl (drive_expr, allIns);
    EV_Mcl &mcl2 = psetup_obj->GetReducedMcl (compare_expr, allOuts);
    CHECK (&mcl != &mcl2);

    EV_Mcl &mcl_2 = psetup_obj->GetReducedMcl (drive_expr, allIns);
    CHECK_EQUAL (&mcl, &mcl_2);
    EV_Mcl &mcl2_2 = psetup_obj->GetReducedMcl (compare_expr, allOuts);
    CHECK_EQUAL (&mcl2, &mcl2_2);
}

TEST (negativeTesting)
{
    // Execute pattern setup
    UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
    CHECK(setupObjects.Valid());
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSA", EV_PAT_SETUP );
    PinML allIns("AllIns");
    PinML allOuts("AllOuts");
    // GetPeriod expression does exist, but it not exceptioned (should pass)
    CHECK_EQUAL(DIGITAL.GetPeriod("MSDI_TS01.T0"), FloatM(100e-9));
    // Exception period does not exist
    DIGITAL.AdjustPeriod ("MSDI_TS01.Q0", FloatM(90e-9));
    // Exception period not all sites are the same value (hwms only)
    FloatM periods(90e-9);
    periods[SITE_1] = 91e-9;
    // Exception period does exist, but is never used (should pass)
    DIGITAL.AdjustPeriod ("VLSI_TS01.T0", FloatM(90e-9));
    // GetPeriod expression does not exist
    CHECK_EQUAL(DIGITAL.GetPeriod("MSDI_TS01.Q0"), FloatM()); // Bug: should be UTL_VOID
    // ModifyMarkerTiming expression does not exist
    DIGITAL.AdjustTiming (allIns, "MSDI_TS01.TSR1.Drive.QQ", FloatM(22e-9));
    // ModifyMarkerTiming has illegal pins argument
    DIGITAL.AdjustTiming (UTL_VOID, "MSDI_TS01.TSR1.Drive.Data", FloatM(22e-9));
    // ModifyMarkerTiming pins are not in modified WaveformSetRow
    DIGITAL.AdjustTiming (allOuts, "MSDI_TS01.TSR1.Drive.Data", FloatM(22e-9));
    // ModifyMarkerTiming pins includes pins not in the modified WaveformSetRow
    DIGITAL.AdjustTiming (PinML("P000+P008"), "MSDI_TS01.TSR1.Drive.Data", FloatM(22e-9));
    // ModifyMarkerTiming includes sub-row pins
    DIGITAL.AdjustTiming (PinML("AllIns"), "VLSI_TS01.TSR1.Drive.Return", FloatM(22e-9));
    // GetMarkerTiming expression does not exist
    CHECK_EQUAL (DIGITAL.GetTiming (allIns, "MSDI_TS01.TSR1.Drive.QQ"), FloatM1D()); // Bug: should be UTL_VOID
    // GetMarkerTiming pin argument is illegal
    CHECK_EQUAL (DIGITAL.GetTiming (PinML(), "MSDI_TS01.TSR1.Drive.Data"), FloatM1D()); // Bug: should be UTL_VOID
    // GetMarkerTiming pins are not in modified WaveformSetRow
    CHECK_EQUAL (DIGITAL.GetTiming (allOuts, "MSDI_TS01.TSR1.Drive.Data"), FloatM1D(8, 2e-8)); // Bug: should be UTL_VOID
    // GetMarkerTiming pins includes pins not in the modified WaveformSetRow
    CHECK_EQUAL (DIGITAL.GetTiming (PinML("P000+P008"), "MSDI_TS01.TSR1.Drive.Data"), FloatM1D(2, 2e-8)); // Bug: should be UTL_VOID
    // GetMarkerTiming expression is not exceptioned  (should pass)
    CHECK_EQUAL (DIGITAL.GetTiming (allIns, "MSDI_TS01.TSR1.Drive.Data"), FloatM1D(8, 2e-8)); // Bug: should be UTL_VOID
    // This pin actually gets it timing from the pin-specific sub-row
    DIGITAL.AdjustTiming (PinML("P000"), "MSDI_TS01.TSR2.Compare.Data", FloatM(21e-9));
}

//
// Testing some simple pin mode modification and restore from the generic level.
// These are tested more extensively in the hardware drivers. This test is mainly
// to verify the functionality of the generic layer.
TEST(PinModesExceptions)
{
    UnitTestSetupObjects setupObjects("Simple_Tests1", "MPSA");
    CHECK(setupObjects.Valid());

    UTL::PinML allIns("AllIns"), allOuts("AllOuts"), allBids("AllBids");
    int numAllIns = allIns.GetNumPins();
    DigitalDrvModeM1D AllInsDriveLow(numAllIns, DIGITAL_DRV_MODE_LOW);
    DigitalDrvModeM1D AllInsDrivePattern(numAllIns, DIGITAL_DRV_MODE_PATTERN);

    //
    // Modify pin modes
    CHECK_EQUAL (AllInsDrivePattern, DIGITAL.GetDriveMode(allIns));
    DIGITAL.SetDriveMode(allIns, DIGITAL_DRV_MODE_LOW);
    CHECK_EQUAL (AllInsDriveLow, DIGITAL.GetDriveMode(allIns));
    UTL::PatternSetup("MPSA").Restore(); // Restore using object access API
    CHECK_EQUAL (AllInsDrivePattern, DIGITAL.GetDriveMode(allIns));
    
    //
    // This unit test is currently not working because simlation support for the D96 compare mode
    // register does not work. Once SPR154501 is completed, we can re-enable this test.
#if 0
    int numAllOuts = allOuts.GetNumPins();
    DigitalCmpModeM1D AllOutsCompareMask(numAllOuts, DIGITAL_CMP_MODE_MASK);
    DigitalCmpModeM1D AllOutsComparePattern(numAllOuts, DIGITAL_CMP_MODE_PATTERN);
    CHECK_EQUAL (AllOutsComparePattern, DIGITAL.GetCompareMode(allOuts));
    DIGITAL.SetCompareMode (allOuts, AllOutsCompareMask);
    CHECK_EQUAL (AllOutsCompareMask, DIGITAL.GetCompareMode(allOuts));
    UTL::PatternSetup("MPSA").ReloadPinmodes(); // Restore using different object access API
    CHECK_EQUAL (AllOutsComparePattern, DIGITAL.GetCompareMode(allOuts));
#endif

    int numAllBids = allBids.GetNumPins();
    DigitalLoadModeM1D allBidsLoadOff (numAllBids, DIGITAL_LD_MODE_OFF);
    DigitalLoadModeM1D allBidsLoadRload (numAllBids, DIGITAL_LD_MODE_RLOAD);
    CHECK_EQUAL (allBidsLoadOff, DIGITAL.GetLoadMode(allBids));
    DIGITAL.SetLoadMode (allBids, allBidsLoadRload);
    CHECK_EQUAL (allBidsLoadRload, DIGITAL.GetLoadMode(allBids));
    UTL::PatternSetup("MPSA").Restore(); // Restore using object access API
    CHECK_EQUAL (allBidsLoadOff, DIGITAL.GetLoadMode(allBids));
}


