#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>

#define VI16_MIN_VOLTAGE  		-16.0
#define VI16_MAX_VOLTAGE   		16.0
#define VI16B_MIN_VOLTAGE  		-4.0
#define VI16B_MAX_VOLTAGE   	44.0

#define VI16_MIN_CURRENT  		-0.1	// VI16&B
#define VI16_MAX_CURRENT   		0.1		// VI16&B
#define VI16E_MIN_CURRENT  		-0.05	// VI16B in extended mode
#define VI16E_MAX_CURRENT   	0.05	// VI16B in extended mode

#define VI16_INIT_ICLAMP_MAX   	0.00005	
#define VI16_INIT_ICLAMP_MIN   	-0.00005	
#define VI16_INIT_VCLAMP_MAX   	16
#define VI16_INIT_VCLAMP_MIN   	-4
#define VI16_INIT_VRANGE  		16.0	
#define VI16_INIT_IRANGE  		0.0005	
#define VI16_VCLAMP_SEPARATION	(16 * 0.04)
#define VI16_MAX_SAMPLES   		4096

#define SAMPLE_PERIOD_RESOLUTION    0.00000012  // 120 nSec
#define SAMPLE_PERIOD_MINIMUM   (SAMPLE_PERIOD_RESOLUTION * 42)       // 5.04 uSec
#define SAMPLE_PERIOD_MAXIMUM   (SAMPLE_PERIOD_RESOLUTION * 65535)    // 7.8642 mSec

const double Precision = .0001;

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


TEST(EnableExtendedValidation)
{
	// Note that this must be the very first thing we do, otherwise
    // once used, the pins will no pick up the validation HW types,
    // because their dirty flags will be cleared.
    
    printf ("\nEnabling the extended validation...\n");
    
    int ht;
    ht = UTL_RESOURCE_MANAGER::instance()->GetHardwareType ("VI16");
    UTL_AddValidationTypes ("vi16pin", &ht, 1);  
    ht = UTL_RESOURCE_MANAGER::instance()->GetHardwareType ("VI16B");
    UTL_AddValidationTypes ("vi16bpin", &ht, 1);  

    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("vi")->
    	GetPropertyManager()->SetExtendedValidation(true);
}
 
            
TEST(Defaults)
{
    printf ("\nTesting default settings...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");

	// Config:
    FloatM1D config_v = VI.GetConfigV (vi16pins); 
    FloatM1D config_i = VI.GetConfigI (vi16pins); 
    VIConfigModeM1D config_mode = VI.GetConfigMode (vi16pins); 
    CHECK(config_v < VI16_MAX_VOLTAGE + Precision && config_v > VI16_MAX_VOLTAGE - Precision);
    CHECK(config_i < VI16_MAX_CURRENT + Precision && config_i > VI16_MAX_CURRENT - Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

    config_v = VI.GetConfigV (vi16bpins); 
    config_i = VI.GetConfigI (vi16bpins); 
    config_mode = VI.GetConfigMode (vi16bpins); 
    CHECK(config_v < VI16B_MAX_VOLTAGE + Precision && config_v > VI16B_MAX_VOLTAGE - Precision);
    CHECK(config_i < VI16_MAX_CURRENT + Precision && config_i > VI16_MAX_CURRENT - Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

	// Connect:
    VISwitchModeM1D switch_mode = VI.GetSwitchMode (allpins); 
    CHECK(switch_mode == VI_SWITCH_AUTO);
    VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);
    connect_mode = VI.GetConnectDZMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);

	// Triggers:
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
    
    // Rails:
    FloatM1D vmax = VI.GetRailVmax(allpins);
    CHECK(vmax == VI16_MAX_VOLTAGE);
    FloatM1D vmin = VI.GetRailVmin(vi16pins);
    CHECK(vmin == VI16_MIN_VOLTAGE);
    FloatM1D vminb = VI.GetRailVmin(vi16bpins);
    CHECK(vminb == VI16B_MIN_VOLTAGE);

    // Accuracy:
    VIAccuracyM1D accuracy = VI.GetAccuracy (allpins);
    CHECK(accuracy == VI_ACCURACY_HIGH);

    // Compensation:
    VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == VI_COMP_MIN_OVERSHOOT);
    FloatM1D cload = VI.GetCompensationVCload (allpins);
    CHECK(cload == 0);

	// Force:
    FloatM1D clamp = VI.GetClampImax (allpins);
    CHECK(clamp == VI16_INIT_ICLAMP_MAX);
    clamp = VI.GetClampImin (allpins);
    CHECK(clamp == VI16_INIT_ICLAMP_MIN);
    clamp = VI.GetClampVmax (allpins);
    CHECK(clamp == VI16_INIT_VCLAMP_MAX);
    clamp = VI.GetClampVmin (allpins);
    CHECK(clamp == VI16_INIT_VCLAMP_MIN);
    
    FloatM1D force = VI.GetForceV (allpins);
    CHECK(force == 0);
    force = VI.GetForceI (allpins);
    CHECK(force == VI16_INIT_IRANGE);
    
    FloatM1D force_range = VI.GetForceVRange (allpins);
    CHECK(force_range == VI16_INIT_VRANGE);
    force_range = VI.GetForceIRange (allpins);
    CHECK(force_range == VI16_INIT_IRANGE);
    
    VIForceTypeM1D force_type = VI.GetForceType (allpins);
    CHECK(force_type == VI_FORCE_V);

	// Measure setup:
    FloatM1D invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == UTL_FAIL_VALUE);
    FloatS timeout = VI.GetTimeout();
    CHECK(timeout == 1);

    FloatM1D meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VI16_INIT_VRANGE);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VI16_INIT_IRANGE);
    
    UnsignedM1D samples = VI.GetMeasureSamples(allpins);
    CHECK(samples == 1);

    FloatM1D delay = VI.GetMeasureDelay(allpins);
    CHECK(delay == SAMPLE_PERIOD_MINIMUM);

    VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);

    FloatM1D filter_freq = VI.GetMeasureFilterFrequency(allpins);
    CHECK(filter_freq == 100e3);

    VIMeasureTypeM1D meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_UNDEFINED);

    VIMeasureModeM1D meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    MeasureMethodS meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL);
}

TEST(Errors)
//void Errors()
{
    printf ("\nTesting errors...\n");
    
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");
    PinML vi16bpin2	("vi16bpin2");
    PinML dvmpin	("dvmpin");

    // Config
    VI.SetConfig (vi16pins, VI16_MAX_VOLTAGE + Precision, VI16_MAX_CURRENT, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vi16pins, VI16_MIN_VOLTAGE - Precision, VI16_MIN_CURRENT, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vi16bpins, VI16B_MAX_VOLTAGE + Precision, VI16_MAX_CURRENT, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vi16bpins, VI16B_MIN_VOLTAGE - Precision, VI16_MIN_CURRENT, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (allpins, VI16_MAX_VOLTAGE, VI16_MAX_CURRENT + Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (allpins, VI16_MAX_VOLTAGE, VI16_MIN_CURRENT - Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (allpins, VI16_MIN_VOLTAGE, VI16_MIN_CURRENT, (VIConfigModeS)100);

	// Connect:
    VI.ConnectMS (allpins);							// not supported
    VI.DisconnectMS (allpins);						// not supported
    ConnectStateM1D csv = VI.GetMSState (allpins);						// not supported
    CHECK(csv == (int)UTL_VOID_VALUE);
    VI.SetGateMode (allpins, VI_GATE_NO_AUTO_OFF);	// not supported
    VIGateModeM1D gmv = VI.GetGateMode (allpins);						// not supported
     CHECK(gmv == (int)UTL_VOID_VALUE);
    VI.SetGateTime (allpins, 0.0);					// not supported
    FloatM1D fv = VI.GetGateTime (allpins);						// not supported
    CHECK(fv == UTL_VOID_VALUE);
    VI.SetSwitchMode (allpins, (VISwitchModeS)100);
    VI.Connect (allpins, VI_LOOPBACK, VI_MODE_LOCAL);
    VI.Connect (allpins, VI_TO_ABUS, VI_MODE_LOCAL);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    VI.ConnectDZ (allpins, (VIConnectModeS)100);
    VI.Gate (allpins, VI_GATE_OFF_HIZ);

	// Triggers:
    VI.ConnectMeasureTrigger (allpins, VI_TRIGGER_START, "");
    VI.DisconnectMeasureTrigger (allpins, (VITriggerTypeS)100);

	// Triggers - unsupported:
    VI.ConnectSourceTrigger (allpins, VI_TRIGGER_START, "");
    VI.DisconnectSourceTrigger (allpins, VI_TRIGGER_START);
    csv = VI.GetSourceTriggerConnectState (allpins, VI_TRIGGER_START);
    CHECK(csv == (int)UTL_VOID_VALUE);
    StringS1D sv = VI.GetSourceTriggerSyncRef (allpins, VI_TRIGGER_START);
    CHECK(sv == "");

    // Rails:
    VI.SetRailsV(vi16pins, VI16_MAX_VOLTAGE + Precision, VI16_MIN_VOLTAGE);
    VI.SetRailsV(vi16pins, -Precision, VI16_MIN_VOLTAGE);
    VI.SetRailsV(vi16pins, VI16_MAX_VOLTAGE, VI16_MIN_VOLTAGE - Precision);
    VI.SetRailsV(vi16pins, VI16_MAX_VOLTAGE, Precision);
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE + Precision, VI16B_MIN_VOLTAGE);
    VI.SetRailsV(vi16bpins, -Precision, VI16B_MIN_VOLTAGE);
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE - Precision);
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, Precision);

    VI.Gate (vi16bpin2, VI_GATE_ON);
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Gate (vi16bpin2, VI_GATE_OFF_LOZ);

	// Rails - unsupported:
    VI.EnableAutomaticRails(vi16bpins);
    
    // Ripple - unsupported:
    VI.ConnectRipple (allpins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_NONINVERTED);
    VI.DisconnectRipple (allpins);
    VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath (allpins);
    CHECK(rcpv == (int)UTL_VOID_VALUE);
    VIRippleModeM1D rmv = VI.GetRippleMode (allpins);
    CHECK(rmv == (int)UTL_VOID_VALUE);
    VI.SetRippleGain (allpins, 1.6);
    fv = VI.GetRippleGain (allpins);
    CHECK(fv == UTL_VOID_VALUE);
	
    // Timeout:
    VI.SetTimeout (-1);    
    VI.SetTimeout (120 + Precision);    
    
    // Source - unsupported:
    VI.SetSource (allpins, VI_SOURCE_VIS);
    VISourceM1D srcv = VI.GetSource (allpins);
    CHECK(srcv == (int)UTL_VOID_VALUE);
    
    // Waveforms - unsupported:
    VI.DefineWaveform ("Wave1", allpins);
    VI.GetWaveformSampleRate ("Wave1", allpins);
    VI.GetWaveformRange ("Wave1", allpins);
    VI.LoadWaveform ("Wave1", FloatS1D(100));
    VI.SelectWaveform("Wave1", allpins);
    VI.PrepareWaveform();
    VI.StartWaveform(allpins);
    VI.StopWaveform (allpins);
    VI.DeleteWaveform ("Wave1");

    // Compensation - unsupported:
    VI.SetBandwidth (allpins, 10 kHz); 
    fv = VI.GetBandwidth (allpins); 
    CHECK(fv == UTL_VOID_VALUE);
    VI.SetAmmeterCompensation (allpins, true); 
    BoolM1D bv = VI.GetAmmeterCompensationState (allpins); 
    CHECK(bv == (int)UTL_VOID_VALUE);
    VI.SetBandwidthFactors (allpins, 1, 2, 3);
    FloatM1D t1(allpins.GetNumPins());
    FloatM1D t2(allpins.GetNumPins());
    FloatM1D g(allpins.GetNumPins());
    VI.GetBandwidthFactors (allpins, t1, t2, g);
    CHECK(t1 == UTL_VOID_VALUE);
    CHECK(t2 == UTL_VOID_VALUE);
    CHECK(g == UTL_VOID_VALUE);

	// Compensation:    
    VI.SetBandwidthV (allpins, (VICompensationTypeS)100, 0);

	// Force V autorange:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (allpins, VI16_MAX_VOLTAGE + Precision);
    VI.ForceV (vi16pins, VI16_MIN_VOLTAGE - Precision);
    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE - Precision);
    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, VI16B_MAX_VOLTAGE + Precision);
    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE - Precision);

	// Force V with range:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (allpins, 0, VI16_MAX_VOLTAGE + Precision);
    VI.ForceV (vi16pins, 0, VI16_MIN_VOLTAGE - Precision);
    VI.ForceV (vi16bpins, 0, VI16B_MIN_VOLTAGE - Precision);
    VI.ForceV (allpins, VI16_MAX_VOLTAGE + Precision, VI16_MAX_VOLTAGE);
    VI.ForceV (vi16pins, VI16_MIN_VOLTAGE - Precision, VI16_MIN_VOLTAGE);
    VI.ForceV (vi16pins, VI16_MIN_VOLTAGE - Precision, -VI16_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE - Precision, VI16B_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE - Precision, -VI16B_MIN_VOLTAGE);
    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, 0, VI16B_MAX_VOLTAGE + Precision);
    VI.ForceV (vi16bpins, 0, VI16B_MIN_VOLTAGE - Precision);
    VI.ForceV (vi16bpins, VI16B_MAX_VOLTAGE + Precision, VI16B_MAX_VOLTAGE);
    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE - Precision, VI16B_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE - Precision, -VI16B_MIN_VOLTAGE);

	// I clamps down to 4% of measure range:
	VI.SetMeasureIRange (allpins, .0005);
