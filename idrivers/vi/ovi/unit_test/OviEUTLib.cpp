


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestOviLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// This unit tests all the functionality of the ovi drivers.
// Requires a tester with at least 2 ovi boards, in order to pass.
// The TestOvi.uno file must be adjusted to match the ovi boards in the particular tester.
// 

// 2010-01-30 klevis 
// 2008-02-02 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDESconn
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>



//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------
#define VOLTAGE_EPSILON 0.5 // uncalibrated - 
#define TRACE_MODE 0
#define DEBUG_FLAG 0
#define OVI_VCLAMP_SEPARATION	(16 * 0.04)
#define OVI_MAX_SAMPLES  		4096
#define SAMPLE_PERIOD_RESOLUTION    0.00000012  // 120 nSec
#define SAMPLE_PERIOD_MINIMUM   (SAMPLE_PERIOD_RESOLUTION * 42)       // 5.04 uSec
#define SAMPLE_PERIOD_MAXIMUM   (SAMPLE_PERIOD_RESOLUTION * 65535)    // 7.8642 mSec



#define OVI_INIT_ICLAMP_MAX   	0.00005	
#define OVI_INIT_ICLAMP_MIN   	-0.00005	
#define OVI_INIT_VCLAMP_MAX   	16
#define OVI_INIT_VCLAMP_MIN   	-16
#define OVI_INIT_VRANGE  		    16.0	
#define OVI_INIT_IRANGE  		    0.0005	
#define OVI_MIN_VOLTAGE  		-16.0
#define OVI_MAX_VOLTAGE   	 16.0
#define OVI_MIN_CURRENT  	  -1.0	
#define OVI_MAX_CURRENT   	 1.0		
const double Precision = .0001;


//-----------------------------------------------------------------------------
// Support
//-----------------------------------------------------------------------------
namespace {
// Filling an M1D with a checker pattern:
#define CHECKER_FILL_M1D(var,dim,val1,val2)	 							\
{																		\
	var.Resize(dim, SV_CONTENT_LOSE);									\
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)	\
    	for (int i = 0; i < dim; i++)									\
        	var[*siter][i] = (((*siter & 1) && !(i & 1)) ||				\
            				  (!(*siter & 1) && (i & 1))) ? val1: val2;	\
}																		\

// Filling an M1D with a column pattern:
#define COL_FILL_M1D(var,dim,val1,val2)	 								\
{																		\
	var.Resize(dim, SV_CONTENT_LOSE);									\
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)	\
    	for (int i = 0; i < dim; i++)									\
        	var[*siter][i] = (i & 1) ? val2: val1;						\
}																		\
            
// Filling an M1D with a row pattern:
#define ROW_FILL_M1D(var,dim,val1,val2)	 								\
{																		\
	var.Resize(dim, SV_CONTENT_LOSE);									\
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)	\
    	for (int i = 0; i < dim; i++)									\
        	var[*siter][i] = (*siter & 1) ? val1: val2;					\
}																		\

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("OVI_DEBUG");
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

//viPropertyManager->SetSimulation(false);
//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
TEST(ValidPins)
{

    PinML oviPin3   = "oviPin3";     // channel 3 of first two boards in system  
    PinML oviPin4   = "oviPin4";     // channel 4 of first two boards in system    
    PinML oviPin5   = "oviPin5";     // channel 5 of first two boards in system     
    PinML oviPin6   = "oviPin6";     // channel 6 of first two boards in system      
    PinML oviPin7   = "oviPin7";     // channel 7 of first two boards in system                
    PinML oviPin8   = "oviPin8";     // channel 8 of first two boards in system    
    PinML oviPin1   = "oviPin1";     // channel 1 of first two boards in system  
    PinML oviPin2   = "oviPin2";     // channel 2 of first two boards in system      
                                       
    CHECK(oviPin3.Valid());
    CHECK(oviPin4.Valid());
    CHECK(oviPin5.Valid());
    CHECK(oviPin6.Valid());
    CHECK(oviPin7.Valid());
    CHECK(oviPin8.Valid());
    CHECK(oviPin1.Valid());
    CHECK(oviPin2.Valid());         
}



TEST(ConstraintsGet)
{
    DumpDebug0("ConstraintsGet");
    PinML allOviPins   = "allOviPins";

    FloatS1D minFloat, maxFloat;
    UnsignedS1D minUnsigned, maxUnsigned;
    UnsignedS1D minInt, maxInt;

    VI.GetConstraints (allOviPins, VI_CONSTR_VFORCE, maxFloat, minFloat);  //range
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);

    VI.GetConstraints (allOviPins, VI_CONSTR_IFORCE, maxFloat, minFloat);//range
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);

    VI.GetConstraints (allOviPins, VI_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);
    
    VI.GetConstraints (allOviPins, VI_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);

    VI.GetConstraints (allOviPins, VI_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == 0.0);
    
    VI.GetConstraints (allOviPins, VI_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
    CHECK (maxFloat ==  0.0);
    CHECK (minFloat == -1.0);

    VI.GetConstraints (allOviPins, VI_CONSTR_VMEASURE, maxFloat, minFloat);
    CHECK (maxFloat ==  16.0);
    CHECK (minFloat == -16.0);

    VI.GetConstraints (allOviPins, VI_CONSTR_IMEASURE, maxFloat, minFloat);
    CHECK (maxFloat ==  1.0);
    CHECK (minFloat == -1.0);

    VI.GetConstraints (allOviPins, VI_CONSTR_MEASURE_SAMPLES, maxUnsigned, minUnsigned);
    CHECK (maxUnsigned == 4096);
    CHECK (minUnsigned == 1);

    VI.GetConstraints (allOviPins, VI_CONSTR_MEASURE_DELAY, maxFloat, minFloat);
    CHECK (maxFloat == 0.00000012 * 65535);
    CHECK (minFloat == 0.00000012 * 42);
     
    VI.GetConstraints (allOviPins, VI_CONSTR_RIPPLE_GAIN, maxFloat, minFloat);
    CHECK (maxFloat == 1.6);
    CHECK (minFloat == 1.6);
    
    
    VI.GetConstraints (allOviPins, VI_CONSTR_CLOAD, maxFloat, minFloat);
    CHECK (maxFloat == DBL_MAX );
    CHECK (minFloat == 0.0);

/*  //not supported:  
    VI_CONSTR_RLOAD,        // load resistance (FloatS1D)
    VI_CONSTR_COMP_T1,      // bulk capacitance time constant (FloatS1D)
    VI_CONSTR_COMP_T2,      // integrator time constant (FloatS1D)
    VI_CONSTR_COMP_GAIN,    // loop gain (FloatS1D)
*/            
 
}




TEST(ExtendedValidation)
{
  DumpDebug0("ExtendedValidation");
  // unison managers
  PinML allOviPins   = "allOviPins";
  int ht = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("OVI");

  UTL_AddValidationTypes("allOviPins", &ht, 1);  

  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("ovi")->GetPropertyManager()->SetExtendedValidation(true);
 
}

