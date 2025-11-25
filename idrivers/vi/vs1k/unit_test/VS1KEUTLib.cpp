// -----------------------------------------------------------------
// VS1KEUTLib.cpp
//
// Unit test for VS1K.  
// As written, this test will check the basics for the instrument, 
// but needs more enhancement before it is complete.
// Requires a VS1K in slot 8 (channels 1-8), and uses two sites.
// -----------------------------------------------------------------


#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>

const	FloatS		VS1K_MIN_VOLTAGE			=	0.0;
const	FloatS		VS1K_MAX_VOLTAGE			=	1000.0;

const	FloatS		VS1K_MIN_VRANGE				=	100.0;
const	FloatS		VS1K_MAX_VRANGE				=	1000.0;

const	FloatS		VS1K_MIN_IRANGE				=	20.0e-6;
const	FloatS		VS1K_MAX_IRANGE				=	20.0e-3;

const	FloatS		VS1K_INIT_VRANGE			=	100.0;
const	FloatS		VS1K_INIT_MVRANGE			=	1000.0;
const	FloatS		VS1K_INIT_MIRANGE			=	20.0e-6;

const	UnsignedS	MINIMUM_SAMPLES				=	1;
const	UnsignedS	MAXIMUM_SAMPLES				=	1023;

// Sample periods for measurements (in ns)
const	FloatS	   	VS1K_MV_SAMPLE_PERIOD		=	4980;
const	FloatS	   	VS1K_MV_SAMPLE_DELAY		=	(VS1K_MV_SAMPLE_PERIOD * 1.0e-9);
const	FloatS	   	VS1K_MI_SAMPLE_PERIOD		=	49980;
const	FloatS	   	VS1K_MI_SAMPLE_DELAY		=	(VS1K_MI_SAMPLE_PERIOD * 1.0e-9);
;
const	FloatS		SAMPLE_PERIOD_MINIMUM		=	VS1K_MV_SAMPLE_DELAY;
const	FloatS		SAMPLE_PERIOD_MAXIMUM		=	VS1K_MI_SAMPLE_DELAY;

const	FloatS		MIN_BANDWIDTH				=	200.0;	
const	FloatS		MAX_BANDWIDTH				=	1600.0;	


using namespace std;

static UTL_PROPERTY_MANAGER *VIPropMan = NULL;

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////
//
//		Valid Syntax for VS1K
//
#if 0

	In EUT		-	Initialize 

	In EUT		-	Connect 
	In EUT		-	Disconnect 
	In EUT		-	ConnectMS 
	In EUT		-	DisconnectMS 
	In EUT		-	SetGuardDisconnectMode 
	In EUT		-	SetSwitchMode 
	In EUT		-	Gate 
	In EUT		-	GetConnectPath 
	In EUT		-	GetConnectMode 
	In EUT		-	GetMSState 
	In EUT		-	GetConnectMSMode 
	In EUT		-	GetGuardDisconnectMode 
	In EUT		-	GetSwitchMode 
	In EUT		-	GetGateState 
	In EUT		-	GetGateMode 

	In EUT		-	ForceV 
	In EUT		-	Force 
	In EUT		-	GetForceV 
	In EUT		-	GetForceVRange 
	In EUT		-	GetForceType 

	In EUT		-	InitializeMeasure 
	In EUT		-	SetInvalidMeasureValue 
	In EUT		-	SetMeasureVRange 
	In EUT		-	SetMeasureIRange 
	In EUT		-	SetMeasureSamples 
	In EUT		-	SetMeasureFilter 
	In EUT		-	SetMeasureMethod 
	In EUT		-	ClearMeasurements 
	In EUT		-	StartMeasure 
	In EUT		-	StartMeasureDiff 
	In EUT		-	GetInvalidMeasureValue 
	In EUT		-	GetMeasureVRange 
	In EUT		-	GetMeasureSamples 
	In EUT		-	GetMeasureDelay 
	In EUT		-	GetMeasureFilterType 
	In EUT		-	GetMeasureFilterFrequency 
	In EUT		-	GetMeasureType 
	In EUT		-	GetMeasureMode 
	In EUT		-	GetMeasureMethod 
	In EUT		-	GetMeasureRefPins 

	In EUT		-	SetDefaultBandwidth 
	In EUT		-	SetBandwidthV 
	In EUT		-	SetBandwidth 
	In EUT		-	GetCompensationVType 
	In EUT		-	GetBandwidth 

	In EUT		-	SetTimeout 
	In EUT		-	Wait 
	In EUT		-	WaitForCharge 
	In EUT		-	GetTimeout 
	In EUT		-	SetChargeWaitThreshold 
	In EUT		-	GetChargeWaitThreshold 
	In EUT		-	ReadAlarms 
	In EUT		-	ReadDutyCycleCredit 
	In EUT		-	GetRailVmax 
	In EUT		-	GetRailVmin 
	In EUT		-	GetAccuracy 
	In EUT		-	GetConstraints 

	Not in EUT	-	MeasureVAverage 
	Not in EUT	-	MeasureVSamples 
	Not in EUT	-	MeasureVdiffAverage 
	Not in EUT	-	MeasureVdiffSamples 
	Not in EUT	-	MeasureIAverage 
	Not in EUT	-	MeasureISamples 
	Not in EUT	-	ReadMeasureAverage 
	Not in EUT	-	ReadMeasureSamples 
	Not in EUT	-	ReadMeasureCount 

#endif
//
//
///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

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
    VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("vi")->GetPropertyManager();

	// Note that this must be the very first thing we do, otherwise
    // once used, the pins will no pick up the validation HW types,
    // because their dirty flags will be cleared.
    
    printf ("\nEnabling the extended validation...\n");
    
    int ht;
    ht = UTL_RESOURCE_MANAGER::instance()->GetHardwareType ("VS1K");
    UTL_AddValidationTypes ("pin1", &ht, 1);  

	VIPropMan->SetExtendedValidation(true);
}

            
TEST(Defaults)
{
    printf ("\nTesting default settings...\n");
    PinML allpins	("allpins");

	// Connect:
	//
    VISwitchModeM1D switch_mode = VI.GetSwitchMode (allpins); 
    VIConnectPathM1D	connect_path = VI.GetConnectPath (allpins); 
    CHECK_EQUAL( VI_SWITCH_AUTO, 		switch_mode );
    CHECK_EQUAL( VI_DISCONNECTED, 		connect_path );

    VIGuardModeM1D mode = VI.GetGuardDisconnectMode (allpins); 
    CHECK_EQUAL( VI_GUARD_FLOATING, 	mode );

    VIConnectModeM1D	connect_mode = VI.GetConnectMode (allpins); 
    VIConnectMSModeM1D	msmode		 = VI.GetConnectMSMode(allpins);
    ConnectStateM1D		msmodeConn	 = VI.GetMSState(allpins);
    CHECK_EQUAL( VI_MODE_LOCAL, 		connect_mode );
    CHECK_EQUAL( VI_CONNECT_MS_BOTH, 	msmode );
    CHECK_EQUAL( CONNECT_OFF, 			msmodeConn );

    VIGateStateM1D		gate_state	 = VI.GetGateState (allpins); 
    VIGateModeM1D		gate_mode	 = VI.GetGateMode (allpins); 
    CHECK_EQUAL( VI_GATE_OFF_LOZ, 		gate_state);
    CHECK_EQUAL( VI_GATE_AUTO_OFF, 		gate_mode);

    // Rails:
	//
    FloatM1D		vmax	 = VI.GetRailVmax(allpins);
    FloatM1D		vmin	 = VI.GetRailVmin(allpins);
    CHECK_CLOSE( VS1K_MAX_VOLTAGE, 		vmax,			Precision );
    CHECK_CLOSE( VS1K_MIN_VOLTAGE, 		vmin,			Precision );

    // Accuracy:
	//
    VIAccuracyM1D	accuracy = VI.GetAccuracy (allpins);
    CHECK_EQUAL( VI_ACCURACY_HIGH, 		accuracy );

	// Force:
	//
    FloatM1D		force		= VI.GetForceV (allpins);
    FloatM1D		force_range = VI.GetForceVRange (allpins);
    VIForceTypeM1D	force_type	= VI.GetForceType (allpins);
    CHECK_CLOSE( 0.0, 				force, 				Precision );
    CHECK_CLOSE( 100,				force_range,		Precision );
    CHECK_EQUAL( VI_FORCE_V, 		force_type );

	// Measure setup:
	//
    FloatM1D		invalid_measure = VI.GetInvalidMeasureValue(allpins);
    FloatS			timeout			= VI.GetTimeout();
    CHECK_CLOSE( UTL_FAIL_VALUE, 	invalid_measure,	Precision );
    CHECK_CLOSE( 1.0, 				timeout,			Precision );

    FloatM1D		meas_range		= VI.GetMeasureVRange(allpins);
    CHECK_CLOSE( VS1K_INIT_MVRANGE, meas_range,			Precision );

    				meas_range		= VI.GetMeasureIRange(allpins);			//	(??)
    CHECK_CLOSE( VS1K_INIT_MIRANGE, meas_range,			Precision );
    
    UnsignedM1D		samples			= VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( 128, 				samples );

    FloatM1D		delay			= VI.GetMeasureDelay(allpins);
    CHECK_CLOSE( SAMPLE_PERIOD_MINIMUM, delay,			Precision );

    VIFilterTypeM1D filter_type		= VI.GetMeasureFilterType(allpins);
    CHECK_EQUAL( VI_FILTER_BYPASS,	filter_type );

    FloatM1D		filter_freq		= VI.GetMeasureFilterFrequency(allpins);		//	(??)
    CHECK_CLOSE( 100e3,				filter_freq,		Precision  );

    VIMeasureTypeM1D meas_type		= VI.GetMeasureType (allpins);
    CHECK_EQUAL( VI_MEASURE_UNDEFINED, meas_type );

    VIMeasureModeM1D meas_mode		= VI.GetMeasureMode (allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, meas_mode );

    MeasureMethodS meas_method		= VI.GetMeasureMethod();
    CHECK_EQUAL( MEASURE_PARALLEL, meas_method );

    VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
    CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT, comp_type );

    FloatM1D		bandwidth		= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 200.0, 			bandwidth,			Precision );

    FloatM1D		thresh			= VI.GetChargeWaitThreshold(allpins);
    CHECK_CLOSE( 0.5, 				thresh,				Precision );

    FloatM1D		duty_cycle		= VI.ReadDutyCycleCredit(allpins);
    CHECK_CLOSE( 1.0,				duty_cycle,			Precision );

}


