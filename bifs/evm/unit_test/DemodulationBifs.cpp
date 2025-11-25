// ****************************** Unison ***************************************
// DemodulationBifs.cpp
// Unit test code for Demodulation80211b bif function
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions
#include <unit_test/LtxSutMacros.h>
#include "../internal/Evm.h"

#define     USE_NS
#include "include/vp_utils.h"
#include "include/mathfct.h"
#include "include/vp_complex.hxx"
#include "include/vp_math.hxx"
#include "include/spfftw.h"


static int LOADED_SITES_NUM = 4;


const int ARR_SIZE = 39424;
const int FILTER_ARR_SIZE = 49;
const int CONST_ARR_IN_FUNC_SIZE = 32768*2;
const int EVM_ERR_ARR_SIZE = 500;
static float sig_arr[ARR_SIZE];
static float filter_arr[FILTER_ARR_SIZE];
static float cons_arr[ARR_SIZE][2];
static float evm_arr[EVM_ERR_ARR_SIZE];

#define MHz *1e6
#define loc_szz MAX_SYMBOLS

using namespace std;

//put those element into a struct so they can be returned by one call
//this is a big structur so we will pass by reference instead of value
struct OFDM_evm_results
{
    float evm_rms_theoretical;
    float evm_pk;
    float constal[loc_szz][2];
    int   constal_elems;
    float error_iq  [loc_szz];
    int   error_iq_elems;
    float 	frequency_measured; //Interpolated frequency bin
};

static OFDM_evm_results result;

static float float_rms ( float * vec, int num_elements );
static LWORD cartesian_to_polar_f (float * sig, int size, float * res);
static void vp_ramp_f (float offset, float gain, float *bb_phase, signed int, signed int);
static void vp_cos_f (float *bb_phase, signed int stride, float *cos_ary, signed int stride2, signed int len);
static void vp_sin_f (float *bb_phase, signed int stride, float *sin_ary, signed int stride2, signed int len);
static void OFDM_evm_802_11b_calc_new (float *, float *,int, float, OFDM_evm_results& result, bool new_code);
static void vp_abs_f (float *, signed int, float *, signed int, signed int);
static void vp_sqr_f (float *, signed int, float *, signed int, signed int);
static void vp_sqrt_f (float *, signed int, float *, signed int,signed int);
static float avg_f (float *,int len);
static void xtrm_f (float * sig, int size, float * res );


void xtreme_range(float* in_ary, float out_ary[4], signed int start, signed int stop);

//big array: pass by reference (array is actually a pointer so it shouldn't make any difference)
static void Plot_constellation_new (float *i_array, float *q_array, int n_elems, float phase_plot[][2]);
static float Find_waveform_peak (float * in_ary, int n_elems);
static void vp_pick_f (float *, signed int,signed int, float *, signed int,signed int,signed int);

void cmulf (float *v1, signed int i1, float *v2,signed int i2,float *v3,signed int i3, signed int nel)
{
    signed int     i,ri1=i1,ri2=i2,ri3=i3,rnel=nel;
    float    *rv1=v1,*rv2=v2,*rv3=v3;
    float    *rv1IM=&rv1[1],*rv2IM=&rv2[1],*rv3IM=&rv3[1];


    for (i = 0; i < rnel; i++)
    {
        *rv3 = (*rv1 * *rv2)-(*rv1IM * *rv2IM);
        *rv3IM = *rv1 * *rv2IM + *rv1IM * *rv2;

        rv1 = &rv1[ri1];rv2 = &rv2[ri2];rv3 = &rv3[ri3];
        rv1IM = &rv1IM[ri1];rv2IM = &rv2IM[ri2]; rv3IM = &rv3IM[ri3];
    }
}

void atan2f (float *v1, signed int i1, float *v2,signed int i2,float *v3,signed int i3, signed int nel)
{
    signed int     i,ri1=i1,ri2=i2,ri3=i3,rnel=nel;
    float    *rv1=v1,*rv2=v2,*rv3=v3;

    for (i = 0; i < rnel; i++)
    {
        *rv3 = (float)atan2((float)*rv2, (float)*rv1);	/* atan2 the values */
        rv1 = &rv1[ri1];rv2 = &rv2[ri2];rv3 = &rv3[ri3];
    }
}


