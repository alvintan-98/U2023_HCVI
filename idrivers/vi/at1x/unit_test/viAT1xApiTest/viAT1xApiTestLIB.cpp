/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 *************************************************************************/

#ifndef RUNTIMEDATA_HXX
#endif

#include "utl_PinML.h"

#include "vi/at1x/at1xHelper.h"

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using namespace PHX_AT1x;
using namespace SEG1;
using namespace CPIN;
using namespace CHEZ;

#include <support_lib/at1x/include/at1xUnitTestDebug.h>

#define EnableTest_Defaults                        1
#define EnableTest_Initialize                      1
#define EnableTest_Constraints                     1
#define EnableTest_NoOp                            1
#define EnableTest_Positive                        1
#define EnableTest_RegisterCheck                   1
#define EnableTest_bdmsAT1xApiTestDebug            1
#define EnableTest_Negative                        1

#define EnableTest_NegativeUnsupportedApi         (1 && EnableTest_Negative)
#define EnableTest_NegativeUnsupportedParameters  (1 && EnableTest_Negative)
#define EnableTest_NegativeMiscellaneous          (1 && EnableTest_Negative)
#define EnableTest_PositiveCacheCheck              1
#define EnableTest_PositiveRegisterCheck           1
#define EnableTest_viAT1xApiTestDebug              1
#define EnableTest_PositiveUnsupportedApi          1

#define EnableCategory_Initialize              1
#define EnableCategory_GangingConfiguration    1
#define EnableCategory_Connect                 1
#define EnableCategory_Triggers                1
#define EnableCategory_Clamps                  1
#define EnableCategory_Force                   1
#define EnableCategory_Measure                 1
#define EnableCategory_Ripple                  1
#define EnableCategory_Ammeter                 1
#define EnableCategory_Waveform                1
#define EnableCategory_TransientDetect         1
#define EnableCategory_SequenceDefinition      1
#define EnableCategory_SequenceControl         1
#define EnableCategory_Miscellaneous           1
#define EnableCategory_Sequence                1

#define RAILS_POSITIVE_POLARITY  0
#define RAILS_NEGATIVE_POLARITY  1

#define CHECK_DBG_CHSW_STATE     (isTester())
using namespace UTL;
extern UTL_PROPERTY_MANAGER* viPropertyManager;

////////////////////////////////////////////////////////////////////////////////
// Default values.
// Defaults to be tested after test program load, after start-of-test, and after Initialize
//
#if EnableTest_Defaults
TEST(Defaults)
{
    PrintTestName();
    PinML pg100("P00");
    PinML pg90("P24");
    PinML pins = pg100+pg90;

    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // GangingConfiguration
    if (EnableCategory_GangingConfiguration)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_HOT, VI.GetSwitchMode(pins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins,VI_TRIGGER_START)));
        VERBOSE_CHECK("" == VI.GetMeasureTriggerSyncRef(pins,VI_TRIGGER_START));
        VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetMeasureTriggerDelay(pins), 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force
    if (EnableCategory_Force)
    {
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetForceV(pins),1e-9));

        VERBOSE_CHECK(checkClose(pg100, 100, VI.GetForceVRange(pins),1e-9));
        VERBOSE_CHECK(checkClose(pg90, 100, VI.GetForceVRange(pins),1e-9));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        VERBOSE_CHECK(checkClose(pins, 20e-6, VI.GetMeasureDelay(pins), 1e-16));
        VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins)));
        VERBOSE_CHECK(checkEqual(MEASURE_PARALLEL, VI.GetMeasureMethod()));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));

        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_I, VI.GetMeasureType(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, 1, VI.GetSamplesAverageCount(pins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
        VERBOSE_CHECK(checkEqual(pins, false, VI.GetTransientEnable(pins)));
        VERBOSE_CHECK(checkClose(pins, 100, VI.GetTransientHighLimit(pins),1e-9));
        VERBOSE_CHECK(checkClose(pins, -100, VI.GetTransientLowLimit(pins),1e-9));
        VERBOSE_CHECK(checkEqual(pins, VI_TRANSIENT_TRIP_NONE, VI.GetTransientMode(pins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
        VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-16));
        VERBOSE_CHECK(checkEqual(pins, VI_ACCURACY_HIGH, VI.GetAccuracy(pins)));
        //qqq negative VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState(pins)));

        VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetRailVmin(pins), 1e-16));
        VERBOSE_CHECK(checkClose(pins, 100, VI.GetRailVmax(pins), 1e-16));
        VERBOSE_CHECK(checkClose(1.0, VI.GetTimeout(), 1e-16));
        VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE, VI.ReadAlarms(pins)));
        VERBOSE_CHECK(checkClose(pins, UTL_VOID_VALUE, VI.ReadOutputResistance(pins), 1e-16));

        VERBOSE_CHECK(checkClose(1.0,VI.GetTimeout (),1e-9));
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if EnableTest_Initialize
TEST (Initialize)
{
    PrintTestName();

    PinML pg100("P00");
    PinML pg90("P24");
    PinML pins = pg100 + pg90;

    int numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    VERBOSE(VI.SetMeasureIRange(pins, 12.7e-3));
    VERBOSE_CHECK(checkClose(pins, 12.7e-3, VI.GetMeasureIRange (pins), 1e-9));

    VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_SAMPLES, UTL_VOID, 10, 20e-6, 1));
    VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkClose(pins, 20e-6, VI.GetMeasureDelay(pins), 1e-9));
    VERBOSE_CHECK(checkEqual(pins, 10, VI.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1, VI.GetSamplesAverageCount(pins)));

     ////////////////////////////////////////////////////////////////////////////
    // Triggers
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetMeasureTriggerDelay(pins), 1e-16));
    VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
    VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, VI.GetMeasureTriggerConnectState(pins,VI_TRIGGER_START)));
    VERBOSE_CHECK(StringS1D(numPins,"SyncRef1") == VI.GetMeasureTriggerSyncRef(pins,VI_TRIGGER_START));

    ////////////////////////////////////////////////////////////////////////////
    // Force
    VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(20), FloatM(30),FloatM(10)));
    VERBOSE_CHECK(checkClose(pins, 20, VI.GetForceV (pins), 1e-9));
    VERBOSE_CHECK(checkClose(pins, 100, VI.GetForceVRange (pins), 1e-9));
    VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetRailVmin(pins), 1e-16));
    VERBOSE_CHECK(checkClose(pins, 100, VI.GetRailVmax(pins), 1e-16));

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 6.0, 0.0));
    VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_V, VI.GetTransientType(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins)));
    VERBOSE_CHECK(checkClose(pins, 6.0, VI.GetTransientHighLimit(pins),1e-9));
    VERBOSE_CHECK(checkClose(pins, -100.0, VI.GetTransientLowLimit(pins),1e-9));
    VERBOSE_CHECK(checkEqual(pins, true, VI.GetTransientEnable(pins)));

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous
    VERBOSE(VI.SetAccuracy ( pins, VIAccuracyS(VI_ACCURACY_LOW) ));
    VERBOSE(VI.SetTimeout ( FloatS(0.123456789) ));
    VERBOSE_CHECK(checkClose(0.123456789,VI.GetTimeout (),1e-9));

    ////////////////////////////////////////////////////////////////////////////
    //Initialize and Check
    VERBOSE(VI.Initialize(pins));
    // Check that timeout had been re-inital to 1
    VERBOSE_CHECK(checkClose(1, VI.GetTimeout (),1e-9));


    if (1) //qqq // NOTE: No updates are made to Transient Detect (TD) setup (including Enable/Disable) as part of VI.Initialize()
    {
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 100.0, -100.0));
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 100.0, -100.0));
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 100.0, -100.0));
        VERBOSE(VI.DisableTransientDetect(pins));
    }


    ////////////////////////////////////////////////////////////////////////////
    // Connect
    VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectDZMode(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_HOT, VI.GetSwitchMode(pins)));

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins,VI_TRIGGER_START)));
    VERBOSE_CHECK("" == VI.GetMeasureTriggerSyncRef(pins,VI_TRIGGER_START));

    ////////////////////////////////////////////////////////////////////////////
    // Force
    VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
    VERBOSE_CHECK(checkClose(pins, 0, VI.GetForceV(pins),1e-9));

    VERBOSE_CHECK(checkClose(pg100, 100, VI.GetForceVRange(pins),1e-9));
    VERBOSE_CHECK(checkClose(pg90, 100, VI.GetForceVRange(pins),1e-9));

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    VERBOSE_CHECK(checkClose(pins, 20e-6, VI.GetMeasureDelay(pins), 1e-16));
    VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins)));
    VERBOSE_CHECK(checkEqual(MEASURE_PARALLEL, VI.GetMeasureMethod()));
    VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));

    VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_I, VI.GetMeasureType(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1, VI.GetSamplesAverageCount(pins)));

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    VERBOSE_CHECK(checkEqual(pins, false, VI.GetTransientEnable(pins)));
    VERBOSE_CHECK(checkClose(pins, 100, VI.GetTransientHighLimit(pins),1e-9));
    VERBOSE_CHECK(checkClose(pins, -100, VI.GetTransientLowLimit(pins),1e-9));
    VERBOSE_CHECK(checkEqual(pins, VI_TRANSIENT_TRIP_NONE, VI.GetTransientMode(pins)));

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous

    VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-16));
    VERBOSE_CHECK(checkEqual(pins, VI_ACCURACY_HIGH, VI.GetAccuracy(pins)));

    // last force 20V put it to positive rail so rail range = 0..100
    VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetRailVmin(pins), 1e-16));
    VERBOSE_CHECK(checkClose(pins, 100, VI.GetRailVmax(pins), 1e-16));
    VERBOSE_CHECK(checkClose(1.0, VI.GetTimeout(), 1e-16));
    VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE, VI.ReadAlarms(pins)));
    VERBOSE_CHECK(checkClose(pins, UTL_VOID_VALUE, VI.ReadOutputResistance(pins), 1e-16));

    VERBOSE_CHECK(checkClose(1.0,VI.GetTimeout (),1e-9));

}
#endif

