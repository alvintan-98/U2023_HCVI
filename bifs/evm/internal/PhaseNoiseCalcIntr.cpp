#include "Evm.h"

#include "../../math/internal/Math.h"
#include <complex>
#include "cosmos/math/Math.h"


static void v_pick(double *a, unsigned int as, unsigned int ai, double * b, unsigned int bs, unsigned int bi, unsigned int n_elem);
static void v_atn2 (double *v1, unsigned int i1, double *v2, unsigned int i2, double *v3, unsigned int i3, unsigned int nel);
static double local_sum(double* a, unsigned int nelem);
static void Modulo_phase_ary(double* phase_ary_in, int in_size, double* res);
static void calculate_best_fit_slope_offset( double *arr, unsigned int len, double *slope, double *offset );
static void best_fit_line ( double* v1, unsigned int length, double * pOutAr );
static void Least_squares_fit(double * y_values, int in_size, double *x_values, double * intercept_slope);
static int round_(double val);

void LTXC::Evm::PhaseNoiseCalculation(const double *signal_array, int in_size, double sample_rate, double *freq_msr, double video_bw, 
                                 const double *offset_freq_ary, int in_freq_sz, bool window_on, int return_what,
                                  double *out_data, int out_sz)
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
     double    intercept_slope   [2];
     double    gain;
     double    offset, temp_offset;
     double    bin_scale_db;
     int vbw;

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

    out_sz=0;

    used_sz = in_size;

	 r_to_c = new double[used_sz*2];    
	 temp_ary= new double[used_sz*2];    
	 signal_used= new double[used_sz];    
	 phase_v_time= new double[used_sz];    
	 phase_noise_time= new double[used_sz];    
	 instant_freq_time= new double[used_sz];    
	 best_fit= new double[used_sz];    
	 phase_noise_windowed= new double[used_sz];    
	 smoother= new double[used_sz];    
	 x_ramp= new double[used_sz];    
	 smoother_open= new double[used_sz+8192];    
	 idf= new double[used_sz/2+1];    	    
	 log_plot= new double[used_sz/2+1];    	  
	 noise_window = new double[used_sz];    
	 ramp= new double[used_sz];    	     
         bin_res = (sample_rate/double(used_sz));
	 
	 //spr143559 - this function expects in_freq_sz to be smaller than ( used_sz / 2 + 1 ), since it contains several loops
	 //iterating from 1 to in_freq_sz on arrays of size [ used_sz / 2 + 1 ]. This leads to buffer overflows and ultimately glibc crashes
	 //when the input arrays are small. This change makes sure the arrays are the minimum required size to pass without crashing the system
	 if (in_freq_sz > used_sz / 2 + 1)
	 {
	 	in_freq_fl= new double[in_freq_sz]; 
	 	in_freq_bin= new int[in_freq_sz];
	 	pn_dbc_hz= new double[in_freq_sz];  
	 }
	 else
	 {
	 	in_freq_fl= new double[used_sz/2+1]; 
	 	in_freq_bin= new int[used_sz/2+1];
		pn_dbc_hz= new double[used_sz/2+1];   
	 }

	index                   = 1;
	for (i = 0; i < used_sz*2; i++)
		r_to_c[i] = 0.0;

	for (i = 0; i < used_sz; i++)
		signal_used [i] = 0.0;

	for (i = 0; i < in_size; i++)
		signal_used [i] = signal_array[i];

	v_pick (signal_used, 0, 1, r_to_c, 0, 2, used_sz);
	
    LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)r_to_c,(std::complex<double>*)temp_ary, used_sz);         

	for (i=0; i<2*used_sz; i++)
		r_to_c[i]=temp_ary[i];   

	if (used_sz >= 20) //added this to prevent buffer overflow - SPR143559
	{
		for (i=0; i<20; i++)
			r_to_c [i]  = 0.0;
		for (i=used_sz-20; i<used_sz*2; i++)
			r_to_c [i]   = 0.0;	//     -- make real
	}
  
   
	for (i=0; i<used_sz*2; i++)
		temp_ary[i]=0.0;

	LTXC::Cosmos::Math::InverseFft((std::complex<double>*)r_to_c,(std::complex<double>*)temp_ary, used_sz);         

	for (i = 0; i < 2*used_sz; i++)
		r_to_c[i]=temp_ary[i];

	for (i = 0; i < used_sz; i++) {
		phase_v_time[i] = 0.0;
		instant_freq_time[i] = 0.0;
	}
	v_atn2 (&r_to_c[0], 2, &r_to_c[1], 2, instant_freq_time, 1, used_sz);	

	Modulo_phase_ary(instant_freq_time,used_sz,phase_v_time);           

	offset = 0.0;
	gain   = 1.0;

	ramp[0]=offset;
	for (i=1; i<used_sz; i++)
		ramp[i]=(i*gain)+offset;

	for (i=0; i<used_sz; i++)
		noise_window[i]=  0.0;

	noise_window [0]=  0.5;
	noise_window [2]= -0.5;
	LTXC::Cosmos::Math::InverseFft(noise_window, temp_ary, used_sz);

	for (i = 0; i < used_sz; i++)
		noise_window[i]=temp_ary[i];

	offset=0.0;
	for (i=0; i<in_size; i++)
		offset+=noise_window[i]*noise_window[i];

	temp_offset=0.0;
	for (i=0; i<in_size; i++)
		temp_offset+=noise_window[i];

	temp_offset=temp_offset*temp_offset;

	local_window_enbw  = ((double)in_size)*offset/temp_offset;

	correction_db  = 10.0*log(local_window_enbw)/M_LN10;
	for (i=0; i<in_size; i++)
		noise_window [i] *=  sqrt( ((double)in_size) / offset);

	best_fit_line (phase_v_time, in_size,best_fit);    

	for (i=0; i<used_sz; i++) {
		x_ramp[i]= ramp[i] / sample_rate;       
	}
	Least_squares_fit (phase_v_time, in_size, x_ramp,intercept_slope);
	*freq_msr = intercept_slope[1]/(2.0*M_PI);

