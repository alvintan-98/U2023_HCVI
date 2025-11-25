#include <Unison.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "PlotWrapper.h"
#include "rfnhDiag.h"

using namespace std ;
using namespace UTL;


void Normalize_to_rss_S1D (FloatS1D &array_1, FloatS1D &array_2);

TMResultM RfSource2Tone ( PinM SrcPin, PinM MsrPin ){

SbType which_sideband = DSB;

FloatS offset_if = 1.0;  // 0 = FALSE; 1 = TRUE

TMResultM   TestResult     = TM_PASS;
BoolM       TestFailed     = false;
IntS TNUM=200;

FloatS test_freq  = 2.45GHz;
FloatS test_level = -30.0dBm;

   DLOG.Text("*******   SourceIP3.cpp  ********* ");    

#define ARY_SZ (1024*32)
//** DIG SETUP
IntS UTP_AVGS = 1;
FloatS DigFs=81.92MHz;
FloatS FresDig = DigFs/ARY_SZ;
FloatS loOffset = 1.0*(FresDig)*MATH.Round(21MHz / (FresDig))+ FresDig;
FloatS if_filter=1.5* MATH.Abs(loOffset);
FloatS dig_filter=65MHz;
IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (DigFs/ARY_SZ));
FloatM1D rdData(ARY_SZ);
FloatM1D simData(ARY_SZ);

//** AWG SETUP
FloatS AwgFs = 2.0*DigFs;
FloatS BBFilter = 50MHz;
FloatS ffreq = AwgFs / ARY_SZ;
FloatS Sideband_freq = ffreq*MATH.Round(1MHz / ffreq);
IntS tone_bin=2;
FloatS1D i_ary( ARY_SZ );
FloatS1D q_ary( ARY_SZ );
FloatS offset_if_by = ffreq*MATH.Round(47MHz / ffreq) * offset_if ;

IntS tnum_holder = TNUM;

//*** RF Source - Measure Modulation

StringS mod_loopback_setup = "MOD_SETUP";
   RF.DefineSetup( mod_loopback_setup , SrcPin, RF_SOURCE_MOD  );
   RF.DefineSetup( mod_loopback_setup , MsrPin, RF_MEASURE); 
   RF.ResolveSetup( mod_loopback_setup );

IntS i_bin;
IntS q_bin;
IntS if_bin2;
FloatS if_sign;
FloatS sb_corr;

   switch (which_sideband)
   {
      case USB:
         i_bin     = 1;
         q_bin     = 0;
         if_bin2   = 0;
         if_sign   = 1.0;
         sb_corr   = 0.0dB;
         break;
      case LSB:
         i_bin     = 0;
         q_bin     = 1;
         if_bin2   = 0;
         if_sign   = -1.0;
         sb_corr   = 0.0dB;
         break;
      case CW:
         i_bin     = 0;
         q_bin     = 0;
         if_sign   = 0.0;
         sb_corr   = 0.0dB;
         break;
      case DSB:
         i_bin     = 1;
         q_bin     = 1;
         if_sign   = 1.0;
         sb_corr   = 3.0dB;
         break;
      default:
         i_bin     = 1;
         q_bin     = 1;
         if_sign   = 1.0;
         sb_corr   = 3.0dB;
        break;
   }
   
   FloatS Tone_over_ff = MATH.Round(MATH.Abs(Sideband_freq) / (AwgFs / ARY_SZ)) ;
   tone_bin = (int)Tone_over_ff ;

   FloatS1D i_ary_load( ARY_SZ );
   FloatS1D q_ary_load( ARY_SZ );

   FloatS1D complex_ary( ARY_SZ * 2 );
   
   if ( which_sideband == CW )
   {
      i_ary_load = 1.0;
      q_ary_load = 1.0;
   }
   else {
      if ( offset_if == 0.0 ) {

//         complex_ary = 0.0;
//         complex_ary[ 2*tone_bin ] = 1.0;
//         
//         complex_ary = MATH.InverseComplexFFT( complex_ary );
//         VP.Pick( complex_ary, 0, 2, i_ary , 0 , 1 , ARY_SZ );
//         VP.Pick( complex_ary, 1, 2, q_ary , 0 , 1 , ARY_SZ );
//
//      i_ary_load = i_ary ;
//      q_ary_load = q_ary ;

         i_ary = 0.0;
         i_ary[ 2*tone_bin+ i_bin ] = 1.0;

         q_ary = 0.0;
         q_ary[ 2*tone_bin+ q_bin ] = 1.0;

         i_ary_load = MATH.InverseFFT( i_ary );
         q_ary_load = MATH.InverseFFT( q_ary );
        
      }
      else {
         q_bin = 0;
         Tone_over_ff = MATH.Round(MATH.Abs(offset_if_by) / (AwgFs / ARY_SZ)) ;
         IntS offset_tone_bin = (int)Tone_over_ff ;
         
         FloatS1D i_ary_load2( 2*ARY_SZ );
         i_ary_load2 = 0.0;
         i_ary_load2[ 2*(offset_tone_bin + tone_bin)+ i_bin ] = 1.0;
         i_ary_load2[ 2*(offset_tone_bin - tone_bin)+ i_bin ] = 1.0;
         
         i_ary_load2 = MATH.InverseComplexFFT( i_ary_load2 );
         
         IntS picker;
         for ( picker = 0; picker < ARY_SZ; ++picker ){
           i_ary_load[ picker ] = i_ary_load2[ 2*picker ];
           q_ary_load[ picker ] = i_ary_load2[ 2*picker+1 ];
         }

      }

   }

   i_ary = MATH.FFT( i_ary_load );
   q_ary = MATH.FFT( q_ary_load ); 
   
   Normalize_to_rss_S1D (i_ary_load, q_ary_load );

