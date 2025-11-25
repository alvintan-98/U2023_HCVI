// ****************************** Unison ***************************************
// PhaseNoiseCalcBifs.cpp
// Unit test code for PhaseNoiseCalc bif function
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
#include <unit_test/LtxSutMacros.h>


/**/

 

#include    "include/mathfct.h"
#include    "include/tc_sts.h"


#define     USE_NS                  


#include "fftw_mgr.h"


static void v_pick (double *a, LWORD as, LWORD ai, double * b, LWORD bs, LWORD bi, LWORD n_elem);
static void v_atn2 (double * v1, LWORD i1, double *v2, LWORD i2, double * v3, LWORD i3, LWORD nel);

static double local_sum(double * a, LWORD nelem);

static LWORD Modulo_phase_ary (double *phase_ary_in, int in_size, double * res);

static LWORD best_fit_line    (double * v1, LCOUNT length, double * pOutArr );

static void calculate_best_fit_slope_offset( DOUBLE *arr, LWORD len, DOUBLE *slope, DOUBLE *offset );

static void Least_squares_fit (double * y_values, int in_size,double *x_values, double * intercept_slope);
static int myround(double val);
static void convf( double *v1,signed int i1,double *v2,signed int i2,signed int n2,double *v3, signed int i3,signed int n3);

static LWORD fir_filter_open (double * sig, signed int sig_elem, double * filt, signed int filt_elem, double * res, signed int res_elem);



extern LWORD mag_power_fft_f(BOOL mag, LWORD len, FLOAT *in_arr, FLOAT *out_arr=NULL);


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
static void Phase_noise_calculation (FLOAT *signal_array, LWORD in_size, DOUBLE sample_rate, FLOAT *freq_msr, DOUBLE video_bw, 
                                 FLOAT *offset_freq_ary, LWORD in_freq_sz, BOOL window_on, INT return_what,
                                 LWORD flt_code, LWORD out_sz, FLOAT *out_data)
{                                
 
#define POWER_FFT       1 
#define MAG_FFT         2
#define PN_DBC_HZ_LOG   3
#define INTEGRATED_PN   4
#define PHASE_TIME      5

     int       i;
     int       used_sz;
     double    bin_res;
     int       index;
     //double    dc_values [2];
     double    intercept_slope   [2];
     double    gain;
     double    offset, temp_offset;
     int k;
     double    bin_scale_db;
     int vbw;
     boolean   power_of_two;

     int       integrated_pn_start;
     int       integrated_pn_stop;
     double    integrated_pn;
     double    rms_phase_noise   [2];
     double    correction_db;
     double    correction_used_db;
     double    linear_used;
     double    local_window_enbw;

     double    *r_to_c=NULL;
     double    *signal_used=NULL;
     double    *phase_v_time=NULL;
     double    *phase_noise_time=NULL;
     double    *instant_freq_time=NULL;
     double    *best_fit=NULL;
     double    *phase_noise_windowed=NULL;
     double    *smoother=NULL;
     double    *x_ramp=NULL;
     double    *smoother_open=NULL;
     double    *idf=NULL;
     int      *in_freq_bin =NULL;
     double    *in_freq_fl=NULL;
     double    *log_plot=NULL;
     double    *pn_dbc_hz=NULL;
     double    *noise_window=NULL;
     double    *ramp=NULL;
     double    *temp_ary=NULL;

    flt_code=STS_OK;
    out_sz=0;

    used_sz = in_size;

    r_to_c= (DOUBLE*)calloc(used_sz*2, sizeof(double) );
    if( !r_to_c )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    temp_ary= (DOUBLE*)calloc(used_sz*2, sizeof(double) );
    if( !temp_ary )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    signal_used= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( !signal_used )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    phase_v_time= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( !phase_v_time )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    phase_noise_time= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( !phase_noise_time )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    instant_freq_time= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( !instant_freq_time )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    best_fit= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( !best_fit )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    phase_noise_windowed= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( !phase_noise_windowed )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    smoother= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( !smoother )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    x_ramp= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( ! x_ramp)
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    smoother_open= (DOUBLE*)calloc(used_sz+8192, sizeof(double) );
    if( !smoother_open )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    idf= (DOUBLE*)calloc(used_sz/2+1, sizeof(double) );
    if( !idf )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    in_freq_fl= (DOUBLE*)calloc(used_sz/2+1, sizeof(double) );
    if( !in_freq_fl )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    log_plot= (DOUBLE*)calloc(used_sz/2+1, sizeof(double) );
    if( !log_plot )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    pn_dbc_hz= (DOUBLE*)calloc(used_sz/2+1, sizeof(double) );
    if( ! pn_dbc_hz )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    noise_window= (DOUBLE*)calloc(used_sz, sizeof(double) );
    if( ! noise_window )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    ramp= (double*)calloc(used_sz, sizeof(double) );
    if( !ramp )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    in_freq_bin= (int*)calloc(used_sz/2+1, sizeof(int) );
    if( !in_freq_bin )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }

   bin_res = (sample_rate/double(used_sz));

   index                   = 1;
    for(i=0; i<used_sz*2; i++)
        r_to_c[i] = 0.0;
    for(i=0; i<used_sz; i++)
        signal_used [i] = 0.0;
    for(i=0; i<in_size; i++)
        signal_used [i] = signal_array[i];
    v_pick (signal_used, 0, 1, r_to_c, 0, 2, used_sz);
    flt_code = dpFFTW::CmplxFFT.forwardFFT( used_sz, (dpFFTW::fftw_complex*)r_to_c, (dpFFTW::fftw_complex*)temp_ary );
    if( flt_code != STS_OK ) goto error_lbl;

    for(i=0; i<2*used_sz; i++)
        r_to_c[i]=temp_ary[i];   

   //dc_values[0]= r_to_c [0];
   //dc_values[1]= r_to_c [1];

    for(i=0; i<20; i++)
        r_to_c [i]  = 0.0;
    for(i=used_sz-20; i<used_sz*2; i++)
        r_to_c [i]   = 0.0; //     -- make real
  
   
    for(i=0; i<used_sz*2; i++)
        temp_ary[i]=0.0;
    flt_code = dpFFTW::CmplxFFT.inverseFFT(used_sz, (dpFFTW::fftw_complex*)r_to_c, (dpFFTW::fftw_complex*)temp_ary );
    if( flt_code != STS_OK ) goto error_lbl;
    for(i=0; i<2*used_sz; i++)
        r_to_c[i]=temp_ary[i];
    for(i=0; i<used_sz; i++)
    {
        phase_v_time[i] = 0.0;
        instant_freq_time[i] = 0.0;
    }
    v_atn2 (&r_to_c[0], 2, &r_to_c[1], 2, instant_freq_time, 1, used_sz);

    flt_code= Modulo_phase_ary (instant_freq_time,used_sz,phase_v_time);  

    if(flt_code !=STS_OK)
        goto error_lbl;

   
    offset = 0.0;
    gain   = 1.0;

    ramp[0]=offset;
    for(i=1; i<used_sz; i++)
        ramp[i]=(i*gain)+offset;

    for(i=0; i<used_sz; i++)
        noise_window[i]=  0.0;

    noise_window [0]=  0.5;
    noise_window [2]= -0.5;
    flt_code= dpFFTW::RealFFT.inverseFFT (used_sz,(dpFFTW::fftw_real*)noise_window,(dpFFTW::fftw_real*)temp_ary);
    if( flt_code != STS_OK )
       goto error_lbl;
    for(i=0; i<used_sz; i++)
        noise_window[i]=temp_ary[i];

    offset=0.0;
    for(i=0; i<in_size; i++)
        offset+=noise_window[i]*noise_window[i];
    temp_offset=0.0;
    for(i=0; i<in_size; i++)
        temp_offset+=noise_window[i];
    temp_offset=temp_offset*temp_offset;

    local_window_enbw  = ((double)in_size)*offset/temp_offset;
    
    correction_db  = 10.0*log(local_window_enbw)/NATLOG_10;
    for(i=0; i<in_size; i++)
        noise_window [i] *=  sqrt( ((double)in_size) / offset);