TEST(Errors)
{
    DumpDebug0("Testing Error Conditions");
    PinML vipins   = "oviPin3";
    PinML dvmpin	("dvmpin");

    // Config
    VI.SetConfig (vipins, OVI_MAX_VOLTAGE + Precision, OVI_MAX_CURRENT, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vipins, OVI_MIN_VOLTAGE - Precision, OVI_MIN_CURRENT, VI_CONFIG_CONTINUOUS);;
    VI.SetConfig (vipins, OVI_MAX_VOLTAGE, OVI_MAX_CURRENT + Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vipins, OVI_MAX_VOLTAGE, OVI_MIN_CURRENT - Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vipins, OVI_MIN_VOLTAGE, OVI_MIN_CURRENT, (VIConfigModeS)100);

	// Connect:
    VI.ConnectMS (vipins);							// not supported
    VI.DisconnectMS (vipins);						// not supported
    ConnectStateM1D csv = VI.GetMSState (vipins);						// not supported
    CHECK(csv == (int)UTL_VOID_VALUE);
    VI.SetGateMode (vipins, VI_GATE_NO_AUTO_OFF);	// not supported
    VIGateModeM1D gmv = VI.GetGateMode (vipins);						// not supported
    CHECK(gmv == (int)UTL_VOID_VALUE);
    VI.SetGateTime (vipins, 0.0);     // not supported
    FloatM1D fv = VI.GetGateTime (vipins);						// not supported
    CHECK(fv == UTL_VOID_VALUE);
    VI.SetSwitchMode (vipins, (VISwitchModeS)100);
    VI.Connect (vipins, VI_LOOPBACK, VI_MODE_LOCAL);
    VI.Connect (vipins, VI_TO_ABUS, VI_MODE_LOCAL);
//    VI.Connect (vipins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_THROUGH);
    VI.ConnectDZ (vipins, (VIConnectModeS)100);
    VI.Gate (vipins, VI_GATE_OFF_HIZ);

	// Triggers:
    VI.ConnectMeasureTrigger (vipins, VI_TRIGGER_START, "");
    VI.DisconnectMeasureTrigger (vipins, (VITriggerTypeS)100);

	// Triggers - unsupported:
    VI.ConnectSourceTrigger (vipins, VI_TRIGGER_START, "");
    VI.DisconnectSourceTrigger (vipins, VI_TRIGGER_START);
    csv = VI.GetSourceTriggerConnectState (vipins, VI_TRIGGER_START);
    CHECK(csv == (int)UTL_VOID_VALUE);
    StringS1D sv = VI.GetSourceTriggerSyncRef (vipins, VI_TRIGGER_START);
    CHECK(sv == "");

    // Rails:
    VI.SetRailsV(vipins, OVI_MAX_VOLTAGE + Precision, OVI_MIN_VOLTAGE);
    VI.SetRailsV(vipins, -Precision, OVI_MIN_VOLTAGE);
    VI.SetRailsV(vipins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE - Precision);
    VI.SetRailsV(vipins, OVI_MAX_VOLTAGE, Precision);



	// Rails - unsupported:
    VI.EnableAutomaticRails(vipins);
    
    // Ripple - unsupported:
    VI.ConnectRipple (vipins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_NONINVERTED);
    VI.DisconnectRipple (vipins);
    VI.GetRippleConnectPath (vipins);
    VI.GetRippleMode (vipins);
    VI.SetRippleGain (vipins, 1.6);
    VI.GetRippleGain (vipins);
	
    // Timeout:
    VI.SetTimeout (-1);    
    VI.SetTimeout (120 + Precision);    
    
    // Source - unsupported:
    VI.SetSource (vipins, VI_SOURCE_VIS);
    VISourceM1D srcv = VI.GetSource (vipins);
    CHECK(srcv == (int)UTL_VOID_VALUE);
    
    // Waveforms - unsupported:
    VI.DefineWaveform ("Wave1", vipins);
    VI.GetWaveformSampleRate ("Wave1", vipins);
    VI.GetWaveformRange ("Wave1", vipins);
    VI.LoadWaveform ("Wave1", FloatS1D(100));
    VI.SelectWaveform("Wave1", vipins);
    VI.PrepareWaveform();
    VI.StartWaveform(vipins);
    VI.StopWaveform (vipins);
    VI.DeleteWaveform ("Wave1");

    // Compensation - unsupported:
    VI.SetBandwidth (vipins, 10 kHz); 
    fv = VI.GetBandwidth (vipins); 
    CHECK(fv == UTL_VOID_VALUE);
    VI.SetAmmeterCompensation (vipins, true); 
    BoolM1D bv = VI.GetAmmeterCompensationState (vipins); 
    CHECK(bv == (int)UTL_VOID_VALUE);
    VI.SetBandwidthFactors (vipins, 1, 2, 3);
    FloatM1D t1(vipins.GetNumPins());
    FloatM1D t2(vipins.GetNumPins());
    FloatM1D g(vipins.GetNumPins());
    VI.GetBandwidthFactors (vipins, t1, t2, g);
    CHECK(t1 == UTL_VOID_VALUE);
    CHECK(t2 == UTL_VOID_VALUE);
    CHECK(g == UTL_VOID_VALUE);

	// Compensation:    
    VI.SetBandwidthV (vipins, (VICompensationTypeS)100, 0);

	// Force V autorange:
    VI.ForceV (vipins, OVI_MAX_VOLTAGE + Precision);
    VI.ForceV (vipins, OVI_MIN_VOLTAGE - Precision);



	// Force V with range:
    VI.ForceV (vipins, 0, OVI_MAX_VOLTAGE + Precision);
    VI.ForceV (vipins, 0, OVI_MIN_VOLTAGE - Precision);
    VI.ForceV (vipins, OVI_MAX_VOLTAGE + Precision, OVI_MAX_VOLTAGE);
    VI.ForceV (vipins, OVI_MIN_VOLTAGE - Precision, OVI_MIN_VOLTAGE);
    VI.ForceV (vipins, OVI_MIN_VOLTAGE - Precision, -OVI_MIN_VOLTAGE);
    VI.ForceV (vipins, 2.0, 1.9); // must comply with force <= range, imitate user constraints test
    {
        FloatM1D value(vipins.GetNumPins(), 1.0);
        value[SITE_1][0] = 2.0;
        VI.ForceV(vipins, value, FloatM1D(vipins.GetNumPins(), -1.9)); // must comply with force <= range, imitate user constraints test
        CHECK_EQUAL(0.0, VI.GetForceV(vipins));
    }


	// I clamps down to 4% of measure range:
	VI.SetMeasureIRange (vipins, .0005);
    VI.SetClampsI (vipins, OVI_MAX_CURRENT + Precision, OVI_MIN_CURRENT);
    VI.SetClampsI (vipins, - Precision, OVI_MIN_CURRENT);
    VI.SetClampsI (vipins, OVI_MAX_CURRENT, OVI_MIN_CURRENT - Precision);
    VI.SetClampsI (vipins, OVI_MAX_CURRENT, Precision);

	// Force V with range and clamps:
    VI.Force (vipins, VI_FORCE_V, 0, OVI_MAX_VOLTAGE + Precision, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.Force (vipins, VI_FORCE_V, 0, OVI_MIN_VOLTAGE - Precision, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.Force (vipins, VI_FORCE_V, 0, OVI_MIN_VOLTAGE - Precision, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.Force (vipins, VI_FORCE_V, OVI_MAX_VOLTAGE + Precision, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.Force (vipins, VI_FORCE_V, OVI_MIN_VOLTAGE - Precision, OVI_MIN_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.Force (vipins, VI_FORCE_V, OVI_MIN_VOLTAGE - Precision, -OVI_MIN_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.Force (vipins, VI_FORCE_V, 0, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT + Precision, OVI_MIN_CURRENT);
    VI.Force (vipins, VI_FORCE_V, 0, OVI_MAX_VOLTAGE, 
    	- Precision, OVI_MIN_CURRENT);
    VI.Force (vipins, VI_FORCE_V, 0, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT -  Precision);
    VI.Force (vipins, VI_FORCE_V, 0, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT, Precision);


	// Force I autorange:
    VI.ForceI (vipins, OVI_MAX_CURRENT + Precision);
    VI.ForceI (vipins, OVI_MIN_CURRENT - Precision);

	// Force I with range:
    VI.ForceI (vipins, 0, OVI_MAX_CURRENT + Precision);
    VI.ForceI (vipins, 0, OVI_MIN_CURRENT - Precision);
    VI.ForceI (vipins, OVI_MAX_CURRENT + Precision, OVI_MAX_CURRENT);
    VI.ForceI (vipins, OVI_MIN_CURRENT - Precision, OVI_MIN_CURRENT);
    VI.ForceI (vipins, OVI_MIN_CURRENT - Precision, OVI_MAX_CURRENT);


	// V clamps and separation down to 4% of 16V:
    VI.SetClampsV (vipins, OVI_MAX_VOLTAGE + Precision, OVI_MIN_VOLTAGE);
    VI.SetClampsV (vipins, OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION - 
    	Precision, OVI_MIN_VOLTAGE);
    VI.SetClampsV (vipins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE - Precision);
    VI.SetClampsV (vipins, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE - 
    	OVI_VCLAMP_SEPARATION + Precision);


	// Force I with range and clamps:
    VI.Force (vipins, VI_FORCE_I, 0, OVI_MAX_CURRENT + Precision, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (vipins, VI_FORCE_I, 0, OVI_MIN_CURRENT - Precision, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (vipins, VI_FORCE_I, OVI_MAX_CURRENT + Precision, OVI_MAX_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (vipins, VI_FORCE_I, OVI_MIN_CURRENT - Precision, OVI_MAX_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (vipins, VI_FORCE_I, OVI_MIN_CURRENT - Precision, OVI_MIN_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (vipins, VI_FORCE_I, 0, OVI_MAX_CURRENT, 
    	OVI_MAX_VOLTAGE + Precision, OVI_MIN_VOLTAGE);
    VI.Force (vipins, VI_FORCE_I, 0, OVI_MAX_CURRENT, 
    	OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION - 
    	Precision, OVI_MIN_VOLTAGE);
    VI.Force (vipins, VI_FORCE_I, 0, OVI_MAX_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE -  Precision);
    VI.Force (vipins, VI_FORCE_I, 0, OVI_MAX_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE - 
    	OVI_VCLAMP_SEPARATION + Precision);



	// Measure:
    VI.SetMeasureVRange (vipins, OVI_MAX_VOLTAGE + Precision);
    VI.SetMeasureVRange (vipins, OVI_MIN_VOLTAGE - Precision);
    VI.SetMeasureIRange (vipins, OVI_MAX_CURRENT + Precision);
    VI.SetMeasureIRange (vipins, OVI_MIN_CURRENT - Precision);

    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MIN_VOLTAGE - Precision, 1, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MIN_VOLTAGE - Precision, 1, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT + Precision, 1, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MIN_CURRENT - Precision, 1, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MIN_CURRENT, 1, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MIN_VOLTAGE - Precision, 1, 10 usec);

	// Diff across slots:
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_VOLTAGE, 1, 10 usec);

	// Insufficient FIFO:
	VI.ClearMeasurements (vipins);
	VI.SetMeasureSamples (vipins, 1);    
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
	VI.SetMeasureSamples (vipins, OVI_MAX_SAMPLES);    
    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE,
    	OVI_MAX_VOLTAGE, OVI_MAX_SAMPLES, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_VOLTAGE, OVI_MAX_SAMPLES, 10 usec);
    


	// Samples:
	VI.SetMeasureSamples (vipins, 0);    
	VI.SetMeasureSamples (vipins, OVI_MAX_SAMPLES+1);    
    VI.StartMeasure (vipins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES+1, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES+1, 10 usec);
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES+1, 10 usec);

	// Measure delay:
	VI.SetMeasureDelay (vipins, SAMPLE_PERIOD_MINIMUM - Precision);    
	VI.SetMeasureDelay (vipins, SAMPLE_PERIOD_MAXIMUM + Precision);    
    VI.StartMeasure (vipins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasure (vipins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);
    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasure (vipins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasureDiff (vipins, vipins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);

	// Measure method:
    VI.SetMeasureMethod((MeasureMethodS)100);
    
    // ABUS connection:
    SYS.Connect (vipins, SYS_PATH_DUT, SYS_VI_MODE_LOCAL, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vipins, SYS_PATH_RIPPLE, SYS_VI_MODE_LOCAL, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vipins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE_HIZ, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vipins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_SE, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vipins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_DIFF, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
  
}

TEST(InitializeOvi)
{   // Ovi can only be independent.
    DumpDebug0("InitializeOvi");
    PinML allOviPins   = "allOviPins";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    
    // Default    
    VI.ConnectRipple (allOviPins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_INVERTED);
    VIRippleModeM1D  rippleMode =	VI.GetRippleMode (allOviPins);
    CHECK (rippleMode == VI_RIPPLE_INVERTED);

    VI.Initialize (allOviPins);

    VIForceTypeM1D  forceType       = VI.GetForceType       (allOviPins);
    FloatM1D        forceV          = VI.GetForceV          (allOviPins);
    FloatM1D        forceVR         = VI.GetForceVRange     (allOviPins);
    FloatM1D        forceI          = VI.GetForceI          (allOviPins);
    FloatM1D        forceIR         = VI.GetForceIRange     (allOviPins);
    FloatM1D        clampIMax       = VI.GetClampImax       (allOviPins);
    FloatM1D        clampIMin       = VI.GetClampImin       (allOviPins);
    FloatM1D        clampVMax       = VI.GetClampVmax       (allOviPins);
    FloatM1D        clampVMin       = VI.GetClampVmin       (allOviPins);

    VISwitchModeM1D     switchMode     = VI.GetSwitchMode      (allOviPins);
    VIGateStateM1D      gateState      = VI.GetGateState       (allOviPins);
    
    FloatS          timeout         = VI.GetTimeout         ();   
    
    VIConnectPathM1D connectPath    = VI.GetConnectPath     (allOviPins);        
    VIConnectModeM1D connectModeHS  = VI.GetConnectMode   (allOviPins);
    VIConnectModeM1D connectModeLS  = VI.GetConnectDZMode   (allOviPins);    

    VIRippleConnectPathM1D RippleConnectPath    = VI.GetRippleConnectPath     (allOviPins);
    rippleMode =	VI.GetRippleMode (allOviPins);

    MeasureMethodS measureMethod = VI.GetMeasureMethod();
    
    FloatM1D        measureInvalid      = VI.GetInvalidMeasureValue     (allOviPins);
    FloatM1D        measureVoltage      = VI.GetMeasureVRange           (allOviPins);    
    FloatM1D        measureCurrent      = VI.GetMeasureIRange           (allOviPins); 
    FloatM1D        measureDelay        = VI.GetMeasureDelay            (allOviPins);    
    UnsignedM1D     measureSamples      = VI.GetMeasureSamples          (allOviPins); 
    VIFilterTypeM1D measureFilterType   = VI.GetMeasureFilterType       (allOviPins); 
    
    ConnectStateM1D trigConnectState = VI.GetMeasureTriggerConnectState(allOviPins, VI_TRIGGER_START);
    
    // Initial values
    CHECK (forceType == VI_FORCE_V);   
    CHECK (forceV    == 0.0);             
    CHECK (forceVR   == OVI_INIT_VCLAMP_MAX);          
    CHECK (forceI    == OVI_INIT_IRANGE);      
    CHECK (forceIR   == OVI_INIT_IRANGE);        
    CHECK (clampIMax == OVI_INIT_ICLAMP_MAX);
    CHECK (clampIMin == OVI_INIT_ICLAMP_MIN);
    CHECK (clampVMax == OVI_INIT_VCLAMP_MAX);
    CHECK (clampVMin == OVI_INIT_VCLAMP_MIN); 
    CHECK (measureFilterType == VI_FILTER_BYPASS); 
    CHECK (switchMode == VI_SWITCH_AUTO);         
    CHECK (gateState == VI_GATE_OFF_LOZ);     
    CHECK (timeout    == 1.0); 
    CHECK (connectPath == UTL::VI_DISCONNECTED);   
    CHECK (connectModeHS == VI_MODE_LOCAL);      
    CHECK (connectModeLS == VI_MODE_REMOTE);  
    CHECK (trigConnectState == CONNECT_OFF); 
    CHECK (RippleConnectPath == VI_RIPPLE_DISCONNECTED); 
    CHECK (rippleMode == VI_RIPPLE_NONINVERTED);
    CHECK (measureMethod == MEASURE_PARALLEL);        
    CHECK (measureInvalid   ==  UTL_FAIL_VALUE);
    CHECK (measureVoltage   ==  OVI_INIT_VCLAMP_MAX); 
    CHECK (measureCurrent   ==  OVI_INIT_IRANGE);     
    CHECK (measureDelay     ==  0.00000012 * 42);  
    CHECK (measureSamples   ==  1);          
}

     
TEST(ConfigurationSetGet)
{   // Ovi can only be independent.
    DumpDebug0("Testing config APIs---\n\n");
    PinML allOviPins   = "allOviPins";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML vipins 	("Pin3and4");
    PinML vibpins	("Pin7and8");
    PinML allpins	("allOviPins");

	  VI.SetConfigIndependent (allpins);

    VI.SetConfig (vipins, OVI_MAX_VOLTAGE/2, OVI_MAX_CURRENT/2);
    FloatM1D config_v = VI.GetConfigV (vipins); 
    FloatM1D config_i = VI.GetConfigI (vipins); 
    VIConfigModeM1D config_mode = VI.GetConfigMode (vipins); 
    CHECK_CLOSE(OVI_MAX_VOLTAGE, config_v, Precision);
    CHECK_CLOSE(OVI_MAX_CURRENT, config_i, Precision);

    CHECK(config_mode == VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vipins, OVI_MAX_VOLTAGE - Precision, OVI_MAX_CURRENT - Precision, VI_CONFIG_CONTINUOUS);

    VI.SetConfig (vipins, OVI_MIN_VOLTAGE + Precision, OVI_MIN_CURRENT + Precision, VI_CONFIG_CONTINUOUS);


}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {3, 3}, {4, 4} };
  PinM pin("oviPin3");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "OVI GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("oviPin3+oviPin4");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "OVI GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {3, 3, 4, 4};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "OVI GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}

TEST(Connect)
{
    DumpDebug0("Testing connect APIs");
    PinML vipins 	("Pin3and4");
    PinML vibpins	("Pin7and8");
    PinML allpins	("allOviPins");
    PinML vipins4bds	("oviPin3+oviPin9");

	// Switch mode:
    VISwitchModeM1D switch_mode_set;
    CHECKER_FILL_M1D (switch_mode_set, vipins.GetNumPins(), VI_SWITCH_HOT, VI_SWITCH_AUTO);
    VI.SetSwitchMode (vipins, switch_mode_set);
    VISwitchModeM1D switch_mode_get = VI.GetSwitchMode (vipins); 
    CHECK_EQUAL(switch_mode_set , switch_mode_get);
  
	// Connect DZ:
    VIConnectModeM1D connect_mode_set;
    COL_FILL_M1D (connect_mode_set, vipins4bds.GetNumPins(), VI_MODE_LOCAL, VI_MODE_REMOTE);
    VI.ConnectDZ (vipins4bds, connect_mode_set);
    VIConnectModeM1D connect_mode_get = VI.GetConnectDZMode (vipins4bds); 
    CHECK_EQUAL(connect_mode_get , connect_mode_set);
	
    // Check that the DZ is a per board feature (last row/site prevails):
    VI.ConnectDZ (vipins, VI_MODE_REMOTE);
    ROW_FILL_M1D (connect_mode_set, vipins.GetNumPins(), VI_MODE_LOCAL, VI_MODE_REMOTE);
    VI.ConnectDZ (vipins, connect_mode_set);
    connect_mode_get = VI.GetConnectDZMode (vipins); 
    CHECK_EQUAL(connect_mode_get , connect_mode_set);

	// Check scalar Connect and Gate:
    VI.SetSwitchMode (vipins,  VI_SWITCH_AUTO);
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_LOCAL);
    VIConnectPathM1D connect_path = VI.GetConnectPath (vipins); 
    CHECK(connect_path == VI_TO_DUT);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (vipins); 
    CHECK(connect_mode == VI_MODE_LOCAL);
 
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_REMOTE);
    connect_path = VI.GetConnectPath (vipins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (vipins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_VM);
    connect_path = VI.GetConnectPath (vipins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (vipins); 
    CHECK(connect_mode == VI_MODE_VM);

    VI.Gate (vipins, VI_GATE_ON);
    VIGateStateM1D gate_state = VI.GetGateState (vipins); 
    CHECK(gate_state == VI_GATE_ON);

    VI.Gate (vipins, VI_GATE_OFF_LOZ);
    gate_state = VI.GetGateState (vipins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    
    // Check non-scalar Connect:
    VI.SetSwitchMode (vipins,  VI_SWITCH_AUTO);
    VI.SetSwitchMode (vibpins, VI_SWITCH_HOT);

    VI.Connect (vipins, VI_TO_DUT, VI_MODE_LOCAL);
    connect_path = VI.GetConnectPath (vipins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (vipins); 
    CHECK(connect_mode == VI_MODE_LOCAL);

    VI.Connect (vipins, VI_TO_DUT, VI_MODE_REMOTE);
    connect_path = VI.GetConnectPath (vipins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (vipins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_VM);
    connect_path = VI.GetConnectPath (vipins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (vipins); 
    CHECK(connect_mode == VI_MODE_VM);
    
    // Check multisite:
    VI.SetSwitchMode (vipins4bds, VI_SWITCH_AUTO);
    CHECKER_FILL_M1D (connect_mode_set, vipins4bds.GetNumPins(), 
    	VI_MODE_LOCAL, VI_MODE_REMOTE);
    VI.Connect (vipins4bds, VIConnectPathM1D(vipins4bds.GetNumPins(), VI_TO_DUT), 
    	connect_mode_set);
    connect_mode_get = VI.GetConnectMode (vipins4bds); 
    CHECK(connect_mode_set == connect_mode_get);

	// Gate:
    VIGateStateM1D gate_state_set;
    CHECKER_FILL_M1D (gate_state_set, vipins.GetNumPins(), 
    	VI_GATE_ON, VI_GATE_OFF_LOZ);
    VI.Gate (vipins, gate_state_set);
    VIGateStateM1D gate_state_get = VI.GetGateState (vipins); 
    CHECK(gate_state_set == gate_state_get);


	// Disconnect
    VIConnectModeM1D connect_mode_before = VI.GetConnectDZMode (vipins4bds); //disconnect should not touch the LS
    VI.Disconnect (vipins4bds);
    connect_path = VI.GetConnectPath (vipins4bds); 
    CHECK(connect_path == VI_DISCONNECTED);
    connect_mode = VI.GetConnectMode (vipins4bds); 
    CHECK(connect_mode == VI_MODE_LOCAL);
    connect_mode = VI.GetConnectDZMode (vipins4bds); 
    CHECK(connect_mode == connect_mode_before);
 
    // Walk through the redundancy check code:    
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect (vibpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (vipins, VI_GATE_ON);
    VI.Gate (vibpins, VI_GATE_ON);
    VI.Disconnect (vipins);
    VI.Disconnect (vibpins);


    VI.Gate (allpins, VI_GATE_OFF_LOZ);
}


TEST(Triggers)
{
    DumpDebug0("Testing trigger APIs");
    PinML allpins	("allOviPins");

	// Can't test the connect in EUT. Will do the others:
    
    VI.DisconnectMeasureTrigger (allpins, VI_TRIGGER_START);
    VI.DisconnectMeasureTrigger (allpins, VI_TRIGGER_STEP);

    ConnectStateM1D connect_state = VI.GetMeasureTriggerConnectState (
    	allpins, VI_TRIGGER_START);
    CHECK(connect_state == CONNECT_OFF);
    connect_state = VI.GetMeasureTriggerConnectState(
    	allpins, VI_TRIGGER_STEP);
    CHECK(connect_state == CONNECT_OFF);

    StringS1D sync_ref = VI.GetMeasureTriggerSyncRef (
    	allpins, VI_TRIGGER_START);
    CHECK(sync_ref == "");
    sync_ref = VI.GetMeasureTriggerSyncRef (
    	allpins, VI_TRIGGER_STEP);
    CHECK(sync_ref == "");
}


TEST(Rails)
{
    DumpDebug0("Testing rails APIs");
    PinML vipins 	("Pin3and4");
    PinML allpins	("allOviPins");
    PinML ovisurround	("Pin7and8");

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.SetRailsV(vipins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);

    VI.SetRailsV(vipins, 16 V, -16 V);
    FloatM1D vmax = VI.GetRailVmax(vipins);
    CHECK(vmax == OVI_MAX_VOLTAGE);
    FloatM1D vmin = VI.GetRailVmin(vipins);
    CHECK(vmin == OVI_MIN_VOLTAGE);
    FloatM1D vmaxsur = VI.GetRailVmax(ovisurround);
    CHECK(vmaxsur == OVI_MAX_VOLTAGE);

    VI.SetMeasureVRange (vipins, 16);
    FloatM1D meas_range = VI.GetMeasureVRange (vipins);
    CHECK(meas_range == OVI_MAX_VOLTAGE);

    VI.SetRailsV(vipins, 10 V, -2 V);
    vmax = VI.GetRailVmax(vipins);
    CHECK(vmax == OVI_MAX_VOLTAGE);
    vmin = VI.GetRailVmin(vipins);
    CHECK(vmin == OVI_MIN_VOLTAGE);

    VI.SetRailsV(vipins, 10 V, -10 V);
    FloatM1D vmaxa = VI.GetRailVmax(vipins);
    CHECK(vmaxa == OVI_MAX_VOLTAGE);
    FloatM1D vmina = VI.GetRailVmin(vipins);
    CHECK(vmina == OVI_MIN_VOLTAGE);
    meas_range = VI.GetMeasureVRange (vipins);
    CHECK(meas_range == OVI_MAX_VOLTAGE);
}


TEST(ForceV)
{
    DumpDebug0("Testing force voltage APIs");
    PinML vibpins	("Pin5and6");
    PinML vipins 	("Pin3and4");
    PinML allpins	("allOviPins");
    PinML ovisurround	("Pin7and8");

    //--------------------------- Test the limits ------------------------------
	// Force V autorange
	// Start from the opposite mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.SetClampsI (allpins, OVI_MAX_CURRENT, OVI_MIN_CURRENT);

    VI.ForceV (allpins, OVI_MAX_VOLTAGE);
    FloatM1D force = VI.GetForceV(allpins);
    CHECK(force == OVI_MAX_VOLTAGE);
    FloatM1D range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);

    VI.ForceV (vipins, OVI_MIN_VOLTAGE);
    FloatM1D force1 = VI.GetForceV(vipins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    FloatM1D range1 = VI.GetForceVRange(vipins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    VI.ForceV (vibpins, OVI_MIN_VOLTAGE);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    VIForceTypeM1D force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);

    //Extended mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);

    VI.ForceV (vibpins, OVI_MAX_VOLTAGE);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MAX_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == OVI_MAX_VOLTAGE);

    VI.ForceV (vibpins, OVI_MIN_VOLTAGE);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

	// Force V with range
	// Start from the opposite mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.SetClampsI (allpins, OVI_MAX_CURRENT, OVI_MIN_CURRENT);

    VI.ForceV (allpins, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE);
    force = VI.GetForceV(allpins);
    CHECK(force == OVI_MAX_VOLTAGE);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);

    VI.ForceV (vipins, OVI_MIN_VOLTAGE, OVI_MIN_VOLTAGE);
    force1 = VI.GetForceV(vipins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vipins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    VI.ForceV (vipins, OVI_MIN_VOLTAGE, -OVI_MIN_VOLTAGE);
    force1 = VI.GetForceV(vipins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vipins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    VI.ForceV (vibpins, OVI_MIN_VOLTAGE, OVI_MIN_VOLTAGE);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    VI.ForceV (vibpins, OVI_MIN_VOLTAGE, -OVI_MIN_VOLTAGE);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    //Extended mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.ForceV (vibpins, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE);
    force = VI.GetForceV(vibpins);
    CHECK(force == OVI_MAX_VOLTAGE);
    range = VI.GetForceVRange(vibpins);
    CHECK(range == OVI_MAX_VOLTAGE);

    VI.ForceV (vibpins, OVI_MIN_VOLTAGE, OVI_MIN_VOLTAGE);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    VI.ForceV (vibpins, OVI_MIN_VOLTAGE, -OVI_MIN_VOLTAGE);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);

	// I clamps:
    VI.SetClampsI (allpins, OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    FloatM1D clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == OVI_MAX_CURRENT);
    FloatM1D clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == OVI_MIN_CURRENT);

	// I clamps below 4% of the measure range:
    VI.SetClampsI (allpins, .0005*.01, -.0005*.01);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .0005*.01);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.0005*.01);

    VI.SetClampsI (allpins, OVI_MAX_CURRENT);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == OVI_MAX_CURRENT);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == OVI_MIN_CURRENT);

	// Force V with range and clamps
	// Start from the opposite mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.SetClampsI (allpins, OVI_MAX_CURRENT, OVI_MIN_CURRENT);

    VI.Force (allpins, VI_FORCE_V, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    force = VI.GetForceV(allpins);
    CHECK(force == OVI_MAX_VOLTAGE);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == OVI_MAX_CURRENT);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == OVI_MIN_CURRENT);

    VI.Force (vipins, VI_FORCE_V, OVI_MIN_VOLTAGE, OVI_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    force1 = VI.GetForceV(vipins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vipins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);
    FloatM1D clamp_max1 = VI.GetClampImax(vipins);
    CHECK(clamp_max1 == .0005*.01);
    FloatM1D clamp_min1 = VI.GetClampImin(vipins);
    CHECK(clamp_min1 == -.0005*.01);

    VI.Force (vipins, VI_FORCE_V, OVI_MIN_VOLTAGE, -OVI_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    range1 = VI.GetForceVRange(vipins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    VI.Force (vibpins, VI_FORCE_V, OVI_MIN_VOLTAGE, OVI_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);
    clamp_max1 = VI.GetClampImax(vibpins);
    CHECK(clamp_max1 == .0005*.01);
    clamp_min1 = VI.GetClampImin(vibpins);
    CHECK(clamp_min1 == -.0005*.01);

    VI.Force (vibpins, VI_FORCE_V, OVI_MIN_VOLTAGE, -OVI_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    //Extended mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);

    VI.Force (vibpins, VI_FORCE_V, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MAX_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == OVI_MAX_VOLTAGE);
    clamp_max1 = VI.GetClampImax(vibpins);
    CHECK(clamp_max1 == OVI_MAX_CURRENT);
    clamp_min1 = VI.GetClampImin(vibpins);
    CHECK(clamp_min1 == OVI_MIN_CURRENT);

    VI.Force (vibpins, VI_FORCE_V, OVI_MIN_VOLTAGE, OVI_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    force1 = VI.GetForceV(vibpins);
    CHECK(force1 == OVI_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);
    clamp_max1 = VI.GetClampImax(vibpins);
    CHECK(clamp_max1 == .0005*.01);
    clamp_min1 = VI.GetClampImin(vibpins);
    CHECK(clamp_min1 == -.0005*.01);

    VI.Force (vibpins, VI_FORCE_V, OVI_MIN_VOLTAGE, -OVI_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == -OVI_MIN_VOLTAGE);

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);

	// Single clamp with range:
    VI.Force (allpins, VI_FORCE_V, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == OVI_MAX_CURRENT);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == OVI_MIN_CURRENT);

    //------------------------ Test the range selection ------------------------

	// In autorange mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.ForceV (allpins, 3.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    VI.ForceV (allpins, -3.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);

    VI.ForceV (allpins, 15.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    VI.ForceV (vipins, -15.99);
    range1 = VI.GetForceVRange(vipins);
    CHECK(range1 == OVI_MAX_VOLTAGE);

    VI.ForceV (vibpins, 7.99);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == OVI_MAX_VOLTAGE);


	// Force V with range mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.ForceV (allpins, 0, 3.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    VI.ForceV (allpins, 0, -3.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);

    VI.ForceV (allpins, 0, 15.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    VI.ForceV (vipins, 0, -15.99);
    range1 = VI.GetForceVRange(vipins);
    CHECK(range1 == OVI_MAX_VOLTAGE);

    VI.ForceV (vibpins, 0, 7.99);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == OVI_MAX_VOLTAGE);

	// Force V with range and clamps:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, 3.99, OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, -3.99, OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);

    VI.Force (allpins, VI_FORCE_V, 0, 15.99, OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    VI.Force (vipins, VI_FORCE_V, 0, -15.99, OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    range1 = VI.GetForceVRange(vipins);
    CHECK(range1 == OVI_MAX_VOLTAGE);

    VI.Force (vibpins, VI_FORCE_V, 0, 7.99, OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    range1 = VI.GetForceVRange(vibpins);
    CHECK(range1 == OVI_MAX_VOLTAGE);


    //-------------------------- Test multisite --------------------------------
	FloatM1D force_set, range_set, range_expect, clamp_min_set, clamp_max_set;
    CHECKER_FILL_M1D (force_set, allpins.GetNumPins(), 
    	3, 15);
    CHECKER_FILL_M1D (range_set, allpins.GetNumPins(), 
    	3.99, 15.99);
    CHECKER_FILL_M1D (range_expect, allpins.GetNumPins(), 
    	4, 16);
    CHECKER_FILL_M1D (clamp_min_set, allpins.GetNumPins(), 
    	-.02, -.03);
    CHECKER_FILL_M1D (clamp_max_set, allpins.GetNumPins(), 
    	.01, .005);

    VI.ForceV (allpins, force_set);
    force = VI.GetForceV(allpins);
    CHECK(force == force_set);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);

	// Change the cache to go around the redundancy check:
    VI.ForceV (allpins, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE);

    VI.ForceV (allpins, force_set, range_set);
    force = VI.GetForceV(allpins);
    CHECK(force == force_set);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);

	// Change the cache to go around the redundancy check:
    VI.ForceV (allpins, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE);

    VI.Force (allpins, VI_FORCE_V, force_set, range_set, clamp_max_set, clamp_min_set);
    force = VI.GetForceV(allpins);
    CHECK(force == force_set);
    range = VI.GetForceVRange(allpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == clamp_max_set);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == clamp_min_set);
    
	//-------------------- Test clipping when reducing rails -------------------
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.ForceV (vibpins, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE);
    VI.SetMeasureVRange (vibpins, OVI_MAX_VOLTAGE);
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    force = VI.GetForceV(vibpins);
    CHECK(force == OVI_MAX_VOLTAGE);
    range = VI.GetForceVRange(vibpins);
    CHECK(range == OVI_MAX_VOLTAGE);
    FloatM1D meas_range = VI.GetMeasureVRange(vibpins);
    CHECK(meas_range == OVI_MAX_VOLTAGE);

}

TEST(ForceI)
{
    DumpDebug0("Testing force current APIs");
    PinML vibpins	("Pin5and6");
    PinML vipins 	("Pin3and4");
    PinML allpins	("allOviPins");

    //--------------------------- Test the limits ------------------------------
	// Force I autorange
	// Start from the opposite mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.SetClampsV (allpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);


    VI.ForceI (allpins, OVI_MAX_CURRENT);
    FloatM1D force = VI.GetForceI(allpins);
    CHECK(force == OVI_MAX_CURRENT);
    FloatM1D range = VI.GetForceIRange(allpins);
    CHECK(range == OVI_MAX_CURRENT);

    VI.ForceI (allpins, OVI_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == OVI_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -OVI_MIN_CURRENT);

    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);

    VI.ForceI (vibpins, OVI_MAX_CURRENT);
    FloatM1D force1 = VI.GetForceI(vibpins);
    CHECK(force1 == OVI_MAX_CURRENT);
    FloatM1D range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == OVI_MAX_CURRENT);   // legacy keeps the range at 100mA

    VI.ForceI (vibpins, OVI_MIN_CURRENT);
    force1 = VI.GetForceI(vibpins);
    CHECK(force1 == OVI_MIN_CURRENT);
    range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == -OVI_MIN_CURRENT);	// legacy keeps the range at 100mA

    VIForceTypeM1D force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);

	// Force I with range
	// Start from the opposite mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.SetClampsV (allpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);

    VI.ForceI (allpins, OVI_MAX_CURRENT, OVI_MAX_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == OVI_MAX_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == OVI_MAX_CURRENT);

    VI.ForceI (allpins, OVI_MIN_CURRENT, OVI_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == OVI_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -OVI_MIN_CURRENT);

    VI.ForceI (allpins, OVI_MIN_CURRENT, -OVI_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == OVI_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -OVI_MIN_CURRENT);

    VI.ForceI (vibpins, OVI_MAX_CURRENT, OVI_MAX_CURRENT);
    force1 = VI.GetForceI(vibpins);
    CHECK(force1 == OVI_MAX_CURRENT);
    range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == OVI_MAX_CURRENT);   // legacy keeps the range at 100mA

    VI.ForceI (vibpins, OVI_MIN_CURRENT, OVI_MIN_CURRENT);
    force1 = VI.GetForceI(vibpins);
    CHECK(force1 == OVI_MIN_CURRENT);
    range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == -OVI_MIN_CURRENT);	// legacy keeps the range at 100mA

    VI.ForceI (vibpins, OVI_MIN_CURRENT, -OVI_MIN_CURRENT);
    force1 = VI.GetForceI(vibpins);
    CHECK(force1 == OVI_MIN_CURRENT);
    range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == -OVI_MIN_CURRENT);	// legacy keeps the range at 100mA

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);

	// V clamps and separation down to 4% of 16V:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);

    VI.SetClampsV (vipins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    FloatM1D clamp_max = VI.GetClampVmax(vipins);
    CHECK(clamp_max == OVI_MAX_VOLTAGE);
    FloatM1D clamp_min = VI.GetClampVmin(vipins);
    CHECK(clamp_min == OVI_MIN_VOLTAGE);

    VI.SetClampsV (vipins, OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION, OVI_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vipins);
    CHECK(clamp_max == OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION);
    VI.SetClampsV (vipins, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE - OVI_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vipins);
    CHECK(clamp_min == OVI_MAX_VOLTAGE - OVI_VCLAMP_SEPARATION);

    VI.SetClampsV (vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vibpins);
    CHECK(clamp_max == OVI_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vibpins);
    CHECK(clamp_min == OVI_MIN_VOLTAGE);

    VI.SetClampsV (vibpins, OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION, OVI_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vibpins);
    CHECK(clamp_max == OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION);
    VI.SetClampsV (vibpins, OVI_MAX_VOLTAGE, OVI_MAX_VOLTAGE - OVI_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vibpins);
    CHECK(clamp_min == OVI_MAX_VOLTAGE - OVI_VCLAMP_SEPARATION);

	// Force I with range and clamps:
	// Start from the opposite mode:
    VI.Force (allpins, VI_FORCE_V, 0, OVI_MAX_VOLTAGE, 
    	OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.SetClampsV (allpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    

    VI.Force (vipins, VI_FORCE_I, OVI_MAX_CURRENT, OVI_MAX_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    force = VI.GetForceI(vipins);
    CHECK(force == OVI_MAX_CURRENT);
    range = VI.GetForceIRange(vipins);
    CHECK(range == OVI_MAX_CURRENT);
    clamp_max = VI.GetClampVmax(vipins);
    CHECK(clamp_max == OVI_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vipins);
    CHECK(clamp_min == OVI_MIN_VOLTAGE);
    force_type = VI.GetForceType(vipins);
    CHECK(force_type == VI_FORCE_I);   

    VI.Force (vipins, VI_FORCE_I, OVI_MIN_CURRENT, OVI_MIN_CURRENT, 
    	OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION, OVI_MIN_VOLTAGE);
    force = VI.GetForceI(vipins);
    CHECK(force == OVI_MIN_CURRENT);
    range = VI.GetForceIRange(vipins);
    CHECK(range == -OVI_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vipins);
    CHECK(clamp_max == OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vipins);
    CHECK(clamp_min == OVI_MIN_VOLTAGE);
    force_type = VI.GetForceType(vipins);
    CHECK(force_type == VI_FORCE_I);    

    VI.Force (vipins, VI_FORCE_I, OVI_MIN_CURRENT, -OVI_MIN_CURRENT, 
    	OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION, OVI_MIN_VOLTAGE);
    force = VI.GetForceI(vipins);
    CHECK(force == OVI_MIN_CURRENT);
    range = VI.GetForceIRange(vipins);
    CHECK(range == -OVI_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vipins);
    CHECK(clamp_max == OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vipins);
    CHECK(clamp_min == OVI_MIN_VOLTAGE);
    

    VI.Force (vibpins, VI_FORCE_I, OVI_MAX_CURRENT, OVI_MAX_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    force = VI.GetForceI(vibpins);
    CHECK(force == OVI_MAX_CURRENT);
    range = VI.GetForceIRange(vibpins);
    CHECK(range == OVI_MAX_CURRENT);
    clamp_max = VI.GetClampVmax(vibpins);
    CHECK(clamp_max == OVI_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vibpins);
    CHECK(clamp_min == OVI_MIN_VOLTAGE);

    VI.Force (vibpins, VI_FORCE_I, OVI_MIN_CURRENT, OVI_MIN_CURRENT, 
    	OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION, OVI_MIN_VOLTAGE);
    force = VI.GetForceI(vibpins);
    CHECK(force == OVI_MIN_CURRENT);
    range = VI.GetForceIRange(vibpins);
    CHECK(range == -OVI_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vibpins);
    CHECK(clamp_max == OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vibpins);
    CHECK(clamp_min == OVI_MIN_VOLTAGE);

    VI.Force (vibpins, VI_FORCE_I, OVI_MIN_CURRENT, -OVI_MIN_CURRENT, 
    	OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION, OVI_MIN_VOLTAGE);
    force = VI.GetForceI(vibpins);
    CHECK(force == OVI_MIN_CURRENT);
    range = VI.GetForceIRange(vibpins);
    CHECK(range == -OVI_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vibpins);
    CHECK(clamp_max == OVI_MIN_VOLTAGE + OVI_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vibpins);
    CHECK(clamp_min == OVI_MIN_VOLTAGE);

    VI.Force (vibpins, VI_FORCE_I, OVI_MAX_CURRENT, OVI_MAX_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    force1 = VI.GetForceI(vibpins);
    CHECK(force1 == OVI_MAX_CURRENT);
    range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == OVI_MAX_CURRENT);   // legacy keeps the range at 100mA

    VI.Force (vibpins, VI_FORCE_I, OVI_MIN_CURRENT, OVI_MIN_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    force1 = VI.GetForceI(vibpins);
    CHECK(force1 == OVI_MIN_CURRENT);
    range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == -OVI_MIN_CURRENT);	// legacy keeps the range at 100mA

    VI.Force (vibpins, VI_FORCE_I, OVI_MIN_CURRENT, -OVI_MIN_CURRENT, 
    	OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    force1 = VI.GetForceI(vibpins);
    CHECK(force1 == OVI_MIN_CURRENT);
    range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == -OVI_MIN_CURRENT);	// legacy keeps the range at 100mA

    force_type = VI.GetForceType(vibpins);
    CHECK(force_type == VI_FORCE_I);

    //------------------------ Test the range selection ------------------------

	// In autorange mode:
    VI.SetRailsV(allpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.ForceI (allpins, 4.99e-6);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);
    VI.ForceI (allpins, -4.99e-6);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);

    VI.ForceI (allpins, 4.99e-5);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);
    VI.ForceI (allpins, -4.99e-5);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);

    VI.ForceI (allpins, 4.99e-4);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    VI.ForceI (allpins, -4.99e-4);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);

    VI.ForceI (allpins, 4.99e-3);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    VI.ForceI (allpins, -4.99e-3);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);

    VI.ForceI (allpins, .099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 1);
    VI.ForceI (allpins, -.099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 1);

    VI.ForceI (vibpins, .049);
    range1 = VI.GetForceIRange(vibpins);

    CHECK(range1 == 0.05);
    VI.ForceI (vibpins, -.049);
    range1 = VI.GetForceIRange(vibpins);
    CHECK(range1 == 0.05);

	// Force I with range mode:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);

    VI.ForceI (allpins, 0, 4.99e-6);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);
    VI.ForceI (allpins, 0, -4.99e-6);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);

    VI.ForceI (allpins, 0, 4.99e-5);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);
    VI.ForceI (allpins, 0, -4.99e-5);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);

    VI.ForceI (allpins, 0, 4.99e-4);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    VI.ForceI (allpins, 0, -4.99e-4);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);

    VI.ForceI (allpins, 0, 4.99e-3);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    VI.ForceI (allpins, 0, -4.99e-3);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);

    VI.ForceI (allpins, 0, .099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 1);
    VI.ForceI (allpins, 0, -.099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 1);

	// Force I with range and clamps:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-6, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-6, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-5, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-5, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-4, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-4, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-3, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-3, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);

    VI.Force (allpins, VI_FORCE_I, 0, .099, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 1);
    VI.Force (allpins, VI_FORCE_I, 0, -.099, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 1);


    //-------------------------- Test multisite --------------------------------
	FloatM1D force_set, range_set, range_expect, clamp_min_set, clamp_max_set;
    CHECKER_FILL_M1D (force_set, allpins.GetNumPins(), 
    	.003, .015);
    CHECKER_FILL_M1D (range_set, allpins.GetNumPins(), 
    	.00499, .049);
    CHECKER_FILL_M1D (range_expect, allpins.GetNumPins(), 
    	.005, .05 );
    CHECKER_FILL_M1D (clamp_min_set, allpins.GetNumPins(), 
    	-2, -3);
    CHECKER_FILL_M1D (clamp_max_set, allpins.GetNumPins(), 
    	1, 5);

    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.ForceI (allpins, force_set);
    force = VI.GetForceI(allpins);
    CHECK(force == force_set);
    range = VI.GetForceIRange(allpins);
    CHECK(range == range_expect);

	// Change the cache to go around the redundancy check:
    VI.ForceI (allpins, OVI_MAX_CURRENT, OVI_MAX_CURRENT);

    VI.ForceI (allpins, force_set, range_set);
    force = VI.GetForceI(allpins);
    CHECK(force == force_set);
    range = VI.GetForceIRange(allpins);

    CHECK(range == range_expect);

	// Change the cache to go around the redundancy check:
    VI.ForceI (allpins, OVI_MAX_CURRENT, OVI_MAX_CURRENT);

    VI.Force (allpins, VI_FORCE_I, force_set, range_set, clamp_max_set, clamp_min_set);

    force = VI.GetForceI(allpins);
    CHECK(force == force_set);
    range = VI.GetForceIRange(allpins);
    CHECK(range == range_expect);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == clamp_max_set);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == clamp_min_set);

	//------------ Rails are not supported but no fault will  be set -------------------
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.ForceI (vibpins, OVI_MAX_CURRENT, OVI_MAX_CURRENT);
    VI.SetMeasureIRange (vibpins, OVI_MAX_CURRENT);

    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    force = VI.GetForceI(vibpins);
    CHECK(force == OVI_MAX_CURRENT);
    range = VI.GetForceIRange(vibpins);
    CHECK(range == OVI_MAX_CURRENT);
   

    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.ForceI (vibpins, OVI_MIN_CURRENT, OVI_MAX_CURRENT);
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    force = VI.GetForceI(vibpins);
    CHECK(force == OVI_MIN_CURRENT);

}

