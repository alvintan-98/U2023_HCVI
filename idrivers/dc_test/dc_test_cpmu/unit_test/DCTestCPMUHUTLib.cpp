////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2009, Todor Petrov
// HUT for the DCTEST physical driver for instruments that support CPMU
// This test uses the loopback loadboard where dighsb 1 and 2 are connected to
// awghsb 3 and 4.
////////////////////////////////////////////////////////////////////////////////

#include <Unison.h> 
#include <unit_test/LtxUtso.h>

#include <cstdio>

const double Marg 			= 0.3;			//	155665 : now 30% (initially 15% then 20% : 148217)
const double UpperMargin 	= 1 + Marg;
const double LowerMargin 	= 1 - Marg;
const double Precision 		= 1e-7;

// This is the input resistance of the digitizer assuming all ranges are
// disconnected upon initialization. 
// It's a 3db pad with 294 Ohm || (294 Ohm + 17 Ohm) 
const double DIGRin = 151.13;

// This is the output resistance of the AWG:
const double AWGRout = 50;

#define		Test_FVMI_SRCA 
#define		Test_FVMI_SRCB 
#define		Test_FVMV_SRCA 
#define		Test_FVMV_SRCB
#define		Test_FIMV_SRCA 
#define		Test_FIMV_SRCB 
#define		Test_FVMI_SRCA_Clamps 
#define		Test_FIMV_SRCB_Clamps
#define		Test_FIMI_SRCA 
#define		Test_FIMI_SRCB 
#define		Test_FVMI_MSRA 
#define		Test_FVMI_MSRB
#define		Test_FVMV_MSRA
#define		Test_FVMV_MSRB
#define		Test_FIMV_MSRA
#define		Test_FIMV_MSRB
#define		Test_FIMI_MSRA
#define		Test_FIMI_MSRB
#define		Test_FVMI_MSRA_Clamps
#define		Test_FIMV_MSRB_Clamps

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1555, 0, 100))); // SQA_xUT
}

#ifdef	Test_FVMI_SRCA 
TEST(FVMI_SRCA) 
{
	printf ("\nFVMI SRCA test...\n");

    PinML 	test_pins("srca_pins");
    PinML 	load_pins("msra_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	frc_values.SetValue (i, vdrop * (i+1));  
    	exp_values.SetValue (i, vdrop * (i+1) / DIGRin);  
    }    

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);
    	
	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, 5.04 usec, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, 5.04 usec, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMI_SRCB 