TEST(Initialize)
{
    printf ("\nTesting the Initialize API...\n");

    PinML allpins	("allpins");

    // Start from different settings:
	//
    VI.SetBandwidthV 			(allpins,	VI_COMP_MIN_RISE_TIME, 0.0);
    VI.Connect 					(allpins, 	VI_TO_DUT,				VI_MODE_THROUGH );
    VI.Force (allpins, VI_FORCE_V, 100 V, 500 V, 0.1);
    VI.Gate (allpins, VI_GATE_ON);
    VI.SetGuardDisconnectMode 	(allpins,	VI_GUARD_GROUNDED); 
    VI.ConnectMS				(allpins,	VI_CONNECT_MS_HS);

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5 V, 100, 1);
    VI.SetMeasureFilter 		(allpins,	VI_FILTER_LOW_PASS, 0.0);
    //	VI.SetMeasureDelay	 		(allpins,	100.0 msec );
    VI.SetInvalidMeasureValue 	(allpins, 	9999);
    VI.SetChargeWaitThreshold	(allpins,	0.25);
    VI.SetBandwidth				(allpins, 	900.0);
    VI.SetMeasureMethod 		(MEASURE_SERIAL);

    VICompensationTypeM1D 	comp_type		= VI.GetCompensationVType (allpins);
    VIConnectPathM1D		connect_path	= VI.GetConnectPath (allpins); 
    VIConnectModeM1D		connect_mode	= VI.GetConnectMode (allpins); 
    VISwitchModeM1D			switch_mode		= VI.GetSwitchMode (allpins); 
    FloatM1D				force			= VI.GetForceV (allpins);
    FloatM1D				force_range		= VI.GetForceVRange (allpins);
    VIForceTypeM1D			force_type		= VI.GetForceType (allpins);
    VIGateStateM1D			gate_state	 	= VI.GetGateState (allpins); 
    VIGateModeM1D			gate_mode	 	= VI.GetGateMode (allpins); 
    FloatM1D				invalid_measure = VI.GetInvalidMeasureValue(allpins);
    FloatM1D				meas_range		= VI.GetMeasureVRange(allpins);
    UnsignedM1D				samples			= VI.GetMeasureSamples(allpins);
    VIGuardModeM1D			mode		 	= VI.GetGuardDisconnectMode (allpins); 
    VIConnectMSModeM1D		msmode		 	= VI.GetConnectMSMode(allpins);
    ConnectStateM1D			msmodeConn	 	= VI.GetMSState(allpins);
    MeasureMethodS 			meas_method		= VI.GetMeasureMethod();
    FloatM1D				thresh			= VI.GetChargeWaitThreshold(allpins);
    FloatM1D				bandwidth		= VI.GetBandwidth(allpins);
    VIMeasureTypeM1D		meas_type		= VI.GetMeasureType (allpins);
    VIMeasureModeM1D		meas_mode		= VI.GetMeasureMode (allpins);
    FloatM1D				delay			= VI.GetMeasureDelay(allpins);
    VIFilterTypeM1D 		filter_type		= VI.GetMeasureFilterType(allpins);

    CHECK_EQUAL( VI_COMP_MIN_RISE_TIME, comp_type );
    CHECK_EQUAL( VI_SWITCH_AUTO, 		switch_mode );
    CHECK_EQUAL( VI_TO_DUT, 	 		connect_path );
    CHECK_EQUAL( VI_MODE_THROUGH, 		connect_mode );
    CHECK_CLOSE( 100.0, 				force, 				Precision );
    CHECK_CLOSE( 1000.0,				force_range,		Precision );
    CHECK_EQUAL( VI_FORCE_V, 			force_type );
    CHECK_EQUAL( VI_GATE_ON, 			gate_state);
    CHECK_EQUAL( VI_GATE_AUTO_OFF, 		gate_mode);
    CHECK_CLOSE( 9999, 					invalid_measure,	Precision );
    CHECK_CLOSE( 100.0, 				meas_range,			Precision );
    CHECK_EQUAL( 100, 					samples );
    CHECK_EQUAL( VI_GUARD_GROUNDED,		mode );
    CHECK_EQUAL( VI_CONNECT_MS_HS, 		msmode );
    CHECK_EQUAL( CONNECT_ON, 			msmodeConn );
    CHECK_EQUAL( MEASURE_SERIAL, 		meas_method );
    CHECK_CLOSE( 0.25, 					thresh,				Precision );
    CHECK_CLOSE( 800.0, 				bandwidth,			Precision );
    CHECK_EQUAL( VI_MEASURE_V,			meas_type );
    CHECK_EQUAL( VI_MEASURE_SAMPLES,	meas_mode );
    CHECK_CLOSE( SAMPLE_PERIOD_MINIMUM, delay,				Precision );
    CHECK_EQUAL( VI_FILTER_LOW_PASS,	filter_type );

    VI.Initialize (allpins);

    switch_mode		= VI.GetSwitchMode (allpins); 
    connect_path	= VI.GetConnectPath (allpins); 
    connect_mode	= VI.GetConnectMode (allpins); 
    msmodeConn	 	= VI.GetMSState(allpins);
    msmode		 	= VI.GetConnectMSMode(allpins);
    gate_state	 	= VI.GetGateState (allpins); 
    mode		 	= VI.GetGuardDisconnectMode (allpins); 

    force			= VI.GetForceV (allpins);
    force_range		= VI.GetForceVRange (allpins);
    force_type		= VI.GetForceType (allpins);
    meas_range		= VI.GetMeasureVRange(allpins);
    invalid_measure = VI.GetInvalidMeasureValue(allpins);
    meas_type		= VI.GetMeasureType (allpins);
    meas_mode		= VI.GetMeasureMode (allpins);
    samples			= VI.GetMeasureSamples(allpins);
    delay			= VI.GetMeasureDelay(allpins);
    filter_type		= VI.GetMeasureFilterType(allpins);

    comp_type		= VI.GetCompensationVType (allpins);
    gate_mode	 	= VI.GetGateMode (allpins); 
    thresh			= VI.GetChargeWaitThreshold(allpins);
    bandwidth		= VI.GetBandwidth(allpins);
    meas_method		= VI.GetMeasureMethod();

    CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT, comp_type );
    CHECK_EQUAL( VI_SWITCH_AUTO, 		switch_mode );
    CHECK_EQUAL( VI_DISCONNECTED, 		connect_path );
    CHECK_EQUAL( VI_MODE_LOCAL, 		connect_mode );
    CHECK_CLOSE( 0.0, 					force, 				Precision );
    CHECK_CLOSE( 100.0,					force_range,		Precision );
    CHECK_EQUAL( VI_FORCE_V, 			force_type );
    CHECK_EQUAL( VI_GATE_OFF_LOZ, 		gate_state);
    CHECK_EQUAL( VI_GATE_AUTO_OFF, 		gate_mode);
    CHECK_CLOSE( UTL_FAIL_VALUE, 		invalid_measure,	Precision );
    CHECK_CLOSE( 1000.0, 				meas_range,			Precision );
    CHECK_EQUAL( 128, 					samples );
    CHECK_EQUAL( VI_GUARD_FLOATING,		mode );
    CHECK_EQUAL( VI_CONNECT_MS_BOTH, 	msmode );
    CHECK_EQUAL( CONNECT_OFF, 			msmodeConn );
    CHECK_EQUAL( MEASURE_PARALLEL, 		meas_method );
    CHECK_CLOSE( 0.5, 					thresh,				Precision );
    CHECK_CLOSE( 200.0, 				bandwidth,			Precision );
    CHECK_EQUAL( VI_MEASURE_UNDEFINED,	meas_type );
    CHECK_EQUAL( VI_MEASURE_AVERAGE,	meas_mode );
    CHECK_CLOSE( SAMPLE_PERIOD_MINIMUM, delay,				Precision );
    CHECK_EQUAL( VI_FILTER_BYPASS,		filter_type );

    VI.SetBandwidthV (allpins, VI_COMP_MIN_RISE_TIME, 0.0);
    VI.SetBandwidth	 (allpins, 	1500.0);

    comp_type		= VI.GetCompensationVType (allpins);
    bandwidth		= VI.GetBandwidth(allpins);
    CHECK_EQUAL( VI_COMP_MIN_RISE_TIME, comp_type );
    CHECK_CLOSE( 800.0, 				bandwidth,			Precision );

    VI.SetDefaultBandwidth (allpins);

    comp_type		= VI.GetCompensationVType (allpins);
    bandwidth		= VI.GetBandwidth(allpins);
    CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT,	comp_type );
    CHECK_CLOSE( 200.0, 					bandwidth,			Precision );

}

