#include "Evm.h"

#include "../../math/internal/Math.h"
#include <complex>
#include "cosmos/math/Math.h"
#include "../../vp/internal/Vp.h"

#define    OFDM_1MBPS    1
#define    loc_szz      MAX_SYMBOLS 
#define    RAD_TO_DEG    ( 180.0 / M_PI ) 
#define    DEG_TO_RAD    ( M_PI / 180.0 )
#define    MHz *1e6




//put those element into a struct so they can be returned by one call
//this is a big structur so we will pass by reference instead of value
struct OFDM_evm_results
{
    double evm_rms_theoretical;
    double evm_pk;
    double constal[loc_szz][2];
    int    constal_elems;
    double error_iq  [loc_szz];
    int    error_iq_elems;
    double  frequency_measured; //Interpolated frequency bin
};


inline static void memset0(double *ptr, unsigned int size )
{
	for (double* ptr_end = ptr + size; ptr != ptr_end;)
		*ptr++ = 0;
}


static void vp_ramp (double start,double ramp,double *v1,signed int li1,signed int nel)
{
	/*
	 *  Do the ramp in the host; bump pointers as we go.
	 */
	for (signed int i = 0; i < nel; i++)	/* for as many as we have */
	{
	      *v1 = (double)i * ramp + start;
	       v1 += li1;	/* bump pointer by the increment */
	}
}



static int round_ (double val)
{

    if(val>0.0)
        return((int)(val+0.5));
    else
        return((int)(val-0.5));
    
}

static void vp_pick (const double *v1,signed int start1,signed int li1,double *v2,signed int start2,signed int li2,signed int nel)
{
    v1 += start1;	
    v2 += start2;
	
    for (signed int i = 0; i < nel; i++)	/* for as many as we have */
    {
	  *v2 = *v1;	
	   v1 += li1;		/* bump pointer by the increment */
       v2 += li2;		/* bump pointer by the increment */
    }
}


static void vp_mul (const double *v1,signed int li1,double *v2,signed int li2,double *v3,signed int li3,signed int nel)
{
    for (signed int i = 0; i < nel; i++)	/* for as many as we have */
    {
	   *v3 = *v1 * *v2;	
	   v1 += li1;		/* bump pointer by the increment */
       v2 += li2;		/* bump pointer by the increment */
	   v3 += li3;		/* bump pointer by the increment */
    }
}


static void vp_cos (double *v1,signed int li1,double *v2,signed int li2,signed int nel)
{
    for (signed int i = 0; i < nel; i++)	/* for as many as we have */
    {
    	*v2 = cos(*v1);	
    	v1 += li1;		/* bump pointer by the increment */
        v2 += li2;		/* bump pointer by the increment */
    }
}

static void vp_sin (double *v1,signed int li1,double *v2,signed int li2,signed int nel)
{
    for (signed int i = 0; i < nel; i++)	/* for as many as we have */
    {
    	*v2 = sin(*v1);	
    	v1 += li1;		/* bump pointer by the increment */
        v2 += li2;		/* bump pointer by the increment */
    }
}



static void vp_abs (double *v1,signed int li1,double *v2,signed int li2,signed int nel)
{
    for (signed int i = 0; i < nel; i++)	/* for as many as we have */
    {
    	*v2 = fabs(*v1);	
    	v1 += li1;		/* bump pointer by the increment */
        v2 += li2;		/* bump pointer by the increment */
    }
}

static void vp_sqr (double *v1,signed int li1,double *v2,signed int li2,signed int nel)
{
    for (signed int i = 0; i < nel; i++)	/* for as many as we have */
    {
    	*v2 = *v1 * *v1;	
		v1 += li1;		/* bump pointer by the increment */
        v2 += li2;		/* bump pointer by the increment */
    }
}

static void vp_sqrt (double *v1,signed int li1,double *v2,signed int li2,signed int nel)
{
	signed int     i;		    /* loop counter */

    for (i = 0; i < nel; i++)	/* for as many as we have */
    {
    	*v2 = sqrt(*v1);	
    	v1 += li1;		/* bump pointer by the increment */
    	v2 += li2;		/* bump pointer by the increment */
    }
}

static double rms_d (const double *vec, int num_elements )
{
    double val = 0.0 ;

    for (const double* ptr_end = vec + num_elements; vec != ptr_end; vec++)
        val += (*vec * *vec ) ;

    val = sqrt ( val / num_elements ) ; 
    return val;
}


static void xtrm_d (double * sig, int size, double * res )
{                    

    double     max_val ;
    double     min_val ;
    int        max_index ;
    int        min_index ;
    int        n ;
                   
// Initialize the result to the first element.
 
    max_val   = min_val   = *sig++ ;    
    max_index = min_index = 0 ;     
                           
// Check if each element is greater/less than the max/min.

    for ( n = 1 ; n < size ; n++, sig++ )
    {
        if ( *sig > max_val )
        {
            max_val   = *sig ;
            max_index = n ;
        }
        else if ( *sig < min_val )
        {
            min_val   = *sig ;
            min_index = n ;
        }
    } 

    res[0]      = max_val ;
    res[1]      = max_index ;
    res[2]      = min_val ;
    res[3]      = min_index ;
}