/*
    temp_offset=0.0;
    for(i=0; i<in_size; i++)
        temp_offset+=noise_window[i];
    temp_offset=temp_offset*temp_offset;
    local_window_enbw  = ((double)in_size)*offset/temp_offset;
*/

    flt_code= best_fit_line (phase_v_time, in_size,best_fit);
    if( flt_code != STS_OK )
        goto error_lbl;

    for(i=0; i<used_sz; i++){
        x_ramp[i]= ramp[i] / sample_rate;       
        }
    Least_squares_fit (phase_v_time, in_size, x_ramp,intercept_slope);
    *freq_msr = intercept_slope[1]/(2.0*M_PI);
 
//TEMP Don't need to do    phase_noise_time[in_size: ] = 0.0;
    for(i=0; i<in_size; i++)
        phase_noise_time[i] = phase_v_time[i]-best_fit[i];

    for(i=0; i<used_sz; i++)
        phase_noise_windowed[i]= 0.0;
    if (window_on)
    {
        for(i=0;i<in_size; i++)
            phase_noise_windowed[i] = phase_noise_time[i]*noise_window[i];
        correction_used_db = correction_db;
        linear_used=local_window_enbw;	
    }
    else
    {
        for(i=0; i<used_sz; i++)
            phase_noise_windowed[i] = phase_noise_time[i];
        correction_used_db = 0.0;
        linear_used = 1.0;
    }
  

    if (return_what == PHASE_TIME)
    {
        for(i=0; i<in_size; i++)
	{
            out_data[i] = phase_noise_windowed[i];
	}
        out_sz=in_size;
        goto error_lbl;
    }
    else if (return_what == POWER_FFT)
    {
        for(i=0; i<(used_sz/2+1); i++)
            log_plot [i]= 0.0;
        flt_code = mag_power_fft_d(NO, used_sz, phase_noise_windowed,log_plot);// radians
        if(flt_code!=STS_OK)
            goto error_lbl;
        out_data[0]             = 1.0;
        for(i=1; i<in_size/2+1; i++)
	{
            out_data[i]=log_plot[i]/linear_used;
	    
	}
        out_sz=in_size/2+1;
        goto error_lbl;
    }
    else if (return_what == MAG_FFT)
    {
        for(i=0; i<(used_sz/2+1); i++)
            log_plot [i]= 0.0;
        flt_code = mag_power_fft_d(YES, used_sz, phase_noise_windowed,log_plot);// radians
        if(flt_code!=STS_OK)
            goto error_lbl;
        out_data[0]             = 1.0;
	linear_used = sqrt(linear_used);

        for(i=1; i<in_size/2+1; i++)
	{
            out_data[i]=log_plot[i]/linear_used;
	}
        out_sz=in_size/2+1;
        goto error_lbl;
    }
  
    for(i=0; i<used_sz; i++)
        smoother[i] = 0.0;
    bin_scale_db = 10.0*log(sample_rate/(double)used_sz)/NATLOG_10;

    for(i=0; i<(used_sz/2+1); i++)
        log_plot [i]= 0.0;
	
    flt_code = mag_power_fft_d(NO, used_sz, phase_noise_windowed,log_plot);// radians
    
    if(flt_code!=STS_OK)
        goto error_lbl;
    log_plot [0]             = 0.0;

    if (return_what == INTEGRATED_PN)
    {
        integrated_pn_start = (int)(fabs(offset_freq_ary[0])/bin_res +0.5) +1;
        integrated_pn_stop  = (int)(fabs(offset_freq_ary[1])/bin_res +0.5) +1;
        integrated_pn = local_sum(&log_plot[integrated_pn_start-1],integrated_pn_stop+integrated_pn_start+1);
        rms_phase_noise [0] = sqrt(integrated_pn/2.0);
        rms_phase_noise [1] = rms_phase_noise [0]*180/M_PI;
        out_sz=2;
        out_data[0]= rms_phase_noise [0];
        out_data[1]= rms_phase_noise [1];
        goto error_lbl;
    }
    
    vbw =myround(fabs(video_bw)/(sample_rate/double(used_sz)));
    
    if (vbw>=2)
    {
        for(i=0; i<(used_sz/2+1); i++)
            idf[i]= 0.0;
        for(i=0; i<vbw; i++)
            idf [i] = 1.0/(double)vbw;
        for(i=0; i<(used_sz+8192); i++)
            smoother_open[i] = 0.0;
        flt_code=fir_filter_open (log_plot,used_sz/2+1, idf,vbw,smoother_open, used_sz/2+1+vbw-1);
        if(flt_code!=STS_OK)
            goto error_lbl;
        index = vbw/2;
        for(i=0; i<(used_sz/2+1); i++)
            smoother[i] = smoother_open [index+i];
     }
    else
    {
        for(i=0; i<(used_sz/2+1); i++)
            smoother[i] = log_plot[i];
    }  

    smoother[0]             = 1.0;
    
    for(i=0; i<used_sz/2+1; i++)
    {
        smoother[i]=sqrt(smoother[i]);
       in_freq_bin[i] = 0;
    }
    for(i=0; i<in_freq_sz; i++)
    {
        offset_freq_ary[i]=fabs (offset_freq_ary[i]);
        in_freq_fl[i] = offset_freq_ary[i]/bin_res+0.5;
        in_freq_bin[i]=(int)in_freq_fl[i];
    }

    for(i=0; i<used_sz/2+1; i++)
       pn_dbc_hz[i] = 0.0;

    smoother[0] = smoother[0]/pow(10.0, ((bin_scale_db*-1)-6.0+correction_used_db)/20.0);  
      
    for(i=0; i<in_freq_sz; i++)
        if(in_freq_bin[i] < used_sz/2+1)
            pn_dbc_hz[i]=smoother[in_freq_bin[i]];
            
    for(i=0; i<in_freq_sz; i++)
	smoother[i] = log10(fabs(pn_dbc_hz[i]));  

    if (return_what == PN_DBC_HZ_LOG )
    {
        for(i=0; i<in_freq_sz; i++)
	    pn_dbc_hz[i] = 20.0*smoother[i]-bin_scale_db-6.0+correction_used_db;
    }
    
    for(i=0; i<in_freq_sz; i++)
        out_data[i]= pn_dbc_hz[i];
    out_sz=in_freq_sz;