static signed int DQPSK_agere (float * carrier_sig,unsigned int sig_len, float * filter_taps,unsigned int fil_len, int data_rate,int oversampling, OFDM_evm_results& result, LWORD *status,
                         bool new_code)
{
    float    var_cart       [2];
    float    var_pol        [2];
    int      index, i;
    int      used_sz, timing_sz,symbols;
    int      scale_bin,carrier_bin;
    float    carrier_phase;
    float    symbol_phase, symbol_phase_ref;
    float    carrier_offset_phase;
    float    scale, peak_value,avg, offset, gain;

    static float    *product=NULL;
    static float    *fourth_power=NULL;
    static float    *temp_prod_arry=NULL;
    static float    *temp_arry_big=NULL;
    static float    *cos_ary=NULL;
    static float    *sin_ary=NULL;
    static float    *I_bb=NULL;
    static float    *Q_bb=NULL;
    static float    *bb_phase=NULL;
    static float    *ramp_ary=NULL;
    static float    *symbol_timing=NULL;
    static float    *I_deci=NULL;
    static float    *Q_deci=NULL;
    static float    *I_out=NULL;
    static float    *Q_out=NULL;
    static float    *rc=NULL;
    static float    *cmplx_filter=NULL;
    static float    *cmplx_out=NULL;
    static float    *complex_carrier=NULL;
    static float    *complex_product=NULL;
    static float    *temp_cmplx_prod=NULL;
    static float    *temp_cmplx  =NULL;
    static float    *temp_filter  =NULL;

    static boolean  done_once=0;
    unsigned int mem_size;

    //record error
    LWORD err = 0;

    mem_size=sig_len; //*sizeof(float);

    int remainder = sig_len % 4;
    int big_sz;
    if(remainder != 0 )
        used_sz = sig_len;
    else
        used_sz = sig_len /4;

    big_sz = 4 * used_sz;

    int c_size = 2 * sig_len;

        //allocate memory and initialize arrays
        cos_ary         = new float[mem_size]; memset(cos_ary, 0, mem_size * sizeof(cos_ary[0]));
        sin_ary         = new float[mem_size]; memset(sin_ary, 0, mem_size * sizeof(sin_ary[0]));
        I_bb            = new float[mem_size]; memset(I_bb, 0, mem_size * sizeof(I_bb[0]));
        Q_bb            = new float[mem_size]; memset(Q_bb, 0, mem_size * sizeof(Q_bb[0]));
        Q_out           = new float[mem_size]; memset(Q_out, 0, mem_size * sizeof(Q_out[0]));
        I_out           = new float[mem_size]; memset(I_out, 0, mem_size * sizeof(I_out[0]));
        bb_phase        = new float[mem_size]; memset(bb_phase, 0, mem_size * sizeof(bb_phase[0]));
        ramp_ary        = new float[mem_size]; memset(ramp_ary, 0, mem_size * sizeof(ramp_ary[0]));
        symbol_timing   = new float[mem_size]; memset(symbol_timing, 0, mem_size * sizeof(symbol_timing[0]));

        fourth_power    = new float[big_sz];   memset(fourth_power, 0, big_sz * sizeof(fourth_power[0]));
        temp_arry_big   = new float[big_sz];   memset(temp_arry_big, 0, big_sz * sizeof(temp_arry_big[0]));
        temp_prod_arry  = new float[big_sz];   memset(temp_prod_arry, 0, big_sz * sizeof(temp_prod_arry[0]));
        product         = new float[big_sz];   memset(product, 0, big_sz * sizeof(product[0]));

        I_deci          = new float[mem_size/oversampling];   memset(I_deci, 0, (mem_size/oversampling) * sizeof(I_deci[0]));
        Q_deci          = new float[mem_size/oversampling];   memset(Q_deci, 0, (mem_size/oversampling) * sizeof(Q_deci[0]));

        rc              = new float[c_size];   memset(rc, 0, c_size * sizeof(rc[0]));
        cmplx_filter    = new float[c_size];   memset(cmplx_filter, 0, c_size * sizeof(cmplx_filter[0]));
        temp_filter     = new float[c_size];   memset(temp_filter, 0, c_size * sizeof(temp_filter[0]));
        temp_cmplx      = new float[c_size];   memset(temp_cmplx, 0, c_size * sizeof(temp_cmplx[0]));
        cmplx_out       = new float[c_size];   memset(cmplx_out, 0, c_size * sizeof(cmplx_out[0]));
        complex_carrier = new float[c_size];   memset(complex_carrier, 0, c_size * sizeof(complex_carrier[0]));
        complex_product = new float[c_size];   memset(complex_product, 0, c_size * sizeof(complex_product[0]));
        temp_cmplx_prod = new float[c_size];   memset(temp_cmplx_prod, 0, c_size * sizeof(temp_cmplx_prod[0]));

    offset = 0.0;
    carrier_bin = sig_len/4;
    gain = 2.0*PI*(float)carrier_bin/(float)sig_len;
    vp_ramp_f(offset, gain, ramp_ary, 1, sig_len);

    avg=0.0;
    for(i=0; i<sig_len; i++)
    {
        avg+=carrier_sig[i];
    }
    avg/=sig_len;


    //remove dc
    for(i=0; i<sig_len; i++)
        carrier_sig[i]=carrier_sig[i]-avg;

    scale       = float_rms(carrier_sig,sig_len);
    peak_value  = scale * (float)sqrt((DOUBLE)2.0);


   if ((err = spFFTW::RealFFT.forwardFFT( used_sz,  (spFFTW::fftw_real*) carrier_sig, temp_arry_big )) != 0)
       { if (status) *status = err; return (1); }


   temp_arry_big [0] = 0.0;
   temp_arry_big [1] = 0.0;

   if ((err = spFFTW::RealFFT.inverseFFT( big_sz,  (spFFTW::fftw_real*) temp_arry_big, fourth_power )) != 0)
       { if (status) *status = err; return (1); }


    if (data_rate == (float)OFDM_1MBPS)
    {
        for(i=0; i<big_sz; i++)
            temp_prod_arry[i] = fourth_power[i]*fourth_power[i];
        scale_bin = 2;
    }
    else
    {
        for(i=0; i<big_sz; i++)
            temp_prod_arry[i]  = fourth_power[i]*fourth_power[i]*fourth_power[i]*fourth_power[i];
        scale_bin = 4;
    }

   if ((err = spFFTW::RealFFT.forwardFFT( big_sz, (spFFTW::fftw_real*)  temp_prod_arry,  product )) != 0)
       { if (status) *status = err; return (1); }


    index = 2*((used_sz/4)*scale_bin);
    var_cart[0] = product [index];
    var_cart[1] = product [index+1];

    if ((err = cartesian_to_polar_f (var_cart, sizeof(var_cart)/sizeof(float),var_pol)) != 0)
        { if (status) *status = err; return (1); }

    carrier_phase = (360.0 - var_pol[1])/(float)scale_bin;

    carrier_offset_phase = 45.0;

    offset = DEG_TO_RAD*(-carrier_phase +carrier_offset_phase );

    for(i=0; i<sig_len; i++)
    {
        bb_phase[i] = ramp_ary[i] + offset;
    }

    vp_cos_f (bb_phase, 1, cos_ary, 1, sig_len);
    vp_sin_f (bb_phase, 1, sin_ary, 1, sig_len);


    if(peak_value > 0.000)
    {
        for(i=0; i<sig_len; i++)
        {
            cos_ary[i]=  2.0*cos_ary[i]/ (peak_value + 1e-14);
            sin_ary[i]= -2.0*sin_ary[i]/ (peak_value + 1e-14) ;
        }
    }


    const LCOUNT    zero = 0;
    const LCOUNT    one  = 1;
    const LCOUNT    two  = 2;
    const LCOUNT    lc_sig_len  = sig_len;

    tVP_SOFTWARE_MUL ( carrier_sig, &one, cos_ary, &one, I_out, &one,  &lc_sig_len);
    tVP_SOFTWARE_MUL ( carrier_sig, &one, sin_ary, &one, Q_out, &one,  &lc_sig_len);


   if ((err = spFFTW::RealFFT.forwardFFT( sig_len,(spFFTW::fftw_real*)  I_out, I_bb )) != 0)
       { if (status) *status = err; return (1); }


   if ((err = spFFTW::RealFFT.forwardFFT( sig_len, (spFFTW::fftw_real*)  Q_out, Q_bb )) != 0)
       { if (status) *status = err; return (1); }


    signed int idx_bb = (2 * sig_len / 4 + 3) - 1;


    for(i = idx_bb; i < sig_len; i++)
    {
        Q_bb[i] = 0.0;
        I_bb[i] = 0.0;
    }

    tVP_SOFTWARE_PICK (carrier_sig, &zero, &one, rc             , &zero, &two, &lc_sig_len);

    //vp_pick_f (carrier_sig, 0, 1, rc             , 0, 2, sig_len);
    //vp_pick_f (cos_ary    , 0, 1, complex_carrier, 0, 2, sig_len);
    //vp_pick_f (sin_ary    , 0, 1, complex_carrier, 1, 2, sig_len);

    tVP_SOFTWARE_PICK (cos_ary    , &zero, &one, complex_carrier, &zero, &two, &lc_sig_len);
    tVP_SOFTWARE_PICK (sin_ary    , &zero, &one, complex_carrier, &one , &two, &lc_sig_len);

    tVP_SOFTWARE_CMUL( (VP_COMPLEX_FLOAT *)  rc, &one, (VP_COMPLEX_FLOAT *)  complex_carrier, &one, (VP_COMPLEX_FLOAT *) temp_cmplx_prod,
    &one, &lc_sig_len);

     err = spFFTW::CmplxFFT.forwardFFT( sig_len , (spFFTW::fftw_complex*)temp_cmplx_prod, (spFFTW::fftw_complex*)complex_product );
     if (err != 0)  { if (status) *status = err; return (1); }

    signed int idx_cmplx = c_size /4;

    for(i = idx_cmplx; i < (c_size - index); i ++)
    {
        complex_product[i] = 0.0;
    }


    const LCOUNT    lc_fil_len  = fil_len;
    tVP_SOFTWARE_PICK (filter_taps, &zero, &one, temp_cmplx , &zero, &two, &lc_fil_len);

    err = spFFTW::CmplxFFT.forwardFFT( sig_len, (spFFTW::fftw_complex*)temp_cmplx,  (spFFTW::fftw_complex*)cmplx_filter );
    if (err != 0)     { if (status) *status = err; return (1); }


    for(i = 0; i < c_size; i ++)
    {
        cmplx_filter[i] = (float)(sig_len/1) * cmplx_filter[i];
    }


    const LCOUNT lcount_sig_len = sig_len ; //2;

    temp_filter[0]  = 0.0;
    temp_filter[1]  = 0.0;
    cmplx_filter[0] = 0.0;
    cmplx_filter[1] = 0.0;

    tVP_SOFTWARE_CMUL((VP_COMPLEX_FLOAT *) complex_product, &one, (VP_COMPLEX_FLOAT *) cmplx_filter, &one, (VP_COMPLEX_FLOAT *) temp_filter, &one,
    &lcount_sig_len) ;

    temp_filter [0] = complex_product[0] ;
    temp_filter [1] = complex_product[1] ;

    err = spFFTW::CmplxFFT.inverseFFT( c_size/2, (spFFTW::fftw_complex*)temp_filter, (spFFTW::fftw_complex*)cmplx_out );
    if (err != 0)     { if (status) *status = err; return (1); }


    for(i = 0; i < c_size; i ++)
    {
        cmplx_out [i] = 2.0 *  cmplx_out [i];
    }

    tVP_SOFTWARE_PICK (cmplx_out ,&zero, &two, I_bb, &zero , &one, &lc_sig_len);
    tVP_SOFTWARE_PICK (cmplx_out , &one, &two, Q_bb, &zero , &one, &lc_sig_len);

    remainder = sig_len % 8;
    if(remainder != 0 )
        timing_sz = sig_len;
    else
        timing_sz = sig_len /8;

    if(timing_sz > sig_len)
        timing_sz = sig_len;

    for(i=0; i<timing_sz; i++)
        symbol_timing[i] = (I_bb[i]*I_bb[i] + Q_bb[i]*Q_bb[i]);  //-> symbol_timing == product in lenny code


    memset(product, 0, big_sz * sizeof(product[0]));
   if ((err = spFFTW::RealFFT.forwardFFT( timing_sz, (spFFTW::fftw_real*)  symbol_timing, product )) != 0)
       { if (status) *status = err; return (1); }


    index= 2 * timing_sz/oversampling;
    var_cart[0]= product [index];
    var_cart[1]= product [index+1];

    if ((err = cartesian_to_polar_f (var_cart,2, var_pol)) != 0)
        { if (status) *status = err; return (1); }

    symbol_phase   = var_pol[1];

    symbol_phase_ref = (360. - symbol_phase)/360.0*(float)oversampling;

    float index_fl = 0;

    if(symbol_phase_ref < 0. )
        index_fl = symbol_phase_ref + (float) (round(fabs(symbol_phase_ref / oversampling))) * oversampling;
    else
        index_fl = symbol_phase_ref - (float) (round(fabs(symbol_phase_ref / oversampling))) * oversampling;


     if ((err = spFFTW::RealFFT.forwardFFT( sig_len, (spFFTW::fftw_real*)  I_bb , I_bb )) != 0)
        { if (status) *status = err; return (1); }

     if ((err = spFFTW::RealFFT.forwardFFT( sig_len, (spFFTW::fftw_real*)  Q_bb , Q_bb )) != 0)
        { if (status) *status = err; return (1); }


     offset =  2.0*PI*index_fl*1.0/float(sig_len);
     gain   = offset;

    //set this arrays back to zero
    memset(ramp_ary, 0, sig_len * sizeof(ramp_ary[0]));

    vp_ramp_f(offset, gain, ramp_ary, 1, sig_len/2);

    memset(cos_ary, 0, sig_len * sizeof(cos_ary[0]));
    memset(sin_ary, 0, sig_len * sizeof(sin_ary[0]));

    vp_cos_f (ramp_ary ,1, &cos_ary[2], 2 ,sig_len/2 - 1);
    vp_sin_f (ramp_ary ,1, &cos_ary[3], 2 ,sig_len/2 - 1);


    LCOUNT lcount_sig_len_div_2 = sig_len/2-1;
    tVP_SOFTWARE_CMUL((VP_COMPLEX_FLOAT *) I_bb, &one, (VP_COMPLEX_FLOAT *) cos_ary, &one, (VP_COMPLEX_FLOAT *) sin_ary, &one,
    &lcount_sig_len_div_2) ;
    sin_ary[0] = I_bb[0];
    sin_ary[1] = 0.0;

    if ((err = spFFTW::RealFFT.inverseFFT( sig_len, sin_ary , I_bb )) != 0)
        { if (status) *status = err; return (1); }

    memset(sin_ary, 0, sig_len * sizeof(sin_ary[0]));

    tVP_SOFTWARE_CMUL((VP_COMPLEX_FLOAT *) Q_bb, &one, (VP_COMPLEX_FLOAT *) cos_ary, &one, (VP_COMPLEX_FLOAT *) sin_ary, &one, &lcount_sig_len_div_2);
    sin_ary[0] = Q_bb[0];
    sin_ary[1] = 0.0;

     if ((err = spFFTW::RealFFT.inverseFFT( sig_len, sin_ary , Q_bb )) != 0)
        { if (status) *status = err; return (1); }

    index = 0;
    symbols = sig_len/oversampling;

    const LCOUNT  lc_index         = index;
    const LCOUNT  lc_oversampling  = oversampling;
    const LCOUNT  lc_symbols       = symbols;

    tVP_SOFTWARE_PICK (I_bb , &lc_index, &lc_oversampling, I_deci, &zero , &one, &lc_symbols);
    tVP_SOFTWARE_PICK (Q_bb , &lc_index, &lc_oversampling, Q_deci, &zero , &one, &lc_symbols);


    OFDM_evm_802_11b_calc_new (&I_deci[21], &Q_deci[21], (symbols - 22 - 1) , (float)(fabs(45.0-fabs((double)carrier_offset_phase))), result, new_code);


    delete [] product;
    delete [] temp_arry_big;
    delete [] cos_ary;
    delete [] sin_ary;
    delete [] I_bb;
    delete [] Q_bb;
    delete [] bb_phase;
    delete [] ramp_ary;
    delete [] symbol_timing;
    delete [] I_deci;
    delete [] Q_deci;
    delete [] I_out;
    delete [] Q_out;
    delete [] rc;
    delete [] cmplx_filter;
    delete [] complex_carrier;
    delete [] complex_product;
    delete [] temp_prod_arry;
    delete [] fourth_power;
    delete [] cmplx_out;
    delete [] temp_cmplx;
    delete [] temp_filter;
    delete [] temp_cmplx_prod;

    return(0);
}

