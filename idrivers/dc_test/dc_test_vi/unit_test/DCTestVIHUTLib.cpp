////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009, Todor Petrov
// HUT for the DCTEST physical driver for VI instruments
////////////////////////////////////////////////////////////////////////////////

#include <Unison.h> 
#include <unit_test/LtxUtso.h>

#include <cstdio>
#include "testerbus/manager/TesterBusIf.h"

const double Resistors[] 	= {324, 750000, 4700, 56200};
const double UpperMargin 	= 1.15;
const double LowerMargin 	= 0.85;
const double Precision 		= 1e-7;

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6433, 0, 100))); // PPMU_Fixture
}

TEST(FVMI) 
{
	printf ("\nFVMI test...\n");

    PinML 	pins("my_pins");
    int 	num_pins = pins.GetNumPins();
    
    // Setup an initial condition
    VI.SetClampsI (pins, 32 mA);
    VI.SetClampsV (pins, 7 V, -1 V);
    VI.SetMeasureVRange (pins, 7 V);
    VI.SetMeasureIRange (pins, 32 mA);
    VI.ForceV (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	// Load the expected values:
    FloatM1D exp_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	exp_values.SetValue (i, 5 / Resistors[i]);  

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 5 V), UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    100 usec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(FVMV) 
{
	printf ("\nFVMV test...\n");

    PinML 	pins("my_pins");
    int 	num_pins = pins.GetNumPins();
    
    // Setup an initial condition
    VI.SetClampsI (pins, 32 mA);
    VI.SetClampsV (pins, 7 V, -1 V);
    VI.SetMeasureVRange (pins, 7 V);
    VI.SetMeasureIRange (pins, 32 mA);
    VI.ForceV (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	// Load the expected values:
    FloatM1D exp_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	exp_values.SetValue (i, 5 / Resistors[i]);  

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  5 V, 7 V, 
    			  VI_MEASURE_V, 7 V,
                  32 mA, -32 mA, 
                  5 * UpperMargin, 5 * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    100 usec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);

    VI.Disconnect (pins);
    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(7 V, info.ForceRanges, Precision);
    CHECK_CLOSE(7 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(FIMV) 
{
	printf ("\nFIMV test...\n");

    PinML 	pins("my_pins");
    int 	num_pins = pins.GetNumPins();
    
    // Setup an initial condition
    VI.SetClampsI (pins, 32 mA);
    VI.SetClampsV (pins, 7 V, -1 V);
    VI.SetMeasureVRange (pins, 7 V);
    VI.SetMeasureIRange (pins, 32 mA);
    VI.ForceV (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	// Load the force values:
    FloatM1D force_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	force_values.SetValue (i, 5 / Resistors[i]);  

	DCTEST.Setup (pins, VI_FORCE_I, 
    			  force_values, UTL_VOID, 
    			  VI_MEASURE_V, FloatM1D(num_pins, 5 * UpperMargin),
                  FloatM1D(num_pins, 7 V), FloatM1D(num_pins, -1 V), 
                  FloatM1D(num_pins, 5 * UpperMargin), 
                  FloatM1D(num_pins, 5 * LowerMargin));

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    145 usec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(5 * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-1 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(7 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(FIMI) 
{
	printf ("\nFIMI test...\n");

    PinML 	pins("my_pins");
    int 	num_pins = pins.GetNumPins();
    
    // Setup an initial condition
    VI.SetClampsI (pins, 32 mA);
    VI.SetClampsV (pins, 7 V, -1 V);
    VI.SetMeasureVRange (pins, 7 V);
    VI.ForceV (pins, 0 V);
    VI.SetMeasureIRange (pins, 32 mA);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	// Load the force values:
    FloatM1D force_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	force_values.SetValue (i, 5 / Resistors[i]);  

	DCTEST.Setup (pins, VI_FORCE_I, 
    			  force_values, force_values * UpperMargin, 
    			  VI_MEASURE_I, force_values * UpperMargin,
                  FloatM1D(num_pins, 7 V), FloatM1D(num_pins, -1 V), 
                  force_values * UpperMargin, force_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    100 usec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values * UpperMargin, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-1 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(7 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(ConnectSequence) 
{
	printf ("\nConnect sequence test...\n");

    PinML 	pins("my_pins");
    int 	num_pins = pins.GetNumPins();
    
    // Setup an initial condition
    DIGITAL.SetVihVil (pins, 0 V, 0 V);
    DIGITAL.SetLoadMode (pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode (pins, DIGITAL_DRV_MODE_LOW); 
    DIGITAL.Connect (pins, DIGITAL_DCL_TO_DUT);

    VI.SetClampsI (pins, 32 mA);
    VI.SetClampsV (pins, 7 V, -1 V);
    VI.ForceV (pins, 0 V);
    VI.SetMeasureVRange (pins, 7 V);
    VI.SetMeasureIRange (pins, 32 mA);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	// Load the expected values for 50 Ohm in parallel, forcing 1V:
    FloatM1D exp_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	exp_values.SetValue (i, (Resistors[i] + 50) / (Resistors[i] * 50));  

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 1 V), FloatM1D(num_pins, 5 V), 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel - no break: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    100 usec, UTL_VOID, 10, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Test serial - no break: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 10, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(1 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Load the expected values:
    for (int i = 0; i < num_pins; i++)
    	exp_values.SetValue (i, 5 / Resistors[i]);  

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 5 V), FloatM1D(num_pins, 5 V), 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel - break before make: 
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    100 usec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Test serial - break before make: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_BREAK_BEFORE_MAKE, 
                    0 sec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test parallel - make before break: 
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    100 usec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Test serial - make before break: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_MAKE_BEFORE_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_MAKE_BEFORE_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    DIGITAL.Disconnect (pins, DIGITAL_DCL_TO_DUT);
}