TEST(Connect)
{
    printf ("\nTesting connect APIs...\n");

    PinML allpins	("allpins");

    printf ("\n   Switch mode...\n");

	// Switch mode:
	//
    VISwitchModeM1D switch_mode_set;
    CHECKER_FILL_M1D	(switch_mode_set, allpins.GetNumPins(), VI_SWITCH_AUTO, VI_SWITCH_AUTO);

    VI.SetSwitchMode (allpins, switch_mode_set);
    VISwitchModeM1D switch_mode_get = VI.GetSwitchMode (allpins); 
    CHECK_EQUAL			(switch_mode_set, 		switch_mode_get);

    VIConnectModeM1D	connect_mode_set;
    VIConnectModeM1D	connect_mode_get;

    printf ("\n   Scalar connect...\n");

	// Check scalar Connect and Gate:
	//
    VI.SetSwitchMode (allpins,  VI_SWITCH_AUTO);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.SetGuardDisconnectMode 	(allpins,		VI_GUARD_GROUNDED); 
    VIConnectPathM1D	connect_path = VI.GetConnectPath (allpins); 
    VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    VIGuardModeM1D 		mode 		 = VI.GetGuardDisconnectMode (allpins); 
    CHECK_EQUAL			(VI_TO_DUT, 			connect_path);
    CHECK_EQUAL			(VI_MODE_LOCAL, 		connect_mode);
    CHECK_EQUAL			(VI_GUARD_GROUNDED, 	mode );

    VI.Connect (allpins, VI_TO_DUT, 			VI_MODE_REMOTE);
    connect_path = VI.GetConnectPath (allpins); 
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK_EQUAL			(VI_TO_DUT, 			connect_path);
    CHECK_EQUAL			(VI_MODE_LOCAL, 		connect_mode );	//	REMOTE maps to LOCAL
    
    VI.Connect (allpins, VI_TO_DUT, 			VI_MODE_THROUGH);
    connect_path = VI.GetConnectPath (allpins); 
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK_EQUAL			(VI_TO_DUT, 			connect_path );
    CHECK_EQUAL			(VI_MODE_THROUGH, 		connect_mode);	//	REMOTE maps to LOCAL

    printf ("\n   Scalar gate...\n");

    VI.Gate (allpins, VI_GATE_ON);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK_EQUAL			(VI_GATE_ON, 			gate_state);

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    gate_state = VI.GetGateState (allpins); 
    CHECK_EQUAL			(VI_GATE_OFF_LOZ, 		gate_state);

    printf ("\n   Nonscalar connect...\n");

    // Check non-scalar Connect:
	//
    VI.SetSwitchMode (allpins,  VI_SWITCH_AUTO);

    VI.Connect (allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connect_path = VI.GetConnectPath (allpins); 
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK_EQUAL			(VI_TO_DUT, 			connect_path );
    CHECK_EQUAL			(VI_MODE_LOCAL, 		connect_mode );

    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    connect_path = VI.GetConnectPath (allpins); 
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK_EQUAL			(VI_TO_DUT, 			connect_path );
    CHECK_EQUAL			(VI_MODE_LOCAL, 		connect_mode );
    
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    connect_path = VI.GetConnectPath (allpins); 
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK_EQUAL			(VI_TO_DUT, 			connect_path );
    CHECK_EQUAL			(VI_MODE_THROUGH, 		connect_mode );

    printf ("\n   Multisite switch mode...\n");

    // Check multisite:
	//
    VI.SetSwitchMode (allpins, 		VI_SWITCH_AUTO);
    CHECKER_FILL_M1D (connect_mode_set, allpins.GetNumPins(), 	VI_MODE_LOCAL, 	VI_MODE_THROUGH);

    VI.Connect (allpins, 			VIConnectPathM1D(allpins.GetNumPins(), VI_TO_DUT), connect_mode_set);
    connect_mode_get = VI.GetConnectMode (allpins); 
    CHECK_EQUAL			(connect_mode_set, 		connect_mode_get);

    printf ("\n   Multisite gate...\n");

	// Gate:
	//
    VIGateStateM1D gate_state_set;
    CHECKER_FILL_M1D (gate_state_set, allpins.GetNumPins(), 	VI_GATE_ON, 	VI_GATE_OFF_LOZ);

    VI.Gate (allpins, gate_state_set);
    VIGateStateM1D gate_state_get = VI.GetGateState (allpins); 
    CHECK_EQUAL			(gate_state_set, 		gate_state_get);

    printf ("\n   MS Mode...\n");

    VI.ConnectMS(allpins, 	VI_CONNECT_MS_LS);
    VIConnectMSModeM1D	msmode		= VI.GetConnectMSMode	(allpins);
    ConnectStateM1D		msmodeConn	= VI.GetMSState			(allpins);
    CHECK_EQUAL			(CONNECT_ON, 			msmodeConn );
    CHECK_EQUAL			(VI_CONNECT_MS_LS, 		msmode );

    VI.ConnectMS(allpins, 	VI_CONNECT_MS_HS);
    msmode		= VI.GetConnectMSMode	(allpins);
    msmodeConn	= VI.GetMSState			(allpins);
    CHECK_EQUAL			(CONNECT_ON, 			msmodeConn );
    CHECK_EQUAL			(VI_CONNECT_MS_HS, 		msmode );

    VI.ConnectMS(allpins, 	VI_CONNECT_MS_BOTH);
    msmode		= VI.GetConnectMSMode	(allpins);
    msmodeConn	= VI.GetMSState			(allpins);
    CHECK_EQUAL			(CONNECT_ON, 			msmodeConn );
    CHECK_EQUAL			(VI_CONNECT_MS_BOTH, 	msmode );

    printf ("\n   Disconnect...\n");

	// Disconnect
	//
    VI.Disconnect 	(allpins);
    VI.DisconnectMS	(allpins);
    connect_path 	= VI.GetConnectPath		(allpins); 
    connect_mode 	= VI.GetConnectMode		(allpins); 
    msmode			= VI.GetConnectMSMode	(allpins);
    msmodeConn		= VI.GetMSState			(allpins);
    CHECK_EQUAL			(VI_DISCONNECTED, 		connect_path );
    CHECK_EQUAL			(connect_mode_get, 		connect_mode );
    CHECK_EQUAL			(CONNECT_OFF, 			msmodeConn );
    CHECK_EQUAL			(VI_CONNECT_MS_BOTH, 	msmode );

	//	Connect things up and then disconnect
	//
    VI.Connect 					(allpins, 	VI_TO_DUT, 		VI_MODE_REMOTE);
    VI.ConnectMS				(allpins, 	VI_CONNECT_MS_HS);
    VI.SetGuardDisconnectMode 	(allpins,	VI_GUARD_FLOATING); 
    connect_path = VI.GetConnectPath 		 (allpins); 
    connect_mode = VI.GetConnectMode 		 (allpins); 
    msmode		 = VI.GetConnectMSMode		 (allpins);
    msmodeConn	 = VI.GetMSState			 (allpins);
    mode 		 = VI.GetGuardDisconnectMode (allpins); 
    CHECK_EQUAL			(VI_TO_DUT, 			connect_path );
    CHECK_EQUAL			(VI_MODE_LOCAL, 		connect_mode );
    CHECK_EQUAL			(CONNECT_ON, 			msmodeConn );
    CHECK_EQUAL			(VI_CONNECT_MS_HS, 		msmode );
    CHECK_EQUAL			(VI_GUARD_FLOATING, 	mode );

    VI.Disconnect 	(allpins);
    VI.DisconnectMS	(allpins);
    connect_path = VI.GetConnectPath 		 (allpins); 
    connect_mode = VI.GetConnectMode 		 (allpins); 
    msmode		 = VI.GetConnectMSMode		 (allpins);
    msmodeConn	 = VI.GetMSState			 (allpins);
    mode 		 = VI.GetGuardDisconnectMode (allpins); 
    CHECK_EQUAL			(VI_DISCONNECTED, 		connect_path );
    CHECK_EQUAL			(VI_MODE_LOCAL, 		connect_mode );
    CHECK_EQUAL			(CONNECT_OFF, 			msmodeConn );
    CHECK_EQUAL			(VI_CONNECT_MS_HS, 		msmode );
    CHECK_EQUAL			(VI_GUARD_FLOATING, 	mode );
    
    printf ("\n   Redundancy...\n");

    // Walk through the redundancy check code:    
	//
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    VI.Gate (allpins, VI_GATE_ON);
    VI.Gate (allpins, VI_GATE_ON);
    VI.Disconnect (allpins);
    VI.Disconnect (allpins);
}



TEST(ForceV)
{
    printf ("\nTesting force voltage APIs...\n");

    PinML twopins 	("pin1");
    PinML pin2	("pin1");

    PinML allpins	("twopins");


    //--------------------------- Test the limits ------------------------------
    // Force V autorange
	//	
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE);
    FloatM1D force = VI.GetForceV(allpins);
    FloatM1D range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(VS1K_MAX_VOLTAGE, 		force,			Precision );
    CHECK_CLOSE			(VS1K_MAX_VRANGE,		range,			Precision );

    VI.ForceV (twopins, VS1K_MIN_VOLTAGE);
    FloatM1D force1 = VI.GetForceV(twopins);
    FloatM1D range1 = VI.GetForceVRange(twopins);
    VIForceTypeM1D	force_type	= VI.GetForceType(allpins);
    CHECK_CLOSE			(VS1K_MIN_VOLTAGE, 		force1,			Precision );
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range1,			Precision );
    CHECK_EQUAL			(VI_FORCE_V, 			force_type );

    // Force V with range
	//	
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE);
    force = VI.GetForceV(allpins);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(VS1K_MAX_VOLTAGE, 		force,			Precision );
    CHECK_CLOSE			(VS1K_MAX_VRANGE, 		range,			Precision );

    VI.ForceV (twopins, VS1K_MIN_VOLTAGE, VS1K_MIN_VOLTAGE);
    force1 = VI.GetForceV(twopins);
    range1 = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(VS1K_MIN_VOLTAGE, 		force1,			Precision );
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range1,			Precision );

    VI.ForceV(twopins, 50);
    force = VI.GetForceV(twopins);
    range = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(50.0, 					force,			Precision );
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range,			Precision );

    VI.ForceV(twopins, 150);
    force = VI.GetForceV(twopins);
    range = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(150.0, 				force,			Precision );
    CHECK_CLOSE			(VS1K_MAX_VRANGE, 		range,			Precision );

    VI.ForceV(twopins, 750);
    force = VI.GetForceV(twopins);
    range = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(750.0, 				force,			Precision );
    CHECK_CLOSE			(VS1K_MAX_VRANGE,		range,			Precision );

    VI.ForceV(twopins,		50,					1000.0);
    force = VI.GetForceV(twopins);
    range = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(50.0, 					force,			Precision );
    CHECK_CLOSE			(VS1K_MAX_VRANGE, 		range,			Precision );

    VI.ForceV(twopins,		50,					1000.0);
    force = VI.GetForceV(twopins);
    range = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(50.0, 					force,			Precision );
    CHECK_CLOSE			(VS1K_MAX_VRANGE,		range,			Precision );

    VI.ForceV(twopins, 0, 100);
    force = VI.GetForceV(twopins);
    range = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(0.0, 					force,			Precision );
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range,			Precision );

    VI.ForceV(twopins, 50, 1000);
    force = VI.GetForceV(twopins);
    range = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(50.0, 					force,			Precision );
    CHECK_CLOSE			(VS1K_MAX_VRANGE,		range,			Precision );

    //    printf("\nerror....\n");
    //    VI.ForceV(twopins, 500, 100);
    //    force = VI.GetForceV(twopins);
    //    CHECK_CLOSE(50.0, force,		Precision );
    //    range = VI.GetForceVRange(allpins);
    //    CHECK_CLOSE(1000.0, range,		Precision );

    // We don't have clamps, but run a simple test to make sure the function works.
    // Note that clamp arguments are ignored.
	//
    VI.Force (allpins, VI_FORCE_V, 60, 100, 12345, 23456);
    force = VI.GetForceV(allpins);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(60.0, 					force, 			Precision );
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range, 			Precision );

	// Single clamp with range:
	//
    VI.Force (allpins, VI_FORCE_V, 200, 1000, 34567);

    force = VI.GetForceV(allpins);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(200.0, 				force, 			Precision );
    CHECK_CLOSE			(VS1K_MAX_VRANGE,		range, 			Precision );

    VI.Force (twopins, 	VI_FORCE_V, 			VS1K_MIN_VOLTAGE, 	VS1K_MIN_VOLTAGE, 	0.0005 * .01, 	-0.0005 * .01);
    force1 = VI.GetForceV(twopins);
    range1 = VI.GetForceVRange(twopins);
    CHECK_CLOSE			(VS1K_MIN_VOLTAGE, 		force1,			Precision );
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range1, 		Precision );

    VI.Force (pin2, 	VI_FORCE_V, 			VS1K_MIN_VOLTAGE, 	VS1K_MIN_VOLTAGE, 	0.0005 * .01, 	-0.0005 * .01);
    force1 = VI.GetForceV(twopins);
    range1 = VI.GetForceVRange(pin2);
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range1, 		Precision );
    CHECK_CLOSE			(VS1K_MIN_VOLTAGE, 		force1,			Precision );


    //------------------------ Test the range selection ------------------------

	// In autorange mode:
	//
    VI.ForceV (allpins, 9.99);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range, 			Precision );

    VI.ForceV (allpins, 999.99);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(VS1K_MAX_VRANGE,		range, 			Precision );

    VI.ForceV (allpins, 99.99);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range, 			Precision );

	// Force V with range mode:
	//
    VI.ForceV (allpins, 0, 99.99);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range, 			Precision );

    VI.ForceV (allpins, 0, 999.99);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(VS1K_MAX_VRANGE,		range, 			Precision );

    VI.ForceV (allpins, 0, 						99.99);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(VS1K_MIN_VRANGE, 		range, 			Precision );

    //-------------------------- Test multisite --------------------------------
	//
	FloatM1D force_set, range_set, range_expect, clamp_min_set, clamp_max_set;
    CHECKER_FILL_M1D (force_set, 	allpins.GetNumPins(), 30, 150);
    CHECKER_FILL_M1D (range_set, 	allpins.GetNumPins(), 100, 1000);
    CHECKER_FILL_M1D (range_expect, allpins.GetNumPins(), 100, 1000);

    VI.ForceV (allpins, force_set);
    force = VI.GetForceV(allpins);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(force,				 	force_set,			Precision);
    CHECK_CLOSE			(range, 				range_expect,		Precision);

	// Change the cache to go around the redundancy check:
	//
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE);

    VI.ForceV (allpins, force_set, range_set);
    force = VI.GetForceV(allpins);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(force, 				force_set,			Precision);
    CHECK_CLOSE			(range, 				range_expect,		Precision);

	// Change the cache to go around the redundancy check:
	//
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE);

    VI.Force (allpins, VI_FORCE_V, force_set, range_set, clamp_max_set, clamp_min_set);
    force = VI.GetForceV(allpins);
    range = VI.GetForceVRange(allpins);
    CHECK_CLOSE			(force, 				force_set,			Precision);
    CHECK_CLOSE			(range, 				range_expect,		Precision);

}


