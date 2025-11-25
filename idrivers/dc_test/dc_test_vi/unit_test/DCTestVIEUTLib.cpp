////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009-2018, Todor Petrov
// EUT for the DCTEST physical driver for VI instruments
////////////////////////////////////////////////////////////////////////////////

#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>
#include "UTLDMDGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

namespace {
  // dump helper to debug on tester
  bool isDumpDebug() {
    static bool debug = !!::getenv("DUMP_DEBUG");
    return debug;
  }

  const double Precision = .0001;

  bool isPHX = (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix
}

TEST(Errors) 
{
	if (isDumpDebug())
		printf ("\nError test...\n");

    PinML pins("HDVI_Pin");

    // Enable extended validation:
#if 0
    int ht = UTL_RESOURCE_MANAGER::instance()->
    	GetHardwareType(UTL_DMD_HWTYPE_HDVI);
    UTL_AddValidationTypes ("HDVI_Pin", &ht, 1);  

    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dc_test")->
    	GetPropertyManager()->SetExtendedValidation(true);
#endif

	// Invalid pins:
	DCTEST.Setup (UTL_VOID, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);

	// Invalid force value:
	DCTEST.Setup (pins, VI_FORCE_V, UTL_VOID, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);

	// Invalid measure range:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, UTL_VOID,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);

	// The following checks got broken after the pin type constraints
    // service stopped returning an indication that constraints do not exist,
    // but it started to return TR_NO_FLOAT. This is because now the constraints are
    // being resolved for the EUTs and this particular pin is of the Resource
    // pin type and the system is not collecting HW constraints for this 
    // pin type at the moment, i.e. the expression is not stuffed.
	// Invalid Imin constraint. This is valid on tester and simulator.
// 	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
//     			  VI_MEASURE_V, 3.9 V,
//                   1 mA, UTL_VOID,
//                   1.5 V, 0.5 V);
// 
// 	// Invalid Imax constraint. This is valid on tester and simulator.
// 	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
//     			  VI_MEASURE_V, 3.9 V,
//                   UTL_VOID, -1 mA,
//                   1.5 V, 0.5 V);
// 
// 	// Invalid Vmin constraint. This is valid on tester and simulator.
// 	DCTEST.Setup (pins, VI_FORCE_I, 10 mA, 15 mA, 
//     			  VI_MEASURE_V, 3.9 V,
//                   1 V, UTL_VOID,
//                   1.5 V, 0.5 V);
// 
// 	// Invalid Vmax constraint. This is valid on tester and simulator.
// 	DCTEST.Setup (pins, VI_FORCE_I, 10 mA, 15 mA, 
//     			  VI_MEASURE_V, 3.9 V,
//                   UTL_VOID, -1 V,
//                   1.5 V, 0.5 V);

	// Setup not found:
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);
    
    // Force mode must be the constant:
    PinML pins1("DPINDCRef");
    measurements.Resize(2);
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
	DCTEST.Setup (pins1, VI_FORCE_I, 10 mA, 15 mA, 
    			  VI_MEASURE_V, 3.9 V,
                  1 V, -1 V,
                  1.5 V, 0.5 V);
    DCTEST.Measure (pins+pins1, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
                        
    // Measure type must be constant:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
	DCTEST.Setup (pins1, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA,
                  15 mA, 5 mA);
    DCTEST.Measure (pins+pins1, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  

    // Clamps must be there or not for all pins:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  UTL_VOID, UTL_VOID,
                  1.5 V, 0.5 V);
	DCTEST.Setup (pins1, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
    DCTEST.Measure (pins+pins1, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  

	// Invalid measure enumerations:
    DCTEST.Measure (pins, MEASURE_METHOD(100),
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZATION_METHOD(100), VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_CONNECT_SEQUENCE(100), 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
}

TEST(SupportedAsymmetricalResources) 
{
	if (isDumpDebug())
		printf ("\nSupported asymmetrical resources test...\n");

    PinML pins("DPS16_Pin");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  15 mA, 10 mA,
                  15 mA, 5 mA);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 20 usec, 20, measurements, 10.1 mA);                  
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < 10 mA + Precision && info.ClampMinValues > 10 mA - Precision);
    CHECK(info.ClampMaxValues < 15 mA + Precision && info.ClampMaxValues > 15 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 20 usec + Precision && info.MeasureDelays > 20 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceV (pins); 
    FloatM1D gforce_range 			= VI.GetForceVRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampImax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampImin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    // DPS16 does not have Iclampmin and returns 0:
    CHECK(gclamp_min < 0 mA + Precision && gclamp_min > 0 mA - Precision);
    CHECK(gclamp_max < 15 mA + Precision && gclamp_max > 15 mA - Precision);
}


TEST(SupportedSymmetricalResources) 
{
	if (isDumpDebug())
		printf ("\nSupported symmetrical resources test...\n");

    PinML pins("sym_vi_pins");

    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA,
                  15 mA, 5 mA);
                  
	// Connect:
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);
        
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 10.1 mA);                  
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceV (pins); 
    FloatM1D gforce_range 			= VI.GetForceVRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampImax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampImin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    // Multiwave does not have Iclamps and returns +/-25:
    CHECK(gclamp_min < -1 mA + Precision);
    CHECK(gclamp_max > 1 mA - Precision);
}