error_lbl:
    if(r_to_c) free(r_to_c);
    if(temp_ary) free(temp_ary);
    if(signal_used) free(signal_used);
    if(phase_v_time) free(phase_v_time);
    if(phase_noise_time) free(phase_noise_time);
    if(instant_freq_time) free(instant_freq_time);
    if(best_fit) free(best_fit);
    if(phase_noise_windowed) free(phase_noise_windowed);
    if(smoother) free(smoother);
    if(x_ramp) free(x_ramp);
    if(smoother_open) free(smoother_open);
    if(idf) free(idf);
    if(in_freq_bin ) free(in_freq_bin);
    if(in_freq_fl) free(in_freq_fl);
    if(log_plot) free(log_plot);
    if(pn_dbc_hz) free(pn_dbc_hz);
    if(noise_window) free(noise_window);
    if(ramp) free(ramp);
}

    



static void v_pick(double *a, LWORD as, LWORD ai, double * b, LWORD bs, LWORD bi, LWORD n_elem)
{
LWORD i;
LWORD ax=as;
LWORD bx=bs;

    for(i=0; i<n_elem; i++)
    {
        b[bx]=a[ax];
        ax+=ai;
        bx+=bi;
    }
}

static void v_atn2 (double * v1, LWORD i1, double *v2, LWORD i2, double * v3, LWORD i3, LWORD nel)
{
    
    signed int    i; 
    DOUBLE   *lv1 =v1;	   
    DOUBLE   *lv2 =v2;	   
    DOUBLE   *lv3 =v3;
		
    for (i = 0; i < nel; i++) 
    {
        *lv3 = (DOUBLE)atan2((DOUBLE)*lv2, (DOUBLE)*lv1);	/* atan2 the values */
        lv1 = &lv1[i1];		     
        lv2 = &lv2[i2];			/* bump pointer */
        lv3 = &lv3[i3];
    }
}

static LWORD Modulo_phase_ary (double *phase_ary_in, int in_size, double * res)
{
    int   i;
    double     scale;
    boolean   pos_spikes_present;
    boolean   neg_spikes_present;
    double     sum_pos;
    double     sum_neg;

    double * neg_spikes=NULL;
    double * pos_spikes=NULL;
    double * phase_int=NULL;
    double * phase_sum=NULL;
    double * ary_2pi=NULL;
    int   * i_phase_int=NULL;
    LWORD flt_code=STS_OK;

    neg_spikes= (double*)calloc(in_size, sizeof(double) );
    if( !neg_spikes )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    pos_spikes= (double*)calloc(in_size, sizeof(double) );
    if( ! pos_spikes)
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    phase_int= (double*)calloc(in_size, sizeof(double) );
    if( !phase_int )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    phase_sum= (double*)calloc(in_size, sizeof(double) );
    if( !phase_sum )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    ary_2pi= (double*)calloc(in_size, sizeof(double) );
    if( !ary_2pi )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    i_phase_int= (int*)calloc(in_size, sizeof(int) );
    if( !i_phase_int )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }


    scale   = M_PI/180*180;
    for(i=0; i<in_size; i++)
    {
        phase_int[i]  = 0.0;
        ary_2pi[i]    = -1.0*scale;
        neg_spikes[i] = 0.0;
    }
    for(i=0; i<in_size-1; i++)
        phase_int [i] = phase_ary_in[i+1] - phase_ary_in[i];

    for(i=0; i<in_size-1; i++)
    {
        if(ary_2pi[i]>=phase_int[i])
            neg_spikes[i+1]=1.0;
        else
            neg_spikes[i+1]=0.0;
    }

    for(i=0; i<in_size; i++)
    {
        ary_2pi[i]    = scale;
        pos_spikes[i] = 0.0;
    }
    for(i=0; i<in_size-1; i++)
    {    
        if(phase_int[i]>=ary_2pi[i])
            pos_spikes[i+1]=1.0;
        else
            pos_spikes[i+1]=0.0;
    } 
    sum_pos=local_sum(&pos_spikes[1],in_size-1);
    sum_neg=local_sum(&neg_spikes[1],in_size-1);
    
    pos_spikes_present = true;
    neg_spikes_present = true;


    if (sum_pos == 0.0)
       pos_spikes_present = false;
    if (sum_neg == 0.0)
       neg_spikes_present = false;


    if (pos_spikes_present || neg_spikes_present)
    {
        for(i=0; i<in_size; i++)
            phase_int[i] = pos_spikes[i] - neg_spikes[i];

       phase_sum [0] = 0.0;
       for (i = 1; i<in_size;i++) 
           phase_sum [i] = phase_sum [i-1] + phase_int[i];
       for(i=0; i<in_size; i++)
       {
           phase_sum[i] = phase_sum[i] * 2.0*scale;
           res[i] = phase_ary_in[i] - phase_sum[i];
       }
    }
  