TEST(ConnectSequence)
{
    DumpDebug0("Testing Connect Sequence ");
    PinML allpins	("allOviPins");

	// Start from the opposite mode:
    VI.SetRailsV(allpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.SetMeasureIRange (allpins, OVI_MAX_CURRENT);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.SetClampsI (allpins, OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (allpins);
    // VI.Force (allpins, TYPE, FORCE, RANGE, MEASURE_RANGE, CLAMP_MAX, CLAMP_MIN, VI_FORCE_APPLY);
    VI.Force (allpins, VI_FORCE_V, 1, 3.99, 4.99e-3, .020, -0.010, VI_FORCE_APPLY);

    FloatM1D force = VI.GetForceV(allpins);
    CHECK(force == 1);
    FloatM1D range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == 0.005);
    FloatM1D clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .02);
    FloatM1D clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.01);
    VIForceTypeM1D force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);
    VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_V, 0, 15.99, 4.99e-4, .002, -0.001, VI_FORCE_REMOVE);
    force = VI.GetForceV(allpins);
    CHECK(force == 0);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == 0.0005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .002);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.001);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);
    
    VI.Force (allpins, VI_FORCE_V, 1, 3.99, 4.99e-3, .020, -0.010, VI_FORCE_CONNECT);
    force = VI.GetForceV(allpins);
    CHECK(force == 1);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == 0.005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .02);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.01);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_V, 0, 15.99, 4.99e-4, .002, -0.001, VI_FORCE_ENABLE);
    force = VI.GetForceV(allpins);
    CHECK(force == 0);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == .0005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .002);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.001);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    
    VI.Force (allpins, VI_FORCE_V, 1, 3.99, 4.99e-3, .020, -0.010, VI_FORCE_DISABLE);
    force = VI.GetForceV(allpins);
    CHECK(force == 1);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == .005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .02);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.01);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_V, 0, 15.99, 4.99e-4, .002, -0.001, UTL_VOID);
    force = VI.GetForceV(allpins);
    CHECK(force == 0);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == .0005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .002);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.001);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.SetClampsV (allpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (allpins);

    VI.Force (allpins, VI_FORCE_I, .001, 4.99e-3, 3.99, 5,  -3, VI_FORCE_APPLY);
    force = VI.GetForceI(allpins);
    CHECK(force == .001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 5);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -3);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_I, .0001, 4.99e-4, 15.99, 4, -2, VI_FORCE_REMOVE);
    force = VI.GetForceI(allpins);
    CHECK(force == .0001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 4);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -2);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);

    VI.Force (allpins, VI_FORCE_I, .001, 4.99e-3, 3.99, 5,  -3, VI_FORCE_CONNECT);
    force = VI.GetForceI(allpins);
    CHECK(force == .001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 5);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -3);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_I, .0001, 4.99e-4, 15.99, 4, -2, VI_FORCE_ENABLE);
    force = VI.GetForceI(allpins);
    CHECK(force == .0001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 4);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -2);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_I, .001, 4.99e-3, 3.99, 5,  -3, VI_FORCE_DISABLE);
    force = VI.GetForceI(allpins);
    CHECK(force == .001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 5);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -3);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_I, .0001, 4.99e-4, 15.99, 4, -2, UTL_VOID);
    force = VI.GetForceI(allpins);
    CHECK(force == .0001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 4);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -2);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

}