void xtreme_range(float* in_ary, float out_ary[4], signed int start, signed int stop)
{
    float maxv, maxloc, minv, minloc;
    float *invar = in_ary;
    signed int i, maxidx, minidx;
    signed int nelm = stop-start;

    invar = &invar[start];


    maxv=*invar;
    minv=*invar;
    maxidx = 0;
    minidx = 0;
    for(i= 0; i<nelm; i++)
    {

        if (*invar>maxv)
        {
            maxv = *invar;
            maxidx = i;

        }

        if(*invar<minv)
        {
            minv = *invar;
            minidx = i;
        }

        invar = &invar[1];

    }
    out_ary[0] = maxv;
    out_ary[1] = (float)maxidx;
    out_ary[2] = minv;
    out_ary[3] = (float)minidx;



}

static float float_rms ( float * vec, int num_elements )
{
    float val ;
    unsigned int  n ;

    val=0.0;
    for  ( n = 0; n<num_elements ; n++ )
        val += (vec[n] * vec[n] ) ;

    val = (float)sqrt ( (DOUBLE)(val / (float)num_elements) ) ;
    return (val);
}


static void OFDM_evm_802_11b_calc_new (float *I_deci,float * Q_deci,int in_size, float /*phase_rotation_deg*/, OFDM_evm_results& result, bool new_code)
{

    int     i;
    int     number_of_chips;
    float   I_mean;
    float   Q_mean;
    float   I_mag;
    float   Q_mag;
    float   sum;
    float   min_max      [4];
    float   error_vector [loc_szz];
    float   delta_i      [loc_szz];
    float   delta_q      [loc_szz];

    float   ideal_point =  1.0/sqrt(2.0);

    memset(error_vector   , 0, loc_szz * sizeof(error_vector[0]   ));
    memset(delta_i        , 0, loc_szz * sizeof(delta_i[0]        ));
    memset(delta_i        , 0, loc_szz * sizeof(delta_q[0]        ));
    memset(result.error_iq, 0, loc_szz * sizeof(result.error_iq[0]));

    I_mean = avg_f(I_deci,in_size);
    Q_mean = avg_f(Q_deci,in_size);

    // remove the dc
    for (i=0; i<in_size; i++)
    {
      I_deci[i] -= I_mean;
      Q_deci[i] -= Q_mean;
    }

    if (!new_code)
    {
        Plot_constellation_new(I_deci, Q_deci, in_size,result.constal); // here in old code
        result.constal_elems=in_size;

        vp_abs_f (I_deci, 1 , I_deci, 1, in_size);
        vp_abs_f (Q_deci, 1 , Q_deci, 1, in_size);
    }
    float pn = 0;
    for(i=0; i<in_size; i++)
        pn += (I_deci[i]*I_deci[i] + Q_deci[i]*Q_deci[i]);

    pn = pn/ in_size;
    pn = sqrt(pn);

    for(i=0; i<in_size; i++)
    {
        I_deci[i] = I_deci[i]/(pn + 1e-12); //prevents divide by zero
        Q_deci[i] = Q_deci[i]/(pn + 1e-12);
    }

    if (new_code)
    {
        Plot_constellation_new(I_deci, Q_deci, in_size,result.constal); //here in new code
        result.constal_elems=in_size;

        vp_abs_f (I_deci, 1 , I_deci, 1, in_size);
        vp_abs_f (Q_deci, 1 , Q_deci, 1, in_size);
    }

    I_mag   = avg_f(I_deci, in_size);
    Q_mag   = avg_f(Q_deci, in_size);

    float i_gain   = I_mag/ideal_point;
    float q_gain   = Q_mag/ideal_point;
    float iq_ratio = i_gain/(q_gain+1e-12);// -- avoid divide by zero

    /*  code below computes the ideal error vector calculation.
     * computes evm relative to ideal constellation point excluding dc offset errors
     */

    for(i=0; i<in_size; i++)
    {
        delta_i[i] = I_deci[i] - ideal_point;
        delta_q[i] = Q_deci[i] - ideal_point;
    }

    vp_sqr_f (delta_i, 1, delta_i, 1, in_size);
    vp_sqr_f (delta_q, 1, delta_q, 1, in_size);


    for(i=0; i<in_size;i++)
        error_vector [i] = delta_i[i] + delta_q[i];

    number_of_chips = in_size;   //lenny code chips = insize - start index + 1,  but start index is set to 1.
    sum = 0.0;

    for(i=0; i<in_size; i++)
        sum += error_vector[i]/(float)number_of_chips;

    result.evm_rms_theoretical = sqrt ( 0.5 * sum);
    vp_sqrt_f (error_vector, 1, error_vector, 1, in_size);

    for(i=0; i<in_size; i++)
    {
        I_deci[i] = I_deci[i] - I_mag;
        Q_deci[i] = Q_deci[i] - Q_mag;
    }


    if( 0 == pn )
        for(i = 0; i < in_size; i++)
            result.evm_pk = 999.;
    else
    {
        for(i=0; i<in_size; i++)
            result.error_iq [i] =  0.5 * (I_deci[i] * I_deci[i] + Q_deci[i] * Q_deci[i]) ;

        vp_sqrt_f (result.error_iq, 1, result.error_iq, 1, in_size);

        xtrm_f(result.error_iq,in_size-1, min_max);
        result.evm_pk              = min_max [0];

    }

    result.error_iq_elems = in_size;

    return;
}




static void xtrm_f (float * sig, int size, float * res )
    {

    float   *vec=sig ;

    float max_val ;
    float min_val ;
    unsigned int max_index ;
    unsigned int min_index ;
    unsigned int n ;

/* Initialize the result to the first element.
 */
    max_val   = min_val   = *vec++ ;
    max_index = min_index = 0 ;

/* Check if each element is greater/less than the max/min.
 */
    for ( n = 1 ; n <= size ; n++, vec++ )
        {
        if ( *vec > max_val )
            {
            max_val   = *vec ;
            max_index = n ;
            }
        else if ( *vec < min_val )
            {
            min_val   = *vec ;
            min_index = n ;
            }
        }

    res[0]      = max_val ;
    res[1]      = max_index ;
    res[2]      = min_val ;
    res[3]      = min_index ;
}

