#include "Math.h"
#include <complex>
#include "cosmos/math/Math.h"
#include "vp/internal/Vp.h"


static void pick(const double *v1, unsigned int s1, unsigned int i1, 
                       double *v2, unsigned int s2, unsigned int i2, unsigned int len)
{
	v1 += s1;
	v2 += s2;
    for (unsigned int i = 0; i < len; i++)
    {
        *v2  = *v1;
        v1  += i1;
        v2  += i2;
    }
}

static double average (double * arr, int n_elems )
{
                        
    double *vec=arr ;
    double sum ;
    double  n ;

    for ( sum = 0.0 , n = n_elems ; n ; n-- )
        sum +=  *vec++  ;
                     
    sum /= (double)n_elems ;
    return sum;
}


#define     SETTLED_AVG             2.5    // Use the last X% of waveform to average the settled freq

// calc_type           - 1 = Level settling, 2 = Freq settling
// time_domain[ary_sz] - Time domain array 
// ary_sz              - size of array
// sample_fre          - Digitizer frequency
// smooth_sz         < SAMPLES -1 - Moving average filter for noisy data. This is # of samples to average.0 = no smoothing.
// settled_pct       <=100        - Expressed as a raw number, i.e. 80.  
//returned:
// settling_time  - Returned value from the function. Must be preceded by an "&" in the call below.
// output_vs_time[ary_sz] - Output plot for debug, scaled to correct frequency.

double LTXC::Math::SettlingTimeCalc(int calc_type, const double *time_domain, unsigned int ary_sz, double sample_freq, int smooth_sz,
                        double settled_pct, double * output_vs_time)
{

	double *ap, *bp;
	double   *fft_array,*analytic_array,*tmp_array;
	double   freq_avg, freq_h_limit, freq_l_limit;
	double   f_scale_factor;
	int     avg_idx;
	int     sm_start, sm_stop;
	double  settling_time;

    const int    sig_len  = (ary_sz/2)-1;    
         
    double     scl      = (double) M_PI;     

//  Dynamically allocate all common arrays
    fft_array= new double [ary_sz];
    analytic_array= new double [ary_sz];
    tmp_array=new double [ary_sz];
    
//  Hilbert transform
    LTXC::Cosmos::Math::ScaledFft(time_domain,fft_array,ary_sz);

    tmp_array[0] = fft_array[0];
    tmp_array[1] = fft_array[1];

	if (ary_sz == 3)
    	tmp_array[2] = fft_array[2];

    pick(fft_array, 2, 2, tmp_array, 3, 2, sig_len);    
    pick(fft_array, 3, 2, tmp_array, 2, 2, sig_len);     

    for (unsigned int i = 3; i < ary_sz; i += 2)
        tmp_array[i] = -1.0 * tmp_array[i];

    LTXC::Cosmos::Math::InverseFft(tmp_array,analytic_array,ary_sz);

    if (calc_type == 1)
    {
//      Get envelope
        for (unsigned int i=0; i<ary_sz; i++)
            tmp_array[i] = sqrt((time_domain[i]*time_domain[i]) + (analytic_array[i]*analytic_array[i]));
    }
    else
    {
		double *ph_array =new double[ary_sz];
    
    	const double *cp = time_domain;
    	unsigned int i;
        for(i=0,ap=ph_array,bp=analytic_array; i<ary_sz; i++)
            *ap++=atan2(*bp++,*cp++);

        LTXC::Vp::PhaseUnwrap (  (double) (scl*2.0), scl, ph_array, 1, tmp_array, 1,  ary_sz);    

        f_scale_factor = sample_freq/(2.0*M_PI);    //To correctly scale freq array

//      Differentiate
        for (unsigned int i=0; i<(ary_sz-1); i++)
            tmp_array[i] = (tmp_array[i+1] - tmp_array[i])*f_scale_factor;
        tmp_array[ary_sz-1] = tmp_array[ary_sz-2];

    	delete [] ph_array;
    }


//  Moving average filter (center-weighted)
    if (smooth_sz != 0)
    {
        if (smooth_sz % 2 == 0)                 // Make smooth_sz an odd number
            smooth_sz = smooth_sz + 1;
        sm_start = (smooth_sz/2);
        sm_stop  = (ary_sz-(smooth_sz/2)-1);

        for (int i=sm_start; i<=sm_stop; i++)
            output_vs_time[i] = average (&tmp_array[i-(smooth_sz/2)],smooth_sz);

//      Moving average filter - fix start points
        for (int i=0; i<sm_start; i++)
            output_vs_time[i] = output_vs_time[sm_start];

//      Moving average filter - fix end points
        for (unsigned int i=ary_sz-smooth_sz-1; i<ary_sz; i++)
            output_vs_time[i] = output_vs_time[i-1];
        }
    else
    {
    	double *pdst = output_vs_time;
    	double *psrc = tmp_array;
    	for (double* pend = psrc + ary_sz; psrc != pend;)
    		*pdst++ = *psrc++;
    }

    avg_idx         = (int)((double)(ary_sz-1) * (1.0-(SETTLED_AVG/100.0)));
    freq_avg        = average (&output_vs_time[avg_idx],ary_sz-avg_idx);

    freq_h_limit = freq_avg + freq_avg*(1.0-(settled_pct)/100.0);
    freq_l_limit = freq_avg*(settled_pct)/100.0;

//  Find settling point
    int i;
    for (i=avg_idx; i>=0; i--)
        if ((output_vs_time [i] < freq_l_limit) || (output_vs_time [i] > freq_h_limit))
            break;
    // correct value of i, if the "for" loop above is not interupted by break
    if (i < 0)
        i = 0;

    settling_time = (double)(i)/(sample_freq);

    delete [] fft_array;
    delete [] analytic_array;
    delete [] tmp_array;

    return (settling_time);

}