////////////////////////////////////////////////////////////////////////////////
// Test the Constraints routines
#if EnableTest_Constraints
TEST(Constraints)
{
    PrintTestName();
    PinML pg100("P00");
    PinML pg90("P24");
    PinML pins = pg100 + pg90;
    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // GangingConfiguration
    if (EnableCategory_GangingConfiguration)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps
    if (EnableCategory_Clamps)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force
    if (EnableCategory_Force)
    {
        FloatS1D max;
        FloatS1D min;
        VI.GetConstraints(pg100, VI_CONSTR_VFORCE, max, min);
        VERBOSE_CHECK(checkClose(pg100,+100, max, 1e-16));
        VERBOSE_CHECK(checkClose(pg100,-100, min, 1e-16));

        VI.GetConstraints(pg90, VI_CONSTR_VFORCE, max, min);
        VERBOSE_CHECK(checkClose(pg90,+100, max, 1e-16));
        VERBOSE_CHECK(checkClose(pg90,-100, min, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        FloatS1D fmax;
        FloatS1D fmin;
        IntS1D imax;
        IntS1D imin;

        VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
        VERBOSE_CHECK(checkClose(pins,+12.7e-3, fmax, 1e-16));
        VERBOSE_CHECK(checkClose(pins,-12.7e-3, fmin, 1e-16));

        VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
        VERBOSE_CHECK(checkClose(pins,20e-6*8192, fmax, 1e-16));
        VERBOSE_CHECK(checkClose(pins,20e-6*1, fmin, 1e-16));

        VI.GetConstraints(pins, VI_CONSTR_MEASURE_TRIGGER_DELAY, fmax, fmin);
        VERBOSE_CHECK(checkClose(pins, 20e-3, fmax, 1e-16));
        VERBOSE_CHECK(checkClose(pins, 0.0, fmin, 1e-16));

        VI.GetConstraints(pg90, VI_CONSTR_MEASURE_SAMPLES, imax, imin);
        VERBOSE_CHECK(imax == 1024);
        VERBOSE_CHECK(imin == 1);
//        VERBOSE_CHECK(checkEqual(pins, 1024, imin));
//        VERBOSE_CHECK(checkEqual(pins, 1024, imax));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
        FloatS1D fmax;
        FloatS1D fmin;
        VI.GetConstraints(pins, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin);
        VERBOSE_CHECK(checkClose(pins, 100.0, fmax, 1e-16));
        VERBOSE_CHECK(checkClose(pins, -100.0, fmin, 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Scratch)
{
    PrintTestName();
    PinML pins("P00");
    PinM pin("P00");
    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // GangingConfiguration
    if (EnableCategory_GangingConfiguration)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps
    if (EnableCategory_Clamps)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force
    if (EnableCategory_Force)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if EnableTest_PositiveCacheCheck
TEST(Positive)
{
    PrintTestName();
    PinML pg100("P00"), pg100_dig("P00_DIG"), pg100_dc("P00_DC");
    PinML pg90("P24"), pg90_dig("P24_DIG"), pg90_dc("P24_DC");
    PinML pg80("P17"), pg80_dig("P17_DIG"), pg80_dc("P17_DC");
    PinML pins = pg100+pg90+pg80;
    PinML pins_dig = pg100_dig+pg90_dig+pg80_dig;
    PinML pins_dc = pg100_dc+pg90_dc+pg80_dc;
    PinM pin("P00");

    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        VERBOSE(VI.Initialize(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // GangingConfiguration
    if (EnableCategory_GangingConfiguration)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        // Connect
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        VERBOSE(VI.Disconnect (pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));

        VERBOSE(VI.Disconnect (pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE));
        // equivalent of disconnect
        VERBOSE(VI.Connect (pins, VI_DISCONNECTED, VI_MODE_REMOTE));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_DISCHARGE));
        // equivalent of disconnect
        VERBOSE(VI.Connect (pins, VI_DISCONNECTED, VI_MODE_DISCHARGE));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));         

        VERBOSE(VI.Connect (pins, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins,VI_MODE_LOCAL)));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        VERBOSE(VI.Disconnect (pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        VERBOSE(VI.Connect (pins, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins,VI_MODE_REMOTE)));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));

        VERBOSE(VI.Disconnect (pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        VERBOSE(VI.Connect (pins, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins,VI_MODE_REMOTE)));
        // equivalent of disconnect
        VERBOSE(VI.Connect (pins, VIConnectPathM1D(numPins,VI_DISCONNECTED), VIConnectModeM1D(numPins,VI_MODE_REMOTE)));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        // Non-scalar connect testing
        VIConnectPathM1D nonScalarConnPaths(numPins, VI_DISCONNECTED);
        VIConnectModeM1D nonScalarConnModes(numPins, VI_MODE_LOCAL);
        if (numPins > 1) {
            nonScalarConnPaths.SetValue(1, VI_TO_DUT);
            nonScalarConnModes.SetValue(1, VI_MODE_REMOTE);
            if (numPins > 2) {
                nonScalarConnPaths.SetValue(2, VI_TO_DUT);
                nonScalarConnModes.SetValue(2, VI_MODE_DISCHARGE);
            }
        }
        VERBOSE(VI.Connect (pins, nonScalarConnPaths, nonScalarConnModes));
        VERBOSE_CHECK(checkEqual(pins, nonScalarConnPaths, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, nonScalarConnModes, VI.GetConnectMode(pins)));
        VERBOSE(VI.Disconnect (pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        // Have connect path scalar, connect mode as non-scalar
        nonScalarConnPaths = VI_DISCONNECTED;
        nonScalarConnModes.SetValue(0, VI_MODE_DISCHARGE);
        VERBOSE(VI.Connect (pins, nonScalarConnPaths, nonScalarConnModes));
        VERBOSE_CHECK(checkEqual(pins, nonScalarConnPaths, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        VERBOSE(VI.Disconnect (pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        // DISCHARGE test for all pins
        PinML allpins("AllPins");
        VERBOSE(VI.Connect (allpins, VI_TO_DUT, VI_MODE_DISCHARGE));
        VERBOSE_CHECK(checkEqual(allpins, VI_TO_DUT, VI.GetConnectPath(allpins)));
        VERBOSE_CHECK(checkEqual(allpins, VI_MODE_DISCHARGE, VI.GetConnectMode(allpins)));

        VERBOSE(VI.Disconnect (allpins));
        VERBOSE_CHECK(checkEqual(allpins, VI_DISCONNECTED, VI.GetConnectPath(allpins)));
        VERBOSE_CHECK(checkEqual(allpins, VI_MODE_LOCAL, VI.GetConnectMode(allpins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        PinM trigOut1("TrigOut1");
        PinM trigOut2("TrigOut1");
        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        // Not needed in SUT
        // VERBOSE(SYS.ConnectSyncRef(trigOut1, "SyncRef1"));
        // VERBOSE(SYS.ConnectSyncRef(trigOut2, "SyncRef2"));

        VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, VI.GetMeasureTriggerConnectState(pins,VI_TRIGGER_START)));
        VERBOSE_CHECK(StringS1D(numPins,"SyncRef1") == VI.GetMeasureTriggerSyncRef(pins,VI_TRIGGER_START));

        if (1)  // Doubtful check
        {
            IntM1D syncLine(numPins, -1);
            VERBOSE(viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, pins, syncLine));
            VERBOSE_CHECK(checkEqual(pins, 0, syncLine));
        }

        VERBOSE(VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins,VI_TRIGGER_START)));
        VERBOSE_CHECK(StringS1D(numPins,"") == VI.GetMeasureTriggerSyncRef(pins,VI_TRIGGER_START));

        VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef2"));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, VI.GetMeasureTriggerConnectState(pins,VI_TRIGGER_START)));
        VERBOSE_CHECK(StringS1D(numPins,"SyncRef2") == VI.GetMeasureTriggerSyncRef(pins,VI_TRIGGER_START));

        if (1)  // Doubtful check
        {
            IntM1D syncLine(numPins, -1);
            VERBOSE(viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, pins, syncLine));
            VERBOSE_CHECK(checkEqual(pins, 1, syncLine));
        }
        VERBOSE(VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps
    if (EnableCategory_Clamps)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force
    if (EnableCategory_Force)
    {

        PinML firstSegPin(pg100);
        PinML secondSegPin(pg80+pg90);

        // Put forceV to 0 for all pins to change to negative rail
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));
        
        // Now force pg80+pg90 to -4V, since pg80 & pg90 belong to 2nd segment, they will both program to -4V, the other channels in segment 1 will also -4
        // but the polarity for whole at1x board is now NEG        
        VERBOSE(VI.Connect(secondSegPin, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ForceV(secondSegPin, -4.0));
        VERBOSE_CHECK(checkClose(pins, -4.0, VI.GetForceV(pins), 10e-9));
        VERBOSE_CHECK(checkClose(firstSegPin, -4.0, VI.GetForceV(firstSegPin), 10e-9));
        VERBOSE_CHECK(checkClose(secondSegPin, -4.0, VI.GetForceV(secondSegPin), 10e-9));
        
        // Check BD_DAC_REF_PRIME regs
        UnsignedM1D pforceSet1 = regRead(firstSegPin, BD_DAC_REF_PRIME, BD_DAC_REF_PRIME_VAL, BD_DAC_REF_PRIME_VAL_OFFSET);
        double pforceFinal1 = AT1x_HELPER::decodeADC(pforceSet1[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))) + BD_DAC_REF_PRIME_VAL_OFFSET, BD_DAC_REF_PRIME_VAL_LSB);
        VERBOSE_CHECK(checkClose(firstSegPin, -4.0, pforceFinal1, 100e-3));
        UnsignedM1D pforceSet2 = regRead(secondSegPin, BD_DAC_REF_PRIME, BD_DAC_REF_PRIME_VAL, BD_DAC_REF_PRIME_VAL_OFFSET);
        double pforceFinal2 = AT1x_HELPER::decodeADC(pforceSet2[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))) + BD_DAC_REF_PRIME_VAL_OFFSET, BD_DAC_REF_PRIME_VAL_LSB);
        VERBOSE_CHECK(checkClose(secondSegPin, -4.0, pforceFinal2, 100e-3));
        UnsignedM1D forceSet1, forceSet2;
        double forceFinal1, forceFinal2;
            
        // Check BD_DAC_REF
        forceSet1 = regRead(firstSegPin, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal1 = AT1x_HELPER::decodeADC(forceSet1[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        // DN::::TODO::::VERBOSE_CHECK(checkClose(firstSegPin, -4.0, forceFinal1, 100e-3));
        forceSet2 = regRead(secondSegPin, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal2 = AT1x_HELPER::decodeADC(forceSet2[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        // DN::::TODO::::VERBOSE_CHECK(checkClose(secondSegPin, -4.0, forceFinal2, 100e-3));
        
        // set whole groups to 0V, still stay at NEG rail
        VERBOSE(VI.Connect(firstSegPin, VI_TO_DUT, VI_MODE_LOCAL)); // both segments pins are now connected
        VERBOSE(VI.ForceV(pins, 0));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetForceV (pins), 1e-9));
        VERBOSE_CHECK(checkClose(pins, -100, VI.GetForceVRange (pins), 1e-9));
        // Check BD_DAC_REF_PRIME regs
        pforceSet1 = regRead(firstSegPin, BD_DAC_REF_PRIME, BD_DAC_REF_PRIME_VAL, BD_DAC_REF_PRIME_VAL_OFFSET);
        pforceFinal1 = AT1x_HELPER::decodeADC(pforceSet1[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))) + BD_DAC_REF_PRIME_VAL_OFFSET, BD_DAC_REF_PRIME_VAL_LSB);
        VERBOSE_CHECK(checkClose(firstSegPin, 0.0, pforceFinal1, 100e-3));
        pforceSet2 = regRead(secondSegPin, BD_DAC_REF_PRIME, BD_DAC_REF_PRIME_VAL, BD_DAC_REF_PRIME_VAL_OFFSET);
        pforceFinal2 = AT1x_HELPER::decodeADC(pforceSet2[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))) + BD_DAC_REF_PRIME_VAL_OFFSET, BD_DAC_REF_PRIME_VAL_LSB);
        VERBOSE_CHECK(checkClose(secondSegPin, 0.0, pforceFinal2, 100e-3));
        // Check BD_DAC_REF
        forceSet1 = regRead(firstSegPin, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal1 = AT1x_HELPER::decodeADC(forceSet1[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        VERBOSE_CHECK(checkClose(firstSegPin, 0.0, forceFinal1, 100e-3));
        forceSet2 = regRead(secondSegPin, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
        forceFinal2 = AT1x_HELPER::decodeADC(forceSet2[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
        VERBOSE_CHECK(checkClose(secondSegPin, 0.0, forceFinal2, 100e-3));
        VERBOSE(VI.Disconnect(secondSegPin));
        
        // Change positive rail for firstSegPin
        VERBOSE(VI.SetRailsV(firstSegPin, 100, 0.0, UTL_VOID));        
        VERBOSE(VI.ForceV(firstSegPin, FloatM1D(firstSegPin.GetNumPins(), 10)));
        VERBOSE_CHECK(checkClose(pins, 10, VI.GetForceV (pins), 1e-9));
        VERBOSE_CHECK(checkClose(pins, 100, VI.GetForceVRange (pins), 1e-9));

        VERBOSE(VI.ForceV(pins, 20, 30));
        VERBOSE_CHECK(checkClose(pins, 20, VI.GetForceV (pins), 1e-9));
        VERBOSE_CHECK(checkClose(pins, 100, VI.GetForceVRange (pins), 1e-9));

        // force 0.0V first prior to change rail
        VERBOSE(VI.ForceV(pins, FloatM1D(numPins, 0), FloatM1D(numPins, 100)));
        VERBOSE(VI.SetRailsV(pins, 0.0, -100.0, UTL_VOID));        

        VERBOSE(VI.ForceV(pins, FloatM1D(numPins, -40), FloatM1D(numPins, 100)));
        VERBOSE_CHECK(checkClose(pins, -40, VI.GetForceV (pins), 1e-9));
        VERBOSE_CHECK(checkClose(pins, -100, VI.GetForceVRange (pins), 1e-9));

        VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(0), FloatM(10),FloatM(10)));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetForceV (pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, -100, VI.GetForceVRange (pin), 1e-9));

        // Change rail
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));
        VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(20), FloatM(30),FloatM(10)));
        VERBOSE_CHECK(checkClose(pins, 20, VI.GetForceV (pins), 1e-9));
        VERBOSE_CHECK(checkClose(pins, 100, VI.GetForceVRange (pins), 1e-9));

        {
//qqq enhance later this section  with different values and checks.
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM1D(numPins,10), FloatM1D(numPins,100.0), FloatM1D(numPins,0)));
            VERBOSE_CHECK(checkClose(pins, 10, VI.GetForceV (pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100, VI.GetForceVRange (pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(20), FloatM(100), FloatM(0), FloatM(0)));
            VERBOSE_CHECK(checkClose(pins, 20, VI.GetForceV (pin), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100, VI.GetForceVRange (pin), 1e-9));
            VERBOSE_CHECK(checkEqual(pin, VI_FORCE_V, VI.GetForceType(pin)));

            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(30), FloatM(100), FloatM(0), FloatM(0)));
            VERBOSE_CHECK(checkClose(pins, 30, VI.GetForceV (pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100, VI.GetForceVRange (pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            // force 0.0V first prior to change rail and set force to -10V
            VERBOSE(VI.ForceV(pins, FloatM1D(numPins, 0), FloatM1D(numPins, 100)));
            VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));
            
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM1D(numPins,-10.0), FloatM1D(numPins,-100.0), FloatM1D(numPins,0), FloatM1D(numPins,0)));
            VERBOSE_CHECK(checkClose(pins, -10.0, VI.GetForceV (pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, -100.0, VI.GetForceVRange (pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            VERBOSE(VI.ForceV(pins, FloatM1D(numPins, 0), FloatM1D(numPins, 100)));
            VERBOSE(VI.Disconnect(pins));
            VERBOSE(VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL));
            VERBOSE(VI.Force (pin, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_APPLY));
            VERBOSE(VI.Force (pin, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_REMOVE));
            VERBOSE(VI.Force (pin, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_CONNECT));
            VERBOSE(VI.Force (pin, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_ENABLE));
            VERBOSE(VI.Force (pin, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_DISABLE));
            VERBOSE(VI.Disconnect(pin));
            VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_APPLY));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_REMOVE));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_CONNECT));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_APPLY));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_ENABLE));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_DISABLE));

            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_APPLY));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_REMOVE));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_CONNECT));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_APPLY));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_ENABLE));
            VERBOSE(VI.Force (pins, VI_FORCE_V, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_DISABLE));
        }
        VERBOSE(VI.Disconnect (pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        // Set/Get MeasureSamples
        VERBOSE(VI.SetMeasureSamples(pin,100));
        VERBOSE_CHECK(checkEqual(pin,100, VI.GetMeasureSamples(pin)));

        VERBOSE(VI.SetMeasureSamples(pin,1));
        VERBOSE_CHECK(checkEqual(pin,1, VI.GetMeasureSamples(pin)));
        
        VERBOSE(VI.SetMeasureSamples(pin,1024));
        VERBOSE_CHECK(checkEqual(pin,1024, VI.GetMeasureSamples(pin)));
                
        VERBOSE(VI.SetMeasureSamples(pins,UnsignedM1D(numPins,100)));
        VERBOSE_CHECK(checkEqual(pins,100, VI.GetMeasureSamples(pins)));

        // Set/Get SetMeasureDelay
        VERBOSE(VI.SetMeasureDelay(pins, 30e-6));
        VERBOSE_CHECK(checkClose(pins, 40e-6, VI.GetMeasureDelay(pins), 1e-16));
        
        VERBOSE(VI.SetMeasureDelay(pins, 25e-6));
        VERBOSE_CHECK(checkClose(pins, 20e-6, VI.GetMeasureDelay(pins), 1e-16));

        VERBOSE(VI.SetMeasureDelay(pins, 20e-6));
        VERBOSE_CHECK(checkClose(pins, 20e-6, VI.GetMeasureDelay(pins), 1e-16));

        VERBOSE(VI.SetMeasureDelay(pins, 4096 * 20e-6));
        VERBOSE_CHECK(checkClose(pins, 4096 * 20e-6, VI.GetMeasureDelay(pins), 1e-16));

        VERBOSE_CHECK(checkClose(pin, 0.0, VI.GetMeasureTriggerDelay(pin), 1e-16));
        VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetMeasureTriggerDelay(pins), 1e-16));

        VERBOSE(VI.SetMeasureTriggerDelay(pins, FloatM(UTL_VOID)));
        VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetMeasureTriggerDelay(pins), 1e-16));

        VERBOSE(VI.SetMeasureTriggerDelay(pins, FloatM(20e-9)));
        VERBOSE_CHECK(checkClose(pins, 20e-9, VI.GetMeasureTriggerDelay(pins), 1e-16));

        VERBOSE(VI.SetMeasureTriggerDelay(pins, FloatM1D(pins.GetNumPins(), 35e-9)));
        VERBOSE_CHECK(checkClose(pins, 40e-9, VI.GetMeasureTriggerDelay(pins), 1e-9));

        VERBOSE(VI.SetMeasureMethod (MEASURE_PARALLEL));
        VERBOSE_CHECK(checkEqual(MEASURE_PARALLEL, VI.GetMeasureMethod ()));
        VERBOSE(VI.SetMeasureMethod (MEASURE_SERIAL));
        VERBOSE_CHECK(checkEqual(MEASURE_SERIAL, VI.GetMeasureMethod ()));
        VERBOSE(VI.SetMeasureIRange(pin, 12.7e-3));
        VERBOSE_CHECK(checkClose(pin, 12.7e-3, VI.GetMeasureIRange(pin), 1e-9));
        VERBOSE(VI.SetMeasureIRange(pins, 12.7e-3));
        VERBOSE_CHECK(checkClose(pins, 12.7e-3, VI.GetMeasureIRange (pins), 1e-9));
        VERBOSE(VI.ClearMeasurements(pins));

        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1");
        VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_AVERAGE));

        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins,VI_TRIGGER_START)));

        VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_AVERAGE));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins)));
        VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_SAMPLES));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins)));
        VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_SAMPLES, UTL_VOID, 1, 20e-6, 1));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkClose(pins, 20e-6, VI.GetMeasureDelay(pins), 1e-9));
        VERBOSE_CHECK(checkEqual(pins, 1, VI.GetMeasureSamples(pins)));
        VERBOSE_CHECK(checkEqual(pins, 1, VI.GetSamplesAverageCount(pins)));

        UnsignedM floatCountsM;
        unsigned int samplesArray[3] = { 1, 100, 1024 };        
        
        for (int i = 0; i < 3; ++i)
        {
            unsigned int numSamples = samplesArray[i];
            VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_SAMPLES, UTL_VOID, numSamples, 20e-6*numSamples, 1));        
            VERBOSE(VI.ReadMeasureCount(pin, floatCountsM, (FloatM)UTL_VOID /* simCount */));
            VERBOSE(VI.StartMeasure (pins,VI_MEASURE_I,VI_MEASURE_AVERAGE));
            VERBOSE(VI.ReadMeasureCount(pin, floatCountsM, (FloatM)UTL_VOID /* simCount */));
        }

        FloatM2D floatSamplesM1D;
        VERBOSE(VI.ReadMeasureSamples(pin, floatSamplesM1D, (FloatM)UTL_VOID /* simISamples */));
        FloatM2D floatSamplesM2D;
        VERBOSE(VI.ReadMeasureSamples(pins, floatSamplesM2D, (FloatM)UTL_VOID /* simISamples */));

        FloatM floatAverageM;
        VERBOSE(VI.ReadMeasureAverage(pin, floatAverageM, (FloatM)UTL_VOID /* simIAverage */));
        FloatM1D floatAverageM1D;
        VERBOSE(VI.ReadMeasureAverage(pins, floatAverageM1D, (FloatM)UTL_VOID /* simIAverage */));

        UnsignedM floatWFCountsM;
        VERBOSE(VI.ReadMeasureWaveformCount(pin, floatWFCountsM, (FloatM)UTL_VOID /* simWFCount */));
        UnsignedM1D floatWFCountsM1D;
        VERBOSE(VI.ReadMeasureWaveformCount(pins, floatWFCountsM1D, (FloatM)UTL_VOID /* simWFCount */));

        FloatS floatDataSampleRate;
        FloatM1D floatMeasureWFM1D(1, 10);
        VERBOSE(VI.ReadMeasureWaveform(pin, floatDataSampleRate, floatMeasureWFM1D, (FloatM)UTL_VOID /* simIWFSamples */));
        FloatM2D floatMeasureWFM2D(pins.GetNumPins(), 10);
        VERBOSE(VI.ReadMeasureWaveform(pins, floatDataSampleRate, floatMeasureWFM2D, (FloatM)UTL_VOID /* simIWFSamples */));

        VILeakageResultStruct leakageResults;
        VILeakageResultStruct leakageSimulatedValue (pins.GetNumPins(), UTL_VOID /* TM_PASS */, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
        VERBOSE(VI.ReadLeakageResults (pins, leakageResults, leakageSimulatedValue));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 10.0, -3.0));
        VERBOSE_CHECK(checkClose(pins,  100.0, VI.GetTransientHighLimit(pins),1e-9));
        VERBOSE_CHECK(checkClose(pins, -100.0, VI.GetTransientLowLimit(pins),1e-9));
        VERBOSE_CHECK(checkEqual(pins, false, VI.GetTransientEnable(pins)));

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 6.0, 0.0));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_V, VI.GetTransientType(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkClose(pins,    6.0, VI.GetTransientHighLimit(pins),1e-9));
        VERBOSE_CHECK(checkClose(pins, -100.0, VI.GetTransientLowLimit(pins),1e-9));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetTransientEnable(pins)));
        VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.GetTransientEnable(pins)));
        VERBOSE(VI.EnableTransientDetect(pins));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_V, VI.GetTransientType(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkClose(pins,    6.0, VI.GetTransientHighLimit(pins),1e-9));
        VERBOSE_CHECK(checkClose(pins, -100.0, VI.GetTransientLowLimit(pins),1e-9));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetTransientEnable(pins)));

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 0.0, -2.0));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_V, VI.GetTransientType(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_TRANSIENT_TRIP_LOW, VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkClose(pins, 100.0, VI.GetTransientHighLimit(pins),1e-9));
        VERBOSE_CHECK(checkClose(pins,  -2.0, VI.GetTransientLowLimit(pins),1e-9));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetTransientEnable(pins)));
        VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.GetTransientEnable(pins)));
        VERBOSE(VI.EnableTransientDetect(pins));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetTransientEnable(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MEASURE_V, VI.GetTransientType(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_TRANSIENT_TRIP_LOW, VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkClose(pins, 100.0, VI.GetTransientHighLimit(pins),1e-9));
        VERBOSE_CHECK(checkClose(pins,  -2.0, VI.GetTransientLowLimit(pins),1e-9));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetTransientEnable(pins)));
        VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE_CHECK(checkEqual(pins, false, VI.GetTransientEnable(pins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
        VERBOSE_CHECK(checkEqual(pin, VI_ACCURACY_HIGH, VI.GetAccuracy ( pin )));
        VERBOSE_CHECK(checkEqual(pins, VI_ACCURACY_HIGH, VI.GetAccuracy ( pins )));
  
         // Last force was -10V, now change to positive rail
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));

        VERBOSE(VI.ForceV(pins, 2.0));        
        VERBOSE_CHECK(checkClose(pin, 100, VI.GetRailVmax ( pin ), 1e-9));
        VERBOSE_CHECK(checkClose(pins, 100, VI.GetRailVmax ( pins ), 1e-9));
        VERBOSE_CHECK(checkClose(pin, 0, VI.GetRailVmin ( pin ), 1e-9));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetRailVmin ( pins ), 1e-9));
        // Change rail
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE));
        VERBOSE(VI.ForceV(pins, -2.0));        
        VERBOSE_CHECK(checkClose(pin, 0, VI.GetRailVmax ( pin ), 1e-9));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetRailVmax ( pins ), 1e-9));
        VERBOSE_CHECK(checkClose(pin, -100, VI.GetRailVmin ( pin ), 1e-9));
        VERBOSE_CHECK(checkClose(pins, -100, VI.GetRailVmin ( pins ), 1e-9));

        VERBOSE(checkEqual(pin, 0, VI.ReadAlarms ( pin )));
        VERBOSE(checkEqual(pins, 0, VI.ReadAlarms ( pins )));
        VERBOSE(checkEqual(pin, 0, VI.ReadAlarms ( pin, IntS(0) )));
        VERBOSE(checkEqual(pins, 0, VI.ReadAlarms ( pins, IntS(0) )));

        VERBOSE(VI.SetAccuracy ( pins, VIAccuracyS(VI_ACCURACY_HIGH) ));
        VERBOSE(VI.SetAccuracy ( pins, VIAccuracyS(VI_ACCURACY_LOW) ));

        // Check VI.ReadOutputResistance() with no pass-though connection (exepct UTL_VOID_VALUE)
        VERBOSE_CHECK(checkClose(pin, UTL_VOID_VALUE, VI.ReadOutputResistance ( pin ),1e-9));
        VERBOSE_CHECK(checkClose(pins, UTL_VOID_VALUE, VI.ReadOutputResistance ( pins ),1e-9));
        // Check VI.ReadOutputResistance() with DIGITAL pass-though connection (exepct default value of 1.563 ohm)
        MATRIX.Connect(pins, pins_dig, false);
        VERBOSE_CHECK(checkClose(pins, 1.563, VI.ReadOutputResistance ( pin ), 0.1));
        MATRIX.Disconnect(pins_dig, false);
        // Check VI.ReadOutputResistance() with DC pass-though connection (exepct default value of 0.926 ohm)
        MATRIX.Connect(pins, pins_dc, false);
        VERBOSE_CHECK(checkClose(pins, 0.926, VI.ReadOutputResistance ( pin ), 0.1));
        MATRIX.Disconnect(pins_dc, false);

        VERBOSE(VI.SetTimeout ( FloatS(0.123456789) ));
        VERBOSE_CHECK(checkClose(0.123456789,VI.GetTimeout (),1e-9));

        VERBOSE_CHECK(checkEqual(pin, false, VI.Wait ( pin )));
        VERBOSE_CHECK(checkEqual(pins, false, VI.Wait ( pins )));
    }

    RunTime.SetActiveSites(savedSites);
}
#endif