static float avg_f (float * arr, int in_size )
    {

    float *vec=arr ;
    double sum ;
    float  n ;



    for ( sum = 0.0 , n = in_size ; n ; n-- )
        sum += (double)( *vec++ ) ;

    sum /= (double)in_size ;
    return((float) sum );
}



/*  The cartesian_to_polar function takes an even length array of cartesian
 *  co-ordinates of the form {real1, imaginary1, real2, imaginary2, ...} and
 *  converts it to an array of polar co-ordinates of the form {magnitude1,
 *  phase1, magnitude2, phase2, ...} The function outputs a phase of 0.0 if the
 *  magnitude is equal to 0.0 (i.e. real1=imaginary1=0.0). The function
 *  produces an error if an odd-lengthed array is entered. The type of <array
 *  expr> must be an array of floats and outputs an array of floats. This
 *  function operates on all four quadrants.
 */
static LWORD cartesian_to_polar_f (float * addr, int n_elem, float * ansptr)
    {
    float *temparr1;            /*Holds address of temporary value holder*/
    float modifier = RAD_TO_DEG;/*Holds radians to degrees conversion value*/

    unsigned int half_array_len;      /*Holds half of the length of the input array*/
    int i;                      /*Loop control counter*/

    LWORD sts = 0; //OK

    /*Error checking*/
    if(n_elem%2)
        {
#ifdef BOB           //this is top keep the same behavior as the old file
        sts = INTP_BAD_ARR_SIZE;
        return sts;
#else
        return 0;
#endif
        }

    half_array_len = n_elem/2;

    temparr1 = (float *)malloc(n_elem*sizeof(float)/2);

    for(i=0;i<half_array_len;i++)
        ansptr[2*i] = sqrt(pow(addr[2*i],2)+ pow(addr[2*i+1],2));

    for(i=0;i<half_array_len;i++)
    {
        if(addr[2*i] == 0.0 && addr[2*i+1] == 0.0)
            temparr1[i] = 0.0;
        else
            temparr1[i] = atan2(addr[2*i+1],addr[2*i]);
    }
    for(i=0;i<half_array_len;i++)
        ansptr[2*i+1]=temparr1[i] * modifier;

    free(temparr1);

    return 0;
}


static void vp_cos_f (float *v1,signed int li1,float *v2,signed int li2,signed int nel)
{
	signed int     i;		    /* loop counter */
	float    *lv1;	    /* local vector pointer */
	float    *lv2;	    /* local vector pointer */

    /*
     *  Copy pointers to local 'registers', and pointers on
     *  the stack to local values.
     */

    lv1 = v1;
    lv2 = v2;

    for (i = 0; i < nel; i++)	/* for as many as we have */
    {
	*lv2 = cos(*lv1);
	lv1 = &lv1[li1];		/* bump pointer by the increment */
        lv2 = &lv2[li2];		/* bump pointer by the increment */
    }
}

static void vp_sin_f (float *v1,signed int li1,float *v2,signed int li2,signed int nel)
{
	signed int     i;		    /* loop counter */
	float    *lv1;	    /* local vector pointer */
	float    *lv2;	    /* local vector pointer */

    /*
     *  Copy pointers to local 'registers', and pointers on
     *  the stack to local values.
     */

    lv1 = v1;
    lv2 = v2;

    for (i = 0; i < nel; i++)	/* for as many as we have */
    {
	*lv2 = sin(*lv1);
	lv1 = &lv1[li1];		/* bump pointer by the increment */
        lv2 = &lv2[li2];		/* bump pointer by the increment */
    }
}



static void vp_abs_f (float *v1,signed int li1,float *v2,signed int li2,signed int nel)
{
	signed int     i;		    /* loop counter */
	float    *lv1;	    /* local vector pointer */
	float    *lv2;	    /* local vector pointer */

    /*
     *  Copy pointers to local 'registers', and pointers on
     *  the stack to local values.
     */

    lv1 = v1;
    lv2 = v2;

    for (i = 0; i < nel; i++)	/* for as many as we have */
    {
	*lv2 = fabs(*lv1);
	lv1 = &lv1[li1];		/* bump pointer by the increment */
        lv2 = &lv2[li2];		/* bump pointer by the increment */
    }
}

static void vp_sqr_f (float *v1,signed int li1,float *v2,signed int li2,signed int nel)
{
	signed int     i;		    /* loop counter */
	float    *lv1;	    /* local vector pointer */
	float    *lv2;	    /* local vector pointer */

    /*
     *  Copy pointers to local 'registers', and pointers on
     *  the stack to local values.
     */

    lv1 = v1;
    lv2 = v2;

    for (i = 0; i < nel; i++)	/* for as many as we have */
    {
	*lv2 = *lv1 * *lv1;
	lv1 = &lv1[li1];		/* bump pointer by the increment */
        lv2 = &lv2[li2];		/* bump pointer by the increment */
    }
}

static void vp_sqrt_f (float *v1,signed int li1,float *v2,signed int li2,signed int nel)
{
	signed int     i;		    /* loop counter */
	float    *lv1;	    /* local vector pointer */
	float    *lv2;	    /* local vector pointer */

    /*
     *  Copy pointers to local 'registers', and pointers on
     *  the stack to local values.
     */

    lv1 = v1;
    lv2 = v2;

    for (i = 0; i < nel; i++)	/* for as many as we have */
    {
	*lv2 = sqrt(*lv1);
	lv1 = &lv1[li1];		/* bump pointer by the increment */
        lv2 = &lv2[li2];		/* bump pointer by the increment */
    }
}

static void vp_ramp_f (float start,float ramp,float *v1,signed int li1,signed int nel)
{
	signed int     i;		    /* loop counter */
	float    *lv1;	    /* local vector pointer */

	lv1 = v1;

	/*
	 *  Do the ramp in the host; bump pointers as we go.
	 */
	for (i = 0; i < nel; i++)	/* for as many as we have */
	    {
	    *lv1 = (float)i * ramp + start;
	    lv1 = &lv1[li1];		/* bump pointer by the increment */
	    }
}

static void Plot_constellation_new (float *i_array, float *q_array, int n_elems, float phase_plot[][2])
{
	int i;
	float     pk_waveform_i;
	float     pk_waveform_q;
	float     max_pk;

    pk_waveform_i = Find_waveform_peak (i_array,n_elems);
    pk_waveform_q = Find_waveform_peak (q_array,n_elems);

    if ((pk_waveform_i > 1.0) || (pk_waveform_q > 1.0))
    {
        // Normalize to maximum 
        if(pk_waveform_i>pk_waveform_q)
            max_pk=pk_waveform_i;
        else
            max_pk=pk_waveform_q;
        for(i=0; i<n_elems; i++)
	{
            i_array[i]/=max_pk;
            q_array[i]/=max_pk;
	}
    }

    for (i=0; i<n_elems; i++)
    {
        phase_plot[i][0] = i_array[i];  // real
        phase_plot[i][1] = q_array[i];  // imaginary
    }


}
static float Find_waveform_peak (float * in_ary, int n_elems)
{
    int      i;
    float    max_pk;
    float    max_v;
    float    min_v;

    max_v=in_ary[0];
    min_v=in_ary[0];
    for(i=0;i<n_elems; i++)
    {
        if(in_ary[i]>max_v)
            max_v=in_ary[i];
        else if (in_ary[i]<min_v)
            min_v=in_ary[i];
    }

    if (fabs(max_v) > fabs(min_v))
        max_pk = fabs(max_v);
    else
        max_pk = fabs(min_v);
    return (max_pk);
}


static void vp_pick_f (float *v1,signed int start1,signed int li1,float *v2,signed int start2,signed int li2,signed int nel)
{
	signed int     i;		    /* loop counter */
	float    *lv1;	    /* local vector pointer */
	float    *lv2;	    /* local vector pointer */

    /*
     *  Copy pointers to local 'registers', and pointers on
     *  the stack to local values.
     */

    lv1 = &v1[start1];
    lv2 = &v2[start2];

    for (i = 0; i < nel; i++)	/* for as many as we have */
    {
	*lv2 = *lv1;
	lv1 = &lv1[li1];		/* bump pointer by the increment */
        lv2 = &lv2[li2];		/* bump pointer by the increment */
    }
}


