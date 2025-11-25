//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRF32LIBGDT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <math.h>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

using namespace std;

// generic DSP driver property manager object pointer
//
extern UTL_PROPERTY_MANAGER *DSPPropertyManager;


#define	TEST_GDT
#ifdef	TEST_GDT
extern void EV_BreakPoint (const char *name);
#else
#define EV_BreakPoint(const char *name)
#endif

#define BREAK

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32IsHB;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
PinML spins;
PinML mpins;
PinML allpins;

// variables
//
BoolM		bm;
BoolM1D		bm1;
FloatM		fm;
FloatM1D	fm1;
StringS		ss;
StringS1D	ss1;
StringM		sm;
StringM1D	sm1;
UnsignedS	us;
UnsignedM	um;
UnsignedM1D	um1;

#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetupGDT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetupGDT)
{
  // display test
  printf("##### Setup for GDT  ##############################################\n");
  SetUnitTestCheckAdvisory(true);

  // check sync table
	BaseSymbol* symb = TR_FindSymbol("MySyncTable");
	CHECK(symb ? ((EVO_SyncReference*)symb)->Execute() : false);
}
#endif 

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST( Pins )
{
	// display test
	//
	printf("\n##### Pins ########################################################\n");

	// create pins
	//
	spins = "rf_src";
	CHECK( spins.Valid() );
	mpins = "rf_msr";
	CHECK( mpins.Valid() );
	allpins = spins + mpins;
	CHECK( allpins.Valid() );
}