#if 0
			//	NEED TO INVESTIGATE WHY THE FOLLOWING 4 STATEMENTS ARE DIFFERENT IN .err FILE

    VI.SetClampsI (vi16pins, VI16_MAX_CURRENT + Precision, VI16_MIN_CURRENT);
    VI.SetClampsI (vi16pins, - Precision, VI16_MIN_CURRENT);
    VI.SetClampsI (vi16pins, VI16_MAX_CURRENT, VI16_MIN_CURRENT - Precision);
    VI.SetClampsI (vi16pins, VI16_MAX_CURRENT, Precision);
#endif

    VI.SetClampsI (vi16bpins, VI16E_MAX_CURRENT + Precision, VI16E_MIN_CURRENT);
    VI.SetClampsI (vi16bpins, - Precision, VI16E_MIN_CURRENT);
    VI.SetClampsI (vi16bpins, VI16E_MAX_CURRENT, VI16E_MIN_CURRENT - Precision);
    VI.SetClampsI (vi16bpins, VI16E_MAX_CURRENT, Precision);

	// Force V with range and clamps:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE + Precision, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (vi16pins, VI_FORCE_V, 0, VI16_MIN_VOLTAGE - Precision, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (vi16bpins, VI_FORCE_V, 0, VI16B_MIN_VOLTAGE - Precision, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, VI16_MAX_VOLTAGE + Precision, VI16_MAX_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (vi16pins, VI_FORCE_V, VI16_MIN_VOLTAGE - Precision, VI16_MIN_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (vi16pins, VI_FORCE_V, VI16_MIN_VOLTAGE - Precision, -VI16_MIN_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MIN_VOLTAGE - Precision, VI16B_MIN_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MIN_VOLTAGE - Precision, -VI16B_MIN_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE, 
    	VI16_MAX_CURRENT + Precision, VI16_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE, 
    	- Precision, VI16_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT -  Precision);
    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE, 
    	VI16_MAX_CURRENT, Precision);
    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_V, 0, VI16B_MAX_VOLTAGE + Precision, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Force (vi16bpins, VI_FORCE_V, 0, VI16B_MIN_VOLTAGE - Precision, 
    	VI16E_MAX_CURRENT, VI16E_MIN_CURRENT);
    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MAX_VOLTAGE + Precision, VI16B_MAX_VOLTAGE, 
    	VI16E_MAX_CURRENT, VI16E_MIN_CURRENT);
    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MIN_VOLTAGE - Precision, VI16B_MIN_VOLTAGE, 
    	VI16E_MAX_CURRENT, VI16E_MIN_CURRENT);
    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MIN_VOLTAGE - Precision, -VI16B_MIN_VOLTAGE, 
    	VI16E_MAX_CURRENT, VI16E_MIN_CURRENT);

	// Force I autorange:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (allpins, VI16_MAX_CURRENT + Precision);
    VI.ForceI (allpins, VI16_MIN_CURRENT - Precision);
    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (vi16bpins, VI16E_MAX_CURRENT + Precision);
    VI.ForceI (vi16bpins, VI16E_MIN_CURRENT - Precision);

	// Force I with range:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (allpins, 0, VI16_MAX_CURRENT + Precision);
    VI.ForceI (allpins, 0, VI16_MIN_CURRENT - Precision);
    VI.ForceI (allpins, VI16_MAX_CURRENT + Precision, VI16_MAX_CURRENT);
    VI.ForceI (allpins, VI16_MIN_CURRENT - Precision, VI16_MIN_CURRENT);
    VI.ForceI (allpins, VI16_MIN_CURRENT - Precision, VI16_MAX_CURRENT);
    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (vi16bpins, 0, VI16E_MAX_CURRENT + Precision);
    VI.ForceI (vi16bpins, 0, VI16E_MIN_CURRENT - Precision);
    VI.ForceI (vi16bpins, VI16E_MAX_CURRENT + Precision, VI16E_MAX_CURRENT);
    VI.ForceI (vi16bpins, VI16E_MIN_CURRENT - Precision, VI16E_MAX_CURRENT);
    VI.ForceI (vi16bpins, VI16E_MIN_CURRENT - Precision, VI16E_MIN_CURRENT);

	// V clamps and separation down to 4% of 16V:
    VI.SetClampsV (vi16pins, VI16_MAX_VOLTAGE + Precision, VI16_MIN_VOLTAGE);
    VI.SetClampsV (vi16pins, VI16_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION - 
    	Precision, VI16_MIN_VOLTAGE);
    VI.SetClampsV (vi16pins, VI16_MAX_VOLTAGE, VI16_MIN_VOLTAGE - Precision);
    VI.SetClampsV (vi16pins, VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE - 
    	VI16_VCLAMP_SEPARATION + Precision);
    VI.SetClampsV (vi16bpins, VI16B_MAX_VOLTAGE + Precision, VI16B_MIN_VOLTAGE);
    VI.SetClampsV (vi16bpins, VI16B_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION - 
    	Precision, VI16B_MIN_VOLTAGE);
    VI.SetClampsV (vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE - Precision);
    VI.SetClampsV (vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MAX_VOLTAGE - 
    	VI16_VCLAMP_SEPARATION + Precision);

	// Force I with range and clamps:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, VI16_MAX_CURRENT + Precision, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, VI16_MIN_CURRENT - Precision, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, VI16_MAX_CURRENT + Precision, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, VI16_MIN_CURRENT - Precision, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, VI16_MIN_CURRENT - Precision, VI16_MIN_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16pins, VI_FORCE_I, 0, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE + Precision, VI16_MIN_VOLTAGE);
    VI.Force (vi16pins, VI_FORCE_I, 0, VI16_MAX_CURRENT, 
    	VI16_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION - 
    	Precision, VI16_MIN_VOLTAGE);
    VI.Force (vi16pins, VI_FORCE_I, 0, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16_MIN_VOLTAGE -  Precision);
    VI.Force (vi16pins, VI_FORCE_I, 0, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE - 
    	VI16_VCLAMP_SEPARATION + Precision);
    VI.Force (vi16bpins, VI_FORCE_I, 0, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE + Precision, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_I, 0, VI16_MAX_CURRENT, 
    	VI16B_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION - 
    	Precision, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_I, 0, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE -  Precision);
    VI.Force (vi16bpins, VI_FORCE_I, 0, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE - 
    	VI16_VCLAMP_SEPARATION + Precision);
    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_I, 0, VI16E_MAX_CURRENT + Precision, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_I, 0, VI16E_MIN_CURRENT - Precision, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_I, VI16E_MAX_CURRENT + Precision, VI16E_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_I, VI16E_MIN_CURRENT - Precision, VI16E_MIN_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_I, VI16E_MIN_CURRENT - Precision, VI16E_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

	// Measure:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetMeasureVRange (allpins, VI16_MAX_VOLTAGE + Precision);
    VI.SetMeasureVRange (vi16pins, VI16_MIN_VOLTAGE - Precision);
    VI.SetMeasureVRange (vi16bpins, VI16B_MIN_VOLTAGE - Precision);
    VI.SetMeasureIRange (allpins, VI16_MAX_CURRENT + Precision);
    VI.SetMeasureIRange (allpins, VI16_MIN_CURRENT - Precision);

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasure (vi16pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MIN_VOLTAGE - Precision, 1, 10 usec);
    VI.StartMeasure (vi16bpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16B_MIN_VOLTAGE - Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT + Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MIN_CURRENT - Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MIN_CURRENT, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasureDiff (vi16pins, vi16pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MIN_VOLTAGE - Precision, 1, 10 usec);
    VI.StartMeasureDiff (vi16bpins, vi16bpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16B_MIN_VOLTAGE - Precision, 1, 10 usec);
    VI.StartMeasureDiff (vi16bpins, vi16bpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16B_MIN_VOLTAGE, 1, 10 usec);
    VI.StartMeasureDiff (vi16bpins, vi16bpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);

	// Diff across slots:
    VI.StartMeasureDiff (vi16pins, vi16bpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
    VI.StartMeasureDiff (vi16pins, vi16bpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_VOLTAGE, 1, 10 usec);

	// Insufficient FIFO:
	VI.ClearMeasurements (allpins);
	VI.SetMeasureSamples (allpins, 1);    
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
	VI.SetMeasureSamples (allpins, VI16_MAX_SAMPLES);    
    VI.StartMeasure (vi16pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE,
    	VI16_MAX_VOLTAGE, VI16_MAX_SAMPLES, 10 usec);
    VI.StartMeasure (vi16pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_VOLTAGE, VI16_MAX_SAMPLES, 10 usec);
    
	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetMeasureVRange (vi16bpins, VI16B_MAX_VOLTAGE + Precision);
    VI.SetMeasureIRange (vi16bpins, VI16E_MAX_CURRENT + Precision);
    VI.SetMeasureIRange (vi16bpins, VI16E_MIN_CURRENT - Precision);

    VI.StartMeasure (vi16bpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16B_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasure (vi16bpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16E_MAX_CURRENT + Precision, 1, 10 usec);
    VI.StartMeasure (vi16bpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16E_MIN_CURRENT - Precision, 1, 10 usec);

    VI.StartMeasureDiff (vi16bpins, vi16bpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16B_MAX_VOLTAGE + Precision, 1, 10 usec);

	// Samples:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
	VI.SetMeasureSamples (allpins, 0);    
	VI.SetMeasureSamples (allpins, VI16_MAX_SAMPLES+1);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES+1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES+1, 10 usec);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES+1, 10 usec);

	// Measure delay:
	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM - Precision);    
	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MAXIMUM + Precision);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);

	// Measure method:
    VI.SetMeasureMethod((MeasureMethodS)100);
    
    // ABUS connection:
    SYS.Connect (vi16pins, SYS_PATH_DUT, SYS_VI_MODE_LOCAL, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vi16pins, SYS_PATH_RIPPLE, SYS_VI_MODE_LOCAL, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vi16pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE_HIZ, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vi16pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_SE, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vi16pins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_DIFF, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    
}