////////////////////////////////////////////////////////////////////////////////
// Test APIs which are not supported and issuing an error Property Not Found
#if EnableTest_PositiveUnsupportedApi
TEST(PositiveUnsupportedApi)
{
    PrintTestName();
    double const DefaultInvalidFloat = TR_NO_FLOAT; // = 8589934592.0; // default value 2**33 per syntax document
    int const DefaultInvalidInt = TR_NO_INT;        // = 2147483630; 
    PinML pins("P00");
    PinM pin("P00");
    int numPins = pins.GetNumPins();

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());
    ////////////////////////////////////////////////////////////////////////////
    // GangingConfiguration
    if (EnableCategory_GangingConfiguration)
    {
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetConfigI (pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetConfigI (pins), 1e-9));
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)(VI.GetConfigMode (pin))));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetConfigMode (pins)));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetConfigV (pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetConfigV (pins), 1e-9));
    }
    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetConnectMSMode(pin)));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetConnectMSMode(pins)));
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetMSState(pin)));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetMSState(pins)));
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetGateMode(pin)));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetGateMode(pins)));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetGateTime(pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetGateTime(pins), 1e-9));
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetGuardDisconnectMode(pin)));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetGuardDisconnectMode(pins)));

    }

        ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        UnitTestSetupObjects setupObjects("Test1", "SyncTable1");
        CHECK(setupObjects.Valid());

        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetSourceTriggerConnectState(pin, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetSourceTriggerConnectState(pin, VI_TRIGGER_STEP)));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP)));
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetSourceTriggerConnectState(pin, VI_TRIGGER_GATE)));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_GATE)));

        VERBOSE_CHECK("" == VI.GetSourceTriggerSyncRef(pin, VI_TRIGGER_START));
        VERBOSE_CHECK("" == VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START));
        VERBOSE_CHECK("" == VI.GetSourceTriggerSyncRef(pin, VI_TRIGGER_STEP));
        VERBOSE_CHECK("" == VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP));
        VERBOSE_CHECK("" == VI.GetSourceTriggerSyncRef(pin, VI_TRIGGER_GATE));
        VERBOSE_CHECK("" == VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_GATE));
   }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps
    if (EnableCategory_Clamps)
    {
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetClampImax (pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetClampImax (pins), 1e-9));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetClampImin (pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetClampImin (pins), 1e-9));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetClampVmax (pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetClampVmax (pins), 1e-9));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetClampVmin (pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetClampVmin (pins), 1e-9));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force
    if (EnableCategory_Force)
    {
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetForceI(pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetForceI(pins), 1e-9));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetForceIRange(pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetForceIRange(pins), 1e-9));
        VERBOSE(VI.Disconnect (pins));

    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetMeasureFilterFrequency(pin ), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetMeasureFilterFrequency(pins), 1e-9));
        VERBOSE_CHECK(UTL_VOID == VI.GetMeasureRefPins());
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetMeasureVRange(pin), 1e-9));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetMeasureVRange(pins), 1e-9));
    }

    ////////////////////////////////////////////////////////////////////////////
    //Ripple
    if (EnableCategory_Ripple)
    {
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetRippleConnectPath(pin )));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetRippleConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetRippleMode(pin )));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetRippleMode(pins)));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetRippleGain(pin ), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetRippleGain(pins), 1e-9));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Ammeter and Load Compensation
    if (EnableCategory_Ammeter)
    {
        VERBOSE_CHECK(checkEqual(pin, true, VI.GetAmmeterCompensationState(pin )));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetBandwidth(pin ), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetBandwidth(pins), 1e-9));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Waveform
    if (EnableCategory_Waveform)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    // Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
        VERBOSE_CHECK(checkEqual(pin, true, VI.GetAutoRailsState ( pin )));
        VERBOSE_CHECK(checkEqual(pins, true, VI.GetAutoRailsState ( pins )));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetChargeWaitThreshold ( pin ), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetChargeWaitThreshold ( pins ), 1e-9));
        VERBOSE_CHECK(checkEqual(pin, DefaultInvalidInt, (IntM)VI.GetSource ( pin )));
        VERBOSE_CHECK(checkEqual(pins, DefaultInvalidInt, VI.GetSource ( pins )));
        VERBOSE_CHECK(checkClose(pin, DefaultInvalidFloat, VI.GetKelvinAlarmThreshold (pin), 1e-9));
        VERBOSE_CHECK(checkClose(pins, DefaultInvalidFloat, VI.GetKelvinAlarmThreshold (pins), 1e-9));
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Test APIs which are not supported and not issuing an error.
#if EnableTest_NoOp
TEST(NoOp)
{
    PrintTestName();
    PinML pins("P00");
    PinM pin("P00");
    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // GangingConfiguration
    if (EnableCategory_GangingConfiguration)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        // ConnectDZ
        VERBOSE(VI.ConnectDZ(pin, VIConnectModeM(VI_MODE_LOCAL)));
        VERBOSE_CHECK(checkEqual(pin, VI_MODE_LOCAL, VI.GetConnectDZMode(pin)));
        VERBOSE(VI.ConnectDZ(pin, VIConnectModeM(VI_MODE_REMOTE)));
        VERBOSE_CHECK(checkEqual(pin, VI_MODE_LOCAL, VI.GetConnectDZMode(pin)));


        VERBOSE(VI.ConnectDZ(pins, VIConnectModeM1D(numPins, VI_MODE_LOCAL)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectDZMode(pins)));
        VERBOSE(VI.ConnectDZ(pins, VIConnectModeM1D(numPins, VI_MODE_REMOTE)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectDZMode(pins)));

        // Gate
        VERBOSE(VI.Gate (pin,VI_GATE_ON));
        VERBOSE_CHECK(checkEqual(pin, VI_GATE_ON, VI.GetGateState (pin)));
        VERBOSE(VI.Gate (pin,VI_GATE_OFF_LOZ));
        VERBOSE_CHECK(checkEqual(pin, VI_GATE_ON, VI.GetGateState (pin)));
        VERBOSE(VI.Gate (pin,VI_GATE_OFF_HIZ));
        VERBOSE_CHECK(checkEqual(pin, VI_GATE_ON, VI.GetGateState (pin)));

        VERBOSE(VI.Gate (pins,VI_GATE_ON));
        VERBOSE_CHECK(checkEqual(pins, VI_GATE_ON, VI.GetGateState (pins)));
        VERBOSE(VI.Gate (pins,VI_GATE_OFF_LOZ));
        VERBOSE_CHECK(checkEqual(pins, VI_GATE_ON, VI.GetGateState (pins)));
        VERBOSE(VI.Gate (pins,VI_GATE_OFF_HIZ));
        VERBOSE_CHECK(checkEqual(pins, VI_GATE_ON, VI.GetGateState (pins)));

        // SwitchMode
        VERBOSE(VI.SetSwitchMode(pin, VI_SWITCH_AUTO));
        VERBOSE_CHECK(checkEqual(pin, VI_SWITCH_HOT, VI.GetSwitchMode (pin)));
        VERBOSE(VI.SetSwitchMode(pin, VI_SWITCH_HOT));
        VERBOSE_CHECK(checkEqual(pin, VI_SWITCH_HOT, VI.GetSwitchMode (pin)));

        VERBOSE(VI.SetSwitchMode(pins, VISwitchModeM1D(numPins,VI_SWITCH_AUTO)));
        VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_HOT, VI.GetSwitchMode (pins)));
        VERBOSE(VI.SetSwitchMode(pins, VISwitchModeM1D(numPins,VI_SWITCH_HOT)));
        VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_HOT, VI.GetSwitchMode (pins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps
    if (EnableCategory_Clamps)
    {
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsI (pin, 0.001));
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsI (pins, 0.001));
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsI (pins, 0.001));
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsI (pin, 0.001, -0.001));
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsI (pins, FloatM(0.001), FloatM(-0.01)));
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsI (pins, FloatM1D(numPins,0.001),FloatM1D(numPins,-0.01)));
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsV (pin, 0.001, -0.01));
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsV (pins, FloatM(0.001), FloatM(-0.01)));
        VERBOSE_CHECK(UTL_VOID == VI.SetClampsV (pins, FloatM1D(numPins,0.001),FloatM1D(numPins,-0.01)));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force
    if (EnableCategory_Force)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        // MeasureFilter
        VERBOSE(VI.SetMeasureFilter(pin, VI_FILTER_BYPASS, 0));
        VERBOSE_CHECK(checkEqual(pin, VI_FILTER_BYPASS, VI.GetMeasureFilterType(pin)));
        //qqq not supported VERBOSE_CHECK(checkClose(pin, FloatM(0), VI.GetMeasureFilterFrequency(pin),1e-9));
        VERBOSE(VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, FloatM(1.e6)));
        VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins)));
        //qqq not supported VERBOSE_CHECK(checkClose(pins, FloatM1D(numPins,0), VI.GetMeasureFilterFrequency(pins),1e-9));

        // Set/Get SamplesAverageCount
        VERBOSE(VI.SetSamplesAverageCount(pin,100));
        VERBOSE_CHECK(checkEqual(pin,1, VI.GetSamplesAverageCount(pin)));
        VERBOSE(VI.SetSamplesAverageCount(pins,UnsignedM1D(numPins,100)));
        VERBOSE_CHECK(checkEqual(pins,1, VI.GetSamplesAverageCount(pins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
        // Accuracy
        VERBOSE(VI.SetAccuracy( pins, VI_ACCURACY_HIGH));
        VERBOSE_CHECK(checkEqual(pins, VI_ACCURACY_HIGH, VI.GetAccuracy(pins)));
        VERBOSE(VI.SetAccuracy( pins, VI_ACCURACY_LOW));
        VERBOSE_CHECK(checkEqual(pins, VI_ACCURACY_HIGH, VI.GetAccuracy(pins)));

        // Rails
        VERBOSE(VI.ForceV(pins, 0));        
        VERBOSE(VI.SetRailsV (pin, 50, 0));
        VERBOSE_CHECK(checkClose(pin, 0, VI.GetRailVmin(pin),1e-9));
        VERBOSE_CHECK(checkClose(pin, 100, VI.GetRailVmax(pin),1e-9));

        VERBOSE(VI.SetRailsV (pin, FloatM1D(numPins, 50), FloatM1D(numPins, 50)));
        VERBOSE_CHECK(checkClose(pins, 0, VI.GetRailVmin(pins),1e-9));
        VERBOSE_CHECK(checkClose(pins, 100, VI.GetRailVmax(pins),1e-9));
        VERBOSE(VI.SetRailsV (pin, 50, 0, VI_RAILS_POSITIVE));
        CHECK_EQUAL(VI_RAILS_POSITIVE, VI.GetRailsMode (pin));
        VERBOSE(VI.SetRailsV (pin, 50, 0, VI_RAILS_BALANCED));
        CHECK_EQUAL(VI_RAILS_POSITIVE, VI.GetRailsMode (pin));
        
        VERBOSE(VI.ForceV(pin, 0.0));
        VERBOSE(VI.SetRailsV (pin, 0, -50, VI_RAILS_NEGATIVE));
        CHECK_EQUAL(VI_RAILS_NEGATIVE, VI.GetRailsMode (pin));
        VERBOSE(VI.SetRailsV (pin, 0, -50, VI_RAILS_BALANCED));
        CHECK_EQUAL(VI_RAILS_NEGATIVE, VI.GetRailsMode (pin));
        
        VERBOSE(VI.ForceV(pin, 0.0));
        VERBOSE(VI.SetRailsV (pins, FloatM1D(numPins, 50), FloatM1D(numPins, 50), VIRailsModeM1D(numPins,VI_RAILS_POSITIVE)));
        CHECK_EQUAL(VI_RAILS_POSITIVE, VI.GetRailsMode (pins));
        VERBOSE(VI.SetRailsV (pins, FloatM1D(numPins, 50), FloatM1D(numPins, 50), VIRailsModeM1D(numPins,VI_RAILS_BALANCED)));
        CHECK_EQUAL(VI_RAILS_POSITIVE, VI.GetRailsMode (pins));
        VERBOSE(VI.SetRailsV (pins, FloatM1D(numPins, 50), FloatM1D(numPins, 50), VIRailsModeM1D(numPins,VI_RAILS_NEGATIVE)));
        CHECK_EQUAL(VI_RAILS_NEGATIVE, VI.GetRailsMode (pins));
        VERBOSE(VI.SetRailsV (pins, FloatM1D(numPins, 50), FloatM1D(numPins, 50), VIRailsModeM1D(numPins,VI_RAILS_BALANCED)));
        CHECK_EQUAL(VI_RAILS_NEGATIVE, VI.GetRailsMode (pins));

        // WaitForCharge
        // qqq unsupported VERBOSE_CHECK(checkEqual(pins, false, VI.WaitForCharge(pins)));

    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Test APIs which are not supported and issuing an error Property Not Found
#if EnableTest_NegativeUnsupportedApi
TEST(NegativeUnsupportedApi)
{
    PrintTestName();

    PinML pins("P00");
    PinM pin("P00");
    int numPins = pins.GetNumPins();

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // GangingConfiguration
    if (EnableCategory_GangingConfiguration)
    {
        NEGATIVE(VI.SetConfig (pins, 1, 1e-3, VI_CONFIG_PULSED));
        NEGATIVE(VI.SetConfig (pins, 1, 1e-3, VI_CONFIG_CONTINUOUS));
        NEGATIVE(VI.SetConfig (pins, 1, 1e-3));
        NEGATIVE(VI.SetConfigIndependent (pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        NEGATIVE(VI.ConnectMS(pins));
        NEGATIVE(VI.ConnectMS(pins, VI_CONNECT_MS_HS));
        NEGATIVE(VI.ConnectMS(pins, VI_CONNECT_MS_LS));
        NEGATIVE(VI.ConnectMS(pins, VI_CONNECT_MS_BOTH));
        NEGATIVE(VI.DisconnectMS(pins));

        NEGATIVE(VI.SetGateMode(pins, VI_GATE_AUTO_OFF));
        NEGATIVE(VI.SetGateMode(pins, VI_GATE_NO_AUTO_OFF));
        NEGATIVE(VI.SetGateMode(pins, VI_GATE_TRIGGERED));

        NEGATIVE(VI.SetGateTime(pins, 0.0));

        NEGATIVE(VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING));
        NEGATIVE(VI.SetGuardDisconnectMode(pins, VI_GUARD_GROUNDED));
        NEGATIVE(VI.SetGuardDisconnectMode(pins, VI_GUARD_DRIVEN));

    }

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        UnitTestSetupObjects setupObjects("Test1", "SyncTable1");
        CHECK(setupObjects.Valid());

        NEGATIVE(VI.ConnectSourceTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
        NEGATIVE(VI.ConnectSourceTrigger(pins, VI_TRIGGER_STEP, "SyncRef1"));
        NEGATIVE(VI.ConnectSourceTrigger(pins, VI_TRIGGER_GATE, "SyncRef1"));

        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_GATE);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps
    if (EnableCategory_Clamps)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force
    if (EnableCategory_Force)
    {
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        NEGATIVE(VI.ForceI (pins, 0));
        NEGATIVE(VI.ForceI (pins, FloatM1D(numPins,0)));
        NEGATIVE(VI.ForceI (pins, 0, 0.01));
        NEGATIVE(VI.ForceI (pins, FloatM1D(numPins,0), FloatM1D(numPins,0)));

        NEGATIVE(VI.Force (pin,  VI_FORCE_I, FloatM(0), FloatM(0),FloatM(0)));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM(0), FloatM(0),FloatM(0)));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0)));
        NEGATIVE(VI.Force (pin, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0)));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0)));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0)));

        NEGATIVE(VI.Force (pin, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_APPLY));
        NEGATIVE(VI.Force (pin, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_REMOVE));
        NEGATIVE(VI.Force (pin, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_CONNECT));
        NEGATIVE(VI.Force (pin, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_ENABLE));
        NEGATIVE(VI.Force (pin, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_DISABLE));

        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_APPLY));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_REMOVE));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_CONNECT));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_APPLY));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_ENABLE));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM(0), FloatM(0), FloatM(0), FloatM(0), FloatM(0), VI_FORCE_DISABLE));

        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_APPLY));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_REMOVE));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_CONNECT));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_APPLY));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_ENABLE));
        NEGATIVE(VI.Force (pins, VI_FORCE_I, FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), FloatM1D(numPins,0), VI_FORCE_DISABLE));
        VERBOSE(VI.Disconnect (pins));

    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        FloatM1D resultM1D;
        FloatM2D resultM2D;
        FloatM   resultM;


        NEGATIVE(VI.MeasureVdiffAverage(pin, pin, resultM1D, resultM));
        NEGATIVE(VI.MeasureVdiffAverage(pins, pins, resultM1D, resultM));
        NEGATIVE(VI.MeasureVdiffAverage(pins, pins, resultM1D, resultM1D));

        NEGATIVE(VI.MeasureVdiffSamples(pin, pin, resultM1D, resultM1D));
        NEGATIVE(VI.MeasureVdiffSamples(pins, pins, resultM2D, resultM));
        NEGATIVE(VI.MeasureVdiffSamples(pins, pins, resultM2D, resultM2D));

        NEGATIVE(VI.ReadMeasureGanged(pins, resultM, resultM));

        NEGATIVE(VI.MeasureVAverage(pins, resultM1D, resultM1D));
        NEGATIVE(VI.MeasureVAverage(pins, resultM1D, resultM));
        NEGATIVE(VI.MeasureVSamples(pin, resultM1D, resultM1D));
        NEGATIVE(VI.MeasureVSamples(pins, resultM2D, resultM));
        NEGATIVE(VI.MeasureVSamples(pins, resultM2D, resultM2D));

        NEGATIVE(VI.SetMeasureVRange(pins, resultM));
        NEGATIVE(VI.SetMeasureVRange(pins, resultM1D));

        VERBOSE(VI.SetMeasureFilter(pin, VI_FILTER_BYPASS, 0));
        VERBOSE(VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, FloatM(1.e6)));

        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_I,                      VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V,                      VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF,                  VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_I,                    VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MAX,               VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MIN,               VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_HS,                  VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_LS,                  VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VCHARGE,                VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_GROUND,                 VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_THEVENIN,               VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_DIFF,                VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,   VI_MEASURE_AVERAGE));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_I,                      VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V,                      VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF,                  VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_I,                    VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MAX,               VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MIN,               VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_HS,                  VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_LS,                  VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VCHARGE,                VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_GROUND,                 VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_THEVENIN,               VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_DIFF,                VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,VI_MEASURE_SAMPLES));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,   VI_MEASURE_SAMPLES));

        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_I,                      VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V,                      VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF,                  VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_I,                    VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MAX,               VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MIN,               VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_HS,                  VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_LS,                  VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VCHARGE,                VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_GROUND,                 VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_THEVENIN,               VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_DIFF,                VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,   VI_MEASURE_AVERAGE, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_I,                      VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V,                      VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF,                  VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_I,                    VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MAX,               VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MIN,               VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_HS,                  VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_LS,                  VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VCHARGE,                VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_GROUND,                 VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_THEVENIN,               VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_DIFF,                VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,VI_MEASURE_SAMPLES, 100, 1, 20e-6));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,   VI_MEASURE_SAMPLES, 100, 1, 20e-6));

        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_I,                      VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V,                      VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF,                  VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_I,                    VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MAX,               VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MIN,               VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_HS,                  VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_LS,                  VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VCHARGE,                VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_GROUND,                 VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_THEVENIN,               VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_DIFF,                VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,   VI_MEASURE_AVERAGE, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_I,                      VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V,                      VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VDIFF,                  VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_I,                    VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MAX,               VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_RAIL_MIN,               VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_HS,                  VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_LS,                  VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_VCHARGE,                VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_GROUND,                 VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_THEVENIN,               VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_MS_DIFF,                VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_CONTINUITY,VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));
        NEGATIVE(VI.StartMeasureDiff(pins, pins, VI_MEASURE_V_SEQUENTIAL_LEAKAGE,   VI_MEASURE_SAMPLES, 100, 1, 20e-6, 1));

    }

    ////////////////////////////////////////////////////////////////////////////
    //Ripple
    if (EnableCategory_Ripple)
    {
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_NONINVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS, VI_RIPPLE_NONINVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_NONINVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_DISCONNECTED, VI_RIPPLE_NONINVERTED));

        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_INVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS, VI_RIPPLE_INVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_INVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_INVERTED));
        NEGATIVE(VI.ConnectRipple(pins, VI_RIPPLE_DISCONNECTED, VI_RIPPLE_INVERTED));

        NEGATIVE(VI.DisconnectRipple(pins));
        NEGATIVE(VI.SetRippleGain(pins, 0.0));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Ammeter and Load Compensation
    if (EnableCategory_Ammeter)
    {
        NEGATIVE(VI.SetAmmeterCompensation(pins, false));
        NEGATIVE(VI.SetBandwidth(pins, 0.0));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Waveform
    if (EnableCategory_Waveform)
    {
        VI.DefineWaveform("dummy", pins);  // This API does not generate an error, it sets up a condition for testing the other waveform API's

        NEGATIVE(VI.DefineWaveform("dummy", pins, VI_FORCE_V));
        NEGATIVE(VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0, VI_FORCE_V));
        NEGATIVE(VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0, VI_FORCE_V));
        NEGATIVE(VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0, VI_FORCE_V));

        NEGATIVE(VI.DefineWaveform("dummy", pins, VI_FORCE_I));
        NEGATIVE(VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0, VI_FORCE_I));
        NEGATIVE(VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0, VI_FORCE_I));
        NEGATIVE(VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0, VI_FORCE_I));

        NEGATIVE(VI.DefineWaveform("dummy", pins, VI_FORCE_R));
        NEGATIVE(VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0, VI_FORCE_R));
        NEGATIVE(VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0, VI_FORCE_R));
        NEGATIVE(VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0, VI_FORCE_R));

        NEGATIVE(VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0));
        NEGATIVE(VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0));
        NEGATIVE(VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0));
        NEGATIVE(VI.GetWaveformType(""));
        NEGATIVE(VI.GetWaveformForceType(""));
        NEGATIVE(VI.GetRampWaveformStartLevel(""));
        NEGATIVE(VI.GetRampWaveformStopLevel(""));
        NEGATIVE(VI.GetSineWaveformAmplitude(""));
        NEGATIVE(VI.GetSineWaveformFrequency(""));
        NEGATIVE(VI.GetSineWaveformOffset(""));
        NEGATIVE(VI.GetSineWaveformPhase(""));
        NEGATIVE(VI.GetTriangleWaveformPeakLevel(""));
        NEGATIVE(VI.GetTriangleWaveformStartLevel(""));
        NEGATIVE(VI.SetWaveformLoopCount("", 0));
        NEGATIVE(VI.GetWaveformLoopCount(""));
        NEGATIVE(VI.SetWaveformRange("", 0.0));
        NEGATIVE(VI.GetWaveformRange("", pins));
        NEGATIVE(VI.SetWaveformSampleRate("", 0.0));
        NEGATIVE(VI.GetWaveformSampleRate("", pins));
        NEGATIVE(VI.GetWaveformSamples(""));
        NEGATIVE(VI.LoadWaveform(""));
        NEGATIVE(VI.LoadWaveform("", FloatM1D()));
        NEGATIVE(VI.SelectWaveform("", pins));
        NEGATIVE(VI.SelectWaveform("", pins, 0, 0));
        NEGATIVE(VI.PrepareWaveform());
        NEGATIVE(VI.StartWaveform(pins));
        NEGATIVE(VI.StopWaveform(pins));
        NEGATIVE(VI.DeleteWaveform(""));
        NEGATIVE(VI.DeleteAllWaveforms());
        // VI.GetWaveformNames(pins[0]);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
        NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 6.0, 0.0));
        NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 6.0, 0.0));
        NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 6.0, 0.0));
        NEGATIVE(VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 6.0, 0.0));

        VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 0.0, 0.0);
        NEGATIVE(VI.EnableTransientDetect(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
        NEGATIVE(VI.EnableAutomaticRails ( pins ));
        //qqq supported  NEGATIVE(VI.GetAccuracy ( pin ));
        //qqq supported  NEGATIVE(VI.GetAccuracy ( pins ));
        //qqq supported  NEGATIVE(VI.GetRailsMode ( pin ));
        //qqq supported  NEGATIVE(VI.GetRailsMode ( pins ));
        //qqq supported  NEGATIVE(VI.GetRailVmax ( pin ));
        //qqq supported  NEGATIVE(VI.GetRailVmax ( pins ));
        //qqq supported  NEGATIVE(VI.GetRailVmin ( pin ));
        //qqq supported  NEGATIVE(VI.GetRailVmin ( pins ));
        //qqq supported  NEGATIVE(VI.GetTimeout ());
        //qqq supported  NEGATIVE(VI.ReadAlarms ( pin ));
        //qqq supported  NEGATIVE(VI.ReadAlarms ( pins ));
        //qqq supported  NEGATIVE(VI.ReadAlarms ( pin, IntS(0) ));
        //qqq supported  NEGATIVE(VI.ReadAlarms ( pins, IntS(0) ));
        NEGATIVE(VI.ReadDutyCycleCredit ( pin ));
        NEGATIVE(VI.ReadDutyCycleCredit ( pins ));
        //qqq supported  NEGATIVE(VI.ReadOutputResistance ( pin ));
        //qqq supported  NEGATIVE(VI.ReadOutputResistance ( pins ));
        //qqq supported  NEGATIVE(VI.SetAccuracy ( pins, VIAccuracyS(VI_ACCURACY_HIGH) ));
        //qqq supported  NEGATIVE(VI.SetAccuracy ( pins, VIAccuracyS(VI_ACCURACY_LOW) ));
        NEGATIVE(VI.SetChargeWaitThreshold ( pins, FloatM(0) ));
        NEGATIVE(VI.SetChargeWaitThreshold ( pins, FloatM1D(numPins,0) ));
        //qqq supported  NEGATIVE(VI.SetRailsV ( pins, FloatM(0), FloatM(0) ));
        //qqq supported  NEGATIVE(VI.SetRailsV ( pins, FloatM1D(numPins,0), FloatM1D(numPins,0) ));
        //qqq supported  NEGATIVE(VI.SetRailsV ( pins, FloatM(0), FloatM(0), VIRailsModeM(VI_RAILS_POSITIVE) ));
        //qqq supported  NEGATIVE(VI.SetRailsV ( pins, FloatM(0), FloatM(0), VIRailsModeM(VI_RAILS_NEGATIVE) ));
        //qqq supported  NEGATIVE(VI.SetRailsV ( pins, FloatM(0), FloatM(0), VIRailsModeM(VI_RAILS_BALANCED) ));
        //qqq supported  NEGATIVE(VI.SetRailsV ( pins, FloatM1D(numPins,0), FloatM1D(numPins,0), VIRailsModeM1D(numPins,VI_RAILS_POSITIVE ) ));
        //qqq supported  NEGATIVE(VI.SetRailsV ( pins, FloatM1D(numPins,0), FloatM1D(numPins,0), VIRailsModeM1D(numPins,VI_RAILS_NEGATIVE ) ));
        //qqq supported  NEGATIVE(VI.SetRailsV ( pins, FloatM1D(numPins,0), FloatM1D(numPins,0), VIRailsModeM1D(numPins,VI_RAILS_BALANCED ) ));
        NEGATIVE(VI.SetSource ( pins, VISourceS(VI_SOURCE_VIS) ));
        NEGATIVE(VI.SetSource ( pins, VISourceS(VI_SOURCE_PAS) ));
        //qqq supported NEGATIVE(VI.SetTimeout ( FloatS(0) ));
        //qqq supported NEGATIVE(VI.Wait ( pin ));
        //qqq supported NEGATIVE(VI.Wait ( pins ));
        NEGATIVE(VI.WaitForCharge ( pin ));
        NEGATIVE(VI.WaitForCharge ( pins ));

        NEGATIVE(VI.SetKelvinAlarmThreshold (pin, FloatM(0)));
        NEGATIVE(VI.SetKelvinAlarmThreshold (pins, FloatM(0)));
        NEGATIVE(VI.SetKelvinAlarmThreshold (pins, FloatM1D(numPins,0)));
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// The following code should call supported API's with invalid parameters
// or when the instrument is in an invalid state for doing the action.
#if EnableTest_NegativeUnsupportedParameters
TEST(NegativeUnsupportedParameters)
{
    PrintTestName();
    PinML pins("P00");
    PinM pin("P00");
    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // GangingConfiguration
    if (EnableCategory_GangingConfiguration)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        // Connect
        NEGATIVE(VI.Connect (pin, VI_TO_DUT, VI_MODE_REMOTE_HIZ));
        NEGATIVE(VI.Connect (pin, VI_TO_DUT, VI_MODE_VM));
        NEGATIVE(VI.Connect (pin, VI_TO_DUT, VI_MODE_THROUGH));

        NEGATIVE(VI.Connect (pin, VI_TO_ABUS, VI_MODE_LOCAL));
        NEGATIVE(VI.Connect (pin, VI_LOOPBACK, VI_MODE_LOCAL));

        NEGATIVE(VI.Connect (pin, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins, VI_MODE_REMOTE_HIZ)));
        NEGATIVE(VI.Connect (pin, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins, VI_MODE_VM)));
        NEGATIVE(VI.Connect (pin, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins, VI_MODE_THROUGH)));

        NEGATIVE(VI.Connect (pin, VIConnectPathM1D(numPins,VI_TO_ABUS), VIConnectModeM1D(numPins, VI_MODE_LOCAL)));
        NEGATIVE(VI.Connect (pin, VIConnectPathM1D(numPins,VI_LOOPBACK), VIConnectModeM1D(numPins, VI_MODE_LOCAL)));

        // ConnectDZ
        NEGATIVE(VI.ConnectDZ(pin, VIConnectModeM(VI_MODE_REMOTE_HIZ)));
        NEGATIVE(VI.ConnectDZ(pin, VIConnectModeM(VI_MODE_VM)));
        NEGATIVE(VI.ConnectDZ(pin, VIConnectModeM(VI_MODE_THROUGH)));

        NEGATIVE(VI.ConnectDZ(pins, VIConnectModeM1D(numPins, VI_MODE_REMOTE_HIZ)));
        NEGATIVE(VI.ConnectDZ(pins, VIConnectModeM1D(numPins, VI_MODE_VM)));
        NEGATIVE(VI.ConnectDZ(pins, VIConnectModeM1D(numPins, VI_MODE_THROUGH)));
        {
        
            RunTime.SetActiveSites(savedSites);
            // should be ok if resources has been shared, if it is already connected, it will be ignore: SPR167400
            // note that Pin60 and Pin61 are shared among sites using resource AT_61, AT_62
            PinML pinssixty("P60+P61");
            VERBOSE(VI.Connect(pinssixty, VI_TO_DUT, VI_MODE_LOCAL)); // ok
            NEGATIVE(VERBOSE(VI.Connect("P56+P57+P58+P59+P60+P61+P62+P63", VI_TO_DUT, VI_MODE_LOCAL)));        
            VERBOSE(VI.Disconnect(pinssixty));
            RunTime.SetActiveSites(ActiveSites.Begin().GetValue());
        }

        VERBOSE(VI.Connect("P00", VI_TO_DUT, VI_MODE_LOCAL));
        // should be ok if P00 is already connected from previous call and call connect again 
        VERBOSE(VI.Connect("P00+P01+P02+P03", VI_TO_DUT, VI_MODE_LOCAL));
        // Fail connects pins in same group
        NEGATIVE(VI.Connect ("P00+P04", VI_TO_DUT, VI_MODE_LOCAL));
        // Fail connects as pins fall same subgroup        
        NEGATIVE(VI.Connect("AllPins", VI_TO_DUT, VI_MODE_LOCAL));    
    }


    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        PinM trigOut1("TrigOut1");
        PinM trigOut2("TrigOut1");
        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());

        NEGATIVE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "NoSyncRef"));
        NEGATIVE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "SyncRef1"));
        NEGATIVE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_GATE, "SyncRef1"));

        //Error with single shot 
        PinML pin1 = "P00";
        PinML pin2 = "P01";
        PinML pins = pin1 + pin2;
        uint32_t numPins = pins.GetNumPins();

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));

        // out of range measure trigger delay setup
        NEGATIVE(VERBOSE(VI.SetMeasureTriggerDelay(pins, -10.0))); 
        NEGATIVE(VERBOSE(VI.SetMeasureTriggerDelay(pins, 21.0e-3)));
        VERBOSE(VI.SetMeasureTriggerDelay(pins, FloatM(UTL_VOID)));    // reset

        // failed as one pin trigger and other cpu start
        VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
        VI.DisconnectMeasureTrigger(pin2, VI_TRIGGER_START);

        VI.ConnectMeasureTrigger(pin1, VI_TRIGGER_START, "SyncRef1");
        NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE));

        // failed as pins connect to diffrent trigger line
        VI.ConnectMeasureTrigger(pin2, VI_TRIGGER_START, "SyncRef2");
        NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE));
        // Disconnect the trigger
        VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
        VI.DisconnectMeasureTrigger(pin2, VI_TRIGGER_START);
        
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1");
        NEGATIVE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_AVERAGE));
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);

    }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps
    if (EnableCategory_Clamps)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force - 
    if (EnableCategory_Force)
    {
        // Force should be the same for all pins on in given segment
        PinML forcePins("P00+P01+P02+P03+P16+P17+P18");
        PinML firstSegPin("P00+P01+P02+P03");
        PinML secondSegPin("P16+P17+P18");
        VI.Initialize(forcePins);
        
        int numPins = forcePins.GetNumPins();
        FloatM1D force(numPins, 3.0);
        force[SITE_1][1] = 5.0;
        VERBOSE(VI.Connect (forcePins, VI_TO_DUT, VI_MODE_LOCAL));

        NEGATIVE(VI.ForceV(forcePins, force)); // qqq this test fails as all force not the same
        force[SITE_1][1] = -3.0;
        NEGATIVE(VI.ForceV (forcePins, force)); // qqq this test fails as force has mixed +ve and -ve)
        
        VERBOSE(VI.Disconnect(forcePins));
        VERBOSE(VI.ForceV("AllPins", 0.0));  // put back to 0.0
        
        // force all pins to 0V
        VERBOSE(VI.Connect (forcePins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ForceV(forcePins, 0));
        VERBOSE_CHECK(checkClose(forcePins, 0, VI.GetForceV (forcePins), 10e-9));
        VERBOSE(VI.Disconnect(forcePins));
        VERBOSE(VI.Connect(forcePins, VI_TO_DUT, VI_MODE_LOCAL));
        NEGATIVE(VI.ForceV(firstSegPin, 3.0));
        NEGATIVE(VI.ForceV(secondSegPin, 5.0));
        VERBOSE(VI.Disconnect(forcePins));
        
        // FAIL under extended validation:  
        ////////////////////////////////////////////////////////////////////////////////
        UTL_DRIVER_MANAGER::SetExtendedValidation(true);
        EV_CURTP->SetExtendedValidationMode(true);
        
        // WARNING::: forceV for P00 and P01 are != 0 when pins connect happen in extended validation
        VERBOSE(VI.ForceV("P00+P01", 3.0));        
        NEGATIVE(VI.Connect (forcePins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.Disconnect(forcePins));
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        EV_CURTP->SetExtendedValidationMode(false);
                
        VERBOSE(VI.ForceV(forcePins, 0,0));
        VERBOSE(VI.Connect (forcePins, VI_TO_DUT, VI_MODE_LOCAL));         
 
        //WARNING, force will change all resources in the board
        // Force failed since more pins in the segment are connected but not participating in force()
        NEGATIVE(VI.ForceV("P00", 5.0));  // qqq not all connected pins in the segment are forceV
        // Force failed since more pins in the segment are connected but not participating in force() max 5 meet
        NEGATIVE(VI.ForceV("P01+P16", 5.0));  // qqq not all connected pins in the board are forceV     
        VERBOSE(VI.ForceV(forcePins, 5.0));
        
        NEGATIVE(VI.ForceV(forcePins, -2.0));  // need to force 0.0 and change rail first prior to change force to neg rail
        VERBOSE(VI.ForceV(forcePins, 0.0));    // put back to 0.0
        VERBOSE(VI.Disconnect(forcePins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        // Invalid MeasureSamples
        NEGATIVE(VERBOSE(VI.SetMeasureSamples(pins, 0)));
        NEGATIVE(VERBOSE(VI.SetMeasureSamples(pin,1025)));
        PinML pins("P00+P01+P02+P03");
        int numPins(pins.GetNumPins());
        UnsignedM1D invalidSamples(numPins, 100);
        invalidSamples[SITE_1][1] = 20;
        NEGATIVE(VERBOSE(VI.SetMeasureSamples(pins, invalidSamples)));

        // Invalid MeasureDelay
        NEGATIVE(VERBOSE(VI.SetMeasureDelay(pins, 10e-6)));
        NEGATIVE(VERBOSE(VI.SetMeasureDelay(pins, 8193 * 20e-6)));
        FloatM1D invalidDelay(numPins, 20e-6);
        invalidDelay[SITE_1][1] = 50e-6;
        NEGATIVE(VERBOSE(VI.SetMeasureDelay(pins, invalidDelay)));

        // Invalid measureType
        NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE));
        // Not support measure range
        FloatM1D range(numPins, 12.7e-3);
        NEGATIVE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_SAMPLES, 12.7e-3, 1, 20e-9, 1));

        // inconsistent TriggerMeasureDelay among participating pins
        FloatM1D value(pins.GetNumPins(), 20e-9);
        value[SITE_1][1] = 40.0e-9;
        VERBOSE(VI.SetMeasureTriggerDelay(pins, value)); // must be same value accross all participating pins
        NEGATIVE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES));
        VERBOSE(VI.SetMeasureTriggerDelay(pins, FloatM(UTL_VOID)));  // reset
    }
    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
        NEGATIVE(VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 200, -5.0)));
        NEGATIVE(VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 5.0, -200.0))); 
    }

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
        // there is no appropriate APIs in that category for this test
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
TEST (InitializeMeasure)
{
    PrintTestName();
    PinM pin1("P00");
    PinM pin2("P01");
    PinM pin3("P32");
    PinM pin4("P33");
    PinM nullPin = "N00";    //null pin
    PinML pins = pin1 + pin2 + pin3 + pin4 + nullPin;

    // smoke test : no crash, no real results exected.
    VI.InitializeMeasure(pins);

}