TEST(Measure)
{
    DumpDebug0("Testing measure APIs");
    PinML vibpins	("Pin5and6");
    PinML vipins 	("Pin3and4");
    PinML allpins	("allOviPins");
    PinML refpins	("oviPin4+oviPin10");
    PinML vipins4bds	("oviPin3+oviPin9");

	// Invalid measure value:
    VI.SetInvalidMeasureValue(vipins, DBL_MAX);
    FloatM1D invalid_measure = VI.GetInvalidMeasureValue(vipins);
    CHECK(invalid_measure == DBL_MAX);
    VI.SetInvalidMeasureValue(vipins, -DBL_MAX);
    invalid_measure = VI.GetInvalidMeasureValue(vipins);
    CHECK(invalid_measure == -DBL_MAX);

	// V Range:
    VI.SetRailsV(vibpins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.SetMeasureVRange (vipins, OVI_MAX_VOLTAGE);
    FloatM1D meas_range = VI.GetMeasureVRange(vipins);
    CHECK(meas_range == OVI_MAX_VOLTAGE);    
    VI.SetMeasureVRange (vipins, OVI_MIN_VOLTAGE);
    FloatM1D meas_range1 = VI.GetMeasureVRange(vipins);
    CHECK(meas_range1 == -OVI_MIN_VOLTAGE);    
    VI.SetMeasureVRange (vipins, OVI_MIN_VOLTAGE);
    meas_range1 = VI.GetMeasureVRange(vipins);
    CHECK(meas_range1 == -OVI_MIN_VOLTAGE);    

    VI.SetMeasureVRange (vipins, 15.99);
    meas_range = VI.GetMeasureVRange(vipins);
    CHECK(meas_range == 16);
    VI.SetMeasureVRange (vipins, -15.99);
    meas_range1 = VI.GetMeasureVRange(vipins);
    CHECK(meas_range1 == 16);
        
    VI.SetMeasureVRange (vipins, 7.99);
    meas_range = VI.GetMeasureVRange(vipins);
    CHECK(meas_range == 16);
    VI.SetMeasureVRange (vipins, -7.99);
    meas_range1 = VI.GetMeasureVRange(vipins);
    CHECK(meas_range1 == 16);

    VI.SetMeasureVRange (vipins, 3.99);
    meas_range = VI.GetMeasureVRange(vipins);
    CHECK(meas_range == 16);
    VI.SetMeasureVRange (vipins, -3.99);
    meas_range = VI.GetMeasureVRange(vipins);
    CHECK(meas_range == 16);
        
    VI.SetMeasureVRange (vipins, 1.99);
    meas_range = VI.GetMeasureVRange(vipins);
    CHECK(meas_range == 16);
    VI.SetMeasureVRange (vipins, -1.99);
    meas_range = VI.GetMeasureVRange(vipins);
    CHECK(meas_range == 16);
        

	// I Range:
    VI.ForceV (vipins, 0 V);
    VI.SetRailsV(vipins, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.SetMeasureIRange (vipins, OVI_MAX_CURRENT);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == OVI_MAX_CURRENT);    
    VI.SetMeasureIRange (vipins, OVI_MIN_CURRENT);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == -OVI_MIN_CURRENT);    

    VI.SetMeasureIRange (vipins, 4.99e-6);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 5e-6);    
    VI.SetMeasureIRange (vipins, -4.99e-6);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 5e-6);    

    VI.SetMeasureIRange (vipins, 4.99e-5);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 5e-5);    
    VI.SetMeasureIRange (vipins, -4.99e-5);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 5e-5);    

    VI.SetMeasureIRange (vipins, 4.99e-4);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 5e-4);    
    VI.SetMeasureIRange (vipins, -4.99e-4);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 5e-4);    

    VI.SetMeasureIRange (vipins, 4.99e-3);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 5e-3);    
    VI.SetMeasureIRange (vipins, -4.99e-3);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 5e-3);    

    VI.SetMeasureIRange (vipins, .099);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 1);    
    VI.SetMeasureIRange (vipins, -.099);
    meas_range = VI.GetMeasureIRange(vipins);
    CHECK(meas_range == 1);    



    VI.SetMeasureIRange (vipins4bds, .049);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 0.05);    
    VI.SetMeasureIRange (vipins4bds, -.049);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 0.05);    
    
    // set ForceIrange and MeasureIrange to the 5 mA
    VI.ForceI (vipins4bds, 1 mA);
    // I range should not change in FI mode:
    VI.SetMeasureIRange (vipins4bds, 5 uA);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5 mA);

	// V Range with Start:
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_VOLTAGE, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == OVI_MAX_VOLTAGE);      
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vipins);
    CHECK(meas_range1 == -OVI_MIN_VOLTAGE);    

    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 15.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins);
    CHECK(meas_range == 16);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, -15.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vipins);
    CHECK(meas_range1 == 16);
      
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, -7.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range1 == 16);


        
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, -1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
  

    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_VOLTAGE, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == OVI_MAX_VOLTAGE);    
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range1 == -OVI_MIN_VOLTAGE);    
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range1 == -OVI_MIN_VOLTAGE);    

    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 15.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -15.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range1 == 16);
        
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 7.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -7.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range1 == 16);

    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
        
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == 16);
                
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, 
    	VI_MEASURE_AVERAGE, OVI_MAX_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range1 == OVI_MAX_VOLTAGE);    


	// I Range with Start:
    VI.ForceV (vipins4bds, 0 V);
    VI.SetRailsV(vipins4bds, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == OVI_MAX_CURRENT);    
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MIN_CURRENT, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == -OVI_MIN_CURRENT);    

    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-6, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5e-6);    
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-6, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5e-6);    

    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-5, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5e-5);    
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-5, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5e-5);    

    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-4, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5e-4);    
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-4, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5e-4);    

    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-3, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5e-3);    
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-3, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5e-3);    

    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, .099, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 1);    
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, -.099, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 1);    

    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, .049, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == .05);    
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, -.049, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == .05);    
   
    // set ForceIrange and MeasureIrange to the 5 mA
    VI.ForceI (vipins4bds, 1 mA);
    // I range should not change in FI mode:
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 uA, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == 5 mA);

	// Multisite range test----------------------------------------------------
    FloatM1D meas_range_set, meas_range_exp;
    CHECKER_FILL_M1D (meas_range_set, vipins4bds.GetNumPins(), 1, 5);
    CHECKER_FILL_M1D (meas_range_exp, vipins4bds.GetNumPins(), 16, 16);

    VI.ForceV (vipins4bds, 0 V);
    VI.SetRailsV(vipins4bds, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.SetMeasureVRange (vipins4bds, meas_range_set);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == meas_range_exp);    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureVRange (vipins4bds, OVI_MAX_VOLTAGE);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, 
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(vipins4bds.GetNumPins(), 1), 
        FloatM1D(vipins4bds.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == meas_range_exp);    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureVRange (vipins4bds, OVI_MAX_VOLTAGE);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(vipins4bds.GetNumPins(), 1), 
        FloatM1D(vipins4bds.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == meas_range_exp);    

    CHECKER_FILL_M1D (meas_range_set, vipins4bds.GetNumPins(), 1e-3, 2e-4);
    CHECKER_FILL_M1D (meas_range_exp, vipins4bds.GetNumPins(), 5e-3, 5e-4);
    VI.SetMeasureIRange (vipins4bds, meas_range_set);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == meas_range_exp);    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureIRange (vipins4bds, OVI_MAX_CURRENT);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I,
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(vipins4bds.GetNumPins(), 1), 
        FloatM1D(vipins4bds.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == meas_range_exp);    

	// Samples ---------------------------------------------------------------
    VI.SetRailsV(vipins4bds, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
	VI.SetMeasureSamples (vipins4bds, 1);
    UnsignedM1D samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == 1);    
	VI.SetMeasureSamples (vipins4bds, OVI_MAX_SAMPLES);    
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == OVI_MAX_SAMPLES);    

    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == 1);    
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == OVI_MAX_SAMPLES);    

    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == 1);    
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == OVI_MAX_SAMPLES);    

    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == 1);    
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == OVI_MAX_SAMPLES);    

	// Samples multisite:
    UnsignedM1D samples_set;
    CHECKER_FILL_M1D (samples_set, vipins4bds.GetNumPins(), 2, 5);
	VI.SetMeasureSamples (vipins4bds, samples_set);
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == samples_set);    

	VI.SetMeasureSamples (vipins4bds, 1);
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, 
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(vipins4bds.GetNumPins(), 1), samples_set, 
        FloatM1D(vipins4bds.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == samples_set);    
 
	VI.SetMeasureSamples (vipins4bds, 1);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, 
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(vipins4bds.GetNumPins(), 1 mA), samples_set, 
        FloatM1D(vipins4bds.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == samples_set);    

	VI.SetMeasureSamples (vipins4bds, 1);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(vipins4bds.GetNumPins(), 1), samples_set, 
        FloatM1D(vipins4bds.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == samples_set);    

	// Delay ---------------------------------------------------------------
    VI.SetRailsV(vipins4bds, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
	VI.SetMeasureDelay (vipins4bds, SAMPLE_PERIOD_MINIMUM);
    FloatM1D delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
	VI.SetMeasureDelay (vipins4bds, SAMPLE_PERIOD_MAXIMUM);    
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	OVI_MAX_CURRENT, OVI_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

	// Delay multisite:
    FloatM1D delay_set;
    CHECKER_FILL_M1D (delay_set, vipins4bds.GetNumPins(), 1 msec, 2 msec);
	VI.SetMeasureDelay (vipins4bds, delay_set);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

    VI.ClearMeasurements (vipins4bds);
	VI.SetMeasureDelay (vipins4bds, SAMPLE_PERIOD_MINIMUM);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, 
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(vipins4bds.GetNumPins(), 1),
        FloatM1D(vipins4bds.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	VI.SetMeasureDelay (vipins4bds, SAMPLE_PERIOD_MINIMUM);
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, 
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(vipins4bds.GetNumPins(), 1 mA), 
        FloatM1D(vipins4bds.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	VI.SetMeasureDelay (vipins4bds, SAMPLE_PERIOD_MINIMUM);
    VI.StartMeasureDiff (vipins4bds, vipins4bds, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(vipins4bds.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(vipins4bds.GetNumPins(), 1),
        FloatM1D(vipins4bds.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	// Filter - should not change
   	VI.SetMeasureFilter (vipins4bds, VI_FILTER_LOW_PASS, 10 kHz);
    VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(vipins4bds);
    CHECK(filter_type == VI_FILTER_BYPASS);

    FloatM1D filter_freq = VI.GetMeasureFilterFrequency(vipins4bds);
    CHECK(filter_freq == 100e3);
   
   	VI.SetMeasureFilter (vipins4bds, VI_FILTER_BYPASS, 10 kHz);
    filter_type = VI.GetMeasureFilterType(vipins4bds);
    CHECK(filter_type == VI_FILTER_BYPASS);

	// Measure method:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
	MeasureMethodS meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL);

    VI.SetMeasureMethod (MEASURE_SERIAL);
	meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_SERIAL);
    
  	// Initialize measure:
    VI.SetRailsV(vipins4bds, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
   	VI.SetMeasureFilter (vipins4bds, VI_FILTER_LOW_PASS, 10 kHz);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1, 20, 10 usec);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 10 mA, 20, 10 usec);
	VI.SetMeasureMethod(MEASURE_SERIAL);
    VI.InitializeMeasure (vipins4bds);
    delay = VI.GetMeasureDelay (vipins4bds);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    samples = VI.GetMeasureSamples (vipins4bds);
    CHECK(samples == 1);    
    invalid_measure = VI.GetInvalidMeasureValue(vipins4bds);
    CHECK(invalid_measure == UTL_FAIL_VALUE);
    filter_type = VI.GetMeasureFilterType(vipins4bds);
    CHECK(filter_type == VI_FILTER_BYPASS);
    meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range == OVI_MAX_VOLTAGE);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range == OVI_MAX_CURRENT);
	meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL); 
    // Extended mode
    VI.SetRailsV(vipins4bds, OVI_MAX_VOLTAGE, OVI_MIN_VOLTAGE);
    VI.InitializeMeasure (vipins4bds);
    meas_range1 = VI.GetMeasureVRange(vipins4bds);
    CHECK(meas_range1 == OVI_MAX_VOLTAGE);
    meas_range1 = VI.GetMeasureIRange(vipins4bds);
    CHECK(meas_range1 == OVI_MAX_CURRENT);
  
  	// Immediate measures: -----------------------------------------------------  
	// Start from the opposite mode:
    FloatM2D dummy;
    VI.SetMeasureSamples (vipins4bds, 100);
    VI.MeasureISamples (vipins4bds, dummy, 1 mA);
    VI.SetInvalidMeasureValue (vipins4bds, 9999);    
    
    // V average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resvM1D;  
    VI.MeasureVAverage (vipins4bds, resvM1D, 1 V); 		// Unsized, sim val
    VIMeasureTypeM1D meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_V);
    VIMeasureModeM1D meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resvM1D == 1);
    CHECK(resvM1D.GetSize() == vipins4bds.GetNumPins());    

    FloatM1D sim_setM1D;
    CHECKER_FILL_M1D (sim_setM1D, vipins4bds.GetNumPins(), 2, 3);
    VI.MeasureVAverage (vipins4bds, resvM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resvM1D == sim_setM1D);

	resvM1D = 0;
    VI.MeasureVAverage (vipins4bds, resvM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvM1D == 9999);

    FloatM resvpM;  
    VI.MeasureVAverage (vipins[0], resvpM, 1 V);		// Single pin
    CHECK(resvpM == 1);

    // V average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVAverage (vipins4bds, resvM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resvM1D == 9999);

    // V samples, parallel:
    VI.MeasureIAverage (vipins4bds, resvM1D, 1 mA);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resvM2D;  
    VI.MeasureVSamples (vipins4bds, resvM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resvM2D == 1);
    CHECK(resvM2D.GetSize(2) == vipins4bds.GetNumPins());    
    CHECK(resvM2D.GetSize(1) == 100);    

    FloatM2D sim_setM2D (vipins4bds.GetNumPins(), 100);
    sim_setM2D.SetValue(0, FloatM1D(100, 1 V));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 V));
    VI.MeasureVSamples (vipins4bds, resvM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resvM2D == sim_setM2D);

	resvM2D = 0;
    VI.MeasureVSamples (vipins4bds, resvM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvM2D == 9999);

    FloatM1D resvpM1D;  
    VI.MeasureVSamples (vipins4bds[0], resvpM1D, 1 V);		// Single pin
    CHECK(resvpM1D == 1);

    // V samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVSamples (vipins4bds, resvM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resvM2D == 9999);

	/////////////////////////////////////////////
	//
	//	incorporate SPR150525
	//

	FloatM1D a_result( 5 );
	FloatM1D a_sim	 ( 5 );

	a_sim.Slice(0,0) = 0.798;
	a_sim.Slice(1,1) = 1.798;
	a_sim.Slice(2,2) = 2.798;
	a_sim.Slice(3,3) = 3.798;
	a_sim.Slice(4,4) = 4.798;

	PinM	OviPin = "oviPin3";
	VI.SetMeasureSamples( OviPin, 3 );
	VI.MeasureVSamples	( OviPin, a_result, a_sim );