TEST(Config)
{
    printf ("\nTesting config APIs...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");

	VI.SetConfigIndependent (allpins);
    
    // VI16 limits:
    VI.SetConfig (vi16pins, VI16_MAX_VOLTAGE/2, VI16_MAX_CURRENT/2);
    FloatM1D config_v = VI.GetConfigV (vi16pins); 
    FloatM1D config_i = VI.GetConfigI (vi16pins); 
    VIConfigModeM1D config_mode = VI.GetConfigMode (vi16pins); 
    CHECK(config_v < VI16_MAX_VOLTAGE + Precision && config_v > VI16_MAX_VOLTAGE - Precision);
    CHECK(config_i < VI16_MAX_CURRENT + Precision && config_i > VI16_MAX_CURRENT - Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vi16pins, VI16_MAX_VOLTAGE - Precision, VI16_MAX_CURRENT - Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vi16pins, VI16_MIN_VOLTAGE + Precision, VI16_MIN_CURRENT + Precision, VI_CONFIG_CONTINUOUS);

    // VI1b limits:
    VI.SetConfig (vi16bpins, VI16_MAX_VOLTAGE/2, VI16_MAX_CURRENT/2, VI_CONFIG_PULSED);
    config_v = VI.GetConfigV (vi16bpins); 
    config_i = VI.GetConfigI (vi16bpins); 
    config_mode = VI.GetConfigMode (vi16bpins); 
    CHECK(config_v < VI16B_MAX_VOLTAGE + Precision && config_v > VI16B_MAX_VOLTAGE - Precision);
    CHECK(config_i < VI16_MAX_CURRENT + Precision && config_i > VI16_MAX_CURRENT - Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vi16bpins, VI16B_MAX_VOLTAGE - Precision, VI16_MAX_CURRENT - Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vi16bpins, VI16B_MIN_VOLTAGE + Precision, VI16_MIN_CURRENT + Precision, VI_CONFIG_CONTINUOUS);
}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  printf ("\nTesting AnalogPinBase ...\n");
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {1, 2}, {15, 16} };
  PinM pin("vi16pin");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  std::cout << "\t VI16 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("vi16pin+vi16pin8");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    std::cout << "\t VI16 GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {1, 2, 15, 16};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    std::cout << "\t VI16 GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}

TEST(Connect)
{
    printf ("\nTesting connect APIs...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");

	// Switch mode:
    VISwitchModeM1D switch_mode_set;
    CHECKER_FILL_M1D (switch_mode_set, allpins.GetNumPins(), VI_SWITCH_HOT, VI_SWITCH_AUTO);
    VI.SetSwitchMode (allpins, switch_mode_set);
    VISwitchModeM1D switch_mode_get = VI.GetSwitchMode (allpins); 
    CHECK_EQUAL( switch_mode_set, switch_mode_get );
    
	// Connect DZ:
    VIConnectModeM1D connect_mode_set;
    COL_FILL_M1D (connect_mode_set, allpins.GetNumPins(), 
    	VI_MODE_LOCAL, VI_MODE_REMOTE);
    VI.ConnectDZ (allpins, connect_mode_set);
    VIConnectModeM1D connect_mode_get = VI.GetConnectDZMode (allpins); 
    CHECK_EQUAL( connect_mode_set, connect_mode_get );
	
    // Check that the DZ is a per board feature (last row/site prevails):
    VI.ConnectDZ (allpins, VI_MODE_REMOTE);
    ROW_FILL_M1D (connect_mode_set, allpins.GetNumPins(), VI_MODE_LOCAL, VI_MODE_REMOTE);
    VI.ConnectDZ (PinML("vi16bpin2+vi16bpin3"), connect_mode_set);
    connect_mode_get = VI.GetConnectDZMode (PinML("vi16bpin2+vi16bpin3")); 
    CHECK(connect_mode_get == VI_MODE_REMOTE);

	// Check scalar Connect and Gate:
    VI.SetSwitchMode (allpins,  VI_SWITCH_AUTO);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_LOCAL);
    VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);

    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_VM);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_VM);

    VI.Gate (allpins, VI_GATE_ON);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    
    // Check non-scalar Connect:
    VI.SetSwitchMode (vi16pins,  VI_SWITCH_AUTO);
    VI.SetSwitchMode (vi16bpins, VI_SWITCH_HOT);

    VI.Connect (allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);

    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_VM);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_VM);
    
    // Check multisite:
    VI.SetSwitchMode (allpins, VI_SWITCH_AUTO);
    CHECKER_FILL_M1D (connect_mode_set, allpins.GetNumPins(), 
    	VI_MODE_LOCAL, VI_MODE_REMOTE);
    VI.Connect (allpins, VIConnectPathM1D(allpins.GetNumPins(), VI_TO_DUT), 
    	connect_mode_set);
    connect_mode_get = VI.GetConnectMode (allpins); 
    CHECK_EQUAL( connect_mode_set, connect_mode_get );

	// Gate:
    VIGateStateM1D gate_state_set;
    CHECKER_FILL_M1D (gate_state_set, allpins.GetNumPins(), 
    	VI_GATE_ON, VI_GATE_OFF_LOZ);
    VI.Gate (allpins, gate_state_set);
    VIGateStateM1D gate_state_get = VI.GetGateState (allpins); 
    CHECK_EQUAL( gate_state_set, gate_state_get );
    
	// Disconnect
    VI.Disconnect (allpins);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);
    connect_mode = VI.GetConnectDZMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    
    // Walk through the redundancy check code:    
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (allpins, VI_GATE_ON);
    VI.Gate (allpins, VI_GATE_ON);
    VI.Disconnect (allpins);
    VI.Disconnect (allpins);
}

TEST(Triggers)
{
    printf ("\nTesting trigger APIs...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");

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
    printf ("\nTesting rails APIs...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");
    PinML vi16bpin2	("vi16bpin2");
    PinML vi16bboard("vi16bboardpins");
    PinML vi16bsurround("vi16bsurroundpins");

    VI.Gate (vi16bpin2+allpins, VI_GATE_OFF_LOZ);
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetRailsV(vi16pins, VI16_MAX_VOLTAGE, VI16_MIN_VOLTAGE);

    VI.SetRailsV(vi16bpins, 40 V, -2 V);
    FloatM1D vmax = VI.GetRailVmax(vi16bboard);
    CHECK(vmax == VI16B_MAX_VOLTAGE);
    FloatM1D vmin = VI.GetRailVmin(vi16bboard);
    CHECK(vmin == VI16B_MIN_VOLTAGE);
    FloatM1D vmaxsur = VI.GetRailVmax(vi16bsurround);
    CHECK_EQUAL( VI16_MAX_VOLTAGE, vmaxsur );

    VI.SetMeasureVRange (vi16bpins, 40);
    FloatM1D meas_range = VI.GetMeasureVRange (vi16bpins);
    CHECK(meas_range == VI16B_MAX_VOLTAGE);

    VI.SetRailsV(vi16bpins, 10 V, -2 V);
    vmax = VI.GetRailVmax(vi16bboard);
    CHECK(vmax == VI16_MAX_VOLTAGE);
    vmin = VI.GetRailVmin(vi16bboard);
    CHECK(vmin == VI16B_MIN_VOLTAGE);

    VI.SetRailsV(vi16pins, 10 V, -10 V);
    FloatM1D vmaxa = VI.GetRailVmax(vi16pins);
    CHECK(vmaxa == VI16_MAX_VOLTAGE);
    FloatM1D vmina = VI.GetRailVmin(vi16pins);
    CHECK(vmina == VI16_MIN_VOLTAGE);
    meas_range = VI.GetMeasureVRange (vi16bpins);
    CHECK(meas_range == VI16_MAX_VOLTAGE);
}

