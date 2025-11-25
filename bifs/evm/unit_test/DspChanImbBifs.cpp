// ****************************** Unison ***************************************
// DspChanImbBifs.cpp
// Unit test code for DspChanImbal bif function
// ****************************** Unison ***************************************
#include <math.h>
#include <fstream>
#include <sys/stat.h>
#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
#include <unit_test/LtxSutMacros.h>

//#define CHECK_UNIMPLEMENTED
#define USE_NS
#include "fftw_mgr.h"
#include "include/intp_sts.h"
#include "include/tc_sts.h"
#include <malloc.h>

using namespace std;

// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime()
{
    struct timeval value;
    double Ret = 0.0;
    if( gettimeofday( &value, NULL ) == 0 )  
    {
        Ret = ( (double)value.tv_sec + ( (double)value.tv_usec * 1e-6 ) );
    }
    return Ret;
}

// ***************************************************************************** 

#define ARRAY_SIZE_1    100
#define ARRAY_SIZE_1_COUNT  10  // ARRAY_SIZE_1 should be the multiple of these 2
#define ARRAY_SIZE_1_RSLT   10
#define ARRAY_SIZE_2    20
#define ARRAY_SIZE_3    10
#define F_VAL       0.0
#define ERROR_LIMIT  1e-11
#define LOADED_SITES_NUM 4


static LWORD   mag_power_fft_d( BOOL mag, LWORD len, DOUBLE* in_arr, DOUBLE* out_arr)
{
    dpFFTW::fftw_real   *in, *out, *ptr;
    dpFFTW::fftw_real   *arr = NULL;
    LWORD                i, j, k, sts = STS_OK;
    DOUBLE               dc, nyq, tmp;

    in  = (dpFFTW::fftw_real*)in_arr;
    out = (dpFFTW::fftw_real*)out_arr;

    arr = (dpFFTW::fftw_real*)calloc( len, sizeof(DOUBLE) );

    if( !arr )
    {
        sts = TC_OUT_OF_MEMORY;
        return sts;
    }

    memcpy( arr, in_arr, len*sizeof(DOUBLE) );

    if( !out )  /* return data in the input array */
        ptr = in;
    else
        ptr = out;

    sts = dpFFTW::RealFFT.forwardFFT( len, in, arr );

    if( sts == STS_OK )
    {
        dc  = arr[0] * arr[0];
        nyq = arr[1] * arr[1];

        for( i=1, j=2, k=3; k<len; i++, j+=2, k+=2 )
        {
            tmp  = arr[j]*arr[j];
            tmp += arr[k]*arr[k];
            ptr[i] = ( mag ? sqrt( tmp ) : tmp );
        }
        ptr[0]      = (dpFFTW::fftw_real)( mag ? sqrt( dc ) : dc );
        ptr[len/2]  = (dpFFTW::fftw_real)( mag ? sqrt( nyq ) : nyq );
    }

    if( arr ) free( arr );

    return sts;
}
//###########################################################################
//#############  Envision meas_frequency_d to use in GOLD calc ##############
//###########################################################################

static int meas_freq_last_len = 0;
static double *meas_freq_window = 0;

static const int meas_freq_nr_results = 9;
static const int meas_freq_amp_width  = 7;