#if 0
	std::cout << "\t #######  SPR 150525 ######## " << std::endl;
	std::cout << "\t #######  a_sim    " << a_sim << std::endl;
	std::cout << "\t #######  a_result " << a_result << std::endl;
#endif
	CHECK_EQUAL( a_sim[ 0 ], a_result[ 0 ] );
	CHECK_EQUAL( a_sim[ 1 ], a_result[ 1 ] );
	CHECK_EQUAL( a_sim[ 2 ], a_result[ 2 ] );
	CHECK_EQUAL( 0.0, 		 a_result[ 3 ] );
	CHECK_EQUAL( 0.0, 		 a_result[ 4 ] );

	//
	//	end of  SPR150525
	//
	/////////////////////////////////////////////

    // Vdiff average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resvdM1D;  
    VI.MeasureVdiffAverage (vipins4bds, refpins, resvdM1D, 1 V); 	// Unsized, sim val
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resvdM1D == 1);
    CHECK(resvdM1D.GetSize() == vipins4bds.GetNumPins());    
	  PinML refs = VI.GetMeasureRefPins();
    CHECK(refpins == refs);
    
    VI.MeasureVdiffAverage (vipins4bds, refpins, resvdM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resvdM1D == sim_setM1D);

	resvdM1D = 0;
    VI.MeasureVdiffAverage (vipins4bds, refpins, resvdM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvdM1D == 9999);

    VI.MeasureVdiffAverage (vipins[0], refpins[0], resvpM, 1 V);		// Single pin
    CHECK(resvpM == 1);
	refs = VI.GetMeasureRefPins();
    CHECK(PinML(refpins[0]) == refs);

    // Vdiff average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvdM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVdiffAverage (vipins4bds, refpins, resvdM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resvdM1D == 9999);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (vipins4bds, resvM1D, 1 mA);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resvdM2D;  
    VI.MeasureVdiffSamples (vipins4bds, refpins, resvdM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resvdM2D == 1);
    CHECK(resvdM2D.GetSize(2) == vipins4bds.GetNumPins());    
    CHECK(resvdM2D.GetSize(1) == 100);    
	refs = VI.GetMeasureRefPins();
    CHECK(refpins == refs);

    VI.MeasureVdiffSamples (vipins4bds, refpins, resvdM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resvdM2D == sim_setM2D);

	resvdM2D = 0;
    VI.MeasureVdiffSamples (vipins4bds, refpins, resvdM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvdM2D == 9999);

    FloatM1D resvpdM1D;  
    VI.MeasureVdiffSamples (vipins[0], refpins[0], resvpdM1D, 1 V);		// Single pin
    CHECK(resvpdM1D == 1);
	refs = VI.GetMeasureRefPins();
    CHECK(PinML(refpins[0]) == refs);

    // Vdiff  samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvdM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVdiffSamples (vipins4bds, refpins, resvdM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resvdM2D == 9999);

    // I average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resiM1D;  
    VI.MeasureIAverage (vipins4bds, resiM1D, 1 mA); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resiM1D == 1 mA);
    CHECK(resiM1D.GetSize() == vipins4bds.GetNumPins());    

    CHECKER_FILL_M1D (sim_setM1D, vipins4bds.GetNumPins(), 2 mA, 3 mA);
    VI.MeasureIAverage (vipins4bds, resiM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resiM1D == sim_setM1D);

	resiM1D = 0;
    VI.MeasureIAverage (vipins4bds, resiM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resiM1D == 9999);

    FloatM resipM;  
    VI.MeasureIAverage (vipins[0], resipM, 1 mA);		// Single pin
    CHECK(resipM == 1 mA);

    // I average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resiM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureIAverage (vipins4bds, resiM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resiM1D == 9999);

    // V samples, parallel:
    VI.MeasureVAverage (vipins4bds, resvM1D, 1 V);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resiM2D;  
    VI.MeasureISamples (vipins4bds, resiM2D, 1 mA); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resiM2D == 1 mA);
    CHECK(resiM2D.GetSize(2) == vipins4bds.GetNumPins());    
    CHECK(resiM2D.GetSize(1) == 100);    

    sim_setM2D.SetValue(0, FloatM1D(100, 1 mA));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 mA));
    VI.MeasureISamples (vipins4bds, resiM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resiM2D == sim_setM2D);

	resiM2D = 0;
    VI.MeasureISamples (vipins4bds, resiM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resiM2D == 9999);

    FloatM1D resipM1D;  
    VI.MeasureISamples (vipins[0], resipM1D, 1 mA);		// Single pin
    CHECK(resipM1D == 1 mA);

    // V samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resiM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureISamples (vipins4bds, resiM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resiM2D == 9999);

	/////////////////////////////////////////////
	//
	//	incorporate SPR150525
	//

	VI.SetMeasureSamples( OviPin, 2 );
	VI.MeasureISamples	( OviPin, a_result, a_sim );