////////////////////////////////////////////////////////////////////////////////
//
TEST (Miscellaneous)
{
    PrintTestName();
    // Test this event incase transient detect is happened
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (UTL_DRIVER_EVENT_TRANSIENT_DETECT);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (UTL_DRIVER_EVENT_PROGRAM_START);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (UTL_DRIVER_EVENT_END_OF_TEST);

    // Creating dummy sequencers for testing out the memory allocator and sequencer manager dumps
    PinML allpins("AllPins");
    VERBOSE(VI.DeleteAllSequences());
    VERBOSE(VI.DefineSequence("MiscellaneousSeq1", allpins));
    for (int i = 0; i < 10; i++) {
        VERBOSE(VI.AddWavelet("MiscellaneousSeq1", VILeakageWavelet(i, (i+1)*20e-6, UTL_VOID, true, i)));
    }
    VERBOSE(VI.EndSequence("MiscellaneousSeq1"));
    VERBOSE(VI.DefineSequence("MiscSeq2", allpins));
    VERBOSE(VI.AddWavelet("MiscSeq2", VILeakageWavelet(10, 100e-6, 1e-6, false, 2)));
    VERBOSE(VI.EndSequence("MiscSeq2"));
    // Following is a hack to call the internal objects of plug-in drivers from unit test
    // It needs to be replaced with better solution of calling driver internal data structures from unit test infrastructure
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (UTL_DRIVER_MESSAGE_SYNCBUS_FREE);
    VERBOSE(VI.DeleteAllSequences());
}