INT meas_frequency_d(DOUBLE f_sampl, DOUBLE offset, DOUBLE *in_arr, LWORD in_len_bytes,
                            DOUBLE *out_arr, LWORD out_len_bytes, DOUBLE *out_ph_arr, 
                            LWORD out_ph_len_bytes, DOUBLE *out_res )
{
    DOUBLE              wnd_scale_factor;
    DOUBLE              off_bins;
    DOUBLE              low_spur_bin, high_spur_bin;
    DOUBLE              results[meas_freq_nr_results];
    INT                 cur_idx;
    DOUBLE             *input = NULL, *out_ph_tmp_arr = NULL;
    INT                 low_spur_idx, high_spur_idx, len_2;
    LWORD               length, ier, start_idx, stop_idx;
    INT                 ii;
    DOUBLE              max_val = 0.0;
    LWORD               max_idx = 0;
    DOUBLE              var1, var2, bin, rms_sum;
    DOUBLE              dc, sum;

    //clean results table
    memset( results, 0, meas_freq_nr_results*sizeof(DOUBLE) );

    length = in_len_bytes/sizeof(DOUBLE);
    len_2  = length/2;
   
    if((out_len_bytes/sizeof(DOUBLE)) != (len_2 + 1))
    {
        return (INTP_BAD_ARR_SIZE);
    }
    if(out_ph_arr && ((out_ph_len_bytes/sizeof(DOUBLE)) != length))
    {
        return (INTP_BAD_ARR_SIZE);
    }
    //generate rosenfeld window
    if( meas_freq_last_len != length )
    {
        if( meas_freq_window )
            free( meas_freq_window );

        meas_freq_window = (DOUBLE*)memalign( sizeof(DOUBLE), length*sizeof(DOUBLE) );
        if( !meas_freq_window )
        {
            return ( 55);
        }
        meas_freq_last_len = length;

        memset( meas_freq_window, 0, length*sizeof(DOUBLE));

        //calculate the meas_freq_window
        meas_freq_window[0] = 0.762;
        meas_freq_window[2] = -1.00;
        meas_freq_window[4] = 0.238;

        //call the inverse fft
        dpFFTW::RealFFT.inverseFFT( length, (dpFFTW::fftw_real*)meas_freq_window );
        
        //normalize the window to the unity power gain
        for(ii=0, rms_sum=0; ii<length; ii++ )
            rms_sum += meas_freq_window[ii]*meas_freq_window[ii];
        
        wnd_scale_factor = sqrt( (DOUBLE)length / rms_sum );

        for( ii=0; ii<length; ii++ )
            meas_freq_window[ii] *= wnd_scale_factor;
    }

    sum = 0;
    //remove dc component
    for(ii = 0; ii < length; ii++)
        sum = sum + in_arr[ii];

    dc = sum/length; 
    for(ii = 0; ii < length; ii++)
        in_arr[ii] = in_arr[ii] - dc;
    
    ///make a local, windowed copy of the array
    input = (DOUBLE*)memalign(sizeof(DOUBLE), in_len_bytes );
    if( !input )
    {
        return ( 55);
    }

    memcpy( input, in_arr, in_len_bytes );
    for( ii=0; ii<length; ii++ )
    {
        input[ii] *= meas_freq_window[ii];
    }
    if(out_ph_arr)
    {

        out_ph_tmp_arr = (DOUBLE*)memalign( sizeof(DOUBLE), out_ph_len_bytes );
        if(!out_ph_tmp_arr)
        {
            return ( 55);
        }
        memcpy(out_ph_tmp_arr,input, in_len_bytes);
        ier = dpFFTW::RealFFT.forwardFFT( length, (dpFFTW::fftw_real*)out_ph_tmp_arr);
        if( ier )
        {
            if(input) free(input);
            if(out_ph_tmp_arr) free(out_ph_tmp_arr);
            return ( ier );
        }
        memcpy(out_ph_arr,out_ph_tmp_arr,in_len_bytes);
        free(out_ph_tmp_arr);
    }
    //take a mag fft
    ier = mag_power_fft_d( YES, length, input, NULL );
    if( ier )
    {
        if(input) free(input);
        return ( ier );
    }

    //search for the maximum
    start_idx = 2;
    stop_idx = length/2;
    for( ii=start_idx; ii<=stop_idx; ii++ )
    {
        if( input[ii] > max_val )
        {
            max_val = input[ii];
            max_idx = ii;
        }
    }
    //interpolate major frequency
    if( max_idx > 1 && max_idx < (length/2-1) )
    {
        var1 = input[max_idx+1] - input[max_idx-1];
        var2 = 0.475 * ( input[max_idx+2] - input[max_idx-2] );
        bin = max_idx + (var1 - var2)*1.22453/input[max_idx];
        results[0] = bin * f_sampl / (DOUBLE)length;

        //calculate magnitude
        for( ii=0, rms_sum=0; ii< meas_freq_amp_width; ii++ )
        {
            cur_idx = max_idx-(meas_freq_amp_width/2)+ii;
            if(cur_idx < 0 || cur_idx > len_2 )
                continue;
            rms_sum += input[cur_idx]*input[cur_idx];
        }
        
        results[1] = sqrt( rms_sum/2 );
        results[2] = (INT)(bin + 0.5) + 1; // plus 1 because in Cadence index starts from 1 not 0

        if( offset != 0.0 )
        {
            //calculate offset in bins
            off_bins = offset/f_sampl*(DOUBLE)length;
    
            low_spur_idx  = max_idx - (INT)floor(off_bins + 0.5);
            high_spur_idx = max_idx + (INT)floor(off_bins + 0.5);
    
            //calculate lower spurious component
            if( low_spur_idx > 1 &&  low_spur_idx < (length/2-1) )
            {
                var1 = input[low_spur_idx+1] - input[low_spur_idx-1];
                var2 = 0.475 * ( input[low_spur_idx+2] - input[low_spur_idx-2] );
                low_spur_bin = low_spur_idx + (var1 - var2)*1.22453/input[low_spur_idx];
            
                for( ii=0, rms_sum=0.0; ii<meas_freq_amp_width; ii++ )
                {
                    cur_idx = low_spur_idx-(meas_freq_amp_width/2)+ii;
                    if( cur_idx < 0 || cur_idx > len_2 )
                        continue;
                    rms_sum += input[cur_idx]*input[cur_idx];
                }
                results[3] = low_spur_bin*f_sampl/(DOUBLE)length;
                results[4] = sqrt( rms_sum / 2 );
                results[5] = low_spur_idx + 1;
            }
    
            //calculate higher spurious component
            if( high_spur_idx > 1 &&  high_spur_idx < (length/2-1) )
            {
                var1 = input[high_spur_idx+1] - input[high_spur_idx-1];
                var2 = 0.475 * ( input[high_spur_idx+2] - input[high_spur_idx-2] );
                high_spur_bin = high_spur_idx + (var1 - var2)*1.22453/input[high_spur_idx];
    
                for( ii=0, rms_sum=0.0; ii<meas_freq_amp_width; ii++ )
                {
                    cur_idx = high_spur_idx-(meas_freq_amp_width/2)+ii;
                    if( cur_idx < 0 || cur_idx > len_2 )
                        continue;
                    rms_sum += input[cur_idx]*input[cur_idx];
                }
                results[6] = high_spur_bin*f_sampl/(DOUBLE)length;
                results[7] = sqrt( rms_sum/2 );
                results[8] = high_spur_idx + 1;
            }
    
        }
    }
    
    //copy results to destination
    memcpy( out_res, results, meas_freq_nr_results*sizeof(DOUBLE) );
    memcpy( out_arr, input, (len_2 + 1) * sizeof(DOUBLE));

    
    //add dc component back in
    out_arr[0] = out_arr[0] + dc;
    
    if(input)
        free(input);
    return 0;
}

