////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxSutMacros.h>
#include <PatSetup.hxx>
#include <dlfcn.h>

//-----------------------------------------------------------------------------

// NOTE: This is a friend class of EV_Clocking class (member of class EVO_PatSetup).
//       Which allows it to access private, protected methods and members for verification.
class UT_ClockingTest {
public:
    UT_ClockingTest (EVO_PatSetup *patSetupPtr) : clocking(NULL) {
        if (patSetupPtr != NULL)
            clocking = patSetupPtr -> GetClockingControl();
    }
    // Valid values of enum is EVs_PrimaryPerMode, EVs_PeriodAddrMode and EVs_AutoConfigMode
    EVs_BasePeriodModes GetBasePeriodMode() const {
        return ((clocking != NULL) ? clocking->GetBasePeriodMode() : EVs_UserBaseMode);
    }
private:
    EV_Clocking *clocking;
};

//-----------------------------------------------------------------------------

namespace {
    inline EVO_PatSetup *getPatternSetup(const char *name)
    {
        return static_cast<EVO_PatSetup *>(TR_FindDisplaySymbol(name, EV_PAT_SETUP));
    }
    void RestorePatSetupSettings()
    {
        // Restore PatSetup1 back to its original setup
        {
            EVO_PatSetup *patsetup1 = getPatternSetup("PatSetup1");
            int num_ts1 = patsetup1->GetNumTimeSets();
            // Remove all the timesets, before adding new ones
            for (int ii = 0; ii < num_ts1; ii++) {
                patsetup1->RemoveWaveformRef(0, true);
            }
            patsetup1->SetWaveformTable(0, 0, "VLSI_TS01");
            patsetup1->SetWaveformTable(1, 0, "VLSI_SCAN_TS01");
            patsetup1->SetAutoComputeBasePeriod(false);
        }
        // Restore PatSetup2 back to its original setup
        {
            EVO_PatSetup *patsetup2 = getPatternSetup("PatSetup2");
            int num_ts1 = patsetup2->GetNumTimeSets();
            // Remove all the timesets, before adding new ones
            for (int ii = 0; ii < num_ts1; ii++) {
                patsetup2->RemoveWaveformRef(0, true);
            }
            patsetup2->SetWaveformTable(0, 0, "VLSI_TS01");
            patsetup2->SetWaveformTable(1, 0, "VLSI_SCAN_TS01");
            patsetup2->SetAutoComputeBasePeriod(false);
            patsetup2->SetClockPrimaryPeriod(Clocking::T0,0, true);
            patsetup2->SetClockPrimaryPeriod(Clocking::T0,1, true);
        }
        // Restore PatSetup3 back to its original setup
        {
            EVO_PatSetup *patsetup3 = getPatternSetup("PatSetup3");
            int num_ts1 = patsetup3->GetNumTimeSets();
            // Remove all the timesets, before adding new ones
            for (int ii = 0; ii < num_ts1; ii++) {
                patsetup3->RemoveWaveformRef(0, true);
            }
            patsetup3->SetWaveformTable(0, 0, "VLSI_TS01");
            patsetup3->SetWaveformTable(1, 0, "VLSI_SCAN_TS01");
            patsetup3->SetAutoComputeBasePeriod(true);
        }
    }
}

//-----------------------------------------------------------------------------
TEST(CheckObjectLoadStatus)
{
    // Step 1: Check the object load status of AutoCopute and PrimaryPeriod

    // Check the PatternSetup settings
    EVO_PatSetup *patsetup1 = getPatternSetup("PatSetup1");
    CHECK      (patsetup1);
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup1(patsetup1);
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());

    EVO_PatSetup *patsetup2 = getPatternSetup("PatSetup2");
    CHECK      (patsetup2);
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup2(patsetup2);
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());

    EVO_PatSetup *patsetup3 = getPatternSetup("PatSetup3");
    CHECK      (patsetup3);
    CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup3(patsetup3);
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());

    // Step 2: Check the AutoCopute and PrimaryPeriod after RestorePatSetupSettings()

    {
        // Restore the PatSetup setting
        RestorePatSetupSettings();

        // Check the PatternSetup settings (again after Restore is called)
        EVO_PatSetup *patsetup1 = getPatternSetup("PatSetup1");
        CHECK      (patsetup1);
        CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
        CHECK_EQUAL(    2, patsetup1->GetNumTimeSets());
        CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
        CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
        CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
        CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
        UT_ClockingTest ClkTstPatSetup1(patsetup1);
        CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());

        EVO_PatSetup *patsetup2 = getPatternSetup("PatSetup2");
        CHECK      (patsetup2);
        CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
        CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
        CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
        CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
        CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
        CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
	UT_ClockingTest ClkTstPatSetup2(patsetup2);
	CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());

        EVO_PatSetup *patsetup3 = getPatternSetup("PatSetup3");
        CHECK      (patsetup3);
        CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
        CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
        CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
        CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
        CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
        CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
	UT_ClockingTest ClkTstPatSetup3(patsetup3);
	CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());
    }
}