TEST(OptionalSimulationValue) 
{
	if (isDumpDebug())
		printf ("\nOptional simulation value test ...\n");

    PinML pins("sym_vi_pins");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA,
                  15 mA, 5 mA);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, FloatS(UTL_VOID));                  
                    
    CHECK(measurements == 0);

    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, FloatM1D(UTL_VOID));                  
                    
    CHECK(measurements == 0);
}

TEST(OptionalLimits) 
{
	if (isDumpDebug())
		printf ("\nOptional limits test...\n");

    PinML pins("sym_vi_pins");

	// Both limits:    
    // Make an M setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA);

    // Test limits:              
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);
    CHECK(glimits_low == UTL_VOID_VALUE);
    CHECK(glimits_high == UTL_VOID_VALUE);

    // Make an M1D setup:
	FloatM1D 	force_value 	(pins.GetNumPins(), 1 V);
	FloatM1D 	force_range 	(pins.GetNumPins(), 4 V);
	FloatM1D 	measure_range 	(pins.GetNumPins(), 3.9 V);
	FloatM1D 	clamp_max 		(pins.GetNumPins(),  1 mA);
	FloatM1D 	clamp_min 		(pins.GetNumPins(), -1 mA);
	DCTEST.Setup (pins, VI_FORCE_V, force_value, force_range, 
    			  VI_MEASURE_V, measure_range,
                  clamp_max, clamp_min);

    // Test limits:              
    glimits_low 	= DCTEST.GetLowLimits (pins);
    glimits_high 	= DCTEST.GetHighLimits (pins);
    CHECK(glimits_low == UTL_VOID_VALUE);
    CHECK(glimits_high == UTL_VOID_VALUE);

	// High limit only:
    // Make an M setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA, UTL_VOID, 2 mA);

    // Test limits:              
    glimits_low 	= DCTEST.GetLowLimits (pins);
    glimits_high 	= DCTEST.GetHighLimits (pins);
    CHECK(glimits_low < 2 mA + Precision && glimits_low > 2 mA - Precision);
    CHECK(glimits_high == UTL_VOID_VALUE);

    // Make an M1D setup:
	force_value 	= 1 V;
	force_range 	= 4 V;
	measure_range 	= 3.9 V;
	clamp_max 		= 1 mA;
	clamp_min 		= -1 mA;
	FloatM1D 		limit (pins.GetNumPins(), 2 V);
	DCTEST.Setup (pins, VI_FORCE_V, force_value, force_range, 
    			  VI_MEASURE_V, measure_range,
                  clamp_max, clamp_min, UTL_VOID, limit);

    // Test limits:              
    glimits_low 	= DCTEST.GetLowLimits (pins);
    glimits_high 	= DCTEST.GetHighLimits (pins);
    CHECK(glimits_low < 2 V + Precision && glimits_low > 2 V - Precision);
    CHECK(glimits_high == UTL_VOID_VALUE);

	// Low limit only:
    // Make an M setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA, 10 mA, UTL_VOID);

    // Test limits:              
    glimits_low 	= DCTEST.GetLowLimits (pins);
    glimits_high 	= DCTEST.GetHighLimits (pins);
    CHECK(glimits_low == UTL_VOID_VALUE);
    CHECK(glimits_high < 10 mA + Precision && glimits_high > 10 mA - Precision);

    // Make an M1D setup:
	force_value 	= 1 V;
	force_range 	= 4 V;
	measure_range 	= 3.9 V;
	clamp_max 		= 1 mA;
	clamp_min 		= -1 mA;
	limit 			= 4 V;
	DCTEST.Setup (pins, VI_FORCE_V, force_value, force_range, 
    			  VI_MEASURE_V, measure_range,
                  clamp_max, clamp_min, limit, UTL_VOID);

    // Test limits:              
    glimits_low 	= DCTEST.GetLowLimits (pins);
    glimits_high 	= DCTEST.GetHighLimits (pins);
    CHECK(glimits_low == UTL_VOID_VALUE);
    CHECK(glimits_high < 4 V + Precision && glimits_high > 4 V - Precision);
}