TEST(FVMI_SRCB) 
{
	printf ("\nFVMI SRCB test...\n");

    PinML 	test_pins("srcb_pins");
    PinML 	load_pins("msrb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	frc_values.SetValue (i, vdrop * (i+1));  
    	exp_values.SetValue (i, vdrop * (i+1) / DIGRin);  
    }    

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMV_SRCA 
TEST(FVMV_SRCA) 
{
	printf ("\nFVMV SRCA test...\n");

    PinML 	test_pins("srca_pins");
    PinML 	load_pins("msra_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1));  

	FloatM1D tolerance(MATH.Abs(frc_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, frc_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  frc_values * UpperMargin, frc_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, 5.04 usec, 10, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  frc_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), frc_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, 5.04 usec, 10, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(frc_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMV_SRCB 
TEST(FVMV_SRCB) 
{
	printf ("\nFVMV SRCB test...\n");

    PinML 	test_pins("srcb_pins");
    PinML 	load_pins("msrb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1));  

	FloatM1D tolerance(MATH.Abs(frc_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, frc_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  frc_values * UpperMargin, frc_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(measurements, frc_values, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  frc_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), frc_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(measurements, frc_values, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(frc_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FIMV_SRCA 
TEST(FIMV_SRCA) 
{
	printf ("\nFIMV SRCA test...\n");

    PinML 	test_pins("srca_pins");
    PinML 	load_pins("msra_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	exp_values.SetValue (i, vdrop * (i+1));  
    	frc_values.SetValue (i, vdrop * (i+1) / DIGRin);  
    }    

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, exp_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FIMV_SRCB 
TEST(FIMV_SRCB) 
{
	printf ("\nFIMV SRCB test...\n");

    PinML 	test_pins("srcb_pins");
    PinML 	load_pins("msrb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	exp_values.SetValue (i, vdrop * (i+1));  
    	frc_values.SetValue (i, vdrop * (i+1) / DIGRin);  
    }    

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, exp_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMI_SRCA_Clamps 
TEST(FVMI_SRCA_Clamps) 
{
	printf ("\nFVMI SRCA clamps test...\n");

    PinML 	test_pins("srca_pins");
    PinML 	load_pins("msra_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1));  
    exp_values[SITE_1] =  2 mA;  
    exp_values[SITE_2] = -2 mA;  

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);
    	
	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 2 mA), FloatM1D(num_pins, -2 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, 5.04 usec, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);
}
#endif

#ifdef	Test_FIMV_SRCB_Clamps 
TEST(FIMV_SRCB_Clamps) 
{
	printf ("\nFIMV SRCB clamps test...\n");

    PinML 	test_pins("srcb_pins");
    PinML 	load_pins("msrb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1) / DIGRin);  
	exp_values[SITE_1] =  3 V;
	exp_values[SITE_2] = -3 V;

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, exp_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
}
#endif

#ifdef	Test_FIMI_SRCA 
TEST(FIMI_SRCA) 
{
	printf ("\nFIMI SRCA test...\n");

    PinML 	test_pins("srca_pins");
    PinML 	load_pins("msra_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1) / DIGRin);  

	FloatM1D tolerance(MATH.Abs(frc_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, frc_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  frc_values * UpperMargin, frc_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  frc_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), frc_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(frc_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FIMI_SRCB 
TEST(FIMI_SRCB) 
{
	printf ("\nFIMI SRCB test...\n");

    PinML 	test_pins("srcb_pins");
    PinML 	load_pins("msrb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);

	// Load the force and expected values:
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1) / DIGRin);  

	FloatM1D tolerance(MATH.Abs(frc_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, frc_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  frc_values * UpperMargin, frc_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  frc_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), frc_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(frc_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMI_MSRA 
TEST(FVMI_MSRA) 
{
	printf ("\nFVMI MSRA test...\n");

    PinML 	test_pins("msra_pins");
    PinML 	load_pins("srca_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	frc_values.SetValue (i, vdrop * (i+1));  
    	exp_values.SetValue (i, vdrop * (i+1) / AWGRout);  
    }    

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMI_MSRB 
TEST(FVMI_MSRB) 
{
	printf ("\nFVMI MSRB test...\n");

    PinML 	test_pins("msrb_pins");
    PinML 	load_pins("srcb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	frc_values.SetValue (i, vdrop * (i+1));  
    	exp_values.SetValue (i, vdrop * (i+1) / AWGRout);  
    }    

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMV_MSRA 
TEST(FVMV_MSRA) 
{
	printf ("\nFVMV MSRA test...\n");

    PinML 	test_pins("msra_pins");
    PinML 	load_pins("srca_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1));  

	FloatM1D tolerance(MATH.Abs(frc_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, frc_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  frc_values * UpperMargin, frc_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  frc_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), frc_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(frc_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMV_MSRB 
TEST(FVMV_MSRB) 
{
	printf ("\nFVMV MSRB test...\n");

    PinML 	test_pins("msrb_pins");
    PinML 	load_pins("srcb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1));  

	FloatM1D tolerance(MATH.Abs(frc_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, frc_values * UpperMargin,
                  FloatM1D(num_pins, 32 mA), FloatM1D(num_pins, -32 mA), 
                  frc_values * UpperMargin, frc_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  frc_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), frc_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(frc_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-32 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(32 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FIMV_MSRA 
TEST(FIMV_MSRA) 
{
	printf ("\nFIMV MSRA test...\n");

    PinML 	test_pins("msra_pins");
    PinML 	load_pins("srca_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	exp_values.SetValue (i, vdrop * (i+1));  
    	frc_values.SetValue (i, vdrop * (i+1) / AWGRout);  
    }    

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, exp_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FIMV_MSRB 
TEST(FIMV_MSRB) 
{
	printf ("\nFIMV MSRB test...\n");

    PinML 	test_pins("msrb_pins");
    PinML 	load_pins("srcb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    {
    	exp_values.SetValue (i, vdrop * (i+1));  
    	frc_values.SetValue (i, vdrop * (i+1) / AWGRout);  
    }    

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, exp_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FIMI_MSRA 
TEST(FIMI_MSRA) 
{
	printf ("\nFIMI MSRA test...\n");

    PinML 	test_pins("msra_pins");
    PinML 	load_pins("srca_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1) / AWGRout);  

	FloatM1D tolerance(MATH.Abs(frc_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, frc_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  frc_values * UpperMargin, frc_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  frc_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), frc_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(frc_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FIMI_MSRB 
TEST(FIMI_MSRB) 
{
	printf ("\nFIMI MSRB test...\n");

    PinML 	test_pins("msrb_pins");
    PinML 	load_pins("srcb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1) / AWGRout);  

	FloatM1D tolerance(MATH.Abs(frc_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, frc_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  frc_values * UpperMargin, frc_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  frc_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), frc_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, frc_values);                  
	
    measurements.Print();
    CHECK_CLOSE(frc_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(frc_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FVMI_MSRA_Clamps 
TEST(FVMI_MSRA_Clamps) 
{
	printf ("\nFVMI MSRA clamps test...\n");

    PinML 	test_pins("msra_pins");
    PinML 	load_pins("srca_pins");
    int 	num_pins = test_pins.GetNumPins();
    
    // Setup the load:
    DSP.Connect (load_pins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetOffsetMode (load_pins, DSP_OFFSET_GROUND);
    DSP.SetStaticDCOutput (load_pins, 0 V);

	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1));  
    exp_values[SITE_1] =  5 mA;  
    exp_values[SITE_2] = -5 mA;  

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_V, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_I, exp_values * UpperMargin,
                  FloatM1D(num_pins, 5 mA), FloatM1D(num_pins, -5 mA), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

	// Disconnect the load
    DSP.Disconnect (load_pins, DSP_TO_DUT);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_I);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-5 mA, info.ClampMinValues, Precision);
    CHECK_CLOSE(5 mA, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif

#ifdef	Test_FIMV_MSRB_Clamps 
TEST(FIMV_MSRB_Clamps) 
{
	printf ("\nFIMV MSRB clamps test...\n");

    PinML 	test_pins("msrb_pins");
    PinML 	load_pins("srcb_pins");
    int 	num_pins = test_pins.GetNumPins();
    
	// Load the force and expected values:
    FloatM1D exp_values (num_pins);
    FloatM1D frc_values (num_pins);
    FloatM	 vdrop;
    vdrop[SITE_1] =  0.5 V;
    vdrop[SITE_2] = -0.5 V;
    for (int i = 0; i < num_pins; i++)
    	frc_values.SetValue (i, vdrop * (i+1) / AWGRout);  
    exp_values[SITE_1] =  3 V;
    exp_values[SITE_2] = -3 V;  

	FloatM1D tolerance(MATH.Abs(exp_values) * Marg);

	DCTEST.Setup (test_pins, VI_FORCE_I, 
    			  frc_values, UTL_VOID, 
    			  VI_MEASURE_V, exp_values * UpperMargin,
                  FloatM1D(num_pins, 3 V), FloatM1D(num_pins, -3 V), 
                  exp_values * UpperMargin, exp_values * LowerMargin);

	// Test parallel: 
	FloatM1D measurements;
    DCTEST.Measure (test_pins, MEASURE_PARALLEL,
    				OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);
    CHECK_CLOSE(DCTEST.GetLowLimits(test_pins),  exp_values * LowerMargin, Precision);
    CHECK_CLOSE(DCTEST.GetHighLimits(test_pins), exp_values * UpperMargin, Precision);

	// Test serial: 
    DCTEST.Measure (test_pins, MEASURE_SERIAL,
    				OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    2 msec, UTL_VOID, 1, measurements, exp_values);                  
	
    measurements.Print();
    CHECK_CLOSE(exp_values, measurements, tolerance);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (test_pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_I);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(frc_values, info.ForceValues, Precision);
    CHECK_CLOSE(frc_values, info.ForceRanges, Precision);
    CHECK_CLOSE(exp_values * UpperMargin, info.MeasureRanges, Precision);
    CHECK_CLOSE(-3 V, info.ClampMinValues, Precision);
    CHECK_CLOSE( 3 V, info.ClampMaxValues, Precision);
    CHECK_CLOSE(2 msec, info.SettlingDelay, Precision);
    CHECK(info.MeasureDelays >= 0);
}
#endif