//New 80211b demodulation bif with frequency correction
// oversampling and data_rate - changed their plase was in original "data_rate, oversampling"
static signed int Demod80211b_f (float * carrier_sig,unsigned int sig_len, float * filter_taps,unsigned int fil_len,
                           int oversampling,
                           int data_rate,
                           OFDM_evm_results& result, LWORD *status, bool freq_correction)
{
    float    var_cart       [2];
    float    var_pol        [2];
    int      index, i;
    unsigned int      used_sz, timing_sz,symbols;		//james changed to unsigned int
    unsigned int      scale_bin = 1/*,carrier_bin*/;
    //unsigned int		mag_size;
    unsigned int		j;
    unsigned int		fbin;
    float    carrier_phase;
    float    symbol_phase, symbol_phase_ref;
    float    carrier_offset_phase;
    float    scale, peak_value, offset, gain, avg;
    //float    sample_rate;
    signed int 	  f_bin;
    //double	  dsp_freq;
    float	  msr_freq;
    float	  sum_squares;
    float 	  deltas[4];
    //float    fft_resolution;
    float work_var1, work_var2;

    static float    *product=NULL;
    static float    *fourth_power=NULL;
    static float    *temp_prod_arry=NULL;
    static float    *temp_arry_big=NULL;
    static float    *cos_ary=NULL;
    static float    *sin_ary=NULL;
    static float    *I_bb=NULL;
    static float    *Q_bb=NULL;
    static float    *bb_phase=NULL;
    static float    *ramp_ary=NULL;
    static float    *symbol_timing=NULL;
    static float    *I_deci=NULL;
    static float    *Q_deci=NULL;
    static float    *I_out=NULL;
    static float    *Q_out=NULL;
    static float    *rc=NULL;
    static float    *cmplx_filter=NULL;
    static float    *cmplx_out=NULL;
    static float    *complex_carrier=NULL;
    static float    *complex_product=NULL;
    static float    *temp_cmplx_prod=NULL;
    static float    *temp_cmplx  =NULL;
    static float    *temp_filter  =NULL;
    static float 	 *product_wind = NULL;
    static float    *window_ary = NULL;
    static float    *mag_product = NULL;

    static boolean  done_once=0;
    unsigned int mem_size;

    //record error
    LWORD err = 0;

    mem_size=sig_len*sizeof(float);

    int remainder = sig_len % 4;
    int big_sz;
    if(remainder != 0 )
        used_sz = sig_len;
    else
        used_sz = sig_len /4;

    big_sz = 4 * used_sz;

    int c_size = 2 * sig_len;


    //allocate memory and initialize arrays
    cos_ary         = new float[mem_size]; memset(cos_ary, 0, mem_size * sizeof(cos_ary[0]));
    sin_ary         = new float[mem_size]; memset(sin_ary, 0, mem_size * sizeof(sin_ary[0]));
    I_bb            = new float[mem_size]; memset(I_bb, 0, mem_size * sizeof(I_bb[0]));
    Q_bb            = new float[mem_size]; memset(Q_bb, 0, mem_size * sizeof(Q_bb[0]));
    Q_out           = new float[mem_size]; memset(Q_out, 0, mem_size * sizeof(Q_out[0]));
    I_out           = new float[mem_size]; memset(I_out, 0, mem_size * sizeof(I_out[0]));
    bb_phase        = new float[mem_size]; memset(bb_phase, 0, mem_size * sizeof(bb_phase[0]));
    ramp_ary        = new float[mem_size]; memset(ramp_ary, 0, mem_size * sizeof(ramp_ary[0]));
    symbol_timing   = new float[mem_size]; memset(symbol_timing, 0, mem_size * sizeof(symbol_timing[0]));

    fourth_power    = new float[big_sz];   memset(fourth_power, 0, big_sz * sizeof(fourth_power[0]));
    temp_arry_big   = new float[big_sz];   memset(temp_arry_big, 0, big_sz * sizeof(temp_arry_big[0]));
    temp_prod_arry  = new float[big_sz];   memset(temp_prod_arry, 0, big_sz * sizeof(temp_prod_arry[0]));
    product         = new float[big_sz];   memset(product, 0, big_sz * sizeof(product[0]));

    I_deci          = new float[mem_size/oversampling];   memset(I_deci, 0, (mem_size/oversampling) * sizeof(I_deci[0]));
    Q_deci          = new float[mem_size/oversampling];   memset(Q_deci, 0, (mem_size/oversampling) * sizeof(Q_deci[0]));

    rc              = new float[c_size];   memset(rc, 0, c_size * sizeof(rc[0]));
    cmplx_filter    = new float[c_size];   memset(cmplx_filter, 0, c_size * sizeof(cmplx_filter[0]));
    temp_filter     = new float[c_size];   memset(temp_filter, 0, c_size * sizeof(temp_filter[0]));
    temp_cmplx      = new float[c_size];   memset(temp_cmplx, 0, c_size * sizeof(temp_cmplx[0]));
    cmplx_out       = new float[c_size];   memset(cmplx_out, 0, c_size * sizeof(cmplx_out[0]));
    complex_carrier = new float[c_size];   memset(complex_carrier, 0, c_size * sizeof(complex_carrier[0]));
    complex_product = new float[c_size];   memset(complex_product, 0, c_size * sizeof(complex_product[0]));
    temp_cmplx_prod = new float[c_size];   memset(temp_cmplx_prod, 0, c_size * sizeof(temp_cmplx_prod[0]));

    //Stuff added for frequency correction
    product_wind    = new float[big_sz];   memset(product_wind , 0, big_sz * sizeof(product_wind [0]));
    window_ary      = new float[big_sz];   memset(window_ary   , 0, big_sz * sizeof(window_ary [0]));
    mag_product     = new float[big_sz];   memset(mag_product  , 0, big_sz * sizeof(mag_product [0]));



    avg=0.0;
    for(i=0; i<sig_len; i++)
    {
        avg+=carrier_sig[i];
    }
    avg/=sig_len;
    //remove dc
    for(i=0; i<sig_len; i++)
        carrier_sig[i]=carrier_sig[i]-avg;

    scale       = float_rms(carrier_sig,sig_len);
    peak_value  = scale * (float)sqrt((DOUBLE)2.0);

    //Frequency correction starts here
	if (freq_correction==true)
	{

 		//Interpolate to make frequency space
    	if ((err = spFFTW::RealFFT.forwardFFT( used_sz,  (spFFTW::fftw_real*) carrier_sig, temp_arry_big )) != 0)
        { if (status) *status = err; return (1); }

    	temp_arry_big [0] = 0.0;
    	temp_arry_big [1] = 0.0;

    	if ((err = spFFTW::RealFFT.inverseFFT( big_sz,  (spFFTW::fftw_real*) temp_arry_big, fourth_power )) != 0)
        { if (status) *status = err; return (1); }

     	if (data_rate == (float)OFDM_1MBPS)
     	{
         	for(i=0; i<big_sz; i++)
             	temp_prod_arry[i] = fourth_power[i]*fourth_power[i];
         	scale_bin = 2;
     	}
     	else
     	{
         	for(i=0; i<big_sz; i++)
             	temp_prod_arry[i]  = fourth_power[i]*fourth_power[i]*fourth_power[i]*fourth_power[i];
         	scale_bin = 4;
     	}

		index = ((used_sz/4)*scale_bin)+1;
	 	//sample_rate = 11 MHz  * float(oversampling);
	 	//mag_size = big_sz/2;

		//Create rosenfeld window
		sum_squares = 0.0;
		for(i=0;i<big_sz;i++)
		{
  			window_ary[i]= (-1.0*cos(2.0*PI*(float)(i)/(float)(big_sz)))+(0.238)*(cos(4.0*(float)(PI)*(float)(i)/(float)(big_sz)));
			window_ary[i] = (window_ary[i] + 0.762);
			sum_squares += (window_ary[i] * window_ary[i]);
		}


		for(i=0;i<big_sz;i++)
		{
			product_wind[i] = temp_prod_arry[i]*window_ary[i]*sqrt((float)big_sz/sum_squares);
		}


		if ((err = spFFTW::RealFFT.forwardFFT( big_sz, (spFFTW::fftw_real*)  product_wind,  product )) != 0)
        { if (status) *status = err; return (1); }

		j=0;
		for(i=0;i<big_sz;i+=2,j++)
			mag_product[j] =  sqrt(product[i]*product[i]  + product[i+1]*product[i+1]);

	 	xtreme_range(mag_product, deltas, index - (750*scale_bin)/4, index + (750*scale_bin)/4);
	 	fbin = ((unsigned int)deltas[1])+index-(750*scale_bin)/4;

		work_var1 = mag_product[fbin+1] - mag_product[fbin-1];
		work_var2 = 0.475*(mag_product[fbin+2] - mag_product[fbin-2]);
		msr_freq  = (float)(fbin)+(work_var1-work_var2)*1.22453/mag_product[fbin];
		msr_freq  = msr_freq * (float)(4/scale_bin);

		//This stuff is just for debug...remove me later
 		//fft_resolution = (sample_rate/(float)big_sz);
		//dsp_freq = (double)(msr_freq*fft_resolution);

		//fprintf(stderr, "dsp_freq error %f\n",22 MHz - dsp_freq);
		result.frequency_measured = msr_freq;		//Interpolated frequency bin

	}else
	{
		//dsp_freq = (double)sample_rate/4.0;
		index = 2*((sig_len/4)*scale_bin)+1;
		msr_freq = (float)(sig_len/4);
		result.frequency_measured = msr_freq;
	}


    //********************************
    //Downconvert to baseband
    //********************************
    offset = 0.0;
    //carrier_bin = sig_len/4;
    gain = 2.0*PI*(float)(msr_freq/(float)sig_len);
    vp_ramp_f(offset, gain, ramp_ary, 1, sig_len);
    carrier_phase = 45.0;
    carrier_offset_phase = 45.0;

    offset = DEG_TO_RAD*(-carrier_phase +carrier_offset_phase );

    for(i=0; i<sig_len; i++)
    {
        bb_phase[i] = ramp_ary[i] + offset;
    }
    vp_cos_f (bb_phase, 1, cos_ary, 1, sig_len);
    vp_sin_f (bb_phase, 1, sin_ary, 1, sig_len);

    if(peak_value > 0.000)
    {
        for(i=0; i<sig_len; i++)
        {
            cos_ary[i]=  2.0*cos_ary[i]/ (peak_value + 1e-14);
            sin_ary[i]= -2.0*sin_ary[i]/ (peak_value + 1e-14) ;
        }
    }


    const signed int   zero = 0;
    const signed int    one  = 1;
    const signed int    two  = 2;
    const signed int    lc_sig_len  = sig_len;

    vp_pick_f (carrier_sig, 0, 1, rc             , 0, 2, sig_len);
    vp_pick_f (cos_ary    , 0, 1, complex_carrier, 0, 2, sig_len);
    vp_pick_f (sin_ary    , 0, 1, complex_carrier, 1, 2, sig_len);

    cmulf (rc, 2, complex_carrier, 2, temp_cmplx_prod, 2, lc_sig_len );

    err = spFFTW::CmplxFFT.forwardFFT( sig_len , (spFFTW::fftw_complex*)temp_cmplx_prod, (spFFTW::fftw_complex*)complex_product );
    if (err != 0)  { if (status) *status = err; return (1); }

    signed int idx_cmplx = c_size /4;

    for(i = idx_cmplx; i < (c_size - idx_cmplx); i ++)
    {
        complex_product[i] = 0.0;
    }

    const LCOUNT    lc_fil_len  = fil_len;
    vp_pick_f(filter_taps,  zero,  one, temp_cmplx ,  zero,  two,  lc_fil_len);



    err = spFFTW::CmplxFFT.forwardFFT( sig_len, (spFFTW::fftw_complex*)temp_cmplx,  (spFFTW::fftw_complex*)cmplx_filter );
    if (err != 0)     { if (status) *status = err; return (1); }

    for(i = 0; i < c_size; i ++)
    {
        cmplx_filter[i] = (float)(sig_len/1) * cmplx_filter[i];
    }

    const LCOUNT lcount_sig_len = sig_len ; //2;

    temp_filter[0]  = 0.0;
    temp_filter[1]  = 0.0;
    cmplx_filter[0] = 0.0;
    cmplx_filter[1] = 0.0;

    cmulf ( complex_product,  2,   cmplx_filter,  2,   temp_filter, 2,  lcount_sig_len );
    temp_filter [0] = complex_product[0] ;
    temp_filter [1] = complex_product[1] ;

    err = spFFTW::CmplxFFT.inverseFFT( c_size/2, (spFFTW::fftw_complex*)temp_filter, (spFFTW::fftw_complex*)cmplx_out );
    if (err != 0)     { if (status) *status = err; return (1); }

    vp_pick_f(cmplx_out , zero, two, I_bb, zero , one, lc_sig_len);
    vp_pick_f(cmplx_out , one,  two, Q_bb, zero , one, lc_sig_len);

    remainder = sig_len % 8;
    if(remainder != 0 )
        timing_sz = sig_len;
    else
        timing_sz = sig_len /8;

    if(timing_sz > sig_len)
        timing_sz = sig_len;

    for(i=0; i<timing_sz; i++)
        symbol_timing[i] = (I_bb[i]*I_bb[i] + Q_bb[i]*Q_bb[i]);

    memset(product, 0, big_sz * sizeof(product[0]));
    if ((err = spFFTW::RealFFT.forwardFFT( timing_sz, (spFFTW::fftw_real*)  symbol_timing, product )) != 0)
    { if (status) *status = err; return (1); }

    index= 2 * timing_sz/oversampling;
    var_cart[0]= product [index];
    var_cart[1]= product [index+1];

    if ((err = cartesian_to_polar_f (var_cart,2, var_pol)) != 0)
    { if (status) *status = err; return (1); }

    symbol_phase   = var_pol[1];

    symbol_phase_ref = (360. - symbol_phase)/360.0*(float)oversampling;
    float index_fl = 0;

    if(symbol_phase_ref < 0. )
        index_fl = symbol_phase_ref + (float) (round(fabs(symbol_phase_ref / oversampling))) * oversampling;
    else
        index_fl = symbol_phase_ref - (float) (round(fabs(symbol_phase_ref / oversampling))) * oversampling;

    if ((err = spFFTW::RealFFT.forwardFFT( sig_len, (spFFTW::fftw_real*)  I_bb , I_bb )) != 0)
    { if (status) *status = err; return (1); }

    if ((err = spFFTW::RealFFT.forwardFFT( sig_len, (spFFTW::fftw_real*)  Q_bb , Q_bb )) != 0)
    { if (status) *status = err; return (1); }

    offset =  2.0*PI*index_fl*1.0/float(sig_len);
    gain   = offset;

    memset(ramp_ary, 0, sig_len * sizeof(ramp_ary[0]));

    vp_ramp_f(offset, gain, ramp_ary, 1, sig_len/2);


    memset(cos_ary, 0, sig_len * sizeof(cos_ary[0]));
    memset(sin_ary, 0, sig_len * sizeof(sin_ary[0]));


    vp_cos_f (ramp_ary ,1, &cos_ary[2], 2 ,sig_len/2 - 1);
    vp_sin_f (ramp_ary ,1, &cos_ary[3], 2 ,sig_len/2 - 1);

    LCOUNT lcount_sig_len_div_2 = sig_len/2-1;

    cmulf ( I_bb,  2,  cos_ary,  2,   sin_ary,  2, lcount_sig_len_div_2);
    sin_ary[0] = I_bb[0];
    sin_ary[1] = 0.0;

    if ((err = spFFTW::RealFFT.inverseFFT( sig_len, sin_ary , I_bb )) != 0)
    { if (status) *status = err; return (1); }


    cmulf (Q_bb, 2,  cos_ary, 2,  sin_ary,2, lcount_sig_len_div_2 );
    sin_ary[0] = Q_bb[0];
    sin_ary[1] = 0.0;

    if ((err = spFFTW::RealFFT.inverseFFT( sig_len, sin_ary , Q_bb )) != 0)
    { if (status) *status = err; return (1); }

    memset(sin_ary, 0, sig_len * sizeof(sin_ary[0]));

    index = 0;
    symbols = sig_len/oversampling;

    const LCOUNT  lc_index         = index;
    const LCOUNT  lc_oversampling  = oversampling;
    const LCOUNT  lc_symbols       = symbols;


    vp_pick_f(I_bb , lc_index, lc_oversampling, I_deci, zero , one, lc_symbols);
    vp_pick_f(Q_bb , lc_index, lc_oversampling, Q_deci, zero , one, lc_symbols);

    //Carrier Phase derotation-- Mar24
	vp_pick_f(I_deci, 0, 1, temp_cmplx, 0, 2, symbols);
	vp_pick_f(Q_deci, 0, 1, temp_cmplx, 1, 2, symbols);


	cmulf (temp_cmplx, 2, temp_cmplx, 2, temp_cmplx_prod, 2, symbols );

	if (data_rate == OFDM_1MBPS )	//just square for bpsk case
	{
		vp_pick_f(temp_cmplx_prod, 0, 2, I_out, 0, 1, symbols);
		vp_pick_f(temp_cmplx_prod, 1, 2, Q_out, 0, 1, symbols);
		scale_bin = 2;
	}else							//fourth power for QPSK case
	{
		cmulf (temp_cmplx_prod, 2, temp_cmplx_prod, 2, temp_arry_big, 2, symbols);
		vp_pick_f(temp_arry_big, 0, 2, I_out, 0, 1, symbols);
		vp_pick_f(temp_arry_big, 1, 2, Q_out, 0, 1, symbols);
		scale_bin = 4;
	}

	atan2f (I_out, 1, Q_out,1,bb_phase,1, symbols);

    for(i=0;i<symbols;i++)
		bb_phase[i] = RAD_TO_DEG * bb_phase[i];
	for(i=1;i<symbols;i++)
	{
		work_var1 = bb_phase[i] - bb_phase[i-1];
		if (fabs(work_var1) > 180.0)
		{
			if (bb_phase[i] < 0.0)
			{
				bb_phase[i] = bb_phase[i] + 360.0;
			}else
			{
				bb_phase[i] = bb_phase[i] - 360.0;
			}
		}
	}


	carrier_phase = 0.0;
	for(i=0;i<symbols;i++)
	{
		bb_phase[i] /=4.0;
		carrier_phase+=bb_phase[i];
	}
	carrier_phase/=(float)symbols;
	carrier_phase = DEG_TO_RAD * ( -1.0*carrier_phase - 45.0 );

	//Derotate
	for(i=0;i<symbols;i++)
	{
		I_out[i] = I_deci[i]*cos(carrier_phase) - Q_deci[i]*sin(carrier_phase);
		Q_out[i] = I_deci[i]*sin(carrier_phase) + Q_deci[i]*cos(carrier_phase);
		I_deci[i] = I_out[i];
		Q_deci[i] = Q_out[i];
	}

	//This is just debug stuff
	//vp_pick_f(I_deci, 0, 1, temp_cmplx, 0, 2, symbols);
	//vp_pick_f(Q_deci, 0, 1, temp_cmplx, 1, 2, symbols);
	//memcpy(debug_array, temp_cmplx, symbols*2*sizeof(float));
	//

    //	fprintf(stderr, "Number of Symbols = %lu\n", symbols);

	if(symbols>MAX_SYMBOLS)		//prevent running off of arrays in the evm calc routine (uses fixed size arrays)
		symbols = MAX_SYMBOLS;

    OFDM_evm_802_11b_calc_new (&I_deci[21], &Q_deci[21], (symbols - 22 - 1) , (float)(fabs(45.0-fabs((double)carrier_offset_phase))), result, true);

    delete [] product;
    delete [] temp_arry_big;
    delete [] cos_ary;
    delete [] sin_ary;
    delete [] I_bb;
    delete [] Q_bb;
    delete [] bb_phase;
    delete [] ramp_ary;
    delete [] symbol_timing;
    delete [] I_deci;
    delete [] Q_deci;
    delete [] I_out;
    delete [] Q_out;
    delete [] rc;
    delete [] cmplx_filter;
    delete [] complex_carrier;
    delete [] complex_product;
    delete [] temp_prod_arry;
    delete [] fourth_power;
    delete [] cmplx_out;
    delete [] temp_cmplx;
    delete [] temp_cmplx_prod;
    delete [] mag_product;
    delete [] product_wind;
    delete [] window_ary;
    delete [] temp_filter; // SPR_162103

    return(0);
}