#if 0
TEST( Setups )
{
	// display test
	//
	printf("\n##### Setups ########################################################\n");

	//	RF.Initialize();

	// setups
	//
	printf("----- DefineSetup -------------------------------------------------\n");
	RF.DefineSetup( "ssetup",  spins, 	RFSetupModeS(RF_SOURCE_CW));
	RF.DefineSetup( "msetup",  mpins,  	RFSetupModeS(RF_MEASURE));
	RF.DefineSetup( "ssetup2", spins, 	RFSetupModeS(RF_SOURCE_MOD),		RFResourceModeS(RF_GEN_SPLIT));
	RF.DefineSetup( "msetup2", spins,  	RFSetupModeS(RF_MEASURE));
	RF.DefineSetup( "ssetup3", mpins,  	RFSetupModeS(RF_SOURCE_2TONE),		RFResourceModeS(RF_DIG_SAME_BOARD));
	RF.DefineSetup( "ssetup4", spins, 	RFSetupModeS(RF_SOURCE_2TONE_MOD),	RFResourceModeS(RF_GEN_SPLIT));
	RF.DefineSetup( "msetup4", mpins,  	RFSetupModeS(RF_MEASURE));

	printf("----- ResolveSetup ------------------------------------------------\n");
	RF.ResolveSetup( "ssetup");
	RF.ResolveSetup( "msetup");

	printf("----- SelectSetup -------------------------------------------------\n");
	RF.SelectSetup( "ssetup");
	RF.SelectSetup( "msetup");

	printf("----- GetSetupMode ------------------------------------------------\n");
	RFSetupModeS gsms = RF.GetSetupMode(spins);

	printf("----- GetResourceMode ---------------------------------------------\n");
	RFResourceModeS grms = RF.GetResourceMode(spins);

	printf("----- ResolveSetup ------------------------------------------------\n");
	RF.ResolveSetup( "ssetup");
#if 0
	RF.ResolveSetup( "ssetup", "map");
#endif

	printf("----- ResolveSetups ------------------------------------------------\n");
	RF.ResolveSetup( "ssetup2");
	RF.ResolveSetup( "ssetup3");
	RF.ResolveSetup( "ssetup4");

	//	printf("----- SelectSetup -------------------------------------------------\n");
	//	RF.SelectSetup( "ssetup");

	printf("----- GetCurrentSetup ---------------------------------------------\n");
	ss = RF.GetCurrentSetup( RF_SETUP_SRC );
	IntS  id = RF.GetCurrentSetupID( RF_SETUP_SRC );
	printf("   Source Setup      = %s\n", ((string)ss).c_str() );
	printf("   GetCurrentSetupID = %d\n", (int)id );

	ss = RF.GetCurrentSetup( RF_SETUP_MSR );
	id = RF.GetCurrentSetupID( RF_SETUP_MSR );
	printf("   Measure Setup      = %s\n", ((string)ss).c_str() );
	printf("   GetCurrentSetupID = %d\n", (int)id );

	printf("----- GetSetups ---------------------------------------------------\n");
	ss1 = RF.GetSetups();

#if 0
	printf("----- SelectSetup 2 -------------------------------------------------\n");
	RF.SelectSetup( "ssetup2");

#ifdef	BREAK
	EV_BreakPoint( " Setup 'ssetup2' selected " );
#endif
#endif

	printf("----- GetCurrentSetup ---------------------------------------------\n");
	ss = RF.GetCurrentSetup( RF_SETUP_SRC );

	printf("----- SelectSetup 4 -------------------------------------------------\n");
	RF.SelectSetup( "ssetup4");

#ifdef	BREAK
	EV_BreakPoint( " Setup 'ssetup4' selected " );
#endif

	printf("----- GetCurrentSetup ---------------------------------------------\n");
	ss = RF.GetCurrentSetup( RF_SETUP_SRC );

	PinML	AwgPins;
	PinML	DigPins;

	for ( int idx = 0; idx < 1; idx++)
	{
	cout << endl;
	printf("   GetDSPLoopbackPins\n\n" );
	RF.GetDSPLoopbackPins( spins + mpins, RF_MODULATION_I, RF_TONE_1, AwgPins, DigPins );
	cout << "\t #### Tone 1 I : AWG Pins " << AwgPins << endl;
	cout << "\t               :   0 GetChannelName site 1 " << AwgPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   0 GetChannelName site 2 " << AwgPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   0 GetSlotNumber         " << AwgPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   0 GetSlotChannel        " << AwgPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   0 GetResourceInstance   " << AwgPins[ 0 ].GetResourceInstance() << endl;
	cout << "\t               :   1 GetChannelName site 1 " << AwgPins[ 1 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   1 GetChannelName site 2 " << AwgPins[ 1 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   1 GetSlotNumber         " << AwgPins[ 1 ].GetSlotNumber() << endl;
	cout << "\t               :   1 GetSlotChannel        " << AwgPins[ 1 ].GetSlotChannel() << endl;
	cout << "\t               :   1 GetResourceInstance   " << AwgPins[ 1 ].GetResourceInstance() << endl;
	cout << endl;
	cout << "\t               : DIG Pins " << DigPins << endl;
	cout << "\t               :   0 GetChannelName site 1 " << DigPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   0 GetChannelName site 2 " << DigPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   0 GetSlotNumber         " << DigPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   0 GetSlotChannel        " << DigPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   0 GetResourceInstance   " << DigPins[ 0 ].GetResourceInstance() << endl;
	cout << "\t               :   1 GetChannelName site 1 " << DigPins[ 1 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   1 GetChannelName site 2 " << DigPins[ 1 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   1 GetSlotNumber         " << DigPins[ 1 ].GetSlotNumber() << endl;
	cout << "\t               :   1 GetSlotChannel        " << DigPins[ 1 ].GetSlotChannel() << endl;
	cout << "\t               :   1 GetResourceInstance   " << DigPins[ 1 ].GetResourceInstance() << endl;
	cout << endl;

	RF.GetDSPLoopbackPins( spins + mpins, RF_MODULATION_Q, RF_TONE_1, AwgPins, DigPins );
		cout << "\t #### Tone 1 Q : AWG Pins " << AwgPins << endl;
	cout << "\t               :   0 GetChannelName site 1 " << AwgPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   0 GetChannelName site 2 " << AwgPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   0 GetSlotNumber         " << AwgPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   0 GetSlotChannel        " << AwgPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   0 GetResourceInstance   " << AwgPins[ 0 ].GetResourceInstance() << endl;
	cout << "\t               :   1 GetChannelName site 1 " << AwgPins[ 1 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   1 GetChannelName site 2 " << AwgPins[ 1 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   1 GetSlotNumber         " << AwgPins[ 1 ].GetSlotNumber() << endl;
	cout << "\t               :   1 GetSlotChannel        " << AwgPins[ 1 ].GetSlotChannel() << endl;
	cout << "\t               :   1 GetResourceInstance   " << AwgPins[ 1 ].GetResourceInstance() << endl;
	cout << endl;
	cout << "\t               : DIG Pins " << DigPins << endl;
	cout << "\t               :   0 GetChannelName site 1 " << DigPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   0 GetChannelName site 2 " << DigPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   0 GetSlotNumber         " << DigPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   0 GetSlotChannel        " << DigPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   0 GetResourceInstance   " << DigPins[ 0 ].GetResourceInstance() << endl;
	cout << "\t               :   1 GetChannelName site 1 " << DigPins[ 1 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   1 GetChannelName site 2 " << DigPins[ 1 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   1 GetSlotNumber         " << DigPins[ 1 ].GetSlotNumber() << endl;
	cout << "\t               :   1 GetSlotChannel        " << DigPins[ 1 ].GetSlotChannel() << endl;
	cout << "\t               :   1 GetResourceInstance   " << DigPins[ 1 ].GetResourceInstance() << endl;
	cout << endl;

	RF.GetDSPLoopbackPins( spins + mpins, RF_MODULATION_I, RF_TONE_2, AwgPins, DigPins );
		cout << "\t #### Tone 2 I : AWG Pins " << AwgPins << endl;
	cout << "\t               :   0 GetChannelName site 1 " << AwgPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   0 GetChannelName site 2 " << AwgPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   0 GetSlotNumber         " << AwgPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   0 GetSlotChannel        " << AwgPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   0 GetResourceInstance   " << AwgPins[ 0 ].GetResourceInstance() << endl;
	cout << "\t               :   1 GetChannelName site 1 " << AwgPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   1 GetChannelName site 2 " << AwgPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   1 GetSlotNumber         " << AwgPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   1 GetSlotChannel        " << AwgPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   1 GetResourceInstance   " << AwgPins[ 0 ].GetResourceInstance() << endl;
	cout << endl;
	cout << "\t               : DIG Pins " << DigPins << endl;
	cout << "\t               :   0 GetChannelName site 1 " << DigPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   0 GetChannelName site 2 " << DigPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   0 GetSlotNumber         " << DigPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   0 GetSlotChannel        " << DigPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   0 GetResourceInstance   " << DigPins[ 0 ].GetResourceInstance() << endl;
	cout << "\t               :   1 GetChannelName site 1 " << DigPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   1 GetChannelName site 2 " << DigPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   1 GetSlotNumber         " << DigPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   1 GetSlotChannel        " << DigPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   1 GetResourceInstance   " << DigPins[ 0 ].GetResourceInstance() << endl;
	cout << endl;

	RF.GetDSPLoopbackPins( spins + mpins, RF_MODULATION_Q, RF_TONE_2, AwgPins, DigPins );
		cout << "\t #### Tone 2 Q : AWG Pins " << AwgPins << endl;
	cout << "\t               :   0 GetChannelName site 1 " << AwgPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   0 GetChannelName site 2 " << AwgPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   0 GetSlotNumber         " << AwgPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   0 GetSlotChannel        " << AwgPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   0 GetResourceInstance   " << AwgPins[ 0 ].GetResourceInstance() << endl;
	cout << "\t               :   1 GetChannelName site 1 " << AwgPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   1 GetChannelName site 2 " << AwgPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   1 GetSlotNumber         " << AwgPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   1 GetSlotChannel        " << AwgPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   1 GetResourceInstance   " << AwgPins[ 0 ].GetResourceInstance() << endl;
	cout << endl;
	cout << "\t               : DIG Pins " << DigPins << endl;
	cout << "\t               :   0 GetChannelName site 1 " << DigPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   0 GetChannelName site 2 " << DigPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   0 GetSlotNumber         " << DigPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   0 GetSlotChannel        " << DigPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   0 GetResourceInstance   " << DigPins[ 0 ].GetResourceInstance() << endl;
	cout << "\t               :   1 GetChannelName site 1 " << DigPins[ 0 ].GetChannelName( SITE_1 ) << endl;
	cout << "\t               :   1 GetChannelName site 2 " << DigPins[ 0 ].GetChannelName( SITE_2 ) << endl;
	cout << "\t               :   1 GetSlotNumber         " << DigPins[ 0 ].GetSlotNumber() << endl;
	cout << "\t               :   1 GetSlotChannel        " << DigPins[ 0 ].GetSlotChannel() << endl;
	cout << "\t               :   1 GetResourceInstance   " << DigPins[ 0 ].GetResourceInstance() << endl;
		cout << endl;
	}

#if 0
	RF.GetDSPLoopbackPins( spins + mpins, RF_MODULATION_I_Q, RF_TONE_1,    AwgPins, DigPins );
	RF.GetDSPLoopbackPins( spins + mpins, RF_MODULATION_I,   RF_TONE_BOTH, AwgPins, DigPins );
#endif

	printf("----- Delete a Setup -------------------------------------------------\n");
	RF.DeleteSetup( "ssetup");

	printf("----- Delete another Setup -------------------------------------------------\n");
	RF.DeleteSetup( "ssetup3");

#ifdef	BREAK
	EV_BreakPoint( " Setup 'ssetup3' Deleted " );
#endif

#if 0
	// source
	//
	RF.DefineSetup ("ssetup1", allpins, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.ResolveSetup("ssetup1");
	RF.DefineSetup ("ssetup2", allpins, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
	RF.ResolveSetup("ssetup2");
#endif

}
#endif

#if 0
TEST( WaveformsSourceMeasure )
{
	// display test
	//

	RF.Initialize();

	StringS1D	sequences = RF.GetSequences( spins );
	for ( int idx = 0; idx < sequences.GetSize(); idx++ )
	{
		RF.DeleteSequence( sequences[ idx ] );
	}

	printf("\n##### Waveforms ########################################################\n");

	RF.DefineSetup ( "InitSetup", spins,  RFSetupModeS(RF_SOURCE_2TONE_MOD) );
	RF.DefineSetup ( "InitSetup", mpins,  RFSetupModeS(RF_MEASURE));
	RF.ResolveSetup( "InitSetup");
	RF.SelectSetup ( "InitSetup");

#if 0

	RF.DefineWaveform	 	( "Wave1", spins, 100e6,	50e6,   RF_ZERO_ORDER_HOLD, 			RF_MODULATION_I_Q );
	RF.DefineWaveform	 	( "Wave2", spins, 200e6,	60e6,   RF_MINIMUM_INTERPOLATION, 		RF_MODULATION_I_Q );
	RF.DefineSineWaveform	( "Wave3", spins, 57.5e6,	10e6,	0.0, 							RF_MODULATION_I_Q );
	RF.SetWaveformSampleRate( "Wave3", 215.0e6, RF_MODULATION_I, RF_TONE_1 );
	RF.SetWaveformSampleRate( "Wave3", 225.0e6, RF_MODULATION_Q, RF_TONE_1 );
	RF.SetWaveformSampleRate( "Wave3", 235.0e6, RF_MODULATION_I, RF_TONE_2 );
	RF.SetWaveformSampleRate( "Wave3", 245.0e6, RF_MODULATION_Q, RF_TONE_2 );
	RF.DefineComplexWaveform( "Wave4", spins, 105e6,	67e6,   RF_MODULATION_I_Q );
	//RF.SetAWGUpconversion( spins, 1.23e6, 		DSP_Q_NORMAL, 	RF_MODULATION_I_Q );
	RF.DefineComplexWaveform( "Wave5", spins,  85e6,	76e6,   RF_MODULATION_I_Q );
	//RF.SetAWGUpconversion( spins,  2.56e6, 		DSP_Q_INVERTED,	RF_MODULATION_I_Q );

	printf( "\t Wave1 Sample rate I        : " );	RF.GetWaveformSampleRate	 ( "Wave1", RF_MODULATION_I ).Print();
	printf( "\t Wave1 Sample rate Q        : " );	RF.GetWaveformSampleRate	 ( "Wave1", RF_MODULATION_Q ).Print();
	printf( "\t Wave1 filter freq I        : " );	RF.GetWaveformFilterFrequency( "Wave1", RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t Wave1 filter freq Q        : " );	RF.GetWaveformFilterFrequency( "Wave1", RF_MODULATION_Q, RF_TONE_1 ).Print();
	printf( "\t Wave1 loop count I         : " );	RF.GetWaveformLoopCount		 ( "Wave1", RF_MODULATION_I ).Print();
	printf( "\t Wave1 loop count Q         : " );	RF.GetWaveformLoopCount		 ( "Wave1", RF_MODULATION_Q ).Print();
	printf( "\t Wave1 max voltage I        : " );	RF.GetWaveformMaxVoltage	 ( "Wave1", RF_MODULATION_I ).Print();
	printf( "\t Wave1 max voltage Q        : " );	RF.GetWaveformMaxVoltage	 ( "Wave1", RF_MODULATION_Q ).Print();
	printf( "\t Wave1 mod mode tone 1      : " );	RF.GetWaveformModulationMode ( "Wave1", RF_TONE_1 ).Print();
	printf( "\t Wave1 mod mode tone 2      : " );	RF.GetWaveformModulationMode ( "Wave1", RF_TONE_2 ).Print();
	printf( "\n" );

	printf( "\t Wave2 Sample rate I        : " );	RF.GetWaveformSampleRate	 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 Sample rate Q        : " );	RF.GetWaveformSampleRate	 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 filter freq I        : " );	RF.GetWaveformFilterFrequency( "Wave2", RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t Wave2 filter freq Q        : " );	RF.GetWaveformFilterFrequency( "Wave2", RF_MODULATION_Q, RF_TONE_1 ).Print();
	printf( "\t Wave2 loop count I         : " );	RF.GetWaveformLoopCount		 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 loop count Q         : " );	RF.GetWaveformLoopCount		 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 max voltage I        : " );	RF.GetWaveformMaxVoltage	 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 max voltage Q        : " );	RF.GetWaveformMaxVoltage	 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 mod mode tone 1      : " );	RF.GetWaveformModulationMode ( "Wave2", RF_TONE_1 ).Print();
	printf( "\t Wave2 mod mode tone 2      : " );	RF.GetWaveformModulationMode ( "Wave2", RF_TONE_2 ).Print();
	printf( "\n" );

	printf( "\t Wave3 Sample rate I        : " );	RF.GetWaveformSampleRate	 ( "Wave3", RF_MODULATION_I ).Print();
	printf( "\t Wave3 Sample rate Q        : " );	RF.GetWaveformSampleRate	 ( "Wave3", RF_MODULATION_Q ).Print();
	printf( "\t Wave3 filter freq I        : " );	RF.GetWaveformFilterFrequency( "Wave3", RF_MODULATION_I ).Print();
	printf( "\t Wave3 filter freq Q        : " );	RF.GetWaveformFilterFrequency( "Wave3", RF_MODULATION_Q ).Print();
	printf( "\t Wave3 max voltage I        : " );	RF.GetWaveformMaxVoltage	 ( "Wave3", RF_MODULATION_I ).Print();
	printf( "\t Wave3 max voltage Q        : " );	RF.GetWaveformMaxVoltage	 ( "Wave3", RF_MODULATION_Q ).Print();
	printf( "\t Wave3 waveform frequency I : " );	RF.GetWaveformFrequency		 ( "Wave3", RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t Wave3 waveform frequency Q : " );	RF.GetWaveformFrequency		 ( "Wave3", RF_MODULATION_Q, RF_TONE_1 ).Print();
	printf( "\t Wave3 waveform phase I     : " );	RF.GetWaveformPhase			 ( "Wave3", RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t Wave3 waveform phase Q     : " );	RF.GetWaveformPhase			 ( "Wave3", RF_MODULATION_Q, RF_TONE_1 ).Print();
	printf( "\t Wave3 loop count I         : " );	RF.GetWaveformLoopCount		 ( "Wave3", RF_MODULATION_I ).Print();
	printf( "\t Wave3 loop count Q         : " );	RF.GetWaveformLoopCount		 ( "Wave3", RF_MODULATION_Q ).Print();
	printf( "\t Wave3 mod mode tone 1      : " );	RF.GetWaveformModulationMode ( "Wave3", RF_TONE_1 ).Print();
	printf( "\t Wave3 mod mode tone 2      : " );	RF.GetWaveformModulationMode ( "Wave3", RF_TONE_2 ).Print();
	printf( "\n" );

	printf( "\t Wave4 Sample rate I        : " );	RF.GetWaveformSampleRate	 ( "Wave4", RF_MODULATION_I ).Print();
	printf( "\t Wave4 Sample rate Q        : " );	RF.GetWaveformSampleRate	 ( "Wave4", RF_MODULATION_Q ).Print();
	printf( "\t Wave4 filter freq I        : " );	RF.GetWaveformFilterFrequency( "Wave4", RF_MODULATION_I ).Print();
	printf( "\t Wave4 filter freq Q        : " );	RF.GetWaveformFilterFrequency( "Wave4", RF_MODULATION_Q ).Print();
	printf( "\t Wave4 max voltage I        : " );	RF.GetWaveformMaxVoltage	 ( "Wave4", RF_MODULATION_I ).Print();
	printf( "\t Wave4 max voltage Q        : " );	RF.GetWaveformMaxVoltage	 ( "Wave4", RF_MODULATION_Q ).Print();
#if 0
	printf( "\t Wave4 waveform frequency I : " );	RF.GetWaveformFrequency		 ( "Wave4", RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t Wave4 waveform frequency Q : " );	RF.GetWaveformFrequency		 ( "Wave4", RF_MODULATION_Q, RF_TONE_1 ).Print();
	printf( "\t Wave4 waveform phase I     : " );	RF.GetWaveformPhase			 ( "Wave4", RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t Wave4 waveform phase Q     : " );	RF.GetWaveformPhase			 ( "Wave4", RF_MODULATION_Q, RF_TONE_1 ).Print();
#endif
	printf( "\t Wave4 loop count I         : " );	RF.GetWaveformLoopCount		 ( "Wave4", RF_MODULATION_I ).Print();
	printf( "\t Wave4 loop count Q         : " );	RF.GetWaveformLoopCount		 ( "Wave4", RF_MODULATION_Q ).Print();
	printf( "\t Wave4 mod mode tone 1      : " );	RF.GetWaveformModulationMode ( "Wave4", RF_TONE_1 ).Print();
	printf( "\t Wave4 mod mode tone 2      : " );	RF.GetWaveformModulationMode ( "Wave4", RF_TONE_2 ).Print();
	printf( "\n" );

	printf( "\t Wave5 Sample rate I        : " );	RF.GetWaveformSampleRate	 ( "Wave5", RF_MODULATION_I ).Print();
	printf( "\t Wave5 Sample rate Q        : " );	RF.GetWaveformSampleRate	 ( "Wave5", RF_MODULATION_Q ).Print();
	printf( "\t Wave5 filter freq I        : " );	RF.GetWaveformFilterFrequency( "Wave5", RF_MODULATION_I ).Print();
	printf( "\t Wave5 filter freq Q        : " );	RF.GetWaveformFilterFrequency( "Wave5", RF_MODULATION_Q ).Print();
	printf( "\t Wave5 max voltage I        : " );	RF.GetWaveformMaxVoltage	 ( "Wave5", RF_MODULATION_I ).Print();
	printf( "\t Wave5 max voltage Q        : " );	RF.GetWaveformMaxVoltage	 ( "Wave5", RF_MODULATION_Q ).Print();
#if 0
	printf( "\t Wave5 waveform frequency I : " );	RF.GetWaveformFrequency		 ( "Wave5", RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t Wave5 waveform frequency Q : " );	RF.GetWaveformFrequency		 ( "Wave5", RF_MODULATION_Q, RF_TONE_1 ).Print();
	printf( "\t Wave5 waveform phase I     : " );	RF.GetWaveformPhase			 ( "Wave5", RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t Wave5 waveform phase Q     : " );	RF.GetWaveformPhase			 ( "Wave5", RF_MODULATION_Q, RF_TONE_1 ).Print();
#endif
	printf( "\t Wave5 loop count I         : " );	RF.GetWaveformLoopCount		 ( "Wave5", RF_MODULATION_I ).Print();
	printf( "\t Wave5 loop count Q         : " );	RF.GetWaveformLoopCount		 ( "Wave5", RF_MODULATION_Q ).Print();
	printf( "\t Wave5 mod mode tone 1      : " );	RF.GetWaveformModulationMode ( "Wave5", RF_TONE_1 ).Print();
	printf( "\t Wave5 mod mode tone 2      : " );	RF.GetWaveformModulationMode ( "Wave5", RF_TONE_2 ).Print();
	printf( "\n" );

	StringS1D( myWaveforms );

	myWaveforms = RF.GetWaveforms( spins );
	printf( "\t Waveforms : " );	
	myWaveforms.Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( " Waveforms Loaded " );
#endif

#define BREAK
#if 1
	printf("\n##### Sequences ########################################################\n");

	StringS	seq = "MySequence";
	RF.DefineSequence( seq, spins, 100e6, 20e6, RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH) );

	StringS	seq2 = "AnotherSequence";
	RF.DefineSequence( seq2, spins, 100e6, 20e6, RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH) );

	printf("----- AddSequenceWavelet ------------------------------------------\n");
	DSPSequenceSetupStruct dsss;
	dsss.WaveformName	= StringS("Wave1");
	dsss.WaveletName 	= StringS("StartWavelet1-I");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= false;
	dsss.EnableMarkers 	= true;
	dsss.ExtraSamples 	= 64;
	dsss.LoopCount	 	= 128;
	dsss.JumpMode	 	= DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet( seq, dsss, RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_BOTH));
	dsss.WaveletName 	= StringS("StartWavelet1-Q");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= true;
	dsss.EnableMarkers 	= false;
	dsss.ExtraSamples 	= 32;
	dsss.LoopCount	 	= 1024;
	dsss.JumpMode	 	= DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet( seq, dsss, RFModulationModeS(RF_MODULATION_Q), RFToneS(RF_TONE_BOTH));

	dsss.WaveformName	= StringS("Wave2");
	dsss.WaveletName	= StringS("StartWavelet2-I");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= false;
	dsss.EnableMarkers 	= true;
	dsss.ExtraSamples 	= 64;
	dsss.LoopCount	 	= 128;
	dsss.JumpMode	 	= DSP_JUMP_IMMEDIATE;
	RF.AddSequenceWavelet( seq, dsss, RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_BOTH));
	dsss.WaveletName	= StringS("StartWavelet2-Q");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= true;
	dsss.EnableMarkers 	= true;
	dsss.ExtraSamples 	= 48;
	dsss.LoopCount	 	= 100;
	dsss.JumpMode	 	= DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet( seq, dsss, RFModulationModeS(RF_MODULATION_Q), RFToneS(RF_TONE_BOTH));

	dsss.WaveformName	= StringS("Wave3");
	dsss.WaveletName	= StringS("StartWavelet3-I");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= true;
	dsss.EnableMarkers 	= false;
	dsss.ExtraSamples 	= 64;
	dsss.LoopCount	 	= 128;
	dsss.JumpMode	 	= DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet( seq, dsss, RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_BOTH));
	dsss.WaveletName	= StringS("StartWavelet3-Q");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= false;
	dsss.EnableMarkers 	= true;
	dsss.ExtraSamples 	= 64;
	dsss.LoopCount	 	= 128;
	dsss.JumpMode	 	= DSP_JUMP_IMMEDIATE;
	RF.AddSequenceWavelet( seq, dsss, RFModulationModeS(RF_MODULATION_Q), RFToneS(RF_TONE_BOTH));

	dsss.WaveformName	= StringS("Wave3");
	dsss.WaveletName	= StringS("StartWavelet3_I");
	dsss.LoopToWavelet 	= StringS("");
	dsss.EnableMarkers 	= false;
	dsss.NotInPhase 	= true;
	dsss.ExtraSamples 	= 16;
	dsss.LoopCount	 	= 4;
	dsss.JumpMode	 	= DSP_JUMP_IMMEDIATE;
	RF.AddSequenceWavelet( seq2, dsss, RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_BOTH));
	dsss.WaveletName	= StringS("StartWavelet3_Q");
	dsss.LoopToWavelet 	= StringS("");
	dsss.EnableMarkers 	= true;
	dsss.NotInPhase 	= false;
	dsss.ExtraSamples 	= 512;
	dsss.LoopCount	 	= 16;
	dsss.JumpMode	 	= DSP_JUMP_IMMEDIATE;
	RF.AddSequenceWavelet( seq2, dsss, RFModulationModeS(RF_MODULATION_Q), RFToneS(RF_TONE_BOTH));

	dsss.WaveformName	= StringS("Wave1");
	dsss.WaveletName	= StringS("StartWavelet1_I");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= false;
	dsss.EnableMarkers 	= true;
	dsss.ExtraSamples 	= 64;
	dsss.LoopCount	 	= 128;
	dsss.JumpMode	 	= DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet( seq2, dsss, RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_BOTH));
	dsss.WaveletName	= StringS("StartWavelet1_Q");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= false;
	dsss.EnableMarkers 	= true;
	dsss.ExtraSamples 	= 46;
	dsss.LoopCount	 	= 218;
	dsss.JumpMode	 	= DSP_JUMP_IMMEDIATE;
	RF.AddSequenceWavelet( seq2, dsss, RFModulationModeS(RF_MODULATION_Q), RFToneS(RF_TONE_BOTH));

	dsss.WaveformName	= StringS("Wave2");
	dsss.WaveletName	= StringS("StartWavelet2_I");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= true;
	dsss.EnableMarkers 	= false;
	dsss.ExtraSamples 	= 164;
	dsss.LoopCount	 	= 228;
	dsss.JumpMode	 	= DSP_JUMP_IMMEDIATE;
	RF.AddSequenceWavelet( seq2, dsss, RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_BOTH));
	dsss.WaveletName	= StringS("StartWavelet2_Q");
	dsss.LoopToWavelet 	= StringS("");
	dsss.NotInPhase 	= true;
	dsss.EnableMarkers 	= true;
	dsss.ExtraSamples 	= 72;
	dsss.LoopCount	 	= 256;
	dsss.JumpMode	 	= DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet( seq2, dsss, RFModulationModeS(RF_MODULATION_Q), RFToneS(RF_TONE_BOTH));

	printf("----- GetSequenceWaveletCount -------------------------------------\n");
	us = RF.GetSequenceWaveletCount( seq );
	//	cout << "\t ##### seq has " << us << endl;
	us = RF.GetSequenceWaveletCount( seq, RFModulationModeS(RF_MODULATION_I_Q) );
	//	cout << "\t ##### seq has " << us << endl;
	us = RF.GetSequenceWaveletCount( seq, RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1) );
	//	cout << "\t ##### seq has " << us << endl;
	us = RF.GetSequenceWaveletCount( seq, RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH) );
	//	cout << "\t ##### seq has " << us << endl;
	//	cout << endl;
	us = RF.GetSequenceWaveletCount( seq );
	//	cout << "\t ##### seq2 has " << us << endl;
	us = RF.GetSequenceWaveletCount( seq, RFModulationModeS(RF_MODULATION_I_Q) );
	//	cout << "\t ##### seq2 has " << us << endl;
	us = RF.GetSequenceWaveletCount( seq, RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1) );
	//	cout << "\t ##### seq2 has " << us << endl;
	us = RF.GetSequenceWaveletCount( seq, RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH) );
	//	cout << "\t ##### seq2 has " << us << endl;
	//	cout << endl;
	printf("----- GetSequenceWaveletSettings ----------------------------------\n");

	sequences = RF.GetSequences( spins );

