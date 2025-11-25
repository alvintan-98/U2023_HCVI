////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTXC Corporation  2008-2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  PatternSetupTest.cpp
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

const char* psetup = "MPSA";
const char* pnamespace = "UDIG_FUT_Rev1";

struct UT_PS_TIMING_INFO
{
    const char*  WFTRefName;
    bool         PrimaryPeriod;  
    const char*  WFTables;    
    FloatS       Period;        
    FloatS       ActualPeriod;
    FloatS       PeriodError;   
};

UT_PS_TIMING_INFO ut_ps_timing_info[] =
{
    { 
        "TS01", 
        false,
        "S1D[1] = WaveformTable_4", 
        100e-9, 
        100e-9, 
        0 
    },
    { 
        "TSet_SBC", 
        false,
        "S1D[1] = WaveformTable_1", 
        50e-9, 
        50e-9, 
        0 
    },
    { 
        "TSet_Mix", 
        false,
        "S1D[1] = WaveformTable_2", 
        40e-9, 
        40e-9, 
        0 
    }
};

struct UT_PS_PIN_MODE_INFO
{
    const char*       Pins;
    PINMODE_MUX       Mux;
    PINMODE_DIFF      Diff;
    PINMODE_DRIVE     Drive;
    PINMODE_COMPARE   Compare;
    PINMODE_LOAD      Load;
    PINMODE_CLOCK     Clock;
};

UT_PS_PIN_MODE_INFO ut_ps_pin_mode_info[3][3] = 
{
    // Main row
    {
        {
            "AllIns",
            PMMUX_NONE,
            PMDIF_IN,
            PMDRV_LOW,
            PMCMP_PATTERN,
            PMLD_ACTIVE_LOAD,
            PMCLK_T0
        },
        {
            "AllOuts",
            PMMUX_DUAL,
            PMDIF_OUT,
            PMDRV_HIGH,
            PMCMP_MASK,
            PMLD_ACTIVE_LOAD,
            PMCLK_C0_SYNC
        },
        {
            "AllBids",
            PMMUX_QUAD,
            PMDIF_BIDIRECT,
            PMDRV_OFF,
            PMCMP_MASK,
            PMLD_OFF,
            PMCLK_C0_ASYNC
        }
    },
    // SubRow 1
    {
        {
            "P008",
            PMMUX_NONE,
            PMDIF_NONE,
            PMDRV_PATTERN,
            PMCMP_MASK,
            PMLD_VTT,
            PMCLK_C1_SYNC
        },
        {
            "P000",
            PMMUX_DUAL,
            PMDIF_OUT,
            PMDRV_HIGH,
            PMCMP_MASK,
            PMLD_HVTT,
            PMCLK_C2_SYNC
        },
        {
            "P016",
            PMMUX_QUAD,
            PMDIF_BIDIRECT,
            PMDRV_OFF,
            PMCMP_MASK,
            PMLD_RLOAD,
            PMCLK_C3_SYNC
        }
    },
    // SubRow 2
    {
        {
            "P009",
            PMMUX_NONE,
            PMDIF_NONE,
            PMDRV_PATTERN,
            PMCMP_MASK,
            PMLD_VTT,
            PMCLK_C1_ASYNC
        },
        {
            "P001",
            PMMUX_DUAL,
            PMDIF_OUT,
            PMDRV_HIGH,
            PMCMP_MASK,
            PMLD_HVTT,
            PMCLK_C2_ASYNC
        },
        {
            "P017",
            PMMUX_NOT_DEFINED,
            PMDIF_NOT_DEFINED,
            PMDRV_NOT_DEFINED,
            PMCMP_NOT_DEFINED,
            PMLD_NOT_DEFINED,
            PMCLK_NOT_DEFINED
        }
    }
};

// TESTINT IMPLEMENTATION ******************************************************
TEST(PatternSetup)
{
    PatternSetup s1( psetup );
    CHECK( s1.Valid() );
    CHECK_EQUAL( psetup, s1.GetName() );
    PatternSetup s2 = PatternSetup::Find( psetup ); 
    CHECK( s2.Valid() );
    CHECK_EQUAL( s1, s2 );

    const EVO_PatSetup* psetup_obj = (const EVO_PatSetup*)TR_FindSymbol( psetup, EV_PAT_SETUP );
    CHECK( psetup_obj );
    CHECK( s2.GetIdentifier() == psetup_obj->GetPatSetupId() );

    CHECK_EQUAL( pnamespace, s2.GetNamespace() );

    CHECK_EQUAL( PinML("AllPins"), s2.GetPatternPins() );
}