TEST(Measure)
{
    printf ("\nTesting measure APIs...\n");

    PinML pin1	("pin1");
    PinML pin2	("pin2");
    PinML	pin3	("pin3");
    PinML	pin4	("pin4");
    PinML	twopins	("twopins");
    PinML	allpins	("allpins");

	// Invalid measure value:
	//
    FloatM1D invalid_measure;
    VI.SetInvalidMeasureValue(allpins, DBL_MAX);
    invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK_CLOSE( DBL_MAX, 		invalid_measure,			Precision );

    VI.SetInvalidMeasureValue(allpins, -DBL_MAX);
    invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK_CLOSE( -DBL_MAX, 		invalid_measure,			Precision );

	// V Range:
	//
    FloatM1D vmeas_range;
    FloatM1D imeas_range;
    VI.SetMeasureVRange (allpins, 		VS1K_MAX_VOLTAGE);
    vmeas_range = VI.GetMeasureVRange(allpins);
    CHECK_CLOSE( VS1K_MAX_VOLTAGE,		vmeas_range,			Precision );

    VI.SetMeasureVRange (twopins, VS1K_MIN_VOLTAGE);
    vmeas_range = VI.GetMeasureVRange(twopins);
    CHECK_CLOSE( VS1K_MIN_VRANGE,		vmeas_range,			Precision );

    VI.SetMeasureVRange (pin2, VS1K_MIN_VOLTAGE);
    vmeas_range = VI.GetMeasureVRange(pin2);
    CHECK_CLOSE( VS1K_MIN_VRANGE,		vmeas_range,			Precision );

    VI.SetMeasureVRange (allpins, 999.99);
    vmeas_range = VI.GetMeasureVRange(allpins);
    CHECK_CLOSE( VS1K_MAX_VRANGE,		vmeas_range,			Precision );
        
    VI.SetMeasureVRange (allpins, 499.99);
    vmeas_range = VI.GetMeasureVRange(allpins);
    CHECK_CLOSE( 500.0,					vmeas_range,			Precision );

    VI.SetMeasureVRange (allpins, 199.99);
    vmeas_range = VI.GetMeasureVRange(allpins);
    CHECK_CLOSE( 200.0,					vmeas_range,			Precision );
        
    VI.SetMeasureVRange (allpins, 99.99);
    vmeas_range = VI.GetMeasureVRange(allpins);
    CHECK_CLOSE( 100.0,					vmeas_range,			Precision );
        
	// I Range:
	//
    VI.SetMeasureIRange (allpins, 20.0e-6);
    imeas_range = VI.GetMeasureIRange(allpins);
    CHECK_CLOSE( 20.0e-6,				imeas_range,			Precision );

    VI.SetMeasureIRange (allpins, 100.0e-6);
    imeas_range = VI.GetMeasureIRange(allpins);
    CHECK_CLOSE( 200.0e-6,				imeas_range,			Precision );

    VI.SetMeasureIRange (allpins, 19.99e-3);
    imeas_range = VI.GetMeasureIRange(allpins);
    CHECK_CLOSE( 20.0e-3,				imeas_range,			Precision );

    VI.SetMeasureIRange (allpins, 1.99e-3);
    imeas_range = VI.GetMeasureIRange(allpins);
    CHECK_CLOSE( 2.0e-3,				imeas_range,			Precision );

    VI.SetMeasureIRange (allpins, 199.99e-6);
    imeas_range = VI.GetMeasureIRange(allpins);
    CHECK_CLOSE( 200.0e-6,				imeas_range,			Precision );

    VI.SetMeasureIRange (allpins, 20e-6);
    imeas_range = VI.GetMeasureIRange(allpins);
    CHECK_CLOSE( 20.0e-6,				imeas_range,			Precision );

	//	check samples
	//
    VI.SetMeasureSamples (allpins, 		MINIMUM_SAMPLES );
    UnsignedM1D	samples = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( MINIMUM_SAMPLES,		samples );
        
    VI.SetMeasureSamples (allpins, 		MAXIMUM_SAMPLES );
    			samples = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( MAXIMUM_SAMPLES,		samples );
        
	// check filter
	//
    VIFilterTypeM1D	filter_type;
    FloatM1D		filter_freq;
   	VI.SetMeasureFilter (allpins, 		VI_FILTER_LOW_PASS, 	10 kHz);
    filter_type = VI.GetMeasureFilterType(allpins);
    filter_freq = VI.GetMeasureFilterFrequency(allpins);
    CHECK_EQUAL( VI_FILTER_LOW_PASS,	filter_type );
    CHECK_CLOSE( 100.0e3,				filter_freq,		Precision );
   
   	VI.SetMeasureFilter (allpins, VI_FILTER_BYPASS, 10 kHz);
    filter_type = VI.GetMeasureFilterType(allpins);
    filter_freq = VI.GetMeasureFilterFrequency(allpins);
    CHECK_EQUAL( VI_FILTER_BYPASS, 		filter_type );
    CHECK_CLOSE( 100.0e3,				filter_freq,		Precision );

   	VI.SetMeasureFilter (allpins, 		VI_FILTER_LOW_PASS, 		10 kHz);
    filter_type = VI.GetMeasureFilterType(allpins);
    filter_freq = VI.GetMeasureFilterFrequency(allpins);
    CHECK_EQUAL( VI_FILTER_LOW_PASS,	filter_type );
    CHECK_CLOSE( 100.0e3,				filter_freq,		Precision );

	//	check what the delay is set to, try to change it and check to see 
	//	that it has not move. User can not change the measure delay. Internal
	//	adjustment only.
	//
	FloatM1D	measureDelay = VI.GetMeasureDelay( allpins );
    //	VI.SetMeasureDelay	 		(allpins,	100.0 msec );
	CHECK_CLOSE ( measureDelay,			VI.GetMeasureDelay( allpins ),		Precision );

	//	check forms of StartMeasure
	//
    VIMeasureTypeM1D 	meas_type;
    VIMeasureModeM1D 	meas_mode;
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range	 = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_V, 				meas_type );
    CHECK_EQUAL( 32,						samples );
    CHECK_CLOSE( VS1K_MAX_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VS1K_MIN_VRANGE, 240, 23 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range  = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_SAMPLES, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_V, 				meas_type );
    CHECK_EQUAL( 240,						samples );
    CHECK_CLOSE( VS1K_MIN_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, VS1K_MAX_IRANGE, 64, 100 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	imeas_range  = VI.GetMeasureIRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_I, 				meas_type );
    CHECK_EQUAL( 64,						samples );
    CHECK_CLOSE( VS1K_MAX_IRANGE,			imeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_SAMPLES, VS1K_MIN_IRANGE, 16, 123 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range  = VI.GetMeasureIRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_SAMPLES, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_I, 				meas_type );
    CHECK_EQUAL( 16,						samples );
    CHECK_CLOSE( VS1K_MIN_IRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );

    VI.StartMeasure (allpins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range  = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_V_I, 			meas_type );
    CHECK_EQUAL( 32,						samples );
    CHECK_CLOSE( VS1K_MAX_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );
    VI.ConnectMS(allpins, VI_CONNECT_MS_HS);
    VI.StartMeasure (allpins, VI_MEASURE_THEVENIN, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range  = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_THEVENIN,		meas_type );
    CHECK_EQUAL( 32,						samples );
    CHECK_CLOSE( VS1K_MAX_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );
    VI.DisconnectMS(allpins);

	PinML	refPin;
    VI.StartMeasureDiff (allpins, pin1, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
    refPin		 = VI.GetMeasureRefPins ();
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range  = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( pin1, 						refPin );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_VDIFF, 			meas_type );
    CHECK_EQUAL( 32,						samples );
    CHECK_CLOSE( VS1K_MAX_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );

    VI.StartMeasure (allpins, VI_MEASURE_MS_HS, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range  = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_MS_HS, 			meas_type );
    CHECK_EQUAL( 32,						samples );
    CHECK_CLOSE( VS1K_MAX_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );

    VI.StartMeasure (allpins, VI_MEASURE_MS_LS, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range	 = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_MS_LS,			meas_type );
    CHECK_EQUAL( 32,						samples );
    CHECK_CLOSE( VS1K_MAX_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );

    VI.StartMeasure (allpins, VI_MEASURE_MS_DIFF, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range  = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_MS_DIFF, 		meas_type );
    CHECK_EQUAL( 32,						samples );
    CHECK_CLOSE( VS1K_MAX_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );

    VI.StartMeasure (allpins, VI_MEASURE_GROUND, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
    meas_type	 = VI.GetMeasureType (allpins);
    meas_mode	 = VI.GetMeasureMode (allpins);
	vmeas_range  = VI.GetMeasureVRange(allpins);
	measureDelay = VI.GetMeasureDelay( allpins );
    samples		 = VI.GetMeasureSamples(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_GROUND, 		meas_type );
    CHECK_EQUAL( 32,						samples );
    CHECK_CLOSE( VS1K_MAX_VRANGE,			vmeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );


    BoolM1D startState	( allpins.GetNumPins(), true );
    BoolM1D started		( allpins.GetNumPins() );
	VIPropMan->GetProperty( VI_PR_MEASURE_STARTED, allpins, started );
    CHECK_EQUAL( startState, 					started );

	//	initialize measure
	//
	VI.InitializeMeasure( allpins );

    meas_type	 	= VI.GetMeasureType (allpins);
    meas_mode	 	= VI.GetMeasureMode (allpins);
	vmeas_range 	= VI.GetMeasureVRange(allpins);
	imeas_range 	= VI.GetMeasureIRange(allpins);
	measureDelay 	= VI.GetMeasureDelay( allpins );
    samples		 	= VI.GetMeasureSamples(allpins);
    invalid_measure = VI.GetInvalidMeasureValue(allpins);
	filter_type 	= VI.GetMeasureFilterType(allpins);
    filter_freq 	= VI.GetMeasureFilterFrequency(allpins);
    CHECK_EQUAL( VI_MEASURE_AVERAGE, 		meas_mode );
    CHECK_EQUAL( VI_MEASURE_V, 				meas_type );
    CHECK_EQUAL( 128,						samples );
    CHECK_EQUAL( VI_FILTER_BYPASS, 			filter_type );
    CHECK_CLOSE( 100.0e3,					filter_freq,			Precision );
    CHECK_CLOSE( VS1K_INIT_MVRANGE,			vmeas_range,			Precision );
    CHECK_CLOSE( VS1K_INIT_MIRANGE,			imeas_range,			Precision );
	CHECK_CLOSE( 4.98e-6,			VI.GetMeasureDelay( allpins ),	Precision );
    CHECK_CLOSE( UTL_FAIL_VALUE, 			invalid_measure,		Precision );

	startState = false;
	VIPropMan->GetProperty( VI_PR_MEASURE_STARTED, allpins, started );
    CHECK_EQUAL( startState, 					started );

	startState.SetValue( 0, true );
	startState.SetValue( 2, true );
    VI.StartMeasure ( pin1+pin3, VI_MEASURE_V, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
	VIPropMan->GetProperty( VI_PR_MEASURE_STARTED, allpins, started );
    CHECK_EQUAL( startState, 					started );

	startState = true;
    VI.StartMeasure ( pin2+pin4, VI_MEASURE_V, VI_MEASURE_AVERAGE, VS1K_MAX_VRANGE, 32, 10 usec);
	VIPropMan->GetProperty( VI_PR_MEASURE_STARTED, allpins, started );
    CHECK_EQUAL( startState, 					started );

	startState.SetValue( 2, false );
	VI.ClearMeasurements( pin3 );
	VIPropMan->GetProperty( VI_PR_MEASURE_STARTED, allpins, started );
    CHECK_EQUAL( startState, 					started );

	startState.SetValue( 0, false );
	startState.SetValue( 3, false );
	VI.ClearMeasurements( pin1+pin4 );
	VIPropMan->GetProperty( VI_PR_MEASURE_STARTED, allpins, started );
    CHECK_EQUAL( startState, 					started );

	startState = false;
	VI.ClearMeasurements( allpins );
	VIPropMan->GetProperty( VI_PR_MEASURE_STARTED, allpins, started );
    CHECK_EQUAL( startState, 					started );

}


TEST(Compensation)
{
    printf ("\nTesting compensation APIs...\n");

    PinML allpins	("allpins");
    VICompensationTypeM1D 	comp_type;

 	VI.SetBandwidthV (allpins, 		VI_COMP_MIN_RISE_TIME, 			DBL_MAX);
    comp_type 	= VI.GetCompensationVType (allpins);
    CHECK_EQUAL( VI_COMP_MIN_RISE_TIME,			comp_type );

 	VI.SetBandwidthV (allpins, 		VI_COMP_MIN_SETTLING_TIME, 		DBL_MAX);
    comp_type 	= VI.GetCompensationVType (allpins);
    CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT,		comp_type );

 	VI.SetBandwidthV (allpins, 		VI_COMP_MIN_OVERSHOOT, 			DBL_MAX);
    comp_type 	= VI.GetCompensationVType (allpins);
    CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT,		comp_type );

    VICompensationTypeM1D comp_type_set;
    CHECKER_FILL_M1D (comp_type_set, allpins.GetNumPins(),	VI_COMP_MIN_OVERSHOOT,	VI_COMP_MIN_SETTLING_TIME);

 	VI.SetBandwidthV (allpins, comp_type_set, FloatM1D(allpins.GetNumPins(), DBL_MAX));
    comp_type = VI.GetCompensationVType (allpins);
    CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT, 	comp_type );

 	VI.SetDefaultBandwidth (allpins);
	comp_type = VI.GetCompensationVType (allpins);
    CHECK_EQUAL( VI_COMP_MIN_OVERSHOOT, comp_type );

	//	test the various bandwidths
	//
    FloatM1D	bandwidth;
    VI.SetBandwidth	(allpins, 	900.0);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 800.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	1600.0);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 1600.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	300.0);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 200.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	200.0);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 200.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	500.0);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 400.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	800.0);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 800.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	400.0);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 400.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	200.01);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 200.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	800.01);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 800.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	399.99);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 200.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	799.99);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 400.0, 				bandwidth,			Precision );

    VI.SetBandwidth	(allpins, 	400.01);
    bandwidth	= VI.GetBandwidth(allpins);
    CHECK_CLOSE( 400.0, 				bandwidth,			Precision );

}