error_lbl:
    if(neg_spikes) free(neg_spikes);
    if(pos_spikes) free(pos_spikes);
    if(phase_int) free(phase_int);
    if(phase_sum) free(phase_sum);
    if(ary_2pi) free(ary_2pi);
    if(i_phase_int) free(i_phase_int);
    return(flt_code);
}
static double local_sum(double * a, LWORD nelem)
{
    int i;
    double s;

    s=0;
    for(i=0; i<nelem; i++)
        s+=(double)a[i];
    return ((double)s);
}

static LWORD best_fit_line ( double * v1, LCOUNT length, double * pOutArr )
{

    //    LWORD  size1;
    LCOUNT i;
    DOUBLE *pArr1;
    DOUBLE b,m;
    LWORD flt_code=STS_OK;
    
    pArr1= (double*)calloc(length, sizeof(double) );
    if( !pArr1 )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
   

    for( i=0; i<length; i++ )
	pArr1[i] = (DOUBLE)v1[i];

    /* calculate slope & offset */
    calculate_best_fit_slope_offset( pArr1, length, &m, &b );

   
    for (i=1; i<=length; i++,pOutArr++)
      {	
	*pOutArr = (DOUBLE)( m * (DOUBLE)i + b );   
      }

error_lbl:
    if(pArr1) free(pArr1);
    return(flt_code);
}

static void calculate_best_fit_slope_offset( DOUBLE *arr, LWORD len, DOUBLE *slope, DOUBLE *offset )
{
    LWORD	ii;
    DOUBLE	sl, off1;
    DOUBLE	A1, B, C, D, E, F1, N;


    sl   = ( arr[len-1] - arr[0] )/(DOUBLE)( len - 1 );
    off1 = arr[0];

    for( ii=0; ii<len; ii++ )
	{
	arr[ii] -= ( off1 + (DOUBLE)ii * sl );
	}

    N = (DOUBLE)len;
    A1 = ( N * ( N + 1.0 ) * ( 2.0 * N + 1.0 )) / 6.0;
    B = ( N * ( N + 1.0 ) ) / 2.0;
    C = 0.0;
    F1 = 0.0;
    for( ii=0; ii<len; ii++ )
	{
	C += ( arr[ii] * (DOUBLE)(ii+1) );
	F1 += arr[ii];
	}
    D = N * ( N + 1.0 ) / 2.0;
    E = N;

    *slope  = ( C * E - B * F1) / ( E * A1 - B * D ) + sl;
    *offset = ( F1 * A1 - C * D ) / ( E * A1 - B * D ) + off1 - sl;

}

static void Least_squares_fit (double * y_values, int in_size,double *x_values, double * intercept_slope)
{
 
    int  i;
    double slope;
    double intercept;
    double sum_x;
    double sum_x_squared;
    double sum_xy;
    double sum_y;
    double D;

   sum_x         =  local_sum (x_values, in_size);
   sum_y         =  local_sum (y_values, in_size);
   sum_xy=0.0;
   sum_x_squared=0.0;
   for(i=0; i<in_size; i++)
   {
       sum_xy += (double)(x_values[i]*y_values[i]);
       sum_x_squared += (double)(x_values[i]*x_values[i]);
   }

   D  =  (double)in_size*sum_x_squared - sum_x * sum_x ;

   slope         = ((double)in_size*(double)sum_xy - sum_x * sum_y ) /D;
   intercept     = (sum_y * (double)sum_x_squared - sum_x * sum_xy) /D;

   intercept_slope [0] = intercept;
   intercept_slope [1] = slope;
 
 
 } 

static int myround(double val)
{

    if(val>0.0)
        return((int)(val+0.5));
    else
        return((int)(val-0.5));
    
}

static LWORD fir_filter_open (double * sig, signed int sig_elem, double * filt, signed int filt_elem, double * res, signed int /*res_elem*/)
{
    signed int  i;
    double  *ps=NULL ;  
    signed int  pslen ,rlen;

    double  *out_ptr=NULL ;
    double  *in_group_ptr=NULL ;

    rlen=sig_elem + filt_elem-1;

/*  Get temporary space for padded signal
 */
    pslen = (filt_elem - 1) + sig_elem + (filt_elem - 1) ; 
    ps= (DOUBLE*)calloc(pslen, sizeof(double) );
    if( !ps)
        return(TC_OUT_OF_MEMORY);

    out_ptr = ps ;

/*  For open filtering, start with a pad of (flen - 1) zeroes, then the signal,
 *  and finally another pad of (flen - 1) zeroes.
 */
    for ( i = 0 ; i < ( filt_elem - 1 ) ; i++ )
        *out_ptr++ = 0.0 ;

    for ( i = 0, in_group_ptr = sig ; i < sig_elem ; i++ )
        *out_ptr++ = *in_group_ptr++ ;

    for ( i = 0 ; i < ( filt_elem - 1 ) ; i++ )
        *out_ptr++ = 0.0 ;

    convf(ps,1,filt,1,filt_elem,res,1,rlen);

    free(ps);
        
    return(STS_OK);
    }

static void convf( double *v1,signed int i1,double *v2,signed int i2,signed int n2,double *v3, signed int i3,signed int n3)
{
    signed int     i, j, k;
    double    *rv1=v1,*rv2=v2,*rv3=v3;
    signed int     ri1=i1,ri2=i2,ri3=i3;
    signed int     rnel2=n2,rnel3=n3;

    for (i = 0; i < rnel3; i++){
        *rv3 = 0.0;
        for (j = rnel2-1, k = i*ri1; j >=0; j--, k += ri1)
            *rv3 += (rv1[k] * rv2[(j*ri2)]);  
        rv3 = &rv3[ri3];		       
    }
}    

/**/

static void vp_ramp (double start, double ramp, double *v1, signed int li1, signed int nel)
{
	    signed int     i;		    /* loop counter */		
	
	/*
	 *  Do the ramp in the host; bump pointers as we go.
	 */
	for (i = 0; i < nel; i++)	/* for as many as we have */
	    {
	    *v1 = (double)i * ramp + start;
	    v1 = &v1[li1];		/* bump pointer by the increment */
	    }
}
static void vp_ramp_m (double start, double ramp, FloatM1D& v1, signed int li1, signed int nel)
{
	signed int     i;			/* loop counter */      

	/*
	 *  Do the ramp in the host; bump pointers as we go.
	 */

	double* pv1, *pv2;
	double       *pv_From, *pv_To;

	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) 
	{		
                FloatS1DRef r1 = v1[*si1];
		if ( UTL_SV_Helpers::GetPointers( r1 , pv1, pv2) ) 
		{
			for (i = 0; i < nel; i++) {	  /* for as many as we have */
				*pv1 = (double)i * ramp + start;
				pv1 = &pv1[li1];		/* bump pointer by the increment */
			}
		}
	}
}