TEST(ForceV)
{
    printf ("\nTesting force voltage APIs...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");


    //--------------------------- Test the limits ------------------------------
	// Force V autorange
	// Start from the opposite mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetClampsI (allpins, VI16_MAX_CURRENT, VI16_MIN_CURRENT);

    VI.ForceV (allpins, VI16_MAX_VOLTAGE);
    FloatM1D force = VI.GetForceV(allpins);
    CHECK(force == VI16_MAX_VOLTAGE);
    FloatM1D range = VI.GetForceVRange(allpins);
    CHECK(range == VI16_MAX_VOLTAGE);

    VI.ForceV (vi16pins, VI16_MIN_VOLTAGE);
    FloatM1D force1 = VI.GetForceV(vi16pins);
    CHECK(force1 == VI16_MIN_VOLTAGE);
    FloatM1D range1 = VI.GetForceVRange(vi16pins);
    CHECK(range1 == -VI16_MIN_VOLTAGE);

    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);

    VIForceTypeM1D force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);

    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.ForceV (vi16bpins, VI16B_MAX_VOLTAGE);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MAX_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == VI16B_MAX_VOLTAGE);

    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);

	// Force V with range
	// Start from the opposite mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetClampsI (allpins, VI16_MAX_CURRENT, VI16_MIN_CURRENT);

    VI.ForceV (allpins, VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE);
    force = VI.GetForceV(allpins);
    CHECK(force == VI16_MAX_VOLTAGE);
    range = VI.GetForceVRange(allpins);
    CHECK(range == VI16_MAX_VOLTAGE);

    VI.ForceV (vi16pins, VI16_MIN_VOLTAGE, VI16_MIN_VOLTAGE);
    force1 = VI.GetForceV(vi16pins);
    CHECK(force1 == VI16_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16pins);
    CHECK(range1 == -VI16_MIN_VOLTAGE);

    VI.ForceV (vi16pins, VI16_MIN_VOLTAGE, -VI16_MIN_VOLTAGE);
    force1 = VI.GetForceV(vi16pins);
    CHECK(force1 == VI16_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16pins);
    CHECK(range1 == -VI16_MIN_VOLTAGE);

    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE, VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);

    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE, -VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);

	// I clamps:
    VI.SetClampsI (allpins, VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    FloatM1D clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == VI16_MAX_CURRENT);
    FloatM1D clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == VI16_MIN_CURRENT);

	// I clamps below 4% of the measure range:
    VI.SetClampsI (allpins, .0005*.01, -.0005*.01);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .0005*.01);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.0005*.01);

    VI.SetClampsI (allpins, VI16_MAX_CURRENT);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == VI16_MAX_CURRENT);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == VI16_MIN_CURRENT);

    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MAX_VOLTAGE);
    force = VI.GetForceV(vi16bpins);
    CHECK(force == VI16B_MAX_VOLTAGE);
    range = VI.GetForceVRange(vi16bpins);
    CHECK(range == VI16B_MAX_VOLTAGE);

    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE, VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);

    VI.ForceV (vi16bpins, VI16B_MIN_VOLTAGE, -VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);

	// I clamps:
    VI.SetClampsI (allpins, VI16E_MAX_CURRENT, VI16E_MIN_CURRENT);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == VI16E_MAX_CURRENT);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == VI16E_MIN_CURRENT);

	// I clamps below 4% of the measure range:
    VI.SetClampsI (allpins, .0005*.01, -.0005*.01);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .0005*.01);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.0005*.01);

    VI.SetClampsI (allpins, VI16E_MAX_CURRENT);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == VI16E_MAX_CURRENT);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == VI16E_MIN_CURRENT);

	// Force V with range and clamps
	// Start from the opposite mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetClampsI (allpins, VI16_MAX_CURRENT, VI16_MIN_CURRENT);

    VI.Force (allpins, VI_FORCE_V, VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    force = VI.GetForceV(allpins);
    CHECK(force == VI16_MAX_VOLTAGE);
    range = VI.GetForceVRange(allpins);
    CHECK(range == VI16_MAX_VOLTAGE);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == VI16_MAX_CURRENT);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == VI16_MIN_CURRENT);

    VI.Force (vi16pins, VI_FORCE_V, VI16_MIN_VOLTAGE, VI16_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    force1 = VI.GetForceV(vi16pins);
    CHECK(force1 == VI16_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16pins);
    CHECK(range1 == -VI16_MIN_VOLTAGE);
    FloatM1D clamp_max1 = VI.GetClampImax(vi16pins);
    CHECK(clamp_max1 == .0005*.01);
    FloatM1D clamp_min1 = VI.GetClampImin(vi16pins);
    CHECK(clamp_min1 == -.0005*.01);

    VI.Force (vi16pins, VI_FORCE_V, VI16_MIN_VOLTAGE, -VI16_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    range1 = VI.GetForceVRange(vi16pins);
    CHECK(range1 == -VI16_MIN_VOLTAGE);

    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MIN_VOLTAGE, VI16B_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);
    clamp_max1 = VI.GetClampImax(vi16bpins);
    CHECK(clamp_max1 == .0005*.01);
    clamp_min1 = VI.GetClampImin(vi16bpins);
    CHECK(clamp_min1 == -.0005*.01);

    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MIN_VOLTAGE, -VI16B_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);

    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MAX_VOLTAGE, VI16B_MAX_VOLTAGE, 
    	VI16E_MAX_CURRENT, VI16E_MIN_CURRENT);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MAX_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == VI16B_MAX_VOLTAGE);
    clamp_max1 = VI.GetClampImax(vi16bpins);
    CHECK(clamp_max1 == VI16E_MAX_CURRENT);
    clamp_min1 = VI.GetClampImin(vi16bpins);
    CHECK(clamp_min1 == VI16E_MIN_CURRENT);

    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MIN_VOLTAGE, VI16B_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    force1 = VI.GetForceV(vi16bpins);
    CHECK(force1 == VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);
    clamp_max1 = VI.GetClampImax(vi16bpins);
    CHECK(clamp_max1 == .0005*.01);
    clamp_min1 = VI.GetClampImin(vi16bpins);
    CHECK(clamp_min1 == -.0005*.01);

    VI.Force (vi16bpins, VI_FORCE_V, VI16B_MIN_VOLTAGE, -VI16B_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == -VI16B_MIN_VOLTAGE);

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);

	// Single clamp with range:
    VI.Force (allpins, VI_FORCE_V, VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE, 
    	VI16E_MAX_CURRENT);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == VI16E_MAX_CURRENT);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == VI16E_MIN_CURRENT);

    //------------------------ Test the range selection ------------------------

	// In autorange mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (allpins, 3.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 4);
    VI.ForceV (allpins, -3.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 4);

    VI.ForceV (allpins, 15.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    VI.ForceV (vi16pins, -15.99);
    range1 = VI.GetForceVRange(vi16pins);
    CHECK(range1 == 16);

    VI.ForceV (vi16bpins, 7.99);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == 8);

	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, 43.99);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == 44);

	// Force V with range mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (allpins, 0, 3.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 4);
    VI.ForceV (allpins, 0, -3.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 4);

    VI.ForceV (allpins, 0, 15.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    VI.ForceV (vi16pins, 0, -15.99);
    range1 = VI.GetForceVRange(vi16pins);
    CHECK(range1 == 16);

    VI.ForceV (vi16bpins, 0, 7.99);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == 8);

	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, 0, 43.99);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == 44);

	// Force V with range and clamps:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, 3.99, VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 4);
    VI.Force (allpins, VI_FORCE_V, 0, -3.99, VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 4);

    VI.Force (allpins, VI_FORCE_V, 0, 15.99, VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    VI.Force (vi16pins, VI_FORCE_V, 0, -15.99, VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    range1 = VI.GetForceVRange(vi16pins);
    CHECK(range1 == 16);

    VI.Force (vi16bpins, VI_FORCE_V, 0, 7.99, VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == 8);

	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_V, 0, 43.99, VI16E_MAX_CURRENT, VI16E_MIN_CURRENT);
    range1 = VI.GetForceVRange(vi16bpins);
    CHECK(range1 == 44);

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
    CHECK_EQUAL( force_set, force );
    range = VI.GetForceVRange(allpins);
    CHECK_EQUAL( range_expect, range );

	// Change the cache to go around the redundancy check:
    VI.ForceV (allpins, VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE);

    VI.ForceV (allpins, force_set, range_set);
    force = VI.GetForceV(allpins);
    CHECK_EQUAL( force_set, force );
    range = VI.GetForceVRange(allpins);
    CHECK_EQUAL( range_expect, range );

	// Change the cache to go around the redundancy check:
    VI.ForceV (allpins, VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE);

    VI.Force (allpins, VI_FORCE_V, force_set, range_set, clamp_max_set, clamp_min_set);
    force = VI.GetForceV(allpins);
    CHECK_EQUAL( force_set, force );
    range = VI.GetForceVRange(allpins);
    CHECK_EQUAL( range_expect, range );
    clamp_max = VI.GetClampImax(allpins);
    CHECK_EQUAL( clamp_max_set, clamp_max );
    clamp_min = VI.GetClampImin(allpins);
    CHECK_EQUAL( clamp_min_set, clamp_min );
    
	//-------------------- Test clipping when reducing rails -------------------
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceV (vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MAX_VOLTAGE);
    VI.SetMeasureVRange (vi16bpins, VI16B_MAX_VOLTAGE);
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    force = VI.GetForceV(vi16bpins);
    CHECK(force == VI16_MAX_VOLTAGE);
    range = VI.GetForceVRange(vi16bpins);
    CHECK(range == VI16_MAX_VOLTAGE);
    FloatM1D meas_range = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range == VI16_MAX_VOLTAGE);    
}

TEST(ForceI)
{
    printf ("\nTesting force current APIs...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");


    //--------------------------- Test the limits ------------------------------
	// Force I autorange
	// Start from the opposite mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.SetClampsV (allpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.ForceI (allpins, VI16_MAX_CURRENT);
    FloatM1D force = VI.GetForceI(allpins);
    CHECK(force == VI16_MAX_CURRENT);
    FloatM1D range = VI.GetForceIRange(allpins);
    CHECK(range == VI16_MAX_CURRENT);

    VI.ForceI (allpins, VI16_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == VI16_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -VI16_MIN_CURRENT);

    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.ForceI (vi16bpins, VI16E_MAX_CURRENT);
    FloatM1D force1 = VI.GetForceI(vi16bpins);
    CHECK(force1 == VI16E_MAX_CURRENT);
    FloatM1D range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == VI16_MAX_CURRENT);   // legacy keeps he range at 100mA

    VI.ForceI (vi16bpins, VI16E_MIN_CURRENT);
    force1 = VI.GetForceI(vi16bpins);
    CHECK(force1 == VI16E_MIN_CURRENT);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == -VI16_MIN_CURRENT);	// legacy keeps he range at 100mA

    VIForceTypeM1D force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);

	// Force I with range
	// Start from the opposite mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.SetClampsV (allpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.ForceI (allpins, VI16_MAX_CURRENT, VI16_MAX_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == VI16_MAX_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == VI16_MAX_CURRENT);

    VI.ForceI (allpins, VI16_MIN_CURRENT, VI16_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == VI16_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -VI16_MIN_CURRENT);

    VI.ForceI (allpins, VI16_MIN_CURRENT, -VI16_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == VI16_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -VI16_MIN_CURRENT);

    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.ForceI (vi16bpins, VI16E_MAX_CURRENT, VI16E_MAX_CURRENT);
    force1 = VI.GetForceI(vi16bpins);
    CHECK(force1 == VI16E_MAX_CURRENT);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == VI16_MAX_CURRENT);   // legacy keeps he range at 100mA

    VI.ForceI (vi16bpins, VI16E_MIN_CURRENT, VI16E_MIN_CURRENT);
    force1 = VI.GetForceI(vi16bpins);
    CHECK(force1 == VI16E_MIN_CURRENT);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == -VI16_MIN_CURRENT);	// legacy keeps he range at 100mA

    VI.ForceI (vi16bpins, VI16E_MIN_CURRENT, -VI16E_MIN_CURRENT);
    force1 = VI.GetForceI(vi16bpins);
    CHECK(force1 == VI16E_MIN_CURRENT);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == -VI16_MIN_CURRENT);	// legacy keeps he range at 100mA

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);

	// V clamps and separation down to 4% of 16V:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.SetClampsV (vi16pins, VI16_MAX_VOLTAGE, VI16_MIN_VOLTAGE);
    FloatM1D clamp_max = VI.GetClampVmax(vi16pins);
    CHECK(clamp_max == VI16_MAX_VOLTAGE);
    FloatM1D clamp_min = VI.GetClampVmin(vi16pins);
    CHECK(clamp_min == VI16_MIN_VOLTAGE);

    VI.SetClampsV (vi16pins, VI16_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION, VI16_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vi16pins);
    CHECK(clamp_max == VI16_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION);
    VI.SetClampsV (vi16pins, VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE - VI16_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vi16pins);
    CHECK(clamp_min == VI16_MAX_VOLTAGE - VI16_VCLAMP_SEPARATION);

    VI.SetClampsV (vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vi16bpins);
    CHECK(clamp_max == VI16_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vi16bpins);
    CHECK(clamp_min == VI16B_MIN_VOLTAGE);

    VI.SetClampsV (vi16bpins, VI16B_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION, VI16B_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vi16bpins);
    CHECK(clamp_max == VI16B_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION);
    VI.SetClampsV (vi16bpins, VI16_MAX_VOLTAGE, VI16_MAX_VOLTAGE - VI16_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vi16bpins);
    CHECK(clamp_min == VI16_MAX_VOLTAGE - VI16_VCLAMP_SEPARATION);

	// Force I with range and clamps:
	// Start from the opposite mode:
    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE, 
    	VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.SetClampsV (allpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.Force (vi16pins, VI_FORCE_I, VI16_MAX_CURRENT, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16_MIN_VOLTAGE);
    force = VI.GetForceI(vi16pins);
    CHECK(force == VI16_MAX_CURRENT);
    range = VI.GetForceIRange(vi16pins);
    CHECK(range == VI16_MAX_CURRENT);
    clamp_max = VI.GetClampVmax(vi16pins);
    CHECK(clamp_max == VI16_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vi16pins);
    CHECK(clamp_min == VI16_MIN_VOLTAGE);

    VI.Force (vi16pins, VI_FORCE_I, VI16_MIN_CURRENT, VI16_MIN_CURRENT, 
    	VI16_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION, VI16_MIN_VOLTAGE);
    force = VI.GetForceI(vi16pins);
    CHECK(force == VI16_MIN_CURRENT);
    range = VI.GetForceIRange(vi16pins);
    CHECK(range == -VI16_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vi16pins);
    CHECK(clamp_max == VI16_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vi16pins);
    CHECK(clamp_min == VI16_MIN_VOLTAGE);

    VI.Force (vi16pins, VI_FORCE_I, VI16_MIN_CURRENT, -VI16_MIN_CURRENT, 
    	VI16_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION, VI16_MIN_VOLTAGE);
    force = VI.GetForceI(vi16pins);
    CHECK(force == VI16_MIN_CURRENT);
    range = VI.GetForceIRange(vi16pins);
    CHECK(range == -VI16_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vi16pins);
    CHECK(clamp_max == VI16_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vi16pins);
    CHECK(clamp_min == VI16_MIN_VOLTAGE);

    VI.Force (vi16bpins, VI_FORCE_I, VI16_MAX_CURRENT, VI16_MAX_CURRENT, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    force = VI.GetForceI(vi16bpins);
    CHECK(force == VI16_MAX_CURRENT);
    range = VI.GetForceIRange(vi16bpins);
    CHECK(range == VI16_MAX_CURRENT);
    clamp_max = VI.GetClampVmax(vi16bpins);
    CHECK(clamp_max == VI16_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vi16bpins);
    CHECK(clamp_min == VI16B_MIN_VOLTAGE);

    VI.Force (vi16bpins, VI_FORCE_I, VI16_MIN_CURRENT, VI16_MIN_CURRENT, 
    	VI16B_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION, VI16B_MIN_VOLTAGE);
    force = VI.GetForceI(vi16bpins);
    CHECK(force == VI16_MIN_CURRENT);
    range = VI.GetForceIRange(vi16bpins);
    CHECK(range == -VI16_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vi16bpins);
    CHECK(clamp_max == VI16B_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vi16bpins);
    CHECK(clamp_min == VI16B_MIN_VOLTAGE);

    VI.Force (vi16bpins, VI_FORCE_I, VI16_MIN_CURRENT, -VI16_MIN_CURRENT, 
    	VI16B_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION, VI16B_MIN_VOLTAGE);
    force = VI.GetForceI(vi16bpins);
    CHECK(force == VI16_MIN_CURRENT);
    range = VI.GetForceIRange(vi16bpins);
    CHECK(range == -VI16_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vi16bpins);
    CHECK(clamp_max == VI16B_MIN_VOLTAGE + VI16_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vi16bpins);
    CHECK(clamp_min == VI16B_MIN_VOLTAGE);

    //Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.Force (vi16bpins, VI_FORCE_I, VI16E_MAX_CURRENT, VI16E_MAX_CURRENT, 
    	VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceI(vi16bpins);
    CHECK(force1 == VI16E_MAX_CURRENT);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == VI16_MAX_CURRENT);   // legacy keeps he range at 100mA

    VI.Force (vi16bpins, VI_FORCE_I, VI16E_MIN_CURRENT, VI16E_MIN_CURRENT, 
    	VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceI(vi16bpins);
    CHECK(force1 == VI16E_MIN_CURRENT);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == -VI16_MIN_CURRENT);	// legacy keeps he range at 100mA

    VI.Force (vi16bpins, VI_FORCE_I, VI16E_MIN_CURRENT, -VI16E_MIN_CURRENT, 
    	VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    force1 = VI.GetForceI(vi16bpins);
    CHECK(force1 == VI16E_MIN_CURRENT);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == -VI16_MIN_CURRENT);	// legacy keeps he range at 100mA

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);

    //------------------------ Test the range selection ------------------------

	// In autorange mode:
    VI.SetRailsV(allpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetClampsV(allpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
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
    CHECK(range == .1);
    VI.ForceI (allpins, -.099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);

	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (vi16bpins, .049);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == .1);
    VI.ForceI (vi16bpins, -.049);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == .1);

	// Force I with range mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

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
    CHECK(range == .1);
    VI.ForceI (allpins, 0, -.099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);

	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (vi16bpins, 0, .049);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == .1);
    VI.ForceI (vi16bpins, 0, -.049);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == .1);

	// Force I with range and clamps:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-6, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-6, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-5, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-5, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-4, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-4, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-3, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-3, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);

    VI.Force (allpins, VI_FORCE_I, 0, .099, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);
    VI.Force (allpins, VI_FORCE_I, 0, -.099, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);

	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (vi16bpins, VI_FORCE_I, 0, .049, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == .1);
    VI.Force (vi16bpins, VI_FORCE_I, 0, -.049, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    range1 = VI.GetForceIRange(vi16bpins);
    CHECK(range1 == .1);

    //-------------------------- Test multisite --------------------------------
	FloatM1D force_set, range_set, range_expect, clamp_min_set, clamp_max_set;
    CHECKER_FILL_M1D (force_set, allpins.GetNumPins(), 
    	.003, .015);
    CHECKER_FILL_M1D (range_set, allpins.GetNumPins(), 
    	.00499, .099);
    CHECKER_FILL_M1D (range_expect, allpins.GetNumPins(), 
    	.005, .1);
    CHECKER_FILL_M1D (clamp_min_set, allpins.GetNumPins(), 
    	-2, -3);
    CHECKER_FILL_M1D (clamp_max_set, allpins.GetNumPins(), 
    	1, 5);

    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (allpins, force_set);
    force = VI.GetForceI(allpins);
    CHECK_EQUAL( force_set, force );
    range = VI.GetForceIRange(allpins);
    CHECK_EQUAL( range_expect, range );

	// Change the cache to go around the redundancy check:
    VI.ForceI (allpins, VI16_MAX_CURRENT, VI16_MAX_CURRENT);

    VI.ForceI (allpins, force_set, range_set);
    force = VI.GetForceI(allpins);
    CHECK_EQUAL( force_set, force );
    range = VI.GetForceIRange(allpins);
    CHECK_EQUAL( range_expect, range );

	// Change the cache to go around the redundancy check:
    VI.ForceI (allpins, VI16_MAX_CURRENT, VI16_MAX_CURRENT);

    VI.Force (allpins, VI_FORCE_I, force_set, range_set, clamp_max_set, clamp_min_set);
    force = VI.GetForceI(allpins);
    CHECK_EQUAL( force_set, force );
    range = VI.GetForceIRange(allpins);
    CHECK_EQUAL( range_expect, range );
    clamp_max = VI.GetClampVmax(allpins);
    CHECK_EQUAL( clamp_max_set, clamp_max );
    clamp_min = VI.GetClampVmin(allpins);
    CHECK_EQUAL( clamp_min_set, clamp_min );

	//-------------------- Test clipping when reducing rails -------------------
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (vi16bpins, VI16_MAX_CURRENT, VI16_MAX_CURRENT);
    VI.SetMeasureIRange (vi16bpins, VI16_MAX_CURRENT);
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    force = VI.GetForceI(vi16bpins);
    CHECK(force == VI16E_MAX_CURRENT);
    range = VI.GetForceIRange(vi16bpins);
    CHECK(range == VI16E_MAX_CURRENT);
    FloatM1D meas_range = VI.GetMeasureIRange(vi16bpins);
    CHECK(meas_range == VI16E_MAX_CURRENT);    

    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.ForceI (vi16bpins, VI16_MIN_CURRENT, VI16_MAX_CURRENT);
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    force = VI.GetForceI(vi16bpins);
    CHECK(force == VI16E_MIN_CURRENT);
}