TEST(Miscellaneous)
{
    printf ("\nTesting miscellaneous APIs...\n");

    PinML twopins 	("twopins");
    PinML allpins	("allpins");

	// Timeout:
	//
    FloatS	timeout;
    VI.SetTimeout (2 sec);
    timeout = VI.GetTimeout();
    CHECK_CLOSE(  2.0,				timeout,		Precision );

    VI.SetTimeout (45 sec);
    timeout = VI.GetTimeout();
    CHECK_CLOSE(  45.0,				timeout,		Precision );

	// Charge:
	//
    BoolM1D charge_timeout = VI.WaitForCharge (allpins);
    CHECK_EQUAL( false,				charge_timeout );

	//	ReadDutyCycle
	//
    FloatM1D credit = VI.ReadDutyCycleCredit (allpins);
    CHECK_CLOSE( 1.0, 				credit,			Precision );

	//	Wait
	//
    BoolM1D	wait( allpins.GetNumPins(), true );
    wait = VI.Wait (allpins);
    CHECK_EQUAL( false, 			wait );

    // Accuracy:
	//
    VIAccuracyM1D accuracy;
    VI.SetAccuracy (allpins, 		VI_ACCURACY_HIGH);
    accuracy = VI.GetAccuracy (allpins);
    CHECK_EQUAL( VI_ACCURACY_HIGH,	accuracy );

	// Alarms:
    //
	IntM1D alarms = VI.ReadAlarms(allpins);
	CHECK_EQUAL(  VI_ALARM_NONE,	alarms );

    FloatM1D thresh;
    VI.SetChargeWaitThreshold(allpins, 0.75);
    thresh = VI.GetChargeWaitThreshold(allpins);
    CHECK_CLOSE( 0.75,				thresh, 		Precision );

    VI.SetChargeWaitThreshold(allpins, 	0.10);
    thresh = VI.GetChargeWaitThreshold(allpins);
    CHECK_CLOSE( 0.10,				thresh, 		Precision );

}


