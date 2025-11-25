////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  LevelsTest.cpp
// Created: Friday August 10, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/10       Initial implementation, shunter_UTL_115521
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
 
// IMPORT -- ENVISION LIBRARIES ************************************************
#include "symtab.hxx"
#include "expr.hxx"

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <BaseObjSupport.h>

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <mtplib/mtp_client.hxx> 

// TESTINT IMPLEMENTATION ******************************************************

TEST(Levels)
{
    UTL::Levels lev = "diag_levels";
    CHECK_EQUAL(7, lev.GetNumberOfColumns());
    CHECK_EQUAL(0,lev.FindColumn(PinML("AllPins")));
    CHECK_EQUAL(0,lev.FindColumn(PinML("DataPins")));

    CHECK_EQUAL(1,lev.FindColumn(PinML("Abus")));

    CHECK_EQUAL(2,lev.FindColumn(PinML("Bbus")));

    CHECK_EQUAL(3,lev.FindColumn(PinML("AllOdd")));

    CHECK_EQUAL(4,lev.FindColumn(PinML("AllEven")));
    CHECK_EQUAL(4,lev.FindColumn(PinML("ABeven")));

    CHECK_EQUAL(5,lev.FindColumn(PinML("AllSerdesPins")));

    CHECK_EQUAL(6,lev.FindColumn(PinML("VIPin")));

    CHECK_EQUAL(-1,lev.FindColumn(PinML("PBUS")));
    CHECK_EQUAL(-1,lev.FindColumn(PinML("P10_11")));
    CHECK_EQUAL(-1,lev.FindColumn(PinML("DRzBus")));

    CHECK_EQUAL(false,lev.GetRuntimeVariant());
    CHECK_EQUAL(false,lev.GetRuntimeVariant(0));
    CHECK_EQUAL(false,lev.GetRuntimeVariant(1));
    CHECK_EQUAL(false,lev.GetRuntimeVariant(2));
    CHECK_EQUAL(false,lev.GetRuntimeVariant(3));
    CHECK_EQUAL(false,lev.GetRuntimeVariant(4));
    CHECK_EQUAL(false,lev.GetRuntimeVariant(5));
    
}

TEST(Levels_VariantLevels)
{
    UTL::Levels lev = "variant_1_levels";

    CHECK_EQUAL(5, lev.GetNumberOfColumns());

    CHECK_EQUAL(true,lev.GetRuntimeVariant());

    CHECK_EQUAL(true,lev.GetRuntimeVariant(0));
    CHECK_EQUAL(true,lev.GetRuntimeVariant(1));
    CHECK_EQUAL(true,lev.GetRuntimeVariant(2));

    CHECK_EQUAL(false,lev.GetRuntimeVariant(3));
    CHECK_EQUAL(false,lev.GetRuntimeVariant(4));
}

TEST(Levels_DigitalInfo)
{
    UTL::Levels lev = "diag_levels";
    CHECK_EQUAL(DIGITAL_COLUMN,lev.GetColumnType(0));
    CHECK_EQUAL(0,lev.FindColumn(StringS("lv_norm")));
    LevelsDigitalInfo dlDigInfo = lev.GetDigitalInfo(0);
    CHECK_EQUAL(StringS("lv_norm"),dlDigInfo.Name);
    CHECK_CLOSE(0,dlDigInfo.Vil,0.0001);
    CHECK_CLOSE(3,dlDigInfo.Vih,0.0001);
    CHECK_CLOSE(1.2,dlDigInfo.Vol,0.0001);
    CHECK_CLOSE(1.8,dlDigInfo.Voh,0.0001);
    CHECK_CLOSE(0.002,dlDigInfo.Iol,0.0001);
    CHECK_CLOSE(-0.002,dlDigInfo.Ioh,0.0001);
    CHECK_CLOSE(1.5,dlDigInfo.Vref,0.0001);
    CHECK_EQUAL(PinML("AllPins"),dlDigInfo.Pins);
}