//TEMP Don't need to do    phase_noise_time[in_size: ] = 0.0;
	for (i=0; i<in_size; i++)
		phase_noise_time[i] = phase_v_time[i]-best_fit[i];

	for (i=0; i<used_sz; i++)
		phase_noise_windowed[i]= 0.0;

	if (window_on) {
		for (i=0;i<in_size; i++)
			phase_noise_windowed[i] = phase_noise_time[i]*noise_window[i];
		correction_used_db = correction_db;
		linear_used=local_window_enbw;  
	} else {
		for (i=0; i<used_sz; i++)
			phase_noise_windowed[i] = phase_noise_time[i];
		correction_used_db = 0.0;
		linear_used = 1.0;
	}

	bool bReturn = false;
	if (return_what == PHASE_TIME) {
		for (i = 0; i < in_size; ++i) {
			out_data[i] = phase_noise_windowed[i];
		}
		out_sz=in_size;
		bReturn = true;//goto error_lbl;
	} else if (return_what == POWER_FFT) {
		for (i=0; i<(used_sz/2+1); i++)
			log_plot [i]= 0.0;
				
		LTXC::Cosmos::Math::FftPower(phase_noise_windowed, log_plot, used_sz);


		out_data[0]             = 1.0;
		for (i=1; i<in_size/2+1; i++) {
			out_data[i]=log_plot[i]/linear_used;        
		}
		out_sz=in_size/2+1;
		bReturn = true;//goto error_lbl;
	} else if (return_what == MAG_FFT) {
		for (i=0; i<(used_sz/2+1); i++)
			log_plot [i]= 0.0;

		LTXC::Cosmos::Math::FftMagnitude(phase_noise_windowed, log_plot, used_sz);

		out_data[0]             = 1.0;
		linear_used = sqrt(linear_used);

		for (i=1; i<in_size/2+1; i++)
			out_data[i]=log_plot[i]/linear_used;

		out_sz=in_size/2+1;
		bReturn = true;//goto error_lbl;
	}

	if( !bReturn)
	{	
	for(i = 0; i < used_sz; i++)
           smoother[i] = 0.0;

     bin_scale_db = 10.0*log(sample_rate/(double)used_sz)/M_LN10;

    for(i=0; i<(used_sz/2+1); i++)
        log_plot [i]= 0.0;
	    
	LTXC::Cosmos::Math::FftPower(phase_noise_windowed, log_plot, used_sz);
        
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
		
    }else
	{
    vbw =round_(fabs(video_bw)/(sample_rate/double(used_sz)));

    if (vbw>=2)
    {
        for(i=0; i<(used_sz/2+1); i++)
            idf[i]= 0.0;
			
        for(i=0; i<vbw; i++)
            idf [i] = 1.0/(double)vbw;
			
        for(i=0; i<(used_sz+8192); i++)
            smoother_open[i] = 0.0;
			

		LTXC::Math::Convolution(log_plot, log_plot + used_sz/2 + 1, idf, idf + vbw, 
										smoother_open, smoother_open + used_sz/2+1+vbw-1, true);        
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
		in_freq_fl[i] = fabs (offset_freq_ary[i])/bin_res+0.5; 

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
    }
 }
    delete[] r_to_c;
	delete[] temp_ary;
	delete[] signal_used;
	delete[] phase_v_time;
	delete[] phase_noise_time;
	delete[] instant_freq_time;
	delete[] best_fit;
	delete[] phase_noise_windowed;
	delete[] smoother;
	delete[] x_ramp;
	delete[] smoother_open;
	delete[] idf;
	delete[] in_freq_fl;
	delete[] log_plot;
	delete[] pn_dbc_hz;
	delete[] noise_window;
	delete[] ramp;
	delete[] in_freq_bin;
}