//-----------------------------------------------------------------------------
TEST(CheckAutoComputeSetting)
{
    // Restore the PatSetup setting
    RestorePatSetupSettings();

    // Test on PatSetup1
    EVO_PatSetup *patsetup1 = getPatternSetup("PatSetup1");
    CHECK      (patsetup1);
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    UT_ClockingTest ClkTstPatSetup1(patsetup1);
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());
    // Set auto compute on
    patsetup1->SetAutoComputeBasePeriod(true);
    // Verify auto compute on and no primary period
    CHECK_EQUAL( true, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup1.GetBasePeriodMode());

    // Test on PatSetup2
    EVO_PatSetup *patsetup2 = getPatternSetup("PatSetup2");
    CHECK      (patsetup2);
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    UT_ClockingTest ClkTstPatSetup2(patsetup2);
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());
    // Set auto compute on
    patsetup2->SetAutoComputeBasePeriod(true);
    // Verify auto compute on and no primary period
    CHECK_EQUAL( true, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup2.GetBasePeriodMode());

    // Test on PatSetup3
    EVO_PatSetup *patsetup3 = getPatternSetup("PatSetup3");
    CHECK      (patsetup3);
    CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
    UT_ClockingTest ClkTstPatSetup3(patsetup3);
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());
    // Set auto compute on
    patsetup3->SetAutoComputeBasePeriod(true);
    // Verify auto compute on and no primary period
    CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());
}


//-----------------------------------------------------------------------------
TEST(CheckPrimaryPeriodSetting)
{
    // Restore the PatSetup setting
    RestorePatSetupSettings();

    // Test on PatSetup1
    EVO_PatSetup *patsetup1 = getPatternSetup("PatSetup1");
    CHECK      (patsetup1);
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup1(patsetup1);
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());
    // Set primary period on
    patsetup1->SetClockPrimaryPeriod(Clocking::T0,0, true);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL( true, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup1.GetBasePeriodMode());

    // Test on PatSetup2
    EVO_PatSetup *patsetup2 = getPatternSetup("PatSetup2");
    CHECK      (patsetup2);
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup2(patsetup2);
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());
    // Set primary period on
    patsetup2->SetClockPrimaryPeriod(Clocking::C0,0, true);
    // Verify primary period on and auto compute is off
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());

    // Test on PatSetup3
    EVO_PatSetup *patsetup3 = getPatternSetup("PatSetup3");
    CHECK      (patsetup3);
    CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup3(patsetup3);
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());
    // Set primary period on
    patsetup3->SetClockPrimaryPeriod(Clocking::T0,1, true);
    // Verify primary period on and auto compute is off
    CHECK_EQUAL(false, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL( true, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup3.GetBasePeriodMode());
}