TEST(Levels_PowerInfo)
{
    UTL::Levels lev = "diag_levels";
    CHECK_EQUAL(VI_COLUMN,lev.GetColumnType(1));
    CHECK_EQUAL(1,lev.FindColumn(StringS("POWER_PINS")));
    LevelsVIInfo dlPowInfo = lev.GetVIInfo(1);
    CHECK_EQUAL(StringS("POWER_PINS"),dlPowInfo.Name);
    CHECK_EQUAL(UTL_VOID,dlPowInfo.ForceValue);
    CHECK_CLOSE(0.005,dlPowInfo.Delay,0.0001);
    CHECK_EQUAL(PinML("Abus"),dlPowInfo.Pins);
}

TEST(Levels_DCTestInfo)
{
    UTL::Levels lev = "diag_levels";
    CHECK_EQUAL(DCTEST_COLUMN,lev.GetColumnType(3));
    CHECK_EQUAL(3,lev.FindColumn(StringS("DCTest1")));
    LevelsDCTestInfo dlDCTestInfo = lev.GetDCTestInfo(3);
    CHECK_EQUAL(StringS("DCTest1"),dlDCTestInfo.Name);
    CHECK_CLOSE(0.0,dlDCTestInfo.ForceValue,0.0001);
    CHECK_CLOSE(0.0,dlDCTestInfo.ForceRange,0.0001);
    CHECK_CLOSE(1.0,dlDCTestInfo.MeasureRange,0.0001);
    CHECK_CLOSE(-2.0,dlDCTestInfo.LowClamp,0.0001);
    CHECK_CLOSE( 2.0,dlDCTestInfo.HighClamp,0.0001);
    CHECK_CLOSE(-3.0,dlDCTestInfo.LowLimit,0.0001);
    CHECK_CLOSE( 3.0,dlDCTestInfo.HighLimit,0.0001);
    CHECK_EQUAL(PinML("AllOdd"),dlDCTestInfo.Pins);
    CHECK_EQUAL(VI_FORCE_V,dlDCTestInfo.Force);
    CHECK_EQUAL(VI_MEASURE_V,dlDCTestInfo.Meas);
}

TEST(Levels_DCRefInfo)
{
    UTL::Levels lev = "diag_levels";
    CHECK_EQUAL(VI_COLUMN,lev.GetColumnType(4));
    CHECK_EQUAL(4,lev.FindColumn(StringS("DCRef1")));
    LevelsVIInfo dlDCRefInfo = lev.GetVIInfo(4);
    CHECK_EQUAL(StringS("DCRef1"),dlDCRefInfo.Name);
    CHECK_CLOSE(2.0,dlDCRefInfo.ForceValue,0.0001);
    CHECK_CLOSE(5.0,dlDCRefInfo.ForceRange,0.0001);
    CHECK_CLOSE(0.001,dlDCRefInfo.Delay,0.0001);
    CHECK_EQUAL(PinML("AllEven"),dlDCRefInfo.Pins);
    CHECK_EQUAL(VI_FORCE_V,dlDCRefInfo.Force);

// Can't test Execute since the fifo to TPA is 0 and it will cause a crash.
//    lev.Execute();
    
}

TEST(Levels_SerdesInfo)
{
    UTL::Levels lev = "diag_levels";
    CHECK_EQUAL(SERDES_COLUMN,lev.GetColumnType(5));
    CHECK_EQUAL(5,lev.FindColumn(StringS("lv_serdes")));
    LevelsSerdesInfo dlSerdesInfo = lev.GetSerdesInfo(5);
    CHECK_EQUAL(StringS("lv_serdes"),dlSerdesInfo.Name);
    CHECK_CLOSE(   1, dlSerdesInfo.Vswing,       0.0001);
    CHECK_CLOSE(   0, dlSerdesInfo.Vil,          0.0001);
    CHECK_CLOSE( 1.5, dlSerdesInfo.Vih,          0.0001);
    CHECK_CLOSE(   0, dlSerdesInfo.Vob,          0.0001);
    CHECK_CLOSE(   0, dlSerdesInfo.Vod,          0.0001);
    CHECK_CLOSE(   0, dlSerdesInfo.Vcom,         0.0001);
    CHECK_CLOSE(0.75, dlSerdesInfo.Vref,         0.0001);
    CHECK_CLOSE(0.15, dlSerdesInfo.Emphasis,     0.0001);
    CHECK_CLOSE(0.15, dlSerdesInfo.Equalization, 0.0001);
    CHECK_EQUAL(PinML("AllSerdesPins"), dlSerdesInfo.Pins);
}