//	#define	SHOW_SEQUENCES
#ifdef	SHOW_SEQUENCES
	printf( "\t Sequences : " );	sequences.Print();
	printf( "\n" );
#endif

	int	idx;
	StringSL  seqWfmsList;
	for ( idx = 0 ; idx < sequences.GetSize(); idx++ )
	{
		seqWfmsList.PushBack( sequences[ idx ] );
	}
	for ( idx = 0 ; idx < myWaveforms.GetSize(); idx++ )
	{
		seqWfmsList.PushBack( myWaveforms[ idx ] );
	}
	seqWfmsList.AscendingSort( true );

	StringS1D		seqWfms;
	for ( StringSLIter iList = seqWfmsList.Begin(); ! iList.End(); iList++ )
	{
		seqWfms.Resize( seqWfms.GetSize() + 1 );
		seqWfms[ seqWfms.GetSize() - 1 ] = *iList;
	}

	printf( "\t Sequences + Waveforms : " );	seqWfms.Print();
	printf( "\n" );

	UTL_WAVEFORM_MANAGER *dspWfmMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();

#ifdef	SHOW_SEQUENCES
	for ( int idx = 0; idx < sequences.GetSize(); idx++ )
	{
		printf( "\t #####  Sequence %d : ", idx ); 
		cout << sequences[ idx ] << endl;
		for ( int wave = 0; wave < RF.GetSequenceWaveletCount( sequences[ idx ] ); wave++ )
		{
			dsss = RF.GetSequenceWaveletSettings( sequences[ idx ], wave, RF_MODULATION_I, RF_TONE_1 );
			cout << "\t\tTone 1 Waveform     I " << dsss.WaveformName	<< endl;
			cout << "\t\t       Wavelet      I " << dsss.WaveletName	<< endl;
			cout << "\t\t       Loop Count   I " << dsss.LoopCount		<< endl;
			cout << "\t\t       Extra Count  I " << dsss.LoopCount		<< endl;
			cout << "\t\t       Jump Mode    I " << dsss.JumpMode 		<< endl;
			cout << "\t\t       Enable Jump  I " << dsss.EnableJump		<< endl;
			cout << "\t\t       Not In Phase I " << dsss.NotInPhase		<< endl;
			dsss = RF.GetSequenceWaveletSettings( sequences[ idx ], wave, RF_MODULATION_Q, RF_TONE_1 );
			cout << "\t\tTone 1 Waveform     Q " << dsss.WaveformName	<< endl;
			cout << "\t\t       Wavelet      Q " << dsss.WaveletName	<< endl;
			cout << "\t\t       Loop Count   Q " << dsss.LoopCount		<< endl;
			cout << "\t\t       Extra Count  Q " << dsss.LoopCount		<< endl;
			cout << "\t\t       Jump Mode    Q " << dsss.JumpMode 		<< endl;
			cout << "\t\t       Enable Jump  Q " << dsss.EnableJump		<< endl;
			cout << "\t\t       Not In Phase Q " << dsss.NotInPhase		<< endl;
			dsss = RF.GetSequenceWaveletSettings( sequences[ idx ], wave, RF_MODULATION_I, RF_TONE_2 );
			cout << "\t\tTone 2 Waveform     I " << dsss.WaveformName	<< endl;
			cout << "\t\t       Wavelet      I " << dsss.WaveletName	<< endl;
			cout << "\t\t       Loop Count   I " << dsss.LoopCount		<< endl;
			cout << "\t\t       Extra Count  I " << dsss.LoopCount		<< endl;
			cout << "\t\t       Jump Mode    I " << dsss.JumpMode 		<< endl;
			cout << "\t\t       Enable Jump  I " << dsss.EnableJump		<< endl;
			cout << "\t\t       Not In Phase I " << dsss.NotInPhase		<< endl;
			dsss = RF.GetSequenceWaveletSettings( sequences[ idx ], wave, RF_MODULATION_Q, RF_TONE_2 );
			cout << "\t\tTone 2 Waveform     Q " << dsss.WaveformName	<< endl;
			cout << "\t\t       Wavelet      Q " << dsss.WaveletName	<< endl;
			cout << "\t\t       Loop Count   Q " << dsss.LoopCount		<< endl;
			cout << "\t\t       Extra Count  Q " << dsss.LoopCount		<< endl;
			cout << "\t\t       Jump Mode    Q " << dsss.JumpMode 		<< endl;
			cout << "\t\t       Enable Jump  Q " << dsss.EnableJump		<< endl;
			cout << "\t\t       Not In Phase Q " << dsss.NotInPhase		<< endl;
			cout << endl;
		}
	}