static double avrg (double * arr, int in_size )
{
     double sum = 0.0;

     for (double* ptr_end = arr + in_size; arr != ptr_end;)
    	 sum +=  *arr++  ;
                     
    sum /= (double)in_size ;
    return  sum ;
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
static void cartesian_to_polar (double * addr, int n_elem, double * ansptr)
{
    double *temparr1;            /*Holds address of temporary value holder*/
    double modifier = RAD_TO_DEG;/*Holds radians to degrees conversion value*/

    int half_array_len;      /*Holds half of the length of the input array*/
    
    half_array_len = n_elem/2;

    temparr1 = new double[half_array_len];

    for(int i=0;i<half_array_len;i++)
        ansptr[2*i] = sqrt(pow(addr[2*i],2)+ pow(addr[2*i+1],2));

    for(int i=0;i<half_array_len;i++)
    {
        if(addr[2*i] == 0.0 && addr[2*i+1] == 0.0)
            temparr1[i] = 0.0;
        else
            temparr1[i] = atan2(addr[2*i+1],addr[2*i]);
    }
    for(int i=0;i<half_array_len;i++)
        ansptr[2*i+1]=temparr1[i] * modifier;

    delete [] temparr1;
}


static double Find_waveform_peak (double * in_ary, int n_elems)
{
    int      i;
    double    max_pk;
    double    max_v;
    double    min_v;
 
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



static void Plot_constellation_new (double *i_array, double *q_array, int n_elems, double phase_plot[][2])
{
    int i;
    double     pk_waveform_i;
    double     pk_waveform_q;
    double     max_pk;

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

void xtreme_range(double* in_ary, double out_ary[4], signed int start, signed int stop)
{
    double maxv, minv;
    double *invar = in_ary;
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
    out_ary[1] = (double)maxidx;
    out_ary[2] = minv;
    out_ary[3] = (double)minidx;
}


static void OFDM_evm_802_11b_calc_new (double *I_deci,double * Q_deci,int in_size, double /*phase_rotation_deg*/, OFDM_evm_results& result, bool new_code)
{ 

    int     i;
    int     number_of_chips;
    double   I_mean;
    double   Q_mean;
    double   I_mag;
    double   Q_mag;
    double   sum;
    double   min_max      [4];
    double   error_vector [loc_szz];
    double   delta_i      [loc_szz];
    double   delta_q      [loc_szz];
    
    double   ideal_point =  1.0/sqrt(2.0);
    
    memset0(error_vector,loc_szz);
    memset0(delta_i, loc_szz);
    memset0(delta_q,loc_szz);
    memset0(result.constal[0],loc_szz*2);
    memset0(result.error_iq,loc_szz);

    I_mean = avrg(I_deci,in_size);   
    Q_mean = avrg(Q_deci,in_size);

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
        
        vp_abs (I_deci, 1 , I_deci, 1, in_size);
        vp_abs (Q_deci, 1 , Q_deci, 1, in_size);
    }

    double pn = 0;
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
        Plot_constellation_new(I_deci, Q_deci, in_size,result.constal); // here in new code
        result.constal_elems=in_size;
    
        vp_abs (I_deci, 1 , I_deci, 1, in_size);
        vp_abs (Q_deci, 1 , Q_deci, 1, in_size);
    }
    
    I_mag   = avrg(I_deci, in_size);
    Q_mag   = avrg(Q_deci, in_size);

    /*  code below computes the ideal error vector calculation.
     * computes evm relative to ideal constellation point excluding dc offset errors
     */
    
    for(i=0; i<in_size; i++)
    {
        delta_i[i] = I_deci[i] - ideal_point;
        delta_q[i] = Q_deci[i] - ideal_point;
    }

    vp_sqr (delta_i, 1, delta_i, 1, in_size);
    vp_sqr (delta_q, 1, delta_q, 1, in_size);
        

    for(i=0; i<in_size;i++)
        error_vector [i] = delta_i[i] + delta_q[i];
           
    number_of_chips = in_size;   //lenny code chips = insize - start index + 1,  but start index is set to 1.
    sum = 0.0;
    
    for(i=0; i<in_size; i++)
        sum += error_vector[i]/(double)number_of_chips;
        
    result.evm_rms_theoretical = sqrt ( 0.5 * sum);
    vp_sqrt (error_vector, 1, error_vector, 1, in_size);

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

        vp_sqrt (result.error_iq, 1, result.error_iq, 1, in_size);
            
        xtrm_d(result.error_iq,in_size, min_max);
        result.evm_pk              = min_max [0];
       
    }
    
    result.error_iq_elems = in_size;
    
    return;
}