#if 0
	std::cout << "\t #######  SPR 150525 ######## " << std::endl;
	std::cout << "\t #######  a_sim    " << a_sim << std::endl;
	std::cout << "\t #######  a_result " << a_result << std::endl;
#endif
	CHECK_EQUAL( a_sim[ 0 ], a_result[ 0 ] );
	CHECK_EQUAL( a_sim[ 1 ], a_result[ 1 ] );
	CHECK_EQUAL( 0.0, 		 a_result[ 2 ] );
	CHECK_EQUAL( 0.0, 		 a_result[ 3 ] );
	CHECK_EQUAL( 0.0, 		 a_result[ 4 ] );

	//
	//	end of  SPR150525
	//
	/////////////////////////////////////////////


	// Immediate measurements with StartMeasure.
    // The parallel/serial doesn't need to be varied here since it's the
    // same code being executed as in the above cases. Also the sim values,
    // pin interface need to be checked once since it's the same Read for all
    // types of measures.
    // V average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resrM1D;  
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (vipins4bds, resrM1D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resrM1D == 1);
    CHECK(resrM1D.GetSize() == vipins4bds.GetNumPins());    

    CHECKER_FILL_M1D (sim_setM1D, vipins4bds.GetNumPins(), 2, 3);
    VI.MeasureVAverage (vipins4bds, resrM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resrM1D == sim_setM1D);

	resrM1D = 0;
	VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (vipins4bds, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);

    FloatM resrpM;  
    VI.StartMeasure (vipins4bds[0], VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (vipins4bds[0], resrpM, 1 V); 	// Single pin
    CHECK(resrpM == 1);

    // V samples, parallel:
    VI.MeasureIAverage (vipins4bds, resvM1D, 1 mA);
    FloatM2D resrM2D;  
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resrM2D == 1);
    CHECK(resrM2D.GetSize(2) == vipins4bds.GetNumPins());    
    CHECK(resrM2D.GetSize(1) == 100);    

    sim_setM2D.SetValue(0, FloatM1D(100, 1 V));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 V));
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resrM2D == sim_setM2D);

	resrM2D = 0;
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);

    FloatM1D resrpM1D;  
    VI.StartMeasure (vipins4bds[0], VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (vipins4bds[0], resrpM1D, 1 V);		// Single pin
    CHECK(resrpM1D == 1);

	// Vdiff average, parallel
	resrM1D = 0;
    VI.StartMeasureDiff (vipins4bds, refpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (vipins4bds, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (vipins4bds, resvM1D, 1 mA);
	resrM2D = 0;
    VI.StartMeasureDiff (vipins4bds, refpins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// I average, parallel
	resrM1D = 0;
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (vipins4bds, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // I samples, parallel:
    VI.MeasureVAverage (vipins4bds, resvM1D, 1 V);
	resrM2D = 0;
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// Immediate measurements with StartMeasure composite.
    // The parallel/serial doesn't need to be varied here since it's the
    // same code being executed as in the above cases. Also the sim values,
    // pin interface have been checked once above.
    // V average, parallel:
	resrM1D = 0;
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_AVERAGE, 16 V, 100, 10 usec);
    VI.ReadMeasureAverage (vipins4bds, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // V samples, parallel:
	resrM2D = 0;
    VI.MeasureIAverage (vipins4bds, resvM1D, 1 mA);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_SAMPLES, 16 V, 100, 10 usec);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// Vdiff average, parallel
	resrM1D = 0;
    VI.StartMeasureDiff (vipins4bds, refpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 16 V, 100, 10 usec);
    VI.ReadMeasureAverage (vipins4bds, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (vipins4bds, resvM1D, 1 mA);
	resrM2D = 0;
    VI.StartMeasureDiff (vipins4bds, refpins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, 16 V, 100, 10 usec);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// I average, parallel
	resrM1D = 0;
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 mA, 100, 10 usec);
    VI.ReadMeasureAverage (vipins4bds, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    FloatM ganged;
    VI.ReadMeasureGanged (vipins4bds, ganged, UTL_VOID); // VOID M sim val
    CHECK(ganged == 9999);  // expect the invalid measure value when timeout occurs

    VI.ReadMeasureGanged (vipins4bds, ganged, 1 mA); // sim val
    CHECK(ganged == 1 mA);

    // I samples, parallel:
    VI.MeasureVAverage (vipins4bds, resvM1D, 1 V);
	resrM2D = 0;
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5 mA, 100, 10 usec);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (vipins4bds);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    
    // Clear measurements, measure count, wait:
    VI.ClearMeasurements (vipins4bds);
    VI.StartMeasure (vipins4bds, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5 mA, 100, 10 usec);
    BoolM1D tmout = VI.Wait (vipins4bds);
    CHECK(tmout == false);
    VI.ReadMeasureSamples (vipins4bds, resrM2D, FloatM2D(UTL_VOID)); 

	UnsignedM1D countM1D;
    VI.ReadMeasureCount (vipins4bds, countM1D, 100); //M1D unsized
    CHECK(countM1D == 100);    

    VI.ReadMeasureCount (vipins4bds, countM1D, UnsignedM1D(UTL_VOID)); //M1D sized, void sim val
    CHECK(countM1D == 0);    
    
	UnsignedM countM;
    VI.ReadMeasureCount (vipins4bds[0], countM, 50); //pin based
    CHECK(countM == 50);  
  
}

TEST(Compensation)
{
    DumpDebug0("Testing compensation APIs");
    PinML vipins4bds	("oviPin3+oviPin9");

    VI.Initialize (vipins4bds);

    VI.Force (vipins4bds, VI_FORCE_V, 0, OVI_MAX_VOLTAGE, OVI_MAX_CURRENT, OVI_MIN_CURRENT);
    VICompensationTypeM1D comp_type_before = VI.GetCompensationVType (vipins4bds);
 	  VI.SetBandwidthV (vipins4bds, VI_COMP_MIN_RISE_TIME, DBL_MAX);
    VICompensationTypeM1D comp_type = VI.GetCompensationVType (vipins4bds);
    // CHECK_EQUAL(comp_type_before, comp_type);  //The bandwidth setting should not change RISE_TIME is not supported
    CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, comp_type);
    FloatM1D cload = VI.GetCompensationVCload (vipins4bds);

    CHECK(cload == DBL_MAX);

    VICompensationTypeM1D comp_type_set;
    CHECKER_FILL_M1D (comp_type_set, vipins4bds.GetNumPins(), 
    VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_SETTLING_TIME);

	  VI.ForceI (vipins4bds, 0);
 	  VI.SetBandwidthV (vipins4bds, comp_type_set, FloatM1D(vipins4bds.GetNumPins(), DBL_MAX));
    comp_type = VI.GetCompensationVType (vipins4bds);
    CHECK_EQUAL(comp_type , comp_type_set);

    cload = VI.GetCompensationVCload (vipins4bds);
    CHECK(cload == DBL_MAX);

 	  VI.SetDefaultBandwidth (vipins4bds);
    comp_type = VI.GetCompensationVType (vipins4bds);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, comp_type );
    cload = VI.GetCompensationVCload (vipins4bds);
    CHECK_EQUAL(0, cload );
}

TEST(Miscellaneous)
{
    DumpDebug0("Testing miscellaneous APIs");
    PinML vipins4bds	("oviPin3+oviPin9");

	// Timeout:
    VI.SetTimeout (2 sec);
    FloatS timeout = VI.GetTimeout();
    CHECK(timeout == 2);

	// Charge:
    BoolM1D charge_timeout = VI.WaitForCharge (vipins4bds);
    CHECK(charge_timeout == false);
    FloatM1D credit = VI.ReadDutyCycleCredit (vipins4bds);
    CHECK(credit == 1);

    // Accuracy:
    VI.SetAccuracy (vipins4bds, VI_ACCURACY_HIGH);
    VIAccuracyM1D accuracy = VI.GetAccuracy (vipins4bds);
    CHECK(accuracy == VI_ACCURACY_HIGH);
    VI.SetAccuracy (vipins4bds, VI_ACCURACY_LOW);
    accuracy = VI.GetAccuracy (vipins4bds);
    CHECK(accuracy == VI_ACCURACY_HIGH);

	// Alarms:
    IntM1D alarms = VI.ReadAlarms(vipins4bds);
    CHECK(alarms == VI_ALARM_NONE);
}

TEST(Initialize)
{
    DumpDebug0("Testing Initialize APIs");
    PinML vipins4bds	("oviPin3+oviPin9");

	// Start from different settings:
 	  VI.SetBandwidthV (vipins4bds, VI_COMP_MIN_RISE_TIME, DBL_MAX);
    VI.SetSwitchMode (vipins4bds, VI_SWITCH_HOT);
    VI.ConnectDZ (vipins4bds, VI_MODE_LOCAL);
    VI.Connect (vipins4bds, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Force (vipins4bds, VI_FORCE_V, 1 V, 5 V, 5 mA, 5 mA, -5 mA, UTL_VOID);
    VI.Force (vipins4bds, VI_FORCE_I, 1 mA, 5 mA, 5 V, 4 V, -4 V, UTL_VOID);
    VI.Gate (vipins4bds, VI_GATE_ON);
    VI.StartMeasure (vipins4bds, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5 V, 100, 10 usec);
    VI.SetInvalidMeasureValue (vipins4bds, 9999);
    
	  VI.Initialize (vipins4bds);

	// Config:
    FloatM1D config_v = VI.GetConfigV (vipins4bds); 
    FloatM1D config_i = VI.GetConfigI (vipins4bds); 
    VIConfigModeM1D config_mode = VI.GetConfigMode (vipins4bds); 
    CHECK_CLOSE(OVI_MAX_VOLTAGE, config_v, Precision);
    CHECK_CLOSE(OVI_MAX_CURRENT, config_i, Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

    config_v = VI.GetConfigV (vipins4bds); 
    config_i = VI.GetConfigI (vipins4bds); 
    config_mode = VI.GetConfigMode (vipins4bds); 
    CHECK_CLOSE(OVI_MAX_VOLTAGE, config_v, Precision);
    CHECK_CLOSE(OVI_MAX_CURRENT, config_i, Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

	// Connect:
    VISwitchModeM1D switch_mode = VI.GetSwitchMode (vipins4bds); 
    CHECK_EQUAL(VI_SWITCH_AUTO, switch_mode);
    VIConnectPathM1D connect_path = VI.GetConnectPath (vipins4bds); 
    CHECK_EQUAL(VI_DISCONNECTED, connect_path);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (vipins4bds); 
    CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
    connect_mode = VI.GetConnectDZMode (vipins4bds); 
    CHECK_EQUAL(VI_MODE_REMOTE, connect_mode);
    VIGateStateM1D gate_state = VI.GetGateState (vipins4bds); 
    CHECK_EQUAL(VI_GATE_OFF_LOZ, gate_state);

	// Triggers:
    ConnectStateM1D connect_state = VI.GetMeasureTriggerConnectState (
    	vipins4bds, VI_TRIGGER_START);
    CHECK(connect_state == CONNECT_OFF);
    connect_state = VI.GetMeasureTriggerConnectState(
    	vipins4bds, VI_TRIGGER_STEP);
    CHECK(connect_state == CONNECT_OFF);

    StringS1D sync_ref = VI.GetMeasureTriggerSyncRef (
    	vipins4bds, VI_TRIGGER_START);
    CHECK(sync_ref == "");
    sync_ref = VI.GetMeasureTriggerSyncRef (
    	vipins4bds, VI_TRIGGER_STEP);
    CHECK(sync_ref == "");
    
    // Rails:
    FloatM1D vmax = VI.GetRailVmax(vipins4bds);
    CHECK(vmax == OVI_MAX_VOLTAGE);
    FloatM1D vmin = VI.GetRailVmin(vipins4bds);
    CHECK(vmin == OVI_MIN_VOLTAGE);
    FloatM1D vminb = VI.GetRailVmin(vipins4bds);
    CHECK(vminb == OVI_MIN_VOLTAGE);

    // Accuracy:
    VIAccuracyM1D accuracy = VI.GetAccuracy (vipins4bds);
    CHECK(accuracy == VI_ACCURACY_HIGH);

    // Compensation:
    VICompensationTypeM1D comp_type = VI.GetCompensationVType (vipins4bds);
    CHECK(comp_type == VI_COMP_MIN_OVERSHOOT);
    FloatM1D cload = VI.GetCompensationVCload (vipins4bds);
    CHECK(cload == 0);

	// Force:
    FloatM1D clamp = VI.GetClampImax (vipins4bds);
    CHECK_EQUAL(OVI_INIT_ICLAMP_MAX, clamp);
    clamp = VI.GetClampImin (vipins4bds);
    CHECK_EQUAL(OVI_INIT_ICLAMP_MIN, clamp);
    clamp = VI.GetClampVmax (vipins4bds);
    CHECK_EQUAL(OVI_INIT_VCLAMP_MAX, clamp);
    clamp = VI.GetClampVmin (vipins4bds);
    CHECK_EQUAL(OVI_INIT_VCLAMP_MIN, clamp);
    
    FloatM1D force = VI.GetForceV (vipins4bds);
    CHECK_EQUAL(0, force);
    force = VI.GetForceI (vipins4bds);
    CHECK_EQUAL(OVI_INIT_IRANGE, force);
    
    FloatM1D force_range = VI.GetForceVRange (vipins4bds);
    CHECK_EQUAL(OVI_INIT_VRANGE, force_range);
    force_range = VI.GetForceIRange (vipins4bds);
    CHECK_EQUAL(OVI_INIT_IRANGE, force_range);
    
    VIForceTypeM1D force_type = VI.GetForceType (vipins4bds);
    CHECK_EQUAL(VI_FORCE_V, force_type);

	// Measure setup:
    FloatM1D invalid_measure = VI.GetInvalidMeasureValue(vipins4bds);
    CHECK_EQUAL(UTL_FAIL_VALUE, invalid_measure);
    FloatS timeout = VI.GetTimeout();
    CHECK_EQUAL(1, timeout);

    FloatM1D meas_range = VI.GetMeasureVRange(vipins4bds);
    CHECK_EQUAL(OVI_INIT_VRANGE, meas_range);
    meas_range = VI.GetMeasureIRange(vipins4bds);
    CHECK_EQUAL(OVI_INIT_IRANGE, meas_range);
    
    UnsignedM1D samples = VI.GetMeasureSamples(vipins4bds);
    CHECK_EQUAL(1, samples);

    FloatM1D delay = VI.GetMeasureDelay(vipins4bds);
    CHECK_EQUAL(SAMPLE_PERIOD_MINIMUM, delay );

    VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(vipins4bds);
    CHECK_EQUAL(VI_FILTER_BYPASS, filter_type);

    FloatM1D filter_freq = VI.GetMeasureFilterFrequency(vipins4bds);
    CHECK_EQUAL(100e3, filter_freq);

    VIMeasureTypeM1D meas_type = VI.GetMeasureType (vipins4bds);
    CHECK_EQUAL(VI_MEASURE_UNDEFINED, meas_type);

    VIMeasureModeM1D meas_mode = VI.GetMeasureMode (vipins4bds);
    CHECK_EQUAL(VI_MEASURE_AVERAGE, meas_mode);

    MeasureMethodS meas_method = VI.GetMeasureMethod();
    CHECK_EQUAL(MEASURE_PARALLEL, meas_method);
}
  //  Come back to the a bus connection

TEST(ABUSConnection)
{
    DumpDebug0("Testing ABUS connection");
    PinML vibpins	("oviPin9");
    PinML vipins 	("oviPin1");
    PinML dvmpin	("dvmpin");
    
    Sites saved_sites = ActiveSites; 
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
    {
    	RunTime.SetActiveSites (*siter);

		// Cal bus local:
	    SYS.Connect (vipins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			         dvmpin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
        
    	VIConnectPathM1D connect_path = VI.GetConnectPath (vipins); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path);

	    SYS.Disconnect (vipins, dvmpin); 
    	connect_path = VI.GetConnectPath (vipins); 
    	CHECK_EQUAL(VI_DISCONNECTED, connect_path);

		// ABUS local:
	    SYS.Connect (vipins,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			         vibpins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 
        
    	connect_path = VI.GetConnectPath (vipins); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path);
    	connect_path = VI.GetConnectPath (vibpins); 
    	CHECK_EQUAL(VI_TO_ABUS, connect_path );

	    SYS.Disconnect (vipins, vibpins); 
    	connect_path = VI.GetConnectPath (vipins); 
    	CHECK_EQUAL(VI_DISCONNECTED, connect_path );
    	connect_path = VI.GetConnectPath (vibpins); 
    	CHECK_EQUAL(VI_DISCONNECTED, connect_path );

    }
    RunTime.SetActiveSites (saved_sites);    
}



TEST(Delays)
{
    DumpDebug0("Testing settling delays");
    PinML vipins 	("oviPin3");

    UTL_DELAY_MANAGER* delay_man = UTL_DELAY_MANAGER::GetDelayManager();
    VI.Disconnect (vipins);

	// Connect:
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_LOCAL);
	CHECK_CLOSE(400 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_REMOTE);
	CHECK_CLOSE(400 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Disconnect (vipins);
	CHECK_CLOSE(200 usec, delay_man->GetLastQueuedDelay(), 1 usec);

    VI.Connect (vipins, VI_TO_DUT, VI_MODE_LOCAL);
	CHECK_CLOSE(400 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_REMOTE);
	CHECK_CLOSE(400 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Disconnect (vipins);
	CHECK_CLOSE(200 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    
    // Gate on:
	VI.SetBandwidthV (vipins, VI_COMP_MIN_OVERSHOOT, 0);    
    VI.SetMeasureIRange(vipins, 50 uA);
    VI.ForceV (vipins, 5 V);						  // won't post
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_LOCAL);  // post a connect delay
	CHECK_CLOSE(400 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check connect delay
    VI.Gate (vipins, VI_GATE_ON);					  // post ForceV delay
	CHECK_CLOSE(1170 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    VI.Disconnect (vipins);						  // post disconnect delay
	CHECK_CLOSE(200 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check disconnect delay
    VI.Gate (vipins, VI_GATE_OFF_LOZ);				  // post ForceV delay
	CHECK_CLOSE(1170 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay

    VI.ForceV (vipins, 1 V);						  // won't post
    VI.Connect (vipins, VI_TO_DUT, VI_MODE_LOCAL);  // post a connect delay
    VI.Gate (vipins, VI_GATE_ON);					  // post ForceV delay
	CHECK_CLOSE(884 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    VI.Disconnect (vipins);						  // post disconnect delay
    VI.Gate (vipins, VI_GATE_OFF_LOZ);				  // post ForceV delay
	CHECK_CLOSE(884 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay


    struct test_data
    {
    	double vforce, irange, texp;
        VICompensationTypeS comp;
    } OVI_test_data[] =
    {
// the measure range does not affect the settling delays on the ovi

    	{9, 	5 uA, 	1170 usec, 	VI_COMP_MIN_OVERSHOOT},  // lrg cap
    	{9, 	50 uA, 	1170 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	500 uA, 1170 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	5 mA, 	1170 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	50 mA, 	1170 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{-9, 	50 mA, 	1170 usec, 	VI_COMP_MIN_OVERSHOOT},

    	{16, 	5 uA, 	1372.9 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	50 uA, 	1372.9 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	500 uA, 1372.9 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	5 mA, 	1372.9 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	50 mA, 	1372.9 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{-16, 50 mA, 	1372.9 usec, 	VI_COMP_MIN_OVERSHOOT},
 {9999},
    	{9, 	5 uA, 	100 usec, 	VI_COMP_MIN_SETTLING_TIME},  // smcap
    	{9, 	50 uA, 	100 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	500 uA, 100 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	5 mA, 	100 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	50 mA, 	100 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{-9, 	1 A, 	  100 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{16, 	5 uA, 	202.9 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	50 uA, 	202.9 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	500 uA, 202.9 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	5 mA, 	202.9 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	50 mA, 	202.9 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{-16, 1  A, 	202.9 usec, 	VI_COMP_MIN_SETTLING_TIME},

        {9999}
    };
    
	// OVI ForceV
    VI.Gate(vipins, VI_GATE_ON);					
	for (int i = 0; OVI_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vipins, OVI_test_data[i].comp, 0);    
    	VI.ForceV (vipins, 0 V);
    	VI.SetMeasureIRange (vipins, OVI_test_data[i].irange);
    	VI.ForceV (vipins, OVI_test_data[i].vforce);						  
		CHECK_CLOSE(OVI_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
    
	// OVI ForceV with clamps
	for (int i = 0; OVI_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vipins, OVI_test_data[i].comp, 0);    
    	VI.Force (vipins, VI_FORCE_V, 0 V, 16 V, 100 mA);
    	VI.SetMeasureIRange (vipins, OVI_test_data[i].irange);
    	VI.ForceV (vipins, OVI_test_data[i].vforce);						  
		CHECK_CLOSE(OVI_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
}


/* //From PropMGR
TEST(Dump)
{
  // get pin
  PinM  allOviPinsM  = "allOviPins";

  // dump properties
  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("vi")->GetPropertyManager()->DumpProperty(cout, UTL_PROPERTY_DUMP_ALL, allOviPinsM);
}
*/