TEST(Constraints)
{
    printf ("\nTesting constraints...\n");

    PinML twopins 	("pin1");
    PinML pin2	("pin1");
    PinML allpins	("twopins");

    FloatS1D 	cmin;
	FloatS1D	cmax;
	FloatS1D	cmin1;
	FloatS1D	cmax1;
    UnsignedS1D ucmin;
	UnsignedS1D	ucmax;
    
	VI.GetConstraints( pin2, VI_CONSTR_VFORCE,					cmax,	cmin );
	CHECK_CLOSE(			VS1K_MIN_VOLTAGE,		cmin,		Precision );
	CHECK_CLOSE(			VS1K_MAX_VOLTAGE,		cmax,		Precision );

	VI.GetConstraints( pin2, VI_CONSTR_VMEASURE,				cmax,	cmin );
	CHECK_CLOSE(			VS1K_MIN_VOLTAGE,		cmin,		Precision );
	CHECK_CLOSE(			VS1K_MAX_VRANGE,		cmax,		Precision );

	VI.GetConstraints( pin2, VI_CONSTR_IMEASURE,				cmax,	cmin );
	CHECK_CLOSE(			VS1K_MIN_IRANGE,		cmin,		Precision );
	CHECK_CLOSE(			VS1K_MAX_IRANGE,		cmax,		Precision );

	VI.GetConstraints( pin2, VI_CONSTR_MEASURE_SAMPLES,			ucmax,	ucmin );
	CHECK_CLOSE(			MINIMUM_SAMPLES,		ucmin,		Precision );
	CHECK_CLOSE(			MAXIMUM_SAMPLES,		ucmax,		Precision );

	VI.GetConstraints( pin2, VI_CONSTR_MEASURE_DELAY,			cmax,	cmin );
	CHECK_CLOSE(			VS1K_MV_SAMPLE_DELAY,	cmin,		Precision );
	CHECK_CLOSE(			VS1K_MI_SAMPLE_DELAY,	cmax,		Precision );

	VI.GetConstraints( pin2, VI_CONSTR_CLOAD,					cmax,		cmin );
	CHECK_CLOSE(			0.0,					cmin,		Precision );
	CHECK_CLOSE(			DBL_MAX,				cmax,		Precision );

	VI.GetConstraints( pin2, VI_CONSTR_CONFIG_V,				cmax,	cmin );
	CHECK_CLOSE(			VS1K_MIN_VOLTAGE,		cmin,		Precision );
	CHECK_CLOSE(			VS1K_MAX_VOLTAGE,		cmax,		Precision );

    VI.GetConstraints( pin2, VI_CONSTR_CHARGE_WAIT_THRESHOLD,	cmax,	cmin );
	CHECK_CLOSE(			0.0,					cmin,		Precision );
	CHECK_CLOSE(			1.0,					cmax,		Precision );

    VI.GetConstraints( pin2, VI_CONSTR_BANDWIDTH_FREQUENCY,		cmax,	cmin );
	CHECK_CLOSE(			MIN_BANDWIDTH,			cmin,		Precision );
	CHECK_CLOSE(			MAX_BANDWIDTH,			cmax,		Precision );

}    