//This is old demodulation_80211b bif taken from the cadence-calling-c
//It works 
static void DQPSK_agere (const double * carrier_sig,unsigned int sig_len,
		const double * filter_taps,unsigned int fil_len, 
		const unsigned int oversampling,int data_rate, 
		OFDM_evm_results& result) 
{
    double    var_cart       [2];
    double    var_pol        [2];
    int      index;
    int      used_sz,symbols;
    unsigned timing_sz;
    int      scale_bin,carrier_bin;
    double    carrier_phase;
    double    symbol_phase, symbol_phase_ref;
    double    carrier_offset_phase;
    double    scale, peak_value, offset, gain, avg;

    double    *product=NULL; 
    double    *fourth_power=NULL;
    double    *temp_prod_arry=NULL;
    double    *temp_arry_big=NULL;       
    double    *cos_ary=NULL; 
    double    *sin_ary=NULL; 
    double    *I_bb=NULL; 
    double    *Q_bb=NULL;
    double    *bb_phase=NULL; 
    double    *ramp_ary=NULL;     
    double    *symbol_timing=NULL; 
    double    *I_deci=NULL;
    double    *Q_deci=NULL;
    double    *I_out=NULL;
    double    *Q_out=NULL; 
    double    *rc=NULL;
    double    *cmplx_filter=NULL;    
    double    *cmplx_out=NULL;    
    double    *complex_carrier=NULL;
    double    *complex_product=NULL; 
    double    *temp_cmplx_prod=NULL;
    double    *temp_cmplx  =NULL; 
    double    *temp_filter  =NULL;
    double    *carrier_sig_tmp,*ptr_tmp;
    const double   *ptr, *ptr_end;
    
    
    int remainder = sig_len % 4;
    int big_sz;
    if(remainder != 0 )
        used_sz = sig_len;
    else
        used_sz = sig_len /4;      
    
    big_sz = 4 * used_sz;
    
    int c_size = 2 * sig_len;

    //allocate memory and initialize arrays         
    carrier_sig_tmp = new double[sig_len];           
    cos_ary         = new double[sig_len]; memset0(cos_ary,sig_len);       
    sin_ary         = new double[sig_len]; memset0(sin_ary,sig_len);             
    I_bb            = new double[sig_len]; memset0(I_bb,sig_len);      
    Q_bb            = new double[sig_len]; memset0(Q_bb,sig_len);
    Q_out           = new double[sig_len]; memset0(Q_out,sig_len);
    I_out           = new double[sig_len]; memset0(I_out,sig_len);    
    bb_phase        = new double[sig_len]; memset0(bb_phase,sig_len);
    ramp_ary        = new double[sig_len]; memset0(ramp_ary,sig_len);        
    symbol_timing   = new double[sig_len]; memset0(symbol_timing,sig_len);
    
    fourth_power    = new double[big_sz];   memset0(fourth_power,big_sz);   
    temp_arry_big   = new double[big_sz];   memset0(temp_arry_big,big_sz); 
    temp_prod_arry  = new double[big_sz];   memset0(temp_prod_arry,big_sz);                      
    product         = new double[big_sz];   memset0(product,big_sz);  
     
    I_deci          = new double[sig_len/oversampling];   memset0(I_deci,(sig_len/oversampling));
    Q_deci          = new double[sig_len/oversampling];   memset0(Q_deci,(sig_len/oversampling));
      
    rc              = new double[c_size];   memset0(rc,c_size);
    cmplx_filter    = new double[c_size];   memset0(cmplx_filter,c_size);
    temp_filter     = new double[c_size];   memset0(temp_filter,c_size);        
    temp_cmplx      = new double[c_size];   memset0(temp_cmplx,c_size);        
    cmplx_out       = new double[c_size];   memset0(cmplx_out,c_size);
    complex_carrier = new double[c_size];   memset0(complex_carrier,c_size);
    complex_product = new double[c_size];   memset0(complex_product,c_size);
    temp_cmplx_prod = new double[c_size];   memset0(temp_cmplx_prod,c_size);        

   
    
    offset = 0.0;
    carrier_bin = sig_len/4;    
    gain = 2.0*M_PI*(double)carrier_bin/(double)sig_len;
    vp_ramp(offset, gain, ramp_ary, 1, sig_len);
    
    // calculate average
    avg=0.0;   
    for(ptr = carrier_sig, ptr_end = carrier_sig + sig_len; ptr != ptr_end;)
        avg+= *ptr++;
    avg/=sig_len;

    //remove dc and copy to the array carrier_sig_tmp
    ptr_tmp = carrier_sig_tmp;
    for(ptr = carrier_sig,ptr_end = carrier_sig + sig_len; ptr != ptr_end; ptr++)
        *ptr_tmp++ = *ptr - avg;       

    scale       = rms_d(carrier_sig_tmp,sig_len);
    peak_value  = scale * (double)sqrt((double)2.0);

    LTXC::Cosmos::Math::ScaledFft(carrier_sig_tmp,temp_arry_big,used_sz);

    temp_arry_big [0] = 0.0;
    temp_arry_big [1] = 0.0;                               
   
    LTXC::Cosmos::Math::InverseFft(temp_arry_big,fourth_power,big_sz);

    if (data_rate == (double)OFDM_1MBPS)
    {
        for(int i=0; i<big_sz; i++)
            temp_prod_arry[i] = fourth_power[i]*fourth_power[i];
        scale_bin = 2;
    }
    else
    {
        for(int i=0; i<big_sz; i++)
            temp_prod_arry[i]  = fourth_power[i]*fourth_power[i]*fourth_power[i]*fourth_power[i];
        scale_bin = 4;
    }
 
    LTXC::Cosmos::Math::ScaledFft(temp_prod_arry,product,big_sz);


    index = 2*((used_sz/4)*scale_bin);
    var_cart[0] = product [index];
    var_cart[1] = product [index+1];

    cartesian_to_polar (var_cart, sizeof(var_cart)/sizeof(double),var_pol);

    carrier_phase = (360.0 - var_pol[1])/(double)scale_bin;

    carrier_offset_phase = 45.0;

    offset = DEG_TO_RAD*(-carrier_phase +carrier_offset_phase ); 
    
    for(unsigned i=0; i<sig_len; i++)
    {    
        bb_phase[i] = ramp_ary[i] + offset;
    }


    vp_cos (bb_phase, 1, cos_ary, 1, sig_len);
    vp_sin (bb_phase, 1, sin_ary, 1, sig_len);


    if(peak_value > 0.000)
    {
        for(unsigned i=0; i<sig_len; i++)
        {
            cos_ary[i]=  2.0*cos_ary[i]/ (peak_value + 1e-14);
            sin_ary[i]= -2.0*sin_ary[i]/ (peak_value + 1e-14) ;  
        }
    }
       
    vp_mul(carrier_sig_tmp,1,cos_ary,1,I_out,1,sig_len);
    vp_mul(carrier_sig_tmp,1,sin_ary,1,Q_out,1,sig_len);

    LTXC::Cosmos::Math::ScaledFft(I_out,I_bb,sig_len);
    LTXC::Cosmos::Math::ScaledFft(Q_out,Q_bb,sig_len);

    signed int idx_bb = (2 * sig_len / 4 + 3) - 1;

    for(unsigned i = idx_bb; i < sig_len; i++)
    {
        Q_bb[i] = 0.0;
        I_bb[i] = 0.0;
    }
        
    vp_pick (carrier_sig_tmp, 0, 1, rc             , 0, 2, sig_len);
    vp_pick (cos_ary    , 0, 1, complex_carrier, 0, 2, sig_len);
    vp_pick (sin_ary    , 0, 1, complex_carrier, 1, 2, sig_len);
    
    LTXC::Math::ComplexMultiply((std::complex<double>*)rc,(std::complex<double>*)complex_carrier,(std::complex<double>*)temp_cmplx_prod,sig_len);

    
    LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)temp_cmplx_prod,(std::complex<double>*)complex_product,sig_len);

    signed int idx_cmplx = c_size /4;
        
    for(int i = idx_cmplx; i < (c_size - index); i++)
    {       
        complex_product[i] = 0.0;
    }   
    
    vp_pick (filter_taps, 0, 1, temp_cmplx       , 0, 2, fil_len);

    LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)temp_cmplx,(std::complex<double>*)cmplx_filter,sig_len);

    for(int i = 0; i < c_size; i++)
    {       
        cmplx_filter[i] = (double)(sig_len/1) * cmplx_filter[i];
    }          
    
  
    temp_filter[0]  = 0.0;
    temp_filter[1]  = 0.0;
    cmplx_filter[0] = 0.0;
    cmplx_filter[1] = 0.0;    
    
    LTXC::Math::ComplexMultiply((std::complex<double>*)complex_product,(std::complex<double>*)cmplx_filter,(std::complex<double>*)temp_filter,sig_len);

    temp_filter [0] = complex_product[0] ;
    temp_filter [1] = complex_product[1] ;
    
    LTXC::Cosmos::Math::InverseFft((std::complex<double>*)temp_filter,(std::complex<double>*)cmplx_out,c_size/2);

    for(int i = 0; i < c_size; ++i)
    {
        cmplx_out [i] = 2.0 *  cmplx_out [i];
    } 


    vp_pick (cmplx_out, 0, 2, I_bb       , 0, 1, sig_len);
    vp_pick (cmplx_out, 1, 2, Q_bb       , 0, 1, sig_len);

    
    remainder = sig_len % 8;
    if(remainder != 0 )
        timing_sz = sig_len;
    else
        timing_sz = sig_len /8;
        
    if(timing_sz > sig_len)
        timing_sz = sig_len;
   
    for(unsigned i = 0; i<timing_sz; ++i)
        symbol_timing[i] = (I_bb[i]*I_bb[i] + Q_bb[i]*Q_bb[i]);  //-> symbol_timing == product in lenny code

    memset0(product,big_sz);
   
    LTXC::Cosmos::Math::ScaledFft(symbol_timing,product,timing_sz);

    index= 2 * timing_sz/oversampling;
    var_cart[0]= product [index];
    var_cart[1]= product [index+1];


    cartesian_to_polar (var_cart,2, var_pol);
       
    symbol_phase   = var_pol[1]; 
      
    symbol_phase_ref = (360. - symbol_phase)/360.0*(double)oversampling;
    
    double index_fl = 0;
        
    if(symbol_phase_ref < 0. )
        index_fl = symbol_phase_ref + (double) (round_(fabs(symbol_phase_ref / oversampling))) * oversampling;
    else
        index_fl = symbol_phase_ref - (double) (round_(fabs(symbol_phase_ref / oversampling))) * oversampling;    

    LTXC::Cosmos::Math::ScaledFft(I_bb,I_bb,sig_len);
    LTXC::Cosmos::Math::ScaledFft(Q_bb,Q_bb,sig_len);
   
    offset =  2.0*M_PI*index_fl*1.0/double(sig_len);     
    gain   = offset;    

    //set this arrays back to zero
    memset0(ramp_ary,sig_len);

    vp_ramp(offset, gain, ramp_ary, 1, sig_len/2);

    memset0(cos_ary,sig_len);
    memset0(sin_ary,sig_len);

    vp_cos (ramp_ary ,1, &cos_ary[2], 2 ,sig_len/2 - 1);
    vp_sin (ramp_ary ,1, &cos_ary[3], 2 ,sig_len/2 - 1);

    unsigned int sig_len_div_2 = sig_len/2-1;
    
    LTXC::Math::ComplexMultiply((std::complex<double>*)I_bb,(std::complex<double>*)cos_ary,(std::complex<double>*)sin_ary,sig_len_div_2);
    sin_ary[0] = I_bb[0];     
    sin_ary[1] = 0.0;  

    LTXC::Cosmos::Math::InverseFft(sin_ary,I_bb,sig_len);

    memset0(sin_ary,sig_len);   
    
    LTXC::Math::ComplexMultiply((std::complex<double>*)Q_bb,(std::complex<double>*)cos_ary,(std::complex<double>*)sin_ary,sig_len_div_2);
    sin_ary[0] = Q_bb[0];     
    sin_ary[1] = 0.0; 

    LTXC::Cosmos::Math::InverseFft(sin_ary,Q_bb,sig_len);
 
    index = 0;                
    symbols = sig_len/oversampling; 
    
    vp_pick (I_bb, index, oversampling, I_deci , 0, 1, symbols);
    vp_pick (Q_bb, index, oversampling, Q_deci , 0, 1, symbols);

    
    OFDM_evm_802_11b_calc_new (&I_deci[21], &Q_deci[21], (symbols - 22 - 1), fabs(45.0-fabs(carrier_offset_phase)), result, false);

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
    delete [] carrier_sig_tmp;
 
}

