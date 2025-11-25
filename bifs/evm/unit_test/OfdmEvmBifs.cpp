// ****************************** Unison ***************************************
// Unit test code for OfdmEvm bif function
// ****************************** Unison ***************************************
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <fcntl.h>
#include <errno.h>
#include <cassert>

#include <complex>
#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
#include <unit_test/LtxSutMacros.h>
#include "../internal/Evm.h"
#include "include/tc_sts.h"
#include "include/mathfct.h"


#define     USE_NS                  
#include    "include/spfftw.h"

#define LOADED_SITES_NUM 4

#define OFDMA_ARY_SZ          8192
#define OFDMA_Total_carriers  64
#define OFDMA_data_start      1665
#define OFDMA_T_cyc_ext_sz    64
#define OFDMA_L1_start        769
#define OFDMA_L2_start        1025
#define OFDMA_T_preamble_sz   1280 
#define OFDMA_fourier         312.5Khz
#define OFDMA_long_start      641
#define OFDMA_SYM_OFFSET      0

#define OFDMA_Tx_bin_scaler     (4)
#define OFDMA_Rx_bin_scaler     (4)
#define OFDMA_Tx_sample_sz      ( OFDMA_Tx_bin_scaler * 64 )
#define OFDMA_signal_start      (1345)
#define OFDMA_T_symbol_sz       (320)
#define OFDMA_SIGNAL            (1)
#define OFDMA_N_st              (52)
#define OFDMA_N_sp              (4)
#define OFDMA_N_sd              ( OFDMA_N_st - OFDMA_N_sp )
#define OFDMA_MAX_SYMBOL        (16)


using namespace std;
using namespace LTXC::Evm;

//###########################################################################
//#############    OfdmEvm                 ##################################
//###########################################################################

static  LCOUNT  pilot_ary[OFDMA_N_sp][ 3];
static  LCOUNT  subcarrier_ary[OFDMA_N_sd][ 3];
static  BOOL    OFDMA_done_once= FALSE;
static  BOOL    pilot_arrays_initialized = FALSE;

static   int        sub_plus_pilot_ary        [OFDMA_N_st][3];
static   float      OFDMA_evm_measured;
static   float      total_power_evm           [OFDMA_N_st];
static   float      OFDMA_modulated_carrier   [OFDMA_ARY_SZ];
static   float      evm_msr                   [OFDMA_MAX_SYMBOL];
static   float      complex_carrier_bb        [OFDMA_ARY_SZ*2];


static void   cmplx_multiply( FLOAT *a, FLOAT *b, FLOAT *c, LWORD nr_cmplx_elem )
{
    LWORD ii;
    FLOAT re, im;

    for( ii=0; ii<2*nr_cmplx_elem; ii+=2 )
      {
        re      = a[ii]*b[ii] - a[ii+1]*b[ii+1];
        im      = a[ii+1]*b[ii] + a[ii]*b[ii+1];
        if(re<.000000000001 && re>-.000000000001)
            re=0;
        if(im<.000000000001 && im>-.000000000001)
            im=0;
        c[ii]   = re;
        c[ii+1] = im;
        }
}


static void   cmplx_divide( FLOAT *a, FLOAT *b, FLOAT *c, LWORD nr_cmplx_elem )
{
    LWORD ii;
    FLOAT re, im, denom;

    for( ii=0; ii<2*nr_cmplx_elem; ii+=2 )
        {
        denom   = b[ii]*b[ii] + b[ii+1]*b[ii+1];
        re      = ( a[ii]*b[ii] + a[ii+1]*b[ii+1] )/denom;
        im      = ( a[ii+1]*b[ii] - a[ii]*b[ii+1] )/denom;
        c[ii]   = re;
        c[ii+1] = im;
        }
}


static void v_pick(float *a, LWORD as, LWORD ai, float * b, LWORD bs, LWORD bi, LWORD n_elem)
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


static void zero_f(float * add, int elem)
{
    int i;

    for (i=0; i<elem; i++)
        add[i]=0.0;

}


static float local_sum(float * a, LWORD nelem)
{
    int i;
    float s;

    s=0;
    for(i=0; i<nelem; i++)
        s+=a[i];
    return s;
}


