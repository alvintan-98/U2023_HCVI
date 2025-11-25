#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>
#include "include/tc_sts.h"
#include "include/vp_math.hxx"
#include "include/vp_scalar.hxx"

#define     USE_NS                  
#include    "include/spfftw.h"

#define     SETTLED_AVG             2.5             // Use the last X% of waveform to average the settled freq


const unsigned int SAMPLES         =   131072;  // nunbers of samples in level settling file
const unsigned int SAMPLES_F         =  65536;  // nunbers of samples in freq	settling file

const char *levelFile = "/vobs/bifs/math/unit_test/testbinfiles/level_settling_128k_4p096mhz.bin";
const char *freqFile = "/vobs/bifs/math/unit_test/testbinfiles/freq_settling_3p024MHz-1p024MHz_FS_8p192MHz_64K.bin";


static float avg_f (float * arr, int in_size )
    {

    float *vec=arr ;
    double sum ;
    float  n ;

    for ( sum = 0.0 , n = (float) in_size ; n ; n-- )
        sum += (double)( *vec++ ) ;

    sum /= (double)in_size ;
    return((float) sum );
}


static float SettlingTime_calc(int which_calc, float *time_domain, unsigned long ary_sz, float sample_freq, int smooth_sz,
                        float settled_pct, float * output_vs_time)
{

float *ap, *bp, *cp, *dp;
int i, j;
float   *fft_array=NULL, *analytic_array=NULL, *tmp_array=NULL;
float   *ph_array=NULL;
float   freq_avg, freq_h_limit, freq_l_limit;
float   f_scale_factor;
int     i1, ret_val=STS_OK;
int     avg_idx;
int     sm_start, sm_stop;
char    buf[2000];
float settling_time;

    const LCOUNT    one      = 1;
    const LCOUNT    two      = 2; 
    const LCOUNT    three    = 3;    
    const LCOUNT    sig_len  = (ary_sz/2)-1;    
    const LCOUNT    l_ary_sz = ary_sz; 
         
    float     scl      = (float) M_PI;     

//  which_case = 1   Level settling
//  which_case = 2   Freq  settling

//  Dynamically allocate all common arrays
    fft_array=(float *)malloc(sizeof(float)*ary_sz);
    if(!fft_array){
      ret_val=TC_OUT_OF_MEMORY;
      goto done;
    }

    analytic_array=(float *)malloc(sizeof(float)*ary_sz);
    if(!analytic_array){
      ret_val=TC_OUT_OF_MEMORY;
      goto done;
    }

    tmp_array=(float *)malloc(sizeof(float)*ary_sz);
    if(!tmp_array){
      ret_val=TC_OUT_OF_MEMORY;
      goto done;
    }

//Only allocate for Freq settling
    if (which_calc == 2)     
        {
        ph_array=(float *)malloc(sizeof(float)*ary_sz);
        if(!ph_array){
            ret_val=TC_OUT_OF_MEMORY;
            goto done;
        }

        }

//  Hilbert transform
    ret_val=spFFTW::RealFFT.forwardFFT (ary_sz, time_domain, fft_array);
    if(ret_val !=STS_OK)
        goto done;

//    v_pick_f (fft_array,2,2,tmp_array, 3, 2, (ary_sz/2)-1);
//    v_pick_f (fft_array,3,2,tmp_array, 2, 2, (ary_sz/2)-1);
           
    tVP_SOFTWARE_PICK ( fft_array, &two,   &two, tmp_array, &three, &two, &sig_len);    
    tVP_SOFTWARE_PICK ( fft_array, &three, &two, tmp_array, &two,   &two, &sig_len);     

    tmp_array[0]      = fft_array[0];
    tmp_array[1]      = fft_array[1];


    for (i=3; i<ary_sz; i=i+2)
        tmp_array[i] = (float) (-1.0*tmp_array[i]);

    ret_val=spFFTW::RealFFT.inverseFFT(ary_sz, tmp_array, analytic_array);
    if(ret_val !=STS_OK)
        goto done;

    if (which_calc == 1)
    {
//      Get envelope
        for (i=0; i<ary_sz; i++)
            tmp_array[i] = (float)(sqrt((time_domain[i]*time_domain[i]) + (analytic_array[i]*analytic_array[i])));
    }
    else
    {
//      vp_atn2  (time_domain[1:ary_sz], 1,  out_array[1:ary_sz], 1,  ph_array[1:ary_sz], 1,  ary_sz)
        for(i=0,ap=ph_array,bp=analytic_array,cp=time_domain; i<ary_sz; i++)
            *ap++= (float) atan2(*bp++,*cp++);

//      vp_phase_unwrap_rad (pi_loc, ph_array, 1, ph_unwrap_array, 1, ary_sz)

//        v_phase_unwrap_rad_f (ph_array, 1, M_PI , tmp_array, 1, ary_sz);
                      
   
    tVP_SOFTWARE_PUNWRAP (  (float) (scl*2.0), &scl, ph_array, &one, tmp_array, &one,  &l_ary_sz);    


    
        f_scale_factor = (float) (sample_freq/(2.0*M_PI));    //To correctly scale freq array

//      Differentiate
        for (i=0; i<(ary_sz-1); i++)
            tmp_array[i] = (tmp_array[i+1] - tmp_array[i])*f_scale_factor;

            tmp_array[ary_sz-1] = tmp_array[ary_sz-2];
    }


//  Moving average filter (center-weighted)
    if (smooth_sz != 0)
        {
        if (smooth_sz % 2 == 0)                 // Make smooth_sz an odd number
            smooth_sz = smooth_sz + 1;
        sm_start = (smooth_sz/2);
        sm_stop  = (ary_sz-(smooth_sz/2)-1);

        for (i=sm_start; i<=sm_stop; i++)
            output_vs_time[i] = avg_f (&tmp_array[i-(smooth_sz/2)],smooth_sz);

//      Moving average filter - fix start points
        for (i=0; i<sm_start; i++)
            output_vs_time[i] = output_vs_time[sm_start];

//      Moving average filter - fix end points
        for (i=ary_sz-smooth_sz-1; i<ary_sz; i++)
            output_vs_time[i] = output_vs_time[i-1];
        }
    else
        memcpy (output_vs_time, tmp_array, ary_sz*sizeof(float));


    avg_idx         = (int)((float)(ary_sz-1) * (1.0-(SETTLED_AVG/100.0)));
    freq_avg        = avg_f (&output_vs_time[avg_idx],ary_sz-avg_idx);

    freq_h_limit = (float) (freq_avg + freq_avg*(1.0-(settled_pct)/100.0));
    freq_l_limit = (float)(freq_avg*(settled_pct)/100.0);

//  Find settling point
    for (i=avg_idx; i>=0; i--)
        if ((output_vs_time [i] < freq_l_limit) || (output_vs_time [i] > freq_h_limit))
            break;

    settling_time = (float)(i)/(sample_freq);

    done:
        if(fft_array)
            free(fft_array);    
        if(analytic_array)
            free(analytic_array);    
        if(tmp_array)
            free(tmp_array);    
        if(ph_array)
            free(ph_array);    

    return (settling_time);
}