TEST(ConnectSequence)
{
    printf ("\nTesting connect sequence APIs...\n");
    PinML allpins	("vi16pins");

	// Start from the opposite mode:
    VI.SetRailsV(allpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, 
    	VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetClampsI (allpins, VI16_MAX_CURRENT, VI16_MIN_CURRENT);
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (allpins);

    VI.Force (allpins, VI_FORCE_V, 1, 3.99, 4.99e-3, .020, -0.010, VI_FORCE_APPLY);
    FloatM1D force = VI.GetForceV(allpins);
    CHECK(force == 1);
    FloatM1D range = VI.GetForceVRange(allpins);
    CHECK(range == 4);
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
    CHECK(range == 4);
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
    CHECK(range == 4);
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

    VI.SetClampsV (allpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (allpins);

    VI.Force (allpins, VI_FORCE_I, .001, 4.99e-3, 3.99, 5,  -3, VI_FORCE_APPLY);
    force = VI.GetForceI(allpins);
    CHECK(force == .001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 4);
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
    CHECK(range == 4);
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
    CHECK(range == 4);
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
    printf ("\nTesting measure APIs...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");
    PinML refpins	("vi16refpins");
    PinML vi16bpin2	("vi16bpin2");
    PinML vi16bboard("vi16bboardpins");
    PinML vi16bsurround("vi16bsurroundpins");

	// Invalid measure value:
    VI.SetInvalidMeasureValue(allpins, DBL_MAX);
    FloatM1D invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == DBL_MAX);
    VI.SetInvalidMeasureValue(allpins, -DBL_MAX);
    invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == -DBL_MAX);

	// V Range:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetMeasureVRange (allpins, VI16_MAX_VOLTAGE);
    FloatM1D meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VI16_MAX_VOLTAGE);    
    VI.SetMeasureVRange (vi16pins, VI16_MIN_VOLTAGE);
    FloatM1D meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == -VI16_MIN_VOLTAGE);    
    VI.SetMeasureVRange (vi16bpins, VI16B_MIN_VOLTAGE);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == -VI16B_MIN_VOLTAGE);    

    VI.SetMeasureVRange (allpins, 15.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 16);
    VI.SetMeasureVRange (vi16pins, -15.99);
    meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == 16);
        
    VI.SetMeasureVRange (allpins, 7.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 8);
    VI.SetMeasureVRange (vi16pins, -7.99);
    meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == 8);

    VI.SetMeasureVRange (allpins, 3.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
    VI.SetMeasureVRange (allpins, -3.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
        
    VI.SetMeasureVRange (allpins, 1.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);
    VI.SetMeasureVRange (allpins, -1.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);
        
	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetMeasureVRange (vi16bpins, VI16B_MAX_VOLTAGE);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == VI16B_MAX_VOLTAGE);    

    VI.SetMeasureVRange (vi16bpins, 43.99);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == 44);

	// I Range:
    VI.ForceV (allpins, 0 V);
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetMeasureIRange (allpins, VI16_MAX_CURRENT);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VI16_MAX_CURRENT);    
    VI.SetMeasureIRange (allpins, VI16_MIN_CURRENT);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == -VI16_MIN_CURRENT);    

    VI.SetMeasureIRange (allpins, 4.99e-6);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-6);    
    VI.SetMeasureIRange (allpins, -4.99e-6);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-6);    

    VI.SetMeasureIRange (allpins, 4.99e-5);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-5);    
    VI.SetMeasureIRange (allpins, -4.99e-5);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-5);    

    VI.SetMeasureIRange (allpins, 4.99e-4);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-4);    
    VI.SetMeasureIRange (allpins, -4.99e-4);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-4);    

    VI.SetMeasureIRange (allpins, 4.99e-3);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-3);    
    VI.SetMeasureIRange (allpins, -4.99e-3);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-3);    

    VI.SetMeasureIRange (allpins, .099);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    VI.SetMeasureIRange (allpins, -.099);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    

	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetMeasureIRange (vi16bpins, VI16E_MAX_CURRENT);
    meas_range1 = VI.GetMeasureIRange(vi16bpins);
    CHECK(meas_range1 == VI16_MAX_CURRENT);    
    VI.SetMeasureIRange (vi16bpins, VI16E_MIN_CURRENT);
    meas_range1 = VI.GetMeasureIRange(vi16bpins);
    CHECK(meas_range1 == -VI16_MIN_CURRENT);    

    VI.SetMeasureIRange (allpins, .049);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    VI.SetMeasureIRange (allpins, -.049);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    
    // I range should not change in FI mode:
    VI.ForceI (allpins, 1 mA);
    VI.SetMeasureIRange (allpins, 5 uA);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5 mA);    


	// V Range with Start:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_VOLTAGE, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VI16_MAX_VOLTAGE);    
    VI.StartMeasure (vi16pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == -VI16_MIN_VOLTAGE);    
    VI.StartMeasure (vi16bpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16B_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == -VI16B_MIN_VOLTAGE);    

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 15.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 16);
    VI.StartMeasure (vi16pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, -15.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == 16);
        
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 8);
    VI.StartMeasure (vi16pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, -7.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == 8);

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, -3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
        
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, -1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);


    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_VOLTAGE, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VI16_MAX_VOLTAGE);    
    VI.StartMeasureDiff (vi16pins, vi16pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == -VI16_MIN_VOLTAGE);    
    VI.StartMeasureDiff (vi16bpins, vi16bpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16B_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == -VI16B_MIN_VOLTAGE);    

    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 15.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 16);
    VI.StartMeasureDiff (vi16pins, vi16pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -15.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == 16);
        
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 7.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 8);
    VI.StartMeasureDiff (vi16pins, vi16pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -7.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16pins);
    CHECK(meas_range1 == 8);

    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
        
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);
                
	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.StartMeasure (vi16bpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16B_MAX_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == VI16B_MAX_VOLTAGE);    

    VI.StartMeasure (vi16bpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 43.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == 44);

    VI.StartMeasureDiff (vi16bpins, vi16bpins, VI_MEASURE_VDIFF, 
    	VI_MEASURE_AVERAGE, VI16B_MAX_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == VI16B_MAX_VOLTAGE);    

    VI.StartMeasureDiff (vi16bpins, vi16bpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	43.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == 44);

	// I Range with Start:
    VI.ForceV (allpins, 0 V);
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VI16_MAX_CURRENT);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MIN_CURRENT, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == -VI16_MIN_CURRENT);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-6, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-6);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-6, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-6);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-5, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-5);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-5, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-5);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-4, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-4);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-4, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-4);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-3, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-3);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-3, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-3);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, .099, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -.099, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    

	// Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.StartMeasure (vi16bpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16E_MAX_CURRENT, 1, 10 usec);
    meas_range1 = VI.GetMeasureIRange(vi16bpins);
    CHECK(meas_range1 == VI16_MAX_CURRENT);    
    VI.StartMeasure (vi16bpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16E_MIN_CURRENT, 1, 10 usec);
    meas_range1 = VI.GetMeasureIRange(vi16bpins);
    CHECK(meas_range1 == -VI16_MIN_CURRENT);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, .049, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -.049, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    
    // I range should not change in FI mode:
    VI.ForceI (allpins, 1 mA);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 uA, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5 mA);    

	// Multisite range test----------------------------------------------------
    FloatM1D meas_range_set, meas_range_exp;
    CHECKER_FILL_M1D (meas_range_set, allpins.GetNumPins(), 1, 5);
    CHECKER_FILL_M1D (meas_range_exp, allpins.GetNumPins(), 2, 8);

    VI.ForceV (allpins, 0 V);
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetMeasureVRange (allpins, meas_range_set);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK_EQUAL( meas_range_exp, meas_range );    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureVRange (allpins, VI16_MAX_VOLTAGE);
    VI.StartMeasure (allpins, VI_MEASURE_V, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(allpins.GetNumPins(), 1), 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK_EQUAL( meas_range_exp, meas_range );    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureVRange (allpins, VI16_MAX_VOLTAGE);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(allpins.GetNumPins(), 1), 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK_EQUAL( meas_range_exp, meas_range );    

    CHECKER_FILL_M1D (meas_range_set, allpins.GetNumPins(), 1e-3, 2e-4);
    CHECKER_FILL_M1D (meas_range_exp, allpins.GetNumPins(), 5e-3, 5e-4);
    VI.SetMeasureIRange (allpins, meas_range_set);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK_EQUAL( meas_range_exp, meas_range );    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureIRange (allpins, VI16_MAX_CURRENT);
    VI.StartMeasure (allpins, VI_MEASURE_I,
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(allpins.GetNumPins(), 1), 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK_EQUAL( meas_range_exp, meas_range );    

	// Samples ---------------------------------------------------------------
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
	VI.SetMeasureSamples (allpins, 1);
    UnsignedM1D samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
	VI.SetMeasureSamples (allpins, VI16_MAX_SAMPLES);    
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == VI16_MAX_SAMPLES);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == VI16_MAX_SAMPLES);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == VI16_MAX_SAMPLES);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == VI16_MAX_SAMPLES);    

	// Samples multisite:
    UnsignedM1D samples_set;
    CHECKER_FILL_M1D (samples_set, allpins.GetNumPins(), 2, 5);
	VI.SetMeasureSamples (allpins, samples_set);
    samples = VI.GetMeasureSamples (allpins);
    CHECK_EQUAL( samples_set, samples );    

	VI.SetMeasureSamples (allpins, 1);
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1), samples_set, 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (allpins);
    CHECK_EQUAL( samples_set, samples );    

	VI.SetMeasureSamples (allpins, 1);
    VI.StartMeasure (allpins, VI_MEASURE_I, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1 mA), samples_set, 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (allpins);
    CHECK_EQUAL( samples_set, samples );    

	VI.SetMeasureSamples (allpins, 1);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1), samples_set, 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (allpins);
    CHECK_EQUAL( samples_set, samples );    

	// Delay ---------------------------------------------------------------
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM);
    FloatM1D delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MAXIMUM);    
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VI16_MAX_CURRENT, VI16_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

	// Delay multisite:
    FloatM1D delay_set;
    CHECKER_FILL_M1D (delay_set, allpins.GetNumPins(), 1 msec, 2 msec);
	VI.SetMeasureDelay (allpins, delay_set);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

    VI.ClearMeasurements (allpins);
	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM);
    VI.StartMeasure (allpins, VI_MEASURE_V, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1),
        FloatM1D(allpins.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM);
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1 mA), 
        FloatM1D(allpins.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1),
        FloatM1D(allpins.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	// Filter - should not change
   	VI.SetMeasureFilter (allpins, VI_FILTER_LOW_PASS, 10 kHz);
    VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);

    FloatM1D filter_freq = VI.GetMeasureFilterFrequency(allpins);
    CHECK(filter_freq == 100e3);
   
   	VI.SetMeasureFilter (allpins, VI_FILTER_BYPASS, 10 kHz);
    filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);

	// Measure method:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
	MeasureMethodS meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL);

    VI.SetMeasureMethod (MEASURE_SERIAL);
	meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_SERIAL);
    
  	// Initialize measure:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
   	VI.SetMeasureFilter (allpins, VI_FILTER_LOW_PASS, 10 kHz);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1, 20, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 10 mA, 20, 10 usec);
	VI.SetMeasureMethod(MEASURE_SERIAL);
    VI.InitializeMeasure (allpins);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
    invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == UTL_FAIL_VALUE);
    filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VI16_MAX_VOLTAGE);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VI16_MAX_CURRENT);
	meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL); 
    // Extended mode
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.InitializeMeasure (allpins);
    meas_range1 = VI.GetMeasureVRange(vi16bpins);
    CHECK(meas_range1 == VI16B_MAX_VOLTAGE);
    meas_range1 = VI.GetMeasureIRange(vi16bpins);
    CHECK(meas_range1 == VI16_MAX_CURRENT);
  
  	// Immediate measures: -----------------------------------------------------  
	// Start from the opposite mode:
    FloatM2D dummy;
    VI.SetMeasureSamples (allpins, 100);
    VI.MeasureISamples (allpins, dummy, 1 mA);
    VI.SetInvalidMeasureValue (allpins, 9999);    
    
    // V average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resvM1D;  
    VI.MeasureVAverage (allpins, resvM1D, 1 V); 		// Unsized, sim val
    VIMeasureTypeM1D meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    VIMeasureModeM1D meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resvM1D == 1);
    CHECK(resvM1D.GetSize() == allpins.GetNumPins());    

    FloatM1D sim_setM1D;
    CHECKER_FILL_M1D (sim_setM1D, allpins.GetNumPins(), 2, 3);
    VI.MeasureVAverage (allpins, resvM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resvM1D == sim_setM1D);

	resvM1D = 0;
    VI.MeasureVAverage (allpins, resvM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvM1D == 9999);

    FloatM resvpM;  
    VI.MeasureVAverage (vi16pins[0], resvpM, 1 V);		// Single pin
    CHECK(resvpM == 1);

    // V average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVAverage (allpins, resvM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resvM1D == 9999);

    // V samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resvM2D;  
    VI.MeasureVSamples (allpins, resvM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resvM2D == 1);
    CHECK(resvM2D.GetSize(2) == allpins.GetNumPins());    
    CHECK(resvM2D.GetSize(1) == 100);    

    FloatM2D sim_setM2D (allpins.GetNumPins(), 100);
    sim_setM2D.SetValue(0, FloatM1D(100, 1 V));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 V));
    VI.MeasureVSamples (allpins, resvM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resvM2D == sim_setM2D);

	resvM2D = 0;
    VI.MeasureVSamples (allpins, resvM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvM2D == 9999);

    FloatM1D resvpM1D;  
    VI.MeasureVSamples (vi16pins[0], resvpM1D, 1 V);		// Single pin
    CHECK(resvpM1D == 1);

    // V samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVSamples (allpins, resvM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resvM2D == 9999);

    // Vdiff average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resvdM1D;  
    VI.MeasureVdiffAverage (allpins, refpins, resvdM1D, 1 V); 	// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resvdM1D == 1);
    CHECK(resvdM1D.GetSize() == allpins.GetNumPins());    
	PinML refs = VI.GetMeasureRefPins();
    CHECK(refpins == refs);
    
    VI.MeasureVdiffAverage (allpins, refpins, resvdM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resvdM1D == sim_setM1D);

	resvdM1D = 0;
    VI.MeasureVdiffAverage (allpins, refpins, resvdM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvdM1D == 9999);

    VI.MeasureVdiffAverage (vi16pins[0], refpins[0], resvpM, 1 V);		// Single pin
    CHECK(resvpM == 1);
	refs = VI.GetMeasureRefPins();
    CHECK(PinML(refpins[0]) == refs);

    // Vdiff average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvdM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVdiffAverage (allpins, refpins, resvdM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resvdM1D == 9999);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resvdM2D;  
    VI.MeasureVdiffSamples (allpins, refpins, resvdM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resvdM2D == 1);
    CHECK(resvdM2D.GetSize(2) == allpins.GetNumPins());    
    CHECK(resvdM2D.GetSize(1) == 100);    
	refs = VI.GetMeasureRefPins();
    CHECK(refpins == refs);

    VI.MeasureVdiffSamples (allpins, refpins, resvdM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resvdM2D == sim_setM2D);

	resvdM2D = 0;
    VI.MeasureVdiffSamples (allpins, refpins, resvdM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvdM2D == 9999);

    FloatM1D resvpdM1D;  
    VI.MeasureVdiffSamples (vi16pins[0], refpins[0], resvpdM1D, 1 V);		// Single pin
    CHECK(resvpdM1D == 1);
	refs = VI.GetMeasureRefPins();
    CHECK(PinML(refpins[0]) == refs);

    // Vdiff  samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvdM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVdiffSamples (allpins, refpins, resvdM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resvdM2D == 9999);

    // I average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resiM1D;  
    VI.MeasureIAverage (allpins, resiM1D, 1 mA); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resiM1D == 1 mA);
    CHECK(resiM1D.GetSize() == allpins.GetNumPins());    

    CHECKER_FILL_M1D (sim_setM1D, allpins.GetNumPins(), 2 mA, 3 mA);
    VI.MeasureIAverage (allpins, resiM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resiM1D == sim_setM1D);

	resiM1D = 0;
    VI.MeasureIAverage (allpins, resiM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resiM1D == 9999);

    FloatM resipM;  
    VI.MeasureIAverage (vi16pins[0], resipM, 1 mA);		// Single pin
    CHECK(resipM == 1 mA);

    // I average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resiM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureIAverage (allpins, resiM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resiM1D == 9999);

    // V samples, parallel:
    VI.MeasureVAverage (allpins, resvM1D, 1 V);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resiM2D;  
    VI.MeasureISamples (allpins, resiM2D, 1 mA); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resiM2D == 1 mA);
    CHECK(resiM2D.GetSize(2) == allpins.GetNumPins());    
    CHECK(resiM2D.GetSize(1) == 100);    

    sim_setM2D.SetValue(0, FloatM1D(100, 1 mA));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 mA));
    VI.MeasureISamples (allpins, resiM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resiM2D == sim_setM2D);

	resiM2D = 0;
    VI.MeasureISamples (allpins, resiM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resiM2D == 9999);

    FloatM1D resipM1D;  
    VI.MeasureISamples (vi16pins[0], resipM1D, 1 mA);		// Single pin
    CHECK(resipM1D == 1 mA);

    // V samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resiM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureISamples (allpins, resiM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resiM2D == 9999);

	// Immediate measurements with StartMeasure.
    // The parallel/serial doesn't need to be varied here since it's the
    // same code being executed as in the above cases. Also the sim values,
    // pin interface need to be checked once since it's the same Read for all
    // types of measures.
    // V average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resrM1D;  
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (allpins, resrM1D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resrM1D == 1);
    CHECK(resrM1D.GetSize() == allpins.GetNumPins());    

    CHECKER_FILL_M1D (sim_setM1D, allpins.GetNumPins(), 2, 3);
    VI.MeasureVAverage (allpins, resrM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resrM1D == sim_setM1D);

	resrM1D = 0;
	VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);

    FloatM resrpM;  
    VI.StartMeasure (vi16pins[0], VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (vi16pins[0], resrpM, 1 V); 	// Single pin
    CHECK(resrpM == 1);

    // V samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
    FloatM2D resrM2D;  
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resrM2D == 1);
    CHECK(resrM2D.GetSize(2) == allpins.GetNumPins());    
    CHECK(resrM2D.GetSize(1) == 100);    

    sim_setM2D.SetValue(0, FloatM1D(100, 1 V));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 V));
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resrM2D == sim_setM2D);

	resrM2D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);

    FloatM1D resrpM1D;  
    VI.StartMeasure (vi16pins[0], VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (vi16pins[0], resrpM1D, 1 V);		// Single pin
    CHECK(resrpM1D == 1);

	// Vdiff average, parallel
	resrM1D = 0;
    VI.StartMeasureDiff (allpins, refpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
	resrM2D = 0;
    VI.StartMeasureDiff (allpins, refpins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// I average, parallel
	resrM1D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // I samples, parallel:
    VI.MeasureVAverage (allpins, resvM1D, 1 V);
	resrM2D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// Immediate measurements with StartMeasure composite.
    // The parallel/serial doesn't need to be varied here since it's the
    // same code being executed as in the above cases. Also the sim values,
    // pin interface have been checked once above.
    // V average, parallel:
	resrM1D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 16 V, 100, 10 usec);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // V samples, parallel:
	resrM2D = 0;
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 16 V, 100, 10 usec);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// Vdiff average, parallel
	resrM1D = 0;
    VI.StartMeasureDiff (allpins, refpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 16 V, 100, 10 usec);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
	resrM2D = 0;
    VI.StartMeasureDiff (allpins, refpins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, 16 V, 100, 10 usec);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// I average, parallel
	resrM1D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 mA, 100, 10 usec);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    FloatM ganged;
    VI.ReadMeasureGanged (allpins, ganged, UTL_VOID); // VOID M sim val
    CHECK(ganged == 9999);  // expect the invalid measure value when timeout occurs

    VI.ReadMeasureGanged (allpins, ganged, 1 mA); // sim val
    CHECK(ganged == 1 mA);

    // I samples, parallel:
    VI.MeasureVAverage (allpins, resvM1D, 1 V);
	resrM2D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5 mA, 100, 10 usec);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    
    // Clear measurements, measure count, wait:
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5 mA, 100, 10 usec);
    BoolM1D tmout = VI.Wait (allpins);
    CHECK(tmout == false);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); 

	UnsignedM1D countM1D;
    VI.ReadMeasureCount (allpins, countM1D, 100); //M1D unsized
    CHECK(countM1D == 100);    

    VI.ReadMeasureCount (allpins, countM1D, UnsignedM1D(UTL_VOID)); //M1D sized, void sim val
    CHECK(countM1D == 0);    
    
	UnsignedM countM;
    VI.ReadMeasureCount (allpins[0], countM, 50); //pin based
    CHECK(countM == 50);    
}