static void OFDMA_calc_evm (float *cmplx_fft_in, int in_size, float *cmplx_fft_ref, int symbol_number, float * evm_per_symbol, float plot_constellation[][2])
{
#define     small_sz = OFDMA_Total_carriers

    float   * msr_in          = NULL;           
    float   * ref_in          = NULL;       
    float   * diff_fft_in     = NULL;    
    float   * mag_sqr         = NULL;        
    float   * mag_sqr_dbg     = NULL;         
    int      k;
    float    var_cart          [2];
    float    var_cart_ref      [2];

    int      index;
    float    scale;

    float    rms_ref;
    float    rms_msr;
    float    ratio_cart        [2];
    float    ratio_polar       [2];

    int      x1, x2;

    float    power_sum_dbg;
    float    correction_phase;
    float    real;
    float    imag;
    float    *complex_phase  = NULL;       
    float    *new_fft_in     = NULL;       
    float    *pilot_deg      = NULL;         
    float    *pilot_mag      = NULL;

    float    local_constellation[OFDMA_N_st][2]; 

    int i,j;
    float temp;
    LWORD ret_val=STS_OK;


    msr_in         = (FLOAT*)calloc(OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );
    ref_in         = (FLOAT*)calloc(OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );
    diff_fft_in    = (FLOAT*)calloc(OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );
    complex_phase  = (FLOAT*)calloc(OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );
    new_fft_in     = (FLOAT*)calloc(OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );

     mag_sqr_dbg   = (FLOAT*)calloc(OFDMA_Tx_sample_sz-1, sizeof(FLOAT) );
     mag_sqr       = (FLOAT*)calloc(OFDMA_N_st, sizeof(FLOAT) );
     pilot_deg     = (FLOAT*)calloc(OFDMA_N_sp, sizeof(FLOAT) );
     pilot_mag     = (FLOAT*)calloc(OFDMA_N_sp, sizeof(FLOAT) );


    if( !msr_in || !ref_in || !diff_fft_in || !complex_phase || !new_fft_in ||
        !mag_sqr_dbg  || !mag_sqr  || !pilot_deg  || !pilot_mag  /*|| !local_constellation  || !local_constellation_ref*/)
        {
        ret_val = TC_OUT_OF_MEMORY;
        goto problem;
        }

    ret_val = spFFTW::CmplxFFT.inverseFFT( in_size/2, (spFFTW::fftw_complex*)cmplx_fft_in, (spFFTW::fftw_complex*)msr_in );
    if( ret_val != STS_OK ) goto problem;
    ret_val = spFFTW::CmplxFFT.inverseFFT( in_size/2, (spFFTW::fftw_complex*)cmplx_fft_ref, (spFFTW::fftw_complex*)ref_in );
    if( ret_val != STS_OK ) goto problem;

   zero_f(pilot_deg,OFDMA_N_sp);

   correction_phase = 0.0;
     

   for (k = 0; k< OFDMA_N_sp; k++)
   {
       index                   = pilot_ary [k][1];

    //     k = 1 index = 235 k = 2 index = 249  k = 3 index =   7  k = 4 index =  21  
       var_cart[0]                = cmplx_fft_in  [2*index];
       var_cart[1]                = cmplx_fft_in  [2*index+1];
       var_cart_ref[0]            = cmplx_fft_ref [2*index];
       var_cart_ref[1]            = cmplx_fft_ref [2*index+1];
       cmplx_divide (var_cart_ref, var_cart,ratio_cart,1);

    //cartesian_to_polar
       ratio_polar[0]= (float) (sqrt(pow(ratio_cart[0],2)+ pow(ratio_cart[1],2)));
       if(!ratio_cart[0] && !ratio_cart[1])
           ratio_polar[1]=0.0;
       else
           ratio_polar[1] = (float) (atan2(ratio_cart[1],ratio_cart[0])*RAD_TO_DEG);


       pilot_deg [k]           = ratio_polar[1];
       pilot_mag [k]           = ratio_polar[0];
       correction_phase        = correction_phase + ratio_polar[1];
    }

   correction_phase = correction_phase/(float)OFDMA_N_sp;
   zero_f(complex_phase,OFDMA_Tx_sample_sz*2);

   real= (float)cos(correction_phase*M_PI/180);
   imag=(float)sin((double)(correction_phase*M_PI/180));
//vp_set
    for(i=0; i<in_size;i+=2){
       complex_phase[i]=real;
       complex_phase[i+1]=imag;
    }
   zero_f(new_fft_in,OFDMA_Tx_sample_sz*2);

   cmplx_multiply (cmplx_fft_in, complex_phase, new_fft_in, in_size/2);
   for(i=0; i<OFDMA_Tx_sample_sz*2; i++)
       cmplx_fft_in[i] = new_fft_in[i];

    ret_val = spFFTW::CmplxFFT.inverseFFT( OFDMA_Tx_sample_sz, (spFFTW::fftw_complex*)new_fft_in, (spFFTW::fftw_complex*)msr_in );
    if( ret_val != STS_OK ) goto problem;
 
   temp=0;
   for (i=0; i<OFDMA_Tx_sample_sz*2; i++)
       temp+=msr_in[i]*msr_in[i];
   rms_msr = (float)sqrt((double)temp);
   temp=0;
   for (i=0; i<OFDMA_Tx_sample_sz*2; i++)
       temp+=ref_in[i]*ref_in[i];
   rms_ref= (float) sqrt(temp);
   scale        = rms_ref/rms_msr;

   for(i=0; i<OFDMA_Tx_sample_sz*2; i++)
       msr_in[i]= msr_in[i]*scale;

    ret_val = spFFTW::CmplxFFT.forwardFFT( OFDMA_Tx_sample_sz, (spFFTW::fftw_complex*)msr_in, (spFFTW::fftw_complex*)cmplx_fft_in );
    if( ret_val != STS_OK ) goto problem;
      
   for(i=0; i<in_size; i++)
       diff_fft_in[i]=cmplx_fft_ref[i]-cmplx_fft_in[i];

   zero_f(mag_sqr,OFDMA_N_st);
   zero_f(mag_sqr_dbg,OFDMA_Tx_sample_sz-1);

//vp_mgsq      --find magnitude.
   for(i=0,j=2,k=3; i<OFDMA_Tx_sample_sz-1; i++,j+=2,k+=2)
       mag_sqr_dbg[i]=(diff_fft_in[j]*diff_fft_in[j])+(diff_fft_in[k]*diff_fft_in[k]);

   x1= sub_plus_pilot_ary[OFDMA_N_st-1][1]+1;   // 26 + 1
   x2= sub_plus_pilot_ary[0][1]-1;        // 229
   for(i=x1-1; i<x2; i++)
   mag_sqr_dbg[i] = 0.0;
//vp_sum 
   power_sum_dbg=local_sum(mag_sqr_dbg,OFDMA_Tx_sample_sz-1);
   power_sum_dbg /= (float)OFDMA_N_st;

   for(i=0; i<OFDMA_N_st; i++)
       total_power_evm[i] = total_power_evm[i] + power_sum_dbg;

   if (symbol_number == OFDMA_MAX_SYMBOL)
   {
      OFDMA_evm_measured = local_sum(total_power_evm,OFDMA_N_st)/(float)OFDMA_N_st/(float)OFDMA_MAX_SYMBOL;
      OFDMA_evm_measured = (float) (sqrt(OFDMA_evm_measured)*100.0);  // percent    
      *evm_per_symbol = OFDMA_evm_measured;
   }
   else if((symbol_number >0)&&(symbol_number<= OFDMA_MAX_SYMBOL)){
      *evm_per_symbol = (float) (100.0*sqrt(local_sum(total_power_evm,OFDMA_N_st)/(float)OFDMA_N_st/(float)symbol_number-0));
   }
// if plot constellation then

   for (k = 0; k<OFDMA_N_st; k++)
   {
       index                       =sub_plus_pilot_ary [k][1];
       local_constellation     [k][0] = cmplx_fft_in  [2*index];
       local_constellation     [k][1] = cmplx_fft_in  [2*index+1];

   }

   for(i=(symbol_number-1)*OFDMA_N_st,j=0; i<symbol_number*OFDMA_N_st; i++,j++)
   {
       plot_constellation[i][0] = local_constellation[j][0];
       plot_constellation[i][1] = local_constellation[j][1];
   }


problem:
    if( msr_in )            free( msr_in );
    if( ref_in )            free( ref_in );
    if( diff_fft_in )       free( diff_fft_in );
    if( complex_phase )     free( complex_phase );
    if( new_fft_in )        free( new_fft_in );

    if(mag_sqr_dbg )        free( mag_sqr_dbg );
    if(mag_sqr )            free( mag_sqr );
    if(pilot_deg )          free( pilot_deg );
    if(pilot_mag )          free(pilot_mag  );
}      