TEST(Levels_VIInfo)
{
    UTL::Levels lev = "diag_levels";
    CHECK_EQUAL(VI_COLUMN,lev.GetColumnType(6));
    CHECK_EQUAL(6,lev.FindColumn(StringS("VI1")));
    LevelsVIInfo dlVIInfo = lev.GetVIInfo(6);
    CHECK_EQUAL(StringS("VI1"),dlVIInfo.Name);
    CHECK_CLOSE(1.0,dlVIInfo.ForceValue,0.0001);
    CHECK_CLOSE(2.0,dlVIInfo.ForceRange,0.0001);
    CHECK_CLOSE(0.005,dlVIInfo.MeasureRange,0.0001);
    CHECK_CLOSE(-0.009,dlVIInfo.LowClamp,0.0001);
    CHECK_CLOSE(0.009,dlVIInfo.HighClamp,0.0001);
    CHECK_CLOSE(0.01,dlVIInfo.Delay,0.0001);
    CHECK_EQUAL(PinML("VIPin"),dlVIInfo.Pins);
    CHECK_EQUAL(VI_FORCE_V,dlVIInfo.Force);
    CHECK_EQUAL(VI_MEASURE_I,dlVIInfo.Meas);
}

TEST(variant_1_levels)
{
    UTL::Levels lev = "variant_1_levels";
    CHECK_EQUAL(VI_COLUMN,lev.GetColumnType(4));
    CHECK_EQUAL(4,lev.FindColumn(StringS("DCRef1")));
    LevelsVIInfo dlDCRefInfo = lev.GetVIInfo(4);
    CHECK_EQUAL(StringS("DCRef1"),dlDCRefInfo.Name);
    FloatM range;
    range[SITE_1] = 0.004;
    range[SITE_2] = 0.001;
    CHECK_CLOSE(range,dlDCRefInfo.ForceValue,0.0001);
    CHECK_EQUAL("A", dlDCRefInfo.ForceValue.GetUnits());
    range[SITE_1] = 0.005;
    range[SITE_2] = 0.003;
    CHECK_CLOSE(range,dlDCRefInfo.ForceRange,0.0001);
    CHECK_EQUAL("A", dlDCRefInfo.ForceRange.GetUnits());
    CHECK_CLOSE(0.0,dlDCRefInfo.Delay,0.0001);
    CHECK_EQUAL(PinML("AllEven"),dlDCRefInfo.Pins);
    CHECK_EQUAL(VI_FORCE_I,dlDCRefInfo.Force);


    CHECK_EQUAL(DCTEST_COLUMN,lev.GetColumnType(3));
    CHECK_EQUAL(3,lev.FindColumn(StringS("DCTest1")));
    LevelsDCTestInfo dlDCTestInfo = lev.GetDCTestInfo(3);
    CHECK_EQUAL(StringS("DCTest1"),dlDCTestInfo.Name);
    CHECK_CLOSE(0.0,dlDCTestInfo.ForceValue,0.0001);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.ForceRange);
    CHECK_CLOSE(0.001,dlDCTestInfo.MeasureRange,0.0001);
    CHECK_CLOSE(-2.0,dlDCTestInfo.LowClamp,0.0001);
    CHECK_CLOSE( 2.0,dlDCTestInfo.HighClamp,0.0001);
    CHECK_CLOSE(-3.0,dlDCTestInfo.LowLimit,0.0001);
    CHECK_CLOSE( 3.0,dlDCTestInfo.HighLimit,0.0001);
    CHECK_EQUAL(PinML("AllOdd"),dlDCTestInfo.Pins);
    CHECK_EQUAL(VI_FORCE_V,dlDCTestInfo.Force);
    CHECK_EQUAL(VI_MEASURE_I,dlDCTestInfo.Meas);


    CHECK_EQUAL(VI_COLUMN,lev.GetColumnType(1));
    CHECK_EQUAL(1,lev.FindColumn(StringS("POWER_PINS")));
    LevelsVIInfo dlPowInfo = lev.GetVIInfo(1);
    CHECK_EQUAL(StringS("POWER_PINS"),dlPowInfo.Name);
    CHECK_CLOSE(3.2,dlPowInfo.ForceValue,0.0001);
    CHECK_EQUAL(UTL_VOID,dlPowInfo.Delay);
    CHECK_EQUAL(PinML("Abus"),dlPowInfo.Pins);
}

