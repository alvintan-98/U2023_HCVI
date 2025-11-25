#include <Unison.h>
#include "PlotWrapper.h"
#include "RFNHGlobals.h"
using namespace std ;
using namespace UTL;

//TMResultM AWGtoDIGLoopback ( PinM SrcPin, PinM msrPin , PinM ClkPin ){
FloatS DIGBBmeasure ( PinM msrPin , PinM srcPin , FloatS toneFreq) {

TMResultM   TestResult     = TM_PASS;
BoolM       TestFailed     = false;
IntS TNUM=4000-1;

 
#define ARY_SZ (1024*32)
IntS UTP_AVGS = 128;
FloatS DigFs=102.4MHz;
FloatM1D rdData(ARY_SZ);
FloatM1D simData(ARY_SZ);

FloatS BBFilter = 50MHz;
FloatS ffreq = DigFs / ARY_SZ;
FloatS Sideband_freq = ffreq* MATH.Round(toneFreq / ffreq);
//FloatS Sideband_freq = ffreq* MATH.Round(1MHz / ffreq);

IntS tone_bin=2;
FloatS1D i_ary( ARY_SZ );
FloatS DigRange = 0.5V;
FloatS DigOffset = 0.0V;
FloatS DIG_Z0 = 50.0 ;  //Dig Impedance

IntS if_bin;

IntS tnum_holder = TNUM;

IntS i_bin;
IntS if_bin2;
FloatS if_sign;

  //RF.SetSourceDutClk( ClkPin, -15dBm, 4MHz );

   //RF.Initialize( RF_INITIALIZE_FULL );

    if(!SYS.TesterSimulated()) {
        DSP.Initialize( msrPin );
    }
   i_bin     = 1;
   if_bin2   = 0;
   if_sign   = 1.0;
   
//   tone_bin = MD_MATH.BinNumberReal( Sideband_freq , AwgFs , ARY_SZ ); //katie removed
   //FloatS Tone_over_ff = MATH.Round(MATH.Abs(Sideband_freq) / (DigFs / ARY_SZ)) ;
  FloatS Tone_over_ff = CalculateBin(ARY_SZ, DigFs,Sideband_freq);
   
   
   tone_bin = (int)Tone_over_ff ;
   
// ** DIGITIZER SETUP ** //
   DSP.DefineWaveform( "MySineDIG", msrPin );

   DSP.SetSampleRate( "MySineDIG" , DigFs );
   DSP.SetDecimationRatio( "MySineDIG", 1 ); //  Needed for now...
   DSP.SetPoints    ( "MySineDIG", ARY_SZ );
   DSP.SetUTPAveraging("MySineDIG",UTP_AVGS);
   DSP.SetDUTImpedance( msrPin, DIG_Z0 );
 //  DSP.SetDUTImpedance( msrPin, 100000000.0 );  //James was here

   DSP.SetRange( "MySineDIG", DigRange );
   if ( DigOffset == 0.0 ) {
      DSP.SetOffsetMode( msrPin, DSP_OFFSET_GROUND );
      DSP.SetCommonModeOffset( msrPin, DigOffset );
   }
   else {
      DSP.SetOffsetMode( msrPin, DSP_OFFSET_INTERNAL );
      DSP.SetCommonModeOffset( msrPin, DigOffset );
   }

   DSP.Select( "MySineDIG", msrPin );
//   DSP.SetClockSource( msrPin, DSP_CLOCK_INTERNAL );
   DSP.Connect( msrPin, DSP_TO_DUT , DSP_MODE_SE );

// ** PREPARE ** //
   DSP.Prepare();
   TIME.Wait( 2ms );

// ** START/MEASURE ** //
   TIME.StartTimer();
   //DSP.Start( SrcPin );
   FloatS tm_start_awg = TIME.StopTimer();

   DSP.SetTimeout( 100ms );
   DSP.SetInvalidMeasureValue( msrPin, -999.9 );
 
   //DSP.DriverCommand("DUMP_STATUS"); 
 
   DSP.Start( msrPin );  // Start the data acquisition
   TIME.Wait(2ms);
   BoolM1D dig_tmout = DSP.Wait( msrPin );
   //dig_tmout.Print();
   
// ** READ/PROCESS ** //
   DSP.ReadWaveform( "MySineDIG" , msrPin, rdData , simData, DSP_DATA_TYPE_ALL );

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
  // msr_pwr.Print();
   
	 PLOT.Spectrum("DIG Read data", "Spectrum", "trace1", spectrum,DigFs/FloatS((double)ARY_SZ), 0.0);
	 PLOT.TimeArray("DIG Read data", "TimeDomain", "ttrace1", rdData, DigFs);

   //TestResult |= DLOG.ValueLS( msr_pwr  , TNUM++ );
   //TestResult |= DLOG.ValueLS( msr_vrms , TNUM++ );
   
   //DC Offset
/**************************************************************************
   FloatM awg_dc = MATH.Average( rdData );
   TestResult |= DLOG.ValueLS( awg_dc , TNUM++ );
***************************************************************************/     

 
   return( msr_pwr[SITE_1] );   
   //return( TestResult );

}


IntS CalculateBin (int N, double Fs, FloatS Ftone)	/*	Number of Samples, Sampling Frequency (kHz), Desired Tone Frequency (kHz) */
{
	int    M;										/*	Output Bin Number */
	double Mtemp, M_local;
	int    NyqRegion = 1;							/*	0< Region1 <F2/2 ,  Fs/2<Region2<1Fs; 
														Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs; 
														2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
														3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs; */

	
	M_local =  (Ftone *(double)(N))/Fs;			/*	calculate fractional M: */
	M  =  (int)(M_local + 0.5);						/*	round to get an integer value for M: */
	Mtemp = M;

	Ftone = ((double) (M)) * Fs / ((double) N);	/*	calculate actual bin tone */
	while (Mtemp > (N/2))
	{
		Mtemp = N - Mtemp;
		NyqRegion = NyqRegion + 1;
		if (Mtemp<0)
		{
			Mtemp = (Mtemp * (-1));
		}
	}           
	M = (int)Mtemp;
	return M;
}