TEST(Compensation)
{
    printf ("\nTesting compensation APIs...\n");
    PinML allpins	("vi16pins");

    VI.Force (allpins, VI_FORCE_V, 0, VI16_MAX_VOLTAGE, 
    	VI16E_MAX_CURRENT, VI16E_MIN_CURRENT);
 	VI.SetBandwidthV (allpins, VI_COMP_MIN_RISE_TIME, DBL_MAX);
    VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == VI_COMP_MIN_SETTLING_TIME);
    FloatM1D cload = VI.GetCompensationVCload (allpins);
    CHECK(cload == DBL_MAX);

    VICompensationTypeM1D comp_type_set;
    CHECKER_FILL_M1D (comp_type_set, allpins.GetNumPins(), 
    	VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_SETTLING_TIME);

	VI.ForceI (allpins, 0);
 	VI.SetBandwidthV (allpins, comp_type_set, FloatM1D(allpins.GetNumPins(), DBL_MAX));
    comp_type = VI.GetCompensationVType (allpins);
    CHECK_EQUAL( comp_type_set, comp_type );
    cload = VI.GetCompensationVCload (allpins);
    CHECK(cload == DBL_MAX);

 	VI.SetDefaultBandwidth (allpins);
    comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == VI_COMP_MIN_OVERSHOOT);
    cload = VI.GetCompensationVCload (allpins);
    CHECK(cload == 0);
}