//###########################################################################
//#############  Envision chan_imbal_d to use as GOLD calc ##################
//###########################################################################

#define  PI              M_PI
#define  RAD_TO_DEG      ( 180.0 / PI )
static const    WORD       chan_imbal_results   = 10;
void chan_imbal_d( double* t_arr, int t_len, double samp_freq, 
                            double* mag_arr, int m_len, bool res_typ, bool use_window, double* outResult )
{
    const INT            DEGREE = 1, CHAN_PAIR = 2;
    DOUBLE               *dsp_meas_freq_res = NULL;
    LWORD                t_len_2, m_len_2;
    DOUBLE              *mag_fft_arr = NULL;
    DOUBLE               c_12[CHAN_PAIR][2];    
    DOUBLE               c_1[2];
    DOUBLE               c_2[2];
    DOUBLE               c_1_div_2[2],c_1_div_2_pol[2];
    DOUBLE               modifier;
    //DOUBLE             p_arr[CHAN_PAIR][2];
    DOUBLE               m_arr[CHAN_PAIR];
    DOUBLE               m_delta, ph_delta;
    LWORD                ier = STS_OK;
    INT                  i,j;
    FAST DOUBLE          max_val ;
    WORD                 max_index ;
    INT                  freq_bin_arr[CHAN_PAIR];
    INT                  freq_idx_arr[CHAN_PAIR];
    DOUBLE               freq_arr[CHAN_PAIR];
    DOUBLE               results[chan_imbal_results];
    INT                  freq_bin;   
    DOUBLE              *ph_arr = NULL;

       
    t_len_2    = t_len/2;
    m_len_2    = m_len/2;
    int t_arr_size_bytes = t_len * sizeof(double);
    int mag_arr_size_bytes = m_len * sizeof(double);
    
    /* check for valid data size */
    if(m_len != (t_len_2 + 2))
    {
        return;
    }
    

    ph_arr  = (DOUBLE *)memalign(sizeof(DOUBLE),t_arr_size_bytes/2);
    if(!ph_arr)
    {
        return;
    }
    if(use_window)
    {
        dsp_meas_freq_res = (DOUBLE *)memalign(sizeof(DOUBLE), sizeof(DOUBLE) * 9);
        if(!dsp_meas_freq_res)
        {
            if(ph_arr)
                free(ph_arr);
            return;
        }     
    }
    else
    {
        mag_fft_arr   = (DOUBLE*)memalign( sizeof(DOUBLE), t_arr_size_bytes/2 );
        if(!mag_fft_arr)
        {
            if(ph_arr)
                free(ph_arr);
            return;
        }
    }
    for(i = 0; i < CHAN_PAIR; i++)
    {
        if(use_window)
        {
            ier = meas_frequency_d(samp_freq,0,&t_arr[i*t_len_2],t_arr_size_bytes/2,
                                   &mag_arr[i*m_len_2],mag_arr_size_bytes/2,
                                   ph_arr,t_arr_size_bytes/2,dsp_meas_freq_res);
            if(ier != STS_OK)
                goto err; 

            m_arr[i] = dsp_meas_freq_res[1] * sqrt(2.0);
            freq_idx_arr[i] = (INT)dsp_meas_freq_res[2];
            freq_arr[i]     = dsp_meas_freq_res[0];
        }
        else
        {
            memcpy(mag_fft_arr,&t_arr[i*t_len_2],t_arr_size_bytes/2);
            ier = mag_power_fft_d( YES, t_len_2, mag_fft_arr, NULL );
            if( ier != STS_OK)
            {
                goto err;
            }
            memcpy(ph_arr,&t_arr[i*t_len_2],t_arr_size_bytes/2);
            ier = dpFFTW::RealFFT.forwardFFT( t_len_2, ph_arr);
            if( ier != STS_OK )
            {
                goto err;
            }
            max_val   =  mag_fft_arr[1] ;
            max_index =  2 ;
            for (j = 2; j < m_len_2; j++ )
            {
                if ( mag_fft_arr[j] > max_val )
                {
                    max_val   = mag_fft_arr[j] ;
                    max_index = (COUNT)j;
                }
            }

            memcpy(&mag_arr[i*m_len_2], mag_fft_arr,mag_arr_size_bytes/2); 
            freq_idx_arr[i] = max_index + 1; /* Cadence max index */
            m_arr[i]        = max_val;
            freq_arr[i]     = (samp_freq/t_len_2) * max_index;
            
            
        }

        freq_bin_arr[i] = freq_idx_arr[i];
        freq_bin = freq_bin_arr[i];

       c_12[i][0] = ph_arr[2 * freq_bin  - 2 ];  // Real
        c_12[i][1] = ph_arr[2 * freq_bin  - 1]; // Img
      

    }
    m_delta  = m_arr[0] - m_arr[1];

modifier    = res_typ ? RAD_TO_DEG : 1.0;
//cartesian to polar

    c_1[0] = sqrt(pow(c_12[0][0],2)+ pow(c_12[0][1],2));
    if (c_12[0][0]== 0.0  && c_12[0][1] ==0.0)
    c_1[1] = 0.0;
    else
    c_1[1] = atan2(c_12[0][1],c_12[0][0]) * modifier;


    c_2[0] = sqrt(pow(c_12[1][0],2)+ pow(c_12[1][1],2));
    if (c_12[1][0]== 0.0  && c_12[1][1] ==0.0)
    c_2[1] = 0.0;
    else
    c_2[1] = atan2(c_12[1][1],c_12[1][0]) * modifier;


//complex divide 
    if (c_12[1][0] == 0.0 && c_12[1][1] == 0.0 )
    {
    goto err;
    }
    else
    {
        c_1_div_2 [0] = ((c_12[0][0]*c_12[1][0])+(c_12[0][1]*c_12[1][1]))/((c_12[1][0]*c_12[1][0])+(c_12[1][1]*c_12[1][1])); //real
        c_1_div_2 [1] = ((c_12[0][1]*c_12[1][0])-(c_12[0][0]*c_12[1][1]))/((c_12[1][0]*c_12[1][0])+(c_12[1][1]*c_12[1][1])); //img
    }
// cartesian to polar 
//out_arr[2*i] = sqrt(pow(arr[2*i],2)+ pow(arr[2*i+1],2));


        c_1_div_2_pol[0] = sqrt(pow(c_1_div_2[0],2)+ pow(c_1_div_2[1] ,2));
    if (c_1_div_2[0]== 0.0  && c_1_div_2[1] ==0.0)
        c_1_div_2_pol[1] = 0.0;
    else
        c_1_div_2_pol[1] = atan2(c_1_div_2[1],c_1_div_2[0]) * modifier;

    ph_delta = c_1_div_2_pol[1];



    results[0] = m_arr[0];
    results[1] = m_arr[1];
    results[2] = m_delta;
    results[3] = c_1[1];
    results[4] = c_2[1];
    results[5] = ph_delta;
    results[6] = freq_arr[0];
    results[7] = freq_arr[1];
    results[8] = freq_bin_arr[0];
    results[9 ]= freq_bin_arr[1];

    memcpy((DOUBLE*)outResult,results,chan_imbal_results * sizeof(DOUBLE)); 
  err:
    if( mag_fft_arr )        free(mag_fft_arr);
    if( dsp_meas_freq_res )  free(dsp_meas_freq_res);
    if( ph_arr )             free(ph_arr);
    if( ier != STS_OK )      return;

}