static int OFDMA_bin_number (int subcarrier_bin)
{
   if (subcarrier_bin < 0)
      return(subcarrier_bin + OFDMA_Tx_sample_sz);
   else
      return(subcarrier_bin );
}


static void OFDMA_Build_subcarrier_and_pilot_arrays(void)
{

 
    int count=0, pil_count=0, index_count=0;
    int index;
    int i;
    int bin_number;
 
 
     
    // Build pilot and sub-carrier database arrays.
    // --------------------------------------------
    for(i=0; i<OFDMA_N_st; i++)
    {
      sub_plus_pilot_ary[i][0]=0;
      sub_plus_pilot_ary[i][1]=0;
      sub_plus_pilot_ary[i][2]=0;
     }
     
     for(i=0; i<OFDMA_N_sd; i++)
     {
      subcarrier_ary[i][0]=0;
      subcarrier_ary[i][1]=0;
      subcarrier_ary[i][2]=0;
     }
    
     for(i=0; i<OFDMA_N_sp; i++)
     {
      pilot_ary[i][0] = 0;
      pilot_ary[i][1] = 0;
      pilot_ary[i][2] = 0;
     }
   
    // remember to use element [3] for modulation type.
    // BPSK or QAM etc.

   for (index = 1; index<= OFDMA_N_st+1; index++)    // was 53
   {
       i = index - 27;        // ary_offset = 27
       bin_number = i;
       if (i != 0)
       {
          index_count = index_count+1;
          
       if ((i == -21) || (i== -7) || (i==7) || (i==21))
	   {
             pil_count = pil_count+1;
             pilot_ary [pil_count-1][0] = bin_number;
             pilot_ary [pil_count-1][1] = OFDMA_bin_number(bin_number);//was i
             if (i == 21)
                 pilot_ary [pil_count-1][2] = -1;
             else
                 pilot_ary [pil_count-1][2] =  1;
             sub_plus_pilot_ary [index_count-1][0] =pilot_ary [pil_count-1][0];
             sub_plus_pilot_ary [index_count-1][1] =pilot_ary [pil_count-1][1];
             sub_plus_pilot_ary [index_count-1][2] =pilot_ary [pil_count-1][2];
	    }
        else
	    {
             count = count +1;
             subcarrier_ary   [count-1][0] = bin_number;
             subcarrier_ary   [count-1][1] = OFDMA_bin_number(bin_number);//was i
             sub_plus_pilot_ary [index_count-1][0]   =subcarrier_ary [count-1][0];
             sub_plus_pilot_ary [index_count-1][1]   =subcarrier_ary [count-1][1];
             sub_plus_pilot_ary [index_count-1][2]   =subcarrier_ary [count-1][2];
          }
       }
   }
}   
 