TEST(OptionaClamps) 
{
	if (isDumpDebug())
		printf ("\nOptional clamps test...\n");

    PinML pins("sym_vi_pins");

	// Both clamps:    
    // Make an M setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  UTL_VOID, UTL_VOID);

    // Test clamps:              
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    CHECK(info.ClampMinValues == UTL_VOID_VALUE);
    CHECK(info.ClampMaxValues == UTL_VOID_VALUE);

    // Make an M1D setup:
	FloatM1D 	force_value 	(pins.GetNumPins(), 1 V);
	FloatM1D 	force_range 	(pins.GetNumPins(), 4 V);
	FloatM1D 	measure_range 	(pins.GetNumPins(), 3.9 V);
	FloatM1D 	clamp_max 		(UTL_VOID);
	FloatM1D 	clamp_min 		(UTL_VOID);
	DCTEST.Setup (pins, VI_FORCE_V, force_value, force_range, 
    			  VI_MEASURE_V, measure_range,
                  clamp_max, clamp_min);

    // Test clamps:              
    info = DCTEST.GetInfo (pins);
    CHECK(info.ClampMinValues == UTL_VOID_VALUE);
    CHECK(info.ClampMaxValues == UTL_VOID_VALUE);

	// High clamp only:
    // Make an M setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1.1 mA, UTL_VOID);

    // Test clamps:              
    info = DCTEST.GetInfo (pins);
    CHECK(info.ClampMinValues > -1.1 mA - Precision && info.ClampMinValues < -1.1 mA + Precision);
    CHECK(info.ClampMaxValues >  1.1 mA - Precision && info.ClampMaxValues <  1.1 mA + Precision);

    // Make an M1D setup:
	force_value 	= 1 V;
	force_range 	= 4 V;
	measure_range 	= 3.9 V;
    clamp_max.Resize(pins.GetNumPins());
	clamp_max 		= 1.1 mA;
	clamp_min 		= UTL_VOID;
	DCTEST.Setup (pins, VI_FORCE_V, force_value, force_range, 
    			  VI_MEASURE_V, measure_range,
                  clamp_max, clamp_min);

    // Test clamps:              
    info = DCTEST.GetInfo (pins);
    CHECK(info.ClampMinValues > -1.1 mA - Precision && info.ClampMinValues < -1.1 mA + Precision);
    CHECK(info.ClampMaxValues >  1.1 mA - Precision && info.ClampMaxValues <  1.1 mA + Precision);


	// Low clamp only:
    // Make an M setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  UTL_VOID, -1 mA);

    // Test clamps:              
    info = DCTEST.GetInfo (pins);
    CHECK(info.ClampMinValues > -1 mA - Precision && info.ClampMinValues < -1 mA + Precision);
    CHECK(info.ClampMaxValues >  1 mA - Precision && info.ClampMaxValues <  1 mA + Precision);

    // Make an M1D setup:
	force_value 	= 1 V;
	force_range 	= 4 V;
	measure_range 	= 3.9 V;
	clamp_max 		= UTL_VOID;
    clamp_min.Resize(pins.GetNumPins());
	clamp_min 		= -1 mA;
	DCTEST.Setup (pins, VI_FORCE_V, force_value, force_range, 
    			  VI_MEASURE_V, measure_range,
                  clamp_max, clamp_min);

    // Test clamps:              
    info = DCTEST.GetInfo (pins);
    CHECK(info.ClampMinValues > -1 mA - Precision && info.ClampMinValues < -1 mA + Precision);
    CHECK(info.ClampMaxValues >  1 mA - Precision && info.ClampMaxValues <  1 mA + Precision);
}