void swapFloatByteOrder(char *fourbytes)
{
    if(!fourbytes) return;
    
    unsigned int buf;
    memcpy((void*)&buf, (void*)fourbytes, sizeof(float));
    unsigned int rev_buf = ((((unsigned int)(buf) & 0xff000000) >> 24) |
                            (((unsigned int)(buf) & 0x00ff0000) >> 8)  |
                            (((unsigned int)(buf) & 0x0000ff00) << 8)  |
                            (((unsigned int)(buf) & 0x000000ff) << 24));
    
    memcpy((void*)fourbytes, (void*)&rev_buf, sizeof(float));
}

//###########################################################################
//#############  DspChanImbal   Single site arrays   ########################
//###########################################################################

TEST( DspChanImbalS )
{
    FloatS2D input_arr;
    FloatS2D output_arr;
    BoolS degree = true;
    BoolS window_on = true;
    FloatS1D results_arr;
    
    const unsigned carrierCycles = 16;
    const unsigned sampleRate = 1024;
    const unsigned size_in = sampleRate*carrierCycles;
    const unsigned size_out = size_in/2+1;
    const unsigned signalCycles = 2;
    const double modulationAmplitude = 0.01;

        
    // Input parameter check: empty arrays
    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 0, results_arr.GetSize() );
    std::cout << "-------" << std::endl; 
    
    // Input parameter check: empty first dimension
    input_arr.ResizeDimension( 2, 2, 0.0 );
    output_arr.ResizeDimension( 2, 2, 0.0 );

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 0, results_arr.GetSize() );
    std::cout << "-------" << std::endl; 
    
    // Input parameter check: not power of 2 second dimension
    input_arr.ResizeDimension( 1, 1000, 0.0 );
    output_arr.ResizeDimension( 1, 1000, 0.0 );

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 0, results_arr.GetSize() );
    std::cout << "-------" << std::endl;     

    // Input parameter check: output array wrong size
    input_arr.ResizeDimension( 1, size_in, 0.0 );

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 0, results_arr.GetSize() );
                
    std::cout << "-------" << std::endl;    

    // Check 0.0 filled arrays
    output_arr.ResizeDimension( 1, size_out, 0.0 );

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 10, results_arr.GetSize() );
    CHECK_CLOSE( 0.0, results_arr[0], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[1], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[2], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[4], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[5], ERROR_LIMIT );
    
    std::cout << "-------" << std::endl;    
    
    // Check 0.0 filled arrays with other branch
    window_on = false;
    degree = false;

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 10, results_arr.GetSize() );
    CHECK_CLOSE( 0.0, results_arr[0], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[1], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[2], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[4], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[5], ERROR_LIMIT );

    std::cout << "-------" << std::endl;    
    

    // Check simple without windowing 
    input_arr.ResizeDimension( 1, size_in, 0.0 );
    output_arr.ResizeDimension( 1, size_out, 0.0 );
    window_on = false;
    degree = true;

    double input_env[2][size_in];
    double output_env[2][size_out];
    double results_env[10];
    
    double magnitude_imb = 0.25;
    double phase_imb = 5;// degree
                
    for( int i=0; i<size_in; i++ )
    {
        input_arr[0][i] = input_env[0][i] = cos( M_PI*2*carrierCycles*i/(double)size_in );
        input_arr[1][i] = input_env[1][i] = (1+magnitude_imb) * sin(M_PI*2*carrierCycles*i/(double)size_in + phase_imb*M_PI/180);
    }
    
    // Run Envision version to get GOLD results
    chan_imbal_d( &input_env[0][0], size_in*2, sampleRate, &output_env[0][0], size_out*2, degree, window_on, &results_env[0] );
    
    // Run new version
    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    
    // Compare expected results
    CHECK_EQUAL( 10, results_arr.GetSize() );
    CHECK_CLOSE( 1.0                 , results_arr[0], ERROR_LIMIT ); 
    CHECK_CLOSE( 1.0 + magnitude_imb , results_arr[1], ERROR_LIMIT );
    CHECK_CLOSE( -magnitude_imb      , results_arr[2], ERROR_LIMIT ); // - because ch1 - ch2
    CHECK_CLOSE( 0.0                 , results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( -90 + phase_imb     , results_arr[4], ERROR_LIMIT ); // -90 because ch2 sin
    CHECK_CLOSE( -(-90 + phase_imb)  , results_arr[5], ERROR_LIMIT ); // - because ch1 - ch2

   
    // Compare envision GOLD results
    CHECK_ARRAY_CLOSE( results_env, results_arr, 10, ERROR_LIMIT );        
    for( int i=0; i<size_out; i++ )
    {
        CHECK_CLOSE( output_env[0][i], output_arr[0][i], ERROR_LIMIT );
        CHECK_CLOSE( output_env[1][i], output_arr[1][i], ERROR_LIMIT );
    }
    
    std::cout << "-------" << std::endl;   

    // Check with windowing
    input_arr.ResizeDimension( 1, size_in, 0.0 );
    output_arr.ResizeDimension( 1, size_out, 0.0 );
    window_on = true;
    degree = false;
   
    magnitude_imb = 0.15;
    phase_imb = M_PI/20;// rad
                   
    for( int i=0; i<size_in; i++ )
    {
        double modulationSignal = sin(M_PI*2*signalCycles*i/(double)size_in) * modulationAmplitude;
        double carrierPhase     = M_PI*2*carrierCycles*i/(double)size_in;
        input_arr[0][i] = input_env[0][i] = cos(carrierPhase + modulationSignal);
        input_arr[1][i] = input_env[1][i] = (1+magnitude_imb) * sin(carrierPhase + modulationSignal + phase_imb);
    }
    
    // Run Envision version to get GOLD results
    chan_imbal_d( &input_env[0][0], size_in*2, sampleRate, &output_env[0][0], size_out*2, degree, window_on, &results_env[0] );
    
    // Run new version
    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    
    // Compare expected results
    CHECK_EQUAL( 10, results_arr.GetSize() );
    // magnitude checks are not exactly predicted because of modulation amplitude, but must be equal to GOLD
    CHECK_CLOSE( 1.0                 , results_arr[0], 1e-6 );
    CHECK_CLOSE( 1.0 + magnitude_imb , results_arr[1], 1e-6 );
    CHECK_CLOSE( -magnitude_imb      , results_arr[2], 1e-6 ); // - because ch1 - ch2
    CHECK_CLOSE( 0.0                 , results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( -M_PI/2 + M_PI/20   , results_arr[4], ERROR_LIMIT ); // -M_PI/2 because ch2 sin
    CHECK_CLOSE( -(-M_PI/2 + M_PI/20), results_arr[5], ERROR_LIMIT ); // - because ch1 - ch2
    
    // Compare envision GOLD results
    CHECK_ARRAY_CLOSE( results_env, results_arr, 10, ERROR_LIMIT );        
    for( int i=0; i<size_out; i++ )
    {
        CHECK_CLOSE( output_env[0][i], output_arr[0][i], ERROR_LIMIT );
        CHECK_CLOSE( output_env[1][i], output_arr[1][i], ERROR_LIMIT );
    }
}



//###########################################################################
//#############  DspChanImbal   Multi site arrays   ########################
//###########################################################################

TEST( DspChanImbalM )
{
    FloatM2D input_arr;
    FloatM2D output_arr;
    BoolS degree = true;
    BoolS window_on = true;
    FloatM1D results_arr;
    
    const unsigned carrierCycles = 16;
    const unsigned sampleRate = 1024;
    const unsigned size_in = sampleRate*carrierCycles;
    const unsigned size_out = size_in/2+1;
    const unsigned signalCycles = 2;
    const double modulationAmplitude = 0.01;

        
    // Input parameter check: empty arrays
    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 0, results_arr.GetSize() );
    std::cout << "-------" << std::endl; 
    
    // Input parameter check: empty first dimension
    input_arr.ResizeDimension( 2, 2, 0.0 );
    output_arr.ResizeDimension( 2, 2, 0.0 );

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 0, results_arr.GetSize() );
    std::cout << "-------" << std::endl; 
    
    // Input parameter check: not power of 2 second dimension
    input_arr.ResizeDimension( 1, 1000, 0.0 );
    output_arr.ResizeDimension( 1, 1000, 0.0 );

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 0, results_arr.GetSize() );
    std::cout << "-------" << std::endl;     

    // Input parameter check: output array wrong size
    input_arr.ResizeDimension( 1, size_in, 0.0 );

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 0, results_arr.GetSize() );
                
    std::cout << "-------" << std::endl;    

    // Check 0.0 filled arrays
    output_arr.ResizeDimension( 1, size_out, 0.0 );

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 10, results_arr.GetSize() );
    CHECK_CLOSE( 0.0, results_arr[0], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[1], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[2], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[4], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[5], ERROR_LIMIT );
    
    std::cout << "-------" << std::endl;    
    
    // Check 0.0 filled arrays with other branch
    window_on = false;
    degree = false;

    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    CHECK_EQUAL( 10, results_arr.GetSize() );
    CHECK_CLOSE( 0.0, results_arr[0], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[1], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[2], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[4], ERROR_LIMIT );
    CHECK_CLOSE( 0.0, results_arr[5], ERROR_LIMIT );

    std::cout << "-------" << std::endl;    

    // Check simple without windowing 
    input_arr.ResizeDimension( 1, size_in, 0.0 );
    output_arr.ResizeDimension( 1, size_out, 0.0 );
    window_on = false;
    degree = true;

    double input_env[2][size_in];
    double output_env[2][size_out];
    double results_env[10];
    
    double magnitude_imb = 0.25;
    double phase_imb = 5;// degree
                
    for( int i=0; i<size_in; i++ )
    {
        input_env[0][i] = cos( M_PI*2*carrierCycles*i/(double)size_in );
        input_env[1][i] = (1+magnitude_imb) * sin(M_PI*2*carrierCycles*i/(double)size_in + phase_imb*M_PI/180);
    }
    
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i=0; i<size_in; i++ )
        {
            input_arr[*si][0][i] = input_env[0][i];
            input_arr[*si][1][i] = input_env[1][i];
        }
    }
        
    // Run Envision version to get GOLD results
    chan_imbal_d( &input_env[0][0], size_in*2, sampleRate, &output_env[0][0], size_out*2, degree, window_on, &results_env[0] );
    
    // Run new version
    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    
    // Compare expected results
    CHECK_EQUAL( 10, results_arr.GetSize() );
    CHECK_CLOSE( 1.0                 , results_arr[0], ERROR_LIMIT ); 
    CHECK_CLOSE( 1.0 + magnitude_imb , results_arr[1], ERROR_LIMIT );
    CHECK_CLOSE( -magnitude_imb      , results_arr[2], ERROR_LIMIT ); // - because ch1 - ch2
    CHECK_CLOSE( 0.0                 , results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( -90 + phase_imb     , results_arr[4], ERROR_LIMIT ); // -90 because ch2 sin
    CHECK_CLOSE( -(-90 + phase_imb)  , results_arr[5], ERROR_LIMIT ); // - because ch1 - ch2

   
    // Compare envision GOLD results
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        CHECK_ARRAY_CLOSE( results_env, results_arr[*si], 10, ERROR_LIMIT );        
        for( int i=0; i<size_out; i++ )
        {
            CHECK_CLOSE( output_env[0][i], output_arr[*si][0][i], ERROR_LIMIT );
            CHECK_CLOSE( output_env[1][i], output_arr[*si][1][i], ERROR_LIMIT );
        }
    }
    
    std::cout << "-------" << std::endl;   

    // Check with windowing
    input_arr.ResizeDimension( 1, size_in, 0.0 );
    output_arr.ResizeDimension( 1, size_out, 0.0 );
    window_on = true;
    degree = false;
   
    magnitude_imb = 0.15;
    phase_imb = M_PI/20;// rad
                   
    for( int i=0; i<size_in; i++ )
    {
        double modulationSignal = sin(M_PI*2*signalCycles*i/(double)size_in) * modulationAmplitude;
        double carrierPhase     = M_PI*2*carrierCycles*i/(double)size_in;
        input_env[0][i] = cos(carrierPhase + modulationSignal);
        input_env[1][i] = (1+magnitude_imb) * sin(carrierPhase + modulationSignal + phase_imb);
    }

    // Copy input to our input array with different indexing
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        for( int i=0; i<size_in; i++ )
        {
            input_arr[*si][0][i] = input_env[0][i];
            input_arr[*si][1][i] = input_env[1][i];
        }
    }
        
    // Run Envision version to get GOLD results
    chan_imbal_d( &input_env[0][0], size_in*2, sampleRate, &output_env[0][0], size_out*2, degree, window_on, &results_env[0] );
    
    // Run new version
    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    
    // Compare expected results
    CHECK_EQUAL( 10, results_arr.GetSize() );
    // magnitude checks are not exactly predicted because of modulation amplitude, but must be equal to GOLD
    CHECK_CLOSE( 1.0                 , results_arr[0], 1e-6 );
    CHECK_CLOSE( 1.0 + magnitude_imb , results_arr[1], 1e-6 );
    CHECK_CLOSE( -magnitude_imb      , results_arr[2], 1e-6 ); // - because ch1 - ch2
    CHECK_CLOSE( 0.0                 , results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( -M_PI/2 + M_PI/20   , results_arr[4], ERROR_LIMIT ); // -M_PI/2 because ch2 sin
    CHECK_CLOSE( -(-M_PI/2 + M_PI/20), results_arr[5], ERROR_LIMIT ); // - because ch1 - ch2
    
    // Compare envision GOLD results
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        CHECK_ARRAY_CLOSE( results_env, results_arr[*si], 10, ERROR_LIMIT );        
        for( int i=0; i<size_out; i++ )
        {
            CHECK_CLOSE( output_env[0][i], output_arr[*si][0][i], ERROR_LIMIT );
            CHECK_CLOSE( output_env[1][i], output_arr[*si][1][i], ERROR_LIMIT );
        }
    }
    
    //----test case for multi site testing, with different input data for sites.
    int NumSamples = 8192;
    FloatS dblFs (16e06); //16 MHz
    FloatM1D time_I(NumSamples),time_Q(NumSamples);
    FloatM2D time_IQ_Cap(2,NumSamples);
    
    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        if (*si == SITE_1 || *si == SITE_3)
            for (int i = 0; i< NumSamples; i++)
            {
                time_I[*si][i] = i+1;
                time_Q[*si][i] = i/2;
            }
        else  // SITE_2 and SITE_4
            for (int i = 0; i< NumSamples; i++)
            {
                time_I[*si][i] = i/2;
                time_Q[*si][i] = i+1;
            }
    }
    
    time_IQ_Cap.SetValue(0, time_I);
    time_IQ_Cap.SetValue(1, time_Q);
   
    FloatM2D magfft_ary(2, NumSamples/2+1);

    results_arr = EVM.DspChanImb(time_IQ_Cap, dblFs , magfft_ary, true, false);

    for( SiteIter si=ActiveSites.Begin(); !si.End(); ++si )
    {
        if (*si == SITE_1 || *si == SITE_3)
        {
            CHECK_CLOSE( 2607.59,   results_arr[*si][0], 1e-2 );
            CHECK_CLOSE( 1303.8,    results_arr[*si][1], 1e-1 );
            CHECK_CLOSE( 1303.8,    results_arr[*si][2], 1e-1 );
            CHECK_CLOSE( 90.022,    results_arr[*si][3], 1e-2 );
            CHECK_CLOSE( 90.022,    results_arr[*si][4], 1e-2 );
            CHECK_CLOSE( 0,         results_arr[*si][5], 1e-2 );
            CHECK_CLOSE( 1953.12,   results_arr[*si][6], 1e-2 );
            CHECK_CLOSE( 1953.12,   results_arr[*si][7], 1e-2 );
            CHECK_CLOSE( 2,         results_arr[*si][8], 1e-2 );
            CHECK_CLOSE( 2,         results_arr[*si][9], 1e-2 );
        }
        else
        {
            CHECK_CLOSE( 1303.8,    results_arr[*si][0], 1e-1 );
            CHECK_CLOSE( 2607.59,   results_arr[*si][1], 1e-2 );
            CHECK_CLOSE( -1303.8,   results_arr[*si][2], 1e-1 );
            CHECK_CLOSE( 90.022,    results_arr[*si][3], 1e-2 );
            CHECK_CLOSE( 90.022,    results_arr[*si][4], 1e-2 );
            CHECK_CLOSE( 0,         results_arr[*si][5], 1e-2 );
            CHECK_CLOSE( 1953.12,   results_arr[*si][6], 1e-2 );
            CHECK_CLOSE( 1953.12,   results_arr[*si][7], 1e-2 );
            CHECK_CLOSE( 2,         results_arr[*si][8], 1e-2 );
            CHECK_CLOSE( 2,         results_arr[*si][9], 1e-2 );
        }
    }
    std::cout << "-------" << std::endl;
}