TEST(Miscellaneous)
{
    printf ("\nTesting miscellaneous APIs...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");

	// Timeout:
    VI.SetTimeout (2 sec);
    FloatS timeout = VI.GetTimeout();
    CHECK(timeout == 2);

	// Charge:
    BoolM1D charge_timeout = VI.WaitForCharge (allpins);
    CHECK(charge_timeout == false);
    FloatM1D credit = VI.ReadDutyCycleCredit (allpins);
    CHECK(credit == 1);

    // Accuracy:
    VI.SetAccuracy (allpins, VI_ACCURACY_HIGH);
    VIAccuracyM1D accuracy = VI.GetAccuracy (allpins);
    CHECK(accuracy == VI_ACCURACY_HIGH);
    VI.SetAccuracy (allpins, VI_ACCURACY_LOW);
    accuracy = VI.GetAccuracy (allpins);
    CHECK(accuracy == VI_ACCURACY_HIGH);

	// Alarms:
    IntM1D alarms = VI.ReadAlarms(allpins);
    CHECK(alarms == VI_ALARM_NONE);
}

TEST(Initialize)
{
    printf ("\nTesting the Initialize API...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");

	// Start from different settings:
    VI.SetRailsV (vi16bpins, 40 V, -2 V);
    VI.SetRailsV (vi16pins, 10 V, -10 V);
 	VI.SetBandwidthV (allpins, VI_COMP_MIN_RISE_TIME, DBL_MAX);
    VI.SetSwitchMode (allpins, VI_SWITCH_HOT);
    VI.ConnectDZ (allpins, VI_MODE_LOCAL);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Force (allpins, VI_FORCE_V, 1 V, 5 V, 5 mA, 5 mA, -5 mA, UTL_VOID);
    VI.Force (allpins, VI_FORCE_I, 1 mA, 5 mA, 5 V, 4 V, -4 V, UTL_VOID);
    VI.Gate (allpins, VI_GATE_ON);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5 V, 100, 10 usec);
    VI.SetInvalidMeasureValue (allpins, 9999);
    
	VI.Initialize (allpins);

	// Config:
    FloatM1D config_v = VI.GetConfigV (vi16pins); 
    FloatM1D config_i = VI.GetConfigI (vi16pins); 
    VIConfigModeM1D config_mode = VI.GetConfigMode (vi16pins); 
    CHECK(config_v < VI16_MAX_VOLTAGE + Precision && config_v > VI16_MAX_VOLTAGE - Precision);
    CHECK(config_i < VI16_MAX_CURRENT + Precision && config_i > VI16_MAX_CURRENT - Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

    config_v = VI.GetConfigV (vi16bpins); 
    config_i = VI.GetConfigI (vi16bpins); 
    config_mode = VI.GetConfigMode (vi16bpins); 
    CHECK(config_v < VI16B_MAX_VOLTAGE + Precision && config_v > VI16B_MAX_VOLTAGE - Precision);
    CHECK(config_i < VI16_MAX_CURRENT + Precision && config_i > VI16_MAX_CURRENT - Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

	// Connect:
    VISwitchModeM1D switch_mode = VI.GetSwitchMode (allpins); 
    CHECK(switch_mode == VI_SWITCH_AUTO);
    VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);
    connect_mode = VI.GetConnectDZMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);

	// Triggers:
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
    
    // Rails:
    FloatM1D vmax = VI.GetRailVmax(allpins);
    CHECK(vmax == VI16_MAX_VOLTAGE);
    FloatM1D vmin = VI.GetRailVmin(vi16pins);
    CHECK(vmin == VI16_MIN_VOLTAGE);
    FloatM1D vminb = VI.GetRailVmin(vi16bpins);
    CHECK(vminb == VI16B_MIN_VOLTAGE);

    // Accuracy:
    VIAccuracyM1D accuracy = VI.GetAccuracy (allpins);
    CHECK(accuracy == VI_ACCURACY_HIGH);

    // Compensation:
    VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == VI_COMP_MIN_OVERSHOOT);
    FloatM1D cload = VI.GetCompensationVCload (allpins);
    CHECK(cload == 0);

	// Force:
    FloatM1D clamp = VI.GetClampImax (allpins);
    CHECK(clamp == VI16_INIT_ICLAMP_MAX);
    clamp = VI.GetClampImin (allpins);
    CHECK(clamp == VI16_INIT_ICLAMP_MIN);
    clamp = VI.GetClampVmax (allpins);
    CHECK(clamp == VI16_INIT_VCLAMP_MAX);
    clamp = VI.GetClampVmin (allpins);
    CHECK(clamp == VI16_INIT_VCLAMP_MIN);
    
    FloatM1D force = VI.GetForceV (allpins);
    CHECK(force == 0);
    force = VI.GetForceI (allpins);
    CHECK(force == VI16_INIT_IRANGE);
    
    FloatM1D force_range = VI.GetForceVRange (allpins);
    CHECK(force_range == VI16_INIT_VRANGE);
    force_range = VI.GetForceIRange (allpins);
    CHECK(force_range == VI16_INIT_IRANGE);
    
    VIForceTypeM1D force_type = VI.GetForceType (allpins);
    CHECK(force_type == VI_FORCE_V);

	// Measure setup:
    FloatM1D invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == UTL_FAIL_VALUE);
    FloatS timeout = VI.GetTimeout();
    CHECK(timeout == 1);

    FloatM1D meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VI16_INIT_VRANGE);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VI16_INIT_IRANGE);
    
    UnsignedM1D samples = VI.GetMeasureSamples(allpins);
    CHECK(samples == 1);

    FloatM1D delay = VI.GetMeasureDelay(allpins);
    CHECK(delay == SAMPLE_PERIOD_MINIMUM);

    VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);

    FloatM1D filter_freq = VI.GetMeasureFilterFrequency(allpins);
    CHECK(filter_freq == 100e3);

    VIMeasureTypeM1D meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_UNDEFINED);

    VIMeasureModeM1D meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    MeasureMethodS meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL);
}