static LWORD OFDMA_do_stuff_once(void)
{

    float     c [OFDMA_ARY_SZ];
    float     s [OFDMA_ARY_SZ];
    LWORD flt_code;


    if (!OFDMA_done_once)
    {
       OFDMA_Build_subcarrier_and_pilot_arrays();

       zero_f(c,OFDMA_ARY_SZ);
       zero_f(s,OFDMA_ARY_SZ);
       c [(2*OFDMA_ARY_SZ/4)]  = 1.0;
       s [(2*OFDMA_ARY_SZ/4)+1]  = 1.0;

       flt_code= spFFTW::RealFFT.inverseFFT (OFDMA_ARY_SZ,c,c);
       if( flt_code != STS_OK ) return flt_code;

       flt_code= spFFTW::RealFFT.inverseFFT (OFDMA_ARY_SZ,s,s);
       if( flt_code != STS_OK ) return flt_code;

       v_pick (c, 0, 1, complex_carrier_bb, 0, 2, OFDMA_ARY_SZ);
       v_pick (s, 0, 1, complex_carrier_bb, 1, 2, OFDMA_ARY_SZ);


       OFDMA_done_once = TRUE;
    }
    return STS_OK;
}


static float ofdm_evm_2_do_math (float *in_ary, float *ref_ary, LWORD in_size, float sample_rate,  LWORD num_symbols, float *constell,
    LWORD /*constel_size*/,LWORD &flt_code)
{
    FLOAT   *ref_ary_fft    ;
    FLOAT   *in_ary_fft     ;
    FLOAT   *c              ; 
    FLOAT   *x              ;  
    FLOAT   *in_complex     ;  
    FLOAT   *in_complex_bb  ;  
    FLOAT   *ref_complex    ; 
    FLOAT   *product        ; 
    FLOAT   *cartesian      ;  
    FLOAT   *ref_complex_bb ;    
    //FLOAT   bin_resolution  ;
    //FLOAT   v               ;
    FLOAT   *sum_iq         ;       
    FLOAT   *ref_iq         ;       
    FLOAT   *cmplx_fft_in   ; 
    FLOAT   *cmplx_fft_ref  ; 
    FLOAT   *mask_ary       ;
    int     c_bin           ; 
    int     m               ;
    int     num_blocks      ;
    int     index           ;
    int     start_index     ;
    int     stop_index      ;
    int     symbol_number   ;
    int     num_bins        ;
    int     id_start_index  ;
    int     id_stop_index   ;  
    int     position        ;
    int     k               ;
    int     i,elem,j        ;   
    FLOAT   temp            ;
 
    static   float      plot_constellation        [OFDMA_MAX_SYMBOL*OFDMA_N_st][2];
    //static   float      plot_constellation_ref    [OFDMA_MAX_SYMBOL*OFDMA_N_st][2];
    static   float      chan_freq_resp_cmplx      [2*OFDMA_Tx_sample_sz ];

    /*******TEMP BY BOB ************/
    static float     sum_iq_1        [OFDMA_Tx_sample_sz*2];
    static float     sum_iq_2        [OFDMA_Tx_sample_sz*2];
    static float     sum_iq_cfft     [OFDMA_Tx_sample_sz*2];
    static float     ref_iq_cfft     [OFDMA_Tx_sample_sz*2];
    static float     corr_iq         [OFDMA_Tx_sample_sz*2];

    ref_ary_fft     = NULL;
    in_ary_fft      = NULL;
    c               = NULL; 
    x               = NULL;  
    in_complex      = NULL;  
    in_complex_bb   = NULL;  
    ref_complex     = NULL; 
    product         = NULL; 
    cartesian       = NULL;  
    ref_complex_bb  = NULL; 

    cmplx_fft_in    = NULL; 
    cmplx_fft_ref   = NULL; 
    mask_ary        = NULL; 
    sum_iq          = NULL; 
    ref_iq          = NULL; 

    ref_ary_fft= (FLOAT*)calloc( OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !ref_ary_fft )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
     in_ary_fft= (FLOAT*)calloc( OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !in_ary_fft )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
     c= (FLOAT*)calloc( OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !c )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    x = (FLOAT*)calloc( OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !x )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
    in_complex = (FLOAT*)calloc( 2*OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !in_complex )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
     in_complex_bb= (FLOAT*)calloc( 2*OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !in_complex_bb )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
     ref_complex= (FLOAT*)calloc( 2*OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !ref_complex )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
     product= (FLOAT*)calloc( 2*OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !product )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
     cartesian= (FLOAT*)calloc( 2*OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !cartesian )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
     ref_complex_bb= (FLOAT*)calloc( 2*OFDMA_ARY_SZ, sizeof(FLOAT) );
    if( !ref_complex_bb )
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }
        
    cmplx_fft_in    =(FLOAT*)calloc( OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );
    cmplx_fft_ref   =(FLOAT*)calloc( OFDMA_Tx_sample_sz*2, sizeof(FLOAT) ); 
    mask_ary        = (FLOAT*)calloc( OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );
    sum_iq          =(FLOAT*)calloc( OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );
    ref_iq          =(FLOAT*)calloc( OFDMA_Tx_sample_sz*2, sizeof(FLOAT) );
    
    if(!cmplx_fft_in  || !cmplx_fft_ref  || !mask_ary  || !sum_iq || !ref_iq)
        {
        flt_code = TC_OUT_OF_MEMORY;
        goto error_lbl;
        }

    flt_code = OFDMA_do_stuff_once();
    if( flt_code != STS_OK ) goto error_lbl;
    //bin_resolution = sample_rate/(float)in_size;


    zero_f(ref_complex,OFDMA_ARY_SZ*2);
    zero_f(product,OFDMA_ARY_SZ*2);
    v_pick(ref_ary,0,1,ref_complex,0,2,in_size);


    cmplx_multiply (ref_complex,complex_carrier_bb, product, in_size);
    flt_code = spFFTW::CmplxFFT.forwardFFT( in_size, (spFFTW::fftw_complex*)product,(spFFTW::fftw_complex*)cartesian);
    if( flt_code != STS_OK )goto error_lbl;

    c_bin = in_size/4;
    start_index = 2*c_bin;
    stop_index = 2*in_size -2*c_bin;
    for(i=start_index; i<stop_index;i++)
        cartesian [i] = 0.0;

    flt_code = spFFTW::CmplxFFT.inverseFFT( in_size, (spFFTW::fftw_complex*)cartesian,(spFFTW::fftw_complex*)ref_complex_bb);
    if( flt_code != STS_OK )goto error_lbl;
    for(i=0; i<in_size*2; i++)
        ref_complex_bb[i]*= (float) 2.0;

     
    flt_code= spFFTW::RealFFT.forwardFFT (in_size,ref_ary,ref_ary_fft);
    if( flt_code != STS_OK ) goto error_lbl;
    //vp_neg 
    for(i=0; i<((in_size/2)-1); i++)
        ref_ary_fft[3+(i*2)]=-ref_ary_fft[3+(i*2)];
    

    flt_code= spFFTW::RealFFT.forwardFFT (in_size,in_ary,in_ary_fft);
    if( flt_code != STS_OK ) goto error_lbl;
    in_ary_fft [1] = 0.0;    // remove nyquist signal
    
    zero_f(c,OFDMA_ARY_SZ);

    cmplx_multiply (&ref_ary_fft[2], &in_ary_fft[2], &c[2], in_size/2-1);
    flt_code= spFFTW::RealFFT.inverseFFT (in_size,c,c);
    if( flt_code != STS_OK ) goto error_lbl;

    //vp_abs 
    for(i=0; i<in_size; i++)
        c[i]= (float) fabs(c[i]);
    zero_f(in_complex,OFDMA_ARY_SZ*2);
    for(i=0; i<in_size; i++){
        in_complex[i]=in_ary[i];
        in_complex[in_size+i]=in_ary[i];
    }
    
    //vp_maxi 
    position=0;
    temp=c[0];
    for(i=0; i<in_size; i++){
      if(c[i]>temp){
          temp=c[i];
          position=i;}
    }
 
    for(i=0, j=position+1; j < position+in_size+1; i++,j++)
        in_ary[i] = in_complex [j];
    if(OFDMA_ARY_SZ<in_size)
        elem=OFDMA_ARY_SZ;
    else
        elem=in_size;
    for(i=0; i<elem; i++)
        x[i] = in_ary[i];
    //v = (float)position;

    zero_f(in_complex,OFDMA_ARY_SZ*2);
    zero_f(in_complex_bb,OFDMA_ARY_SZ*2);
    v_pick (x, 0, 1, in_complex,  0, 2, in_size);
    zero_f(product,OFDMA_ARY_SZ*2);

    cmplx_multiply (in_complex, complex_carrier_bb, product, in_size);
    flt_code = spFFTW::CmplxFFT.forwardFFT( in_size, (spFFTW::fftw_complex*)product,(spFFTW::fftw_complex*)cartesian);
    if( flt_code != STS_OK )goto error_lbl;
    c_bin        = in_size/4/2;
    start_index  = 2*c_bin+1;
    stop_index   = 2*in_size -2*c_bin;
    for(i=start_index-1; i<stop_index; i++)
        cartesian [i] = 0.0;
  //cartesian [1:2] = 0.0
    flt_code = spFFTW::CmplxFFT.inverseFFT( in_size, (spFFTW::fftw_complex*)cartesian,(spFFTW::fftw_complex*)in_complex_bb);
    if( flt_code != STS_OK )goto error_lbl;
    for(i=0; i<in_size*2; i++)
        in_complex_bb[i]*= (float) 2.0;

       
    start_index = 2*(768)+1;
    stop_index  = start_index+2*OFDMA_Tx_sample_sz-1;
    for(i=0, j=start_index-1; i<(stop_index-start_index+1); i++,j++)
        sum_iq_1[i]= in_complex_bb [j];
    start_index = 2*(1024)+1;
    stop_index  = start_index+2*OFDMA_Tx_sample_sz-1;
    for(i=0, j=start_index-1; i<(stop_index-start_index+1); i++,j++)
        sum_iq_2[i]= in_complex_bb[j];
    for(i=0; i<OFDMA_Tx_sample_sz*2; i++)
        sum_iq[i] = (float) (0.5*(sum_iq_1[i] + sum_iq_2[i]));
    id_start_index = 2*(768)+1;
    id_stop_index  = id_start_index+2*OFDMA_Tx_sample_sz-1;

    for(i=0, j=id_start_index-1; i<(id_stop_index-id_start_index+1); i++,j++)       
        ref_iq[i] = ref_complex_bb [j];
    flt_code = spFFTW::CmplxFFT.forwardFFT(OFDMA_Tx_sample_sz, (spFFTW::fftw_complex*)ref_iq,(spFFTW::fftw_complex*)ref_iq_cfft);
    if( flt_code != STS_OK )goto error_lbl;
    flt_code = spFFTW::CmplxFFT.forwardFFT(OFDMA_Tx_sample_sz, (spFFTW::fftw_complex*)sum_iq,(spFFTW::fftw_complex*)sum_iq_cfft);
    if( flt_code != STS_OK )goto error_lbl;

    zero_f(mask_ary,OFDMA_Tx_sample_sz*2);
    zero_f(chan_freq_resp_cmplx,2*OFDMA_Tx_sample_sz);

    cmplx_divide (ref_iq_cfft, sum_iq_cfft, chan_freq_resp_cmplx, 27);
    cmplx_divide (&ref_iq_cfft[2*OFDMA_Tx_sample_sz-2*26], &sum_iq_cfft[2*OFDMA_Tx_sample_sz-2*26], 
                  &chan_freq_resp_cmplx[2*OFDMA_Tx_sample_sz-2*26], 26);
       
    if (num_symbols > OFDMA_MAX_SYMBOL)
       num_symbols = OFDMA_MAX_SYMBOL;       // legacy code.

   num_blocks  = num_symbols;

   zero_f(evm_msr,OFDMA_MAX_SYMBOL);
   index = 2*(OFDMA_data_start-1)+1;

   for(i=0; i<num_symbols*OFDMA_N_st; i++)
   {
       plot_constellation[i][0]  = -1.0;
       plot_constellation[i][1]  = -1.0;
       //plot_constellation_ref[i][0] = -1.0;
       //plot_constellation_ref[i][1] = -1.0;
   }
      
   zero_f(total_power_evm,OFDMA_N_st);
   
   for (m = 1; m<= num_blocks; m++)
   {
       start_index = index       + (m-1)*2*OFDMA_T_symbol_sz; 
       stop_index  = start_index + 2*OFDMA_Tx_sample_sz-1;
       for(i=0, j=start_index-1; i<(stop_index-start_index+1); i++,j++)
       {
           sum_iq[i] = in_complex_bb[j];
           ref_iq[i] = ref_complex_bb[j];
       }


       flt_code = spFFTW::CmplxFFT.forwardFFT(OFDMA_Tx_sample_sz, (spFFTW::fftw_complex*)sum_iq,(spFFTW::fftw_complex*)sum_iq_cfft);
       if( flt_code != STS_OK )goto error_lbl;
       flt_code = spFFTW::CmplxFFT.forwardFFT(OFDMA_Tx_sample_sz, (spFFTW::fftw_complex*)ref_iq,(spFFTW::fftw_complex*)ref_iq_cfft);
       if( flt_code != STS_OK )goto error_lbl;

       num_bins= OFDMA_Tx_sample_sz-1     ;

       zero_f(corr_iq,OFDMA_Tx_sample_sz*2);
       cmplx_multiply (&sum_iq_cfft[2],&chan_freq_resp_cmplx[2], &corr_iq[2], num_bins);
       for(i=0; i<OFDMA_Tx_sample_sz*2; i++)
       {       
           cmplx_fft_in[i]= corr_iq[i]*(float)((float)OFDMA_Tx_sample_sz/(float)4);
           cmplx_fft_ref[i]= ref_iq_cfft[i]*(float)((float)OFDMA_Tx_sample_sz/(float)4);
       }

       symbol_number = m;
       OFDMA_calc_evm ( cmplx_fft_in, OFDMA_Tx_sample_sz*2,cmplx_fft_ref, symbol_number, &evm_msr[symbol_number-1], plot_constellation);
    } 
  
  if(constell){
     for(i=0, k=0; k < ((2* num_symbols *OFDMA_N_st) -1); i++, k+=2)
    {
       constell[k] = plot_constellation[i][0];
       constell[k+1] = plot_constellation[i][1];
    } 
  }