//###########################################################################
//#############  DspChanImbal   Single site arrays from files  ##############
//###########################################################################

TEST( DspChanImbalSFile )
{
    FloatS2D input_arr;
    FloatS2D output_arr;
    BoolS degree = true;
    BoolS window_on = false;
    FloatS1D results_arr;
    FloatS sampleRate = 81.92*1e6;
    
    const unsigned size_in = 8192;
    const unsigned size_out = size_in/2+1;
    const unsigned size_res = 10;

    input_arr.ResizeDimension( 2, 2 );
    output_arr.ResizeDimension( 2, 2 );
    input_arr.ResizeDimension( 1, size_in, 0.0 );
    output_arr.ResizeDimension( 1, size_out, 0.0 );

    float input_arr_file[2][size_in];
    float output_arr_file[2][size_out];
    float results_arr_file[size_res];

    // Read GOLD files
    const char* str_input_arr_file = "/vobs/bifs/evm/unit_test/DspChanImbGoldBins/input_array.bin";
    const char* str_output_arr_file = "/vobs/bifs/evm/unit_test/DspChanImbGoldBins/output_mag_array.bin";
    const char* str_results_arr_file = "/vobs/bifs/evm/unit_test/DspChanImbGoldBins/results_array.bin";
    
    struct stat filestat;
    filestat.st_size = 0;
    stat( str_input_arr_file, &filestat );
    CHECK_EQUAL( sizeof(input_arr_file), filestat.st_size );
    if( sizeof(input_arr_file) != filestat.st_size )
        return;

    ifstream inputs_file( str_input_arr_file, ios::in | ios::binary );
    inputs_file.read( (char*)&input_arr_file, sizeof(input_arr_file) );
        
    filestat.st_size = 0;
    stat( str_output_arr_file, &filestat );
    CHECK_EQUAL( sizeof(output_arr_file), filestat.st_size );
    if( sizeof(output_arr_file) != filestat.st_size )
        return;

    ifstream outputs_file( str_output_arr_file, ios::in | ios::binary );
    outputs_file.read( (char*)&output_arr_file, sizeof(output_arr_file) );
        
    filestat.st_size = 0;
    stat( str_results_arr_file, &filestat );
    CHECK_EQUAL( sizeof(results_arr_file), filestat.st_size );
    if( sizeof(results_arr_file) != filestat.st_size )
        return;

    ifstream results_file( str_results_arr_file, ios::in | ios::binary );
    results_file.read( (char*)&results_arr_file, sizeof(results_arr_file) );
                                
    // Files contain floats with reverse byte order, so swap them
    for( int i=0; i<size_in; i++ )
    {
        swapFloatByteOrder( (char*)&input_arr_file[0][i] );
        swapFloatByteOrder( (char*)&input_arr_file[1][i] );        
    }

    for( int i=0; i<size_out; i++ )
    {
        swapFloatByteOrder( (char*)&output_arr_file[0][i] );
        swapFloatByteOrder( (char*)&output_arr_file[1][i] );        
    }

    for( int i=0; i<10; i++ )
        swapFloatByteOrder( (char*)&results_arr_file[i] );
                    
    // Copy GOLD input to our input array with different indexing
    for( int i=0; i<size_in; i++ )
    {
        input_arr[0][i] = input_arr_file[0][i];
        input_arr[1][i] = input_arr_file[1][i];
    }
    
    // Run new version
    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
       
    // Compare expected results with looser error because GOLDs are in float
    CHECK_ARRAY_CLOSE( results_arr_file, results_arr, size_res, 1e-6 );        
    for( int i=0; i<size_out; i++ )
    {
        CHECK_CLOSE( output_arr_file[0][i], output_arr[0][i], 1e-6 );
        CHECK_CLOSE( output_arr_file[1][i], output_arr[1][i], 1e-6 );
    }

    
    std::cout << "-------" << std::endl;       
}