TEST(OptionalMeasureDelays) 
{
	if (isDumpDebug())
		printf ("\nOptional measure delays test...\n");

    PinML pins("sym_vi_pins");
    
	// Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
                  
	// Make a measurement:
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, UTL_VOID, 20, measurements, 1.01 V);                  
                    
    // Get the DCTEST readback:                
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);

	// Get the measure delay constraints:
    FloatS1D cmin, cmax;
    VI.GetConstraints (pins, VI_CONSTR_MEASURE_DELAY, cmax, cmin);

	// Get the measure delays:
    FloatM1D gdelays = VI.GetMeasureDelay(pins);

	// All must be equal to the minimum constrains:
    CHECK(info.MeasureDelays == cmin);
    CHECK(info.MeasureDelays == gdelays);
}

TEST(SinglePin) 
{
	if (isDumpDebug())
		printf ("\nScalar FVMV test for a single pin...\n");

    PinM pin("HDVI_Pin");
    
    // Make a setup:
	DCTEST.Setup (pin, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
                  
    // Make a measure:              
	FloatM measurements;
    DCTEST.Measure (pin, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, FloatM(10 usec), UnsignedM(20), measurements, FloatM(1.01 V));
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pin);
    FloatM glimits_low 		= DCTEST.GetLowLimits (pin);
    FloatM glimits_high 	= DCTEST.GetHighLimits (pin);

    CHECK(measurements > 0.9 V && measurements < 1.1 V);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.MeasureRanges < 3.9 V + Precision && info.MeasureRanges > 3.9 V - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 0.5 V + Precision && glimits_low > 0.5 V - Precision);
    CHECK(glimits_high < 1.5 V + Precision && glimits_high > 1.5 V - Precision);
    
    // Check the VI readback:
    FloatM gforce_value 		= VI.GetForceV (pin); 
    FloatM gforce_range 		= VI.GetForceVRange (pin); 
    FloatM gclamp_max 			= VI.GetClampImax (pin); 
    FloatM gclamp_min 			= VI.GetClampImin (pin); 
    FloatM gmeasure_range 		= VI.GetMeasureVRange (pin); 
    UnsignedM gmeasure_samples 	= VI.GetMeasureSamples (pin); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(ScalarFVMV) 
{
	if (isDumpDebug())
		printf ("\nScalar FVMV test...\n");

    PinML pins("HDVI_Pin");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 0.9 V && measurements < 1.1 V);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.MeasureRanges < 3.9 V + Precision && info.MeasureRanges > 3.9 V - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 0.5 V + Precision && glimits_low > 0.5 V - Precision);
    CHECK(glimits_high < 1.5 V + Precision && glimits_high > 1.5 V - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceV (pins); 
    FloatM1D gforce_range 			= VI.GetForceVRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampImax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampImin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureVRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
    
    // Measure with a resized variable and per pin results:
	FloatM1D sim_value (pins.GetNumPins(), 1.01 V);
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, sim_value);                  
    CHECK(measurements > 0.9 V && measurements < 1.1 V);
}

TEST(ArrayFVMV) 
{
	if (isDumpDebug())
		printf ("\nArray FVMV test...\n");

    PinML    	pins			("HDVI_Pin");
	FloatM1D 	force_value 	(pins.GetNumPins(), 1 V);
	FloatM1D 	force_range 	(pins.GetNumPins(), 4 V);
	FloatM1D 	measure_range 	(pins.GetNumPins(), 3.9 V);
	FloatM1D 	clamp_max 		(pins.GetNumPins(),  1 mA);
	FloatM1D 	clamp_min 		(pins.GetNumPins(), -1 mA);
	FloatM1D 	limit_high 		(pins.GetNumPins(), 1.5 V);
	FloatM1D 	limit_low 		(pins.GetNumPins(), 0.5 V);
	FloatM1D 	measure_delay  	(pins.GetNumPins(), 10 usec);
	UnsignedM1D measure_samples	(pins.GetNumPins(), 20);
	FloatM1D 	sim_value  		(pins.GetNumPins(), 1.01 V);
        
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, force_value, force_range, 
    			  VI_MEASURE_V, measure_range,
                  clamp_max, clamp_min,
                  limit_high, limit_low);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, measure_delay, measure_samples, 
                    measurements, sim_value);
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 0.9 V && measurements < 1.1 V);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.MeasureRanges < 3.9 V + Precision && info.MeasureRanges > 3.9 V - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 0.5 V + Precision && glimits_low > 0.5 V - Precision);
    CHECK(glimits_high < 1.5 V + Precision && glimits_high > 1.5 V - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceV (pins); 
    FloatM1D gforce_range 			= VI.GetForceVRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampImax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampImin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureVRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(ScalarFIMI) 
{
	if (isDumpDebug())
		printf ("\nScalar FIMI test...\n");

    PinML pins("HDVI_Pin");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_I, 10 mA, 15 mA, 
    			  VI_MEASURE_I, 11 mA,
                  1 V, -1 V,
                  15 mA, 5 mA);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 10.1 mA);                  
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.ForceValues < 10 mA + Precision && info.ForceValues > 10 mA - Precision);
    CHECK(info.ForceRanges < 15 mA + Precision && info.ForceRanges > 15 mA - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 V + Precision && info.ClampMinValues > -1 V - Precision);
    CHECK(info.ClampMaxValues < 1 V + Precision && info.ClampMaxValues > 1 V - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceI (pins); 
    FloatM1D gforce_range 			= VI.GetForceIRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampVmax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampVmin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 10 mA + Precision && gforce_value > 10 mA - Precision);
    CHECK(gforce_range > 15 mA - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    CHECK(gclamp_min < -1 V + Precision && gclamp_min > -1 V - Precision);
    CHECK(gclamp_max < 1 V + Precision && gclamp_max > 1 V - Precision);
}

