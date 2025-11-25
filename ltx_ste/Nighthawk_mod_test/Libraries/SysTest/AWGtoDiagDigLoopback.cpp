#include <Unison.h>
#include "PlotWrapper.h"
//#include "rfnhDiag.h"


using namespace std ;
using namespace UTL;

TMResultM AWGtoDiagDIGLoopback ( PinM SrcPin, PinM MsrPin , PinM ClkPin ){

TMResultM   TestResult     = TM_PASS;
BoolM       TestFailed     = false;
IntS TNUM=4000-1;

   DLOG.Text("*******   AWGtoDIGLoopback.cpp  ********* ");    

#define ARY_SZ (1024*32)
IntS UTP_AVGS = 1;
FloatS DigFs=102.4MHz;
FloatM1D rdData(ARY_SZ);
FloatM1D simData(ARY_SZ);

FloatS AwgFs = 102.4MHz/1.;
FloatS BBFilter = 50MHz;
FloatS ffreq = AwgFs / ARY_SZ;
FloatS Sideband_freq = ffreq* MATH.Round(1MHz / ffreq);
IntS tone_bin=2;
FloatS1D i_ary( ARY_SZ );
FloatS DigRange = 0.5V;
FloatS DigOffset = 0.0V;
FloatS AwgDbm50 = 0.0dBm;
FloatS AwgVrms  = MATH.Sqrt ( MATH.Pow( 10.0, AwgDbm50/10.0 ) / 1000.0 * 50.0);
FloatS AwgRange = AwgVrms* MATH.Sqrt(2.0) *2.0 ; //dBm in Volts Peak
FloatS AwgOffset = 0.0V ;

FloatS DIG_Z0 = 50.0 ;  //Dig Impedance

IntS if_bin;

IntS tnum_holder = TNUM;

IntS i_bin;
IntS if_bin2;
FloatS if_sign;

  RF.SetSourceDutClk( ClkPin, -15dBm, 4MHz );

  // RF.Initialize( RF_INITIALIZE_FULL );

//   DSP.Initialize( SrcPin );
   DSP.Initialize( MsrPin );

   i_bin     = 1;
   if_bin2   = 0;
   if_sign   = 1.0;
   
//   tone_bin = MD_MATH.BinNumberReal( Sideband_freq , AwgFs , ARY_SZ ); //katie removed
   FloatS Tone_over_ff = MATH.Round(MATH.Abs(Sideband_freq) / (AwgFs / ARY_SZ)) ;
   tone_bin = (int)Tone_over_ff ;

   FloatS1D i_ary_load( ARY_SZ );
   
   i_ary = 0.0;
   if ( Sideband_freq == 0.0 )
      i_ary_load = 1.0;
   else {
      i_ary[ 2*tone_bin+ i_bin ] = 1.0;
      i_ary_load = MATH.InverseFFT( i_ary )/1.0;
   }
   //AwgVrms.Print();
   //AwgRange.Print();

	 //PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace1", i_ary_load, AwgFs);

   TIME.StartTimer();
   DSP.DefineWaveform( "MySine", SrcPin ); //, AwgFs , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
   FloatS tm_def_waveform = TIME.StopTimer();
   TIME.StartTimer();
   //DSP.LoadWaveform  ( "MySine", i_ary_load );
   DSP.LoadNormalizedWaveform( "MySine", i_ary_load );
   FloatS tm_load_waveform = TIME.StopTimer();
          
// ** DIGITIZER SETUP ** //
   DSP.DefineWaveform( "MySineDIG", MsrPin );

   DSP.SetSampleRate( "MySineDIG" , DigFs );
   DSP.SetDecimationRatio( "MySineDIG", 1 ); //  Needed for now...
   DSP.SetPoints    ( "MySineDIG", ARY_SZ );
   
   DSP.SetDUTImpedance( MsrPin, DIG_Z0 );
 //  DSP.SetDUTImpedance( MsrPin, 100000000.0 );  //James was here

   DSP.SetRange( "MySineDIG", DigRange );
   if ( DigOffset == 0.0 ) {
      DSP.SetOffsetMode( MsrPin, DSP_OFFSET_GROUND );
      DSP.SetCommonModeOffset( MsrPin, DigOffset );
   }
   else {
      DSP.SetOffsetMode( MsrPin, DSP_OFFSET_INTERNAL );
      DSP.SetCommonModeOffset( MsrPin, DigOffset );
   }

   DSP.Select( "MySineDIG", MsrPin );
//   DSP.SetClockSource( MsrPin, DSP_CLOCK_INTERNAL );
   DSP.Connect( MsrPin, DSP_TO_DUT , DSP_MODE_SE );

// ** AWG SETUP ** //
   DSP.SetGain( SrcPin, AwgRange , DSP_ANALOG_GAIN );
   DSP.SetRange( "MySine" , 1.0V );
   //DSP.SetOffsetMode( SrcPin, DSP_OFFSET_GROUND );
   DSP.SetCommonModeOffset( SrcPin, AwgOffset );

   DSP.Connect( SrcPin, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site

   TIME.StartTimer();
   DSP.Select( "MySine" , SrcPin );
   FloatS tm_sel_waveform = TIME.StopTimer();
   TIME.StartTimer();
   DSP.SetSampleRate( "MySine" , AwgFs );
   FloatS tm_set_waveform_fs = TIME.StopTimer();

// ** PREPARE ** //
   DSP.Prepare();
   TIME.Wait( 2ms );

// ** START/MEASURE ** //
   TIME.StartTimer();
   DSP.Start( SrcPin );
   FloatS tm_start_awg = TIME.StopTimer();

   DSP.SetTimeout( 100ms );
   DSP.SetInvalidMeasureValue( MsrPin, -999.9 );
 
   //DSP.DriverCommand("DUMP_STATUS"); 
 
   DSP.Start( MsrPin );  // Start the data acquisition
   TIME.Wait(2ms);
   BoolM1D dig_tmout = DSP.Wait( MsrPin );
   //dig_tmout.Print();
   
// ** READ/PROCESS ** //
   DSP.ReadWaveform( "MySineDIG" , MsrPin, rdData , simData, DSP_DATA_TYPE_ALL );

//   UnsignedM get_samples = RF.GetMeasureSamples( MsrPin );
//   //TestResult |= DLOG.Value( get_samples , ARY_SZ , ARY_SZ ,UTL_VOID, "RF.GetMeasureSamples", UTL_VOID, TestFailed, UTL_VOID);
//   TestResult |= DLOG.ValueLS( get_samples, TNUM++ );
//
//   RF.StartMeasure(MsrPin);
//    
//   BoolM rf_wait = RF.Wait(MsrPin);
//   
//   RF.ReadTimeDomain( MsrPin , RF_DATA_RAW ,rdData , simData );

   FloatM msr_pwr;
   FloatS meas_tone;

   meas_tone = if_sign*Sideband_freq;
   Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (DigFs / ARY_SZ)) ;
   if_bin = (int)Tone_over_ff ;
	
   FloatM1D spectrum(rdData.GetSize()/2+1);
   spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
   FloatM msr_vrms = spectrum[ if_bin ];
   //msr_vrms.Print();

   spectrum = CONV.VoltsTodBm( spectrum, 50. );
   
   msr_pwr = spectrum[ if_bin ];  
   msr_pwr.Print();
   
	 PLOT.Spectrum("DIG Read data", "Spectrum", "trace1", spectrum,DigFs/FloatS((double)ARY_SZ), 0.0);
	 PLOT.TimeArray("DIG Read data", "TimeDomain", "ttrace1", rdData, DigFs);

   TestResult |= DLOG.ValueLS( msr_pwr  , TNUM++ );
   TestResult |= DLOG.ValueLS( msr_vrms , TNUM++ );
   
   //DC Offset
   FloatM awg_dc = MATH.Average( rdData );
   TestResult |= DLOG.ValueLS( awg_dc , TNUM++ );
   
   
   
   
   
   
////*** Test AWG DC Offset
//   DSP.SetCommonModeOffset( SrcPin, AwgOffset+50mV );   
//   TIME.Wait(10ms);  // Why the long wait??
//   
//   DSP.Start( MsrPin );  // Start the data acquisition
//   TIME.Wait(2ms);
//   dig_tmout = DSP.Wait( MsrPin );
//   //dig_tmout.Print();
//   
//   // ** READ/PROCESS ** //
//   DSP.ReadWaveform( "MySineDIG" , MsrPin, rdData , simData, DSP_DATA_TYPE_ALL );
//
//   //DC Offset
//   FloatM awg_dc_os = MATH.Average( rdData );
//   TestResult |= DLOG.ValueLS( awg_dc_os , TNUM++ );
// 
////*** Test DIG DC Offset
//   DSP.SetCommonModeOffset( MsrPin, DigOffset-25mV );  // DIG Offset goes wrong way
//   TIME.Wait(2ms);
//   
//   DSP.Start( MsrPin );  // Start the data acquisition
//   TIME.Wait(2ms);
//   dig_tmout = DSP.Wait( MsrPin );
//   //dig_tmout.Print();
//   
//   // ** READ/PROCESS ** //
//   DSP.ReadWaveform( "MySineDIG" , MsrPin, rdData , simData, DSP_DATA_TYPE_ALL );
//
//   //DC Offset
//   FloatM dig_dc_os = MATH.Average( rdData );
//   TestResult |= DLOG.ValueLS( dig_dc_os , TNUM++ );
//
//   DSP.SetCommonModeOffset( SrcPin, AwgOffset );   
//   DSP.SetCommonModeOffset( MsrPin, DigOffset );
//
////*** Test DIG HI-Z
//   DSP.SetDUTImpedance( MsrPin, 5000.0 );  // HI-Z
//   TIME.Wait(2ms);
//
//   DSP.Start( MsrPin );  // Start the data acquisition
//   TIME.Wait(2ms);
//   dig_tmout = DSP.Wait( MsrPin );
//   //dig_tmout.Print();
//   
//   // ** READ/PROCESS ** //
//   DSP.ReadWaveform( "MySineDIG" , MsrPin, rdData , simData, DSP_DATA_TYPE_ALL );
//
//   spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
//   spectrum = CONV.VoltsTodBm( spectrum, 50. );
//   msr_pwr  = spectrum[ if_bin ];  
//
//   TestResult |= DLOG.ValueLS( msr_pwr , TNUM++ );  




  
//   printf("Check RF System");
//   int junk = system( "xmessage -b ok BRKPT" );
// 
//     
//   TIME.StartTimer();
//   RF.DisableModulation( SrcPin );
//   FloatS tm_disable_mod = TIME.StopTimer();
//
//   TIME.StartTimer();
//   RF.StopAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
//   FloatS tm_stop_awg = TIME.StopTimer();
//
//   RF.SetSource   ( SrcPin , -89.0dBm , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );
//   RF.Prepare(); 
//   
//   //RF.Terminate( SrcPin );
//   //RF.Terminate( MsrPin );
//
//   TIME.StartTimer();
//   RF.DeleteWaveform( "MySine" );
//   FloatS tm_delete_waveform = TIME.StopTimer();
//   
//   //TestResult |= DLOG.ValueLS( get_awg_freq , TNUM++);   
//   
//   if (dlog_all_ttime) {
//      TNUM = tnum_holder + 9;
////      TestResult |= DLOG.Value( tm_def_setup_src_mod, 0.0 , 1ms ,"us", "TIME Define Setup Mod Src", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_def_setup_msr    , 0.0 , 1ms ,"us", "TIME Define Setup Msr", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_res_setup        , 0.0 , 1ms ,"us", "TIME Resolve Setup", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_def_waveform     , 0.0 , 1ms ,"us", "TIME Define Waveform 32k", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_load_waveform    , 0.0 , 1ms ,"us", "TIME Load Waveform 32k", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_sel_setup        , 0.0 , 1ms ,"us", "TIME Select Setup", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_enable_modulation, 0.0 , 1ms ,"us", "TIME Enable Modulation", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_conn_awg         , 0.0 , 1ms ,"us", "TIME Connect AWG", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_sel_waveform     , 0.0 , 1ms ,"us", "TIME Select Waveform", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_set_waveform_fs  , 0.0 , 1ms ,"us", "TIME Set Waveform Fs", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_set_waveform_filter, 0.0 , 1ms ,"us", "TIME Set Waveform Filter", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_prepare          , 0.0 , 1ms ,"us", "TIME RF Prepare", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_start_awg        , 0.0 , 1ms ,"us", "TIME Start AWG", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_disable_mod      , 0.0 , 1ms ,"us", "TIME Disable Modulation", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_stop_awg         , 0.0 , 1ms ,"us", "TIME Stop AWG", UTL_VOID, TestFailed, UTL_VOID);
////      TestResult |= DLOG.Value( tm_delete_waveform  , 0.0 , 1ms ,"us", "TIME Delete Waveform 32k", UTL_VOID, TestFailed, UTL_VOID);
//
//      TestResult |= DLOG.ValueLS( FloatM(tm_def_setup_src_mod), TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_def_setup_msr)    , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_res_setup)        , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_def_waveform)     , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_load_waveform)    , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_sel_setup)        , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_enable_modulation), TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_conn_awg)         , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_sel_waveform)     , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_set_waveform_fs)  , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_set_waveform_filter), TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_prepare)          , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_start_awg)        , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_disable_mod)      , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_stop_awg)         , TNUM++);
//      TestResult |= DLOG.ValueLS( FloatM(tm_delete_waveform)  , TNUM++);
//   }

//   printf("Check BB");
//   int junk = system( "xmessage -b ok BRKPT" );
 
//   DSP.Stop( SrcPin );
//   
//   DSP.DeleteWaveform( "MySine" );
//   DSP.DeleteWaveform( "MySineDIG" );
      
   return( TestResult );

}