//plot_constellation     
//plot_constellation_ref
 
//    return OFDMA_evm_measured;
error_lbl:
    if(ref_ary_fft) free(ref_ary_fft);
    if(in_ary_fft) free(in_ary_fft);
    if(c) free(c);
    if(x) free(x);
    if(in_complex) free(in_complex);
    if(in_complex_bb) free(in_complex_bb);
    if(ref_complex) free(ref_complex);
    if(product) free(product);
    if(cartesian) free(cartesian);
    if(ref_complex_bb) free(ref_complex_bb);
    if(cmplx_fft_in)  free(cmplx_fft_in);
    if(cmplx_fft_ref)  free(cmplx_fft_ref);
    if(mask_ary)  free(mask_ary);
    if(sum_iq)  free(sum_iq);
    if(ref_iq)  free(ref_iq);
    return OFDMA_evm_measured;
}
// swaps little and big endians
void endian_swap(unsigned int& x)
{
    x = (x>>24) | ((x<<8) & 0x00FF0000) | ((x>>8) & 0x0000FF00) | (x<<24);
}

// reads input arrays values from files
void ReadInputValues(float* arrMsr, float* arrRef)
{
	FILE *fp = fopen("/vobs/bifs/evm/unit_test/ofdm_evm_test.bin","rb");
	if (fp ==NULL)
	{
		 cout << "File ofdm_evm_test.bin read error\n";
	}
	fread(arrMsr, sizeof(float),OFDMA_ARY_SZ,fp);
	fclose(fp);

	fp = fopen("/vobs/bifs/evm/unit_test/mod_carrier_54Mbps.bin","rb");
	if (fp == NULL)
	{
		cout << "File mod_carrier_54Mbps.bin read error\n";
	}
	fread(arrRef, sizeof(float),OFDMA_ARY_SZ,fp);
	fclose(fp);
}