#endif

#ifdef	BREAK
	EV_BreakPoint( " Sequences Defined " );
#endif
#endif

#ifdef	BREAK
	EV_BreakPoint( " Sequences Deleted " );
#endif

	// display test
	//
	printf("\n##### Source ########################################################\n");

	FloatS	setLevel	= -3.14159;
	FloatS	setFreq		= 1.25e9;

	printf("\nSource(level=%f, frequency=%f)\n", (double)setLevel, (double)setFreq );

	RF.DefineSetup("MySetup", spins, RF_SOURCE_CW, RF_GEN_PER_PORT);
	RF.DefineSetup("MySetup", mpins, RF_MEASURE);
	RF.ResolveSetup("MySetup");

	RF.DefineSetup("MySetup2", spins, RF_SOURCE_2TONE, RF_GEN_SPLIT);
	RF.DefineSetup("MySetup2", mpins, RF_MEASURE);
	RF.ResolveSetup("MySetup2");

	RF.DefineSetup("MySetup3", spins, RF_SOURCE_MOD, RF_GEN_PER_PORT);
	RF.DefineSetup("MySetup3", mpins, RF_MEASURE);	
	RF.ResolveSetup("MySetup3");

#if 0
	RF.DefineSetup("MySetup4", spins, RF_SOURCE_2TONE_MOD, RF_GEN_PER_PORT);
	RF.DefineSetup("MySetup4", mpins, RF_MEASURE);	 
	RF.ResolveSetup("MySetup4");
#endif

	RF.DefineSetup("MySetup5", spins, RF_SOURCE_CW, RF_GEN_PER_PORT);
	RF.DefineSetup("MySetup5", mpins, RF_MEASURE);	 
	RF.ResolveSetup("MySetup5");
	
	RF.DefineSetup("MySetup6", spins, RF_SOURCE_NOISE, RF_GEN_PER_PORT);
	RF.DefineSetup("MySetup6", mpins, RF_MEASURE);	 
	RF.ResolveSetup("MySetup6");
	
	RF.DefineSetup("MySetup7", spins, RF_SOURCE_2TONE_CW_MOD, RF_GEN_PER_PORT);
	RF.DefineSetup("MySetup7", mpins, RF_MEASURE);	 
	RF.ResolveSetup("MySetup7");
	
	RF.SelectSetup("InitSetup");

	StringS 	currentSetup = RF.GetCurrentSetup();
	printf( "\t Current setup : " );	
	currentSetup.Print();

	RFSetupModeS	sourceMode	= RF.GetSetupMode( spins );
	printf( "\t Current setup mode spins : " );	
	sourceMode.Print();

	RFSetupModeS	measureMode	= RF.GetSetupMode( mpins );
	printf( "\t Current setup mode mpins : " );	
	measureMode.Print();

#ifdef	BREAK
	EV_BreakPoint( " Added, resolved and selected setups " );
#endif

	RF.SetAWGCommonModeOffset( spins, -0.50, RF_MODULATION_I, RF_TONE_1 );
	RF.SetAWGCommonModeOffset( spins, -0.75, RF_MODULATION_I, RF_TONE_2 );
	printf( "\t %-20s", "CM Offset I : " );	
	RF.GetAWGCommonModeOffset( spins, RF_MODULATION_I, RF_TONE_BOTH ).Print();

	RF.SetAWGCommonModeOffset( spins, -0.25, RF_MODULATION_Q, RF_TONE_1 );
	RF.SetAWGCommonModeOffset( spins,  0.15, RF_MODULATION_Q, RF_TONE_2 );
	printf( "\t %-20s", "CM Offset Q : " );	
	RF.GetAWGCommonModeOffset( spins, RF_MODULATION_Q, RF_TONE_BOTH ).Print();

	RF.SetAWGGain( spins, 0.983, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1 );
	RF.SetAWGGain( spins, 0.950, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_2 );
	printf( "\t %-20s", "Analog Gain I : " );	
	RF.GetAWGGain( spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_BOTH ).Print();

	RF.SetAWGGain( spins, 0.975, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1 );
	RF.SetAWGGain( spins, 0.973, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_2 );
	printf( "\t %-20s", "Analog Gain Q : " );	
	RF.GetAWGGain( spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_BOTH ).Print();

	RF.SetAWGGain( spins, 0.957, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1 );
	RF.SetAWGGain( spins, 0.995, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_2 );
	printf( "\t %-20s", "Pattern Gain I : " );	
	RF.GetAWGGain( spins, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_BOTH ).Print();

	RF.SetAWGGain( spins, 0.905, DSP_DIGITAL_GAIN, RF_MODULATION_Q, RF_TONE_1 );
	RF.SetAWGGain( spins, 0.935, DSP_DIGITAL_GAIN, RF_MODULATION_Q, RF_TONE_2 );
	printf( "\t %-20s", "Pattern Gain Q : " );	
	RF.GetAWGGain( spins, DSP_DIGITAL_GAIN, RF_MODULATION_Q, RF_TONE_BOTH ).Print();

#ifdef	BREAK
	EV_BreakPoint( " AWG Settings " );
#endif

	FloatM1D	levels( 2 );
	FloatM1D	freqs ( 2 );

	levels.SetValue( 0, -2.0 );
	levels.SetValue( 1, -4.5 );
	freqs .SetValue( 0, 1.23e9 );
	freqs .SetValue( 1, 3.14159e9 );
	printf( "\t %-20s", "Levels : " );	levels.Print();
	printf( "\t %-20s", "Freqs : " );		freqs .Print();

	RF.SetSource(spins, levels[ 0 ], freqs[ 0 ], levels[ 1 ], freqs[ 1 ] );

	FloatM1D  volts;
	FloatM1D  freq;
	volts	= RF.GetSourceLevel		( spins, RF_TONE_1 );
	freq	= RF.GetSourceFrequency ( spins, RF_TONE_1 );
	printf( "\t %-20s", "Levels tone1 : " );	volts.Print();
	printf( "\t %-20s", "Freq tone1 : " );	freq.Print();

	volts	= RF.GetSourceLevel		( spins, RF_TONE_2 );
	freq	= RF.GetSourceFrequency ( spins, RF_TONE_2 );
	printf( "\t %-20s", "Levels tone2 : " );	volts.Print();
	printf( "\t %-20s", "Freq tone2 : " );	freq.Print();

	//	printf( "\t Sampling mode I      : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_I ).Print();
	//	printf( "\t Sampling mode Q      : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_Q ).Print();

	printf( "\n" );

	IntS		numSteps( 128 );
	FloatM1D	IData( numSteps );
	FloatM1D	QData( numSteps );

	const	double	stepSize( 2 * M_PI / numSteps );
	for ( int idx = 0; idx < numSteps; idx++ )
	{
		IData.SetValue( idx,  (FloatM)( 1.0 * UTL_MATH::Sin( (FloatS)(stepSize * idx) ) ) );
		QData.SetValue( idx,  (FloatM)( 1.0 * sin( (FloatS)(stepSize * idx + M_PI / 2) ) ) );
	}

	RF.LoadWaveform  ( "Wave1", IData, QData, RF_TONE_BOTH );

#ifdef	BREAK
	EV_BreakPoint( " Selected Wave1 Waveform - 100 MHz " );
#endif

	RF.SetWaveformSampleRate( "Wave1", 50.0e6, RF_MODULATION_I, RF_TONE_1 );
	RF.SetWaveformSampleRate( "Wave1", 50.0e6, RF_MODULATION_Q, RF_TONE_1 );

	RF.LoadWaveform  ( "Wave1", IData, QData, RF_TONE_BOTH );

#ifdef	BREAK
	EV_BreakPoint( " Selected Wave1 Waveform - 50 MHz " );
#endif

	RF.SetWaveformSampleRate( "Wave1", 1.50e6, RF_MODULATION_I, RF_TONE_1 );
	RF.SetWaveformSampleRate( "Wave1", 1.50e6, RF_MODULATION_Q, RF_TONE_1 );

	RF.LoadWaveform  ( "Wave1", IData, QData, RF_TONE_BOTH );

#ifdef	BREAK
	EV_BreakPoint( " Selected Wave1 Waveform - 1.5 MHz " );
#endif

	RF.SetWaveformSampleRate( "Wave1", 200.0e3, RF_MODULATION_I, RF_TONE_1 );
	RF.SetWaveformSampleRate( "Wave1", 200.0e3, RF_MODULATION_Q, RF_TONE_1 );

	RF.LoadWaveform  ( "Wave1", IData, QData, RF_TONE_BOTH );


	RF.SelectWaveform( "Wave1", spins, RF_MODULATION_I_Q );
	RF.Prepare();

	printf( "\t Wave1 Sample rate I        : " );	RF.GetWaveformSampleRate	 ( "Wave1", RF_MODULATION_I ).Print();
	printf( "\t Wave1 Sample rate Q        : " );	RF.GetWaveformSampleRate	 ( "Wave1", RF_MODULATION_Q ).Print();
	printf( "\t Wave1 filter freq I        : " );	RF.GetWaveformFilterFrequency( "Wave1", RF_MODULATION_I ).Print();
	printf( "\t Wave1 filter freq Q        : " );	RF.GetWaveformFilterFrequency( "Wave1", RF_MODULATION_Q ).Print();
	printf( "\t Wave1 max voltage I        : " );	RF.GetWaveformMaxVoltage	 ( "Wave1", RF_MODULATION_I ).Print();
	printf( "\t Wave1 max voltage Q        : " );	RF.GetWaveformMaxVoltage	 ( "Wave1", RF_MODULATION_Q ).Print();
	printf( "\t Wave1 loop count  I        : " );	RF.GetWaveformLoopCount		 ( "Wave1", RF_MODULATION_I ).Print();
	printf( "\t Wave1 loop count  Q        : " );	RF.GetWaveformLoopCount		 ( "Wave1", RF_MODULATION_Q ).Print();
	printf( "\t Wave1 mod mode tone 1      : " );	RF.GetWaveformModulationMode ( "Wave1", RF_TONE_1 ).Print();
	printf( "\t Wave1 mod mode tone 2      : " );	RF.GetWaveformModulationMode ( "Wave1", RF_TONE_2 ).Print();
	//	printf( "\t Sampling mode I      : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_I ).Print();
	//	printf( "\t Sampling mode Q      : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_Q ).Print();

	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( " Selected Wave1 Waveform - 200 kHz " );