//-----------------------------------------------------------------------------
TEST(PatSetupGoingToPeriodAdder)
{
    // Restore the PatSetup setting
    RestorePatSetupSettings();

    // Test on PatSetup1
    EVO_PatSetup *patsetup1 = getPatternSetup("PatSetup1");
    CHECK      (patsetup1);
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup1(patsetup1);
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());
    // Set AutoCompute to OFF
    patsetup1->SetAutoComputeBasePeriod(false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());
    // Set PrimaryPeriod to OFF
    patsetup1->SetClockPrimaryPeriod(Clocking::T0,0, false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());
    // Set PrimaryPeriod to OFF
    patsetup1->SetClockPrimaryPeriod(Clocking::C0,0, false);
    patsetup1->SetClockPrimaryPeriod(Clocking::T0,1, false);
    patsetup1->SetClockPrimaryPeriod(Clocking::C0,1, false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());

    // Test on PatSetup2
    EVO_PatSetup *patsetup2 = getPatternSetup("PatSetup2");
    CHECK      (patsetup2);
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup2(patsetup2);
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());
    // Set AutoCompute to OFF
    patsetup2->SetAutoComputeBasePeriod(false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());
    // Set PrimaryPeriod to OFF
    patsetup2->SetClockPrimaryPeriod(Clocking::T0,0, false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());
    // Set PrimaryPeriod to OFF
    patsetup2->SetClockPrimaryPeriod(Clocking::C0,0, false);
    patsetup2->SetClockPrimaryPeriod(Clocking::T0,1, false);
    patsetup2->SetClockPrimaryPeriod(Clocking::C0,1, false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup2.GetBasePeriodMode());

    // Test on PatSetup3
    EVO_PatSetup *patsetup3 = getPatternSetup("PatSetup3");
    CHECK      (patsetup3);
    CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup3(patsetup3);
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());
    // Set AutoCompute to OFF
    patsetup3->SetAutoComputeBasePeriod(false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup3.GetBasePeriodMode());
    // Set PrimaryPeriod to OFF
    patsetup3->SetClockPrimaryPeriod(Clocking::T0,0, false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup3.GetBasePeriodMode());
    // Set PrimaryPeriod to OFF
    patsetup3->SetClockPrimaryPeriod(Clocking::C0,0, false);
    patsetup3->SetClockPrimaryPeriod(Clocking::T0,1, false);
    patsetup3->SetClockPrimaryPeriod(Clocking::C0,1, false);
    // Verify primary period on and auto compute
    CHECK_EQUAL(false, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup3.GetBasePeriodMode());
}


//-----------------------------------------------------------------------------
TEST(PatSetupRemoveWaveformRef)
{
    // Restore the PatSetup setting
    RestorePatSetupSettings();

    // Test on PatSetup1
    EVO_PatSetup *patsetup1 = getPatternSetup("PatSetup1");
    CHECK      (patsetup1);
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup1(patsetup1);
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());

    // Remove TimeSet
    patsetup1->RemoveWaveformRef(0, true);
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    1, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup1->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());

    // Remove TimeSet
    patsetup1->RemoveWaveformRef(0, true);
    CHECK_EQUAL(false, patsetup1->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    0, patsetup1->GetNumTimeSets());
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup1.GetBasePeriodMode());

    // Test on PatSetup2
    EVO_PatSetup *patsetup2 = getPatternSetup("PatSetup2");
    CHECK      (patsetup2);
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup2->GetNumTimeSets());
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup2(patsetup2);
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());

    // Remove TimeSet
    patsetup2->RemoveWaveformRef(1, true);
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    1, patsetup2->GetNumTimeSets());
    CHECK_EQUAL( true, patsetup2->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup2->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(EVs_PrimaryPerMode, ClkTstPatSetup2.GetBasePeriodMode());

    // Remove TimeSet
    patsetup2->RemoveWaveformRef(0, true);
    CHECK_EQUAL(false, patsetup2->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    0, patsetup2->GetNumTimeSets());
    CHECK_EQUAL(EVs_PeriodAddrMode, ClkTstPatSetup2.GetBasePeriodMode());

    EVO_PatSetup *patsetup3 = getPatternSetup("PatSetup3");
    CHECK      (patsetup3);
    CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    2, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,1));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,1));
    UT_ClockingTest ClkTstPatSetup3(patsetup3);
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());

    // Remove TimeSet
    patsetup3->RemoveWaveformRef(0, true);
    CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    1, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::T0,0));
    CHECK_EQUAL(false, patsetup3->GetClockPrimaryPeriod(Clocking::C0,0));
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());

    // Remove TimeSet
    patsetup3->RemoveWaveformRef(0, true);
    CHECK_EQUAL( true, patsetup3->GetAutoComputeBasePeriod());
    CHECK_EQUAL(    0, patsetup3->GetNumTimeSets());
    CHECK_EQUAL(EVs_AutoConfigMode, ClkTstPatSetup3.GetBasePeriodMode());
}


//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL("TestPatSetup.uno");

//==============================================================================