////////////////////////////////////////////////////////////////////////////////
//
#if EnableTest_PositiveRegisterCheck
TEST(PositiveRegisterCheck)
{
    PrintTestName();
    PinM pin1("P00");
    PinM pin2("P01");
    PinM pin3("P32");
    PinM pin4("P33");
    PinML pins = pin1 + pin2 + pin3 + pin4;
    PinM  nullPin = "N00"; //null pin

    int numPins = pins.GetNumPins();
    VERBOSE(VI.Initialize("AllPins"));
    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 6.0, 0.0));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_TRANSIENT, 0x0, SW_DUT_CONNECT_VI_TRANSIENT);
        //CHECK_REGISTER(pins, TD_DAC_REF, TD_DAC_REF_VAL, TD_DAC_REF_VAL_OFFSET, encodeDAC(6.0, TD_DAC_REF_VAL_LSB) & 0xFFFF);
        CHECK_REGISTER(pins, TD_TRANSIENT, TD_TRANSIENT_DETECT_MODE, TD_TRANSIENT_DETECT_MODE_OFFSET, 0);
        BREAKPOINT("TransientDetect", 1);

        VERBOSE(VI.DisableTransientDetect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_TRANSIENT, 0x0, 0);
        BREAKPOINT("TransientDetect", 1);

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 0.0, -2.0));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_TRANSIENT, 0x0, SW_DUT_CONNECT_VI_TRANSIENT);
        //CHECK_REGISTER(pins, TD_DAC_REF, TD_DAC_REF_VAL, TD_DAC_REF_VAL_OFFSET, encodeDAC(-2.0, TD_DAC_REF_VAL_LSB) & 0xFFFF);
        CHECK_REGISTER(pins, TD_TRANSIENT, TD_TRANSIENT_DETECT_MODE, TD_TRANSIENT_DETECT_MODE_OFFSET, 1);
        if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_TRANSIENT, DBG_CHSW_STATE_TRANSIENT_OFFSET, 1);
        BREAKPOINT("TransientDetect", 1);

        VERBOSE(VI.DisableTransientDetect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_TRANSIENT, 0x0, 0);
        BREAKPOINT("TransientDetect", 1);

        VERBOSE(VI.EnableTransientDetect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_TRANSIENT, 0x0, SW_DUT_CONNECT_VI_TRANSIENT);
        //CHECK_REGISTER(pins, TD_DAC_REF, TD_DAC_REF_VAL, TD_DAC_REF_VAL_OFFSET, encodeDAC(-2.0, TD_DAC_REF_VAL_LSB) & 0xFFFF);
        CHECK_REGISTER(pins, TD_TRANSIENT, TD_TRANSIENT_DETECT_MODE, TD_TRANSIENT_DETECT_MODE_OFFSET, 1);
        BREAKPOINT("TransientDetect", 1);

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 10.0, -3.0));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_TRANSIENT, 0x0, 0);
        BREAKPOINT("TransientDetect", 1);
        VERBOSE(VI.DisableTransientDetect(pins));

        PinML myPins("P00+P01+P02+P03");
        int numPins(myPins.GetNumPins());
        FloatM1D scalarLimitHi(numPins, 5.0);
        scalarLimitHi[SITE_1][1] = 6.0;
        FloatM1D scalarLimitLo(numPins, -2.0);
        scalarLimitLo[SITE_1][1] = -1.0;

        VERBOSE(VI.SetTransientLimits(myPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, UTL_VOID, scalarLimitLo)); 
        VERBOSE(VI.DisableTransientDetect(myPins));
        
        VERBOSE(VI.SetTransientLimits(myPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, scalarLimitHi, UTL_VOID));
        VERBOSE(VI.DisableTransientDetect(myPins));
        
    }

    ////////////////////////////////////////////////////////////////////////////
    //Sequence
    if (EnableCategory_Connect)
    {
        ///////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            VI.Disconnect(pins);
            if (CHECK_DBG_CHSW_STATE)  CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_BDMS, 0, 0);
            CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_BDMS, 0, 0);
            BREAKPOINT("Disconnect", 1);

            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pins, DBG_CHSW_STATE, DBG_CHSW_STATE_BDMS, 0, DBG_CHSW_STATE_BDMS);
            CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_BDMS, 0, SW_DUT_CONNECT_VI_BDMS);
            BREAKPOINT("Connect", 1);

            VI.Disconnect(pin1+pin3);
            if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pin1+pin3, DBG_CHSW_STATE, DBG_CHSW_STATE_BDMS, 0, 0);
            CHECK_REGISTER(pin1+pin3, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_BDMS, 0, 0);

            if (CHECK_DBG_CHSW_STATE) CHECK_REGISTER(pin2+pin4, DBG_CHSW_STATE, DBG_CHSW_STATE_BDMS, 0, DBG_CHSW_STATE_BDMS);
            CHECK_REGISTER(pin2+pin4, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_BDMS, 0, SW_DUT_CONNECT_VI_BDMS);
            BREAKPOINT("Disconnect", 1);

            VI.Disconnect(pins);
            CHECK_REGISTER(pins, SW_DUT_CONNECT, SW_DUT_CONNECT_VI_BDMS, 0, 0);
            BREAKPOINT("Disconnect", 1);
        }
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
#if EnableTest_viAT1xApiTestDebug
TEST(viAT1xApiTestDebug)
{
    if (isGcov())
    {
        PrintTestName();

        PinM pin1("P00");
        PinM pin2("P01");
        PinML pins = pin1 + pin2;

        isNan(0);
        stringVar("stringVar");
        boolVar("boolVar");
        intVar("intVar");

        isSim();
        isGcov();
        verboseLevel();
        isTester();
        isEUT();
        isHUT();
        isLearnMode();

        displayPins(pins);
        resourceName(pin1, ActiveSites.Begin().GetValue());

        checkEqual(pins, BoolM1D(pins.GetNumPins(), true), BoolM1D(pins.GetNumPins(), true));
        checkEqual(pins, 1, BoolM1D(pins.GetNumPins(), true));
        checkEqual(pin1, 1, BoolM(true));

        checkEqual(pins, UnsignedM1D(pins.GetNumPins(), 1), UnsignedM1D(pins.GetNumPins(), 1));
        checkEqual(pins, 1, UnsignedM1D(pins.GetNumPins(), 1));
        checkEqual(pins, 1, UnsignedM(1));

        checkEqual(pins, IntM1D(pins.GetNumPins(), 1), IntM1D(pins.GetNumPins(), 1));
        checkEqual(pins, 1, IntM1D(pins.GetNumPins(), 1));

        checkEqual(pins, IntM1D(pins.GetNumPins(), 1), IntM1D(pins.GetNumPins(), 1));
        checkEqual(pins, 1, IntM1D(pins.GetNumPins(), 1));
        checkEqual(pins, 1, IntM(1));

        checkClose(pins, FloatM1D(pins.GetNumPins(), 1.2345), FloatM1D(pins.GetNumPins(), 1.2345), FloatM1D(pins.GetNumPins(), 0.001));
        checkClose(pins, FloatM1D(pins.GetNumPins(), 1.2345), FloatM1D(pins.GetNumPins(), 1.2345), (double) 0.001);
        checkClose(pin1, FloatM(1.2345), FloatM(1.2345), (double) 0.001);
        checkClose(pins, (double) 1.2345, FloatM1D(pins.GetNumPins(), 1.2345), (double) 0.001);
        checkClose(pins, (double) 1.2345, FloatM(1.2345), (double) 0.001);
        checkClose(pin1, (double) 1.2345, FloatM(1.2345), (double) 0.001);

        checkClose(pins, FloatM2D(pins.GetNumPins(), 1, 2.3456), FloatM2D(pins.GetNumPins(), 1, 2.3456), FloatM2D(pins.GetNumPins(), 1, 0.001));
        checkClose(pins, FloatM1D(pins.GetNumPins(), 2.3456), FloatM2D(pins.GetNumPins(), 1, 2.3456), FloatM1D(pins.GetNumPins(), 0.001));
        checkClose(pins, FloatM2D(pins.GetNumPins(), 1, 2.3456), FloatM2D(pins.GetNumPins(), 1, 2.3456), (double) 0.001);
        checkClose(pins, (double) 2.3456, FloatM2D(pins.GetNumPins(), 1, 2.3456), (double) 0.001);

        checkRegister(pins, "BD_CSR", BD_CSR, 0xF0000000, 0, UnsignedM1D(pins.GetNumPins(), 0));
        checkRegister(pins, "BD_CSR", BD_CSR, 0xF0000000, 0, 0);
        regRead(pins, BD_CMD_STRT_ADR, BD_CMD_STRT_ADR_ADR, BD_CMD_STRT_ADR_ADR_OFFSET);
        regWrite(pins, BD_CMD_STRT_ADR, BD_CMD_STRT_ADR_ADR, BD_CMD_STRT_ADR_ADR_OFFSET, UnsignedM1D(pins.GetNumPins(), 0));
        regWrite(pins, BD_CMD_STRT_ADR, BD_CMD_STRT_ADR_ADR, BD_CMD_STRT_ADR_ADR_OFFSET, 0);

        checkEqual(pins, TMResultM1D(pins.GetNumPins(), TM_PASS), TMResultM1D(pins.GetNumPins(), TM_PASS));
        checkEqual(pins, TM_PASS, TMResultM1D(pins.GetNumPins(), TM_PASS));
        dump(pins, TMResultM1D(pins.GetNumPins(), TM_PASS));
        dump(pins, FloatM2D(pins.GetNumPins(), 1, 3.4567));
        dump(pins, FloatM1D(pins.GetNumPins(), 3.4567));
        dump(pins, IntM1D(pins.GetNumPins(), 0));
        dump(pins, UnsignedM1D(pins.GetNumPins(), 0));

        checkClose(FloatM(1.2345), FloatM(1.2345), FloatM(0.001));
        checkClose(double(1.2345), FloatM(1.2345), double(0.001));
        checkClose(double(1.2345), FloatS(1.2345), double(0.001));

        checkEqual(UnsignedM(0), UnsignedM(0));
        checkEqual((int) 0, UnsignedM(0));

        checkEqual(pins, VIForceTypeM1D(pins.GetNumPins(), VI_FORCE_V), VIForceTypeM1D(pins.GetNumPins(), VI_FORCE_V));
        checkEqual(pins, VI_FORCE_V, VIForceTypeM1D(pins.GetNumPins(), VI_FORCE_V));

        checkEqual(pins, VIConnectPathM1D(pins.GetNumPins(), VI_TO_DUT), VIConnectPathM1D(pins.GetNumPins(), VI_TO_DUT));
        checkEqual(pins, VI_TO_DUT, VIConnectPathM1D(pins.GetNumPins(), VI_TO_DUT));
        checkEqual(pin1, VI_TO_DUT, VIConnectPathM(VI_TO_DUT));

        checkEqual(pins, VISwitchModeM1D(pins.GetNumPins(), VI_SWITCH_AUTO), VISwitchModeM1D(pins.GetNumPins(), VI_SWITCH_AUTO));
        checkEqual(pins, VI_SWITCH_AUTO, VISwitchModeM1D(pins.GetNumPins(), VI_SWITCH_AUTO));
        checkEqual(pin1, VI_SWITCH_AUTO, VISwitchModeM(VI_SWITCH_AUTO));

        checkEqual(pins, VIGateStateM1D(pins.GetNumPins(), VI_GATE_ON), VIGateStateM1D(pins.GetNumPins(), VI_GATE_ON));
        checkEqual(pins, VI_GATE_ON, VIGateStateM1D(pins.GetNumPins(), VI_GATE_ON));
        checkEqual(pin1, VI_GATE_ON, VIGateStateM(VI_GATE_ON));

        checkEqual(pins, VIConnectModeM1D(pins.GetNumPins(), VI_MODE_LOCAL), VIConnectModeM1D(pins.GetNumPins(), VI_MODE_LOCAL));
        checkEqual(pins, VI_MODE_LOCAL, VIConnectModeM1D(pins.GetNumPins(), VI_MODE_LOCAL));
        checkEqual(pin1, VI_MODE_LOCAL, VIConnectModeM(VI_MODE_LOCAL));

        checkEqual(pins, VIConfigModeM1D(pins.GetNumPins(), VI_CONFIG_PULSED), VIConfigModeM1D(pins.GetNumPins(), VI_CONFIG_PULSED));
        checkEqual(pins, VI_CONFIG_PULSED, VIConfigModeM1D(pins.GetNumPins(), VI_CONFIG_PULSED));

        checkEqual(pins, VIAccuracyM1D(pins.GetNumPins(), VI_ACCURACY_HIGH), VIAccuracyM1D(pins.GetNumPins(), VI_ACCURACY_HIGH));
        checkEqual(pins, VI_ACCURACY_HIGH, VIAccuracyM1D(pins.GetNumPins(), VI_ACCURACY_HIGH));
        checkEqual(pin1, VI_ACCURACY_HIGH, VIAccuracyM(VI_ACCURACY_HIGH));

        checkEqual(pins, VIGateModeM1D(pins.GetNumPins(), VI_GATE_AUTO_OFF), VIGateModeM1D(pins.GetNumPins(), VI_GATE_AUTO_OFF));
        checkEqual(pins, VI_GATE_AUTO_OFF, VIGateModeM1D(pins.GetNumPins(), VI_GATE_AUTO_OFF));

        checkEqual(pins, ConnectStateM1D(pins.GetNumPins(), CONNECT_OFF), ConnectStateM1D(pins.GetNumPins(), CONNECT_OFF));
        checkEqual(pins, CONNECT_OFF, ConnectStateM1D(pins.GetNumPins(), CONNECT_OFF));

        checkEqual(pins, VICompensationTypeM1D(pins.GetNumPins(), VI_COMP_MIN_RISE_TIME), VICompensationTypeM1D(pins.GetNumPins(), VI_COMP_MIN_RISE_TIME));
        checkEqual(pins, VI_COMP_MIN_RISE_TIME, VICompensationTypeM1D(pins.GetNumPins(), VI_COMP_MIN_RISE_TIME));

        checkEqual(pins, VIFilterTypeM1D(pins.GetNumPins(), VI_FILTER_BYPASS), VIFilterTypeM1D(pins.GetNumPins(), VI_FILTER_BYPASS));
        checkEqual(pins, VI_FILTER_BYPASS, VIFilterTypeM1D(pins.GetNumPins(), VI_FILTER_BYPASS));
        checkEqual(pin1, VI_FILTER_BYPASS, VIFilterTypeM(VI_FILTER_BYPASS));

        checkEqual(MeasureMethodS(MEASURE_PARALLEL), MeasureMethodS(MEASURE_PARALLEL));
        checkEqual(MEASURE_PARALLEL, MeasureMethodS(MEASURE_PARALLEL));

        set<string> expectedSet = { "seq1" };
        checkEqual(expectedSet, StringS1D(1, "seq1"));

        seqmentRegWrite(pins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, ITRG_CSR_P_NUM_OFFSET, 0);
        seqmentRegWrite(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);
        CHECK_SEGMENT_REGISTER(pins, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0);
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if EnableTest_Positive
TEST(PositiveSLMS)
{
    PrintTestName();
    PinM pin1("P00");
    PinM pin2("P32");
    PinM pin3("P33");
    PinML pins = pin1 + pin2 + pin3;
    PinM  nullPin = "N00"; //null pin
    PinML nullPins = "NullPins"; //null pins

    PinM pin("P00");

    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        VI.Initialize(pins);
    }

    ////////////////////////////////////////////////////////////////////////////
    //Sequence
    if (EnableCategory_Sequence)
    {
        ///////////////////////////////////////////////////////////////////////
        // Sequence Management
        if (1)
        {
            StringS seq1 = "seq1";
            StringS seq2 = "seq2";
            StringS seq3 = "seq3";
            StringS seq4 = "seq4";
            StringS seq5 = "seq5";
            set<string> expected;

            VERBOSE(VI.DeleteAllSequences());

            // define seq1
            VERBOSE(VI.DefineSequence(seq1, pin2));
            VERBOSE_CHECK(checkEqual(expected =  {"seq1"}, VI.GetSequenceNames(pin2)));

            // redefine seq1
            VERBOSE(VI.DefineSequence(seq1, pin1));
            VERBOSE_CHECK(checkEqual(expected =  {"seq1"}, VI.GetSequenceNames(pin1)));
            VERBOSE_CHECK(checkEqual(expected = {}, VI.GetSequenceNames(pin2)));

            //
            VERBOSE(VI.DefineSequence(seq2, pin2));
            VERBOSE_CHECK(checkEqual(expected = {"seq2"}, VI.GetSequenceNames(pin2)));
            VERBOSE(VI.DefineSequence(seq3, pin1 + pin2));
            VERBOSE_CHECK(checkEqual(expected = {"seq1","seq3"}, VI.GetSequenceNames(pin1)));

            //
            VERBOSE(VI.DefineSequence(seq4, pin1 + nullPins));
            VERBOSE_CHECK(checkEqual(expected = {"seq4"}, VI.GetSequenceNames(nullPin)));
            VERBOSE_CHECK(checkEqual(expected = {"seq1","seq3", "seq4"}, VI.GetSequenceNames(pin1)));

            VERBOSE(VI.DefineSequence(seq5, pin2 + nullPins));
            VERBOSE_CHECK(checkEqual(expected = {"seq4","seq5"}, VI.GetSequenceNames(nullPin)));

            ////////////////////////////////////////////////////////////////////

            VERBOSE(VI.DeleteAllSequences());
            VERBOSE(VI.DefineSequence(seq1,nullPins));
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(1000, -200, 999, true, 99999)));
            VERBOSE(VI.EndSequence(seq1));
            VERBOSE(VI.ForceV(pins, 1.0));
            VERBOSE_CHECK(checkClose(pins, 100.0, VI.GetForceVRange(pins), 1e-9));            
            VERBOSE(VI.StartSequence(seq1,nullPin));

            VERBOSE(VI.StopSequence(pin1));
            
            VERBOSE_CHECK(checkClose(pins, 100.0, VI.GetForceVRange(pins), 1e-9));                        
        }

        ////////////////////////////////////////////////////////////////////////
        // 4096 wavelets
        if (1)
        {
            VILeakageWavelet wavelet;
            vector<VILeakageWavelet> wavelets;

            for (int i = 0; i < 4096; i++)
            {
                wavelets.push_back(VILeakageWavelet(1.0 + i / 4096.0, 20e-6, 1e-6 + i / 4096.0, true, (i >= 1024) ? 0 : 1));
            }

            VERBOSE(VI.DeleteAllSequences());
            StringS seq = "seq1_4096";
            if (1) VERBOSE(VI.DefineSequence(seq, pins));
            for (int i = 0; i < 4096; i++)
            {
                VI.AddWavelet(seq, wavelets[i]);
                CHECK_EQUAL(i+1, VI.GetWaveletCount(seq));
                VI.GetWaveletSettings(seq, i, wavelet);
                CHECK_CLOSE(wavelets[i].ForceV, wavelet.ForceV, 1e-16);
                CHECK_CLOSE(wavelets[i].StepTime, wavelet.StepTime, 1e-16);
                CHECK_CLOSE(wavelets[i].ILimit, wavelet.ILimit, 1e-16);
                CHECK_EQUAL(wavelets[i].PeakDetect, wavelet.PeakDetect);
                CHECK_EQUAL(wavelets[i].NumSamples, wavelet.NumSamples);

            }
        }

        ///////////////////////////////////////////////////////////////////////
        // 4096 wavelets with fv >=0
        if (1)
        {
            VILeakageWavelet wavelet;
            vector<VILeakageWavelet> wavelets;
            int maxStep = 1024;

            wavelets.push_back(VILeakageWavelet(0.0, 20e-6, 5e-6, true, 1));

            for (int stepNo = 1; stepNo < maxStep; stepNo++)
            {
                double fv = stepNo / maxStep * 100;
                double il = min(5e-6, 1e-6 + stepNo / maxStep * 5e-6);
                wavelets.push_back(VILeakageWavelet(fv, 20e-6, il, true, 1));
            }

            for (int stepNo = 0; stepNo < maxStep; stepNo++)
            {
                double fv = -stepNo / maxStep * 100;
                double il = min(5e-6, 1e-6 + stepNo / maxStep * 5e-6);
                wavelets.push_back(VILeakageWavelet(0.0, 20e-6, il, true, 0));
            }

            for (int stepNo = 0; stepNo < maxStep; stepNo++)
            {
                double fv = stepNo / maxStep * 100;
                double il = min(5e-6, 1e-6 + stepNo / maxStep * 5e-6);
                wavelets.push_back(VILeakageWavelet(fv, 20e-6, 5e-6, true, 0));
            }

            for (int stepNo = 0; stepNo < maxStep; stepNo++)
            {
                double fv = stepNo / maxStep * 100;
                double il = min(5e-6, 1e-6 + stepNo / maxStep * 5e-6);
                wavelets.push_back(VILeakageWavelet(fv, 20e-6, il, true, 0));
            }

            StringS seq = "seq1_4096_fv_gt_0";

            VERBOSE(VI.DeleteAllSequences());
            VERBOSE(VI.DefineSequence(seq, pins));
            for (int i = 0; i < 4096; i++)
            {
                VI.AddWavelet(seq, wavelets[i]);
                VI.GetWaveletSettings(seq, i, wavelet);

                CHECK_EQUAL(i+1, VI.GetWaveletCount(seq));
                CHECK_CLOSE(wavelets[i].ForceV, wavelet.ForceV, 1e-16);
                CHECK_CLOSE(wavelets[i].StepTime, wavelet.StepTime, 1e-16);
                CHECK_CLOSE(wavelets[i].ILimit, wavelet.ILimit, 1e-16);
                CHECK_EQUAL(wavelets[i].PeakDetect, wavelet.PeakDetect);
                CHECK_EQUAL(wavelets[i].NumSamples, wavelet.NumSamples);
            }
            VERBOSE(VI.EndSequence(seq));
        }

        ///////////////////////////////////////////////////////////////////////
        // 4096 wavelets with fv <=0
        if (1)
        {
            VILeakageWavelet wavelet;
            vector<VILeakageWavelet> wavelets;
            int maxStep = 1024;

            wavelets.push_back(VILeakageWavelet(0.0, 20e-6, 5e-6, true, 1));

            for (int stepNo = 1; stepNo < maxStep; stepNo++)
            {
                double fv = -stepNo / maxStep * 100;
                double il = -min(5e-6, 1e-6 + stepNo / maxStep * 5e-6);
                wavelets.push_back(VILeakageWavelet(fv, 20e-6, il, true, 1));
            }

            for (int stepNo = 0; stepNo < maxStep; stepNo++)
            {
                double fv = -stepNo / maxStep * 100;
                double il = -min(5e-6, 1e-6 + stepNo / maxStep * 5e-6);
                wavelets.push_back(VILeakageWavelet(0.0, 20e-6, il, true, 0));
            }

            for (int stepNo = 0; stepNo < maxStep; stepNo++)
            {
                double fv = -stepNo / maxStep * 100;
                double il = -min(5e-6, 1e-6 + stepNo / maxStep * 5e-6);
                wavelets.push_back(VILeakageWavelet(fv, 20e-6, 5e-6, true, 0));
            }

            for (int stepNo = 0; stepNo < maxStep; stepNo++)
            {
                double fv = -stepNo / maxStep * 100;
                double il = -min(5e-6, 1e-6 + stepNo / maxStep * 5e-6);
                wavelets.push_back(VILeakageWavelet(fv, 20e-6, il, true, 0));
            }

            StringS seq = "seq1_4096_lt_0";

            VERBOSE(VI.DeleteAllSequences());
            VERBOSE(VI.DefineSequence(seq, pins));
            for (int i = 0; i < 4096; i++)
            {
                VI.AddWavelet(seq, wavelets[i]);
                VI.GetWaveletSettings(seq, i, wavelet);

                CHECK_EQUAL(i+1, VI.GetWaveletCount(seq));
                CHECK_CLOSE(wavelets[i].ForceV, wavelet.ForceV, 1e-16);
                CHECK_CLOSE(wavelets[i].StepTime, wavelet.StepTime, 1e-16);
                CHECK_CLOSE(wavelets[i].ILimit, wavelet.ILimit, 1e-16);
                CHECK_EQUAL(wavelets[i].PeakDetect, wavelet.PeakDetect);
                CHECK_EQUAL(wavelets[i].NumSamples, wavelet.NumSamples);
            }
            VERBOSE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Sequence with NumSamples > 1024
        if (1)
        {
            StringS seq = "seq1_1024s";

            VERBOSE(VI.DeleteAllSequences());
            VERBOSE(VI.DefineSequence(seq, pins));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 1024 * 20e-6, 1e-6, true, 1024)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, -1e-6, true, 0)));
            VERBOSE(VI.EndSequence(seq));
        }
       
        /////////////////////////////////////////////////////////////////////////
        // Sequence with combination +ve and -ve
        if (1)
        {
            StringS seq = "seq_mix_pos";
            VERBOSE(VI.DeleteAllSequences());
            VERBOSE(VI.DefineSequence(seq, pins));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 2 * 20e-6, UTL_VOID, true, 2)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.0, 3 * 20e-6, UTL_VOID, true, 3)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(2.0, 4 * 20e-6, UTL_VOID, true, 4)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, true, 1)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 100)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 50  * 20e-6, UTL_VOID, true, 50)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 100)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-1.0, 20 * 20e-6, UTL_VOID, true, 20)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-2.0, 30 * 20e-6, UTL_VOID, true, 30)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-3.0, 40 * 20e-6, UTL_VOID, true, 40)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));
            VERBOSE(VI.EndSequence(seq));
        }
        /////////////////////////////////////////////////////////////////////////
        // Sequence with combination +ve and -ve
        if (1)
        {
            StringS seq = "seq_mix_pos1";
            VERBOSE(VI.DeleteAllSequences());
            VERBOSE(VI.DefineSequence(seq, pins));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.0, 3 * 20e-6, UTL_VOID, true, 3)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 4 * 20e-6, UTL_VOID, true, 4)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, true, 1)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 100)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 50  * 20e-6, UTL_VOID, true, 50)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 100)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-1.0, 20 * 20e-6, UTL_VOID, true, 20)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 30 * 20e-6, UTL_VOID, true, 30)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-3.0, 40 * 20e-6, UTL_VOID, true, 40)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));
            VERBOSE(VI.EndSequence(seq));
        }
        /////////////////////////////////////////////////////////////////////////
        // Sequence with combination +ve and -ve
        if (1)
        {
            StringS seq = "seq_mix_pos2";
            VERBOSE(VI.DeleteAllSequences());
            VERBOSE(VI.DefineSequence(seq, pins));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 2 * 20e-6, UTL_VOID, true, 2)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 3 * 20e-6, UTL_VOID, true, 3)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.0, 4 * 20e-6, UTL_VOID, true, 4)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, true, 1)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 100)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 50  * 20e-6, UTL_VOID, true, 50)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 100)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-1.0, 20 * 20e-6, UTL_VOID, true, 20)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(0.0, 30 * 20e-6, UTL_VOID, true, 30)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-3.0, 40 * 20e-6, UTL_VOID, true, 40)));
            VERBOSE(VI.AddWavelet(seq, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));
            VERBOSE(VI.EndSequence(seq));
         }         
    }

    RunTime.SetActiveSites(savedSites);
}
#endif