//------------------------------------------------------------------------------
//
// Test for UTL_MATH::SettlingTimeCalc function.
// Single site and multi site variant
// 
//------------------------------------------------------------------------------
TEST(SettlingTimeCalc)
{
    FloatS1D  LevelData(SAMPLES,0);
    FloatS1D  LevelVsTime(SAMPLES,0);
    FloatS1D emptyArrayF(1,0);
	
    std::cout << "-------\nStarting SettlingTimeCalc test\n";

    // Single site variant checking

	FloatS SampleFreq= 1e6;                    
	UnsignedS Smoothing = 4;                  
	FloatS SettledPct = 90;                    

	// Cheking parameters boundary conditions

    // Checking - input and output arrays sizes cannot be less than 2
    MATH.SettlingTimeCalc(LEVEL_SETTLING,FloatS1D(1),SampleFreq,Smoothing,SettledPct,emptyArrayF);
	// Checking - SampleFreq value must be greater of 0
    MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData,0.0,Smoothing,SettledPct,LevelVsTime);
	// Checking - SettledPct value must be between 0 and 100
    MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData,SampleFreq,Smoothing,-1,LevelVsTime);
    MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData,SampleFreq,Smoothing,101,LevelVsTime);
	// Checking -Smoothing value must be less or equal to value (OutputVsTime array size -2)
    MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData,SampleFreq,SAMPLES-1,SettledPct,LevelVsTime);
	// Checking - OutputVsTime array size must be equal DataArray size
    LevelVsTime.Resize(SAMPLES+1);
    MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData,SampleFreq,Smoothing,SettledPct,LevelVsTime);
    LevelVsTime.Resize(SAMPLES);

    // Check that Settling time is 0 for input array with data=0.0 and with size equal 2 
    FloatS1D  LevelData_2(2,0);
    FloatS1D  LevelVsTime_2(2,0);
    FloatS SettlingTimeL_2;
    SettlingTimeL_2 = MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData_2,SampleFreq,0,SettledPct,LevelVsTime_2);
    CHECK_CLOSE(0.0,SettlingTimeL_2,1e-6);
    SettlingTimeL_2 = MATH.SettlingTimeCalc(FREQ_SETTLING,LevelData_2,SampleFreq,0,SettledPct,LevelVsTime_2);
    CHECK_CLOSE(0.0,SettlingTimeL_2,1e-6);
    // Increase data array size 4 to check with least Smoothing value equal = 1 
    //  Smotting value must be less must be less or equal to value (OutputVsTime array size -2)   
    LevelData_2.Resize(4);
    LevelVsTime_2.Resize(4);
    SettlingTimeL_2 = MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData_2,SampleFreq,1,SettledPct,LevelVsTime_2);
    CHECK_CLOSE(0.0,SettlingTimeL_2,1e-6);
    SettlingTimeL_2 = MATH.SettlingTimeCalc(FREQ_SETTLING,LevelData_2,SampleFreq,1,SettledPct,LevelVsTime_2);
    CHECK_CLOSE(0.0,SettlingTimeL_2,1e-6);

     
    float        *data_array;
    float        *output_vs_time;
    float        settling_time;
    int          smooth_sz;
    float        settled_pct, sample_freq;
    int          which_calc;

    // Calculate Amplitude Level Settling time    
    data_array = new float [SAMPLES];
    output_vs_time = new float [SAMPLES];

    IntS fileL = IO.Open(levelFile, "r");
    IntS length = IO.Read(fileL, LevelData,BIG_ENDIAN_FLOAT);
    IO.Close(fileL);

    // initiate data_array that is used in the call of  Envision function - SettlingTime_calc
    float *p1 = data_array;
    IntS count = length/sizeof(float);
    for (signed int i = 0; i < count; i++)
       *p1++ = LevelData[i];

    // Envision function call
    sample_freq = 4.096E6;               // Digitizer frequency  4.096Mhz
  //settled_pct = 98.5;                  // Can be expressed as a raw number, i.e. 80.0 or,
    settled_pct = powf(10,(-0.1/20))*100;    // calculated from dB  (0.1dB settling = 98.855%)
    smooth_sz   = 16;                        // Moving average filter for noisy data.  This is # of samples to average.  0 = no smoothing.
    which_calc  = 1;                         // 1 = Level settling , 2 = Freq settling
    settling_time = SettlingTime_calc (which_calc, data_array, SAMPLES, sample_freq, 
    		smooth_sz, settled_pct,output_vs_time );

    // Unison function call
	SampleFreq = sample_freq;                    // Digitizer frequency  4.096Mhz
	Smoothing = smooth_sz;                    // Moving average filter for noisy data.;
	SettledPct = settled_pct;                    // calculated from dB  (0.1dB settling = 98.855%)
    FloatS SettlingTimeL = MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData,SampleFreq,Smoothing,SettledPct,LevelVsTime);

    // Comparing results of Envison and Unison functions call
    CHECK_CLOSE(settling_time,SettlingTimeL,1e-6);
    CHECK_ARRAY_CLOSE(output_vs_time,&LevelVsTime[0],SAMPLES,1e-6);

    // calling function with no smooting value : 0
    FloatS1D  LevelVsTimeNoSmooth(SAMPLES,0);
    settling_time = SettlingTime_calc (which_calc, data_array, SAMPLES, sample_freq,0, settled_pct,output_vs_time );
    FloatS SettlingTimeLNoSmooth = MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelData,SampleFreq,0,SettledPct,LevelVsTimeNoSmooth);
    // Comparing results of Envison and Unison functions call
    CHECK_CLOSE(settling_time,SettlingTimeLNoSmooth,1e-6);
    CHECK_ARRAY_CLOSE(output_vs_time,&LevelVsTimeNoSmooth[0],SAMPLES,1e-6);

    delete [] data_array;
    delete [] output_vs_time;
    
   // Calculate Freq Settling time    
    FloatS1D  FreqData(SAMPLES_F,0);
    FloatS1D FreqVsTime(SAMPLES_F,0);

    data_array = new float [SAMPLES_F];
    output_vs_time = new float [SAMPLES_F];

    IntS fileF = IO.Open(freqFile, "r");
    length = IO.Read(fileF, FreqData,BIG_ENDIAN_FLOAT);
    IO.Close(fileF);

    // initiate data_array that is used in the call of  Envision function - SettlingTime_calc
    p1 = data_array;
    count = length/sizeof(float);
    for (signed int i = 0; i < count; i++)
       *p1++ = FreqData[i];

    // Envision function call
    sample_freq = 8.192E6 ;              // Digitizer frequency 8.192MHz
    settled_pct = 80.0;                  // Can be expressed as a raw number, i.e. 80.0 or,
    smooth_sz   = 16;                    // Moving average filter for noisy data.  This is # of samples to average.  0 = no smoothing.
    which_calc  = 2;                     // 1 = Level settling , 2 = Freq settling
    settling_time = SettlingTime_calc (which_calc, data_array,SAMPLES_F, sample_freq, smooth_sz, settled_pct, output_vs_time);

    // Unison function call
    SampleFreq = sample_freq;             // Digitizer frequency  4.096Mhz
    Smoothing = smooth_sz;                    // Moving average filter for noisy data.;
    SettledPct = settled_pct;    // calculated from dB  (0.1dB settling = 98.855%)
    FloatS SettlingTimeF = MATH.SettlingTimeCalc(FREQ_SETTLING,FreqData,SampleFreq,Smoothing,SettledPct,FreqVsTime);

    // Comparing results of Envison and Unison functions call
    CHECK_CLOSE(settling_time,SettlingTimeF,1e-6);
    for(int i = 0; i < SAMPLES_F; i++ )
        CHECK_CLOSE(output_vs_time[i]/1e6,FreqVsTime[i]/1e6,1e-2);

    // calling function with no smooting value : 0
    FloatS1D  FreqVsTimeNoSmooth(SAMPLES_F,0);
    settling_time = SettlingTime_calc (which_calc, data_array,SAMPLES_F, sample_freq, 0, settled_pct, output_vs_time);
    FloatS SettlingTimeFNoSmooth = MATH.SettlingTimeCalc(FREQ_SETTLING,FreqData,SampleFreq,0,SettledPct,FreqVsTimeNoSmooth);
    // Comparing results of Envison and Unison functions call
    CHECK_CLOSE(settling_time,SettlingTimeFNoSmooth,1e-6);
    for(int i = 0; i < SAMPLES_F; i++ )
        CHECK_CLOSE(output_vs_time[i]/1e6,FreqVsTimeNoSmooth[i]/1e6,1e-1);
    
    delete [] data_array;
    delete [] output_vs_time;

    // Multi site variant checking

    FloatM1D  LevelDataM(SAMPLES);
    FloatM1D  LevelVsTimeM(SAMPLES,0);
    FloatM    SampleFreqM = 4.096E6;                    
    UnsignedM SmoothingM  = 16;                  
    FloatM    SettledPctM = powf(10,(-0.1/20))*100;                    
    FloatM    SettlingTimeM;
	
    // Checking SampleFreqM must be be greater of 0
    // All other parameters are the same as for calls for FloatS
    // and were checked above  
    SampleFreqM[SITE_2] = 0;
    MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelDataM,SampleFreqM,SmoothingM,SettledPctM,LevelVsTimeM);
    SampleFreqM[SITE_2] = SampleFreqM[SITE_1];  // restoring value

    // Calculate Amplitude Level Settling time    
    LevelDataM = LevelData;
    SettlingTimeM = MATH.SettlingTimeCalc(LEVEL_SETTLING,LevelDataM,SampleFreqM,SmoothingM,SettledPctM,LevelVsTimeM);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        CHECK_CLOSE(SettlingTimeL,SettlingTimeM[*si],1e-6);
        CHECK_ARRAY_CLOSE(LevelVsTime,LevelVsTimeM[*si],SAMPLES,1e-6);
    }

   // Calculate Freq Settling time    
    FloatM1D  FreqDataM(SAMPLES_F);
    FloatM1D  FreqVsTimeM(SAMPLES_F,0);
    FreqDataM = FreqData;
    SampleFreqM = 8.192E6;                    
    SmoothingM  = 16;                  
    SettledPctM = 80;                    
    SettlingTimeM = MATH.SettlingTimeCalc(FREQ_SETTLING,FreqDataM,SampleFreqM,SmoothingM,SettledPctM,FreqVsTimeM);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        CHECK_CLOSE(SettlingTimeF,SettlingTimeM[*si],1e-6);
        for(int i = 0; i < SAMPLES_F; i++ )
            CHECK_CLOSE(FreqVsTime[i]/1e6,FreqVsTimeM[*si][i]/1e6,1e-2);
    }
}
		                        
	

static bool SetupSites()
{
	int NUM_LOADED_SITES = 4;

	SITE arr1[MAX_SUPPORTED_SITES];

	arr1[0] = SITE_1;
	arr1[1] = SITE_2;
	arr1[2] = SITE_3;
	arr1[3] = SITE_4;

	utl_Sites::SetLoadedSites(arr1, NUM_LOADED_SITES);

	return true;
}


SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