TEST(ArrayFIMI) 
{
	if (isDumpDebug())
		printf ("\nArray FIMI test...\n");

    PinML    	pins			("HDVI_Pin");
	FloatM1D 	force_value 	(pins.GetNumPins(), 10 mA);
	FloatM1D 	force_range 	(pins.GetNumPins(), 15 mA);
	FloatM1D 	measure_range 	(pins.GetNumPins(), 11 mA);
	FloatM1D 	clamp_max 		(pins.GetNumPins(),  1 V);
	FloatM1D 	clamp_min 		(pins.GetNumPins(), -1 V);
	FloatM1D 	limit_high 		(pins.GetNumPins(), 15 mA);
	FloatM1D 	limit_low 		(pins.GetNumPins(),  5 mA);
	FloatM1D 	measure_delay  	(pins.GetNumPins(), 10 usec);
	UnsignedM1D measure_samples	(pins.GetNumPins(), 20);
	FloatM1D 	sim_value  		(pins.GetNumPins(), 10.1 mA);
        
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_I, force_value, force_range, 
    			  VI_MEASURE_I, measure_range,
                  clamp_max, clamp_min,
                  limit_high, limit_low);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, measure_delay, measure_samples, 
                    measurements, sim_value);
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.ForceValues < 10 mA + Precision && info.ForceValues > 10 mA - Precision);
    CHECK(info.ForceRanges < 15 mA + Precision && info.ForceRanges > 15 mA - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 V + Precision && info.ClampMinValues > -1 V - Precision);
    CHECK(info.ClampMaxValues < 1 V + Precision && info.ClampMaxValues > 1 V - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceI (pins); 
    FloatM1D gforce_range 			= VI.GetForceIRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampVmax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampVmin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 10 mA + Precision && gforce_value > 10 mA - Precision);
    CHECK(gforce_range > 15 mA - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    CHECK(gclamp_min < -1 V + Precision && gclamp_min > -1 V - Precision);
    CHECK(gclamp_max < 1 V + Precision && gclamp_max > 1 V - Precision);
}