////////////////////////////////////////////////////////////////////////////////
// The following code should call supported API's with invalid parameters
// or when the instrument is in an invalid state for doing the action.
#if EnableTest_NegativeUnsupportedParameters
TEST(NegativeUnsupportedParametersSLMS)
{
    PrintTestName();
    PinML pins("P00+P01");
    PinM pin("P32");
    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    //Sequence
    if (EnableCategory_Sequence)
    {

        ////////////////////////////////////////////////////////////////////////
        // UTL_VOID as a sequence name
        if (1)
        {
            VILeakageWavelet wavelet;
            VI.DeleteAllSequences();
            NEGATIVE(VI.DefineSequence(UTL_VOID, pins));
            NEGATIVE(VI.AddWavelet(UTL_VOID, VILeakageWavelet(10, 20e-6, 5e-6, true, 1)));
            NEGATIVE(VI.EndSequence(UTL_VOID));
            NEGATIVE(VI.GetWaveletSettings(UTL_VOID, 0, wavelet));
            NEGATIVE(VI.StartSequence(UTL_VOID,pins));
        }


        ////////////////////////////////////////////////////////////////////////
        // 0 as a sequence name
        if (1)
        {
            VILeakageWavelet wavelet;
            VI.DeleteAllSequences();
            NEGATIVE(VI.DefineSequence(0, pins));
            NEGATIVE(VI.AddWavelet(0, VILeakageWavelet(10, 20e-6, 5e-6, true, 1)));
            NEGATIVE(VI.EndSequence(0));
            NEGATIVE(VI.GetWaveletSettings(0, 0, wavelet));
            NEGATIVE(VI.StartSequence(0,pins));
        }

        ////////////////////////////////////////////////////////////////////////
        // UTL_VOID as a sequence name
        if (1)
        {
            VILeakageWavelet wavelet;
            StringS seq;

            VI.DeleteAllSequences();
            NEGATIVE(VI.DefineSequence(seq, pins));
            NEGATIVE(VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1)));
            NEGATIVE(VI.EndSequence(seq));
            NEGATIVE(VI.GetWaveletSettings(seq, 0, wavelet));
            NEGATIVE(VI.StartSequence(seq,pins));
        }

        ////////////////////////////////////////////////////////////////////////
        // UTL_VOID as a sequence name
        if (1)
        {
            VILeakageWavelet wavelet;
            StringS seq="";

            VI.DeleteAllSequences();
            NEGATIVE(VI.DefineSequence(seq, pins));
            NEGATIVE(VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1)));
            NEGATIVE(VI.EndSequence(seq));
            NEGATIVE(VI.GetWaveletSettings(seq, 0, wavelet));
            NEGATIVE(VI.StartSequence(seq,pins));
        }

        ////////////////////////////////////////////////////////////////////////
        // 4097 wavelets
        if (1)
        {
            StringS seq = "seq1";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            for (int i = 0; i < 4097; i++)
            {
                VI.AddWavelet(seq, VILeakageWavelet(1.0+i/4096.0, 20e-6, 1e-6+i/4096.0, true, 1));
            }
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // 4096+ wavelets across multiple sequence
        if (1)
        {
            StringS seq1 = "seq1_4000";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq1, pins);
            for (int i = 0; i < 4000; i++)
            {
                VI.AddWavelet(seq1, VILeakageWavelet(1.0+i/4096.0, 20e-6, UTL_VOID, false, 0));
            }
            VI.EndSequence(seq1);

            StringS seq2 = "seq2_1000";

            VI.DefineSequence(seq2, pins);
            for (int i = 0; i < 1000; i++)
            {
                VI.AddWavelet(seq2, VILeakageWavelet(1.0+i/4096.0, 20e-6, UTL_VOID, false, 0));
            }
            NEGATIVE(VI.EndSequence(seq2));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelets negative + positive voltage without through force V = 0.0
        if (1)
        {
            StringS seq = "seq1_mix";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(1.0, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(-1.0, 20e-6, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }
        
        ////////////////////////////////////////////////////////////////////////
        // Wavelets negative + positive voltage with inter force V = 0.0 step time not enough
        if (1)
        {
            StringS seq = "seq2_mix";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(1.0, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0.0, 20e-6, 1e-6, true, 1)); 
            VI.AddWavelet(seq, VILeakageWavelet(0.0, 3 * 20e-6, 1e-6, true, 3));                         
            VI.AddWavelet(seq, VILeakageWavelet(-1.0, 20e-6, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }
 
         ////////////////////////////////////////////////////////////////////////
        // Wavelets negative + positive voltage with inter force V = 0.0 step time not enough
        if (1)
        {
            StringS seq = "seq3_mix";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0.0, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(1.0, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0.0, 20e-6, 1e-6, true, 1)); 
            VI.AddWavelet(seq, VILeakageWavelet(0.0, 3 * 20e-6, 1e-6, true, 3));                         
            VI.AddWavelet(seq, VILeakageWavelet(-1.0, 20e-6, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }
 
        ////////////////////////////////////////////////////////////////////////
        // Wavelets positive voltage >100;
        if (1)
        {
            StringS seq = "seq1_gt_100V";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0.00, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0.00, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(100.01, 20e-6, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelets negative voltage <-100;
        if (1)
        {
            StringS seq = "seq1_lt_N100V";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0.00, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(-100.01, 20e-6, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelets with FV = UTL_VOID
        if (1)
        {
            StringS seq = "seq1_FV_VOID";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(UTL_VOID, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(UTL_VOID, 20e-6, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelets with FV = UTL_VOID_VALUE
        if (1)
        {
            StringS seq = "seq1_FV_VOID_VALUE";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(FloatS(UTL_VOID_VALUE), 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(FloatS(UTL_VOID_VALUE), 20e-6, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelet with StepTime < NumSamples*MIN step time (2*20us limit)
        if (1)
        {
            StringS seq = "seq1_StepTime_lt_Samples";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 30e-6, 1e-6, true, 2));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelet with StepTime < MIN step time (20us limit)
        if (1)
        {
            StringS seq = "seq1_StepTime_lt_MIN";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 10e-6, 1e-6, true, 0));
            NEGATIVE(VI.EndSequence(seq));
        }


        ////////////////////////////////////////////////////////////////////////
        // Wavelet with StepTime > MAX step time (20us*4k + 1uS)
        if (1)
        {
            StringS seq = "seq1_StepTime_gt_MAX";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 8192*20e-6 + 1e-06, 1e-6, true, 0));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Total accumulated StepTime > 20us * 4096
        if (1)
        {
            StringS seq = "seq1_TotalStepTime_gt_MAX";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 1192*20e-6 + 1e-06, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 6000*20e-6 + 1e-06, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 1001*20e-6 + 1e-06, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelets with StepTime = UTL_VOID
        if (1)
        {
            StringS seq = "seq1_StepTime_VOID";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, UTL_VOID, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, UTL_VOID, 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelets with StepTime = UTL_VOID_VALUE
        if (1)
        {
            StringS seq = "seq1_StepTime_VOID_VALUE";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, FloatS(UTL_VOID_VALUE), 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, FloatS(UTL_VOID_VALUE), 1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }


        ////////////////////////////////////////////////////////////////////////
        // Wavelet with ILimit >  5mA
        if (1)
        {
            StringS seq = "seq1_ILimit_gt_MAX";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, +3e-3, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, -3e-3, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, +13e-3, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, -13e-3, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelet with ILimit  < -5mA
        if (1)
        {
            StringS seq = "seq1_ILimit_lt_MIN";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, +3e-3, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, -3e-3, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, -13e-3, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, +13e-3, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelet with ILimit < min value (1/2 LSB)
        if (1)
        {
            StringS seq = "seq1_ILimit_lt_LSB";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, -1e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, 5e-3/(1<<18)/2, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, 0, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelets with PeakDetect = UTL_VOID
        if (1)
        {
            StringS seq = "seq1_PeakDetect_VOID";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, 1e-6, UTL_VOID, 1));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, 1e-6, UTL_VOID, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Sequence with NumSamples > 1024
        if (1)
        {
            StringS seq = "seq1_TotalNumSamples_gt_MAX";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 1024 * 20e-6, 1e-6, true, 1024));
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, -1e-6, true, 1));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelet with NumSamples > 1024
        if (1)
        {
            StringS seq = "seq1_NumSamples_gt_MAX";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 2060*20e-6, 6e-6, true, 1025));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wavelet with NumSamples = UTL_VOID
        if (1)
        {
            StringS seq = "seq1_NumSamples_VOID";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, UTL_VOID, false, UTL_VOID));
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Duplicate EndSequence()
        if (1)
        {
            StringS seq = "seq1_DUP_EndSequence";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(0, 20e-6, 6e-6, true, 1));
            VI.EndSequence(seq);
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Sequence not found
        if (1)
        {
            StringS seq = "seq1_NotFound";
            VILeakageWavelet wavelet;
            VI.DeleteAllSequences();

            NEGATIVE(VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1)));
            NEGATIVE(VI.EndSequence(seq));
            NEGATIVE(VI.GetWaveletSettings(seq, 0, wavelet));
            NEGATIVE(VI.StartSequence(seq,pins));
        }


        ////////////////////////////////////////////////////////////////////////
        // Invalid pin in sequence
        if (1)
        {
            StringS seq = "seq1_InvalidPin";
            PinML pins("P00+P01");
            PinM pin("P32");

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1));
            VI.EndSequence(seq);
            // invalid pin not part of DefineSequence()
            NEGATIVE(VI.StartSequence(seq,pin));
        }

        ////////////////////////////////////////////////////////////////////////
        // Invalid index
        if (1)
        {
            StringS seq = "seq1_InvalidIndex";
            VILeakageWavelet wavelet;
            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1));
            VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1));
            VI.EndSequence(seq);
            NEGATIVE(VI.GetWaveletSettings(seq, -1, wavelet));
            NEGATIVE(VI.GetWaveletSettings(seq, 2, wavelet));
        }
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// The following code should call supported API's with invalid parameters
// or when the instrument is in an invalid state for doing the action.

#if EnableTest_NegativeMiscellaneous
TEST(NegativeMiscellaneousSLMS)
{
    PrintTestName();
    PinML pins("P00");
    PinM pin("P00");
    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());
    VI.Initialize("AllPins");

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    //Sequence
    if (EnableCategory_Sequence)
    {
        ////////////////////////////////////////////////////////////////////////
        // Empty Sequence.
        if (1)
        {
            StringS seq = "seq1_EmptySequence";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            NEGATIVE(VI.EndSequence(seq));
        }

        ////////////////////////////////////////////////////////////////////////
        // Add Wavelet after EndSequence.
        if (1)
        {
            StringS seq = "seq1_AddWavelet_after_EndSequence";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1));
            VI.EndSequence(seq);
            NEGATIVE(VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1)));
        }

        ////////////////////////////////////////////////////////////////////////
        // StartSequence Before EndSequence.
        if (1)
        {
            StringS seq = "seq1_StartSequence_before_EndSequence";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1));
            NEGATIVE(VI.StartSequence(seq, pins));
        }

        ////////////////////////////////////////////////////////////////////////
        // Trigger. Inconsistent trigger lines for pins
        if (1)
        {
            PinML pin1 = "P00";
            PinML pin2 = "P01";
            PinML pins = pin1 + pin2;
            uint32_t numPins = pins.GetNumPins();

            UnitTestSetupObjects setupObjects("SyncTable1");
            CHECK(setupObjects.Valid());

            VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
            VI.DisconnectMeasureTrigger(pin2, VI_TRIGGER_START);

            VI.ConnectMeasureTrigger(pin1, VI_TRIGGER_START, "SyncRef1");

            StringS seq = "seq1_Inconsistent_Trigger";
            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(10, 2 * 20e-6, 5e-6, true, 1));
            VI.EndSequence(seq);
            NEGATIVE(VI.StartSequence(seq,pins));

            VI.ConnectMeasureTrigger(pin2, VI_TRIGGER_START, "SyncRef2");
            NEGATIVE(VI.StartSequence(seq,pins));
            // Disconnect the trigger
            VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
            VI.DisconnectMeasureTrigger(pin2, VI_TRIGGER_START);
        }
        

        ////////////////////////////////////////////////////////////////////////
        // Measure TriggerDelay. Inconsistent measure trigger delay for pins
        if (1)
        {
            PinML pin1 = "P00";
            PinML pin2 = "P01";
            PinML pins = pin1 + pin2;
            uint32_t numPins = pins.GetNumPins();

            UnitTestSetupObjects setupObjects("SyncTable1");
            CHECK(setupObjects.Valid());

            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1");

            FloatM1D trigDelay(pins.GetNumPins(), 20e-9);
            trigDelay[SITE_1][1] = 40e-9;
            VI.SetMeasureTriggerDelay(pins, trigDelay);

            StringS seq = "seq1_Inconsistent_TriggerDelay";
            VI.DeleteAllSequences();
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(10, 2 * 20e-6, 5e-6, true, 1));
            VI.EndSequence(seq);

            NEGATIVE(VI.StartSequence(seq,pins));
           // Disconnect the trigger
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            VI.SetMeasureTriggerDelay(pins, FloatM(UTL_VOID));  // reset 
        }

        ////////////////////////////////////////////////////////////////////////
        // StartSequence for sites its not defined
        if (1)
        {
            StringS seq = "seq1_InvalidSite";

            VI.DeleteAllSequences();
            RunTime.SetActiveSites(ActiveSites.Begin().GetValue());
            VI.DefineSequence(seq, pins);
            VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1));
            VI.EndSequence(seq);
            RunTime.SetActiveSites(savedSites);
            NEGATIVE(VI.StartSequence(seq, pins));
        }

        ////////////////////////////////////////////////////////////////////////
        // StartSequence for subset of pins that connected
        if (1)
        {
            StringS seq = "seq1_NotAllConnectedPinAreStart";
            PinML pin1 = "P00";
            PinML pin2 = "P01";
            PinML pins = pin1 + pin2;
            VI.DeleteAllSequences();
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.DefineSequence(seq, pin1);
            VI.AddWavelet(seq, VILeakageWavelet(10, 20e-6, 5e-6, true, 1));
            VI.EndSequence(seq);
            NEGATIVE(VI.StartSequence(seq, pin1));    // qqq not all connected pin are in startSequence
            VI.Disconnect(pins);
        }
        ////////////////////////////////////////////////////////////////////////
        // start sequence with first wavelet of 2nd sequence railmode not match current sequence rail mode
        if (1)
        {
            StringS seq1 = "seq1";
            StringS seq2 = "seq2_firstWavelet_mix";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq1, pins);
            VI.AddWavelet(seq1, VILeakageWavelet(1.0, 5*20e-6, 1e-6, true, 5));
            VI.EndSequence(seq1);
            VI.DefineSequence(seq2, pins);
            VI.AddWavelet(seq2, VILeakageWavelet(-1.0, 20e-6, 1e-6, true, 1)); 
            VI.AddWavelet(seq2, VILeakageWavelet(-2.0, 20e-6, 1e-6, true, 1));
            VI.EndSequence(seq2);
            VI.StartSequence(seq1, pins);
            NEGATIVE(VI.StartSequence(seq2, pins));
        }
        
        ////////////////////////////////////////////////////////////////////////
        // start sequence with first wavelet of 2nd sequence is zero but not enough steptime to change rail, so 
        // rail mismatch error if not match current sequence rail mode
        if (1)
        {
            StringS seq1 = "seq1";
            StringS seq2 = "seq2_firstwaveletNotEnoughtStepTimeForRailChange";

            VI.DeleteAllSequences();
            VI.DefineSequence(seq1, pins);
            VI.AddWavelet(seq1, VILeakageWavelet(1.0, 5*20e-6, 1e-6, true, 5));
            VI.EndSequence(seq1);
            VI.DefineSequence(seq2, pins);
            VI.AddWavelet(seq2, VILeakageWavelet(0.0, 3e-3, 1e-6, true, 1)); 
            VI.AddWavelet(seq2, VILeakageWavelet(-1.0, 20e-6, 1e-6, true, 1)); 
            VI.AddWavelet(seq2, VILeakageWavelet(-2.0, 20e-6, 1e-6, true, 1));
            VI.AddWavelet(seq2, VILeakageWavelet(0.0, 20e-6, 1e-6, true, 1));          
            VI.EndSequence(seq2);
            VI.StartSequence(seq1, pins);
            NEGATIVE(VI.StartSequence(seq2, pins));
        }        

    }

    RunTime.SetActiveSites(savedSites);
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
struct Wavelet
{
    double forceV;
    double iLimit;
    double timeCredit;
    uint32_t numStepCycles;
    uint32_t numHoldOffCycles;
    uint32_t numCyclesPerSample;
    uint32_t samplesEnable;
    uint32_t numSamples;
    bool peakDetect;
    bool overCurrentDetect;
    bool dacPolarity;
};