#endif

	FloatM1D	MyData( 128 );

	cout <<  "\t  Setup Mode for pins " << spins << " : " << RF.GetSetupMode( spins ) << endl;
	RF.LoadWaveform  ( "Wave2", MyData, MyData, RF_TONE_BOTH );
	RF.SelectWaveform( "Wave2", spins, RF_MODULATION_I_Q );
	RF.Prepare();

	printf( "\t Wave2 Sample rate I        : " );	RF.GetWaveformSampleRate	 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 Sample rate Q        : " );	RF.GetWaveformSampleRate	 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 filter freq I        : " );	RF.GetWaveformFilterFrequency( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 filter freq Q        : " );	RF.GetWaveformFilterFrequency( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 max voltage I        : " );	RF.GetWaveformMaxVoltage	 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 max voltage Q        : " );	RF.GetWaveformMaxVoltage	 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 loop count  I        : " );	RF.GetWaveformLoopCount		 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 loop count  Q        : " );	RF.GetWaveformLoopCount		 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 mod mode tone 1      : " );	RF.GetWaveformModulationMode ( "Wave2", RF_TONE_1 ).Print();
	printf( "\t Wave2 mod mode tone 2      : " );	RF.GetWaveformModulationMode ( "Wave2", RF_TONE_2 ).Print();
	//	printf( "\t Sampling mode I      : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_I ).Print();
	//	printf( "\t Sampling mode Q      : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_Q ).Print();

	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( " Selected Wave2 Waveform " );
#endif

	RF.SetWaveformSampleRate( 		"Wave2", 223e6, RF_MODULATION_I, RF_TONE_1 );
	RF.SetWaveformSampleRate( 		"Wave2", 225e6, RF_MODULATION_Q, RF_TONE_1 );
	RF.SetWaveformFilterFrequency( 	"Wave2", 63.5e6, RF_MODULATION_I, RF_TONE_1 );
	RF.SetWaveformFilterFrequency( 	"Wave2", 67.3e6, RF_MODULATION_Q, RF_TONE_1 );
	RF.SetWaveformLoopCount( 		"Wave2", 100, RF_MODULATION_I, RF_TONE_1 );
	RF.SetWaveformLoopCount( 		"Wave2", 110, RF_MODULATION_Q, RF_TONE_1 );

	printf( "\t Wave2 Sample rate I        : " );	RF.GetWaveformSampleRate	 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 Sample rate Q        : " );	RF.GetWaveformSampleRate	 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 filter freq I        : " );	RF.GetWaveformFilterFrequency( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 filter freq Q        : " );	RF.GetWaveformFilterFrequency( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 max voltage I        : " );	RF.GetWaveformMaxVoltage	 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 max voltage Q        : " );	RF.GetWaveformMaxVoltage	 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 loop count  I        : " );	RF.GetWaveformLoopCount		 ( "Wave2", RF_MODULATION_I ).Print();
	printf( "\t Wave2 loop count  Q        : " );	RF.GetWaveformLoopCount		 ( "Wave2", RF_MODULATION_Q ).Print();
	printf( "\t Wave2 mod mode tone 1      : " );	RF.GetWaveformModulationMode ( "Wave2", RF_TONE_1 ).Print();
	printf( "\t Wave2 mod mode tone 2      : " );	RF.GetWaveformModulationMode ( "Wave2", RF_TONE_2 ).Print();
	//	printf( "\t Sampling mode I      : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_I ).Print();
	//	printf( "\t Sampling mode Q      : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_Q ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( " Modified Wave2 setting - SR, FF and LC " );
#endif

	cout <<  "\t  Setup Mode for pins " << spins << " : " << RF.GetSetupMode( spins ) << endl;
	RF.LoadWaveform  ( "Wave3", RF_TONE_BOTH ); 
	RF.SelectWaveform( "Wave3", spins, RF_MODULATION_I_Q );
	RF.Prepare();
#ifdef	BREAK
	EV_BreakPoint( " Selected Wave3 Waveform " );
#endif

#if 1
	FloatM1D	MyIData( 4096 );
	FloatM1D	MyQData( 4096 );

	cout <<  "\t  Setup Mode for pins " << spins << " : " << RF.GetSetupMode( spins ) << endl;
	RF.LoadWaveform  ( "Wave4", MyIData, MyQData, RF_TONE_BOTH );
	RF.SelectWaveform( "Wave4", spins, RF_MODULATION_I_Q, RF_TONE_1 );
	RF.Prepare();
#ifdef	BREAK
	EV_BreakPoint( " Selected Wave4 Waveform " );
#endif

	cout <<  "\t  Setup Mode for pins " << spins << " : " << RF.GetSetupMode( spins ) << endl;
	RF.LoadWaveform  ( "Wave5", MyIData, MyQData, RF_TONE_BOTH );
	RF.SelectWaveform( "Wave5", spins, RF_MODULATION_I_Q, RF_TONE_1 );
	RF.Prepare();
#ifdef	BREAK
	EV_BreakPoint( " Selected Wave5 Waveform " );
#endif

	cout <<  "\t  Setup Mode for pins " << spins << " : " << RF.GetSetupMode( spins ) << endl;
	RF.SelectWaveform( "Wave3", spins, RF_MODULATION_I_Q, RF_TONE_1  );
	//	RF.LoadWaveform  ( "Wave2", RF_TONE_2 ); 
	//	RF.SelectWaveform( "Wave2", spins, RF_MODULATION_I_Q, RF_TONE_2  );
	RF.Prepare();
#ifdef	BREAK
	EV_BreakPoint( " Selected Wave3 and Wave2 " );
#endif
#endif

	RF.ConnectAWG( spins, RF_MODULATION_I );

	RF.EnableModulation( spins );

#ifdef	BREAK
	EV_BreakPoint( " Wait I Mod conn " );
#endif

	RF.ConnectAWG( spins, RF_MODULATION_Q );

#ifdef	BREAK
	EV_BreakPoint( " Wait Q Mod conn " );
#endif

	RF.DisconnectAWG( spins );

#ifdef	BREAK
	EV_BreakPoint( " Wait AWG disconnected " );
#endif

