//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestNhLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-03 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS    S   (double v1)                                   { FloatS    v;      v = v1;                                                                                 return v; }
StringS1D S1D (const char* v1)                              { StringS1D v(1);   v[0] = v1;                                                                              return v; }
StringS1D S1D (const char* v1, const char* v2)              { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }
FloatM    M   (double v1, double v2)                        { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
BoolM1D   M1D (bool   v1, bool   v2)                        { BoolM1D   v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2)                        { FloatM1D  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2, double v3, double v4)  { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }

template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

extern void EV_BreakPoint(const char* breakPointName);

bool DEBUG_FLAG = true;
bool BREAK_FLAG = true;
#define dcout if (DEBUG_FLAG) cout
#define dbreak(a) if (BREAK_FLAG) EV_BreakPoint(a);

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//PinML pinmh1;
//PinML pinhf1;


PinML nhPinML;
PinML nhnPinML;
PinML dighrPinML;
PinML nhclkPinML;
PinML nhclknPinML;
PinM nh_port;

PinML RFNH_Pin1;
PinML RFNH_Pin2;
PinM SrcPin;
PinM MsrPin;

void SetupAwgWaveform(StringS waveName,PinML awgPin,UnsignedS loopCount, DSPFilterTypeS filter, FloatM filterFreq, 
										FloatM range, UnsignedS points, FloatM sampleRate)
{
	DSP.DefineWaveform     (waveName, awgPin);
	DSP.SetLoopCount       (waveName, loopCount);
	DSP.SetFilter          (waveName, DSP_FILTER_BYPASS, filterFreq);
	DSP.SetRange           (waveName, range);
	DSP.SetPoints          (waveName,points);	  
	DSP.SetSampleRate      ("AwgWave", sampleRate);
}


TEST(Pins)
{

    // display test
    printf("##### Pins ########################################################\n");

    nhPinML = "nhP1";
    CHECK(nhPinML.Valid());

    nhclkPinML = "nh_clk";
    CHECK(nhclkPinML.Valid());

}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Output clocks
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TEST(Output_clocks)
//     {
//     // display test
//     printf("##### Output clocks #############################################\n");

//     enum {CLK_MODE_TYPES = 3};

//     CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_OFF};
//     double     freq_vals[CLK_MODE_TYPES] = {5e6, 5e7, 15e7};
//     double     level_vals[CLK_MODE_TYPES] = {1.5, 1.0, 0.5};

//     nhclkPinML = "nh_clk";

//     FloatM1D setfreqM1D (nhclkPinML.GetNumPins(), 1e6 );
//     FloatM1D setlevelM1D (nhclkPinML.GetNumPins(), 0.0);
//     ClockModeM1D setmodeM1D(nhclkPinML.GetNumPins(), CLOCK_MODE_SINE);

//     FloatM1D getfreq;
//     FloatM1D getlevel;
//     ClockModeM1D getmode;

//     for (int i = 0; i < CLK_MODE_TYPES; i++)
//         {
//         // Set to sine mode
//         setmodeM1D  = mode_types[i];
//         setlevelM1D = level_vals[i];
//         setfreqM1D  = freq_vals[i];
//         std::cout << "Set - Freq: " << setfreqM1D << " Level: " << setlevelM1D << " Mode: " << setmodeM1D<< std::endl;
//         CLOCK.Set (nhclkPinML, setfreqM1D, setmodeM1D, setlevelM1D);

//         EV_BreakPoint("Nh Clock Test");     
//         std::cout << "Disconnecting clock: " << std::endl;

//         CLOCK.Disconnect(nhclkPinML);

//         EV_BreakPoint("Nh Clock Disconnect Test");     

//         // clock frequency
//         getfreq = CLOCK.GetFrequency(nhclkPinML);
//         CHECK(CLOCK.GetFrequency(nhclkPinML) == setfreqM1D);
//         std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
//         // clock level
//         getlevel = CLOCK.GetLevel(nhclkPinML);
//         CHECK(CLOCK.GetLevel(nhclkPinML) == setlevelM1D);
//         std::cout << "Get Level PostSet for Clk P " << getlevel << std::endl;
//         }    

//     }


// TEST(WT_Test)
// {
//     nh_port = "nh_clk";
//     // nh_port = "nhP";
// 	FloatM nh_power_lvl = 1.0;                 
// 	FloatS nh_wait_time = 1.0;
// 	FloatM nh_frequency = 5e6;
//     FloatM getfreq;
//     FloatM getlevel;
//     ClockModeM getmode;

// 	FloatM          nh_power_lvl_offset = 0.0;
//     // ProfileTT::SnapProfileTTimeDetail("Clk_GetCalfactor");

//     // FloatM1D  nh_power_level          = nh_power_lvl;
//     // Sites           SavedSites      = ActiveSites;
//     // SiteIter        site_iter       = SavedSites.Begin();
//     // for (; !site_iter.End(); ++site_iter) // Please Change to use one line
//     // {
//     //     nh_power_level[*site_iter]  = nh_power_lvl + nh_power_lvl_offset[*site_iter];
//     // }

//     CLOCK.Connect           (nh_port);

//     CLOCK.Set               (nh_port, nh_frequency, CLOCK_MODE_SQUARE, nh_power_lvl );
   
//     TIME.Wait               (nh_wait_time);                
// 	getfreq = CLOCK.GetFrequency(nh_port);
// 	getlevel = CLOCK.GetLevel(nh_port);
// 	std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
// 	std::cout << "Get Level PostSet for Clk P " << getlevel << std::endl;

//     printf("RF.LjcCheck:           \n");

// }




using namespace std ;
using namespace UTL;

enum SbType{ USB, LSB, CW };
#define  ary_sz (1024*32)

FloatS1D i_ary_load( ary_sz );
FloatS1D q_ary_load( ary_sz );
FloatS Tone_over_ff;

FloatS CreateModulationWaveform(SbType which_sideband,FloatS Sideband_freq, FloatS Fsamp, IntS tone_bin){
IntS i_bin;
IntS q_bin;
IntS if_bin2;
FloatS if_sign;
FloatS1D i_ary( ary_sz );
FloatS1D q_ary( ary_sz );


   switch (which_sideband)
   {
      case USB:
         i_bin     = 1;
         q_bin     = 0;
         if_bin2   = 0;
         if_sign   = 1.0;
         break;
      case LSB:
         i_bin     = 0;
         q_bin     = 1;
         if_bin2   = 0;
         if_sign   = -1.0;
         break;
      case CW:
         i_bin     = 0;
         q_bin     = 0;
         if_sign   = 0.0;
         break;
     default:
         i_bin     = 1;
         q_bin     = 1;
         if_sign   = 1.0;
         break;
   }
   
   Tone_over_ff = MATH.Round(MATH.Abs(Sideband_freq) / (Fsamp / ary_sz)) ;
   tone_bin = (int)Tone_over_ff ;

   
   if ( which_sideband == CW )
   {
      i_ary_load = 1.0;
      q_ary_load = 1.0;
   }
   else {
      i_ary = 0.0;
      i_ary[ 2*tone_bin+ i_bin ] = 1.0;

      q_ary = 0.0;
      q_ary[ 2*tone_bin+ q_bin ] = 1.0;
      //q_ary[ tone_bin+ 0 ] = 1.0;
      
      i_ary_load = MATH.InverseFFT( i_ary );
      q_ary_load = MATH.InverseFFT( q_ary );

      i_ary = MATH.FFT( i_ary_load );
      q_ary = MATH.FFT( q_ary_load );
   }
   return if_sign;
}

/* *****************************************************
* RfModulationLoopback
********************************************************/
TEST (RfMod)
{

  SrcPin = "nhP1";
  MsrPin = "nhP2";

SbType which_sideband = LSB;//USB;
int testResult     = TM_PASS;
 int fail = 0;
 int log = 0;



FloatS test_freq = 2.45 GHz;
FloatS test_level = -18.0 dBm;
IntS UTP_AVGS = 1;
FloatS samplerate=102.4 MHz;
FloatS loOffset = -1.0*(samplerate/ary_sz)*MATH.Round(41 MHz / (samplerate/ary_sz));
FloatS if_filter=1.5* MATH.Abs(loOffset);
FloatS dig_filter=100 MHz;
IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ary_sz));