TEST(ScalarFVMI) 
{
	if (isDumpDebug())
		printf ("\nScalar FVMI test...\n");

    PinML pins("HDVI_Pin");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA,
                  15 mA, 5 mA);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 10.1 mA);                  
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceV (pins); 
    FloatM1D gforce_range 			= VI.GetForceVRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampImax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampImin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(ArrayFVMI) 
{
	if (isDumpDebug())
		printf ("\nArray FVMI test...\n");

    PinML    	pins			("HDVI_Pin");
	FloatM1D 	force_value 	(pins.GetNumPins(), 1 V);
	FloatM1D 	force_range 	(pins.GetNumPins(), 4 V);
	FloatM1D 	measure_range 	(pins.GetNumPins(), 11 mA);
	FloatM1D 	clamp_max 		(pins.GetNumPins(),  1 mA);
	FloatM1D 	clamp_min 		(pins.GetNumPins(), -1 mA);
	FloatM1D 	limit_high 		(pins.GetNumPins(), 15 mA);
	FloatM1D 	limit_low 		(pins.GetNumPins(),  5 mA);
	FloatM1D 	measure_delay  	(pins.GetNumPins(), 10 usec);
	UnsignedM1D measure_samples	(pins.GetNumPins(), 20);
	FloatM1D 	sim_value  		(pins.GetNumPins(), 10.1 mA);
        
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, force_value, force_range, 
    			  VI_MEASURE_I, measure_range,
                  clamp_max, clamp_min,
                  limit_high, limit_low);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, measure_delay, measure_samples, 
                    measurements, sim_value);
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceV (pins); 
    FloatM1D gforce_range 			= VI.GetForceVRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampImax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampImin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(ScalarFIMV) 
{
	if (isDumpDebug())
		printf ("\nScalar FIMV test...\n");

    PinML pins("HDVI_Pin");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_I, 10 mA, 15 mA, 
    			  VI_MEASURE_V, 3.9 V,
                  1 V, -1 V,
                  1.5 V, 0.5 V);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 0.9 V && measurements < 1.1 V);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.ForceValues < 10 mA + Precision && info.ForceValues > 10 mA - Precision);
    CHECK(info.ForceRanges < 15 mA + Precision && info.ForceRanges > 15 mA - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.MeasureRanges < 3.9 V + Precision && info.MeasureRanges > 3.9 V - Precision);
    CHECK(info.ClampMinValues < -1 V + Precision && info.ClampMinValues > -1 V - Precision);
    CHECK(info.ClampMaxValues < 1 V + Precision && info.ClampMaxValues > 1 V - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 0.5 V + Precision && glimits_low > 0.5 V - Precision);
    CHECK(glimits_high < 1.5 V + Precision && glimits_high > 1.5 V - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceI (pins); 
    FloatM1D gforce_range 			= VI.GetForceIRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampVmax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampVmin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureVRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 10 mA + Precision && gforce_value > 10 mA - Precision);
    CHECK(gforce_range > 15 mA - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 V + Precision && gclamp_min > -1 V - Precision);
    CHECK(gclamp_max < 1 V + Precision && gclamp_max > 1 V - Precision);
}

TEST(ArrayFIMV) 
{
	if (isDumpDebug())
		printf ("\nArray FIMV test...\n");

    PinML    	pins			("HDVI_Pin");
	FloatM1D 	force_value 	(pins.GetNumPins(), 10 mA);
	FloatM1D 	force_range 	(pins.GetNumPins(), 15 mA);
	FloatM1D 	measure_range 	(pins.GetNumPins(), 3.9 V);
	FloatM1D 	clamp_max 		(pins.GetNumPins(),  1 V);
	FloatM1D 	clamp_min 		(pins.GetNumPins(), -1 V);
	FloatM1D 	limit_high 		(pins.GetNumPins(), 1.5 V);
	FloatM1D 	limit_low 		(pins.GetNumPins(), 0.5 V);
	FloatM1D 	measure_delay  	(pins.GetNumPins(), 10 usec);
	UnsignedM1D measure_samples	(pins.GetNumPins(), 20);
	FloatM1D 	sim_value  		(pins.GetNumPins(), 1.01 V);
        
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_I, force_value, force_range, 
    			  VI_MEASURE_V, measure_range,
                  clamp_max, clamp_min,
                  limit_high, limit_low);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, measure_delay, measure_samples, 
                    measurements, sim_value);
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 0.9 mA && measurements < 1.1 V);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.ForceValues < 10 mA + Precision && info.ForceValues > 10 mA - Precision);
    CHECK(info.ForceRanges < 15 mA + Precision && info.ForceRanges > 15 mA - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.MeasureRanges < 3.9 V + Precision && info.MeasureRanges > 3.9 V - Precision);
    CHECK(info.ClampMinValues < -1 V + Precision && info.ClampMinValues > -1 V - Precision);
    CHECK(info.ClampMaxValues < 1 V + Precision && info.ClampMaxValues > 1 V - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK(glimits_low < 0.5 V + Precision && glimits_low > 0.5 V - Precision);
    CHECK(glimits_high < 1.5 V + Precision && glimits_high > 1.5 V - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceI (pins); 
    FloatM1D gforce_range 			= VI.GetForceIRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampVmax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampVmin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureVRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 10 mA + Precision && gforce_value > 10 mA - Precision);
    CHECK(gforce_range > 15 mA - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 V + Precision && gclamp_min > -1 V - Precision);
    CHECK(gclamp_max < 1 V + Precision && gclamp_max > 1 V - Precision);
}