#if 0
	printf( "\t AWG sampling mode Tone 1 - I : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_I, RF_TONE_1 ).Print();
	printf( "\t AWG sampling mode Tone 1 - Q : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_Q, RF_TONE_1 ).Print();
	printf( "\t AWG sampling mode Tone 2 - I : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_I, RF_TONE_2 ).Print();
	printf( "\t AWG sampling mode Tone 2 - Q : " );	RF.GetAWGSamplingMode( spins, RF_MODULATION_Q, RF_TONE_2 ).Print();
	printf( "\n" );
#endif

	RF.DisableModulation( spins );

#ifdef	BREAK
	EV_BreakPoint( " Modulation disabled " );
#endif

	RF.SetSourceLevelOffset( spins, 1.23 );
	printf( "\t %-20s", "Source level offset : " );		RF.GetSourceLevelOffset( spins ).Print();

	RFPathModeM1D pathMode( 1, RF_PATH_NORMAL );
	RF.SetPathMode( spins, (RFPathModeS)RF_PATH_LOCKED );
	pathMode = RF.GetPathMode( spins );
	printf( "\t %-20s", "Source path mode spins : " );	pathMode.Print();

	StringS1D mySetups = RF.GetSetups();

	printf( "\t Setups : " );	mySetups.Print(); printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Source" );
#endif

	RF.SelectSetup("MySetup6");

#if 1
	RF.SetNoiseSource( spins, RF_NOISE_ON );	printf( "\t %-20s", "Noise source : " );	RF.GetNoiseSource( spins ).Print();

#ifdef	BREAK
	EV_BreakPoint( "Noise on" );
#endif

	RF.SetSourceNoise( spins, 1.0e9 );			printf( "\t %-20s", "Noise freq   : " );	RF.GetSourceNoiseFrequency( spins ).Print();
	RF.SetNoiseSource( spins, RF_NOISE_OFF );	printf( "\t %-20s", "Noise source : " );	RF.GetNoiseSource( spins ).Print();

	//	RF.DisconnectAWG( spins );

#ifdef	BREAK
	EV_BreakPoint( "Noise off" );
#endif
#endif

	RF.SelectSetup("InitSetup");

	RF.SetQuietMode( 1 );
	IO.Print( IO.Stdout,  "\t Quiet mode :  %d\n", RF.GetQuietMode() );

	//	RF.ConnectAWG( spins, RF_MODULATION_I );

#ifdef	BREAK
	EV_BreakPoint( "Quiet Mode On" );
#endif

	RF.SetTimeout( 1.23 );

	RF.SetQuietMode( 0 );
	IO.Print( IO.Stdout,  "\t Quiet mode :  %d\n", RF.GetQuietMode() );

	//	RF.ConnectAWG( spins, RF_MODULATION_I_Q );

#ifdef	BREAK
	EV_BreakPoint( "Quiet Mode Off" );
#endif

	//	RF.DisableModulation( spins );

	//	RF.Initialize();

//	#define BREAK
	
#else

	RF.DefineSetup("MySetup6", spins, RF_SOURCE_NOISE, RF_GEN_PER_PORT);
	RF.DefineSetup("MySetup6", mpins, RF_MEASURE);	 
	RF.ResolveSetup("MySetup6");

#endif

	printf("\n##### Measure ########################################################\n");

	RF.SetInvalidMeasureValue( mpins,  -1.0 );
	printf( "\t %-20s", "Invalid measure value : " );	
	RF.GetInvalidMeasureValue( mpins ).Print();

	RF.SetDigitizer( mpins, 512e3, 1024, 100e6, RF_LOW_PRECISION, 8, RF_AVERAGE_UTP, 1, false, true, false );
	RF.Prepare();
	printf( "\t %-20s", "Sample rate    : " );	RF.GetMeasureSampleRate       ( mpins ).Print();
	printf( "\t %-20s", "Samples        : " );	RF.GetMeasureSamples          ( mpins ).Print();
	printf( "\t %-20s", "Converter rate : " );	RF.GetDigitizerConverterRate  ( mpins ).Print();
	printf( "\t %-20s", "Decimation     : " );	RF.GetDigitizerDecimationRatio( mpins ).Print();
	printf( "\t %-20s", "Filter freq    : " );	RF.GetDigitizerFilterFrequency( mpins ).Print();
	printf( "\t %-20s", "Carrier        : " );	RF.GetDigitizerCarrier        ( mpins ).Print();
	printf( "\t %-20s", "LO freq        : " );	RF.GetDigitizerLOFrequency    ( mpins ).Print();
	printf( "\t %-20s", "IF freq        : " );	RF.GetDigitizerIFFrequency    ( mpins ).Print();
	printf( "\t %-20s", "Averages       : " );	RF.GetMeasureAverages         ( mpins ).Print();
	printf( "\t %-20s", "Average mode   : " );	RF.GetMeasureAverageMode      ( mpins ).Print();
	printf( "\t %-20s", "Precision      : " );	RF.GetDigitizerPrecision      ( mpins ).Print();
	printf( "\t %-20s", "Loops          : " );	RF.GetDigitizerLoops          ( mpins ).Print();
	//	printf( "\t %-20s", "Freq type      : " );	RF.GetDigitizerFrequencyType    ( mpins ).Print();
	printf( "\n" );

	RF.ConnectIFOutput( mpins, RF_IF_TO_ANALOG_MONITOR );

	printf( "\t %-20s", "Analog Output : " );		RF.GetIFOutputConnectState	  ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of SetDigitizer" );
#endif

    RF.SetDigitizer( mpins, 2.4e6, 8192, 10e6, RF_LOW_PRECISION, 12, RF_AVERAGE_UTP, 5, true, false, true );
	RF.Prepare();
	printf( "\t %-20s", "Sample rate    : " );	RF.GetMeasureSampleRate       ( mpins ).Print();
	printf( "\t %-20s", "Samples        : " );	RF.GetMeasureSamples          ( mpins ).Print();
	printf( "\t %-20s", "Converter rate : " );	RF.GetDigitizerConverterRate  ( mpins ).Print();
	printf( "\t %-20s", "Decimation     : " );	RF.GetDigitizerDecimationRatio( mpins ).Print();
	printf( "\t %-20s", "Filter freq    : " );	RF.GetDigitizerFilterFrequency( mpins ).Print();
	printf( "\t %-20s", "Carrier        : " );	RF.GetDigitizerCarrier        ( mpins ).Print();
	printf( "\t %-20s", "LO freq        : " );	RF.GetDigitizerLOFrequency    ( mpins ).Print();
	printf( "\t %-20s", "IF freq        : " );	RF.GetDigitizerIFFrequency    ( mpins ).Print();
	printf( "\t %-20s", "Averages       : " );	RF.GetMeasureAverages         ( mpins ).Print();
	printf( "\t %-20s", "Average mode   : " );	RF.GetMeasureAverageMode      ( mpins ).Print();
	printf( "\t %-20s", "Precision      : " );	RF.GetDigitizerPrecision      ( mpins ).Print();
	printf( "\t %-20s", "Loops          : " );	RF.GetDigitizerLoops          ( mpins ).Print();
	//	printf( "\t %-20s", "Freq type      : " );	RF.GetDigitizerFrequencyType    ( mpins ).Print();
	printf( "\n" );

	RF.DisconnectIFOutput( mpins );

	printf( "\t %-20s", "Analog Output : " );		RF.GetIFOutputConnectState	  ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of SetDigitizer (Sample Rate 1)" );
#endif

	RF.SetDigitizer( mpins, 4.2e6, 8192 * 2, 15e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 5, 2.20e8, RF_IF_FREQUENCY, FloatS(20e6), true, false );
	RF.Prepare();
	printf( "\t %-20s", "Sample rate    : " );	RF.GetMeasureSampleRate       ( mpins ).Print();
	printf( "\t %-20s", "Samples        : " );	RF.GetMeasureSamples          ( mpins ).Print();
	printf( "\t %-20s", "Converter rate : " );	RF.GetDigitizerConverterRate  ( mpins ).Print();
	printf( "\t %-20s", "Decimation     : " );	RF.GetDigitizerDecimationRatio( mpins ).Print();
	printf( "\t %-20s", "Filter freq    : " );	RF.GetDigitizerFilterFrequency( mpins ).Print();
	printf( "\t %-20s", "Carrier        : " );	RF.GetDigitizerCarrier        ( mpins ).Print();
	printf( "\t %-20s", "LO freq        : " );	RF.GetDigitizerLOFrequency    ( mpins ).Print();
	printf( "\t %-20s", "IF freq        : " );	RF.GetDigitizerIFFrequency    ( mpins ).Print();
	printf( "\t %-20s", "Averages       : " );	RF.GetMeasureAverages         ( mpins ).Print();
	printf( "\t %-20s", "Average mode   : " );	RF.GetMeasureAverageMode      ( mpins ).Print();
	printf( "\t %-20s", "Precision      : " );	RF.GetDigitizerPrecision      ( mpins ).Print();
	printf( "\t %-20s", "Loops          : " );	RF.GetDigitizerLoops          ( mpins ).Print();
	//	printf( "\t %-20s", "Freq type      : " );	RF.GetDigitizerFrequencyType    ( mpins ).Print();
	printf( "\n" );

	RF.DisconnectIFOutput( mpins );

	printf( "\t %-20s", "Analog Output : " );		RF.GetIFOutputConnectState	  ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of SetDigitizer (Sample Rate 2)" );
#endif

	RF.SetDigitizer( mpins, 125e6, 4, 4096, 100e6, RF_LOW_PRECISION, 8, RF_AVERAGE_UTP, 6, 3.25e7, RF_LO_FREQUENCY, FloatS(1.2e6), false, true );
	RF.Prepare();
	printf( "\t %-20s", "Sample rate    : " );	RF.GetMeasureSampleRate       ( mpins ).Print();
	printf( "\t %-20s", "Samples        : " );	RF.GetMeasureSamples          ( mpins ).Print();
	printf( "\t %-20s", "Converter rate : " );	RF.GetDigitizerConverterRate  ( mpins ).Print();
	printf( "\t %-20s", "Decimation     : " );	RF.GetDigitizerDecimationRatio( mpins ).Print();
	printf( "\t %-20s", "Filter freq    : " );	RF.GetDigitizerFilterFrequency( mpins ).Print();
	printf( "\t %-20s", "Carrier        : " );	RF.GetDigitizerCarrier        ( mpins ).Print();
	printf( "\t %-20s", "LO freq        : " );	RF.GetDigitizerLOFrequency    ( mpins ).Print();
	printf( "\t %-20s", "IF freq        : " );	RF.GetDigitizerIFFrequency    ( mpins ).Print();
	printf( "\t %-20s", "Averages       : " );	RF.GetMeasureAverages         ( mpins ).Print();
	printf( "\t %-20s", "Average mode   : " );	RF.GetMeasureAverageMode      ( mpins ).Print();
	printf( "\t %-20s", "Precision      : " );	RF.GetDigitizerPrecision      ( mpins ).Print();
	printf( "\t %-20s", "Loops          : " );	RF.GetDigitizerLoops          ( mpins ).Print();
	//	printf( "\t %-20s", "Freq type      : " );	RF.GetDigitizerFrequencyType    ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of SetDigitizer (Converter Rate)" );
#endif

	RF.SetMeasure( mpins, RF_REFLECTED, -2.5, 950e6, 1e3, 5, RF_AVERAGE_POWER, RF_SYNC_MODE_ASYNCHRONOUS, false, false );
	RF.Prepare();
	printf( "\t %-20s", "Meas mode    : " );	RF.GetMeasureMode               ( mpins ).Print();
	printf( "\t %-20s", "Levels       : " );	RF.GetMeasureLevel              ( mpins ).Print();
	printf( "\t %-20s", "Freqs        : " );	RF.GetMeasureFrequency          ( mpins ).Print();
	printf( "\t %-20s", "ResBW        : " );	RF.GetMeasureResolutionBandwidth( mpins ).Print();
	printf( "\t %-20s", "Averages     : " );	RF.GetMeasureAverages           ( mpins ).Print();
	printf( "\t %-20s", "Average mode : " );	RF.GetMeasureAverageMode        ( mpins ).Print();
	printf( "\t %-20s", "LO freq      : " );	RF.GetMeasureLOFrequency        ( mpins ).Print();
	printf( "\t %-20s", "IF freq      : " );	RF.GetMeasureIFFrequency        ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of First SetMeasure" );
#endif

	RF.SetMeasure( mpins, RF_INCIDENT, -1.25, 950e6 * 2, 3e3, 8, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, true, false );
	RF.Prepare();
	printf( "\t %-20s", "Meas mode    : " );	RF.GetMeasureMode               ( mpins ).Print();
	printf( "\t %-20s", "Levels       : " );	RF.GetMeasureLevel              ( mpins ).Print();
	printf( "\t %-20s", "Freqs        : " );	RF.GetMeasureFrequency          ( mpins ).Print();
	printf( "\t %-20s", "ResBW        : " );	RF.GetMeasureResolutionBandwidth( mpins ).Print();
	printf( "\t %-20s", "Averages     : " );	RF.GetMeasureAverages           ( mpins ).Print();
	printf( "\t %-20s", "Average mode : " );	RF.GetMeasureAverageMode        ( mpins ).Print();
	printf( "\t %-20s", "LO freq      : " );	RF.GetMeasureLOFrequency        ( mpins ).Print();
	printf( "\t %-20s", "IF freq      : " );	RF.GetMeasureIFFrequency        ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Second SetMeasure" );
#endif

	RF.SetMeasure( mpins, RF_INCIDENT, -1.25, 950e6 * 2, 3e3, 8, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, false, true );
	RF.Prepare();
	printf( "\t %-20s", "Meas mode    : " );	RF.GetMeasureMode               ( mpins ).Print();
	printf( "\t %-20s", "Levels       : " );	RF.GetMeasureLevel              ( mpins ).Print();
	printf( "\t %-20s", "Freqs        : " );	RF.GetMeasureFrequency          ( mpins ).Print();
	printf( "\t %-20s", "ResBW        : " );	RF.GetMeasureResolutionBandwidth( mpins ).Print();
	printf( "\t %-20s", "Averages     : " );	RF.GetMeasureAverages           ( mpins ).Print();
	printf( "\t %-20s", "Average mode : " );	RF.GetMeasureAverageMode        ( mpins ).Print();
	printf( "\t %-20s", "LO freq      : " );	RF.GetMeasureLOFrequency        ( mpins ).Print();
	printf( "\t %-20s", "IF freq      : " );	RF.GetMeasureIFFrequency        ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Second SetMeasure" );
#endif

	RF.SetMeasureUser( mpins, RF_SCALAR, -0.048, 1.1e9, 1.1005e6, RF_FILTER_LOW_PASS, 50.5e6, 50.25e6 );
	RF.Prepare();
	printf( "\t %-20s", "Meas mode    : " );	RF.GetMeasureMode             ( mpins ).Print();
	printf( "\t %-20s", "Levels       : " );	RF.GetMeasureLevel            ( mpins ).Print();
	printf( "\t %-20s", "Freqs        : " );	RF.GetMeasureFrequency        ( mpins ).Print();
	printf( "\t %-20s", "LO offset    : " );	RF.GetMeasureLOOffset         ( mpins ).Print();
	printf( "\t %-20s", "Filter type  : " );	RF.GetMeasureFilterType       ( mpins ).Print();
	printf( "\t %-20s", "Filter freq  : " );	RF.GetMeasureFilterFrequency  ( mpins ).Print();
	printf( "\t %-20s", "Diplexer freq: " );	RF.GetMeasureDiplexerFrequency( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of First SetMeasureUser" );
#endif

	RF.SetMeasureUser( mpins, RF_SCALAR, -0.048, 1.1e9, 1.1005e6, RF_FILTER_LOW_PASS, 50.5e6, 50.25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS );
	RF.Prepare();
	printf( "\t %-20s", "Meas mode    : " );	RF.GetMeasureMode             ( mpins ).Print();
	printf( "\t %-20s", "Levels       : " );	RF.GetMeasureLevel            ( mpins ).Print();
	printf( "\t %-20s", "Freqs        : " );	RF.GetMeasureFrequency        ( mpins ).Print();
	printf( "\t %-20s", "LO offset    : " );	RF.GetMeasureLOOffset         ( mpins ).Print();
	printf( "\t %-20s", "Filter type  : " );	RF.GetMeasureFilterType       ( mpins ).Print();
	printf( "\t %-20s", "Filter freq  : " );	RF.GetMeasureFilterFrequency  ( mpins ).Print();
	printf( "\t %-20s", "Diplexer freq: " );	RF.GetMeasureDiplexerFrequency( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Second SetMeasureUser" );
#endif

	RF.SetMeasureUser( mpins, RF_SCALAR, -0.048, 1.1e9, 1.1005e6, 10e3 );
	RF.Prepare();
	printf( "\t %-20s", "Meas mode    : " );	RF.GetMeasureMode             ( mpins ).Print();
	printf( "\t %-20s", "Levels       : " );	RF.GetMeasureLevel            ( mpins ).Print();
	printf( "\t %-20s", "Freqs        : " );	RF.GetMeasureFrequency        ( mpins ).Print();
	printf( "\t %-20s", "Occupied BW  : " );	RF.GetMeasureOccupiedBandwidth( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Third SetMeasureUser" );
#endif

	RF.SetMeasureLevelOffset( mpins, -4.75 ); printf( "\t %-20s", "Measure level offset : " );	
	RF.GetMeasureLevelOffset( mpins ).Print(); printf( "\n" );

	RFPathModeM1D msrPathMode( 1, RF_PATH_NORMAL );
	RF.SetPathMode( mpins, (RFPathModeS)RF_PATH_LOCKED );
	msrPathMode = RF.GetPathMode( mpins );
	printf( "\t %-20s", "Measure path mode mpins : " );	msrPathMode.Print();
	printf( "\n" );

#if 0
	printf( "\t %-20s", "Set RF gain to 10.0\n" );
	printf( "\t %-20s", "Set IF gain to  5.0\n" );
	RF.SetMeasureGain( mpins, 10.0, 5.0 );
	printf( "\t %-20s", "RF gain : " );	RF.GetMeasureRFGain( mpins ).Print();
	printf( "\t %-20s", "IF gain : " );	RF.GetMeasureIFGain( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Measure" );
#endif
#endif

	RF.SelectSetup("MySetup6");
	RF.SetSourceNoise( spins, 1.0e9 );			printf( "\t %-20s", "Noise freq   : " );	RF.GetSourceNoiseFrequency( spins ).Print();
	RF.SetNoiseSource( spins, RF_NOISE_ON );	printf( "\t %-20s", "Noise source : " );	RF.GetNoiseSource( spins ).Print();
	RF.SetMeasureNoiseTermination( mpins, 357e6, spins, 55.0, 6 );
	printf( "\t %-20s", "Freqs             : " );	RF.GetMeasureFrequency           ( mpins ).Print();
	printf( "\t %-20s", "Noise source freq : " );	RF.GetMeasureNoiseSourceFrequency( mpins ).Print();
	printf( "\t %-20s", "Noise DUT gain    : " );	RF.GetMeasureNoiseDUTGain        ( mpins ).Print();
	printf( "\t %-20s", "Averages          : " );	RF.GetMeasureAverages            ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Noise Termination" );
#endif

	RF.SetMeasureNoiseYFactor( mpins, 689e6, 250e6, spins, 65.0, 3 );
	printf( "\t %-20s", "Freqs             : " );	RF.GetMeasureFrequency           ( mpins ).Print();
	printf( "\t %-20s", "Noise source freq : " );	RF.GetMeasureNoiseSourceFrequency( mpins ).Print();
	printf( "\t %-20s", "Noise DUT gain    : " );	RF.GetMeasureNoiseDUTGain        ( mpins ).Print();
	printf( "\t %-20s", "Averages          : " );	RF.GetMeasureAverages            ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Noise Y Factor" );
#endif

#if 1
	FloatM2D	noiseData;
	FloatM2D	simData( mpins.GetNumPins(),  3, -1.2345 );
	RF.ReadNoise( mpins, noiseData, simData );

#ifdef	BREAK
	EV_BreakPoint( "End Of Read Noise" );
#endif
#endif

	RF.SetNoiseSource( spins, RF_NOISE_OFF );	printf( "\t %-20s", "Noise source : " );	RF.GetNoiseSource( spins ).Print();

	printf("----- Create Vector setup 5 -------------------------------------------------\n");
	RF.DefineSetup ( "setup5", mpins,  	RFSetupModeS(RF_MEASURE_VECTOR));
	RF.ResolveSetup( "setup5");
	RF.SelectSetup ( "setup5");

#ifdef	BREAK
	EV_BreakPoint( " Setup 'setup5' selected " );
#endif

	printf("----- Measure 1 Port Vector  ------------------------------------------------\n");
	RF.SetMeasure1PortVector( mpins, -3.3, 250.98e6, 20.0e3, 16 );
	printf( "\t %-20s", "Levels            : " );	RF.GetMeasureLevel              ( mpins ).Print();
	printf( "\t %-20s", "Freqs             : " );	RF.GetMeasureFrequency          ( mpins ).Print();
	printf( "\t %-20s", "Resolution BW     : " );	RF.GetMeasureResolutionBandwidth( mpins ).Print();
	printf( "\t %-20s", "Averages          : " );	RF.GetMeasureAverages           ( mpins ).Print();
	printf( "\n" );


#ifdef	BREAK
	EV_BreakPoint( "End Of 1 Port Vector" );
#endif

#if 0
	printf("----- Measure 2 Port Vector  ------------------------------------------------\n");
	RF.SetMeasure2PortVector( mpins, spins, -13.3, 457.98e6, 45.0e3, 32 );
	printf( "\t %-20s", "Levels            : " );	RF.GetMeasureLevel              ( mpins ).Print();
	printf( "\t %-20s", "Freqs             : " );	RF.GetMeasureFrequency          ( mpins ).Print();
	printf( "\t %-20s", "Resolution BW     : " );	RF.GetMeasureResolutionBandwidth( mpins ).Print();
	printf( "\t %-20s", "Averages          : " );	RF.GetMeasureAverages           ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of 2 Port Vector" );
#endif
#endif

	printf("----- Measure Harmonic 5  ---------------------------------------------------\n");
	RF.SetMeasureHarmonic( mpins, -10.3, 836.98e6, 5, 10.0e3, 8 );
	printf( "\t %-20s", "Levels            : " );	RF.GetMeasureLevel              ( mpins ).Print();
	printf( "\t %-20s", "Freqs             : " );	RF.GetMeasureFrequency          ( mpins ).Print();
	printf( "\t %-20s", "Harmonic          : " );	RF.GetMeasureHarmonic           ( mpins ).Print();
	printf( "\t %-20s", "Resolution BW     : " );	RF.GetMeasureResolutionBandwidth( mpins ).Print();
	printf( "\t %-20s", "Averages          : " );	RF.GetMeasureAverages           ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Measure Harmonic 5" );
#endif

	printf("----- Measure Harmonic 2  ---------------------------------------------------\n");
	RF.SetMeasureHarmonic( mpins, -10.3, 836.98e6, 2, 10.0e3, 8 );
	printf( "\t %-20s", "Levels            : " );	RF.GetMeasureLevel              ( mpins ).Print();
	printf( "\t %-20s", "Freqs             : " );	RF.GetMeasureFrequency          ( mpins ).Print();
	printf( "\t %-20s", "Harmonic          : " );	RF.GetMeasureHarmonic           ( mpins ).Print();
	printf( "\t %-20s", "Resolution BW     : " );	RF.GetMeasureResolutionBandwidth( mpins ).Print();
	printf( "\t %-20s", "Averages          : " );	RF.GetMeasureAverages           ( mpins ).Print();
	printf( "\n" );

#ifdef	BREAK
	EV_BreakPoint( "End Of Measure Harmonic 2" );
#endif

	RF.SelectSetup("InitSetup");

	RFPathModeM1D srcPathMode( 1, RF_PATH_NORMAL );
	RF.SetPathMode( spins, (RFPathModeS)RF_PATH_NORMAL );
	srcPathMode = RF.GetPathMode( spins );
	printf( "\t %-20s", "Source path mode spins : " );	srcPathMode.Print();

	RF.SetPathMode( mpins, (RFPathModeS)RF_PATH_NORMAL );
	srcPathMode = RF.GetPathMode( mpins );
	printf( "\t %-20s", "Measure path mode mpins : " );	srcPathMode.Print();
	printf( "\n" );

	StringS1D	mySequences = RF.GetSequences( spins );
	for ( int idx = 0; idx < mySequences.GetSize(); idx++ )
	{
		RF.DeleteSequence( mySequences[ idx ] );
	}

}

#endif

#if 1
//--------------------------------------------------------------------------------------------------
// Triggered Measure
//--------------------------------------------------------------------------------------------------
TEST(TriggeredMeasure)
{
	printf("##### Triggered Measure ###########################################\n");
	SetUnitTestCheckAdvisory(true);

	// create pins
	PinM tpin = "SYSTRIGOUT1";
	PinM spin = "rf_src";
	PinM mpin = "rf_msr";

	// define setup
	RF.DefineSetup("setup", spin, RF_SOURCE_CW);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// connect loadboard to loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// do regular measure
	RF.SetSource(spin, -20.0, 2e9);
	RF.SetMeasure(mpin, RF_SCALAR, -20.0, 2e9, 3e3, 1, RF_AVERAGE_UTP);
	RF.Prepare();
	RF.StartMeasure(mpin);
	FloatM power1;
	BoolM wait = RF.Wait(mpin);
	if (wait == false)
	{
		RF.ReadPower(mpin, power1, UTL_VOID);
	CHECK_CLOSE(-20.0, power1[SITE_1], 2.0);
	}
	CHECK_EQUAL(wait[SITE_1], false);

	// do triggered measure
	RF.SetSource(spin, -15.0, 3e9);
	RF.SetMeasure(mpin, RF_SCALAR, -15.0, 3e9, 3e3, 1, RF_AVERAGE_UTP);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START, "SyncRef_2");
	RF.Prepare();
	SYS.ConnectSyncRef(tpin, "SyncRef_2");
	RF.StartMeasure(mpin);
	TIME.Wait(0.1);

	EV_BreakPoint( "   TriggeredMeasure ConnectTrigger done " );

	FloatM power2;
	wait = RF.Wait(mpin);
	if (wait == false)
	{
		RF.ReadPower(mpin, power2, UTL_VOID);
	CHECK_CLOSE(power1[SITE_1], power2[SITE_1], 0.01);
	}
	CHECK_EQUAL(wait[SITE_1], true);
	SYS.GenerateTrigger(tpin);
	TIME.Wait(0.1);
	wait = RF.Wait(mpin);
	if (wait == false)
	{
		RF.ReadPower(mpin, power2, UTL_VOID);
	CHECK_CLOSE(-15.0, power2[SITE_1], 2.0);
	}
	CHECK_EQUAL(wait[SITE_1], false);

	// clean up
	SYS.DisconnectSyncRef(tpin);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);
	RF.DeleteSetup("setup");

	EV_BreakPoint( "   TriggeredMeasure DisconnectTrigger done " );

}
#endif


#if 1
//--------------------------------------------------------------------------------------------------
// Triggered Measure and Source
//--------------------------------------------------------------------------------------------------
TEST(TriggeredMeasureAndSource)
{
    // display test
    printf("##### Triggered Measure And Source ################################\n");
	SetUnitTestCheckAdvisory(true);

	// pins
	PinM tpin = "SYSTRIGOUT2";
	PinM spin = "rf_src";
	PinM mpin = "rf_msr";

	// RF setup
	RF.DefineSetup("setup", spin, RF_SOURCE_MOD);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// setup src and msr
	RF.SetSource(spin, -10.0, 2.4e9);
	RF.DefineSineWaveform("sineWave", spin, 50e6, 0.16e6, 90.0, RF_MODULATION_I);
	RF.DefineSineWaveform("sineWave", spin, 50e6, 0.16e6, 0.0, RF_MODULATION_Q);
	RF.LoadWaveform("sineWave", RF_TONE_1);
	RF.SetWaveformSampleRate("sineWave", 65.536e6, RF_MODULATION_I_Q);
	RF.SelectWaveform("sineWave", spin, RF_MODULATION_I_Q);
	RF.ConnectAWG(spin, RF_MODULATION_I_Q);
	RF.EnableModulation(spin);
	RF.SetMeasureUser(mpin, RF_SCALAR, -10.0, 2.4e9, 8.192e6, RF_FILTER_LOW_PASS, 25.0e6, 50e6);
	RF.SetDigitizer(mpin, 32.768e6, 8192, 22.0e6, RF_HIGH_PRECISION, 4, RF_AVERAGE_UTP, 1, false);

	// run 
	RF.Prepare();
	RF.StartAWG(spin, RF_MODULATION_I_Q);
	RF.StartMeasure(mpin);
	BoolM timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		FloatM1D fd;
		RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, fd, UTL_VOID);
		CHECK_CLOSE(-13.0, fd[SITE_1][2008], 2.0);
		FloatS1D bin = MATH.Xtrm(fd[SITE_1]);
		CHECK_EQUAL(2008, bin[1]);
	}

	// setup src and msr (triggered)
	RF.SetSource(spin, -20.0, 2.4e9);
	RF.SelectWaveform("sineWave", spin, RF_MODULATION_I_Q);
	RF.ConnectTrigger(spin, DSP_TRIGGER_START, "SyncRef_SrcMsr", RF_MODULATION_I_Q, RF_TONE_1);
	RF.SetMeasureUser(mpin, RF_SCALAR, -10.0, 2.4e9, 8.192e6, RF_FILTER_LOW_PASS, 25.0e6, 50e6);
	RF.SetDigitizer(mpin, 32.768e6, 8192, 22.0e6, RF_HIGH_PRECISION, 4, RF_AVERAGE_UTP, 1, false);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START, "SyncRef_SrcMsr");

	// run
	RF.Prepare();
	SYS.ConnectSyncRef(tpin, "SyncRef_SrcMsr");
	RF.StartAWG(spin, RF_MODULATION_I_Q);
	RF.StartMeasure(mpin);
	timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], true);
	SYS.GenerateTrigger(tpin);
	timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		FloatM1D fd;
		RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, fd, UTL_VOID);
		CHECK_CLOSE(-24.0, fd[SITE_1][2008], 2.0);
		FloatS1D bin = MATH.Xtrm(fd[SITE_1]);
		CHECK_EQUAL(2008, bin[1]);
	}

	EV_BreakPoint( "   TriggeredMeasureAndSource ConnectTrigger done " );

	// clean up
	SYS.DisconnectSyncRef(tpin);
	RF.DisconnectTrigger(spin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);
	RF.DeleteSetup("setup");

	EV_BreakPoint( "   TriggeredMeasureAndSource DisconnectTrigger done " );

}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// Triggered Measure and Source
//--------------------------------------------------------------------------------------------------
TEST(TriggeredMeasureAndTwoSource)
{
    // display test
    printf("##### Triggered Measure And Source ################################\n");
	SetUnitTestCheckAdvisory(true);

	// pins
	PinM tpin = "SYSTRIGOUT2";
	PinM spin = "rf_src";
	PinM mpin = "rf_msr";

	// RF setup
	RF.DefineSetup("setup", spin, RF_SOURCE_2TONE_MOD);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// setup src and msr
	RF.SetSource(spin, -10.0, 2.4e9, -10.0, 2.4e9 );
	RF.DefineSineWaveform("sineWave", spin, 50e6, 0.16e6, 90.0, RF_MODULATION_I, RF_TONE_BOTH);
	RF.DefineSineWaveform("sineWave", spin, 50e6, 0.16e6, 0.0, RF_MODULATION_Q, RF_TONE_BOTH);
	RF.LoadWaveform("sineWave", RF_TONE_BOTH);
	RF.SetWaveformSampleRate("sineWave", 65.536e6, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.SelectWaveform("sineWave", spin, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.ConnectAWG(spin, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.EnableModulation(spin);
	RF.SetMeasureUser(mpin, RF_SCALAR, -10.0, 2.4e9, 8.192e6, RF_FILTER_LOW_PASS, 25.0e6, 50e6);
	RF.SetDigitizer(mpin, 32.768e6, 8192, 22.0e6, RF_HIGH_PRECISION, 4, RF_AVERAGE_UTP, 1, false);

	// run 
	RF.Prepare();
	RF.StartAWG(spin, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.StartMeasure(mpin);
	BoolM timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		FloatM1D fd;
		RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, fd, UTL_VOID);
		CHECK_CLOSE(-13.0, fd[SITE_1][2008], 2.0);
		FloatS1D bin = MATH.Xtrm(fd[SITE_1]);
		CHECK_EQUAL(2008, bin[1]);
	}

	// setup src and msr (triggered)
	RF.SetSource(spin, -20.0, 2.4e9, -19.85, 2.39e9);
	RF.SelectWaveform("sineWave", spin, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.ConnectTrigger(spin, DSP_TRIGGER_START, "SyncRef_SrcMsr", RF_MODULATION_I_Q, RF_TONE_1);
	RF.SetMeasureUser(mpin, RF_SCALAR, -10.0, 2.4e9, 8.192e6, RF_FILTER_LOW_PASS, 25.0e6, 50e6);
	RF.SetDigitizer(mpin, 32.768e6, 8192, 22.0e6, RF_HIGH_PRECISION, 4, RF_AVERAGE_UTP, 1, false);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START, "SyncRef_SrcMsr");

	// run
	RF.Prepare();
	SYS.ConnectSyncRef(tpin, "SyncRef_SrcMsr");
	RF.StartAWG(spin, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.StartMeasure(mpin);
	timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], true);
	SYS.GenerateTrigger(tpin);
	timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		FloatM1D fd;
		RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, fd, UTL_VOID);
		CHECK_CLOSE(-24.0, fd[SITE_1][2008], 2.0);
		FloatS1D bin = MATH.Xtrm(fd[SITE_1]);
		CHECK_EQUAL(2008, bin[1]);
	}
	EV_BreakPoint( "   TriggeredMeasureAndTwoSource ConnectTrigger Start done - tone 1 - I & Q " );

	RF.DisconnectTrigger(spin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
	RF.ConnectTrigger(spin, DSP_TRIGGER_START, "SyncRef_SrcMsr", RF_MODULATION_I, RF_TONE_BOTH);
	RF.Prepare();
	EV_BreakPoint( "   TriggeredMeasureAndTwoSource ConnectTrigger Start done - both tones - I only " );

	RF.DisconnectTrigger(spin, DSP_TRIGGER_START, RF_MODULATION_I, RF_TONE_BOTH);
	RF.ConnectTrigger(spin, DSP_TRIGGER_START, "SyncRef_SrcMsr", RF_MODULATION_Q, RF_TONE_2);
	RF.Prepare();
	EV_BreakPoint( "   TriggeredMeasureAndTwoSource ConnectTrigger Start done - tone 2 - Q only " );

	RF.DisconnectTrigger(spin, DSP_TRIGGER_START, RF_MODULATION_Q, RF_TONE_2);
	RF.ConnectTrigger(spin, DSP_TRIGGER_NEXT, "SyncRef_SrcMsr", RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.Prepare();
	EV_BreakPoint( "   TriggeredMeasureAndTwoSource ConnectTrigger Next done - both tones - I & Q " );

	RF.DisconnectTrigger(spin, DSP_TRIGGER_NEXT, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.ConnectTrigger(spin, DSP_TRIGGER_START, "SyncRef_SrcMsr", RF_MODULATION_Q, RF_TONE_1);
	RF.ConnectTrigger(spin, DSP_TRIGGER_NEXT, "SyncRef_SrcMsr", RF_MODULATION_I, RF_TONE_2);
	RF.Prepare();
	EV_BreakPoint( "   TriggeredMeasureAndTwoSource ConnectTrigger Start & Next done - tone 1 Q & tone 2 I " );

	// clean up
	SYS.DisconnectSyncRef(tpin);
	RF.DisconnectTrigger(spin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.DisconnectTrigger(spin, DSP_TRIGGER_NEXT,  RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);
	RF.DeleteSetup("setup");

	EV_BreakPoint( "   TriggeredMeasureAndTwoSource DisconnectTrigger done " );

}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// Source Triggered Measure
//--------------------------------------------------------------------------------------------------
TEST(SourceTriggeredMeasure)
{
	// display test
	printf("##### Source Triggered Measure ####################################\n");
	SetUnitTestCheckAdvisory(true);

	// pins
	PinM spin = "rf_src";
	PinM mpin = "rf_msr";

	// loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// RF setup
	RF.DefineSetup("setup", spin, RF_SOURCE_MOD);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// setup src and msr
	RF.SetSource(spin, -10.0, 1e9);
	RF.DefineWaveform("dummy", spin, 65.536e6, 50e6, RF_MODULATION_I, RF_TONE_1);
	RF.LoadWaveform("dummy", FloatM1D(32, 0.0), UTL_VOID, RF_TONE_1);
	RF.LoadAWGMarkers("dummy", spin, UnsignedM2D(1, 1, 1), RF_MODULATION_I, RF_TONE_1);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 1e9, 1e3);

	// run
	RF.Prepare();
	RF.StartMeasure(mpin);
	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	BoolM timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], false);
	FloatM power;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power, UTL_VOID);
		CHECK_CLOSE(-10.0, power[SITE_1], 2.0);
	}

	// setup src and msr (triggered)
	RF.SetSource(spin, -20.0, 1e9);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START,    "SyncRef_SrcToMsr");
	RF.SetMeasure(mpin, RF_SCALAR, -20.0, 1e9, 1e3);
	RF.ConnectTrigger(spin, DSP_TRIGGER_MARKER_1, "SyncRef_SrcToMsr", RF_MODULATION_I, RF_TONE_1);

	// run (triggered)
	RF.Prepare();
	RF.StartMeasure(mpin);
	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power, UTL_VOID);
		CHECK_CLOSE(-20.0, power[SITE_1], 1.0);
	}

	EV_BreakPoint( "   SourceTriggeredMeasure ConnectTrigger done " );

	// clean up
	RF.DisconnectTrigger(spin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);
	RF.DeleteWaveform("dummy");
	RF.DeleteSetup("setup");

	EV_BreakPoint( "   SourceTriggeredMeasure DisconnectTrigger done " );

}
#endif

#if 0
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Loopback
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Loopback)
{
  // display test
  printf("\n##### Loopback ####################################################\n");

  // test data structure
  struct TEST
  {
    double frequency;
    double level;
  }
  test[] = { { 1e9, -10.0 } };

  short tests = sizeof(test) / sizeof(TEST);

  // loop tests
  for (short i = 0 ; i < tests ; i++)
  {
  }
  printf( "\n" );
}
#endif

