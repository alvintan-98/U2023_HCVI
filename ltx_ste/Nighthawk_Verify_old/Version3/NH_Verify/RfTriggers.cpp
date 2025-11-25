#include <Unison.h>
#include <UnisonIncludeDiag.h>
#include "PlotWrapper.h"
#include "rfnhDiag.h"
//#include "ModDemodMath.h"

using namespace std ;
using namespace UTL;

TMResultM RfTriggers ( PinM SrcPin, PinM MsrPin, FloatS test_freq, FloatS test_level)
{

   TMResultM   TestResult     = TM_PASS;
   BoolM       TestFailed     = false;

   //*** RF Source to Measure CW Loopback
   StringS cw_loopback_setup = "TRIG_LOOPBACK";
   #define ARY_SZ (1024*32)
   #define RF_WAIT (2ms)
   IntS UTP_AVGS            = 1;
   FloatS samplerate        = 102.4e6;
   FloatS loOffset          = -1.0*(samplerate/ARY_SZ)*MATH.Round(41MHz / (samplerate/ARY_SZ));
   FloatS if_filter         = 1.5* MATH.Abs(loOffset);
   FloatS dig_filter        = 100MHz;
   IntS if_bin              = MATH.Round(MATH.Abs(loOffset) / (samplerate/ARY_SZ));
   FloatM1D                 rdData(ARY_SZ);
   FloatM1D                 simData(ARY_SZ);
   FloatM                   msr_pwr;
   FloatM                   rf_msr_cf;
   FloatM1D                 msr_pwr_m1d;
   FloatM1D                 rf_msr_cf_m1d;
   FloatM1D                 spectrum(rdData.GetSize()/2+1);
   BoolM                    rf_wait;
   bool                     first_rerange=false;
   SiteIter                 site_iter=ActiveSites.Begin();

   FloatS awgFs             = 102.4MHz;
   IntS AWG_SZ              = 32*1024;
   FloatS awg_utp           = AWG_SZ / awgFs;

   FloatS1D i_ary( AWG_SZ );
   FloatS1D q_ary( AWG_SZ );

   DLOG.Text("*******   RfTriggers.cpp  ********* ");    
   
   RF.Initialize();
   awg_utp.Print();
   awg_utp.Print();

//   //**  Need to add this shit to fix the DIG sample size <16 bug... why?
//   // BELOW
//   RF.DefineSetup   ( cw_loopback_setup , MsrPin, RF_MEASURE);
//   RF.ResolveSetup  ( cw_loopback_setup );   
//   RF.SelectSetup   ( cw_loopback_setup );
//   RF.SetMeasureUser( MsrPin , RF_SCALAR , 0.0dBm , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter ,
//			                UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
//   RF.SetDigitizer  ( MsrPin , samplerate , ARY_SZ , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);
//   RF.Prepare();
//
//   RF.DeleteSetup   ( cw_loopback_setup );
//   //**  Need to add this shit to fix the DIG sample size <16 bug... why?
  
   RF.DefineSetup   ( cw_loopback_setup , SrcPin, RF_SOURCE_MOD );
   RF.DefineSetup   ( cw_loopback_setup , MsrPin, RF_MEASURE);
   RF.ResolveSetup  ( cw_loopback_setup );
          
   i_ary = 0.0;
   IntS counter;
    for ( counter= 1*AWG_SZ/8; counter <1*AWG_SZ/4; ++counter )
    {
        i_ary[counter] = 1.0;
 //  for ( counter= 3*AWG_SZ/8; counter <1*AWG_SZ/2; counter++ )
 //     i_ary[counter] = 1.0;
        q_ary = 0.0;
	 //PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace1", i_ary, awgFs);
	 //PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace2", q_ary, Fsamp);
    }
    
   RF.DefineWaveform            ( "MyPulse", SrcPin , awgFs , 50MHz, RF_MODULATION_I_Q ,RF_TONE_1 );
   RF.LoadWaveform              ( "MyPulse", i_ary , q_ary , RF_TONE_1 );

   RF.SelectSetup               ( cw_loopback_setup );
   RF.SetMeasureUser            ( MsrPin , RF_SCALAR , test_level , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter , UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);

   RF.SetDigitizer              ( MsrPin , samplerate , ARY_SZ , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);

   RF.EnableModulation           ( SrcPin );
   RF.ConnectAWG                 ( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
 
   RF.SelectWaveform             ( "MyPulse", SrcPin  , RF_MODULATION_I_Q, RF_TONE_1);
	 RF.SetWaveformSampleRate      ( "MyPulse", awgFs   , RF_MODULATION_I_Q);
	 RF.SetWaveformFilterFrequency ( "MyPulse", 50MHz   , RF_MODULATION_I_Q);

   FloatM rf_if_cf                =     RF.GetMeasureIFGain( MsrPin );
   rf_msr_cf                      = 1.0*RF.GetMeasureRFGain( MsrPin );
   rf_msr_cf_m1d = rf_msr_cf;

//
//   if_bin = MD_MATH.BinNumberReal ( loOffset , samplerate , ARY_SZ ); 
//

   RF.SetSource                   ( SrcPin , test_level , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );

   RF.ConnectTrigger             ( MsrPin, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_RISING );
//   RF.SetEnvelopeTriggerLevel    ( MsrPin, 0.1, 1);

   RF.Prepare();

   RF.SetTimeout( 10ms );
   TIME.Wait(RF_WAIT);

   RF.StartAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
   RF.StartMeasure( MsrPin );

//     if ( 1 )
//     {
//         printf("Check Spec An");
//         int junk = system( "xmessage -b ok BRKPT after dig" );
//         RF.SetQuietMode( true );
//      } 
       
//   RF.StartAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
   TIME.Wait( 100ms );  //Should check for timeout

   RF.ReadTimeDomain( MsrPin , RF_DATA_RAW ,rdData , simData );
	
   IntS SLICE_SZ    = 1024;
   FloatM1D rdSlice = rdData.Slice( 0, SLICE_SZ-1 );

//
//   if_bin = MD_MATH.BinNumberReal( loOffset , samplerate , SLICE_SZ ); 
//

	 spectrum = MATH.Sqrt((MATH.PowerFFT(rdSlice)+1e-18)/2.0);
	 spectrum = CONV.VoltsTodBm( spectrum, 50. ) + rf_msr_cf + rf_if_cf;
    
//	 spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
//	 spectrum = CONV.VoltsTodBm( spectrum, 50. ) + rf_msr_cf + rf_if_cf;

 	 PLOT.Spectrum ("DIG Read data", "Spectrum",   "trace1",  spectrum,samplerate/FloatS((double)SLICE_SZ), 0.0);
 	 PLOT.TimeArray("DIG Read data", "TimeDomain", "ttrace1", rdData, samplerate);
 	 PLOT.TimeArray("DIG Read data", "TimeDomain", "strace1", rdSlice, samplerate);

   msr_pwr = spectrum[ if_bin ];
    
   TestResult |= DLOG.Value( msr_pwr , test_level -3.0 , test_level +3.0 ,"dBm", "RF Envelope Trigger", UTL_VOID, TestFailed, UTL_VOID);

//   UnsignedM awg_interp = RF.GetAWGInterpolationRatio( SrcPin, RF_MODULATION_I_Q );

   //** Check the status of the trigger
   UnsignedM env_trig_skew;
   RF.ReadDigitizerTriggerSkew( MsrPin, env_trig_skew );
   //env_trig_skew.Print();
    
   RF.SetSource   ( SrcPin , -100.0dBm , 33MHz , RF_PERFORMANCE_HIGH_LINEARITY );

   RF.DeleteWaveform( "MyPulse" );
   RF.DisconnectTrigger( MsrPin, DSP_TRIGGER_START);
   
   RF.DisableModulation( SrcPin );
   
   return( TestResult );

}