//New 80211b demodulation bif with frequency correction
static void Demod80211b(const double * carrier_sig,unsigned int sig_len,
		const double * filter_taps,unsigned int fil_len, 
		unsigned int oversampling, int data_rate, 
		OFDM_evm_results& result,
        bool freq_correction) 
{
    double    var_cart       [2];
    double    var_pol        [2];
    int      index;

    unsigned int      used_sz, timing_sz,symbols;		//james changed to unsigned int
    unsigned int      scale_bin,carrier_bin;
    unsigned int		j;
    unsigned int		fbin;
    
    double    carrier_phase;
    double    symbol_phase, symbol_phase_ref;
    double    carrier_offset_phase;
    double    scale, peak_value, offset, gain, avg;

    double	  msr_freq;
    double	  sum_squares;
    double 	  deltas[4];
    double    work_var1, work_var2;
    
    double    *product=NULL; 
    double    *fourth_power=NULL;
    double    *temp_prod_arry=NULL;
    double    *temp_arry_big=NULL;       
    double    *cos_ary=NULL; 
    double    *sin_ary=NULL; 
    double    *I_bb=NULL; 
    double    *Q_bb=NULL;
    double    *bb_phase=NULL; 
    double    *ramp_ary=NULL;     
    double    *symbol_timing=NULL; 
    double    *I_deci=NULL;
    double    *Q_deci=NULL;
    double    *I_out=NULL;
    double    *Q_out=NULL; 
    double    *rc=NULL;
    double    *cmplx_filter=NULL;    
    double    *cmplx_out=NULL;    
    double    *complex_carrier=NULL;
    double    *complex_product=NULL; 
    double    *temp_cmplx_prod=NULL;
    double    *temp_cmplx  =NULL; 
    double    *temp_filter  =NULL;
    double    *carrier_sig_tmp,*ptr_tmp;
    const double   *ptr, *ptr_end;
    
    double    *product_wind = NULL;
    double    *window_ary = NULL;
    double    *mag_product = NULL;
    
    int remainder = sig_len % 4;
    int big_sz;
    if(remainder != 0 )
        used_sz = sig_len;
    else
        used_sz = sig_len /4;      
    
    big_sz = 4 * used_sz;
    
    int c_size = 2 * sig_len;

    //allocate memory and initialize arrays         
    carrier_sig_tmp = new double[sig_len];           
    cos_ary         = new double[sig_len]; memset0(cos_ary,sig_len);       
    sin_ary         = new double[sig_len]; memset0(sin_ary,sig_len);             
    I_bb            = new double[sig_len]; memset0(I_bb,sig_len);      
    Q_bb            = new double[sig_len]; memset0(Q_bb,sig_len);
    Q_out           = new double[sig_len]; memset0(Q_out,sig_len);
    I_out           = new double[sig_len]; memset0(I_out,sig_len);    
    bb_phase        = new double[sig_len]; memset0(bb_phase,sig_len);
    ramp_ary        = new double[sig_len]; memset0(ramp_ary,sig_len);        
    symbol_timing   = new double[sig_len]; memset0(symbol_timing,sig_len);
    
    fourth_power    = new double[big_sz];   memset0(fourth_power,big_sz);   
    temp_arry_big   = new double[big_sz];   memset0(temp_arry_big,big_sz); 
    temp_prod_arry  = new double[big_sz];   memset0(temp_prod_arry,big_sz);                      
    product         = new double[big_sz];   memset0(product,big_sz);  
     
    I_deci          = new double[sig_len/oversampling];   memset0(I_deci,(sig_len/oversampling));
    Q_deci          = new double[sig_len/oversampling];   memset0(Q_deci,(sig_len/oversampling));
      
    rc              = new double[c_size];   memset0(rc,c_size);
    cmplx_filter    = new double[c_size];   memset0(cmplx_filter,c_size);
    temp_filter     = new double[c_size];   memset0(temp_filter,c_size);        
    temp_cmplx      = new double[c_size];   memset0(temp_cmplx,c_size);        
    cmplx_out       = new double[c_size];   memset0(cmplx_out,c_size);
    complex_carrier = new double[c_size];   memset0(complex_carrier,c_size);
    complex_product = new double[c_size];   memset0(complex_product,c_size);
    temp_cmplx_prod = new double[c_size];   memset0(temp_cmplx_prod,c_size);        

    //Stuff added for frequency correction
    product_wind    = new double[big_sz];   memset0(product_wind , big_sz);           
    window_ary      = new double[big_sz];   memset0(window_ary   , big_sz);
    mag_product     = new double[big_sz];   memset0(mag_product  , big_sz);                        
    
    // calculate average
    avg=0.0;   
    for(ptr = carrier_sig, ptr_end = carrier_sig + sig_len; ptr != ptr_end;)
        avg+= *ptr++;
    avg/=sig_len;

    //remove dc and copy to the array carrier_sig_tmp
    ptr_tmp = carrier_sig_tmp;
    for(ptr = carrier_sig,ptr_end = carrier_sig + sig_len; ptr != ptr_end; ptr++)
        *ptr_tmp++ = *ptr - avg;       

    scale       = rms_d(carrier_sig_tmp,sig_len);
    peak_value  = scale * (double)sqrt((double)2.0);

    if (data_rate == (double)OFDM_1MBPS)
        scale_bin = 2;
    else
        scale_bin = 4;

    //Frequency correction starts here
	if (freq_correction == true)
	{
        //Interpolate to make frequency space
        LTXC::Cosmos::Math::ScaledFft(carrier_sig_tmp,temp_arry_big,used_sz);
        
        temp_arry_big [0] = 0.0;
        temp_arry_big [1] = 0.0;                               
        
        LTXC::Cosmos::Math::InverseFft(temp_arry_big,fourth_power,big_sz);
        
        if (data_rate == (double)OFDM_1MBPS)
        {
            for(int i=0; i<big_sz; i++)
                temp_prod_arry[i] = fourth_power[i]*fourth_power[i];
        }
        else
        {
            for(int i=0; i<big_sz; i++)
                temp_prod_arry[i]  = fourth_power[i]*fourth_power[i]*fourth_power[i]*fourth_power[i];
        }
        
        index = ((used_sz/4)*scale_bin)+1; 
        
        //Create rosenfeld window	
        sum_squares = 0.0;
        for(int i=0;i<big_sz;i++)
        {
            window_ary[i]= (-1.0*cos(2.0*M_PI*(double)(i)/(double)(big_sz)))+(0.238)*(cos(4.0*(double)(M_PI)*(double)(i)/(double)(big_sz)));
            window_ary[i] = (window_ary[i] + 0.762);
            sum_squares += (window_ary[i] * window_ary[i]);
        }
        
        for(int i=0;i<big_sz;i++)
        {
            product_wind[i] = temp_prod_arry[i]*window_ary[i]*sqrt((double)big_sz/sum_squares);
        }	
        
        LTXC::Cosmos::Math::ScaledFft(product_wind,product,big_sz);
        
        j=0;
        for(int i=0;i<big_sz;i+=2,j++)
            mag_product[j] =  sqrt(product[i]*product[i]  + product[i+1]*product[i+1]);
        
        xtreme_range(mag_product, deltas, index - (750*scale_bin)/4, index + (750*scale_bin)/4);
        fbin = ((unsigned int)deltas[1])+index-(750*scale_bin)/4;
        
        work_var1 = mag_product[fbin+1] - mag_product[fbin-1];
        work_var2 = 0.475*(mag_product[fbin+2] - mag_product[fbin-2]);
        msr_freq  = (float)(fbin)+(work_var1-work_var2)*1.22453/mag_product[fbin];
        msr_freq  = msr_freq * (float)(4/scale_bin);
        
        result.frequency_measured = msr_freq;		//Interpolated frequency bin
    }
    else
	{   
		index = 2*((sig_len/4)*scale_bin)+1;
		msr_freq = (float)(sig_len/4);    
		result.frequency_measured = msr_freq;
	}

    //********************************
    //Downconvert to baseband
    //********************************
    offset = 0.0;
    carrier_bin = sig_len/4;    
    gain = 2.0*M_PI*(double)carrier_bin/(double)sig_len;
    vp_ramp(offset, gain, ramp_ary, 1, sig_len);
    carrier_phase = 45.0;
    carrier_offset_phase = 45.0;

    offset = DEG_TO_RAD*(-carrier_phase +carrier_offset_phase ); 
    
    for(unsigned i = 0; i<sig_len; ++i)
    {    
        bb_phase[i] = ramp_ary[i] + offset;
    }


    vp_cos (bb_phase, 1, cos_ary, 1, sig_len);
    vp_sin (bb_phase, 1, sin_ary, 1, sig_len);


    if(peak_value > 0.000)
    {
        for(unsigned i=0; i<sig_len; i++)
        {
            cos_ary[i]=  2.0*cos_ary[i]/ (peak_value + 1e-14);
            sin_ary[i]= -2.0*sin_ary[i]/ (peak_value + 1e-14) ;  
        }
    }
    
    vp_pick (carrier_sig_tmp, 0, 1, rc             , 0, 2, sig_len);
    vp_pick (cos_ary        , 0, 1, complex_carrier, 0, 2, sig_len);
    vp_pick (sin_ary        , 0, 1, complex_carrier, 1, 2, sig_len);

    LTXC::Math::ComplexMultiply((std::complex<double>*)rc,(std::complex<double>*)complex_carrier,(std::complex<double>*)temp_cmplx_prod,sig_len);
    
    LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)temp_cmplx_prod,(std::complex<double>*)complex_product,sig_len);
    signed int idx_cmplx = c_size /4;
        
    for(int i = idx_cmplx; i < (c_size - idx_cmplx); i ++)
    {       
        complex_product[i] = 0.0;
    }   
    
    vp_pick (filter_taps, 0, 1, temp_cmplx       , 0, 2, fil_len);

    LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)temp_cmplx,(std::complex<double>*)cmplx_filter,sig_len);

    for(int i = 0; i < c_size; i ++)
    {       
        cmplx_filter[i] = (double)(sig_len/1) * cmplx_filter[i];
    }          
    
  
    temp_filter[0]  = 0.0;
    temp_filter[1]  = 0.0;
    cmplx_filter[0] = 0.0;
    cmplx_filter[1] = 0.0;    
    
    LTXC::Math::ComplexMultiply((std::complex<double>*)complex_product,(std::complex<double>*)cmplx_filter,(std::complex<double>*)temp_filter,sig_len);

    temp_filter [0] = complex_product[0] ;
    temp_filter [1] = complex_product[1] ;
    
    LTXC::Cosmos::Math::InverseFft((std::complex<double>*)temp_filter,(std::complex<double>*)cmplx_out,c_size/2);

    vp_pick (cmplx_out, 0, 2, I_bb       , 0, 1, sig_len);
    vp_pick (cmplx_out, 1, 2, Q_bb       , 0, 1, sig_len);

    
    remainder = sig_len % 8;
    if(remainder != 0 )
        timing_sz = sig_len;
    else
        timing_sz = sig_len /8;
        
    if(timing_sz > sig_len)
        timing_sz = sig_len;
   
    for(unsigned i = 0; i<timing_sz; ++i)
        symbol_timing[i] = (I_bb[i]*I_bb[i] + Q_bb[i]*Q_bb[i]);

    memset0(product,big_sz);
   
    LTXC::Cosmos::Math::ScaledFft(symbol_timing,product,timing_sz);

    index= 2 * timing_sz/oversampling;
    var_cart[0]= product [index];
    var_cart[1]= product [index+1];


    cartesian_to_polar (var_cart,2, var_pol);
       
    symbol_phase   = var_pol[1]; 
      
    symbol_phase_ref = (360. - symbol_phase)/360.0*(double)oversampling;
    double index_fl = 0;
        
    if(symbol_phase_ref < 0. )
        index_fl = symbol_phase_ref + (double) (round_(fabs(symbol_phase_ref / oversampling))) * oversampling;
    else
        index_fl = symbol_phase_ref - (double) (round_(fabs(symbol_phase_ref / oversampling))) * oversampling;    

    LTXC::Cosmos::Math::ScaledFft(I_bb,I_bb,sig_len);
    LTXC::Cosmos::Math::ScaledFft(Q_bb,Q_bb,sig_len);
   
    offset =  2.0*M_PI*index_fl*1.0/double(sig_len);     
    gain   = offset;    

    memset0(ramp_ary,sig_len);

    vp_ramp(offset, gain, ramp_ary, 1, sig_len/2);

    memset0(cos_ary,sig_len);
    memset0(sin_ary,sig_len);

    vp_cos (ramp_ary ,1, &cos_ary[2], 2 ,sig_len/2 - 1);
    vp_sin (ramp_ary ,1, &cos_ary[3], 2 ,sig_len/2 - 1);

    unsigned int sig_len_div_2 = sig_len/2-1;
    
    LTXC::Math::ComplexMultiply((std::complex<double>*)I_bb,(std::complex<double>*)cos_ary,(std::complex<double>*)sin_ary,sig_len_div_2);
    sin_ary[0] = I_bb[0];     
    sin_ary[1] = 0.0;  

    LTXC::Cosmos::Math::InverseFft(sin_ary,I_bb,sig_len);

    memset0(sin_ary,sig_len);   
    
    LTXC::Math::ComplexMultiply((std::complex<double>*)Q_bb,(std::complex<double>*)cos_ary,(std::complex<double>*)sin_ary,sig_len_div_2);
    sin_ary[0] = Q_bb[0];     
    sin_ary[1] = 0.0; 

    LTXC::Cosmos::Math::InverseFft(sin_ary,Q_bb,sig_len);
 
    index = 0;                
    symbols = sig_len/oversampling; 
    
    vp_pick (I_bb, index, oversampling, I_deci , 0, 1, symbols);
    vp_pick (Q_bb, index, oversampling, Q_deci , 0, 1, symbols);

    //Carrier Phase derotation-- Mar24
	vp_pick(I_deci, 0, 1, temp_cmplx, 0, 2, symbols);
	vp_pick(Q_deci, 0, 1, temp_cmplx, 1, 2, symbols);
    
    LTXC::Math::ComplexMultiply((std::complex<double>*)temp_cmplx,(std::complex<double>*)temp_cmplx,(std::complex<double>*)temp_cmplx_prod,symbols);
    
	if (data_rate == OFDM_1MBPS )	//just square for bpsk case
	{
		vp_pick(temp_cmplx_prod, 0, 2, I_out, 0, 1, symbols);
		vp_pick(temp_cmplx_prod, 1, 2, Q_out, 0, 1, symbols);
		scale_bin = 2;
	}else							//fourth power for QPSK case
	{
        LTXC::Math::ComplexMultiply((std::complex<double>*)temp_cmplx_prod,(std::complex<double>*)temp_cmplx_prod,(std::complex<double>*)temp_arry_big,symbols);
		vp_pick(temp_arry_big, 0, 2, I_out, 0, 1, symbols);
		vp_pick(temp_arry_big, 1, 2, Q_out, 0, 1, symbols);
		scale_bin = 4;
	}
    
    // original atan2f has call (I_out, 1, Q_out,1,bb_phase,1, symbols)
    // but internally it calculates atan2(Q_out,I_out)
    // that is why the call  
	//  LTXC::Vp::ATan2(I_out, 1, Q_out,1,bb_phase,1, symbols);
    // will be wrong
	LTXC::Vp::ATan2(Q_out, 1,I_out,1,bb_phase,1, symbols);
	for(unsigned i = 0; i < symbols; ++i)
		bb_phase[i] = RAD_TO_DEG * bb_phase[i];
    
	for(unsigned i = 1; i < symbols; ++i)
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
	for(unsigned i=0;i<symbols;i++)
	{
		bb_phase[i] /=4.0;
		carrier_phase+=bb_phase[i];
	}
	carrier_phase/=(double)symbols;
	carrier_phase = DEG_TO_RAD * ( -1.0*carrier_phase - 45.0 );
    
	//Derotate
	for(unsigned i=0;i<symbols;i++)
	{
		I_out[i] = I_deci[i]*cos(carrier_phase) - Q_deci[i]*sin(carrier_phase);
		Q_out[i] = I_deci[i]*sin(carrier_phase) + Q_deci[i]*cos(carrier_phase);
		I_deci[i] = I_out[i];
		Q_deci[i] = Q_out[i];
	}
    
    
	//This is just debug stuff
	//vp_pick(I_deci, 0, 1, temp_cmplx, 0, 2, symbols);
	//vp_pick(Q_deci, 0, 1, temp_cmplx, 1, 2, symbols);
	//memcpy(debug_array, temp_cmplx, symbols*2*sizeof(float));
	//
    
    //	fprintf(stderr, "Number of Symbols = %lu\n", symbols);
	
	if(symbols>MAX_SYMBOLS)		//prevent running off of arrays in the evm calc routine (uses fixed size arrays)
		symbols = MAX_SYMBOLS;

    OFDM_evm_802_11b_calc_new (&I_deci[21], &Q_deci[21], (symbols - 22 - 1), fabs(45.0-fabs(carrier_offset_phase)), result, true);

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
    delete [] carrier_sig_tmp;
    delete [] mag_product;
    delete [] product_wind;
    delete [] window_ary; 
}