//------------------------------------------------------------------------------
// 
// Tests the single-site version of the PhaseNoiseCalc BIF.
// 
//------------------------------------------------------------------------------

TEST(  PhaseNoiseCalc1_S )
{	 
  
    const double DIG_FS   = 4096000.0;//Hz   
    const int DIG_N       =  65536/2;
    const double FRES            = DIG_FS/DIG_N;
    const int NUM_OFFSETS     = 2;
 
  
    const double PHASE_LIMIT     = 0.5;// deg
    
   
    FloatS1D signal_test(DIG_N);
    FloatS1D random_phase(DIG_N);
    FloatS1D phase_mod(DIG_N);
    FloatS1D pwr_spectrum(DIG_N/2+1);
    FloatS1D mag_spectrum(DIG_N/2+1);
    int i;
    double pi = MATH.Rad(FloatS(180.));
    FloatS1D pn_offset_ary(DIG_N/2+1);
    FloatS freq_returned = 0;
    double ramp_ary[DIG_N];    
    double offset, gain;
    double pid = MATH.Rad(FloatS(180.0));
    double phase_time_c[DIG_N];
    FloatS1D phase_time_bif(DIG_N);
    FloatS1D pwr_fft(DIG_N/2+1), pwr_fft_log(DIG_N/2+1);
    FloatS1D spectrum_dbc_bif(DIG_N/2+1);

        
	phase_mod = MATH.SineFrequency(FloatS(DIG_FS), DIG_N, 0.1, 5000);
            
	MATH.Randomize(5);
	
    for( i = 0; i < DIG_N; ++i) 
    {
		random_phase[i] = MATH.Rnd();
	}
    
    
    random_phase = MATH.Rad((random_phase * PHASE_LIMIT) - (PHASE_LIMIT/2.));	

    random_phase = random_phase + phase_mod;
    
    for( i = 0; i < DIG_N; ++i)
    {
		signal_test[i] = 1.0* MATH.Cos(FloatS(2.0*pi*double(DIG_N/5)*(double(i-1 )/double(DIG_N) )) + random_phase[i]);		
	}    

	
  
    offset = 0.0;
    gain   = 1.0;

	double       *pn_offset_From, *pn_offset_To;
	if( UTL_SV_Helpers::GetPointers(pn_offset_ary, pn_offset_From, pn_offset_To) )
    vp_ramp(offset, gain, pn_offset_From, 1, DIG_N/2+1);
    pn_offset_ary = pn_offset_ary * FRES;

///////////////////////////////////////////////////////////////////////
// 
	
	double* signal_test_Fr, *signal_test_To;
	UTL_SV_Helpers::GetPointers(signal_test, signal_test_Fr, signal_test_To);

	double* pn_offset_ary_Fr, *pn_offset_ary_To;
	UTL_SV_Helpers::GetPointers(pn_offset_ary, pn_offset_ary_Fr, pn_offset_ary_To);

	FLOAT freq_msr = 0; 		 
	LWORD   flt_code = 0, out_sz = spectrum_dbc_bif.GetSize();
    float* out_data = new float[out_sz];
		 

	int sig_test_size = signal_test_To - signal_test_Fr;
	float* fl_signal_test_Fr = new float[sig_test_size];	

	int pn_offset_size= pn_offset_ary_To - pn_offset_ary_Fr;
	float* fl_pn_offset_From = new float[pn_offset_size] ;

	for(int i =  0; i < sig_test_size; ++i)
	{
		fl_signal_test_Fr[i] = signal_test_Fr[i];
	}

	for(int i =  0; i < pn_offset_size; ++i)
	{
		fl_pn_offset_From[i]= pn_offset_ary_Fr[i];		
	}

	for(int i =  0; i < out_sz; ++i)
	{		
		out_data[i] = 0;
	}	

	const double DIG_FS_1   = 4096.0;//Hz   
    spectrum_dbc_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS_1, 
										  freq_returned, 0.1, pn_offset_ary, false, 3);

 	Phase_noise_calculation (fl_signal_test_Fr, sig_test_size,
							 DIG_FS_1, &freq_msr, 0.1, 
							 fl_pn_offset_From, pn_offset_size,
							  false, 3,
                                flt_code, out_sz, out_data);

	

	for(int i =  0; i < out_sz; ++i)
	{			
		CHECK_CLOSE(out_data[i], spectrum_dbc_bif[i], 1e-1);
	}

    pwr_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 1);
	
	Phase_noise_calculation (fl_signal_test_Fr, sig_test_size,
							 DIG_FS, &freq_msr, 0.0, 
							 fl_pn_offset_From, pn_offset_size,
							  false, 1,
                                flt_code, out_sz, out_data);

	for(int i =  0; i < out_sz; ++i)
	{			
		CHECK_CLOSE(out_data[i], pwr_spectrum[i], 1e-5);
	}

	 mag_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 2);

	 Phase_noise_calculation (fl_signal_test_Fr, sig_test_size,
							 DIG_FS, &freq_msr, 0.0, 
							 fl_pn_offset_From, pn_offset_size,
							  false, 2,
                                flt_code, out_sz, out_data);

	for(int i =  0; i < out_sz; ++i)
	{			
		CHECK_CLOSE(out_data[i], mag_spectrum [i], 1e-5);
	}

	FloatS1D integrated_noise = 
		EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 4);

	Phase_noise_calculation (fl_signal_test_Fr, sig_test_size,
							DIG_FS, &freq_msr, 0.0, 
							fl_pn_offset_From, pn_offset_size,
							 false, 4,
							   flt_code, out_sz, out_data);

   for(int i =  0; i < 2; ++i)
   {			
	   CHECK_CLOSE(out_data[i], integrated_noise [i], 1e-5);
   }