TEST(PatternList)
{
    PatternSetup s( psetup );

    int num_patterns = s.GetNumberOfPatterns();
    CHECK_EQUAL(2, num_patterns);
    for(int ii = 0; ii < num_patterns; ii++)
    {
        PatternInfo pi = s.GetPatternInfo(ii);
    
        CHECK_EQUAL(s.FindPatternIndex(pi.Name), ii);

        Pattern pat = pi.Name;
        CHECK_EQUAL(s.FindPatternIndex(pat), ii);
    }
    CHECK_EQUAL(-1, s.FindPatternIndex(StringS("MissingPattern")));

    PatternInfo pi0 = s.GetPatternInfo(0);
    CHECK_EQUAL("MPatA", pi0.Name);
    CHECK_EQUAL(pnamespace, pi0.PatternNamespace);
    CHECK_EQUAL("MPatA_UD", pi0.FileName);
    CHECK_EQUAL(".", pi0.SourcePath);
    CHECK_EQUAL(".", pi0.BinaryPath);
    
    int num_variation = s.GetNumberOfVariations(0);
    CHECK_EQUAL(2, num_variation);
    PatternInfo pis0 = s.GetPatternVariationInfo(0, 0);
    CHECK_EQUAL("MPatA", pis0.Name);
    CHECK_EQUAL(pnamespace, pis0.PatternNamespace);
    CHECK_EQUAL("MPatB_UD", pis0.FileName);
    CHECK_EQUAL(".", pis0.SourcePath);
    CHECK_EQUAL(".", pis0.BinaryPath);

    PatternInfo pis1 = s.GetPatternVariationInfo(0, 1);
    CHECK_EQUAL("MPatA", pis1.Name);
    CHECK_EQUAL(pnamespace, pis1.PatternNamespace);
    CHECK_EQUAL("MPatA_UD", pis1.FileName);
    CHECK_EQUAL(".", pis1.SourcePath);
    CHECK_EQUAL(".", pis1.BinaryPath);

}

TEST(SetupPatternBurst)
{
    PatternSetup s( psetup );
    CHECK_EQUAL( 1, s.GetNumberOfPatternBurst() );

    CHECK_EQUAL( UTL_VOID, s.GetLastPatternBurst() );
    PatternBurst pb = s.GetPatternBurst(0);
    CHECK( pb.Valid() );
    CHECK_EQUAL( 0, s.GetPatternBurstIndex(pb) );
    CHECK_EQUAL( -1, s.GetPatternBurstIndex(PatternBurst("MissingBurst")) );
}