// Calls Cadence's ofdm_evm_2_do_math and UTL_EVM::OfdmEvm functions
// and compares the results.
// TestOfdmEvm_ss_cn test is for single site without constellation array.
TEST( TestOfdmEvm_ss_cn )
{
	FloatS1D MsrArray(OFDMA_ARY_SZ);
	FloatS1D RefArray(OFDMA_ARY_SZ);
	const FloatS& SampleRate = 80;

	int i;
	LWORD flt_code;
	float* arrMsr = new float[OFDMA_ARY_SZ];
	float* arrRef = new float[OFDMA_ARY_SZ];
	float* arrCon = new float[OFDMA_MAX_SYMBOL*OFDMA_N_st*2];
	LWORD size = OFDMA_ARY_SZ;
	LWORD numSymbols = OFDMA_MAX_SYMBOL;
	LWORD constArrSize = OFDMA_MAX_SYMBOL*OFDMA_N_st*2;
	ReadInputValues(arrMsr, arrRef);
	assert(sizeof(unsigned int) == sizeof(float) && 4 == sizeof(float));
	for (i = 0; i < OFDMA_ARY_SZ; i ++)
	{
		endian_swap((unsigned int&)arrMsr[i]);
		endian_swap((unsigned int&)arrRef[i]);
		MsrArray[i] = arrMsr[i];
		RefArray[i] = arrRef[i];
	}

	// Cadence's ofdm_evm_2_do_math call

	float result_old = ofdm_evm_2_do_math (arrMsr, arrRef, size, SampleRate, numSymbols, arrCon, constArrSize, flt_code);
struct timeval start, end;
gettimeofday(&start, 0);
	result_old = ofdm_evm_2_do_math (arrMsr, arrRef, size, SampleRate, numSymbols, arrCon, constArrSize, flt_code);
gettimeofday(&end, 0);
int oldDuration = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);

	FloatS result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, numSymbols);