TEST(Performance)
{
    std::cout << "Performance" << std::endl;
    struct timeval start, end;
  
    const unsigned carrierCycles = 16;
    const unsigned sampleRate = 1024;
    const unsigned size_in = sampleRate*carrierCycles;
    const unsigned size_out = size_in/2+1;
    const unsigned signalCycles = 2;
    const double modulationAmplitude = 0.01;

    FloatS2D input_arr(2, size_in, 0.0);
    FloatS2D output_arr(2, size_out, 0.0);

    BoolS window_on = false;
    BoolS degree = true;

    double input_env[2][size_in];
    double output_env[2][size_out];
    double results_env[10];
    
    double magnitude_imb = 0.25;
    double phase_imb = 5;// degree
                
    for( int i=0; i<size_in; i++ )
    {
        input_arr[0][i] = input_env[0][i] = cos( M_PI*2*carrierCycles*i/(double)size_in );
        input_arr[1][i] = input_env[1][i] = (1+magnitude_imb) * sin(M_PI*2*carrierCycles*i/(double)size_in + phase_imb*M_PI/180);
    }
    
    // Run new version
    FloatS1D results_arr;
    gettimeofday(&start, 0);
    results_arr = UTL_EVM::DspChanImb( input_arr, sampleRate, output_arr, degree, window_on );
    gettimeofday(&end, 0);
    signed int newDuration = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);

    // Run Envision version to get GOLD results
    gettimeofday(&start, 0);
    chan_imbal_d( &input_env[0][0], size_in*2, sampleRate, &output_env[0][0], size_out*2, degree, window_on, &results_env[0] );
    gettimeofday(&end, 0);
    signed int oldDuration = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);
    
    std::cout << "chan_imbal_d: " << oldDuration << " usec" << std::endl;
    std::cout << "UTL_EVM::DspChanImb: " << newDuration << " usec" << std::endl;
    
    // Compare expected results
    CHECK_EQUAL( 10, results_arr.GetSize() );
    CHECK_CLOSE( 1.0                 , results_arr[0], ERROR_LIMIT ); 
    CHECK_CLOSE( 1.0 + magnitude_imb , results_arr[1], ERROR_LIMIT );
    CHECK_CLOSE( -magnitude_imb      , results_arr[2], ERROR_LIMIT ); // - because ch1 - ch2
    CHECK_CLOSE( 0.0                 , results_arr[3], ERROR_LIMIT );
    CHECK_CLOSE( -90 + phase_imb     , results_arr[4], ERROR_LIMIT ); // -90 because ch2 sin
    CHECK_CLOSE( -(-90 + phase_imb)  , results_arr[5], ERROR_LIMIT ); // - because ch1 - ch2

    // Compare envision GOLD results
    CHECK_ARRAY_CLOSE( results_env, results_arr, 10, ERROR_LIMIT );        
    for( int i=0; i<size_out; i++ )
    {
        CHECK_CLOSE( output_env[0][i], output_arr[0][i], ERROR_LIMIT );
        CHECK_CLOSE( output_env[1][i], output_arr[1][i], ERROR_LIMIT );
    }
}


//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, LOADED_SITES_NUM);
    return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