const char sig_arr_file[] = "/vobs/bifs/evm/unit_test/demodultestdata/sig_array.bin";
const char filter_arr_file[] = "/vobs/bifs/evm/unit_test/demodultestdata/filter_bin.bin";
const char cons_arr_file[] = "/vobs/bifs/evm/unit_test/demodultestdata/cons.bin";
const char evm_arr_file[] = "/vobs/bifs/evm/unit_test/demodultestdata/evm_ary.bin";


const int oversample = 88;
const int data_rate = 1;

// reverse bytes in float data for its correct using
// four bytes of float (0 1 2 3) reversed to sequance (3 2 0 1)
void floatreverse(char *fb)
{
    if(!fb) return;

    char tmp1 = *fb;
    *fb = *(fb+3);
    *(fb+3) = tmp1;
    tmp1 = *(fb+1);
    *(fb+1) = *(fb+2);
    *(fb+2) = tmp1;
}


// Reading binary files to C++ arrays
static bool readingBinDataFiles()
{
	FILE *fp = fopen(sig_arr_file,"rb");
	if (fp ==NULL)
	{
	    cout << "Error Reading " << sig_arr_file  << endl;
		return false;
	}
	fread(sig_arr, sizeof(float),ARR_SIZE,fp);
	fclose(fp);
    for( int i=0; i<ARR_SIZE; i++ )
        floatreverse( (char*)&sig_arr[i] );

	fp = fopen(filter_arr_file,"rb");
    if (fp == NULL)
    {
		cout << "Error Reading " << filter_arr_file  << endl;
		return false;
    }
    fread(filter_arr, sizeof(float),FILTER_ARR_SIZE,fp);
	fclose(fp);
    for( int i=0; i<FILTER_ARR_SIZE; i++ )
        floatreverse( (char*)&filter_arr[i] );

	fp = fopen(cons_arr_file,"rb");
    if (fp == NULL)
    {
		cout << "Error Reading " << cons_arr_file  << endl;
		return false;
    }
    fread(cons_arr[0], sizeof(float),ARR_SIZE*2,fp);
	fclose(fp);
    for( int i=0; i<ARR_SIZE; i++ )
    {
        floatreverse( (char*)&cons_arr[i][0] );
        floatreverse( (char*)&cons_arr[i][1] );
    }

	fp = fopen(evm_arr_file,"rb");
    if (fp == NULL)
    {
		cout << "Error Reading " << evm_arr_file  << endl;
		return false;
    }
    fread(evm_arr, sizeof(float),EVM_ERR_ARR_SIZE,fp);
	fclose(fp);
    for( int i=0; i<EVM_ERR_ARR_SIZE; i++ )
        floatreverse( (char*)&evm_arr[i] );
    return true;
}