TEST(ParallelMakeAndBreak) 
{
	if (isDumpDebug())
		printf ("\nParallel make and break test...\n");

    PinML pins("DPIN16_Pin+DPIN32_Pin");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA,
                  15 mA, 5 mA);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    1 msec, 10 usec, 20, measurements, 10.1 mA);                  
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_MAKE_BEFORE_BREAK);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceV (pins); 
    FloatM1D gforce_range 			= VI.GetForceVRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampImax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampImin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    // SPR 142647: The DPIN96 current clamps are programmable at cache, but not implemented in HW:
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);

    // Make a measure:              
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    1 msec, 10 usec, 20, measurements, 10.1 mA);                  
                    
    // Check the DCTEST readback:                
    info 			= DCTEST.GetInfo (pins);
    glimits_low    	= DCTEST.GetLowLimits (pins);
    glimits_high   	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    gforce_value        = VI.GetForceV (pins); 
    gforce_range        = VI.GetForceVRange (pins); 
    gclamp_max          = VI.GetClampImax (pins); 
    gclamp_min          = VI.GetClampImin (pins); 
    gmeasure_range      = VI.GetMeasureIRange (pins); 
    gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    // SPR 142647: The DPIN96 current clamps are programmable at cache, but not implemented in HW:
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(SerialMakeAndBreak) 
{
	if (isDumpDebug())
		printf ("\nSerial make and break test...\n");

    PinML pins("DPIN16_Pin+DPIN32_Pin");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA,
                  15 mA, 5 mA);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    1 msec, 10 usec, 20, measurements, 10.1 mA);                  
                    
    // Check the DCTEST readback:                
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_MAKE_BEFORE_BREAK);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    FloatM1D gforce_value 			= VI.GetForceV (pins); 
    FloatM1D gforce_range 			= VI.GetForceVRange (pins); 
    FloatM1D gclamp_max 			= VI.GetClampImax (pins); 
    FloatM1D gclamp_min 			= VI.GetClampImin (pins); 
    FloatM1D gmeasure_range 		= VI.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    // SPR 142647: The DPIN96 current clamps are programmable at cache, but not implemented in HW:
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);

    // Make a measure:              
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    1 msec, 10 usec, 20, measurements, 10.1 mA);                  
                    
    // Check the DCTEST readback:                
    info 			= DCTEST.GetInfo (pins);
    glimits_low 	= DCTEST.GetLowLimits (pins);
    glimits_high 	= DCTEST.GetHighLimits (pins);

    CHECK(measurements > 9 mA && measurements < 11 mA);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.ForceValues < 1 V + Precision && info.ForceValues > 1 V - Precision);
    CHECK(info.ForceRanges < 4 V + Precision && info.ForceRanges > 4 V - Precision);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.MeasureRanges < 11 mA + Precision && info.MeasureRanges > 11 mA - Precision);
    CHECK(info.ClampMinValues < -1 mA + Precision && info.ClampMinValues > -1 mA - Precision);
    CHECK(info.ClampMaxValues < 1 mA + Precision && info.ClampMaxValues > 1 mA - Precision);
    CHECK(info.SettlingDelay < 1 msec + Precision && info.SettlingDelay > 1 msec - Precision);
    CHECK(info.MeasureDelays < 10 usec + Precision && info.MeasureDelays > 10 usec - Precision);
    CHECK(info.Sequence == VI_BREAK_BEFORE_MAKE);
    CHECK(glimits_low < 5 mA + Precision && glimits_low > 5 mA - Precision);
    CHECK(glimits_high < 15 mA + Precision && glimits_high > 15 mA - Precision);
    
    // Check the VI readback:
    gforce_value        = VI.GetForceV (pins); 
    gforce_range        = VI.GetForceVRange (pins); 
    gclamp_max          = VI.GetClampImax (pins); 
    gclamp_min          = VI.GetClampImin (pins); 
    gmeasure_range      = VI.GetMeasureIRange (pins); 
    gmeasure_samples 	= VI.GetMeasureSamples (pins); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    // SPR 142647: The DPIN96 current clamps are programmable at cache, but not implemented in HW:
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(CFM_Errors_PHX)
{
    if(!isPHX)
        return;

    if (isDumpDebug())
        printf ("\nCFM_Errors PHX test...\n");

    PinML emptyPinML;
    PinML supportedPin("HDVI_Pin");
    PinML unsupportedPin("DPS16_Pin");

    VI_FORCE_TYPE forceType(VI_FORCE_V);
    double forceVal(0.0);
    double forceRange(0.0);
    double clampMaxVal(0.0);
    double clampMinVal(0.0);
    VI_MEASURE_TYPE measType(VI_MEASURE_I);
    double measRange(0.0);
    unsigned samples(1);
    double settlingDelay(0.0);
    VI_CONNECT_SEQUENCE sequence(VI_CONNECT_AND_DISCONNECT);
    FloatM1D result;
    FloatM   simVal(UTL_VOID);

    // Invalid Pins : UTL_VOID
    DCTEST.Measure(UTL_VOID, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, UTL_VOID);

    // Invalid Pins : Empty PinML
    DCTEST.Measure(emptyPinML, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, UTL_VOID);

    // Invalid Pins : unsupported instrument -> property not found
    DCTEST.Measure(unsupportedPin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid Force Type
    DCTEST.Measure(supportedPin, VI_FORCE_R, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid Force Value
    DCTEST.Measure(supportedPin, forceType, DBL_MAX, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid Force Range
    DCTEST.Measure(supportedPin, forceType, forceVal, DBL_MAX, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // TODO : Invalid Clamp Max Value?
    DCTEST.Measure(supportedPin, forceType, forceVal, forceRange, -DBL_MAX, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid Clamp Min Value
    DCTEST.Measure(supportedPin, forceType, forceVal, forceRange, clampMaxVal, DBL_MAX,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid Measure Type
    DCTEST.Measure(supportedPin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            VI_MEASURE_UNDEFINED, measRange, samples, settlingDelay, sequence, result, simVal);

    // Invalid Measure Range
    DCTEST.Measure(supportedPin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, DBL_MAX, samples, settlingDelay, sequence, result, simVal);

    // Invalid Samples
    DCTEST.Measure(supportedPin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, 0, settlingDelay, sequence, result, simVal);

    // Invalid Connect Sequence
    DCTEST.Measure(supportedPin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, VI_NO_BREAK, result, simVal);

    // Invalid result
    DCTEST.Measure(supportedPin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, UTL_VOID, simVal);

    // Invalid context: Not supported in a bus sequence
    SEQ.DeleteAll();
    SEQ.BeginRecording("DCTEST_CFM_Seq_NegTest");
    {
        DCTEST.Measure(unsupportedPin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
                       measType, measRange, samples, settlingDelay, sequence, result, simVal);
    }
    SEQ.EndRecording();
    SEQ.DeleteAll();

    // Cause all existing setups to be purged
    //UTL_DCTEST_SETUP_MANAGER::GetInstance()->ClearSetups();
    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DCTEST_NAME)->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    // expect 3 errors to be reported (one from each of the next 3 Get's) that no setup was found
    DCTESTInfoStruct info 	= DCTEST.GetInfo (supportedPin);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (supportedPin);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (supportedPin);

    // Confirm that a valid CFM operation does not cause a setup to be created nor an error to be reported
    Sites saved_sites = ActiveSites;
    RunTime.SetActiveSites (SITE_2);
    DCTEST.Measure(supportedPin, forceType, forceVal, forceRange, clampMaxVal, clampMinVal,
            measType, measRange, samples, settlingDelay, sequence, result, simVal);
    CHECK_EQUAL(0.0, result);

    // expect an error to be reported that no setup was found
    info = DCTEST.GetInfo (supportedPin);
    RunTime.SetActiveSites (saved_sites);
}

TEST(CFM_Errors_DMD)
{
    if(isPHX)
        return;

    if (isDumpDebug())
        printf ("\nCFM_Errors DMD test...\n");

    PinML supportedPin("HDVI_Pin");
    double forceVal(0.0);
    double forceRange(0.0);
    double clampMaxVal(0.0);
    double clampMinVal(0.0);
    double measRange(0.0);
    unsigned samples(1);
    double settlingDelay(0.0);
    VI_CONNECT_SEQUENCE sequence(VI_CONNECT_AND_DISCONNECT);
    FloatM1D result;
    FloatM   simVal(UTL_VOID);

    // Invalid tester Type
    DCTEST.Measure(supportedPin, VI_FORCE_V, forceVal, forceRange, clampMaxVal, clampMinVal,
            VI_MEASURE_I, measRange, samples, settlingDelay, sequence, result, simVal);
}