void LTXC::Evm::Demodulation80211b( 
		const double *sig_arr,unsigned int sig_len,
		const double *fil_arr,unsigned int fil_len,
        const unsigned int oversample,
        int data_rate,
        double *evm_pk,
		int flag,
		double *rms_addr,                       
		double *con_addr,unsigned int con_size, 
		double *evm_addr,unsigned int evm_size)
{
    OFDM_evm_results result;
    unsigned int     size;
    double *ptr;

    DQPSK_agere(sig_arr,sig_len, fil_arr,fil_len, oversample, data_rate, result);

    *evm_pk = result.evm_pk;

    if(flag & CONS_PARAM)/*get con*/
    {
        size=result.constal_elems*2;
        if(size > con_size)
        {
            size=con_size;
        }
        unsigned i;
        for (i = 0, ptr = &result.constal[0][0]; i < size; ++i)
            *con_addr++ = *ptr++;
    }
    if(flag & EVM_PARAM)/*get evm*/
    {
        size=result.error_iq_elems;
        if(size>evm_size)
           size=evm_size;
        unsigned i;
        for (i = 0, ptr = result.error_iq; i < size; ++i)
            *evm_addr++ = *ptr++;
    }
    if(flag & RMS_PARAM)/*get rms*/
        *rms_addr = result.evm_rms_theoretical;
}