/////////////////////////////////////////////////////////
// 
   spectrum_dbc_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 3);

   Phase_noise_calculation (fl_signal_test_Fr, sig_test_size,
							 DIG_FS, &freq_msr, 0.0, 
							 fl_pn_offset_From, pn_offset_size,
							  true, 3,
                                flt_code, out_sz, out_data);

	

	for(int i =  0; i < out_sz; ++i)
	{			
		CHECK_CLOSE(out_data[i], spectrum_dbc_bif[i], 1e-1);
	}

    pwr_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 1);
	
	Phase_noise_calculation (fl_signal_test_Fr, sig_test_size,
							 DIG_FS, &freq_msr, 0.0, 
							 fl_pn_offset_From, pn_offset_size,
							  true, 1,
                                flt_code, out_sz, out_data);

	for(int i =  0; i < out_sz; ++i)
	{			
		CHECK_CLOSE(out_data[i], pwr_spectrum[i], 1e-5);
	}

	 mag_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 2);

	 Phase_noise_calculation (fl_signal_test_Fr, sig_test_size,
							 DIG_FS, &freq_msr, 0.0, 
							 fl_pn_offset_From, pn_offset_size,
							  true, 2,
                                flt_code, out_sz, out_data);

	for(int i =  0; i < out_sz; ++i)
	{			
		CHECK_CLOSE(out_data[i], mag_spectrum [i], 1e-5);
	}

	integrated_noise = 
		EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 4);

	Phase_noise_calculation (fl_signal_test_Fr, sig_test_size,
							DIG_FS, &freq_msr, 0.0, 
							fl_pn_offset_From, pn_offset_size,
							 true, 4,
							   flt_code, out_sz, out_data);

   for(int i =  0; i < 2; ++i)
   {			
	   CHECK_CLOSE(out_data[i], integrated_noise [i], 1e-5);
   }

	delete[]out_data;
	delete[]fl_signal_test_Fr;
	delete[]fl_pn_offset_From;

	////////////////////////////////////////////////
	// check errors
	// 
	pwr_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 6); 
	
}

//------------------------------------------------------------------------------
// 
// Tests the single-site version of the PhaseNoiseCalc BIF.
// 
// Look Cadence algorithm of this thestcase at SPR125221. 
//------------------------------------------------------------------------------
TEST(  PhaseNoiseCalc2_S )
{	 
  
    const double DIG_FS   = 4096;//4096000.0;
    const int DIG_N       =  65536/2;
    const double FRES            = DIG_FS/DIG_N;
    const int NUM_OFFSETS     = 2;
 
  
    const double PHASE_LIMIT     = 0.5;
    
   
    FloatS1D signal_test(DIG_N);
    FloatS1D random_phase(DIG_N);
    FloatS1D phase_mod(DIG_N);
    FloatS1D pwr_spectrum(DIG_N/2+1);
    FloatS1D mag_spectrum(DIG_N/2+1);
    int i;
    double pi = MATH.Rad(FloatS(180.));
    FloatS1D pn_offset_ary(DIG_N/2+1);
    FloatS freq_returned;
    double ramp_ary[DIG_N];    
    double offset, gain;
    double pid = MATH.Rad(FloatS(180.0));
    double phase_time_c[DIG_N];
    FloatS1D phase_time_bif(DIG_N);
    FloatS1D pwr_fft(DIG_N/2+1), pwr_fft_log(DIG_N/2+1);
    FloatS1D spectrum_dbc_bif(DIG_N/2+1);

        
	phase_mod = MATH.SineFrequency(FloatS(DIG_FS), DIG_N, 0.1, 5000);
            
	MATH.Randomize(5);
	
    for( i = 0; i < DIG_N; ++i) 
    {
		random_phase[i] = MATH.Rnd();
	}
    
    
    random_phase = MATH.Rad((random_phase * PHASE_LIMIT) - (PHASE_LIMIT/2.));	

    random_phase = random_phase + phase_mod;
    
    for( i = 0; i < DIG_N; ++i)
    {
		signal_test[i] = 1.0* MATH.Cos(FloatS(2.0*pi*double(DIG_N/5)*(double(i-1 )/double(DIG_N) )) + 
									   random_phase[i]);
	}    
   
  
//-----------------------
//-- Test With Window OFF
//------------------------  

//    ----------------------------
//    --Spot Noise (PN_HZ_LOG_DBC)
//    --Look at spectrum_dbc_bif to verify float-double fix
//    --The output should have a sharp ~50dB drop at 
//    --around sample 39400.
//    ----------------------------
//    --Spot noise is the only option that is scaled correctly
//    --All other outputs need to be scaled so that they line up
//    --with this output
//    ----------------------------
    offset = 0.0;
    gain   = 1.0;

	double       *pn_offset_From, *pn_offset_To;
	if( UTL_SV_Helpers::GetPointers(pn_offset_ary, pn_offset_From, pn_offset_To) )
    vp_ramp(offset, gain, pn_offset_From, 1, DIG_N/2+1);
    pn_offset_ary = pn_offset_ary * FRES;

	signal_test=signal_test*-1;


    spectrum_dbc_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 3);
	
    
//    --------------------------
//    --Phase Time
//    --Compare Spot Noise Scaling to Phase Time scaling. 
//    -------------------------
    phase_time_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 5);
  
//    --pwr_fft_log and spectrum_dbc_bif should line up exactly except for the first point
    pwr_fft = MATH.PowerFFT(phase_time_bif);
    pwr_fft_log = MATH.Log(pwr_fft) * 10.0 -  MATH.Log(FloatS(FRES)) * 10.0;

	int sz = pwr_fft_log.GetSize();
	double off = pwr_fft_log[1] - spectrum_dbc_bif[1];
	for(int i =  1; i < sz; ++i)
	{	
		CHECK_CLOSE(pwr_fft_log[i] - off, spectrum_dbc_bif[i], 1e-10);
	}

//    ----------------------------
//    --Power FFT
//    --Compare Power_FFT scaling to Spot Noise Scaling
//    ----------------------------
    pwr_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 1);
//    --pwr_spectrum and spectrum_dbc_bif should line up exactly except for the first point
    pwr_spectrum = MATH.Log(pwr_spectrum) * 10.0 -  MATH.Log(FloatS(FRES)) * 10.0;

	off = pwr_spectrum[1] - spectrum_dbc_bif[1];
	for(int i =  1; i < sz; ++i)
	{	
		CHECK_CLOSE(pwr_spectrum[i] - off, spectrum_dbc_bif[i], 1e-10);
	}

    
//    -----------------------------
//    --Mag FFT
//    --Compare Mag_FFT scaling to Spot Noise Scaling
//    ------------------------------
    mag_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 2);