TEST(  Demodulation_S_with_FreqCorr  )
{
    FloatS1D SigArray (ARR_SIZE);
    FloatS1D FilterArray (FILTER_ARR_SIZE);
    UnsignedS OverSample;
    DataRateS DataRate;
    FloatS1D ConArray(ARR_SIZE*2,0);
    FloatS1D EvmArray(EVM_ERR_ARR_SIZE,0);

    // Reading binary files to C++ arrays
    if (!readingBinDataFiles())
    {
  	    CHECK(false);
    	return;
    }
    // initiatiating Stuctured Variables data arrays
    for( int i=0; i<ARR_SIZE; i++ )
        SigArray[i] = sig_arr[i];
    for( int i=0; i<FILTER_ARR_SIZE; i++ )
        FilterArray[i] =  filter_arr[i];

    // clear memory
    float * ptr = result.constal[0];
    for( float * ptr_end = ptr + ARR_SIZE*2; ptr != ptr_end; )
    	*ptr++ = 0 ;
    LWORD status = 0;

    // calling new Cadence original function with freq correction
    bool freq_corr = true;
    int error = Demod80211b_f(sig_arr,ARR_SIZE,filter_arr,FILTER_ARR_SIZE, oversample, data_rate, result, &status, freq_corr);
    if (error)
    {
        cout << "--------------\nError in new Cadence original function with freq correction.\n"
            "ErrorCode: " << error << " Status: "<<  status << endl;
        CHECK(false);
        return;
    }

    // checking resultss with work  of Cadence original function with freq corr

    OverSample = oversample;
    DataRate = OFDM_1MBPS;
    BoolS FreqCorrOn(true);
    FloatS1D Results;
    //
    Results = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    //
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,CONST_ARR_IN_FUNC_SIZE,0.02);
     // check if constellation array is too small
    int small_const_arr_size = ARR_SIZE/OverSample;
    ConArray.Resize(small_const_arr_size);
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,small_const_arr_size,0.02);
    // Restore size of ConArray
    ConArray.Resize(ARR_SIZE*2);
    //
    Results = EVM.Demodulation80211bEvm(SigArray,FilterArray,OverSample,DataRate,EvmArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.error_iq,EvmArray,EVM_ERR_ARR_SIZE,1e-2);
    //
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,CONST_ARR_IN_FUNC_SIZE,0.02);
    CHECK_ARRAY_CLOSE(result.error_iq,EvmArray,EVM_ERR_ARR_SIZE,1e-2);
    // check if constellation array is too small
    ConArray.Resize(small_const_arr_size);
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,small_const_arr_size,0.02);
    // Restore size of ConArray
    ConArray.Resize(ARR_SIZE*2);

    // checking call with wrong paramenters
    SigArray.Resize (FILTER_ARR_SIZE - 1);
    // 1 Filter array shouldn't be longer than siganl array
    Results = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bEvm(SigArray,FilterArray,OverSample,DataRate,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    // 2 Filter array must be odd in length
    SigArray.Resize (FILTER_ARR_SIZE);
    FilterArray.Resize (FILTER_ARR_SIZE-1); // make even length
    Results = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bEvm(SigArray,FilterArray,OverSample,DataRate,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    FilterArray.Resize (FILTER_ARR_SIZE); //restore a size
    // 3 sigArrSize/OverSample should be less than max symbols
    SigArray.Resize ((MAX_SYMBOLS+1)*OverSample);
    Results = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bEvm(SigArray,FilterArray,OverSample,DataRate,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[0],1e-2);

}

// multi site version with frequency corrrection
TEST(  Demodulation_M_with_FreqCorr  )
{
    FloatM1D SigArray (ARR_SIZE);
    FloatM1D FilterArray (FILTER_ARR_SIZE);
    UnsignedM OverSample;
    DataRateS DataRate;
    FloatM1D ConArray(ARR_SIZE*2,0);
    FloatM1D EvmArray(EVM_ERR_ARR_SIZE,0);

    // Reading binary files to C++ arrays
    if (!readingBinDataFiles())
    {
  	    CHECK(false);
    	return;
    }
    // initiatiating Stuctured Variables data arrays
    for( int i=0; i<ARR_SIZE; i++ )
        for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
            SigArray[*si][i] = sig_arr[i];

    for( int i=0; i<FILTER_ARR_SIZE; i++ )
        for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
            FilterArray[*si][i] = filter_arr[i];

    // clear memory
    float * ptr = result.constal[0];
    for( float * ptr_end = ptr + ARR_SIZE*2; ptr != ptr_end; )
    	*ptr++ = 0 ;
    LWORD status = 0;

    // calling new Cadence original function with freq correction
    bool freq_corr = true;
    int error = Demod80211b_f(sig_arr,ARR_SIZE,filter_arr,FILTER_ARR_SIZE, oversample, data_rate, result, &status, freq_corr);
    if (error)
    {
        cout << "--------------\nError in new Cadence original function with freq correction.\n"
            "ErrorCode: " << error << " Status: "<<  status << endl;
        CHECK(false);
        return;
    }

    // checking resultss with work  of Cadence original function with freq corr

    OverSample = oversample;
    DataRate = OFDM_1MBPS;
    BoolM FreqCorrOn(true);
    FloatM1D Results;
    //
    Results = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    //
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,CONST_ARR_IN_FUNC_SIZE,0.02);
    // check if constellation array is too small
    int small_const_arr_size = ARR_SIZE/OverSample[SITE_1];
    ConArray.Resize(small_const_arr_size);
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,small_const_arr_size,0.02);
    // Restore size of ConArray
    ConArray.Resize(ARR_SIZE*2);
    //
    Results = EVM.Demodulation80211bEvm(SigArray,FilterArray,OverSample,DataRate,EvmArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.error_iq,EvmArray,EVM_ERR_ARR_SIZE,1e-2);
    //
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,CONST_ARR_IN_FUNC_SIZE,0.02);
    CHECK_ARRAY_CLOSE(result.error_iq,EvmArray,EVM_ERR_ARR_SIZE,1e-2);
    // check if constellation array is too small
    ConArray.Resize(small_const_arr_size);
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(result.evm_rms_theoretical,Results[0],1e-2);
    CHECK_CLOSE(result.evm_pk,Results[1],1e-2);
    CHECK_CLOSE(result.frequency_measured,Results[2],1e-2);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,small_const_arr_size,0.02);
    // Restore size of ConArray
    ConArray.Resize(ARR_SIZE*2);

    // checking call with wrong paramenters
    SigArray.Resize (FILTER_ARR_SIZE - 1);
    // 1 Filter array shouldn't be longer than siganl array
    Results = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bEvm(SigArray,FilterArray,OverSample,DataRate,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    // 2 Filter array must be odd in length
    SigArray.Resize (FILTER_ARR_SIZE);
    FilterArray.Resize (FILTER_ARR_SIZE-1); // make even length
    Results = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bEvm(SigArray,FilterArray,OverSample,DataRate,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    FilterArray.Resize (FILTER_ARR_SIZE); //restore a size
    // 3 sigArrSize/OverSample should be less than max symbols
    int size = MAX_SYMBOLS*OverSample[SITE_1];
    OverSample[SITE_2] = OverSample[SITE_1] - 1; //to get error for SITE_2
    SigArray.Resize (size);
    Results = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bCon(SigArray,FilterArray,OverSample,DataRate,ConArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bEvm(SigArray,FilterArray,OverSample,DataRate,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);
    Results = EVM.Demodulation80211bConEvm(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmArray,FreqCorrOn);
    CHECK_CLOSE(0.0,Results[SITE_1][0],1e-2);

}


TEST(  Demodulation_S)
{
    FloatS1D SigArray (ARR_SIZE);
    FloatS1D FilterArray (FILTER_ARR_SIZE);
    UnsignedS OverSample;
    DataRateS DataRate;
    FloatS EvmRms;
    FloatS EvmPk;
    FloatS1D ConArray(ARR_SIZE*2,0);
    FloatS1D EvmArray(EVM_ERR_ARR_SIZE,0);

    // Reading binary files to C++ arrays
    if (!readingBinDataFiles())
    {
  	    CHECK(false);
    	return;
    }
    // initiatiating Stuctured Variables data arrays
    for( int i=0; i<ARR_SIZE; i++ )
        SigArray[i] = sig_arr[i];

    for( int i=0; i<FILTER_ARR_SIZE; i++ )
        FilterArray[i] = filter_arr[i];

    OFDM_evm_results result;
    // clear memory
    float * ptr = result.constal[0];
    for( float * ptr_end = ptr + ARR_SIZE*2; ptr != ptr_end; )
    	*ptr++ = 0 ;
    LWORD status = 0;

    // calling Cadence original function
    int error = DQPSK_agere(sig_arr,ARR_SIZE,filter_arr,FILTER_ARR_SIZE, data_rate, oversample, result, &status, false);
    if (error)
    {
        cout << "--------------\nError in executing Cadence original function.\n"
            "ErrorCode: " << error << " Status: "<<  status << endl;
        CHECK(false);
        return;
    }

    // checking work of Cadence original function
    CHECK_ARRAY_CLOSE(cons_arr[0],result.constal[0],CONST_ARR_IN_FUNC_SIZE,1e-5);
    CHECK_ARRAY_CLOSE(evm_arr,result.error_iq,EVM_ERR_ARR_SIZE,1e-6);

    OverSample = oversample;
    DataRate = OFDM_1MBPS;
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate);
    CHECK_CLOSE(result.evm_pk,EvmPk,1e-5);
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,ConArray);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,CONST_ARR_IN_FUNC_SIZE,1e-2);
    CHECK_CLOSE(result.evm_pk,EvmPk,1e-5);
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,EvmRms);
    CHECK_CLOSE(result.evm_rms_theoretical,EvmRms,1e-3);
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,EvmRms,EvmArray);
    CHECK_CLOSE(result.evm_pk,EvmPk,1e-5);
    CHECK_CLOSE(result.evm_rms_theoretical,EvmRms,1e-3);
    CHECK_ARRAY_CLOSE(result.error_iq,EvmArray,EVM_ERR_ARR_SIZE,1e-2);
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmRms,EvmArray);
    CHECK_CLOSE(result.evm_pk,EvmPk,1e-5);
    CHECK_CLOSE(result.evm_rms_theoretical,EvmRms,1e-3);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,CONST_ARR_IN_FUNC_SIZE,1e-2);
    CHECK_ARRAY_CLOSE(result.error_iq,EvmArray,EVM_ERR_ARR_SIZE,1e-2);

}