FloatM1D rdData(ary_sz);
FloatM1D simData(ary_sz);

FloatS Fsamp = 102.4 MHz/1.;
FloatS BBFilter = 50 MHz;
FloatS ffreq = Fsamp / ary_sz;
FloatS Sideband_freq = ffreq*320.;
IntS tone_bin=2;
IntS if_bin2=0;
FloatS if_sign;
     

	EV_BreakPoint("RF Mod 0");     

	if(SrcPin == UTL_VOID)
	  {
	  printf("##### RfModulationmTest  #############  \n");
	  printf("--------SrcPin is VOID. Aborting test\n");
	  return;
	  }
	else if(!SrcPin.Valid()){
		printf("##### RfModulationmTest  #############  \n");
		printf("-------- SrcPin is not valid. Aborting test\n");
		return;
	}

	if(MsrPin == UTL_VOID){
		printf("##### RfModulationmTest  #############  \n");
		printf("--------MsrPin is VOID. Aborting test\n");
		return;
	}else if(!MsrPin.Valid()){
		printf("##### RfModulationmTest  #############  \n");
		printf("-------- MsrPin is not valid. Aborting test\n");
		return;
	}

	EV_BreakPoint("RF Mod 1");     

	printf("##### RfModulationmTest  #############  ");
	SrcPin.Print();
	
	RF.DefineSetup( "MOD_SETUP" , SrcPin, RF_SOURCE_MOD  ); 
	RF.DefineSetup( "MOD_SETUP" , MsrPin, RF_MEASURE);
	RF.ResolveSetup( "MOD_SETUP" );

	if_sign =CreateModulationWaveform(which_sideband,Sideband_freq, Fsamp, tone_bin);

  RF.DefineWaveform( "MySine", SrcPin , Fsamp , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
  RF.LoadWaveform  ( "MySine", i_ary_load , q_ary_load , RF_TONE_1 );
      
  //i_ary_load = 0.0;
          
  RF.SelectSetup( "MOD_SETUP" );
   
  RF.SetMeasureUser( MsrPin , RF_SCALAR , test_level , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter ,
			                UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
  RF.SetDigitizer( MsrPin , samplerate , ary_sz , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);
  RF.SetSource   ( SrcPin , test_level , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );
   
  RF.EnableModulation( SrcPin );
  RF.ConnectAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
   
	EV_BreakPoint("RF Mod 2");     
 
	RF.SelectWaveform             ( "MySine", SrcPin  , RF_MODULATION_I_Q, RF_TONE_1);
	RF.SetWaveformSampleRate      ( "MySine", Fsamp   , RF_MODULATION_I_Q);
	RF.SetWaveformFilterFrequency ( "MySine", BBFilter, RF_MODULATION_I_Q);
	RF.SetWaveformLoopCount("MySine",0,RF_MODULATION_I_Q,RF_TONE_1);

  RF.Prepare();
  RF.StartAWG( SrcPin , RF_MODULATION_I_Q, RF_TONE_1 );
  TIME.Wait(20e-3);

	EV_BreakPoint("RF Mod 3");     

  RF.SetTimeout( ary_sz * 1/Fsamp * 2 );

  RF.StartMeasure(MsrPin);
  BoolM rf_wait = RF.Wait(MsrPin);
  // CHECK(0, rf_wait, "RfModulation: Wait timeout",__LINE__);
   
  // RF.ReadTimeDomain( MsrPin , RF_DATA_RAW ,rdData , simData );

FloatM msr_pwr;
FloatM rf_msr_cf;
FloatM if_msr_cf;
FloatM1D msr_pwr_m1d;
FloatM1D rf_msr_cf_m1d;
FloatS meas_tone;

  if_msr_cf = 0.0;
  RF.ReadCalFactorsRF( MsrPin , rf_msr_cf );

  meas_tone = if_sign*Sideband_freq - loOffset;
  Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (samplerate / ary_sz)) ;
  if_bin = (int)Tone_over_ff ;

  FloatS unwanted_tone = -1.0*if_sign*Sideband_freq - loOffset;
  Tone_over_ff = MATH.Round(MATH.Abs(unwanted_tone) / (samplerate / ary_sz)) ;
  if_bin2 = (int)Tone_over_ff ;

FloatM1D spectrum(rdData.GetSize()/2+1);
  spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
  spectrum = CONV.VoltsTodBm( spectrum, 50. ) + rf_msr_cf + if_msr_cf;
   
	// PLOT.Spectrum("RfModulation", "Spectrum2", "trace3", spectrum,samplerate/FloatS((double)ary_sz), 0.0);
	// PLOT.TimeArray("RfModulation", "Digitized Data", "ttrace1", rdData, samplerate);
   
  rf_msr_cf_m1d = rf_msr_cf;
  msr_pwr = spectrum[ if_bin ];  
FloatM msr_pwr_unwanted = spectrum[ if_bin2 ];
   
/*float pwr_target;
float pwr_unwanted_target;
	if(which_sideband == CW){
		pwr_target = -18.0;
		pwr_unwanted_target = -18.0;
	}else if(which_sideband == LSB){
		pwr_target = -20.8;;
		pwr_unwanted_target = -90.0;
	}else if(which_sideband == USB){
		pwr_target = -20.8;;
		pwr_unwanted_target = -90.0;
	}*/

	// CHECK_CLOSE(pwr_target, msr_pwr,1.0,"RfModulation: if_bin",__LINE__,log);
	// CHECK_CLOSE(pwr_unwanted_target, msr_pwr_unwanted,15.0,"RfModulation: if_bin2",__LINE__,log);

	//printf("if_bin=");if_bin.Print();
	//printf("unwanted bin=");if_bin2.Print();
	//printf("msr_pwr=");msr_pwr.Print();
	//printf("msr_pwr_unwanted=");msr_pwr_unwanted.Print(); 
     
  //RF.DisableModulation( SrcPin );
  //RF.StopAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
  //RF.SetSource   ( SrcPin , -100.0dBm , 80MHz , RF_PERFORMANCE_HIGH_LINEARITY ); 
  //RF.Terminate( SrcPin );
  //RF.Terminate( MsrPin );
  
  unsigned regs[]={0x108,0x200, 0x204,0x400,0x404,0x408,0x508,0x800,0x804,0x808,0x80c,0x810,0x854,0x858,0x85c,0x860,0x864,0x868,0x86c,
							0x870,0x874,0x878,0x87c,0x880,0x884,0x888,0x88c,0x890,0x890,0x894,0xfff};
  //ReadRegisters(1,regs);
  //RFDIAG.DumpNighthawkMeasSetup(RF_BRICK_1);
  //RFDIAG.DumpNighthawkMeasSetup(RF_BRICK_2);
	RF.DeleteWaveform( "MySine" );
   
	if(testResult == TM_PASS)
		printf("--------PASSED\n");
	else
		printf("---------FAILED\n");
   return;
}