// new one with freq correction
void LTXC::Evm::Demodulation80211b( 
    const double *sig_arr,unsigned int sig_len,
    const double *fil_arr,unsigned int fil_len,
    const unsigned int oversample,
    int data_rate,
    double *results_arr,
    const bool freq_correction,
    int *calc_constal_elems,
    int flag,
    double *con_addr,unsigned int con_size, 
    double *evm_addr,unsigned int evm_size)
{
    OFDM_evm_results result;
    unsigned int     size;
    double *ptr;

    Demod80211b(sig_arr,sig_len, fil_arr,fil_len, oversample, data_rate, result, freq_correction);

    *calc_constal_elems = 0;
    if(flag & CONS_PARAM)/*get constal*/
    {
        size = result.constal_elems*2;
        if(size > con_size)
        {
            //Constellation is too small
            //Constellation array should be result.constal_elems*2 elements
            //Returning con_size constellation elements only;
            *calc_constal_elems = result.constal_elems*2;
            size = con_size;
        }
        unsigned i;
        for (i = 0, ptr = &result.constal[0][0]; i < size; ++i)
            *con_addr++ = *ptr++;
    }
    if(flag & EVM_PARAM)/*get evm*/
    {
        size=result.error_iq_elems;
        if(size>evm_size)
            size=evm_size;
        unsigned i;
        for (i = 0, ptr = result.error_iq; i < size; ++i)
            *evm_addr++ = *ptr++;
    }
    
    results_arr[0] = result.evm_rms_theoretical;
    results_arr[1] = result.evm_pk;
    results_arr[2] = result.frequency_measured;
}