////////////////////////////////////////////////////////////////////////////////
//
double poly2(int x, double a0, double a1)
{
    return a0 + a1 * x;
}

////////////////////////////////////////////////////////////////////////////////
//
vector<uint32_t> readSequence(PinM pin, int addr, int num)
{
    vector<uint32_t> data;
    data.resize(num);
    uint32_t* dataPtr = data.data();
    ArrayOfInt dmaBuffer((int*) dataPtr, num, false);

    utl_IPinML pins = UTL_GetInternalPinML(pin);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    SITE siteNo = ActiveSites.Begin().GetValue();
    const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, 0);

    if (pinSrec.Valid())
    {
        reg.setResource(pinSrec.GetTesterBusResourceItem());
        reg.write(BD_CMD_MEM_P, addr);
        reg.dmaRead(BD_CMD_MEM, dmaBuffer);
    }
    return data;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(vector<Wavelet> expectedSequence, vector<Wavelet> actualSequence)
{
    bool result = expectedSequence.size() == actualSequence.size();
    const char* passFail[] = { "fail", "pass" };

    if (result)
    {
        for (int waveletNo = 0; waveletNo < expectedSequence.size(); waveletNo++)
        {
            Wavelet expectedWavelet = expectedSequence[waveletNo];
            Wavelet actualWavelet = actualSequence[waveletNo];

            result &= fabs(expectedWavelet.forceV - actualWavelet.forceV) < 5e-3;
            result &= fabs(expectedWavelet.iLimit - actualWavelet.iLimit) < 1e-6;
            result &= expectedWavelet.numStepCycles == actualWavelet.numStepCycles;
            result &= expectedWavelet.numHoldOffCycles == actualWavelet.numHoldOffCycles;
            result &= expectedWavelet.numCyclesPerSample == actualWavelet.numCyclesPerSample;
            result &= expectedWavelet.samplesEnable == actualWavelet.samplesEnable;
            result &= expectedWavelet.numSamples == actualWavelet.numSamples;
            result &= expectedWavelet.peakDetect == actualWavelet.peakDetect;
            result &= expectedWavelet.overCurrentDetect == actualWavelet.overCurrentDetect;
            result &= expectedWavelet.dacPolarity == actualWavelet.dacPolarity;
        }
    }

    if (!result || verboseLevel() >= 4)
    {
        dprintf("%8s%7s%6s%6s%15s%17s%13s%16s%14s\n", "WAVELET", "DACPOL", "PD_EN", "OI_EN", "CURRENT LIMIT", "HOLD OFF CYCLES", "NUM SAMPLES", "SAMPLE INERVAL", "VOLTAGE");
        dprintf("%8s%7s%6s%6s%15s%17s%13s%16s%14s\n", "-------", "------", "-----", "-----", "-------------", "---------------", "-----------", "--------------", "-------");
        for (int waveletNo = 0; waveletNo < expectedSequence.size(); waveletNo++)
        {
            Wavelet expectedWavelet = expectedSequence[waveletNo];
            Wavelet actualWavelet = actualSequence[waveletNo];
            dprintf("%8d%7d%6d%6d%15.9f%17d%13d%16d%14.9f\n", waveletNo, expectedWavelet.dacPolarity, expectedWavelet.peakDetect, expectedWavelet.overCurrentDetect, expectedWavelet.iLimit, expectedWavelet.numHoldOffCycles, expectedWavelet.numSamples, expectedWavelet.numCyclesPerSample,
                    expectedWavelet.forceV);
            dprintf("%8s%7d%6d%6d%15.9f%17d%13d%16d%14.9f\n", "=======", actualWavelet.dacPolarity, actualWavelet.peakDetect, actualWavelet.overCurrentDetect, actualWavelet.iLimit, actualWavelet.numHoldOffCycles, actualWavelet.numSamples, actualWavelet.numCyclesPerSample,
                    actualWavelet.forceV);

            dprintf("%8s%7s%6s%6s%15s%17s%13s%16s%14s\n",
                    passFail[result],
                    passFail[(expectedWavelet.dacPolarity - actualWavelet.dacPolarity) == 0],
                    passFail[(expectedWavelet.peakDetect - actualWavelet.peakDetect) == 0],
                    passFail[(expectedWavelet.overCurrentDetect - actualWavelet.overCurrentDetect) == 0],
                    passFail[fabs(expectedWavelet.iLimit - actualWavelet.iLimit) < 1e-6],
                    passFail[(expectedWavelet.numHoldOffCycles - actualWavelet.numHoldOffCycles) == 0],
                    passFail[(expectedWavelet.numSamples - actualWavelet.numSamples) == 0],
                    passFail[(expectedWavelet.numCyclesPerSample - actualWavelet.numCyclesPerSample) == 0],
                    passFail[fabs(expectedWavelet.forceV - actualWavelet.forceV) < 5e-3]
                    );
            dprintf("\n");
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
vector<Wavelet> decodeSequence(vector<uint32_t> data)
{
    vector<Wavelet> wavelets;
    uint32_t num = data.size();
    wavelets.resize(num / 3);
    if (verboseLevel() >= 5)
    {
        dprintf("%8s%7s%6s%6s%15s%17s%13s%16s%14s\n", "WAVELET", "DACPOL", "PD_EN", "OI_EN", "CURRENT LIMIT", "HOLD OFF CYCLES", "NUM SAMPLES", "SAMPLE INERVAL", "VOLTAGE");
        dprintf("%8s%7s%6s%6s%15s%17s%13s%16s%14s\n", "-------", "------", "-----", "-----", "-------------", "---------------", "-----------", "--------------", "-------");
    }

    for (int waveletNo = 0; waveletNo < num / 3; waveletNo++)
    {
        int VOLTAGE = (((signed int)data[waveletNo * 3 + 0] >> 0) & 0xFFFF) << 16 >> 16;
        int numCyclesPerSample = (data[waveletNo * 3 + 0] >> 16) & 0xFFF;
        int dpol = (data[waveletNo * 3 + 0] >> 28) & 1;
        
        int numHoldOffCycles = (data[waveletNo * 3 + 1] >> 0) & 0x1FFF;
        int numSamples = (data[waveletNo * 3 + 1] >> 13) & 0x3FF;
        int samplesEnable = (data[waveletNo * 3 + 1] >> 23) & 1;

        int CURRENT_LIMIT = (((signed int)data[waveletNo * 3 + 2] >> 0) & 0x1FFFF) << 15 >> 15;
        int overCurrentDetect = (data[waveletNo * 3 + 2] >> 17) & 1;
        int peakDetect = (data[waveletNo * 3 + 2] >> 18) & 1;

        double iLimit = poly2(CURRENT_LIMIT, 0, BD_CMD_MEM_VAL_LSB_arr[2]);
        double forceV = poly2(VOLTAGE, 0, BD_CMD_MEM_VAL_LSB_arr[1]);


        if (verboseLevel() >= 5)
        {
            dprintf("%8d%7d%6d%6d%15.9f%17d%13d%16d%14.9f\n", waveletNo, dpol, peakDetect, overCurrentDetect, iLimit, numHoldOffCycles, numSamples, numCyclesPerSample, forceV);
        }

        wavelets[waveletNo].forceV = forceV;
        wavelets[waveletNo].iLimit = iLimit;
        wavelets[waveletNo].numStepCycles = numHoldOffCycles + numCyclesPerSample * numSamples;
        wavelets[waveletNo].numHoldOffCycles = numHoldOffCycles;
        wavelets[waveletNo].numCyclesPerSample = numCyclesPerSample;
        wavelets[waveletNo].samplesEnable = samplesEnable;
        if (samplesEnable && (numSamples == 0))
            numSamples = 1024;
        wavelets[waveletNo].numSamples = numSamples;

        wavelets[waveletNo].peakDetect = peakDetect;
        wavelets[waveletNo].overCurrentDetect = overCurrentDetect;
        wavelets[waveletNo].dacPolarity = dpol;
        
    }
    return wavelets;
}

////////////////////////////////////////////////////////////////////////////////
//
vector<Wavelet> encodeSequence(StringS seq)
{
    vector<Wavelet> wavelets;
    int timeCredit = 0;
    int firstWaveLetNonZeroForceV = 0;
    uint32_t numWavelets = VI.GetWaveletCount(seq);
    wavelets.resize(numWavelets);
    
    for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
    {
        VILeakageWavelet wavelet;
        VI.GetWaveletSettings(seq, waveletNo, wavelet);
        
        double numStepCyclesFloat = (wavelet.StepTime + 10e-6) / 20e-6;
        uint32_t numStepCycles = max((uint32_t) floor(numStepCyclesFloat + timeCredit), (uint32_t) wavelet.NumSamples);

        timeCredit += numStepCyclesFloat - numStepCycles;
        uint32_t numCyclesPerSample = 0;

        if (wavelet.NumSamples)
        {
            wavelets[waveletNo].samplesEnable = 1;
            numCyclesPerSample = numStepCycles / wavelet.NumSamples;
        }

        uint32_t numHoldOffCycles = numStepCycles - numCyclesPerSample * wavelet.NumSamples;

        wavelets[waveletNo].forceV = wavelet.ForceV;
        if (wavelet.ILimit == UTL_VOID || wavelet.ILimit == 0)
        {
            wavelets[waveletNo].overCurrentDetect = false;
            wavelets[waveletNo].iLimit = 0;//5e-3;
        }
        else
        {
            wavelets[waveletNo].overCurrentDetect = true;
            wavelets[waveletNo].iLimit = wavelet.ILimit;
        }
        if (wavelets[waveletNo].forceV > 1e-12) {
            wavelets[waveletNo].dacPolarity = false;
        }
        else if (wavelets[waveletNo].forceV < -1e-12) {
            wavelets[waveletNo].dacPolarity = true;
        } 
        else 
        {
            if (firstWaveLetNonZeroForceV <= waveletNo)
            {
                bool foundRail = false;
                for (int nextwaveletNo = waveletNo+1; (nextwaveletNo < numWavelets) && !foundRail; ++nextwaveletNo )
                {
                    VILeakageWavelet nextwavelet;
                    VI.GetWaveletSettings(seq, nextwaveletNo, nextwavelet);

                    if (nextwavelet.ForceV > 1e-12) {
                        wavelets[waveletNo].dacPolarity = false;
                        firstWaveLetNonZeroForceV = nextwaveletNo;
                        foundRail = true;
                    }
                    else if (nextwavelet.ForceV < -1e-12) {
                        wavelets[waveletNo].dacPolarity = true;
                        firstWaveLetNonZeroForceV = nextwaveletNo;
                        foundRail = true;
                    }
                }
                // last one or more continueous zeros wavelets in the sequence 
                if (!foundRail) {
                    wavelets[waveletNo].dacPolarity = wavelets[waveletNo-1].dacPolarity;                                  
                }
            } 
            else 
            {
                wavelets[waveletNo].dacPolarity = wavelets[waveletNo-1].dacPolarity;
            }
        }
        wavelets[waveletNo].timeCredit = timeCredit;
        wavelets[waveletNo].numStepCycles = numStepCycles;
        wavelets[waveletNo].numHoldOffCycles = numHoldOffCycles;
        wavelets[waveletNo].numCyclesPerSample = numCyclesPerSample;
        wavelets[waveletNo].numSamples = wavelet.NumSamples;
        wavelets[waveletNo].peakDetect = wavelet.PeakDetect;

        if (verboseLevel() >= 5)
        {
            dprintf("%12.4e(%12.4e); %12.4e (%12.4e, %2d); %12.4e (%8d,%8d,%8d); %16d (%6d); %6d (%6d) \n",
                    (double) wavelet.ForceV,
                    wavelets[waveletNo].forceV,
                    (double) wavelet.ILimit,
                    wavelets[waveletNo].iLimit,
                    wavelets[waveletNo].peakDetect,
                    (double) wavelet.StepTime,
                    wavelets[waveletNo].numStepCycles,
                    wavelets[waveletNo].numHoldOffCycles,
                    wavelets[waveletNo].numCyclesPerSample,
                    (uint32_t) wavelet.NumSamples,
                    wavelets[waveletNo].numSamples,
                    (uint32_t) wavelet.PeakDetect,
                    wavelets[waveletNo].peakDetect);
        }
    }
    return wavelets;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkSequence(StringS seq, PinML pins, UnsignedM1D startAddr, UnsignedM1D stopAddr)
{
    IMPORT_UT_CONTEXT();
    bool result = true;

    uint32_t numWavelets = VI.GetWaveletCount(seq);
    uint32_t numPins = pins.GetNumPins();

    UnsignedM1D numWords = (stopAddr - startAddr) + 4;
    vector<Wavelet> encodedSequence = encodeSequence(seq);

    VERBOSE_CHECK(checkEqual(pins, numWavelets, numWords / 4));

    Sites savedSites = ActiveSites;

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();
        RunTime.SetActiveSites(siteNo);
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
         //   dprintf("Sequence %s, Site %d, Pin %s :\n", (const char *) seq, siteNo, (const char *) pins[pinNo].GetName());
            vector<Wavelet> decodedSequence = decodeSequence(readSequence(pins[pinNo], startAddr[siteNo][pinNo], numWavelets * 3));
            result &= checkEqual(encodedSequence, decodedSequence);
        }
    }

    RunTime.SetActiveSites(savedSites);
    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkSetup(StringS seq, PinML pins)
{
    IMPORT_UT_CONTEXT();

    bool result = true;
    uint32_t numPins = pins.GetNumPins();

    if (1)
    {
        set<int> syncLines;
        IntM1D  syncLineM1D(numPins, -1);
        uint32_t syncLine = 0;
        viPropertyManager->GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, pins, syncLineM1D);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();
            RunTime.SetActiveSites(siteNo);
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                syncLines.insert(syncLineM1D[siteNo][pinNo]);
            }
        }

        if (syncLines.size() != 1)
        {
            result = false;
            CHECK(true ==  result);
        }
        else
        {
            syncLine = *syncLines.begin();

            // Check TriggerLine
            if (syncLine != -1)
            {
                CHECK_REGISTER(pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLine);
            }

            // Check Arm register
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_ARM, BD_CSR_ARM_OFFSET, 1);
        }
    }

    CHECK_REGISTER(pins, BD_CSR, BD_CSR_BDMS_MODE, BD_CSR_BDMS_MODE_OFFSET, 0);

    UnsignedM1D seqStart = regRead(pins, BD_CMD_STRT_ADR, BD_CMD_STRT_ADR_ADR, BD_CMD_STRT_ADR_ADR_OFFSET);
    UnsignedM1D seqStop  = regRead(pins, BD_CMD_STOP_ADR, BD_CMD_STOP_ADR_ADR, BD_CMD_STOP_ADR_ADR_OFFSET);
    VERBOSE( result&=checkSequence(seq, pins, seqStart, seqStop));

    return result;
}