TEST(variant_2_levels)
{
    UTL::Levels lev = "variant_2_levels";
    CHECK_EQUAL(6, lev.GetNumberOfColumns());
    CHECK_EQUAL(VI_COLUMN,lev.GetColumnType(4));
    CHECK_EQUAL(4,lev.FindColumn(StringS("DCRef1")));
    LevelsVIInfo dlDCRefInfo = lev.GetVIInfo(4);
    CHECK_EQUAL(StringS("DCRef1"),dlDCRefInfo.Name);
    CHECK_EQUAL(UTL_VOID,dlDCRefInfo.ForceValue);
    CHECK_EQUAL(UTL_VOID,dlDCRefInfo.ForceRange);
    CHECK_CLOSE(0.0,dlDCRefInfo.Delay,0.0001);
    CHECK_EQUAL(PinML("AllEven"),dlDCRefInfo.Pins);
    CHECK_EQUAL(UTL_VOID,dlDCRefInfo.Force);


    CHECK_EQUAL(DCTEST_COLUMN,lev.GetColumnType(3));
    CHECK_EQUAL(3,lev.FindColumn(StringS("DCTest1")));
    LevelsDCTestInfo dlDCTestInfo = lev.GetDCTestInfo(3);
    CHECK_EQUAL(StringS("DCTest1"),dlDCTestInfo.Name);
    CHECK_CLOSE(0.0,dlDCTestInfo.ForceValue,0.0001);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.ForceRange);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.MeasureRange);
    CHECK_CLOSE(-2.0,dlDCTestInfo.LowClamp,0.0001);
    CHECK_CLOSE( 2.0,dlDCTestInfo.HighClamp,0.0001);
    CHECK_CLOSE(-3.0,dlDCTestInfo.LowLimit,0.0001);
    CHECK_CLOSE( 3.0,dlDCTestInfo.HighLimit,0.0001);
    CHECK_EQUAL(PinML("AllOdd"),dlDCTestInfo.Pins);
    CHECK_EQUAL(VI_FORCE_I,dlDCTestInfo.Force);
    CHECK_EQUAL(VI_MEASURE_V,dlDCTestInfo.Meas);


    CHECK_EQUAL(VI_COLUMN,lev.GetColumnType(1));
    CHECK_EQUAL(1,lev.FindColumn(StringS("POWER_PINS")));
    LevelsVIInfo dlPowInfo = lev.GetVIInfo(1);
    CHECK_EQUAL(StringS("POWER_PINS"),dlPowInfo.Name);
    CHECK_CLOSE(0.0,dlPowInfo.ForceValue,0.0001);
    CHECK_CLOSE(0.01,dlPowInfo.Delay,0.0001);
    CHECK_EQUAL(PinML("Abus"),dlPowInfo.Pins);


    CHECK_EQUAL(SEQ_POWER_COLUMN,lev.GetColumnType(5));
    CHECK_EQUAL(5,lev.FindColumn(StringS("POWER_SEQ")));
    LevelsSeqPowerInfo dlSeqPowInfo = lev.GetSequencedPowerInfo(5);
    CHECK_EQUAL(StringS("POWER_SEQ"),dlSeqPowInfo.Name);
    CHECK_EQUAL(UTL_VOID,dlSeqPowInfo.PowerSupply);
    CHECK_CLOSE(0.0,dlSeqPowInfo.Delay,0.0001);
    CHECK_CLOSE(5.0,dlSeqPowInfo.StepSize,0.0001);
    CHECK_CLOSE(0.08,dlSeqPowInfo.StepDelay,0.0001);

    CHECK_EQUAL(DIGITAL_COLUMN,lev.GetColumnType(0));
    CHECK_EQUAL(0,lev.FindColumn(StringS("lv_norm")));
    LevelsDigitalInfo dlDigInfo = lev.GetDigitalInfo(0);
    CHECK_EQUAL(StringS("lv_norm"),dlDigInfo.Name);
    CHECK_CLOSE(0,dlDigInfo.Vil,0.0001);
    CHECK_CLOSE(3,dlDigInfo.Vih,0.0001);
    CHECK_CLOSE(1.2,dlDigInfo.Vol,0.0001);
    CHECK_CLOSE(1.8,dlDigInfo.Voh,0.0001);
    CHECK_CLOSE(1.8,dlDigInfo.Voc,0.0001);
    CHECK_CLOSE(0.002,dlDigInfo.Iol,0.0001);
    CHECK_CLOSE(-0.002,dlDigInfo.Ioh,0.0001);
    CHECK_CLOSE(1.5,dlDigInfo.Vref,0.0001);
    CHECK_CLOSE(1.5,dlDigInfo.ClampLo,0.0001);
    CHECK_CLOSE(1.5,dlDigInfo.ClampHi,0.0001);
    CHECK_EQUAL(PinML("AllPins"),dlDigInfo.Pins);

    dlSeqPowInfo = lev.GetSequencedPowerInfo(1);
    CHECK_EQUAL(UTL_VOID,dlSeqPowInfo.Name);
    CHECK_EQUAL(UTL_VOID,dlSeqPowInfo.PowerSupply);
    CHECK_EQUAL(UTL_VOID,dlSeqPowInfo.Delay);
    CHECK_EQUAL(UTL_VOID,dlSeqPowInfo.StepSize);
    CHECK_EQUAL(UTL_VOID,dlSeqPowInfo.StepDelay);
    CHECK_EQUAL(UTL_VOID,dlSeqPowInfo.Pins);

    dlDCTestInfo = lev.GetDCTestInfo(2);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.Name);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.ForceValue);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.ForceRange);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.MeasureRange);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.LowClamp);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.HighClamp);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.LowLimit);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.HighLimit);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.Pins);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.Force);
    CHECK_EQUAL(UTL_VOID,dlDCTestInfo.Meas);

    dlPowInfo = lev.GetVIInfo(2);
    CHECK_EQUAL(UTL_VOID,dlPowInfo.Name);
    CHECK_EQUAL(UTL_VOID,dlPowInfo.ForceValue);
    CHECK_EQUAL(UTL_VOID,dlPowInfo.Delay);
    CHECK_EQUAL(UTL_VOID,dlPowInfo.Pins);

    dlDigInfo = lev.GetDigitalInfo(1);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Name);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Vil);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Vih);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Vol);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Voh);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Iol);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Ioh);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Vref);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Pins);

    dlDigInfo = lev.GetDigitalInfo(1);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Name);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Vil);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Vih);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Vol);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Voh);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Voc);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Iol);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Ioh);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Vref);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.ClampLo);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.ClampHi);
    CHECK_EQUAL(UTL_VOID,dlDigInfo.Pins);
}


#include <dev/UTLDriverManager.h>


bool PresetupLevels()
{
#if 0
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->LoadDriver( "hsio" );
    if ( pDM->GetDriver( "hsio" ) == NULL ) {
        printf( "\n    Driver hsio failed to load\n" );
    }
    pDM->LoadDriver( "vi16" );
    if ( pDM->GetDriver( "vi16" ) == NULL ) {
        printf( "\n    Driver vi16 failed to load\n" );
    }
    pDM->Initialize();
#endif
    return true;
}
// *****************************************************************************
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("LevelsTest.uno",PresetupLevels);