TEST(Delays)
{
    printf ("\nTesting settling delays...\n");

    PinML twopins 	("pin1");
    PinML pin2	("pin1");
    PinML allpins	("twopins");
    UTL_DELAY_MANAGER* delay_man = UTL_DELAY_MANAGER::GetDelayManager();

    VI.Disconnect (allpins);

	// Connect:
	//
    VI.Connect (twopins, VI_TO_DUT, VI_MODE_LOCAL);
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Connect (twopins, VI_TO_DUT, VI_MODE_REMOTE);
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Disconnect (twopins);
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec);

    VI.Connect (pin2, VI_TO_DUT, VI_MODE_LOCAL);
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Connect (pin2, VI_TO_DUT, VI_MODE_REMOTE);
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Disconnect (pin2);
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec);
    
    // Gate on:
	VI.SetBandwidthV (allpins, VI_COMP_MIN_SETTLING_TIME, 0);    
    VI.SetMeasureIRange(allpins, 50 uA);
    VI.ForceV (twopins, 5 V);						  // won't post
    VI.Connect (twopins, VI_TO_DUT, VI_MODE_LOCAL);  // post a connect delay
    VI.Gate (twopins, VI_GATE_ON);					  // post ForceV delay
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    VI.Disconnect (twopins);						  // post disconnect delay
    VI.Gate (twopins, VI_GATE_OFF_LOZ);				  // post ForceV delay
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay

    VI.ForceV (pin2, 5 V);						  // won't post
    VI.Connect (pin2, VI_TO_DUT, VI_MODE_LOCAL);  // post a connect delay
    VI.Gate (pin2, VI_GATE_ON);					  // post ForceV delay
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    VI.Disconnect (pin2);						  // post disconnect delay
    VI.Gate (pin2, VI_GATE_OFF_LOZ);				  // post ForceV delay
	CHECK_CLOSE( 10 msec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    
	//	spr 146960 for the 20 uA case submitted
	//
    struct test_data
    {
    	double	vforce;
		double	irange;
		double	texp;
        VICompensationTypeS comp;
    } vs1k_test_data[] =
    {
#define	SPR146960_NOT_FIXED
#ifdef	SPR146960_NOT_FIXED
    	{9, 	 20.0e-6,	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
#else
    	{9, 	 20.0 uA,	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
#endif
    	{9, 	500.0 uA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	  5.0 mA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	 20.0 mA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},

#ifdef	SPR146960_NOT_FIXED
    	{16, 	 20.0e-6,	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
#else
    	{16, 	 20.0 uA,	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
#endif
    	{16, 	500.0 uA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	  5.0 mA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	 20.0 mA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},

#ifdef	SPR146960_NOT_FIXED
    	{9, 	 20.0e-6,	10 msec, 	VI_COMP_MIN_OVERSHOOT},
#else
    	{9, 	 20.0 uA,	10 msec, 	VI_COMP_MIN_OVERSHOOT},
#endif
    	{9, 	500.0 uA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	  5.0 mA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	 20.0 mA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},

#ifdef	SPR146960_NOT_FIXED
    	{16, 	 20.0e-6,	10 msec, 	VI_COMP_MIN_OVERSHOOT},
#else
    	{16, 	 20.0 uA,	10 msec, 	VI_COMP_MIN_OVERSHOOT},
#endif
    	{16, 	500.0 uA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	  5.0 mA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	 20.0 mA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},

        {9999}
    };
    
	// VS1K ForceV
    VI.Gate(twopins, VI_GATE_ON);					
	for (int i = 0; vs1k_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (twopins, vs1k_test_data[i].comp, 0);    
    	VI.ForceV (twopins, 0 V);
    	VI.SetMeasureIRange (twopins, vs1k_test_data[i].irange);
    	VI.ForceV (twopins, vs1k_test_data[i].vforce);						  
		CHECK_CLOSE(vs1k_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
    
	// VS1K ForceV with clamps
	for (int i = 0; vs1k_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (twopins, vs1k_test_data[i].comp, 0);    
    	VI.Force (twopins, VI_FORCE_V, 0 V, 16 V, 100 mA);
    	VI.SetMeasureIRange (twopins, vs1k_test_data[i].irange);
    	VI.ForceV (twopins, vs1k_test_data[i].vforce);						  
		CHECK_CLOSE(vs1k_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}

	//	spr 146960 for the 20 uA case submitted
	//
    test_data vs1kb_test_data[] =
    {
#ifdef	SPR146960_NOT_FIXED
    	{20, 	 20.0e-6,	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
#else
    	{20, 	 20.0 uA,	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
#endif
    	{20, 	500.0 uA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	  5.0 mA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	 20.0 mA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},

#ifdef	SPR146960_NOT_FIXED
    	{44, 	 20.0e-6,	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
#else
    	{44, 	 20.0 uA,	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
#endif
    	{44, 	500.0 uA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	  5.0 mA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	 20.0 mA, 	10 msec, 	VI_COMP_MIN_SETTLING_TIME},

#ifdef	SPR146960_NOT_FIXED
    	{17, 	 20.0e-6,	10 msec, 	VI_COMP_MIN_OVERSHOOT},
#else
    	{17, 	 20.0 uA,	10 msec, 	VI_COMP_MIN_OVERSHOOT},
#endif
    	{17, 	500.0 uA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	  5.0 mA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	 20.0 mA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},

#ifdef	SPR146960_NOT_FIXED
    	{44, 	 20.0e-6,	10 msec, 	VI_COMP_MIN_OVERSHOOT},
#else
    	{44, 	 20.0 uA,	10 msec, 	VI_COMP_MIN_OVERSHOOT},
#endif
    	{44, 	500.0 uA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	  5.0 mA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	 20.0 mA, 	10 msec, 	VI_COMP_MIN_OVERSHOOT},

        {9999}
	};
    
	// VS1K ForceV
    VI.Gate(pin2, VI_GATE_ON);					
	for (int i = 0; vs1kb_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (pin2, vs1kb_test_data[i].comp, 0);    
    	VI.ForceV (pin2, 0 V);
    	VI.SetMeasureIRange (pin2, vs1kb_test_data[i].irange);
    	VI.ForceV (pin2, vs1kb_test_data[i].vforce);						  
		CHECK_CLOSE(vs1kb_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
    
	// VS1K ForceV with clamps
	for (int i = 0; vs1kb_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (pin2, vs1kb_test_data[i].comp, 0);    
    	VI.Force (pin2, VI_FORCE_V, 0 V, 44 V, 50 mA);
    	VI.SetMeasureIRange (pin2, vs1kb_test_data[i].irange);
    	VI.ForceV (pin2, vs1kb_test_data[i].vforce);						  
		CHECK_CLOSE(vs1kb_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}

#if 0
	printf( "    First pass the pure number\n" );
   	VI.SetMeasureIRange (pin2, 20.0e-6 );
	printf( "    Next pass the number with units\n" );
   	VI.SetMeasureIRange (pin2, 20.0 uA );
	printf( "    Done\n" );
#endif
}



TEST(MeasureBringup)
{
    printf ("\nMeasure Bringup...\n");

    PinML twopins 	("pin1");
    PinML allpins	("twopins");

    // 20M impedance, if I recall correctly
    VI.ForceV			(allpins,	200);
    VI.SetMeasureSamples(allpins, 123);
    VI.SetMeasureIRange (allpins, 	20e-6);
    VI.StartMeasure		(allpins, 	VI_MEASURE_I, 	VI_MEASURE_AVERAGE);
    VI.Wait				(allpins);
    FloatM1D avg;
    VI.ReadMeasureAverage(allpins, avg, 10e-9);
    CHECK_CLOSE( 10.0e-9,			avg,			Precision );

    VI.ForceV			(allpins, 	100);
    VI.StartMeasure		(allpins, 	VI_MEASURE_I, 	VI_MEASURE_AVERAGE, 	20e-6, 	234, 	1);
    VI.Wait				(allpins);
    VI.ReadMeasureAverage(allpins, avg, 5e-9);
    CHECK_CLOSE( 5.0e-9,			avg,			Precision );
}


TEST(ConnectBringup)
{
    printf ("\nConnect Bringup...\n");

    PinML twopins 	("pin1");
    PinML allpins	("twopins");

    // FROG integrate this with other connect test

    // Gate all channels off
    VI.Gate(allpins, VI_GATE_OFF_LOZ);
    VIGateStateM1D gatestate = VI.GetGateState(allpins); 
    CHECK_EQUAL( VI_GATE_OFF_LOZ,		gatestate );

    // Connect, then disconnect
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    VIConnectPathM1D connectpath = VI.GetConnectPath(allpins); 
    VIConnectModeM1D connectmode = VI.GetConnectMode(allpins); 
    CHECK_EQUAL( VI_TO_DUT,				connectpath );
    CHECK_EQUAL( VI_MODE_LOCAL,			connectmode );

    VI.Disconnect(allpins);  //ground guard
    connectpath = VI.GetConnectPath(allpins); 
    CHECK_EQUAL( VI_DISCONNECTED,		connectpath );

    // Connect to Remote, test mapping to Local
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_REMOTE);
    connectpath = VI.GetConnectPath(allpins); 
    connectmode = VI.GetConnectMode(allpins); 
    CHECK_EQUAL( VI_TO_DUT,				connectpath );
    CHECK_EQUAL( VI_MODE_LOCAL,			connectmode );

    VI.Disconnect(allpins);  //ground guard
    connectpath = VI.GetConnectPath(allpins); 
    CHECK_EQUAL( VI_DISCONNECTED,		connectpath );

    // Connect to Through
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_THROUGH);
    connectpath = VI.GetConnectPath(allpins); 
    connectmode = VI.GetConnectMode(allpins); 
    CHECK_EQUAL( VI_TO_DUT,				connectpath );
    CHECK_EQUAL( VI_MODE_THROUGH,		connectmode );

    VI.Disconnect(allpins);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK_EQUAL( VI_DISCONNECTED,		connectpath );

    // Test guard to floating
	//	
    VIGuardModeM1D guardmode;
    VI.SetGuardDisconnectMode(allpins, VI_GUARD_FLOATING);
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connectpath = VI.GetConnectPath(allpins); 
    connectmode = VI.GetConnectMode(allpins); 
    guardmode 	= VI.GetGuardDisconnectMode (allpins); 
    CHECK_EQUAL( VI_TO_DUT,				connectpath );
    CHECK_EQUAL( VI_MODE_LOCAL,			connectmode );
    CHECK_EQUAL( VI_GUARD_FLOATING,		guardmode );

    VI.Disconnect(allpins);
    connectpath = VI.GetConnectPath(allpins); 
    guardmode 	= VI.GetGuardDisconnectMode (allpins); 
    CHECK_EQUAL( VI_DISCONNECTED,		connectpath );
    CHECK_EQUAL( VI_GUARD_FLOATING,		guardmode );

    // Test guard to ground
    VI.SetGuardDisconnectMode(allpins, VI_GUARD_GROUNDED);
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connectpath = VI.GetConnectPath(allpins); 
    connectmode = VI.GetConnectMode(allpins); 
    guardmode 	= VI.GetGuardDisconnectMode (allpins); 
    CHECK_EQUAL( VI_TO_DUT,				connectpath );
    CHECK_EQUAL( VI_MODE_LOCAL,			connectmode );
    CHECK_EQUAL( VI_GUARD_GROUNDED,		guardmode );

    VI.Disconnect(allpins);
    connectpath = VI.GetConnectPath(allpins); 
    guardmode 	= VI.GetGuardDisconnectMode (allpins); 
    CHECK_EQUAL( VI_DISCONNECTED,		connectpath );
    CHECK_EQUAL( VI_GUARD_GROUNDED,		guardmode );

    // Test that disconnecting from alt leaves guard open
	//
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_THROUGH);
    connectpath = VI.GetConnectPath(allpins); 
    connectmode = VI.GetConnectMode(allpins); 
    CHECK_EQUAL( VI_TO_DUT,				connectpath );
    CHECK_EQUAL( VI_MODE_THROUGH,		connectmode );

    VI.Disconnect(allpins);  //guard open
    connectpath = VI.GetConnectPath(allpins); 
    CHECK_EQUAL( VI_DISCONNECTED,		connectpath );

    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connectpath = VI.GetConnectPath(allpins); 
    connectmode = VI.GetConnectMode(allpins); 
    CHECK_EQUAL( VI_TO_DUT,				connectpath );
    CHECK_EQUAL( VI_MODE_LOCAL,			connectmode );

    VI.Disconnect(allpins);  // guard grounded
    connectpath = VI.GetConnectPath(allpins); 
    CHECK_EQUAL( VI_DISCONNECTED,		connectpath );

    // Test switching
    VISwitchModeM1D switchmode = VI.GetSwitchMode(allpins);
    CHECK_EQUAL( VI_SWITCH_AUTO,		switchmode );

    VI.ForceV(allpins, 5.0);
    VI.Gate(allpins, VI_GATE_ON);
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(allpins);

    VI.Gate(allpins, VI_GATE_OFF_LOZ);

}

TEST(Errors)
//void Errors()
{
    printf ("\nTesting errors...\n");
    
    PinML twopins 	("pin1");
    PinML allpins	("twopins");
#if 0
    PinML ovipins	("ovipin");
#endif
    PinML dvmpin	("dvmpin");

    // Config
    VI.SetConfig (twopins, VS1K_MAX_VOLTAGE + Precision, VS1K_MAX_IRANGE, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (twopins, VS1K_MIN_VOLTAGE - Precision, VS1K_MIN_IRANGE, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (allpins, VS1K_MAX_VOLTAGE, VS1K_MAX_IRANGE + Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (allpins, VS1K_MAX_VOLTAGE, VS1K_MIN_IRANGE - Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (allpins, VS1K_MIN_VOLTAGE, VS1K_MIN_IRANGE, (VIConfigModeS)100);

	// Connect:
    //	VI.ConnectMS (allpins);							// not supported
    //	VI.DisconnectMS (allpins);						// not supported
    //	VI.GetMSState (allpins);						// not supported
    VI.SetGateMode (allpins, VI_GATE_NO_AUTO_OFF);	// not supported
    //	VI.GetGateMode (allpins);						// not supported
    VI.SetGateTime (allpins, 0.0);					// not supported
    FloatM1D fv = VI.GetGateTime (allpins);						// not supported
    CHECK(fv == UTL_VOID_VALUE);
    VI.SetSwitchMode (allpins, (VISwitchModeS)100);
    VI.Connect (allpins, VI_LOOPBACK, VI_MODE_LOCAL);
    VI.Connect (allpins, VI_TO_ABUS, VI_MODE_LOCAL);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    //	VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    VI.ConnectDZ (allpins, (VIConnectModeS)100);
    VI.Gate (allpins, VI_GATE_OFF_HIZ);

	// Triggers:
    VI.ConnectMeasureTrigger (allpins, VI_TRIGGER_START, "");
    VI.DisconnectMeasureTrigger (allpins, (VITriggerTypeS)100);

	// Triggers - unsupported:
    VI.ConnectSourceTrigger (allpins, VI_TRIGGER_START, "");
    VI.DisconnectSourceTrigger (allpins, VI_TRIGGER_START);
    ConnectStateM1D csv = VI.GetSourceTriggerConnectState (allpins, VI_TRIGGER_START);
    CHECK(csv == (int)UTL_VOID_VALUE);
    StringS1D sv = VI.GetSourceTriggerSyncRef (allpins, VI_TRIGGER_START);
    CHECK(sv == "");

    // Rails:
    VI.SetRailsV(twopins, VS1K_MAX_VOLTAGE + Precision, VS1K_MIN_VOLTAGE);
    VI.SetRailsV(twopins, -Precision, VS1K_MIN_VOLTAGE);
    VI.SetRailsV(twopins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE - Precision);
    VI.SetRailsV(twopins, VS1K_MAX_VOLTAGE, Precision);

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
    VI.GetBandwidth (allpins); 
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
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE + Precision);
    VI.ForceV (twopins, VS1K_MIN_VOLTAGE - Precision);

	// Force V with range:
    VI.ForceV (allpins, 0, VS1K_MAX_VOLTAGE + Precision);
    VI.ForceV (twopins, 0, VS1K_MIN_VOLTAGE - Precision);
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE + Precision, VS1K_MAX_VOLTAGE);
    VI.ForceV (twopins, VS1K_MIN_VOLTAGE - Precision, VS1K_MIN_VOLTAGE);
    VI.ForceV (twopins, VS1K_MIN_VOLTAGE - Precision, -VS1K_MIN_VOLTAGE);

#if 1

	//	THIS STUFF SEEMS TO BE IGNORED
	//
	// I clamps down to 4% of measure range:
	VI.SetMeasureIRange (allpins, .0005);
    VI.SetClampsI (twopins, VS1K_MAX_IRANGE + Precision, VS1K_MIN_IRANGE);
    VI.SetClampsI (twopins, - Precision, VS1K_MIN_IRANGE);
    VI.SetClampsI (twopins, VS1K_MAX_IRANGE, VS1K_MIN_IRANGE - Precision);
    VI.SetClampsI (twopins, VS1K_MAX_IRANGE, Precision)		;
#endif

	const	double			VS1K_MAX_CURRENT  		= VS1K_MAX_IRANGE;
	const	double			VS1K_MIN_CURRENT  		= VS1K_MIN_IRANGE;
	const	double			VS1K_VCLAMP_SEPARATION  = 0.25;;
	const	unsigned int	VS1K_MAX_SAMPLES  		= MAXIMUM_SAMPLES;

	// Force V with range and clamps:
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE + Precision, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (twopins, VI_FORCE_V, 0, VS1K_MIN_VOLTAGE - Precision, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, VS1K_MAX_VOLTAGE + Precision, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (twopins, VI_FORCE_V, VS1K_MIN_VOLTAGE - Precision, VS1K_MIN_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (twopins, VI_FORCE_V, VS1K_MIN_VOLTAGE - Precision, -VS1K_MIN_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
#if 1

	//	THIS STUFF SEEMS TO BE IGNORED
	//
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT + Precision, VS1K_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	- Precision, VS1K_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT -  Precision);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, Precision);
#endif

	// Force I autorange:
    VI.ForceI (allpins, VS1K_MAX_CURRENT + Precision);
    VI.ForceI (allpins, VS1K_MIN_CURRENT - Precision);

	// Force I with range:
    VI.ForceI (allpins, 0, VS1K_MAX_CURRENT + Precision);
    VI.ForceI (allpins, 0, VS1K_MIN_CURRENT - Precision);
    VI.ForceI (allpins, VS1K_MAX_CURRENT + Precision, VS1K_MAX_CURRENT);
    VI.ForceI (allpins, VS1K_MIN_CURRENT - Precision, VS1K_MIN_CURRENT);
    VI.ForceI (allpins, VS1K_MIN_CURRENT - Precision, VS1K_MAX_CURRENT);

	// V clamps and separation down to 4% of 16V:
    VI.SetClampsV (twopins, VS1K_MAX_VOLTAGE + Precision, VS1K_MIN_VOLTAGE);
    VI.SetClampsV (twopins, VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION - 
    	Precision, VS1K_MIN_VOLTAGE);
    VI.SetClampsV (twopins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE - Precision);
    VI.SetClampsV (twopins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE - 
    	VS1K_VCLAMP_SEPARATION + Precision);

	// Force I with range and clamps:
    VI.Force (allpins, VI_FORCE_I, 0, VS1K_MAX_CURRENT + Precision, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, VS1K_MIN_CURRENT - Precision, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, VS1K_MAX_CURRENT + Precision, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, VS1K_MIN_CURRENT - Precision, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (twopins, VI_FORCE_I, 0, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE + Precision, VS1K_MIN_VOLTAGE);
    VI.Force (twopins, VI_FORCE_I, 0, VS1K_MAX_CURRENT, 
    	VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION - 
    	Precision, VS1K_MIN_VOLTAGE);
    VI.Force (twopins, VI_FORCE_I, 0, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE -  Precision);
    VI.Force (twopins, VI_FORCE_I, 0, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE - 
    	VS1K_VCLAMP_SEPARATION + Precision);

/////////////////////////////////////////////////////////	
/////////////////////////////////////////////////////////	

#if 0
    Sites savedSites = ActiveSites;
    SiteIter siteIter=savedSites.Begin();
    RunTime.SetActiveSites(*siteIter);

	//	test the syscalbus relay
	//	error if trying to close relay and more than 100.0 V is requested
	//
    VI.ForceV (twopins, 101.0 );
    SYS.Connect(twopins, 	SYS_PATH_INSTRUMENT, 	SYS_VI_MODE_LOCAL,
                ovipins, 	SYS_PATH_INSTRUMENT, 	SYS_VI_MODE_LOCAL);
    VI.ForceV (twopins, 0.0 );

	//	error if trying to source more than 100.0 V and syscal relay is closed already
	//
    SYS.Connect(twopins, 	SYS_PATH_INSTRUMENT, 	SYS_VI_MODE_LOCAL,
                ovipins, 	SYS_PATH_INSTRUMENT, 	SYS_VI_MODE_LOCAL);
    VI.ForceV (twopins, 101.0 );
    SYS.Disconnect(twopins, ovipins);

    RunTime.SetActiveSites(savedSites);
#endif

/////////////////////////////////////////////////////////	
/////////////////////////////////////////////////////////	

	// Measure:
    VI.SetMeasureVRange (allpins, VS1K_MAX_VOLTAGE + Precision);
    VI.SetMeasureVRange (twopins, VS1K_MIN_VOLTAGE - Precision);
    VI.SetMeasureIRange (allpins, VS1K_MAX_CURRENT + Precision);
    VI.SetMeasureIRange (allpins, VS1K_MIN_CURRENT - Precision);

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasure (twopins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_VOLTAGE - Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT + Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_CURRENT - Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_CURRENT, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasureDiff (twopins, twopins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_VOLTAGE - Precision, 1, 10 usec);

	// Samples:
	VI.SetMeasureSamples (allpins, 0);    
	VI.SetMeasureSamples (allpins, VS1K_MAX_SAMPLES+1);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES+1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES+1, 10 usec);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES+1, 10 usec);

	// Measure delay:
    //	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM - Precision);    
    //	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MAXIMUM + Precision);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);

	// Measure method:
    VI.SetMeasureMethod((MeasureMethodS)100);
    
}