//    --mag_spectrum and spectrum_dbc_bif should line up exactly except for the first point
    mag_spectrum = MATH.Log(mag_spectrum) * 20.0 -  MATH.Log(FloatS(FRES)) * 10.0;

	off = mag_spectrum[1] - spectrum_dbc_bif[1];
	for(int i =  1; i < sz-1; ++i)
	{	
		CHECK_CLOSE(mag_spectrum[i] - off, spectrum_dbc_bif[i], 1e-10);
	}


	FloatS1D integrated_noise = 
		EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 4);

	CHECK_CLOSE(integrated_noise[0], MATH.Rad(FloatS(integrated_noise[1])), 1e-10);

    
// ---------------------------------------------
// --Test with Window ON
// ----------------------------------------------
//      ----------------------------
//    --Spot Noise (PN_HZ_LOG_DBC)
//    --Look at spectrum_dbc_bif to verify float-double fix
//    --The output should have a sharp ~50dB drop at 
//    --around sample 39400.
//    ----------------------------
//    --Spot noise is the only option that is scaled correctly
//    --All other outputs need to be scaled so that they line up
//    --with this output
//    ----------------------------
    offset = 0.0;
    gain   = 1.0;

	if( UTL_SV_Helpers::GetPointers(pn_offset_ary, pn_offset_From, pn_offset_To) )
    vp_ramp(offset, gain, pn_offset_From, 1, DIG_N/2+1);
    pn_offset_ary = pn_offset_ary * FRES;
  
    spectrum_dbc_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 3);
   
  
//    --------------------------
//    --Phase Time
//    --Compare Spot Noise Scaling to Phase Time scaling. 
//    -------------------------
    phase_time_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 5);
  
//    --pwr_fft_log and spectrum_dbc_bif should line up exactly except for the first point
    pwr_fft = MATH.PowerFFT(phase_time_bif);
    pwr_fft_log = MATH.Log(pwr_fft) * 10.0  - MATH.Log(FloatS(FRES)) * 10.0;

	off = pwr_fft_log[1] - spectrum_dbc_bif[1];
	for(int i =  1; i < sz; ++i)
	{	
		CHECK_CLOSE(pwr_fft_log[i] - off, spectrum_dbc_bif[i], 1e-10);
	}

//    ----------------------------
//    --Power FFT
//    --Compare Power_FFT scaling to Spot Noise Scaling
//    ----------------------------
    pwr_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 1);
//    --pwr_spectrum and spectrum_dbc_bif should line up exactly except for the first point
    pwr_spectrum = MATH.Log(pwr_spectrum) * 10.0 - MATH.Log(FloatS(FRES)) * 10.0;

	off = pwr_spectrum[1] - spectrum_dbc_bif[1];
	for(int i =  1; i < sz; ++i)
	{	
		CHECK_CLOSE(pwr_spectrum[i] - off, spectrum_dbc_bif[i], 1e-10);
	}
//    -----------------------------
//    --Mag FFT
//    --Compare Mag_FFT scaling to Spot Noise Scaling
//    ------------------------------
    mag_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 2);
//    --mag_spectrum and spectrum_dbc_bif should line up exactly except for the first point
    mag_spectrum = MATH.Log(mag_spectrum) * 20.0 - MATH.Log(FloatS(FRES)) * 10.0; 

	off = mag_spectrum[1] - spectrum_dbc_bif[1];
	for(int i =  1; i < sz-1; ++i)
	{			
		CHECK_CLOSE(mag_spectrum[i] - off, spectrum_dbc_bif[i], 1e-9);
	}
}

//------------------------------------------------------------------------------
// 
// Tests the multi-site version of the PhaseNoiseCalc BIF.
// 
// Look Cadence algorithm of this thestcase at SPR125221. 
//------------------------------------------------------------------------------

TEST(  PhaseNoiseCalc2_M )
{	 
    const double DIG_FS   = 4096;//4096000.0;
    const int DIG_N       =   65536/2;
    const double FRES            = DIG_FS/DIG_N;
    const int NUM_OFFSETS     = 2;
 
  
    const double PHASE_LIMIT     = 0.5;
    
   
    FloatM1D signal_test(DIG_N);
    FloatM1D random_phase(DIG_N);
    FloatM1D phase_mod(DIG_N);
    FloatM1D pwr_spectrum(DIG_N/2+1);
    FloatM1D mag_spectrum(DIG_N/2+1);
    int i;
    double pi = MATH.Rad(FloatS(180.));
    FloatM1D pn_offset_ary(DIG_N/2+1);
    FloatS freq_returned;
    double ramp_ary[DIG_N];    
    double offset, gain;
    double pid = MATH.Rad(FloatS(180.0));
    double phase_time_c[DIG_N];
    FloatM1D phase_time_bif(DIG_N);
    FloatM1D pwr_fft(DIG_N/2+1), pwr_fft_log(DIG_N/2+1);
    FloatM1D spectrum_dbc_bif(DIG_N/2+1);

        
	phase_mod = MATH.SineFrequency(FloatM(DIG_FS), DIG_N, FloatM(0.1), FloatM(5000));
            
	MATH.Randomize(5);

	for( i = 0; i < DIG_N; ++i) 
	{
		FloatS rand_phase = MATH.Rnd();
		for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		{
			random_phase[*si1][i] = rand_phase;
		}	
		
	}
	    
    
    random_phase = MATH.Rad((random_phase * PHASE_LIMIT) - (PHASE_LIMIT/2.));	

    random_phase = random_phase + phase_mod;

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		for( i = 0; i < DIG_N; ++i)
		{
			signal_test[*si1][i] = 1.0* MATH.Cos(FloatS(2.0*pi*double(DIG_N/5)*(double(i-1 )/double(DIG_N) )) 
									    + random_phase[*si1][i]);
			
		}    
	}
   
  
//-----------------------
//-- Test With Window OFF
//------------------------  

//    ----------------------------
//    --Spot Noise (PN_HZ_LOG_DBC)
//    --Look at spectrum_dbc_bif to verify float-double fix
//    --The output should have a sharp ~50dB drop at 
//    --around sample 39400.
//    ----------------------------
//    --Spot noise is the only option that is scaled correctly
//    --All other outputs need to be scaled so that they line up
//    --with this output
//    ----------------------------
    offset = 0.0;
    gain   = 1.0;

    vp_ramp_m(offset, gain, pn_offset_ary, 1, DIG_N/2+1);
    pn_offset_ary = pn_offset_ary * FRES;

	signal_test=signal_test*-1;


    spectrum_dbc_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 3);
	
    