static void v_pick(double *a, unsigned int as, unsigned int ai, 
				   double * b, unsigned int bs, unsigned int bi, unsigned int n_elem)
{
	b+=bs;
	a+=as;
    for(unsigned int i=0; i<n_elem; i++)
    {
        *b=*a;
		b+=bi;
		a+=ai;       
    }    
}

static void v_atn2 (double *v1, unsigned int i1, 
					double *v2, unsigned int i2, 
					double *v3, unsigned int i3, unsigned int nel)
{     
    for (unsigned int i = 0; i < nel; ++i) 
    {
        *v3 = atan2(*v2, *v1);	/* atan2 the values */
        v1 += i1;		     
        v2 += i2;			/* bump pointer */
        v3 += i3;
    }	
}

static double local_sum(double* a, unsigned int nelem)
{
    double s = 0;
    
    for (unsigned int i = 0; i < nelem; ++i)
        s+=a[i];

    return s;
}

static void Modulo_phase_ary(double* phase_ary_in, int in_size, double* res)
{
    int   i;
    double     scale;
    bool   pos_spikes_present;
    bool   neg_spikes_present;
    double     sum_pos;
    double     sum_neg;

    double* neg_spikes = new double[in_size];
    double* pos_spikes = new double[in_size];
    double* phase_int = new double[in_size];
    double* phase_sum = new double[in_size];
    double* ary_2pi = new double[in_size];
    int* i_phase_int = new int[in_size];        
    

    scale = M_PI/180*180;

    for(i = 0; i < in_size; ++i)
    {
        phase_int[i]  = 0.0;
        ary_2pi[i]    = -1.0*scale;
        neg_spikes[i] = 0.0;
    }

    for(i = 0; i < in_size-1; ++i)
		phase_int[i] = phase_ary_in[i+1] - phase_ary_in[i];
	
     
    for(i = 0; i < in_size-1; ++i)
    {
        if(ary_2pi[i] >= phase_int[i])
            neg_spikes[i+1] = 1.0;
        else
            neg_spikes[i+1] = 0.0;
    }

    for(i = 0; i < in_size; ++i)
    {
        ary_2pi[i]    = scale;
        pos_spikes[i] = 0.0;
    }

    for(i = 0; i < in_size-1; ++i)
    {    		
        if(phase_int[i] >= ary_2pi[i])
            pos_spikes[i+1] = 1.0;
        else
            pos_spikes[i+1] = 0.0;
    } 
    sum_pos = local_sum(&pos_spikes[1], in_size-1);
    sum_neg = local_sum(&neg_spikes[1], in_size-1);
    
    pos_spikes_present = true;
    neg_spikes_present = true;

    if (sum_pos == 0.0)
       pos_spikes_present = false;
    if (sum_neg == 0.0)
       neg_spikes_present = false;
 
    if (pos_spikes_present || neg_spikes_present)
    {
        for(i = 0; i < in_size; ++i)
            phase_int[i] = pos_spikes[i] - neg_spikes[i];

       phase_sum [0] = 0.0;
       for (i = 1; i < in_size; ++i) 
           phase_sum [i] = phase_sum [i-1] + phase_int[i];

       for(i = 0; i < in_size; ++i)
       {
           phase_sum[i] = phase_sum[i] * 2.0*scale;
           res[i] = phase_ary_in[i] - phase_sum[i];
       }
    }
  
    delete[] neg_spikes;
    delete[] pos_spikes;
    delete[] phase_int;
    delete[] phase_sum;
    delete[] ary_2pi;
    delete[] i_phase_int;

}