gettimeofday(&start, 0);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, numSymbols);
gettimeofday(&end, 0);
int newDuration = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);

std::cout << "New " << newDuration << " old " << oldDuration << std::endl;

	CHECK_CLOSE(result_old, result, 1e-5);

	// provokating an error
	MsrArray.Resize(1234);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, numSymbols);
	// end of error provokation

	delete []arrMsr;
	delete []arrRef;
	delete []arrCon;
}

TEST( TestOfdmEvm_ss_cy )
{
	FloatS1D MsrArray(OFDMA_ARY_SZ);
	FloatS1D RefArray(OFDMA_ARY_SZ);
	const FloatS& SampleRate = 80;
	const IntS NrSymbols = OFDMA_MAX_SYMBOL;
	FloatS2D ConArray(NrSymbols*OFDMA_N_st,2);

	int i;
	LWORD flt_code;
	float* arrMsr = new float[OFDMA_ARY_SZ];
	float* arrRef = new float[OFDMA_ARY_SZ];
	float* arrCon = new float[OFDMA_MAX_SYMBOL*OFDMA_N_st*2];
	LWORD old_size = OFDMA_ARY_SZ;
	LWORD old_NrSymbols = OFDMA_MAX_SYMBOL;
	LWORD old_ConstArrSize = NrSymbols*OFDMA_N_st*2;
	ReadInputValues(arrMsr, arrRef);
	assert(sizeof(unsigned int) == sizeof(float) && 4 == sizeof(float));
	for (i = 0; i < OFDMA_ARY_SZ; i ++)
	{
		endian_swap((unsigned int&)arrMsr[i]);
		endian_swap((unsigned int&)arrRef[i]);
		MsrArray[i] = arrMsr[i];
		RefArray[i] = arrRef[i];
	}

	// Cadence's ofdm_evm_2_do_math call
	float result_old = ofdm_evm_2_do_math (arrMsr, arrRef, old_size, SampleRate, old_NrSymbols, arrCon, old_ConstArrSize, flt_code);

	FloatS result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);

	FloatS2D ConArray_new(NrSymbols*OFDMA_N_st,2);
	float* arrCon_ = arrCon;
	for (i = 0; i < NrSymbols*OFDMA_N_st; i++)
	{
		ConArray_new[i][0] = *arrCon_++;
		ConArray_new[i][1] = *arrCon_++;
	}

	CHECK_CLOSE(result_old, result, 1e-5);
	CHECK_ARRAY_CLOSE(ConArray, ConArray_new, NrSymbols*OFDMA_N_st, 1e-6);

	// provokating an errors
	MsrArray.Resize(1234);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);

	MsrArray.Resize(9999);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);

	MsrArray.Resize(8192);
	RefArray.Resize(5678);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);

	RefArray.Resize(8192);
	ConArray.Resize(NrSymbols*51,2);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);

	RefArray.Resize(8192);
	ConArray.Resize(NrSymbols*OFDMA_N_st,3);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);

	// end of error provokation

	delete []arrMsr;
	delete []arrRef;
	delete []arrCon;
}