//    --------------------------
//    --Phase Time
//    --Compare Spot Noise Scaling to Phase Time scaling. 
//    -------------------------
    phase_time_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 5);
  
//    --pwr_fft_log and spectrum_dbc_bif should line up exactly except for the first point
    pwr_fft = MATH.PowerFFT(phase_time_bif);
    pwr_fft_log = MATH.Log(pwr_fft) * 10.0 -  MATH.Log(FloatM(FRES)) * 10.0;

	int sz = pwr_fft_log.GetSize();
	SiteIter si1 = ActiveSites.Begin();
	
	FloatS off = pwr_fft_log[*si1][1] - spectrum_dbc_bif[*si1][1];
	for(; !si1.End(); ++si1)
	{
		for(int i =  1; i < sz; ++i)
		{
			CHECK_CLOSE(pwr_fft_log[*si1][i] - off, spectrum_dbc_bif[*si1][i], 1e-9);			
		}
	}

//    ----------------------------
//    --Power FFT
//    --Compare Power_FFT scaling to Spot Noise Scaling
//    ----------------------------
    pwr_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 1);
//    --pwr_spectrum and spectrum_dbc_bif should line up exactly except for the first point
    pwr_spectrum = MATH.Log(pwr_spectrum) * 10.0 -  MATH.Log(FloatM(FRES)) * 10.0;

	si1 = ActiveSites.Begin();
	off = pwr_spectrum[*si1][1] - spectrum_dbc_bif[*si1][1];
	for(; !si1.End(); ++si1)
	{
	for(int i =  1; i < sz; ++i)
	{	
		CHECK_CLOSE(pwr_spectrum[*si1][i] - off, spectrum_dbc_bif[*si1][i], 1e-10);
	}
	}

    
//    -----------------------------
//    --Mag FFT
//    --Compare Mag_FFT scaling to Spot Noise Scaling
//    ------------------------------
    mag_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 2);
//    --mag_spectrum and spectrum_dbc_bif should line up exactly except for the first point
    mag_spectrum = MATH.Log(mag_spectrum) * 20.0 -  MATH.Log(FloatM(FRES)) * 10.0;

	si1 = ActiveSites.Begin();
	off = mag_spectrum[*si1][1] - spectrum_dbc_bif[*si1][1];
	for(; !si1.End(); ++si1)
	{
	for(int i =  1; i < sz-1; ++i)
	{	
		CHECK_CLOSE(mag_spectrum[*si1][i] - off, spectrum_dbc_bif[*si1][i], 1e-10);
	}
	}

	FloatM1D integrated_noise = 
		EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 4);

	CHECK_CLOSE(integrated_noise[0], MATH.Rad(FloatM(integrated_noise[1])), 1e-10);

    
// ---------------------------------------------
// --Test with Window ON
// ----------------------------------------------
//      ----------------------------
//    --Spot Noise (PN_HZ_LOG_DBC)
//    --Look at spectrum_dbc_bif to verify float-double fix
//    --The output should have a sharp ~50dB drop at 
//    --around sample 39400.
//    ----------------------------
//    --Spot noise is the only option that is scaled correctly
//    --All other outputs need to be scaled so that they line up
//    --with this output
//    ----------------------------
    offset = 0.0;
    gain   = 1.0;

	vp_ramp_m(offset, gain, pn_offset_ary, 1, DIG_N/2+1);
    pn_offset_ary = pn_offset_ary * FRES;
  
    spectrum_dbc_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 3);
   
  
//    --------------------------
//    --Phase Time
//    --Compare Spot Noise Scaling to Phase Time scaling. 
//    -------------------------
    phase_time_bif = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 5);
  
//    --pwr_fft_log and spectrum_dbc_bif should line up exactly except for the first point
    pwr_fft = MATH.PowerFFT(phase_time_bif);
    pwr_fft_log = MATH.Log(pwr_fft) * 10.0  - MATH.Log(FloatM(FRES)) * 10.0;

	si1 = ActiveSites.Begin();
	off = pwr_fft_log[*si1][1] - spectrum_dbc_bif[*si1][1];
	for(; !si1.End(); ++si1)
	{
	for(int i =  1; i < sz; ++i)
	{	
		CHECK_CLOSE(pwr_fft_log[*si1][i] - off, spectrum_dbc_bif[*si1][i], 1e-10);
	}
	}

//    ----------------------------
//    --Power FFT
//    --Compare Power_FFT scaling to Spot Noise Scaling
//    ----------------------------
    pwr_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 1);
//    --pwr_spectrum and spectrum_dbc_bif should line up exactly except for the first point
    pwr_spectrum = MATH.Log(pwr_spectrum) * 10.0 - MATH.Log(FloatM(FRES)) * 10.0;

	si1 = ActiveSites.Begin();
	off = pwr_spectrum[*si1][1] - spectrum_dbc_bif[*si1][1];
	for(; !si1.End(); ++si1)
	{
	for(int i =  1; i < sz; ++i)
	{	
		CHECK_CLOSE(pwr_spectrum[*si1][i] - off, spectrum_dbc_bif[*si1][i], 1e-10);
	}
	}

//    -----------------------------
//    --Mag FFT
//    --Compare Mag_FFT scaling to Spot Noise Scaling
//    ------------------------------
    mag_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, true, 2);
//    --mag_spectrum and spectrum_dbc_bif should line up exactly except for the first point
    mag_spectrum = MATH.Log(mag_spectrum) * 20.0 - MATH.Log(FloatM(FRES)) * 10.0; 

	si1 = ActiveSites.Begin();
	off = mag_spectrum[*si1][1] - spectrum_dbc_bif[*si1][1];
	for(; !si1.End(); ++si1)
	{
	for(int i =  1; i < sz-1; ++i)
	{			
		CHECK_CLOSE(mag_spectrum[*si1][i] - off, spectrum_dbc_bif[*si1][i], 1e-9);
	}
	}

	////////////////////////////////////////////////
	// check errors
	// 
	pwr_spectrum = EVM.PhaseNoiseCalc(signal_test, DIG_FS, freq_returned, 0.0, pn_offset_ary, false, 6); 
     
}

//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
{
#define LOADED_SITES_NUM 2

    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, LOADED_SITES_NUM);
    return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);

