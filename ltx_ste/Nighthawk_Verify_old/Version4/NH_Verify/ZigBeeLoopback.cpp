#include <Unison.h>
//#include <UnisonIncludeDiag.h>
#include "rfnhDiag.h"
#include "PlotWrapper.h"
#include "ModDemod.h"

using namespace std ;
using namespace UTL;

TMResultM ZigBeeLoopback ( PinM SrcPin, PinM MsrPin, FloatS test_freq , FloatS SrcLvl, FloatS MsrLvl ){

TMResultM   TestResult     = TM_PASS;
BoolM       TestFailed     = false;
IntS TNUM=2000;

   DLOG.Text("*******   ZigBeeLoopback.cpp  ********* ");    

   IntS         DECIMATE_BY = 4;  // Don't change this, as its not working yet
   UnsignedS    N = 2048 * DECIMATE_BY;
   UnsignedS    AWG_N = 8192;
   UnsignedS    BASE_N = 2048;
   FloatS       FS = 16MHz; //245.76MHz/2;
   FloatS       FF = FS/BASE_N;
   FloatS       IFFreq = 16MHz;  // 3/4 Fs 48MHz
   FloatS       DDC_IF = 0MHz;  // To turn off DDC set to IFFReq
   FloatS1D     iwave(AWG_N), qwave(AWG_N);
   FloatS       if_filter  = 65MHz;
   FloatS       dig_filter = 100MHz;

   FloatS       AWG_UPSAMP = 8;
   FloatS       BBFilter = 50MHz;
   
   BoolS using_ddc;
   UnsignedS sample_pts;
   UnsignedS sample_pts_real;
   if ( DDC_IF == MATH.Abs(IFFreq ) ) {
      sample_pts = N;
      sample_pts_real = sample_pts;
      using_ddc = false;
      }
   else {
      sample_pts = 2*N;
      sample_pts_real = sample_pts/2;
      using_ddc = true;
      }

//*** RF Source - Measure Modulation
StringS mod_loopback_setup = "ZIGBEE_SETUP";
   RF.DefineSetup( mod_loopback_setup , SrcPin, RF_SOURCE_MOD  );
   RF.DefineSetup( mod_loopback_setup , MsrPin, RF_MEASURE);
   RF.ResolveSetup( mod_loopback_setup );

   VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/ZigBee/zigbee_1Msps_sfd_8192_x16_i.bin",   iwave);
   VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/ZigBee/zigbee_1Msps_sfd_8192_x16_q.bin",   qwave);

   //2.5GHz use these values with filter HI
   VSA.Math.QuadraturePhaseCorrection(iwave, qwave,0.490);   //1.5 degrees according to vsa
   qwave*=MATH.Pow(FloatS(10.0), FloatS(0.065/20.0));
   //  MD_MATH.SkewIQ(iwave, qwave, 80MHz, 12ps);
//   MD_MATH.NormalizeToRss(iwave, qwave);

//   PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace1", iwave, FS);
//   PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace2", qwave, FS);

   FloatS1D iwave_upsamp ( AWG_UPSAMP * N );
   FloatS1D qwave_upsamp ( AWG_UPSAMP * N );

   iwave_upsamp = MATH.UpSample( iwave , AWG_UPSAMP , UP_SAMPLE_IDEAL );
   qwave_upsamp = MATH.UpSample( qwave , AWG_UPSAMP , UP_SAMPLE_IDEAL );   

   MD_MATH.NormalizeToRss(iwave_upsamp, qwave_upsamp);
   
//   iwave_upsamp = iwave_upsamp/1.1;
//   qwave_upsamp = qwave_upsamp/1.1;

//   PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace1us", iwave_upsamp, AWG_UPSAMP*FS);
//   PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace2us", qwave_upsamp, AWG_UPSAMP*FS);

   RF.DefineWaveform( "MyZigBee", SrcPin , AWG_UPSAMP*FS , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
   RF.LoadWaveform  ( "MyZigBee", iwave_upsamp , qwave_upsamp , RF_TONE_1 );
          
   RF.SelectSetup( mod_loopback_setup );
   RF.SetMeasureUser( MsrPin , RF_SCALAR , MsrLvl , test_freq , -IFFreq , RF_FILTER_LOW_PASS , if_filter ,
			                UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);

   //** Using DDC to DC
   if (using_ddc )
      RF.SetDigitizer( MsrPin , FS*DECIMATE_BY , DECIMATE_BY , sample_pts_real , dig_filter , RF_HIGH_PRECISION , 1 , RF_AVERAGE_UTP , 1 , IFFreq , RF_IF_FREQUENCY , DDC_IF );
   else
      RF.SetDigitizer( MsrPin , FS*DECIMATE_BY , sample_pts_real , dig_filter , RF_HIGH_PRECISION , 1 , RF_AVERAGE_UTP , 1 , false );
   
   RF.SetSource   ( SrcPin , SrcLvl , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );
   
   RF.EnableModulation( SrcPin );
   RF.ConnectAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
 
   RF.SelectWaveform             ( "MyZigBee", SrcPin  , RF_MODULATION_I_Q, RF_TONE_1);
	 RF.SetWaveformSampleRate      ( "MyZigBee", AWG_UPSAMP*FS   , RF_MODULATION_I_Q);
	 RF.SetWaveformFilterFrequency ( "MyZigBee", BBFilter, RF_MODULATION_I_Q);

   RF.Prepare();

   BoolM src_mod_state = RF.GetModulationState( SrcPin );
   TestResult |= DLOG.Value( src_mod_state , 1 , 1 ,UTL_VOID, "RF.GetModulationState ON", UTL_VOID, TestFailed, TNUM);
   //TestResult |= DLOG.ValueLS( src_mod_state, TNUM );
   
   RF.StartAWG( SrcPin , RF_MODULATION_I_Q, RF_TONE_1 );

   RF.SetTimeout( 100ms );
   TIME.Wait(10ms);

   UnsignedM get_samples = RF.GetMeasureSamples( MsrPin );
   //TestResult |= DLOG.Value( get_samples , sample_pts_real , sample_pts_real ,UTL_VOID, "RF.GetMeasureSamples", UTL_VOID, TestFailed, UTL_VOID);
   TestResult |= DLOG.ValueLS( get_samples ,  ++TNUM );

   RF.StartMeasure(MsrPin);
    
   BoolM rf_wait = RF.Wait(MsrPin);
 
   FloatM1D cap( sample_pts );
 
//   std::cout<<" IF="<<RF.GetMeasureIFFrequency( MsrPin )<<std::endl;
//   std::cout<<" LO="<<RF.GetMeasureLOFrequency( MsrPin )<<std::endl;
//
//   std::cout<<" ConverterRate="<<RF.GetDigitizerConverterRate( MsrPin )<<std::endl;
//   std::cout<<" DecimationRatio="<<RF.GetDigitizerDecimationRatio( MsrPin )<<std::endl;
//   std::cout<<" CarrierFreq="<<RF.GetDigitizerCarrier( MsrPin )<<std::endl;
//   std::cout<<" DigIF="<<RF.GetDigitizerIFFrequency( MsrPin )<<std::endl;
//   std::cout<<" NCO="<<RF.GetDigitizerLOFrequency( MsrPin )<<std::endl;
//   std::cout<<" DigPts="<<RF.GetMeasureSamples( MsrPin )<<std::endl;

   RF.ReadTimeDomain( MsrPin , RF_DATA_RAW , cap , UTL_VOID );

//   VSAPlotter::PLOT.BasicLine("Zigbee", "Capture", "cap", cap);
    
   ZigbeeEvmData results;
   VSA.ZIGBEE.Evm(cap, DDC_IF, FS, ZIGBEE_FREQ_CORR_OFF, results, false);

   TestResult |= DLOG.Value( results.evm , 0.0 , 2.0 , "%", "ZigBee_Loopback", UTL_VOID, TestFailed, UTL_VOID);
   //TestResult |= DLOG.ValueLS( results.evm , TNUM++);
   
//   printf("Check RF System");
//   int junk = system( "xmessage -b ok BRKPT" );
        
   RF.DisableModulation( SrcPin );
   RF.StopAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );

   RF.SetSource   ( SrcPin , -89.0dBm , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );
   RF.Prepare(); 
   
   //RF.Terminate( SrcPin );
   //RF.Terminate( MsrPin );

   RF.DeleteWaveform( "MyZigBee" );
     
   return( TestResult );

}