static void calculate_best_fit_slope_offset( double *arr, unsigned int len, double *slope, double *offset )
{
    unsigned int	ii;
    double	sl, off1;
    double	A, B, C, D, E, F, N;


    sl   = ( arr[len-1] - arr[0] )/( len - 1 );
    off1 = arr[0];

    for( ii=0; ii<len; ii++ )
	{
	arr[ii] -= ( off1 + (double)ii * sl );
	}

    N = len;
    A = ( N * ( N + 1.0 ) * ( 2.0 * N + 1.0 )) / 6.0;
    B = ( N * ( N + 1.0 ) ) / 2.0;
    C = 0.0;
    F = 0.0;
    for( ii=0; ii<len; ii++ )
	{
		C += ( arr[ii] * (double)(ii+1) );
		F += arr[ii];
	}
    D = N * ( N + 1.0 ) / 2.0;
    E = N;

    *slope  = ( C * E - B * F ) / ( E * A - B * D ) + sl;
    *offset = ( F * A - C * D ) / ( E * A - B * D ) + off1 - sl;

}

static void best_fit_line ( double* v1, unsigned int length, double * pOutArr )
{
    unsigned int i;
    double *pArr1 = new double[length];;
    double b,m;    
   
    for( i = 0; i < length; ++i )
		pArr1[i] = v1[i];

    /* calculate slope & offset */
    calculate_best_fit_slope_offset( pArr1, length, &m, &b );
   
    for (i = 1; i <= length; i++,pOutArr++)
    {	
		*pOutArr = ( m * i + b );   
    }
     delete[] pArr1;
}

static void Least_squares_fit(double * y_values, int in_size, double *x_values, double * intercept_slope)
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
       sum_xy += x_values[i]*y_values[i];
       sum_x_squared += x_values[i]*x_values[i];
   }

   D  =  in_size*sum_x_squared - sum_x * sum_x ;

   slope         = (in_size * sum_xy - sum_x * sum_y ) /D;
   intercept     = (sum_y * sum_x_squared - sum_x * sum_xy) /D;

   intercept_slope [0] = intercept;
   intercept_slope [1] = slope;
 
 
} 
static int round_(double val)
{
    if(val > 0.0)
        return((int)(val+0.5));
    else
        return((int)(val-0.5));
    
}