TEST(PinConfig)
{
    PatternSetup s( psetup );

    s.ReloadPinmodes();
    s.SetActivePins("AllPins");
    
    int num_pinmode = s.GetNumberOfPinmodes();
    CHECK_EQUAL( 3, num_pinmode );

    for( int ii = 0; ii < num_pinmode; ++ii )
    {
        // Main Row
        PinModeInfo pmi = s.GetPinmodeInfo( ii );

        CHECK_EQUAL( PinML(ut_ps_pin_mode_info[0][ii].Pins), pmi.Pins );
        CHECK_EQUAL( ut_ps_pin_mode_info[0][ii].Mux,         pmi.Mux[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[0][ii].Diff,        pmi.Diff[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[0][ii].Drive,       pmi.Drive[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[0][ii].Compare,     pmi.Compare[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[0][ii].Load,        pmi.Load[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[0][ii].Clock,       pmi.Clock[SITE_1] );

        //int num_sub_pinmode = s.GetNumberOfSubPinmodes(0);
        //CHECK_EQUAL( 2, num_sub_pinmode );

        // SubRow 1
        PinModeInfo spmi = s.GetPinmodeInfo( ii, 0 );
        CHECK_EQUAL( PinML(ut_ps_pin_mode_info[1][ii].Pins), spmi.Pins );
        CHECK_EQUAL( ut_ps_pin_mode_info[1][ii].Mux,         spmi.Mux[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[1][ii].Diff,        spmi.Diff[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[1][ii].Drive,       spmi.Drive[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[1][ii].Compare,     spmi.Compare[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[1][ii].Load,        spmi.Load[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[1][ii].Clock,       spmi.Clock[SITE_1] );

        // SubRow 2
        spmi = s.GetPinmodeInfo( ii, 1 );
        CHECK_EQUAL( PinML(ut_ps_pin_mode_info[2][ii].Pins), spmi.Pins );
        CHECK_EQUAL( ut_ps_pin_mode_info[2][ii].Mux,         spmi.Mux[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[2][ii].Diff,        spmi.Diff[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[2][ii].Drive,       spmi.Drive[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[2][ii].Compare,     spmi.Compare[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[2][ii].Load,        spmi.Load[SITE_1] );
        CHECK_EQUAL( ut_ps_pin_mode_info[2][ii].Clock,       spmi.Clock[SITE_1] );
    }
}

TEST(Clocking)
{
    PatternSetup s( psetup );

    int num_wftref = s.GetNumberOfWFTRefs();
    CHECK_EQUAL( 3, num_wftref );
    for( int ii = 0; ii < num_wftref; ++ii )
    {
        TimingInfo tsis = s.GetTimingInfo( ii );

        CHECK_EQUAL( ut_ps_timing_info[ii].WFTRefName,    tsis.WFTRefName.GetText() );
        CHECK_EQUAL( ut_ps_timing_info[ii].PrimaryPeriod, tsis.PrimaryPeriod );
        CHECK_EQUAL( ut_ps_timing_info[ii].WFTables,      tsis.WFTables.GetText() );
        CHECK_CLOSE( ut_ps_timing_info[ii].Period,        tsis.Period, 1e-12 );
        CHECK_EQUAL( ut_ps_timing_info[ii].ActualPeriod,  tsis.ActualPeriod);
        CHECK_CLOSE( ut_ps_timing_info[ii].PeriodError,   tsis.PeriodError, 1e-12);
    }
    
    FloatS clock  = s.GetMasterClockValue();
    FloatS period = s.GetMasterPeriodValue();
    CHECK( clock  != UTL_VOID );
    CHECK( period != UTL_VOID );
    CHECK_CLOSE( 1/period , clock, 1e-12 );
}

TEST(InstrumentRowAndSyncRow)
{    
    PatternSetup s( psetup );

    CHECK_EQUAL(1, s.GetNumberOfInstrumentRows());

    InstrumentRowInfo instrRow = s.GetInstrumentRowInfo(0);
    CHECK_EQUAL(PinML("AllBids"), instrRow.InstrumentPins);
    CHECK_EQUAL(false,            instrRow.PrimaryPeriod);
    CHECK_EQUAL(FloatS("100MHz"), instrRow.UserValue);
    CHECK_EQUAL(FloatS("10ns"),   instrRow.ActualPeriod);
    CHECK_EQUAL(0.0,              instrRow.PeriodError);
    CHECK_EQUAL(FloatS("100MHz"), instrRow.ActualFrequency);
    CHECK_EQUAL(0.0,              instrRow.FrequencyError);

    CHECK_EQUAL(1, s.GetNumberOfSyncRefRows());

    SyncRefInfo syncRef = s.GetSyncRefInfo(0);
    CHECK_EQUAL("SyncRow1",      syncRef.Name);
    CHECK_EQUAL(false,           syncRef.PrimaryPeriod);
    CHECK_EQUAL(FloatS("10MHz"), syncRef.UserValue);
    CHECK_EQUAL(100e-9,          syncRef.ActualPeriod);
    CHECK_EQUAL(0,               syncRef.PeriodError);
    CHECK_EQUAL(10e6,            syncRef.ActualFrequency);
    CHECK_EQUAL(0,               syncRef.FrequencyError);
}   

TEST(MTD)
{
    PatternSetup psetup("VPSA_MTD"); CHECK(psetup.Valid());

    CHECK_EQUAL(5,                   psetup.GetPeriodRatio());
    CHECK_EQUAL(4,                   psetup.GetNumberOfDomains());

    CHECK_EQUAL("D_50M",             psetup.GetDomainName(0));
    CHECK_EQUAL("D_80M",             psetup.GetDomainName(1));
    CHECK_EQUAL("D_100M",            psetup.GetDomainName(2));
    CHECK_EQUAL("D_200M",            psetup.GetDomainName(3));

    CHECK_EQUAL(8,                   psetup.GetDomainRatio(0));
    CHECK_EQUAL(5,                   psetup.GetDomainRatio(1));
    CHECK_EQUAL(4,                   psetup.GetDomainRatio(2));
    CHECK_EQUAL(2,                   psetup.GetDomainRatio(3));

    CHECK_EQUAL(2,                   psetup.GetNumberOfDataRatios(0));
    CHECK_EQUAL(1,                   psetup.GetNumberOfDataRatios(1));
    CHECK_EQUAL(1,                   psetup.GetNumberOfDataRatios(2));
    CHECK_EQUAL(1,                   psetup.GetNumberOfDataRatios(3));

    CHECK_EQUAL(1,                   psetup.GetDataRatio(0, 0));
    CHECK_EQUAL(2,                   psetup.GetDataRatio(0, 1));
    CHECK_EQUAL(1,                   psetup.GetDataRatio(1, 0));
    CHECK_EQUAL(1,                   psetup.GetDataRatio(2, 0));
    CHECK_EQUAL(1,                   psetup.GetDataRatio(3, 0));

    CHECK_EQUAL(PinML("D_50M_Pins"), psetup.GetPatternPins("D_50M"));
    CHECK_EQUAL(PinML("D_80M_Pins"), psetup.GetPatternPins("D_80M"));
}

TEST(MTDNegative)
{
    // invalid DomainIndex
    PatternSetup psetup("VPSA_MTD"); CHECK(psetup.Valid());
    CHECK_EQUAL(UTL_VOID, psetup.GetDomainName(5));
    CHECK_EQUAL(0,        psetup.GetDomainRatio(6));
    CHECK_EQUAL(0,        psetup.GetNumberOfDataRatios(7));
    CHECK_EQUAL(0,        psetup.GetDataRatio(8, 0));

    // invalid DataRatioIndex
    CHECK_EQUAL(0,        psetup.GetDataRatio(0, 3));

    // invalid DomainName
    CHECK_EQUAL(UTL_VOID, psetup.GetPatternPins("D_500"));

    // no object
    PatternSetup setup;
    CHECK_EQUAL(0,        setup.GetPeriodRatio());
    CHECK_EQUAL(0,        setup.GetNumberOfDomains());
    CHECK_EQUAL(UTL_VOID, setup.GetDomainName(0));
    CHECK_EQUAL(0,        setup.GetDomainRatio(0));
    CHECK_EQUAL(0,        setup.GetNumberOfDataRatios(0));
    CHECK_EQUAL(0,        setup.GetDataRatio(0, 0));
    CHECK_EQUAL(UTL_VOID, setup.GetReferenceDomainName());
    CHECK_EQUAL(0,        setup.GetReferenceDataRatio());
    CHECK_EQUAL(UTL_VOID, setup.GetPatternPins("D_500"));
}

TEST(NonMTD)
{
    // test MTD APIs return correct values for non-MTD PatternSetup
    PatternSetup psetup("MPSA"); CHECK(psetup.Valid());

    CHECK_EQUAL(1,                psetup.GetPeriodRatio());
    CHECK_EQUAL(1,                psetup.GetNumberOfDomains());
    CHECK_EQUAL("",               psetup.GetDomainName(0));
    CHECK_EQUAL(1,                psetup.GetDomainRatio(0));
    CHECK_EQUAL(1,                psetup.GetNumberOfDataRatios(0));
    CHECK_EQUAL(1,                psetup.GetDataRatio(0, 0));
    CHECK_EQUAL("",               psetup.GetReferenceDomainName());
    CHECK_EQUAL(1,                psetup.GetReferenceDataRatio());
    CHECK_EQUAL(PinML("AllPins"), psetup.GetPatternPins("D_500"));
}


// *****************************************************************************
bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("tc.una", "D96");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc.una", PresetupPattern, SetupForTests);