TEST( TestOfdmEvm_ms_cn )
{
	FloatM1D MsrArray(OFDMA_ARY_SZ);
	FloatM1D RefArray(OFDMA_ARY_SZ);
	const FloatS& SampleRate = 80;
	const IntS NrSymbols = OFDMA_MAX_SYMBOL;

	int i;
	LWORD flt_code;
	float* arrMsr = new float[OFDMA_ARY_SZ];
	float* arrRef = new float[OFDMA_ARY_SZ];
	float* arrCon = new float[OFDMA_MAX_SYMBOL*OFDMA_N_st*2];
	LWORD old_size = OFDMA_ARY_SZ;
	LWORD old_NrSymbols = OFDMA_MAX_SYMBOL;
	LWORD old_ConstArrSize = OFDMA_MAX_SYMBOL*OFDMA_N_st*2;
	ReadInputValues(arrMsr, arrRef);
	assert(sizeof(unsigned int) == sizeof(float) && 4 == sizeof(float));
	for (i = 0; i < OFDMA_ARY_SZ; i++)
	{
		endian_swap((unsigned int&)arrMsr[i]);
		endian_swap((unsigned int&)arrRef[i]);
	}
	SiteIter si;
	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < OFDMA_ARY_SZ; i++)
		{
			MsrArray[*si][i] = arrMsr[i];
			RefArray[*si][i] = arrRef[i];
		}
	}

	// Cadence's ofdm_evm_2_do_math call
	float result_old = ofdm_evm_2_do_math (arrMsr, arrRef, old_size, SampleRate, old_NrSymbols, arrCon, old_ConstArrSize, flt_code);

	FloatM result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols);

	CHECK_CLOSE(result_old, result, 1e-5);

	// provokating an error
	MsrArray.Resize(1234);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols);
	// end of error provokation

	delete []arrMsr;
	delete []arrRef;
	delete []arrCon;
}


TEST( TestOfdmEvm_ms_cy )
{
	FloatM1D MsrArray(OFDMA_ARY_SZ);
	FloatM1D RefArray(OFDMA_ARY_SZ);
	const FloatS& SampleRate = 80;
	const IntS NrSymbols = OFDMA_MAX_SYMBOL;
	FloatM2D ConArray(NrSymbols*OFDMA_N_st,2);

	int i;
	LWORD flt_code;
	float* arrMsr = new float[OFDMA_ARY_SZ];
	float* arrRef = new float[OFDMA_ARY_SZ];
	float* arrCon = new float[OFDMA_MAX_SYMBOL*OFDMA_N_st*2];
	LWORD old_size = OFDMA_ARY_SZ;
	LWORD old_NrSymbols = OFDMA_MAX_SYMBOL;
	LWORD old_ConstArrSize = OFDMA_MAX_SYMBOL*OFDMA_N_st*2;
	ReadInputValues(arrMsr, arrRef);
	assert(sizeof(unsigned int) == sizeof(float) && 4 == sizeof(float));
	for (i = 0; i < OFDMA_ARY_SZ; i++)
	{
		endian_swap((unsigned int&)arrMsr[i]);
		endian_swap((unsigned int&)arrRef[i]);
	}
	SiteIter si;
	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < OFDMA_ARY_SZ; i++)
		{
			MsrArray[*si][i] = arrMsr[i];
			RefArray[*si][i] = arrRef[i];
		}
	}

	// Cadence's ofdm_evm_2_do_math call
	float result_old = ofdm_evm_2_do_math (arrMsr, arrRef, old_size, SampleRate, old_NrSymbols, arrCon, old_ConstArrSize, flt_code);

	FloatM result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);

	FloatM2D ConArray_new(NrSymbols*OFDMA_N_st,2);
	float* arrCon_ = arrCon;
	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < NrSymbols*OFDMA_N_st; i++)
		{
			ConArray_new[*si][i][0] = *arrCon_++;
			ConArray_new[*si][i][1] = *arrCon_++;
		}
		arrCon_ = arrCon;
	}
	CHECK_ARRAY_CLOSE(ConArray, ConArray_new, NrSymbols*OFDMA_N_st, 1e-6);

	CHECK_CLOSE(result_old, result, 1e-5);

	// provokating an error
	MsrArray.Resize(1234);
	result = UTL_EVM::OfdmEvm(MsrArray, RefArray, SampleRate, NrSymbols, ConArray);
	// end of error provokation

	delete []arrMsr;
	delete []arrRef;
	delete []arrCon;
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