//	 PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace1", i_ary_load, AwgFs);
//	 PLOT.TimeArray("AWG Load data", "TimeDomain", "ttrace2", q_ary_load, AwgFs);
//
//	 PLOT.Spectrum("AWG Load data" , "Spec", "i_load", i_ary, ffreq, 0.0 );
//	 PLOT.Spectrum("AWG Load data" , "Spec", "q_load", q_ary, ffreq, 0.0 );

   RF.DefineWaveform( "MySine", SrcPin , AwgFs , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
   RF.LoadWaveform  ( "MySine", i_ary_load , q_ary_load , RF_TONE_1 );
   
   i_ary_load = 0.0;
   RF.DefineWaveform( "MyNull", SrcPin , AwgFs , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
   RF.LoadWaveform  ( "MyNull", i_ary_load , i_ary_load , RF_TONE_1 );
          
   RF.SelectSetup( mod_loopback_setup );
   
   RF.SetMeasureUser( MsrPin , RF_SCALAR , test_level+6.0dB , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter ,
			                UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
   RF.SetDigitizer( MsrPin , DigFs , ARY_SZ , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);

   sb_corr = sb_corr + 3.0dB*offset_if;
   RF.SetSource   ( SrcPin , test_level+sb_corr , test_freq-offset_if_by , RF_PERFORMANCE_HIGH_LINEARITY );
   
   RF.EnableModulation( SrcPin );
   RF.ConnectAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
 
   RF.SelectWaveform             ( "MySine", SrcPin  , RF_MODULATION_I_Q, RF_TONE_1);
	 RF.SetWaveformSampleRate      ( "MySine", AwgFs   , RF_MODULATION_I_Q);
	 RF.SetWaveformFilterFrequency ( "MySine", BBFilter, RF_MODULATION_I_Q);

   RF.Prepare();

   RF.StartAWG( SrcPin , RF_MODULATION_I_Q, RF_TONE_1 );

   RF.SetTimeout( 100ms );
   TIME.Wait(2ms);

   RF.StartMeasure(MsrPin);
    
   BoolM rf_wait = RF.Wait(MsrPin);
   
   RF.ReadTimeDomain( MsrPin , RF_DATA_RAW ,rdData , simData );

FloatM msr_pwr;
FloatM unwanted_pwr;
FloatM imd3_l;
FloatM imd3_u;
FloatM rf_msr_cf;
FloatM if_msr_cf;
FloatM1D msr_pwr_m1d;
FloatM1D rf_msr_cf_m1d;
FloatS meas_tone;
FloatS meas_tone2;
FloatS imd3_upper;
FloatS imd3_lower;
IntS unwanted_bin;
IntS imd3_l_bin;
IntS imd3_u_bin;

   rf_msr_cf = RF.GetMeasureRFGain( MsrPin );
   if_msr_cf = RF.GetMeasureIFGain( MsrPin );

   meas_tone = if_sign*Sideband_freq - loOffset;
   Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (DigFs / ARY_SZ)) ;
   if_bin = (int)Tone_over_ff ;

   meas_tone2 = -1.0*if_sign*Sideband_freq + loOffset;
   Tone_over_ff = MATH.Round(MATH.Abs(meas_tone2) / (DigFs / ARY_SZ)) ;
   unwanted_bin = (int)Tone_over_ff ;

   imd3_lower = -3.0*if_sign*Sideband_freq - loOffset;
   Tone_over_ff = MATH.Round(MATH.Abs(imd3_lower) / (DigFs / ARY_SZ)) ;
   imd3_l_bin = (int)Tone_over_ff ;

   imd3_upper = 3.0*if_sign*Sideband_freq + loOffset;
   Tone_over_ff = MATH.Round(MATH.Abs(imd3_upper) / (DigFs / ARY_SZ)) ;
   imd3_u_bin = (int)Tone_over_ff ;

//   printf( "Sideband Bin: ");
//   if_bin.Print();
//   unwanted_bin.Print();
//   imd3_l_bin.Print();
//   imd3_u_bin.Print();
	
   FloatM1D spectrum(rdData.GetSize()/2+1);
   spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
   spectrum = CONV.VoltsTodBm( spectrum, 50. ) + rf_msr_cf + if_msr_cf;
   
   rf_msr_cf_m1d = rf_msr_cf;
   msr_pwr       = spectrum[ if_bin ];
   unwanted_pwr  = spectrum[ unwanted_bin ];
   imd3_l        = spectrum[ imd3_l_bin ];
   imd3_u        = spectrum[ imd3_u_bin ];

   TestResult |= DLOG.Value( msr_pwr , test_level -6.0 , test_level +3.0 ,"dBm", "SB1", UTL_VOID, TestFailed, UTL_VOID);
   TestResult |= DLOG.Value( unwanted_pwr , test_level -6.0 , test_level +3.0 ,"dBm", "SB2", UTL_VOID, TestFailed, UTL_VOID);
   TestResult |= DLOG.Value( imd3_l , test_level -100.0 , test_level -40.0 ,"dBm", "IM3L", UTL_VOID, TestFailed, UTL_VOID);
   TestResult |= DLOG.Value( imd3_u , test_level -100.0 , test_level -40.0 ,"dBm", "IM3U", UTL_VOID, TestFailed, UTL_VOID);
    
	 PLOT.Spectrum("DIG Read data", "Spectrum", "trace1", spectrum,DigFs/FloatS((double)ARY_SZ), 0.0);
	 PLOT.TimeArray("DIG Read data", "TimeDomain", "ttrace1", rdData, DigFs);

   printf("Breakpoint");
   int msg = system( "xmessage -b ok BRKPT" );
     
   RF.DisableModulation( SrcPin );
   RF.StopAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );

   RF.SetSource   ( SrcPin , -100.0dBm , 80MHz , RF_PERFORMANCE_HIGH_LINEARITY ); 
   
   RF.DeleteWaveform( "MySine" );
            
   return( TestResult );

}

void Normalize_to_rss_S1D (FloatS1D &array_1, FloatS1D &array_2) 
{       // use Normalize_to_rss instead        
        FloatS1D  rss_array = MATH.Sqrt(array_1 * array_1 + array_2 * array_2);    
        FloatS    max_value = MATH.Max(rss_array);
        if ( max_value > 0 ) 
        {
                array_1 = array_1/max_value;
                array_2 = array_2/max_value;
        }
}