//TMResultM LoadWaveformTest
TEST (LoadWaveformTest)
    {
#define ARY_SZ (1024)
    FloatS Z;
    Z = 50.0;
    PinML awgPin = "awgnh_P";
    PinML digPin = "dignh_P";
    PinML allDigPins = "dignh_P";
    bool debugTest=false;
    Sites SavedSites = ActiveSites;
    static int testNum=0;
    testNum++;
  
	printf("##### LoadWaveformTest Z=%f  #############  ",Z.GetScalarValue());
	awgPin.Print();

  float scaleFactor =1;
	bool testerDMD = false;
	if(testerDMD){
		scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
		Z=50; //Interconnect must have all digititers terminated in 50 ohms
	}
	
  //Create Sinewave
  FloatM1D awgData(ARY_SZ);
  FloatS radd=2*3.14159/ARY_SZ;
  FloatS  radd2=2*3.14159/(ARY_SZ/2);
  FloatS awgRange = 0.5/(Z==50 ? 2 : 1);
  FloatS digRange = awgRange/((testerDMD == true)?2 :1);//because of 6dBm splitter in Interconnect Board
  FloatS awgSampleRate = 103e6;
  
  for(SiteIter siteIter = SavedSites.Begin(); !siteIter.End(); ++siteIter)
	{
		SITE            site= (siteIter).GetValue();; 		
		for(int  i =0; i<ARY_SZ; i++)
		{
			if(site==SITE_1)
				awgData[site][i] =sin(i*radd)*awgRange;
			else
				awgData[site][i] =-sin(i*radd)*awgRange;
		}
	}

  DSP.Initialize( awgPin );
  DSP.Initialize (digPin);
 
	DSP.SetDUTImpedance(awgPin,Z);
	if(testerDMD)
		DSP.SetDUTImpedance(allDigPins,Z);  //Need to terminate all dig pins
	else
		DSP.SetDUTImpedance(digPin,Z);
 
  SetupAwgWaveform("AwgWave",awgPin,0,DSP_FILTER_BYPASS,0.0, UTL_VOID/*awgRange*/,ARY_SZ,awgSampleRate);
  DSP.LoadWaveform("AwgWave",awgData);
  DSP.SetOffsetMode       (awgPin, DSP_OFFSET_INTERNAL);
  DSP.SetCommonModeOffset (awgPin, 0);
  DSP.Connect             (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
  DSP.Select ("AwgWave", awgPin);
  DSP.Prepare  ();
	DSP.Start    (awgPin);
	TIME.Wait(2e-3);

	EV_BreakPoint("RF Waveform 1");     
	
	unsigned msrSamples = ARY_SZ;
	double   msrSampleRate = 100.0e6;
      
	DSP.DisableLowSamplingMode     (digPin);
	DSP.DefineWaveform             ("MeasureWave", digPin);
	DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
	DSP.SetPoints                  ("MeasureWave", msrSamples);
	DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
	DSP.SetRange                   ("MeasureWave", digRange);
	if(testerDMD)
		DSP.Connect                (allDigPins, DSP_TO_DUT, DSP_MODE_SE);	
	else
		DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	
	DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
	DSP.SetCommonModeOffset    (digPin, 0.0); 
	// Select and prepare waveform
	DSP.Select   ("MeasureWave", digPin);
   	
	DSP.Prepare();
	// Start the digitizer and wait for capture to finish
	DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
	//DSP.DriverCommand("DUMP_STATUS");
	DSP.Start(digPin);
	BoolM1D to=DSP.Wait (digPin);
// 	CHECK(0, to, "LoadWaveform: Wait timeout",__LINE__);

	EV_BreakPoint("RF Waveform 2");     

	// Read the waveform
	const FloatM1D simData(msrSamples);
	FloatM1D waveData( msrSamples);

	DSP.ReadWaveform("MeasureWave", digPin[0], waveData, simData);
     
// 	PLOT.TimeArray("LoadWaveformTest", "waveData", "test0", waveData);//, samplerate);
	DSP.Stop(awgPin);
	//BOB Property not registered ????? ->DSP.Stop(digPin);
      
      
	float minVal=0;
	float maxVal=0;
      
	for(SiteIter site = SavedSites.Begin(); !site.End(); ++site)
	{
		SITE            siteIndex= (site).GetValue();; 
		float           minVal    = MATH.Min(waveData[siteIndex]);
		float           maxVal    = MATH.Max(waveData[siteIndex]);
		float           avgVal    = MATH.Average(waveData[siteIndex]);
	  
		float offsetN = -awgRange/scaleFactor;
		float offsetP = awgRange/scaleFactor;
	     
   
		if(debugTest){
			printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
			printf("offsetN=%f offsetP=%f \n",offsetN,offsetP);
		}
	
		// check min, max and of the captured data
		char buf[1000];
		sprintf(buf,"LoadWaveform: offsetN=%f minVal=%f",offsetN,minVal);
// 		CHECK_CLOSE (offsetN, minVal, -.04,buf,__LINE__);
		sprintf(buf,"LoadWaveform: offsetP=%f maxVal=%f",offsetP,maxVal);
// 		CHECK_CLOSE (offsetP, maxVal, .04,buf,__LINE__);
	  
	}//for site
	DSP.Stop(awgPin);
	DSP.Disconnect(awgPin, DSP_TO_DUT);
	DSP.Disconnect(digPin, DSP_TO_DUT);    

	EV_BreakPoint("RF Waveform 3");     
  
	DSP.DeleteAllWaveforms();

	EV_BreakPoint("RF Waveform 4");     
 
	return ;
}

TEST(InterpolationTest)
{
    PinML awgPin = "awgnh_P";
    PinML digPin = "dignh_P";
    PinML allDigPins = "dignh_P";

	static int tnum=0;
	int arySize = ARY_SZ/4;
	FloatM Z=50;//10e6;
  float scaleFactor =1;
  bool testerDMD=false;
  
//   testerDMD=isDMDTester();
//   if(testerDMD){
//  		scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
// 		Z=50; //NBeed to be in 50 ohm mode on Diamond with interconnect load board
// 	}
	
// 	if(awgPin == UTL_VOID){
// 		printf("##### InterpolationTest ##########\n");
// 		printf("--------awgPin is VOID. Aborting test\n");
// 		return TM_NOTEST;
// 	}else if(!awgPin.Valid()){
// 		printf("##### InterpolationTest ########\n");
// 		printf("--------awgPin is not valid. Aborting test\n");
// 		return TM_NOTEST;
// 	}

// 	if(digPin == UTL_VOID){
// 		printf("##### InterpolationTest ##########\n");
// 		printf("--------digPin is VOID. Aborting test\n");
// 		return TM_NOTEST;
// 	}else if(!digPin.Valid()){
// 		printf("##### InterpolationTest ########\n");
// 		printf("--------digPin is not valid. Aborting test\n");
// 		return TM_NOTEST;
// 	}

 	printf("##### InterpolationTest ##########  ");
	awgPin.Print();
   
	static bool fp=true;
	if(fp){
		//DSP.DriverCommand("HELP");
		//DSP.DriverCommand("DATAVIEWER_OFF");
		//DSP.DriverCommand("DATAVIEWER_ON");
		//DSP.DriverCommand("AWG_DEBUG_ON");
		//DSP.DriverCommand("AWG_DEBUG_OFF");
		fp=false;
	}
	DSP.Initialize( awgPin);
  DSP.Initialize (digPin);
  DSP.SetDUTImpedance(awgPin,Z);
//   if(testerDMD)
// 		DSP.SetDUTImpedance(allDigPins,Z);
// 	else
		DSP.SetDUTImpedance(digPin,Z);

  //Create Sinewaves

	FloatS radd=2*3.14159/arySize;
  FloatS  radd2=2*3.14159/(arySize/2);
  FloatS  radd8=2*3.14159/(arySize/8);
  FloatS  radd32=2*3.14159/(arySize/32);
  
  FloatM1D PinData(arySize);
  
	for(int  i =0; i<arySize; i++){
		PinData[SITE_1][i]=sin(i*radd32);    //I data
		PinData[SITE_2][i]=-sin(i*radd32);    //I data
	}
	FloatM OffsetVoltage = 0.0;
	FloatM AwgRange = 0.3;
	FloatM digRange = AwgRange/scaleFactor;
	FloatS awgSampleRate =102.4e6;
	
	SetupAwgWaveform("AwgWave",awgPin,0,DSP_FILTER_LOW_PASS,0.0,AwgRange,arySize,awgSampleRate);
	DSP.LoadNormalizedWaveform       ("AwgWave", PinData);
 	DSP.SetOffsetMode      (awgPin, DSP_OFFSET_INTERNAL);
	DSP.SetCommonModeOffset(awgPin, OffsetVoltage);
	
	DSP.Connect            (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
	DSP.SetGain            (awgPin, 1, DSP_DIGITAL_GAIN);
	DSP.SetGain            (awgPin, 1, DSP_ANALOG_GAIN);
	DSP.DisableUpconversionMode(awgPin);
    
  double   msrSampleRate = 102.4e6;
      
  DSP.DisableLowSamplingMode     (digPin);
  DSP.DefineWaveform             ("MeasureWave", digPin);
  DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
  DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
  DSP.SetRange                   ("MeasureWave", digRange);
      
	if(scaleFactor==2)
		DSP.Connect                (allDigPins,DSP_TO_DUT,DSP_MODE_SE);
	else
		DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	
  DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
  DSP.SetCommonModeOffset    (digPin, 0.0); 
  DSP.Select   ("MeasureWave", digPin);

  //DSP.EnableInterpolationMode(awgPin);  //Dont need to do this anymore
	for(unsigned interpolationRatio=1; interpolationRatio <=128; interpolationRatio<<=1){
		unsigned msrSamples = arySize*4;
		//DSP.SetInterpolationRatio("AwgWave",interpolationRatio);  //Don't need to do this anymore
		DSP.SetSampleRate      ("AwgWave", awgSampleRate/interpolationRatio);
		DSP.Select             ("AwgWave", awgPin);
		DSP.Prepare  ();
		
		FloatM g;
		DSP.Start               (awgPin);
		TIME.Wait(10e-6);
		
		DSP.SetPoints                  ("MeasureWave", msrSamples);
		DSP.Select   ("MeasureWave", digPin);
 
		DSP.Prepare();
      
		// Start the digitizer and wait for capture to finish
		DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
		DSP.Start(digPin);
		BoolM1D to=DSP.Wait (digPin);

                char interpVal[255];
                sprintf (interpVal, "In interpolation test val = %d", interpolationRatio);
                EV_BreakPoint(interpVal);     
                




// 		CHECK(0, to, "Interpolation: Wait timeout",__LINE__);
     
// 		//DSP.DriverCommand("DUMP_STATUS");
// 		// Read the waveform
// 		FloatM1D simData( msrSamples);
// 		FloatM1D waveData( msrSamples);
// 		DSP.ReadWaveform("MeasureWave", digPin, waveData, simData);

// 		FloatM1D spectrum (waveData.GetSize()/2+1);
  
// 		spectrum=MATH.Sqrt((MATH.PowerFFT(waveData)+1e-18)/2.0);
// 		spectrum=CONV.VoltsTodBm(spectrum,10e6);
// 		StringS s="ir";
// 		s+="=";
// 		IntS ir=interpolationRatio;
// 		s+=ir.GetText();
// 		PLOT.TimeArray("Interpolation Time", s,"junk", waveData);//, samplerate);
// 		PLOT.Spectrum("Interpolation Spectrum",s, "trace1",spectrum,msrSampleRate/FloatS((double)msrSamples), 0.0);
		
// 		FloatS target = scaleFactor ==2 ? -59.2 :-53.2;
// 		FloatS variation = target *.05;

// 		CHECK_CLOSE(target, spectrum[SITE_1][128/ir],variation,"Interpolation:",__LINE__);//ir = 1 should be in bin 128	
// 		CHECK_CLOSE(target, spectrum[SITE_2][128/ir],variation,"Interpolation:",__LINE__);//ir = 1 should be in bin 128	
	}	
	
	DSP.Stop(awgPin);
	//BOB Property not registered ????? ->DSP.Stop(digPin);
      
  DSP.DeleteAllWaveforms();
  DSP.Disconnect(awgPin, DSP_TO_DUT);
  DSP.Disconnect(digPin, DSP_TO_DUT);   
  EV_BreakPoint("Done InterpolationTest");     
	return ;
}



/* *****************************************************
* RfModulationLoopback
********************************************************/
TEST (RfModLB_withBB)
    { 
    PinM rfSrcPin = "nhP1";
    PinM rfMsrPin = "nhP2";
    PinML awgPin = "awgnh_P";
    PinML digPin = "dignh_P";
    PinML allDigPins = "dignh_P";
    BoolS log = false;
    
    SbType which_sideband = LSB;//USB;
    
    FloatS test_freq = 2.45 GHz;
    FloatS test_level = -20.0 dBm;
    IntS UTP_AVGS = 1;
    FloatS samplerate=102.4 MHz;
    FloatS loOffset = -1.0*(samplerate/ary_sz)*MATH.Round(41 MHz / (samplerate/ary_sz));
    FloatS if_filter=1.5* MATH.Abs(loOffset);
    FloatS dig_filter=100 MHz;
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ary_sz));
    
    FloatM1D rdData(ary_sz);
    FloatM1D simData(ary_sz);
    
    FloatS Fsamp = 102.4 MHz/1.;
    FloatS BBFilter = 50 MHz;
    FloatS ffreq = Fsamp / ary_sz;
    FloatS Sideband_freq = ffreq*320.;
    IntS tone_bin=2;
    IntS if_bin2=0;
    static FloatS if_sign;
    static bool fp=true/*, sp=true*/;
    
    printf("##### RfModulationm_withBB_Test  #############  ");
    rfSrcPin.Print();
    
    
    FloatM msr_pwr;
    FloatM rf_msr_cf;
    FloatM if_msr_cf;
    FloatM1D msr_pwr_m1d;
    FloatM1D rf_msr_cf_m1d;
    FloatS meas_tone;
    FloatS unwanted_tone;
    FloatM1D spectrum(rdData.GetSize()/2+1);
    //float pwr_target;
    //float pwr_unwanted_target;
    FloatM msr_pwr_unwanted;
    
    /* *************************************************************************
*****************************************************************************
* Do RF Modulation test
*****************************************************************************
*****************************************************************************/
    //	if(sp)
    {	
    {
    //SitesContext cxt(LOADED_SITES_TYPE);//For testing if site disabled during first pass
    RF.DefineSetup( "MOD_SETUP" , rfSrcPin, RF_SOURCE_MOD  ); 
    RF.DefineSetup( "MOD_SETUP" , rfMsrPin, RF_MEASURE);
    RF.ResolveSetup( "MOD_SETUP" );
    RF.DefineSetup( "CW_SETUP" , rfSrcPin, RF_SOURCE_CW  ); 
    RF.DefineSetup( "CW_SETUP" , rfMsrPin, RF_MEASURE);
    RF.ResolveSetup( "CW_SETUP" );
    RF.SelectSetup("MOD_SETUP");
    RF.SelectSetup( "MOD_SETUP" );
    }
    //for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    //	std::cout << "Site=" <<si<<std::endl;
    //sp=false;
    if_sign =CreateModulationWaveform(which_sideband,Sideband_freq, Fsamp, tone_bin);
    
    //PLOT.TimeArray("RfModulation", "IQ_data", "ttrace1", i_ary_load, Fsamp);
    //PLOT.TimeArray("RfModulation", "IQ_data", "ttrace2", q_ary_load, Fsamp);
    RF.DefineWaveform( "MySine", rfSrcPin , Fsamp , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
    
    RF.LoadWaveform  ( "MySine", i_ary_load , q_ary_load , RF_TONE_1 );
    RF.SelectWaveform("MySine",rfSrcPin,RF_MODULATION_I_Q,RF_TONE_1);
    RF.SetWaveformSampleRate      ( "MySine", Fsamp   , RF_MODULATION_I_Q);
    RF.SetWaveformFilterFrequency ( "MySine", BBFilter, RF_MODULATION_I_Q);
    RF.SetWaveformLoopCount("MySine",0,RF_MODULATION_I_Q,RF_TONE_1);
    RF.Prepare();
    EV_BreakPoint("(RfModLB_withBB 1");     
    }
    
    bool doModTest=true;
    if(doModTest){
    RF.SelectSetup( "MOD_SETUP" );
    RF.SelectWaveform("MySine",rfSrcPin,RF_MODULATION_I_Q,RF_TONE_1);
    RF.SetSource   ( rfSrcPin , test_level , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );
    RF.SetMeasureUser( rfMsrPin , RF_SCALAR , test_level , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter ,
                       UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
    RF.SetDigitizer( rfMsrPin , samplerate , ary_sz , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);
    RF.EnableModulation( rfSrcPin );
    RF.ConnectAWG( rfSrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
    RF.Prepare();
    RF.StartAWG( rfSrcPin , RF_MODULATION_I_Q, RF_TONE_1 );
    TIME.Wait(2e-3);
    
    EV_BreakPoint("(RfModLB_withBB 2");     
    
    RF.SetTimeout( ary_sz * 1/Fsamp * 2 );
    RF.StartMeasure(rfMsrPin);
    BoolM rf_wait = RF.Wait(rfMsrPin);
// 		CHECK(0, rf_wait, "RfModulation_withBB_Test: Wait timeout",__LINE__);
   
// 		RF.ReadTimeDomain( rfMsrPin , RF_DATA_RAW ,rdData , simData );
		
// 		if_msr_cf = 0.0;
// 		RF.ReadCalFactorsRF( rfMsrPin , rf_msr_cf );

// 		meas_tone = if_sign*Sideband_freq - loOffset;
// 		Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (samplerate / ary_sz)) ;
// 		if_bin = (int)Tone_over_ff ;
// 		unwanted_tone = -1.0*if_sign*Sideband_freq - loOffset;
// 		Tone_over_ff = MATH.Round(MATH.Abs(unwanted_tone) / (samplerate / ary_sz)) ;
// 		if_bin2 = (int)Tone_over_ff ;

// 		spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
// 		spectrum = CONV.VoltsTodBm( spectrum, 50. ) + rf_msr_cf + if_msr_cf;
   
// 		PLOT.Spectrum("RfModulation", "Spectrum", "trace3", spectrum,samplerate/FloatS((double)ary_sz), 0.0);
// 		PLOT.TimeArray("RfModulation", "Digitized Data", "ttrace1", rdData, samplerate);
   
    rf_msr_cf_m1d = rf_msr_cf;
    msr_pwr = spectrum[ if_bin ];  
    msr_pwr_unwanted = spectrum[ if_bin2 ];
    
    /*if(which_sideband == CW){
    pwr_target = -18.0;
    pwr_unwanted_target = -18.0;
    }else if(which_sideband == LSB){
    pwr_target = -20.8;;
    pwr_unwanted_target = -90.0;
    }else if(which_sideband == USB){
    pwr_target = -20.8;;
    pwr_unwanted_target = -90.0;
    }*/
    
// 		CHECK_CLOSE(pwr_target, msr_pwr,1.0,"RfModulation_withBB_Test: if_bin",__LINE__,log);
// 		CHECK_CLOSE(pwr_unwanted_target, msr_pwr_unwanted,15.0,"RfModulation_withBB_Test: if_bin2",__LINE__,log);

    RF.StopAWG( rfSrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
    
    unsigned regs[]={0x108,0x200, 0x204,0x400,0x404,0x408,0x508,0x800,0x804,0x808,0x80c,0x810,0x854,0x858,0x85c,0x860,0x864,0x868,0x86c,
                     0x870,0x874,0x878,0x87c,0x880,0x884,0x888,0x88c,0x890,0x890,0x894,0xfff};
    //ReadRegisters(1,regs);
    }
    EV_BreakPoint("(RfModLB_withBB 3 - End test1");     

    /* *************************************************************************
     *****************************************************************************
     * Do CW test
     *****************************************************************************
     *****************************************************************************/
    bool doCW=true;//false;
    if(doCW)
        {
        RF.DefineSetup( "CW_MEAS_SETUP" , rfMsrPin, RF_MEASURE);
        RF.ResolveSetup( "CW_MEAS_SETUP" );
        RF.SelectSetup("CW_MEAS_SETUP");
        RF.SetMeasureUser( rfMsrPin , RF_SCALAR , test_level , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter ,
                           UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
        RF.SetDigitizer( rfMsrPin , samplerate , ary_sz , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);
        RF.Prepare();
        
        EV_BreakPoint("(RfModLB_withBB 4 [CW_MEAS_SETUP]");     
        
        
        //test_level=-75;
        RF.DefineSetup( "CW_SRC_SETUP" , rfSrcPin, RF_SOURCE_CW  ); 
        RF.ResolveSetup( "CW_SRC_SETUP" );
        RF.SelectSetup("CW_SRC_SETUP");
        RF.SetSource   ( rfSrcPin , test_level , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );
        RF.StartAWG( rfSrcPin , RF_MODULATION_I_Q, RF_TONE_1 );
        TIME.Wait(2e-3);
        
        EV_BreakPoint("(RfModLB_withBB 5 [CW_SRC_SETUP]");     
        
        RF.SelectSetup("CW_MEAS_SETUP");
        RF.SetTimeout( ary_sz * 1/Fsamp * 2 );
        RF.StartMeasure(rfMsrPin);
        BoolM rf_wait = RF.Wait(rfMsrPin);
// 		CHECK(0, rf_wait, "RfCW: Wait timeout",__LINE__);
// 		RF.ReadTimeDomain( rfMsrPin , RF_DATA_RAW ,rdData , simData );
		
// 		if_msr_cf = 0.0;
// 		RF.ReadCalFactorsRF( rfMsrPin , rf_msr_cf );
// 		meas_tone = loOffset;
// 		Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (samplerate / ary_sz)) ;
// 		if_bin = (int)Tone_over_ff ;

// 		spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
// 		spectrum = CONV.VoltsTodBm( spectrum, 50. ) + rf_msr_cf + if_msr_cf;
   
// 		PLOT.Spectrum("RfCW", "Spectrum", "trace3", spectrum,samplerate/FloatS((double)ary_sz), 0.0);
// 		PLOT.TimeArray("RfCW", "Digitized Data", "ttrace1", rdData, samplerate);
   
// 		msr_pwr = spectrum[ if_bin ];  
// 		pwr_target = -20.8;;
		
// 		CHECK_CLOSE(pwr_target, msr_pwr,1.0,"RfCw: if_bin",__LINE__,log);
        RF.SelectSetup("CW_SRC_SETUP");
        RF.StopAWG( rfSrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
	}
    return;
    }
/* *************************************************************
*****************************************************************
******************************************************************
*           IQ_CORR_WAVEFORM_Test
*****************************************************************
*****************************************************************
*****************************************************************/
TEST( IQ_CORR_WAVEFORM_Test)
    {
    FloatS Z = 50.0;
    PinML awgPin = "awgnh_P";
    PinML digPin = "dignh_P";
    PinML allDigPins = "dignh_P";
    
    static int tnum=0;
    bool testerDMD=false;
    bool captureData=false;
    float scaleFactor =1;
    FloatM awgGain = .3;
    
    static FloatM1D minValPin(500,0);
    static FloatM1D maxValPin(500,0);
    static FloatM1D avgValPin(500,0);
    
    static FloatS1D spectrumPin1Bin1(500,0);
    static FloatS1D spectrumPin1Bin8(500,0);
    static FloatS1D spectrumPin2Bin1(500,0);
    static FloatS1D spectrumPin2Bin16(500,0);
    
//     if( (testerDMD=isDMDTester()) )
//         {
        scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
        Z=50; //Interconnect must have all digititers terminated in 50 ohms
//         }
    
    
    // test data structure
    
    static bool fp=true;
    if(fp)
        {
        //DSP.DriverCommand("DATAVIEWER_OFF");
        //DSP.DriverCommand("DATAVIEWER_ON");
        //DSP.DriverCommand("AWG_DEBUG_ON");
        //DSP.DriverCommand("AWG_DEBUG_OFF");
        fp=false;
        }
    DSP.Initialize( awgPin);
    DSP.Initialize (digPin);

    Z = 0.0;
    DSP.SetDUTImpedance(awgPin,Z);
    DSP.SetDUTImpedance(digPin,Z);

    EV_BreakPoint("(IQ_CORR_WAVEFORM_Test [Set DUT Impedance to 0]");     


    Z = 50.0;
    DSP.SetDUTImpedance(awgPin,Z);
    DSP.SetDUTImpedance(digPin,Z);
    
    EV_BreakPoint("(IQ_CORR_WAVEFORM_Test [Set DUT Impedance to 50]");     



    //Create Sinewaves
    
    FloatS radd=2*3.14159/ARY_SZ;
    FloatS  radd2=2*3.14159/(ARY_SZ/2);
    FloatS  radd8=2*3.14159/(ARY_SZ/8);
    FloatS  radd16=2*3.14159/(ARY_SZ/16);
    
    FloatM1D awgData(ARY_SZ);
    
    for(int  i =0; i<ARY_SZ; i++)
        {
        awgData[SITE_1][i]=sin(i*radd);    //IQ data
        awgData[SITE_2][i]=sin(i*radd8);   //Corr data
        }
    
    
    FloatM OffsetVoltage = 0.0;
    FloatM AwgRange = 0.3;
    FloatM digRange = AwgRange/scaleFactor;
    FloatS awgSampleRate =102.4e6;
    
    SetupAwgWaveform("AwgWave",awgPin,0,DSP_FILTER_LOW_PASS,0.0,AwgRange,ARY_SZ,awgSampleRate);
    DSP.LoadNormalizedWaveform       	("AwgWave",awgData);	  
    DSP.SetOffsetMode      (awgPin, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(awgPin, OffsetVoltage);
    
    DSP.Connect            (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
    DSP.SetGain            (awgPin, 0, DSP_DIGITAL_GAIN);
    FloatM AwgGain;
    
    AwgGain[SITE_1]=1;
    AwgGain[SITE_2] = .3;
    DSP.SetGain            (awgPin, AwgGain, DSP_ANALOG_GAIN);
    DSP.Select             ("AwgWave", awgPin);
    DSP.Prepare  ();
    
    DSP.Start               (awgPin);
    TIME.Wait(2e-3);
    
    unsigned msrSamples = ARY_SZ;
    double   msrSampleRate = 102.4e6;
    
    DSP.DisableLowSamplingMode     (digPin);
    DSP.DefineWaveform             ("MeasureWave", digPin);
    DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
    DSP.SetPoints                  ("MeasureWave", msrSamples);
    DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange                   ("MeasureWave", digRange);
    
    if(testerDMD)
        DSP.Connect                (allDigPins, DSP_TO_DUT, DSP_MODE_SE);
    else
        DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);
    DSP.SetOffsetMode          		(digPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset    		(digPin, 0.0); 
    DSP.Select   ("MeasureWave", digPin);
    DSP.Prepare();
    
    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
    DSP.Start(digPin);
    BoolM1D to=DSP.Wait (digPin);
//     CHECK(0, to, "IQ_CORR_Waveform: Wait timeout",__LINE__);
    
    //DSP.DriverCommand("DUMP_STATUS");
    // Read the waveform
    FloatM1D simData(msrSamples);
    FloatM1D waveData( msrSamples);
//     DSP.ReadWaveform("MeasureWave", digPin, waveData, simData);
    
//     FloatM1D spectrum (waveData.GetSize()/2+1);
//     spectrum=MATH.Sqrt((MATH.PowerFFT(waveData)+1e-18)/2.0);
//     spectrum=CONV.VoltsTodBm(spectrum,10e6);
//     PLOT.Spectrum("IQ_CORR_WAVEFORM","Spectrum", "trace1",spectrum,msrSampleRate/FloatS((double)ARY_SZ), 0.0);
    
//     if(captureData)
//         {
//         printf("spectrum1=");spectrum[1].Print();
//         printf("spectrum8=");spectrum[8].Print();
//         printf("\n");	
//         spectrumPin1Bin1[tnum]=spectrum[SITE_1][1];
//         spectrumPin1Bin8[tnum]=spectrum[SITE_1][8];
//         }
    FloatS target = (scaleFactor ==1 ? -53.220 : -59.220) ;//6dBm splitter in DMD loadboard
    FloatS variation = target*.05;//5%
//     CHECK_CLOSE(target, spectrum[SITE_1][1],variation,"IQ_CORR_Waveform: 0.1Mhz",__LINE__);//Pin 1, bin 1
    if(Z == 50)
        target = scaleFactor == 1 ?-60.638 : -66.638;
    else
        target = scaleFactor == 1 ? -57.64 : -63.64;
    variation = target*.1;//10%
//     CHECK_CLOSE(target, spectrum[SITE_1][8],variation,"IQ_CORR_Waveform: 0.8Mhz",__LINE__);//Pin 1, bin 8
    
//     PLOT.TimeArray("IQ_CORR_WAVEFORM", "TimeDomain()", "test0", waveData);//, samplerate);
    
    DSP.Stop(awgPin);
    //BOB Property not registered ????? ->DSP.Stop(digPinML);
    
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
    
    //	const FloatS1D& data1     = waveData[siteIndex][0];//siteIndex][0];
    FloatM           minVal    = MATH.Min(waveData);
    FloatM           maxVal    = MATH.Max(waveData);
    FloatM           avgVal    = MATH.Average(waveData);
    
    FloatS minTarget, minVariation;
    FloatS maxTarget, maxVariation;
    FloatS avgTarget, avgVariation;
    
    if(Z==50)
        {
        minTarget = -.396/scaleFactor;
        minVariation = minTarget*.1;//10%
        maxTarget = .396/scaleFactor;
        maxVariation = maxTarget* .1;
        avgTarget = .0003;
        avgVariation = .002;
        }
    else
        {
        minTarget = -.4454;
        minVariation = minTarget*.20;//20%
        maxTarget = .4473;
        maxVariation = maxTarget* .20;
        avgTarget = .0004;
        avgVariation = .003;
        } 
//     CHECK_CLOSE(minTarget, minVal,minVariation,__FILE__,__LINE__);
//     CHECK_CLOSE(maxTarget, maxVal,maxVariation, __FILE__,__LINE__);
//     CHECK_CLOSE(avgTarget, avgVal, avgVariation,__FILE__,__LINE__);
    
    if(captureData)
        {
        minValPin.SetValue(tnum,minVal);
        maxValPin.SetValue(tnum,maxVal);
        avgValPin.SetValue(tnum,avgVal);
        printf("minVal=");minVal.Print();
        printf("maxVal=");maxVal.Print();
        printf("avgVal=");avgVal.Print();
        printf("\n");
        }
    
    
    
    // delete waveform
    DSP.Stop(awgPin);
    DSP.Disconnect(awgPin, DSP_TO_DUT);
    DSP.Disconnect(digPin, DSP_TO_DUT);  
    DSP.DeleteAllWaveforms();
    
    if(captureData)
        {
        if(tnum >=499)
            {
            FloatS h,l,a;
            h=MATH.Max(minValPin[SITE_1]);
            l=MATH.Min(minValPin[SITE_1]);
            a=MATH.Average(minValPin[SITE_1]);
            printf("minValPin h=%f l=%f a=%f\n",h.GetScalarValue(),l.GetScalarValue(),a.GetScalarValue());
            h=MATH.Max(maxValPin[SITE_1]);
            l=MATH.Min(maxValPin[SITE_1]);
            a=MATH.Average(maxValPin[SITE_1]);
            printf("maxValPin h=%f l=%f a=%f\n",h.GetScalarValue(),l.GetScalarValue(),a.GetScalarValue());
            h=MATH.Max(avgValPin[SITE_1]);
            l=MATH.Min(avgValPin[SITE_1]);
            a=MATH.Average(avgValPin[SITE_1]);
            printf("avgPinValPin h=%f l=%f a=%f\n",h.GetScalarValue(),l.GetScalarValue(),a.GetScalarValue());
            tnum=0;
            }
        else
            tnum++;
        }
    return ;
    }




