TEST(Constraints)
{
    printf ("\nTesting constraints...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");
    
    FloatS1D 	cmin, cmax, cmin1, cmax1;
    UnsignedS1D ucmin, ucmax;
    
	// Force and ranges, non-extended mode:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.GetConstraints (vi16bpins, VI_CONSTR_VFORCE, cmax1, cmin1);
    CHECK(cmax1 == VI16_MAX_VOLTAGE);
    CHECK(cmin1 == VI16B_MIN_VOLTAGE);
    VI.GetConstraints (vi16pins, VI_CONSTR_VFORCE, cmax1, cmin1);
    CHECK(cmax1 == VI16_MAX_VOLTAGE);
    CHECK(cmin1 == VI16_MIN_VOLTAGE);

    VI.GetConstraints (vi16bpins, VI_CONSTR_VMEASURE, cmax1, cmin1);
    CHECK(cmax1 == VI16_MAX_VOLTAGE);
    CHECK(cmin1 == VI16B_MIN_VOLTAGE);
    VI.GetConstraints (vi16pins, VI_CONSTR_VMEASURE, cmax1, cmin1);
    CHECK(cmax1 == VI16_MAX_VOLTAGE);
    CHECK(cmin1 == VI16_MIN_VOLTAGE);

    VI.GetConstraints (allpins, VI_CONSTR_IFORCE, cmax, cmin);
    CHECK(cmax == VI16_MAX_CURRENT);
    CHECK(cmin == VI16_MIN_CURRENT);

    VI.GetConstraints (allpins, VI_CONSTR_IMEASURE, cmax, cmin);
    CHECK(cmax == VI16_MAX_CURRENT);
    CHECK(cmin == VI16_MIN_CURRENT);

    // Extended mode:
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.GetConstraints (vi16bpins, VI_CONSTR_VFORCE, cmax1, cmin1);
    CHECK(cmax1 == VI16B_MAX_VOLTAGE);
    CHECK(cmin1 == VI16B_MIN_VOLTAGE);

    VI.GetConstraints (vi16bpins, VI_CONSTR_VMEASURE, cmax1, cmin1);
    CHECK(cmax1 == VI16B_MAX_VOLTAGE);
    CHECK(cmin1 == VI16B_MIN_VOLTAGE);

    VI.GetConstraints (vi16bpins, VI_CONSTR_IFORCE, cmax1, cmin1);
    CHECK(cmax1 == VI16E_MAX_CURRENT);
    CHECK(cmin1 == VI16E_MIN_CURRENT);

    VI.GetConstraints (vi16bpins, VI_CONSTR_IMEASURE, cmax1, cmin1);
    CHECK(cmax1 == VI16E_MAX_CURRENT);
    CHECK(cmin1 == VI16E_MIN_CURRENT);

	// Clamps:
    VI.SetRailsV(vi16bpins, VI16_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.GetConstraints (vi16bpins, VI_CONSTR_VCLAMP_MAX, cmax1, cmin1);
    CHECK(cmax1 == VI16_MAX_VOLTAGE);
    CHECK(cmin1 == VI16B_MIN_VOLTAGE);
    VI.GetConstraints (vi16pins, VI_CONSTR_VCLAMP_MAX, cmax1, cmin1);
    CHECK(cmax1 == VI16_MAX_VOLTAGE);
    CHECK(cmin1 == VI16_MIN_VOLTAGE);

    VI.GetConstraints (vi16bpins, VI_CONSTR_VCLAMP_MIN, cmax1, cmin1);
    CHECK(cmax1 == VI16_MAX_VOLTAGE);
    CHECK(cmin1 == VI16B_MIN_VOLTAGE);
    VI.GetConstraints (vi16pins, VI_CONSTR_VCLAMP_MIN, cmax1, cmin1);
    CHECK(cmax1 == VI16_MAX_VOLTAGE);
    CHECK(cmin1 == VI16_MIN_VOLTAGE);

    VI.GetConstraints (allpins, VI_CONSTR_ICLAMP_MAX, cmax, cmin);
    CHECK(cmax == VI16_MAX_CURRENT);
    CHECK(cmin == 0);
    VI.GetConstraints (allpins, VI_CONSTR_ICLAMP_MIN, cmax, cmin);
    CHECK(cmin == VI16_MIN_CURRENT);
    CHECK(cmax == 0);

	// Measure parameters:
    VI.GetConstraints (allpins, VI_CONSTR_MEASURE_SAMPLES, ucmax, ucmin);
    CHECK(ucmin == 1);
    CHECK(ucmax == VI16_MAX_SAMPLES);
    
    VI.GetConstraints (allpins, VI_CONSTR_MEASURE_DELAY, cmax, cmin);
    CHECK(cmin == SAMPLE_PERIOD_MINIMUM);
    CHECK(cmax == SAMPLE_PERIOD_MAXIMUM);
    
    VI.GetConstraints (allpins, VI_CONSTR_CLOAD, cmax, cmin);
    CHECK(cmin == 0);
    CHECK(cmax == DBL_MAX);
}    

TEST(ABUSConnection)
{
    printf ("\nTesting ABUS connection...\n");
    PinML vi16pin 	("vi16pin");
    PinML vi16bpin	("vi16bpin");
    PinML dvmpin	("dvmpin");
    
    Sites saved_sites = ActiveSites; 
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
    {
    	RunTime.SetActiveSites (*siter);

		// Cal bus local:
	    SYS.Connect (vi16pin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			     dvmpin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
        
    	VIConnectPathM1D connect_path = VI.GetConnectPath (vi16pin); 
    	CHECK(connect_path == VI_TO_ABUS);

	    SYS.Disconnect (vi16pin, dvmpin); 
    	connect_path = VI.GetConnectPath (vi16pin); 
    	CHECK(connect_path == VI_DISCONNECTED);

		// ABUS local:
	    SYS.Connect (vi16pin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			     vi16bpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 
        
    	connect_path = VI.GetConnectPath (vi16pin); 
    	CHECK(connect_path == VI_TO_ABUS);
    	connect_path = VI.GetConnectPath (vi16bpin); 
    	CHECK(connect_path == VI_TO_ABUS);

	    SYS.Disconnect (vi16pin, vi16bpin); 
    	connect_path = VI.GetConnectPath (vi16pin); 
    	CHECK(connect_path == VI_DISCONNECTED);
    	connect_path = VI.GetConnectPath (vi16bpin); 
    	CHECK(connect_path == VI_DISCONNECTED);

    }
    RunTime.SetActiveSites (saved_sites);    
}

TEST(Delays)
{
    printf ("\nTesting settling delays...\n");
    PinML vi16pins 	("vi16pin");
    PinML vi16bpins	("vi16bpin");
    PinML allpins	("vi16pins");
    
    UTL_DELAY_MANAGER* delay_man = UTL_DELAY_MANAGER::GetDelayManager();
    VI.Disconnect (allpins);

	// Connect:
    VI.Connect (vi16pins, VI_TO_DUT, VI_MODE_LOCAL);
	CHECK_CLOSE(500 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Connect (vi16pins, VI_TO_DUT, VI_MODE_REMOTE);
	CHECK_CLOSE(500 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Disconnect (vi16pins);
	CHECK_CLOSE(200 usec, delay_man->GetLastQueuedDelay(), 1 usec);

    VI.Connect (vi16bpins, VI_TO_DUT, VI_MODE_LOCAL);
	CHECK_CLOSE(2000 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Connect (vi16bpins, VI_TO_DUT, VI_MODE_REMOTE);
	CHECK_CLOSE(2000 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Disconnect (vi16bpins);
	CHECK_CLOSE(1000 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    
    // Gate on:
	VI.SetBandwidthV (allpins, VI_COMP_MIN_SETTLING_TIME, 0);    
    VI.SetMeasureIRange(allpins, 50 uA);
    VI.ForceV (vi16pins, 5 V);						  // won't post
    VI.Connect (vi16pins, VI_TO_DUT, VI_MODE_LOCAL);  // post a connect delay
    VI.Gate (vi16pins, VI_GATE_ON);					  // post ForceV delay
	CHECK_CLOSE(104 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    VI.Disconnect (vi16pins);						  // post disconnect delay
    VI.Gate (vi16pins, VI_GATE_OFF_LOZ);				  // post ForceV delay
	CHECK_CLOSE(104 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay

    VI.ForceV (vi16bpins, 5 V);						  // won't post
    VI.Connect (vi16bpins, VI_TO_DUT, VI_MODE_LOCAL);  // post a connect delay
    VI.Gate (vi16bpins, VI_GATE_ON);					  // post ForceV delay
	CHECK_CLOSE(136 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    VI.Disconnect (vi16bpins);						  // post disconnect delay
    VI.Gate (vi16bpins, VI_GATE_OFF_LOZ);				  // post ForceV delay
	CHECK_CLOSE(136 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    
    struct test_data
    {
    	double vforce, irange, texp;
        VICompensationTypeS comp;
    } vi16_test_data[] =
    {
    	{9, 	5 uA, 	1664 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	50 uA, 	144 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	500 uA, 133 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	5 mA, 	218 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	50 mA, 	127 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{-9, 	50 mA, 	127 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{16, 	5 uA, 	2895 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	50 uA, 	230 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	500 uA, 124 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	5 mA, 	126 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	50 mA, 	125 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{-16, 	50 mA, 	125 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{9, 	5 uA, 	1778 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	50 uA, 	1345 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	500 uA, 1327 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	5 mA, 	1327 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	50 mA, 	1300 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{-9, 	50 mA, 	1300 usec, 	VI_COMP_MIN_OVERSHOOT},

    	{16, 	5 uA, 	2812 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	50 uA, 	1284 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	500 uA, 1290 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	5 mA, 	1290 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	50 mA, 	1290 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{-16, 	50 mA, 	1290 usec, 	VI_COMP_MIN_OVERSHOOT},

        {9999}
    };
    
	// VI16 ForceV
    VI.Gate(vi16pins, VI_GATE_ON);					
	for (int i = 0; vi16_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vi16pins, vi16_test_data[i].comp, 0);    
    	VI.ForceV (vi16pins, 0 V);
    	VI.SetMeasureIRange (vi16pins, vi16_test_data[i].irange);
    	VI.ForceV (vi16pins, vi16_test_data[i].vforce);						  
		CHECK_CLOSE(vi16_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
    
	// VI16 ForceV with clamps
	for (int i = 0; vi16_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vi16pins, vi16_test_data[i].comp, 0);    
    	VI.Force (vi16pins, VI_FORCE_V, 0 V, 16 V, 100 mA);
    	VI.SetMeasureIRange (vi16pins, vi16_test_data[i].irange);
    	VI.ForceV (vi16pins, vi16_test_data[i].vforce);						  
		CHECK_CLOSE(vi16_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}

    test_data vi16b_test_data[] =
    {
    	{20, 	5 uA,  1900 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	50 uA, 	136 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	500 uA, 136 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	5 mA, 	136 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	50 mA, 	136 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{-4, 	50 mA, 	136 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{44, 	5 uA,  4180 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	50 uA, 	171 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	500 uA, 171 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	5 mA, 	171 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	50 mA, 	171 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{17, 	5 uA,  1615 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	50 uA, 	156 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	500 uA, 156 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	5 mA, 	156 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	50 mA, 	156 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{-4, 	50 mA, 	156 usec, 	VI_COMP_MIN_OVERSHOOT},

    	{44, 	5 uA,  4180 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	50 uA, 	198 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	500 uA, 198 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	5 mA, 	198 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	50 mA, 	198 usec, 	VI_COMP_MIN_OVERSHOOT},

        {9999}
	};
    
	// VI16B ForceV
    VI.ForceV (vi16bpins, 0 V);
    VI.Gate(vi16bpins, VI_GATE_OFF_LOZ);					
    VI.SetRailsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.SetClampsV(vi16bpins, VI16B_MAX_VOLTAGE, VI16B_MIN_VOLTAGE);
    VI.Gate(vi16bpins, VI_GATE_ON);					
	for (int i = 0; vi16b_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vi16bpins, vi16b_test_data[i].comp, 0);    
    	VI.ForceV (vi16bpins, 0 V);
    	VI.SetMeasureIRange (vi16bpins, vi16b_test_data[i].irange);
    	VI.ForceV (vi16bpins, vi16b_test_data[i].vforce);						  
		CHECK_CLOSE(vi16b_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
    
	// VI16B ForceV with clamps
	for (int i = 0; vi16b_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vi16bpins, vi16b_test_data[i].comp, 0);    
    	VI.Force (vi16bpins, VI_FORCE_V, 0 V, 44 V, 50 mA);
    	VI.SetMeasureIRange (vi16bpins, vi16b_test_data[i].irange);
    	VI.ForceV (vi16bpins, vi16b_test_data[i].vforce);						  
		CHECK_CLOSE(vi16b_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
}

// A decision was made to not disconnect at EOT and leave the user to do so
// in the OnPowerDown flow.
// TEST(EOT)
// {
//     printf ("\nTesting EOT disconnect...\n");
//     PinML vi16pins 	("vi16pin");
//     PinML vi16bpins	("vi16bpin");
//     PinML allpins	("vi16pins");
// 
// 	// Connect:
//     VI.ConnectDZ (allpins, VI_MODE_REMOTE);
//     VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
//     VI.Gate (allpins, VI_GATE_ON);
//     
//     // Issue EOT:
//     UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (
//     	UTL_DRIVER_EVENT_END_OF_TEST);
//         
//     // Check for disconnect. DZ should not be touched.    
//     VIConnectModeM1D connect_mode = VI.GetConnectDZMode (allpins); 
//     CHECK(connect_mode == VI_MODE_REMOTE);
//     VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
//     CHECK(connect_path == VI_DISCONNECTED);
//     connect_mode = VI.GetConnectMode (allpins); 
//     CHECK(connect_mode == VI_MODE_LOCAL);
//     VIGateStateM1D gate_state = VI.GetGateState (allpins); 
//     CHECK(gate_state == VI_GATE_OFF_LOZ);
// }
