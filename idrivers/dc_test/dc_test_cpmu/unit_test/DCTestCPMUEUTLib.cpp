////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009, Todor Petrov
// EUT for the DCTEST physical driver for instruments that support CPMU
////////////////////////////////////////////////////////////////////////////////

#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>

namespace {
  const double Precision = .0001;

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("DCTEST_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
}

TEST(CPMUEvent)
{
	// This event is required by the CPMU_X driver to determine the
    // OVI resources it can use.
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (
    	UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
}

TEST(Errors) 
{
	DumpDebug0("Errors");

    PinML pins("all_pins");

    // Enable extended validation:
    int ht = UTL_RESOURCE_MANAGER::instance()->
    	GetHardwareType("AWGHSB");
    UTL_AddValidationTypes ("pinAWG1A", &ht, 1);  

    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dc_test")->
    	GetPropertyManager()->SetExtendedValidation(true);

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


	// Setup not found:
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
    DCTESTInfoStruct info 	= DCTEST.GetInfo (pins);
    FloatM1D glimits_low 	= DCTEST.GetLowLimits (pins);
    FloatM1D glimits_high 	= DCTEST.GetHighLimits (pins);
    
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);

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

    // Force mode must be the constant:
    PinML pins1("pinDIG1A");
    PinML pins2("pinDIG2A");
    measurements.Resize(2);
	DCTEST.Setup (pins1, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
	DCTEST.Setup (pins2, VI_FORCE_I, 10 mA, 15 mA, 
    			  VI_MEASURE_V, 3.9 V,
                  1 V, -1 V,
                  1.5 V, 0.5 V);
    DCTEST.Measure (pins1+pins2, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
                        
    // Measure type must be constant:
	DCTEST.Setup (pins1, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
	DCTEST.Setup (pins2, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA,
                  15 mA, 5 mA);
    DCTEST.Measure (pins1+pins2, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  

	// Data and pin size mismatch:
    DCTEST.Measure (pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  

	// No connect sequencing allowed:
    DCTEST.Measure (pins1, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_MAKE_BEFORE_BREAK, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
    DCTEST.Measure (pins1, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_BREAK_BEFORE_MAKE, 
                    1 msec, 10 usec, 20, measurements, 1.01 V);                  
}


TEST(OptionalSimulationValue) 
{
	DumpDebug0("OptionalSimulationValue");

    PinML pins("all_pins");
    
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
	DumpDebug0("OptionalLimits");

    PinML pins("all_pins");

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


TEST(OptionalMeasureDelays) 
{
	DumpDebug0("OptionalMeasureDelays");

    PinML pins("all_pins");
    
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
    CPMU.GetConstraints (pins, CPMU_CONSTR_MEASURE_DELAY, cmax, cmin);

	// Get the measure delays:
    FloatM1D gdelays = CPMU.GetMeasureDelay(pins);

	// All must be equal to the minimum constrains:
    CHECK(info.MeasureDelays == cmin);
    CHECK(info.MeasureDelays == gdelays);
}


TEST(ScalarFVMVSinglePin) 
{
	DumpDebug0("ScalarFVMVSinglePin");

    PinM pin("pinAWG1A");
    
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
    FloatM gforce_value 		= CPMU.GetForceV (pin); 
    FloatM gforce_range 		= CPMU.GetForceVRange (pin); 
    FloatM gclamp_max 			= CPMU.GetClampImax (pin); 
    FloatM gclamp_min 			= CPMU.GetClampImin (pin); 
    FloatM gmeasure_range 		= CPMU.GetMeasureVRange (pin); 
    UnsignedM gmeasure_samples 	= CPMU.GetMeasureSamples (pin); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);

    PinM pinovi("pinOVI");

    gforce_value         = VI.GetForceV (pinovi); 
    gforce_range         = VI.GetForceVRange (pinovi); 
    gclamp_max           = VI.GetClampImax (pinovi); 
    gclamp_min           = VI.GetClampImin (pinovi); 
    gmeasure_range       = VI.GetMeasureVRange (pinovi); 
    gmeasure_samples  	 = VI.GetMeasureSamples (pinovi); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(ScalarFVMV) 
{
	DumpDebug0("ScalarFVMV");

    PinML pins("all_pins");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_V, 3.9 V,
                  1 mA, -1 mA,
                  1.5 V, 0.5 V);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY,VI_NO_BREAK, 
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
    
    // Check the CPMU readback:
    FloatM1D gforce_value_ar 			= CPMU.GetForceV (pins); 
    FloatM1D gforce_range_ar 			= CPMU.GetForceVRange (pins); 
    FloatM1D gclamp_max_ar 				= CPMU.GetClampImax (pins); 
    FloatM1D gclamp_min_ar 				= CPMU.GetClampImin (pins); 
    FloatM1D gmeasure_range_ar 			= CPMU.GetMeasureVRange (pins); 
    UnsignedM1D gmeasure_samples_ar 	= CPMU.GetMeasureSamples (pins); 
    
    CHECK(gforce_value_ar < 1 V + Precision && gforce_value_ar > 1 V - Precision);
    CHECK(gforce_range_ar > 4 V - Precision);
    CHECK(gmeasure_range_ar > 3.9 V - Precision);
    CHECK(gclamp_min_ar < -1 mA + Precision && gclamp_min_ar > -1 mA - Precision);
    CHECK(gclamp_max_ar < 1 mA + Precision && gclamp_max_ar > 1 mA - Precision);
    
    // Check the VI readback:
    PinM pinovi("pinOVI");
    FloatM gforce_value 		= VI.GetForceV (pinovi); 
    FloatM gforce_range 		= VI.GetForceVRange (pinovi); 
    FloatM gclamp_max 			= VI.GetClampImax (pinovi); 
    FloatM gclamp_min 			= VI.GetClampImin (pinovi); 
    FloatM gmeasure_range 		= VI.GetMeasureVRange (pinovi); 
    UnsignedM gmeasure_samples 	= VI.GetMeasureSamples (pinovi); 
    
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
	DumpDebug0("ArrayFVMV");

    PinML    	pins			("all_pins");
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
    
    // Check the CPMU readback:
    FloatM1D gforce_value_ar 			= CPMU.GetForceV (pins); 
    FloatM1D gforce_range_ar 			= CPMU.GetForceVRange (pins); 
    FloatM1D gclamp_max_ar 				= CPMU.GetClampImax (pins); 
    FloatM1D gclamp_min_ar 				= CPMU.GetClampImin (pins); 
    FloatM1D gmeasure_range_ar 			= CPMU.GetMeasureVRange (pins); 
    UnsignedM1D gmeasure_samples_ar 	= CPMU.GetMeasureSamples (pins); 
    
    CHECK(gforce_value_ar < 1 V + Precision && gforce_value_ar > 1 V - Precision);
    CHECK(gforce_range_ar > 4 V - Precision);
    CHECK(gmeasure_range_ar > 3.9 V - Precision);
    CHECK(gclamp_min_ar < -1 mA + Precision && gclamp_min_ar > -1 mA - Precision);
    CHECK(gclamp_max_ar < 1 mA + Precision && gclamp_max_ar > 1 mA - Precision);
    
    // Check the VI readback:
    PinM pinovi("pinOVI");
    FloatM gforce_value 		= VI.GetForceV (pinovi); 
    FloatM gforce_range 		= VI.GetForceVRange (pinovi); 
    FloatM gclamp_max 			= VI.GetClampImax (pinovi); 
    FloatM gclamp_min 			= VI.GetClampImin (pinovi); 
    FloatM gmeasure_range 		= VI.GetMeasureVRange (pinovi); 
    UnsignedM gmeasure_samples 	= VI.GetMeasureSamples (pinovi); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(ScalarFIMI) 
{
	DumpDebug0("ScalarFIMI");

    PinML pins("all_pins");
    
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
    
    // Check the CPMU readback:
    FloatM1D gforce_value_ar 			= CPMU.GetForceI (pins); 
    FloatM1D gforce_range_ar 			= CPMU.GetForceIRange (pins); 
    FloatM1D gclamp_max_ar 				= CPMU.GetClampVmax (pins); 
    FloatM1D gclamp_min_ar 				= CPMU.GetClampVmin (pins); 
    FloatM1D gmeasure_range_ar 			= CPMU.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples_ar 	= CPMU.GetMeasureSamples (pins); 
    
    CHECK(gforce_value_ar < 10 mA + Precision && gforce_value_ar > 10 mA - Precision);
    CHECK(gforce_range_ar > 15 mA - Precision);
    CHECK(gmeasure_range_ar > 11 mA - Precision);
    CHECK(gclamp_min_ar < -1 V + Precision && gclamp_min_ar > -1 V - Precision);
    CHECK(gclamp_max_ar < 1 V + Precision && gclamp_max_ar > 1 V - Precision);

    // Check the VI readback:
    PinM pinovi("pinOVI");
    FloatM gforce_value 		= VI.GetForceI (pinovi); 
    FloatM gforce_range 		= VI.GetForceIRange (pinovi); 
    FloatM gclamp_max 			= VI.GetClampVmax (pinovi); 
    FloatM gclamp_min 			= VI.GetClampVmin (pinovi); 
    FloatM gmeasure_range 		= VI.GetMeasureIRange (pinovi); 
    UnsignedM gmeasure_samples 	= VI.GetMeasureSamples (pinovi); 
    
    CHECK(gforce_value < 10 mA + Precision && gforce_value > 10 mA - Precision);
    CHECK(gforce_range > 15 mA - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    CHECK(gclamp_min < -1 V + Precision && gclamp_min > -1 V - Precision);
    CHECK(gclamp_max < 1 V + Precision && gclamp_max > 1 V - Precision);
}

TEST(ScalarFVMI) 
{
	DumpDebug0("ScalarFVMI");

    PinML pins("all_pins");
    
    // Make a setup:
	DCTEST.Setup (pins, VI_FORCE_V, 1 V, 4 V, 
    			  VI_MEASURE_I, 11 mA,
                  1 mA, -1 mA,
                  15 mA, 5 mA);
                  
    // Make a measure:              
	FloatM1D measurements;
    DCTEST.Measure (pins, MEASURE_SERIAL,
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
    PinM pinovi("pinOVI");
    FloatM gforce_value 		= VI.GetForceV (pinovi); 
    FloatM gforce_range         = VI.GetForceVRange (pinovi); 
    FloatM gclamp_max           = VI.GetClampImax (pinovi); 
    FloatM gclamp_min           = VI.GetClampImin (pinovi); 
    FloatM gmeasure_range       = VI.GetMeasureIRange (pinovi); 
    UnsignedM gmeasure_samples 	= VI.GetMeasureSamples (pinovi); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);

    // Check the CPMU readback:
    FloatM1D gforce_value_ar 		= CPMU.GetForceV (pins); 
    FloatM1D gforce_range_ar 		= CPMU.GetForceVRange (pins); 
    FloatM1D gclamp_max_ar 			= CPMU.GetClampImax (pins); 
    FloatM1D gclamp_min_ar 			= CPMU.GetClampImin (pins); 
    FloatM1D gmeasure_range_ar 		= CPMU.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples_ar = CPMU.GetMeasureSamples (pins); 
    
    CHECK(gforce_value_ar < 1 V + Precision && gforce_value_ar > 1 V - Precision);
    CHECK(gforce_range_ar > 4 V - Precision);
    CHECK(gmeasure_range_ar > 11 mA - Precision);
    CHECK(gclamp_min_ar < -1 mA + Precision && gclamp_min_ar > -1 mA - Precision);
    CHECK(gclamp_max_ar < 1 mA + Precision && gclamp_max_ar > 1 mA - Precision);
}


TEST(ArrayFIMI) 
{
	DumpDebug0("ArrayFIMI");

    PinML    	pins			("all_pins");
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
    DCTEST.Measure (pins, MEASURE_SERIAL,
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
    
    // Check the CPMU readback:
    FloatM1D gforce_value_ar 		= CPMU.GetForceI (pins); 
    FloatM1D gforce_range_ar 		= CPMU.GetForceIRange (pins); 
    FloatM1D gclamp_max_ar 			= CPMU.GetClampVmax (pins); 
    FloatM1D gclamp_min_ar 			= CPMU.GetClampVmin (pins); 
    FloatM1D gmeasure_range_ar 		= CPMU.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples_ar = CPMU.GetMeasureSamples (pins); 
    
    CHECK(gforce_value_ar < 10 mA + Precision && gforce_value_ar > 10 mA - Precision);
    CHECK(gforce_range_ar > 15 mA - Precision);
    CHECK(gmeasure_range_ar > 11 mA - Precision);
    CHECK(gclamp_min_ar < -1 V + Precision && gclamp_min_ar > -1 V - Precision);
    CHECK(gclamp_max_ar < 1 V + Precision && gclamp_max_ar > 1 V - Precision);

    // Check the VI readback:
    PinM pinovi("pinOVI");
    FloatM gforce_value           = VI.GetForceI (pinovi); 
    FloatM gforce_range           = VI.GetForceIRange (pinovi); 
    FloatM gclamp_max             = VI.GetClampVmax (pinovi); 
    FloatM gclamp_min             = VI.GetClampVmin (pinovi); 
    FloatM gmeasure_range         = VI.GetMeasureIRange (pinovi); 
    UnsignedM gmeasure_samples    = VI.GetMeasureSamples (pinovi); 
    
    CHECK(gforce_value < 10 mA + Precision && gforce_value > 10 mA - Precision);
    CHECK(gforce_range > 15 mA - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    CHECK(gclamp_min < -1 V + Precision && gclamp_min > -1 V - Precision);
    CHECK(gclamp_max < 1 V + Precision && gclamp_max > 1 V - Precision);
}


TEST(ArrayFVMI) 
{
	DumpDebug0("ArrayFVMI");

    PinML    	pins			("all_pins");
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
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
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
    
    // Check the CPMU readback:
    FloatM1D gforce_value_ar 		= CPMU.GetForceV (pins); 
    FloatM1D gforce_range_ar 		= CPMU.GetForceVRange (pins); 
    FloatM1D gclamp_max_ar 			= CPMU.GetClampImax (pins); 
    FloatM1D gclamp_min_ar 			= CPMU.GetClampImin (pins); 
    FloatM1D gmeasure_range_ar 		= CPMU.GetMeasureIRange (pins); 
    UnsignedM1D gmeasure_samples_ar = CPMU.GetMeasureSamples (pins); 
    
    CHECK(gforce_value_ar < 1 V + Precision && gforce_value_ar > 1 V - Precision);
    CHECK(gforce_range_ar > 4 V - Precision);
    CHECK(gmeasure_range_ar > 11 mA - Precision);
    CHECK(gclamp_min_ar < -1 mA + Precision && gclamp_min_ar > -1 mA - Precision);
    CHECK(gclamp_max_ar < 1 mA + Precision && gclamp_max_ar > 1 mA - Precision);

    // Check the VI readback:
    PinM pinovi("pinOVI");
    FloatM gforce_value           = VI.GetForceV (pinovi); 
    FloatM gforce_range           = VI.GetForceVRange (pinovi); 
    FloatM gclamp_max             = VI.GetClampImax (pinovi); 
    FloatM gclamp_min             = VI.GetClampImin (pinovi); 
    FloatM gmeasure_range         = VI.GetMeasureIRange (pinovi); 
    UnsignedM gmeasure_samples 	  = VI.GetMeasureSamples (pinovi); 
    
    CHECK(gforce_value < 1 V + Precision && gforce_value > 1 V - Precision);
    CHECK(gforce_range > 4 V - Precision);
    CHECK(gmeasure_range > 11 mA - Precision);
    CHECK(gclamp_min < -1 mA + Precision && gclamp_min > -1 mA - Precision);
    CHECK(gclamp_max < 1 mA + Precision && gclamp_max > 1 mA - Precision);
}

TEST(ScalarFIMV) 
{
	DumpDebug0("ScalarFIMV");

    PinML pins("all_pins");
    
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
    
    // Check the CPMU readback:
    FloatM1D gforce_value_ar 		= CPMU.GetForceI (pins); 
    FloatM1D gforce_range_ar 		= CPMU.GetForceIRange (pins); 
    FloatM1D gclamp_max_ar 			= CPMU.GetClampVmax (pins); 
    FloatM1D gclamp_min_ar 			= CPMU.GetClampVmin (pins); 
    FloatM1D gmeasure_range_ar 		= CPMU.GetMeasureVRange (pins); 
    UnsignedM1D gmeasure_samples_ar = CPMU.GetMeasureSamples (pins); 
    
    CHECK(gforce_value_ar < 10 mA + Precision && gforce_value_ar > 10 mA - Precision);
    CHECK(gforce_range_ar > 15 mA - Precision);
    CHECK(gmeasure_range_ar > 3.9 V - Precision);
    CHECK(gclamp_min_ar < -1 V + Precision && gclamp_min_ar > -1 V - Precision);
    CHECK(gclamp_max_ar < 1 V + Precision && gclamp_max_ar > 1 V - Precision);

    // Check the VI readback:
    PinM pinovi("pinOVI");
    FloatM gforce_value           = VI.GetForceI (pinovi); 
    FloatM gforce_range           = VI.GetForceIRange (pinovi); 
    FloatM gclamp_max             = VI.GetClampVmax (pinovi); 
    FloatM gclamp_min             = VI.GetClampVmin (pinovi); 
    FloatM gmeasure_range         = VI.GetMeasureVRange (pinovi); 
    UnsignedM gmeasure_samples 	  = VI.GetMeasureSamples (pinovi); 
    
    CHECK(gforce_value < 10 mA + Precision && gforce_value > 10 mA - Precision);
    CHECK(gforce_range > 15 mA - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 V + Precision && gclamp_min > -1 V - Precision);
    CHECK(gclamp_max < 1 V + Precision && gclamp_max > 1 V - Precision);
}

TEST(ArrayFIMV) 
{
	DumpDebug0("ArrayFIMV");

    PinML    	pins			("all_pins");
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
    DCTEST.Measure (pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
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
    
    // Check the CPMU readback:
    FloatM1D gforce_value_ar 		= CPMU.GetForceI (pins); 
    FloatM1D gforce_range_ar 		= CPMU.GetForceIRange (pins); 
    FloatM1D gclamp_max_ar 			= CPMU.GetClampVmax (pins); 
    FloatM1D gclamp_min_ar 			= CPMU.GetClampVmin (pins); 
    FloatM1D gmeasure_range_ar 		= CPMU.GetMeasureVRange (pins); 
    UnsignedM1D gmeasure_samples_ar = CPMU.GetMeasureSamples (pins); 
    
    CHECK(gforce_value_ar < 10 mA + Precision && gforce_value_ar > 10 mA - Precision);
    CHECK(gforce_range_ar > 15 mA - Precision);
    CHECK(gmeasure_range_ar > 3.9 V - Precision);
    CHECK(gclamp_min_ar < -1 V + Precision && gclamp_min_ar > -1 V - Precision);
    CHECK(gclamp_max_ar < 1 V + Precision && gclamp_max_ar > 1 V - Precision);

    // Check the VI readback:
    PinM pinovi("pinOVI");
    FloatM gforce_value           = VI.GetForceI (pinovi); 
    FloatM gforce_range           = VI.GetForceIRange (pinovi); 
    FloatM gclamp_max             = VI.GetClampVmax (pinovi); 
    FloatM gclamp_min             = VI.GetClampVmin (pinovi); 
    FloatM gmeasure_range         = VI.GetMeasureVRange (pinovi); 
    UnsignedM gmeasure_samples    = VI.GetMeasureSamples (pinovi); 
    
    CHECK(gforce_value < 10 mA + Precision && gforce_value > 10 mA - Precision);
    CHECK(gforce_range > 15 mA - Precision);
    CHECK(gmeasure_range > 3.9 V - Precision);
    CHECK(gclamp_min < -1 V + Precision && gclamp_min > -1 V - Precision);
    CHECK(gclamp_max < 1 V + Precision && gclamp_max > 1 V - Precision);
}
