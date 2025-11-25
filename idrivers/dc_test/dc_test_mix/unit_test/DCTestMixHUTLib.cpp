////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2011, Todor Petrov
// HUT for the DCTEST physical driver for instruments that support both VI and 
// CPMU functionality.
// The tests use the FVLB2 board where channel 0 is shorted to channel 8 and so on.
////////////////////////////////////////////////////////////////////////////////

#include <Unison.h> 
#include <unit_test/LtxUtso.h>

#include <cstdio>

const double UpperMargin 	= 1.15;
const double LowerMargin 	= 0.85;
const double Precision 		= 1e-7;

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

TEST(FVMI) 
{
	printf ("\nFVMI test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
    PinML 	load_pins("my_load_pins");

	// Load the expected values:
    FloatM1D exp_values (num_pins, 0);
    for (int i = 0; i < num_pins; i++)
    	exp_values.SetValue (i, 1 mA + i * 1 mA);  

    // Setup an initial condition
    DIGITAL.Connect(load_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(load_pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetLoadMode(load_pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL.SetVihVil (load_pins, 6.5, -1); 
    DIGITAL.SetVohVol (load_pins, 6.5, -1); 
    DIGITAL.SetIohIol (load_pins, -exp_values, exp_values, FloatM1D(num_pins, 0)); 
    DIGITAL.SetVchVcl (load_pins, 6.5, -1); 

    VI.SetClampsI (pins, 10 mA);
    VI.SetClampsV (pins, 6.5 V, -1 V);
    VI.SetMeasureVRange (pins, 6.5 V);
    VI.SetMeasureIRange (pins, 10 mA);
    VI.ForceV (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 5 V), UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 10 mA), FloatM1D(num_pins, -10 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    DIGITAL.Disconnect (load_pins, DIGITAL_DCL_TO_DUT);

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(FVMV) 
{
	printf ("\nFVMV test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
    // Setup an initial condition
    VI.SetClampsI (pins, 10 mA);
    VI.SetClampsV (pins, 6.5 V, -1 V);
    VI.SetMeasureVRange (pins, 6.5 V);
    VI.SetMeasureIRange (pins, 10 mA);
    VI.ForceV (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	// Load the force values:
    FloatM1D force_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	force_values.SetValue (i, 4 V + i);  

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  force_values, FloatM1D(num_pins, 6.5 V), 
    			  VI_MEASURE_V, FloatM1D(num_pins, 6.5 V),
                  FloatM1D(num_pins, 10 mA), FloatM1D(num_pins, -10 mA), 
                  force_values * UpperMargin, 
                  force_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(6.5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(6.5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(6.5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(6.5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(FIMV) 
{
	printf ("\nFIMV test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
    PinML 	load_pins("my_load_pins");

    // Setup an initial condition
    DIGITAL.Connect(load_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(load_pins, DIGITAL_DRV_MODE_LOW);
    DIGITAL.SetLoadMode(load_pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (load_pins, 6.5, 0); 
    DIGITAL.SetVohVol (load_pins, 6.5, 0); 
    DIGITAL.SetIohIol (load_pins, -1 mA, 1 mA, 0); 
    DIGITAL.SetVchVcl (load_pins, 6.5, -1); 
    VI.SetClampsI (pins, 10 mA);
    VI.SetClampsV (pins, 6.5 V, -1 V);
    VI.SetMeasureVRange (pins, 6.5 V);
    VI.SetMeasureIRange (pins, 10 mA);
    VI.ForceV (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	// Load the force values:
    FloatM1D force_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	force_values.SetValue (i, 5 mA + i * 5 mA);  

	DCTEST.Setup (pins, VI_FORCE_I, 
    			  force_values, UTL_VOID, 
    			  VI_MEASURE_V, force_values * 50 * UpperMargin,
                  FloatM1D(num_pins, 6.5 V), FloatM1D(num_pins, -1 V), 
                  force_values * 50 * UpperMargin, 
                  force_values * 50 * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, force_values * 50);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values * 50 * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-1 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(6.5 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, force_values * 50);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    DIGITAL.Disconnect (load_pins, DIGITAL_DCL_TO_DUT);

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values * 50 * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-1 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(6.5 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(FIMI) 
{
	printf ("\nFIMI test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
    PinML 	load_pins("my_load_pins");

    // Setup an initial condition
    DIGITAL.Connect(load_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(load_pins, DIGITAL_DRV_MODE_LOW);
    DIGITAL.SetLoadMode(load_pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (load_pins, 6.5, 0); 
    DIGITAL.SetVohVol (load_pins, 6.5, 0); 
    DIGITAL.SetIohIol (load_pins, -1 mA, 1 mA, 0); 
    DIGITAL.SetVchVcl (load_pins, 6.5, -1); 
    VI.SetClampsI (pins, 10 mA);
    VI.SetClampsV (pins, 6.5 V, -1 V);
    VI.SetMeasureVRange (pins, 6.5 V);
    VI.ForceV (pins, 0 V);
    VI.SetMeasureIRange (pins, 10 mA);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);

	// Load the force values:
    FloatM1D force_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	force_values.SetValue (i, 5 mA + i * 5 mA);  

	DCTEST.Setup (pins, VI_FORCE_I, 
    			  force_values, force_values, 
    			  VI_MEASURE_I, force_values,
                  FloatM1D(num_pins, 6.5 V), FloatM1D(num_pins, -1 V), 
                  force_values * UpperMargin, force_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values, info.MeasureRanges, Precision);
    CHECK_CLOSE(-1 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(6.5 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);
    DIGITAL.Disconnect (load_pins, DIGITAL_DCL_TO_DUT);

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values, info.MeasureRanges, Precision);
    CHECK_CLOSE(-1 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(6.5 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(ConnectSequence) 
{
	// The following is not supported by the FX1 hardware

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();

	for ( int	idx = 0; idx < num_pins; idx++ )
	{
		IntM	pinSlot = pins[ idx ].GetSlotNumber();
        SiteIter site_iter = ActiveSites.Begin();
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) 
		{
			BoolS		valid 	= false;
			StringS1D	hwTypes = SYS.GetHardwareType( pinSlot[ *site_iter ], valid );
			if ( valid )
			{
				for ( int type = 0; type < hwTypes.GetSize(); type++ )
				{
					if ( hwTypes[ type ] != "FX2" )
					{
						return;
					}
				}
			}
		}
	}
        
	printf ("\nConnect sequence test...\n");

    // Setup an initial condition
    DIGITAL.SetVihVil (pins, 6 V, 1 V);
    DIGITAL.SetLoadMode (pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode (pins, DIGITAL_DRV_MODE_LOW); 
    DIGITAL.Connect (pins, DIGITAL_DCL_TO_DUT);

    VI.SetClampsI (pins, 10 mA);
    VI.SetClampsV (pins, 6.5 V, -1 V);
    VI.ForceV (pins, 0 V);
    VI.SetMeasureVRange (pins, 6.5 V);
    VI.SetMeasureIRange (pins, 10 mA);
    VI.Gate (pins, VI_GATE_ON);

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 5 V), FloatM1D(num_pins, 5 V), 
    			  VI_MEASURE_V, FloatM1D(num_pins, 5 V),
                  FloatM1D(num_pins, 10 mA), FloatM1D(num_pins, -10 mA), 
                  FloatM1D(num_pins, 5 * UpperMargin), 
                  FloatM1D(num_pins, 5 * LowerMargin));

	// Test parallel - break before make: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial - break before make: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test parallel - make before break: 
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_MAKE_BEFORE_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial - make before break: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_MAKE_BEFORE_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(0 sec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

    DIGITAL.Disconnect (pins, DIGITAL_DCL_TO_DUT);
}

TEST(FVMI_CPMU) 
{
	printf ("\nFVMI CPMU test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
    PinML 	load_pins("my_load_pins");

	// Load the expected values:
    FloatM1D exp_values (num_pins, 0);
    for (int i = 0; i < num_pins; i++)
    	exp_values.SetValue (i, 1 mA + i * 1 mA);  

    // Setup an initial condition
    DIGITAL.Connect(load_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(load_pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetLoadMode(load_pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL.SetVihVil (load_pins, 6.5, -1); 
    DIGITAL.SetVohVol (load_pins, 6.5, -1); 
    DIGITAL.SetIohIol (load_pins, -exp_values, exp_values, FloatM1D(num_pins, 0)); 
    DIGITAL.SetVchVcl (load_pins, 6.5, -1); 

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 5 V), FloatM1D(num_pins, 15 V), 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 10 mA), FloatM1D(num_pins, -10 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(15 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(15 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(FVMV_CPMU) 
{
	printf ("\nFVMV CPMU test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
	// Load the force values:
    FloatM1D force_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	force_values.SetValue (i, 4 V + i);  

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  force_values, FloatM1D(num_pins, 6.5 V), 
    			  VI_MEASURE_V, FloatM1D(num_pins, 15 V),
                  FloatM1D(num_pins, 10 mA), FloatM1D(num_pins, -10 mA), 
                  force_values * UpperMargin, 
                  force_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(6.5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(15 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(6.5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(15 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(FIMV_CPMU) 
{
	printf ("\nFIMV CPMU test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
    PinML 	load_pins("my_load_pins");

    // Setup an initial condition
    DIGITAL.Connect(load_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(load_pins, DIGITAL_DRV_MODE_LOW);
    DIGITAL.SetLoadMode(load_pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (load_pins, 6.5, 0); 
    DIGITAL.SetVohVol (load_pins, 6.5, 0); 
    DIGITAL.SetIohIol (load_pins, -1 mA, 1 mA, 0); 
    DIGITAL.SetVchVcl (load_pins, 6.5, -1); 

	// Load the force values:
    FloatM1D force_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	force_values.SetValue (i, 5 mA + i * 5 mA);  

	DCTEST.Setup (pins, VI_FORCE_I, 
    			  force_values, UTL_VOID, 
    			  VI_MEASURE_V, force_values * 50 * UpperMargin,
                  FloatM1D(num_pins, 15 V), FloatM1D(num_pins, -1 V), 
                  force_values * 50 * UpperMargin, 
                  force_values * 50 * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, force_values * 50);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values * 50 * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-1 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(15 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, force_values * 50);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values * 50 * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-1 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(15 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

    DIGITAL.Disconnect(load_pins, DIGITAL_DCL_TO_DUT);
}

TEST(FIMI_CPMU) 
{
	printf ("\nFIMI CPMU test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
    PinML 	load_pins("my_load_pins");

    // Setup an initial condition
    DIGITAL.Connect(load_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(load_pins, DIGITAL_DRV_MODE_LOW);
    DIGITAL.SetLoadMode(load_pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetVihVil (load_pins, 6.5, 0); 
    DIGITAL.SetVohVol (load_pins, 6.5, 0); 
    DIGITAL.SetIohIol (load_pins, -1 mA, 1 mA, 0); 
    DIGITAL.SetVchVcl (load_pins, 6.5, -1); 

	// Load the force values:
    FloatM1D force_values (num_pins);
    for (int i = 0; i < num_pins; i++)
    	force_values.SetValue (i, 5 mA + i * 5 mA);  

	DCTEST.Setup (pins, VI_FORCE_I, 
    			  force_values, force_values, 
    			  VI_MEASURE_I, force_values,
                  FloatM1D(num_pins, 6.5 V), FloatM1D(num_pins, -15 V), 
                  force_values * UpperMargin, force_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values, info.MeasureRanges, Precision);
    CHECK_CLOSE(-15 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(6.5 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, force_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(force_values, info.ForceValues, Precision);
    CHECK_CLOSE(force_values, info.ForceRanges, Precision);
    CHECK_CLOSE(force_values, info.MeasureRanges, Precision);
    CHECK_CLOSE(-15 V, info.ClampMinValues, Precision);
    CHECK_CLOSE(6.5 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}

TEST(ConnectSequenceCPMU) 
{
	// The following is not supported by the FX1 hardware
    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
	for ( int	idx = 0; idx < num_pins; idx++ )
	{
		IntM	pinSlot = pins[ idx ].GetSlotNumber();
        SiteIter site_iter = ActiveSites.Begin();
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) 
		{
			BoolS		valid 	= false;
			StringS1D	hwTypes = SYS.GetHardwareType( pinSlot[ *site_iter ], valid );
			if ( valid )
			{
				for ( int type = 0; type < hwTypes.GetSize(); type++ )
				{
					if ( hwTypes[ type ] != "FX2" )
					{
						return;
					}
				}
			}
		}
	}
        
	printf ("\nConnect sequence CPMU test...\n");
    
    // Setup an initial condition
    DIGITAL.SetVihVil (pins, 6 V, 1 V);
    DIGITAL.SetLoadMode (pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode (pins, DIGITAL_DRV_MODE_LOW); 
    DIGITAL.Connect (pins, DIGITAL_DCL_TO_DUT);

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 5 V), FloatM1D(num_pins, 5 V), 
    			  VI_MEASURE_V, FloatM1D(num_pins, 5 V),
                  FloatM1D(num_pins, 100 mA), FloatM1D(num_pins, -10 mA), 
                  FloatM1D(num_pins, 5 * UpperMargin), 
                  FloatM1D(num_pins, 5 * LowerMargin));

	// Test parallel - break before make: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    1 msec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(100 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial - break before make: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    1 msec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(100 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test parallel - make before break: 
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_MAKE_BEFORE_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(100 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial - make before break: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, 5 V);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_MAKE_BEFORE_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(5 V, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(100 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

    DIGITAL.Disconnect (pins, DIGITAL_DCL_TO_DUT);
}

TEST(FVMIAccuracy) 
{
	printf ("\nFVMI accuracy test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();
    
    PinML 	load_pins("my_load_pins");

	// Load the expected values:
    FloatM1D exp_values (num_pins, 0);
    for (int i = 0; i < num_pins; i++)
    	exp_values.SetValue (i, 1 mA + i * 1 mA);  

    // Setup an initial condition
    DIGITAL.Connect(load_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(load_pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetLoadMode(load_pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL.SetVihVil (load_pins, 6.5, -1); 
    DIGITAL.SetVohVol (load_pins, 6.5, -1); 
    DIGITAL.SetIohIol (load_pins, -exp_values, exp_values, FloatM1D(num_pins, 0)); 
    DIGITAL.SetVchVcl (load_pins, 6.5, -1); 

    VI.SetClampsI (pins, 10 mA);
    VI.SetClampsV (pins, 6.5 V, -1 V);
    VI.SetMeasureVRange (pins, 6.5 V);
    VI.SetMeasureIRange (pins, 10 mA);
    VI.ForceV (pins, 0 V);
    VI.Disconnect (pins);

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 5 V), UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 10 mA), FloatM1D(num_pins, -10 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

	// Check that it was not the PPMU that was used:
    FloatM1D force_value = VI.GetForceV (pins); 
    CHECK(force_value < Precision && force_value > -Precision);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_CENTRAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(5 V, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

    VI.Disconnect (pins);
}

/*
TEST(FVMIMixed) 
{
	printf ("\nFVMI mixed test...\n");

    PinML 	pins("my_test_pins");
    int 	num_pins = pins.GetNumPins();

    PinML 	load_pins("my_load_pins");

	// Load the expected values:
    FloatM1D exp_values (num_pins, 0);
    for (int i = 0; i < num_pins; i++)
    	exp_values.SetValue (i, 1 mA + i * 1 mA);  

	// Set up the force range such that the first pin is measured by
    // the PPMU and the second - by the cpmu:
	FloatM1D force_ranges (num_pins);
    force_ranges.SetValue(0, 15 V);
    force_ranges.SetValue(1, 5 V);
    VIResourceTypeS1D exp_resource_types (pins.GetNumPins());
    exp_resource_types[0] = VI_RESOURCE_CENTRAL; 
    exp_resource_types[1] = VI_RESOURCE_LOCAL;
    
    // Setup an initial condition
    DIGITAL.Connect(load_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(load_pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetLoadMode(load_pins, DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL.SetVihVil (load_pins, 6.5, -1); 
    DIGITAL.SetVohVol (load_pins, 6.5, -1); 
    DIGITAL.SetIohIol (load_pins, -exp_values, exp_values, FloatM1D(num_pins, 0)); 
    DIGITAL.SetVchVcl (load_pins, 6.5, -1); 

	DCTEST.Setup (pins, VI_FORCE_V, 
    			  FloatM1D(num_pins, 5 V), force_ranges, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 10 mA), FloatM1D(num_pins, -10 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    1 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == exp_resource_types);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(force_ranges, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

	// Test serial: 
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    1 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK(measurements > DCTEST.GetLowLimits(pins) && 
    	  measurements < DCTEST.GetHighLimits(pins));

    // Test the info structure parameters:
    info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == exp_resource_types);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK_CLOSE(5 V, info.ForceValues, Precision);
    CHECK_CLOSE(force_ranges, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-10 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(10 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(1 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);

    DIGITAL.Disconnect (load_pins, DIGITAL_DCL_TO_DUT);
}

*/