TEST(  Demodulation_M )
{
    FloatM1D SigArray (ARR_SIZE);
    FloatM1D FilterArray (FILTER_ARR_SIZE);
    UnsignedM OverSample;
    DataRateS DataRate;
    FloatM EvmRms;
    FloatM EvmPk;
    FloatM1D ConArray(ARR_SIZE*2,0);
    FloatM1D EvmArray(EVM_ERR_ARR_SIZE,0);

    // Reading binary files to C++ arrays
    if (!readingBinDataFiles())
    {
  	    CHECK(false);
    	return;
    }
    // initiatiating Stuctured Variables data arrays
    for( int i=0; i<ARR_SIZE; i++ )
        for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
        	SigArray[*si][i] = sig_arr[i];

    for( int i=0; i<FILTER_ARR_SIZE; i++ )
        for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
            FilterArray[*si][i] = filter_arr[i];

    OFDM_evm_results result;
    // clear memory
    float * ptr = result.constal[0];
    for( float * ptr_end = ptr + ARR_SIZE*2; ptr != ptr_end; )
    	*ptr++ = 0 ;

    LWORD status = 0;
    // calling Cadence original function
    int error = DQPSK_agere(sig_arr,ARR_SIZE,filter_arr,FILTER_ARR_SIZE, data_rate, oversample, result, &status, false);
    if (error)
    {
 	   cout << "--------------\nError in executing Cadence original function.\n"
 			   "ErrorCode: " << error << " Status: "<<  status << endl;
  	   CHECK(false);
 	   return;
    }


    // checking work of Cadence original function
    CHECK_ARRAY_CLOSE(cons_arr[0],result.constal[0],CONST_ARR_IN_FUNC_SIZE,1e-5);
    CHECK_ARRAY_CLOSE(evm_arr,result.error_iq,EVM_ERR_ARR_SIZE,1e-6);

    OverSample = oversample;
    DataRate = OFDM_1MBPS;

    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate);
    CHECK_CLOSE(result.evm_pk,EvmPk,1e-5);
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,ConArray);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,CONST_ARR_IN_FUNC_SIZE, 1e-2);
    CHECK_CLOSE(result.evm_pk,EvmPk,1e-5);
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,EvmRms);
    CHECK_CLOSE(result.evm_rms_theoretical,EvmRms,1e-3);
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,EvmRms,EvmArray);
    CHECK_CLOSE(result.evm_pk,EvmPk,1e-5);
    CHECK_CLOSE(result.evm_rms_theoretical,EvmRms,1e-3);
    CHECK_ARRAY_CLOSE(result.error_iq,EvmArray,EVM_ERR_ARR_SIZE,1e-2);
    //
    EvmPk = EVM.Demodulation80211b(SigArray,FilterArray,OverSample,DataRate,ConArray,EvmRms,EvmArray);
    CHECK_CLOSE(result.evm_pk,EvmPk,1e-5);
    CHECK_CLOSE(result.evm_rms_theoretical,EvmRms,1e-3);
    CHECK_ARRAY_CLOSE(result.constal[0],ConArray,CONST_ARR_IN_FUNC_SIZE, 1e-2);
    CHECK_ARRAY_CLOSE(result.error_iq,EvmArray,EVM_ERR_ARR_SIZE,1e-2);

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