////////////////////////////////////////////////////////////////////////////////
//
#if EnableTest_RegisterCheck
TEST(RegisterCheckSLMS)
{
    PrintTestName();
    PinM pin1("P00");
    PinM pin2("P01");
    PinM pin3("P32");
    PinM pin4("P33");
    PinML pins = pin1 + pin2 + pin3 + pin4;
    PinM  nullPin = "N00"; //null pin
    PinML nullPins = "NullPins"; //null pins

    PinM pin("P00");

    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    VERBOSE(VI.Initialize("AllPins"));
    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (EnableCategory_Initialize)
    {
        // there is no appropriate APIs in that category for this test
    }

    ////////////////////////////////////////////////////////////////////////////
    //Sequence
    if (EnableCategory_Sequence)
    {
        ///////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            UnitTestSetupObjects setupObjects("SyncTable1");
            CHECK(setupObjects.Valid());

            VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef2"));
            StringS seq1 = "seq1_regcheck";
            StringS seq2 = "seq2_regcheck";
            VERBOSE(VI.DeleteAllSequences());

            // force pin1 to 5V
            VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
            VERBOSE(VI.ForceV(pins, 5));
            // Verify force after set to 5V using BD_DAC_REF_PRIME
            UnsignedM1D pforceSet = regRead(pin1, BD_DAC_REF_PRIME, BD_DAC_REF_PRIME_VAL, BD_DAC_REF_PRIME_VAL_OFFSET);
            double pforceFinal = AT1x_HELPER::decodeADC(pforceSet[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_PRIME_VAL_SIGN))) + BD_DAC_REF_PRIME_VAL_OFFSET, BD_DAC_REF_PRIME_VAL_LSB);
            VERBOSE_CHECK(checkClose(pin1, 5.0, pforceFinal, 100e-3));
            
            // Verify force after set to 5V using BD_DAC_REF
            UnsignedM1D forceSet = regRead(pin1, BD_DAC_REF, BD_DAC_REF_VAL, BD_DAC_REF_VAL_OFFSET);
            double forceFinal = AT1x_HELPER::decodeADC(forceSet[SITE_1][0], (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_DAC_REF_VAL_SIGN))) + BD_DAC_REF_VAL_OFFSET, BD_DAC_REF_VAL_LSB);
            // DN::::TODO::::VERBOSE_CHECK(checkClose(pin1, 5.0, forceFinal, 100e-3));

            VERBOSE_CHECK(checkClose(pins, 5.0, VI.GetForceV (pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100.0, VI.GetForceVRange(pins), 1e-9));   
            VERBOSE(VI.Disconnect(pins));
           
            VERBOSE(VI.DefineSequence(seq1, pin1));
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(10, 2*20e-6, 5e-6, true, 1)));
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(15, 5*20e-6, 1e-6, true, 0)));
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(20, 10*20e-6, 1e-6, true, 4)));
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(20, 10*20e-6, 1e-6, false, 4)));
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(95, 10*20e-6, UTL_VOID, true, 1)));
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(99, 10*20e-6, 1e-6, true, 1)));
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(100, 10*20e-6, 1e-6, true, 1)));
            VERBOSE(VI.EndSequence(seq1));

            VERBOSE(VI.DefineSequence(seq2, pins));
            VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(-20, 10*20e-6, 1e-6, true, 0)));
            VERBOSE(VI.AddWavelet(seq2, VILeakageWavelet(-30, 10*20e-6, UTL_VOID, false, 4)));
            VERBOSE(VI.EndSequence(seq2));

            /////////////////////////////////////////////////////////////////////////
            // Sequence with combination +ve and -ve
            StringS seq3 = "seq_mix";
            VERBOSE(VI.DefineSequence(seq3, pins));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(0.0, 2 * 20e-6, UTL_VOID, true, 2)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(1.0, 3 * 20e-6, UTL_VOID, true, 3)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(2.0, 4 * 20e-6, UTL_VOID, true, 4)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, true, 1)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 100)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(0.0, 50  * 20e-6, UTL_VOID, true, 50)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(0.0, 100 * 20e-6, UTL_VOID, true, 100)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-1.0, 20 * 20e-6, UTL_VOID, true, 20)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-2.0, 30 * 20e-6, UTL_VOID, true, 30)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-3.0, 40 * 20e-6, UTL_VOID, true, 40)));
            VERBOSE(VI.AddWavelet(seq3, VILeakageWavelet(-1.0, 10 * 20e-6, UTL_VOID, true, 10)));
            VERBOSE(VI.EndSequence(seq3));


            ////////////////////////////////////////////////////////////////////////
            // start sequence with first wavelet of 2nd sequence is zero but not enough steptime to change rail, so 
            // rail mismatch error if not match current sequence rail mode
            StringS seq4 = "seq4";
            StringS seq5 = "seq5_firstwaveletEnoughtStepTimeForRailChange";

            VI.DefineSequence(seq4, pins);
            VI.AddWavelet(seq4, VILeakageWavelet(1.0, 5*20e-6, 1e-6, true, 5));
            VI.EndSequence(seq4);
            VI.DefineSequence(seq5, pins);
            VI.AddWavelet(seq5, VILeakageWavelet(0.0, 5e-3, 1e-6, true, 100)); 
            VI.AddWavelet(seq5, VILeakageWavelet(-1.0, 20 * 20e-6, 1e-6, true, 20)); 
            VI.AddWavelet(seq5, VILeakageWavelet(-2.0, 10 * 20e-6, 1e-6, true, 10));
            VI.AddWavelet(seq5, VILeakageWavelet(0.0, 20 * 20e-6, 1e-6, true, 20));          
            VI.EndSequence(seq5);

            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.Connect (pin1, VI_TO_DUT, VI_MODE_LOCAL));
            VERBOSE(VI.StartSequence(seq1,pin1));
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

            // verify rails force register for seq1
            CHECK_REGISTER(pin1, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_POSITIVE_POLARITY);
            VERBOSE_CHECK(checkClose(pin1, 100.0, VI.GetForceV (pin1), 1e-9));
            VERBOSE_CHECK(checkClose(pin1, 100.0, VI.GetForceVRange(pin1), 1e-9));

            //cout << "Line# " << __LINE__ << endl;
            VERBOSE_CHECK(checkSetup(seq1,pin1));

            BREAKPOINT("AfterStart", 1);
            VERBOSE(VI.Disconnect (pin1));

            // switch rail first then start seq2 with negative polarity
            VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.SetRailsV (pins, 0, -100, VI_RAILS_NEGATIVE));          
            
            VERBOSE(VI.StartSequence(seq2,pins));
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            
            // verify rails force register for seq2
            CHECK_REGISTER(pins, BD_CSR, BD_CSR_DPOL, BD_CSR_DPOL_OFFSET, RAILS_NEGATIVE_POLARITY);            
            VERBOSE_CHECK(checkClose(pins, -30.0, VI.GetForceV (pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, -100.0, VI.GetForceVRange(pins), 1e-9));
            VERBOSE_CHECK(checkSetup(seq2,pins));
            BREAKPOINT("AfterStart", 1);
            
            // switch rail to +ve then start seq3
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.SetRailsV (pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));             
            
            // then start seq3                      
            VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));         
            VERBOSE(VI.StartSequence(seq3,pins));

            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            VERBOSE_CHECK(checkClose(pins, -1.0, VI.GetForceV (pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, -100.0, VI.GetForceVRange(pins), 1e-9));
            VERBOSE_CHECK(checkSetup(seq3,pins));
            BREAKPOINT("AfterStart", 1);

            // switch rail to +ve then start seq4
            VERBOSE(VI.ForceV(pins, 0.0));
            VERBOSE(VI.SetRailsV (pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE));             
            
            VI.StartSequence(seq4, pins);
            VERBOSE_CHECK(checkClose(pins, 1.0, VI.GetForceV (pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100.0, VI.GetForceVRange(pins), 1e-9));
            VERBOSE_CHECK(checkSetup(seq4,pins));
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));
            
            // Dont need to change rail as 1st zero wavelet of seq5 has enough steptime for
            // rail change transition            
            VI.StartSequence(seq5, pins);
            VERBOSE_CHECK(checkClose(pins, 0.0, VI.GetForceV (pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, -100.0, VI.GetForceVRange(pins), 1e-9));
            VERBOSE_CHECK(checkSetup(seq5,pins));
            VERBOSE_CHECK(checkEqual(pins, false, VI.Wait(pins)));

            VERBOSE(VI.Disconnect (pins)); 
        }
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

TEST(PosTestBusSequence)
{  
    PrintTestName();
    PinML pg100("P00");
    PinML pg90("P24");
    PinML pg80("P17");
    PinML pins = pg100+pg90+pg80;
    PinM pin("P00");

    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());
    VERBOSE(VI.Initialize("AllPins"));
    

    // Define sequence for later use in data sequence to test Start/StopSequence() API
    StringS seq1 = "seq1_regcheck";
    VERBOSE(VI.DeleteAllSequences());
    VERBOSE(VI.DefineSequence(seq1, pin));
    VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(10, 2*20e-6, 5e-6, true, 1)));
    VERBOSE(VI.EndSequence(seq1));

    // Test the following DIGITAL APIs to ensure they produce a run time fault as they are not supported in Sequences
    SEQ.BeginRecording ("PosTest");

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (EnableCategory_Connect)
    {
        // Connect
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.Connect (pins, VI_DISCONNECTED, VI_MODE_REMOTE));
        VERBOSE(VI.Connect (pins, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins,VI_MODE_LOCAL)));
        VERBOSE(VI.Connect (pins, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins,VI_MODE_REMOTE)));
        VERBOSE(VI.Connect (pins, VIConnectPathM1D(numPins,VI_TO_DUT), VIConnectModeM1D(numPins,VI_MODE_REMOTE)));
        VERBOSE(VI.Connect (pins, VIConnectPathM1D(numPins,VI_DISCONNECTED), VIConnectModeM1D(numPins,VI_MODE_REMOTE)));
        
        VERBOSE(VI.GetConnectMode(pin));
        
        VERBOSE(VI.Disconnect (pins));

        // ConnectDZ
        VERBOSE(VI.ConnectDZ(pin, VIConnectModeM(VI_MODE_LOCAL)));
        VERBOSE(VI.GetConnectDZMode(pin));

        VERBOSE(VI.Gate (pins,VI_GATE_ON));
        VERBOSE(VI.Gate (pins,VI_GATE_OFF_LOZ));
        VERBOSE(VI.Gate (pins,VI_GATE_OFF_HIZ));
        VERBOSE(VI.GetGateState(pins));

        // SwitchMode
        VERBOSE(VI.SetSwitchMode(pin, VI_SWITCH_AUTO));
        VERBOSE(VI.SetSwitchMode(pin, VI_SWITCH_HOT));
        VERBOSE(VI.GetSwitchMode (pin));        
    }

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    if (EnableCategory_Triggers)
    {
        VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1"));
        VERBOSE(VI.GetMeasureTriggerConnectState(pins,VI_TRIGGER_START));
        VERBOSE(VI.GetMeasureTriggerSyncRef(pins,VI_TRIGGER_START));
        VERBOSE(VI.SetMeasureTriggerDelay(pins, 20e-6));
        VERBOSE(VI.GetMeasureTriggerDelay(pins));
        VERBOSE(VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps
    if (EnableCategory_Clamps)
    {
        VERBOSE(VI.SetClampsI (pin, 0.001));
        VERBOSE(VI.SetClampsI (pins, 0.001));
        VERBOSE(VI.SetClampsI (pins, 0.001));
        VERBOSE(VI.SetClampsI (pin, 0.001, -0.001));
        VERBOSE(VI.SetClampsI (pins, FloatM(0.001), FloatM(-0.01)));
        VERBOSE(VI.SetClampsI (pins, FloatM1D(numPins,0.001),FloatM1D(numPins,-0.01)));
        VERBOSE(VI.SetClampsV (pin, 0.001, -0.01));
        VERBOSE(VI.SetClampsV (pins, FloatM(0.001), FloatM(-0.01)));
        VERBOSE(VI.SetClampsV (pins, FloatM1D(numPins,0.001),FloatM1D(numPins,-0.01)));      
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force
    if (EnableCategory_Force)
    {
        VERBOSE(VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ForceV(pins, 0));
        VERBOSE(VI.GetForceV (pins));
        VERBOSE(VI.GetForceType (pins));
        VERBOSE(VI.GetForceVRange (pins));
        VERBOSE(VI.Disconnect (pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (EnableCategory_Measure)
    {
        VERBOSE(VI.SetInvalidMeasureValue(pins, 9999.0));
        VERBOSE(VI.GetInvalidMeasureValue(pins));
           
        VERBOSE(VI.SetMeasureMethod (MEASURE_PARALLEL));  // generic   
        VERBOSE(VI.SetMeasureMethod (MEASURE_SERIAL));    // generic   
        
        VERBOSE(VI.GetMeasureMethod ());
        VERBOSE(VI.SetMeasureIRange(pin, 12.7e-3));
        VERBOSE(VI.GetMeasureIRange(pin));

        VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_AVERAGE));
        VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_SAMPLES));   
        VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_SAMPLES, UTL_VOID, 1, 20e-6, 1));
             
        VERBOSE(VI.GetMeasureMode(pins));
        VERBOSE(VI.GetMeasureDelay(pins));
        VERBOSE(VI.GetMeasureType(pins));
        VERBOSE(VI.GetMeasureSamples(pins));
        VERBOSE(VI.GetSamplesAverageCount(pins));
        
        VERBOSE(VI.SetMeasureDelay(pins, 20e-6));
        VERBOSE(VI.SetMeasureFilter(pin, VI_FILTER_BYPASS, 0));
        VERBOSE(VI.SetMeasureSamples(pin,100));
        VERBOSE(VI.SetSamplesAverageCount(pin, 100));
        VERBOSE(VI.SetMeasureTriggerDelay(pins, 20e-6));
        VERBOSE(VI.StartMeasure(pins,VI_MEASURE_I, VI_MEASURE_SAMPLES, UTL_VOID, 10, 20e-6, 1));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (EnableCategory_TransientDetect)
    {
        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 10.0, -3.0));
        VERBOSE(VI.GetTransientHighLimit(pins));
        VERBOSE(VI.GetTransientLowLimit(pins));
        VERBOSE(VI.GetTransientEnable(pins));
        VERBOSE(VI.GetTransientMode(pins));
        VERBOSE(VI.GetTransientType(pins));
        VERBOSE(VI.DisableTransientDetect(pins));

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 6.0, 0.0));
        VERBOSE(VI.DisableTransientDetect(pins));

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 0.0, -2.0));       
        VERBOSE(VI.EnableTransientDetect(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    //Miscellaneous
    if (EnableCategory_Miscellaneous)
    {
        VERBOSE(VI.GetRailVmax ( pin ));
        VERBOSE(VI.GetRailVmin ( pins ));
        VERBOSE(VI.GetRailsMode( pins ));
        VERBOSE(VI.SetRailsV (pin, 50, 0));        
        
        VERBOSE(VI.SetAccuracy ( pins, VIAccuracyS(VI_ACCURACY_HIGH) ));
        VERBOSE(VI.SetAccuracy ( pins, VIAccuracyS(VI_ACCURACY_LOW) ));
        VERBOSE(VI.GetAccuracy ( pins ));
        VERBOSE(VI.SetTimeout ( FloatS(0.123456789) ));  // ok if < 0.5s  
 
        VERBOSE(VI.Wait(pins));
        VERBOSE(VI.GetTimeout ());
    }
    ////////////////////////////////////////////////////////////////////////////
    //Sequence
    if (EnableCategory_Sequence)
    {
        VERBOSE(VI.GetSequenceNames(pin));
        VERBOSE(VI.GetWaveletCount(seq1));
        VILeakageWavelet wavelet;
        VERBOSE(VI.GetWaveletSettings(seq1, 0, wavelet));        
        VERBOSE(VI.Connect (pin, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.StartSequence(seq1, pin));    // status poller from updateRails
        VERBOSE(VI.StopSequence(pin));        
        VERBOSE(VI.Disconnect (pin));
    }
    
    RunTime.SetActiveSites(savedSites);
    SEQ.EndRecording();
    SEQ.DeleteAll();
}

TEST(NegTestBusSequence)
{  
    PrintTestName();
    PinML pg100("P00");
    PinML pg90("P24");
    PinML pg80("P17");
    PinML pins = pg100+pg90+pg80;
    PinM pin("P00");

    int numPins = pins.GetNumPins();
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ///////////////////////////////////////////////////////////////////////////
    // Initialize
    VERBOSE(VI.Initialize("AllPins"));  // Timeout, Measure Method

    // Test the following DIGITAL APIs to ensure they produce a run time fault as they are not supported in Sequences
    SEQ.BeginRecording ("NegConnectTestRec");
    {
        NEGATIVE(VI.GetConnectPath(pins));
    }
    SEQ.EndRecording();

    // intentionally set timeout larger than data sequencer allowed to cause error later in VI.Wait()
    VI.SetTimeout(1);
    SEQ.BeginRecording ("NegTimeoutTestRec");
    {
        NEGATIVE(VI.Wait(pins));
    }
    SEQ.EndRecording();

    // Set timeout back to good condition to test other purposes
    VI.SetTimeout(0.5);
    SEQ.BeginRecording("NegTestRec");
    {
        ////////////////////////////////////////////////////////////////////////////
        // Measure
        if (EnableCategory_Measure)
        {
            NEGATIVE(VI.ClearMeasurements(pins));
            NEGATIVE(VI.InitializeMeasure(pins));               

            FloatM1D average;
            FloatM2D samples;
            NEGATIVE(VI.MeasureIAverage(pins, average, (FloatM)UTL_VOID));  // read        
            NEGATIVE(VI.MeasureISamples(pins, samples, (FloatM)UTL_VOID));  // read

            UnsignedM floatCountsM;
            NEGATIVE(VI.ReadMeasureCount(pin, floatCountsM, (FloatM)UTL_VOID /* simCount */));

            FloatM2D floatSamplesM1D;
            NEGATIVE(VI.ReadMeasureSamples(pin, floatSamplesM1D, (FloatM)UTL_VOID /* simISamples */));
            FloatM2D floatSamplesM2D;
            NEGATIVE(VI.ReadMeasureSamples(pins, floatSamplesM2D, (FloatM)UTL_VOID /* simISamples */));

            FloatM floatAverageM;
            NEGATIVE(VI.ReadMeasureAverage(pin, floatAverageM, (FloatM)UTL_VOID /* simIAverage */));
            FloatM1D floatAverageM1D;
            NEGATIVE(VI.ReadMeasureAverage(pins, floatAverageM1D, (FloatM)UTL_VOID /* simIAverage */));

            UnsignedM floatWFCountsM;   // dma postRead is ok
            NEGATIVE(VI.ReadMeasureWaveformCount(pin, floatWFCountsM, (FloatM)UTL_VOID /* simWFCount */));
            UnsignedM1D floatWFCountsM1D;
            NEGATIVE(VI.ReadMeasureWaveformCount(pins, floatWFCountsM1D, (FloatM)UTL_VOID /* simWFCount */));         

            FloatS floatDataSampleRate;
            FloatM1D floatMeasureWFM1D(1, 10);  // dmaRead --- CpiRegBus itemPtr status poller
            NEGATIVE(VI.ReadMeasureWaveform(pin, floatDataSampleRate, floatMeasureWFM1D, (FloatM)UTL_VOID /* simIWFSamples */));
            FloatM2D floatMeasureWFM2D(pins.GetNumPins(), 10);
            NEGATIVE(VI.ReadMeasureWaveform(pins, floatDataSampleRate, floatMeasureWFM2D, (FloatM)UTL_VOID /* simIWFSamples */));
            
            VILeakageResultStruct breakDownResults;  // prWait  unexpected itemPtr in status poller
            VILeakageResultStruct breakDownSimulatedValue (pins.GetNumPins(), UTL_VOID /* TM_PASS */, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
            NEGATIVE(VI.ReadLeakageResults (pins, breakDownResults, breakDownSimulatedValue));

        }
        ////////////////////////////////////////////////////////////////////////////
        //Miscellaneous
        if (EnableCategory_Miscellaneous)
        {
            NEGATIVE(VI.ReadAlarms ( pin ));        
            NEGATIVE(VI.ReadOutputResistance ( pin ));
            NEGATIVE(VI.Initialize(pins));
        }

        ////////////////////////////////////////////////////////////////////////////
        //Sequence
        if (EnableCategory_Sequence)
        {
            StringS seq1 = "seq1_regcheck";
            NEGATIVE(VI.DeleteAllSequences());
            VERBOSE(VI.DefineSequence(seq1, pin));    // Generic ok                                 
            VERBOSE(VI.AddWavelet(seq1, VILeakageWavelet(10, 2*20e-6, 5e-6, true, 1)));  // Generic ok
            NEGATIVE(VI.EndSequence(seq1));
            NEGATIVE(VI.DeleteSequence(seq1));
        }
    }
    SEQ.EndRecording();
    SEQ.DeleteAll();
}
