////////////////////////////////////////////////////////////////////////////////////
//                       EVM.OfdmEvm
////////////////////////////////////////////////////////////////////////////////////

#include "Evm.h"
#include "../../math/internal/Math.h"
#include <complex>
#include "include/mathfct.h"
#include "cosmos/math/Math.h"
#include <pthread.h>
#include <string.h>

pthread_mutex_t ofdm_done = PTHREAD_MUTEX_INITIALIZER;

const int OFDMA_ARY_SZ         = 32768;
const int OFDMA_Total_carriers = 64;
const int OFDMA_data_start     = 1665;

const int OFDMA_Tx_bin_scaler  = 4;
const int OFDMA_Tx_sample_sz   = OFDMA_Tx_bin_scaler * 64;
const int OFDMA_T_symbol_sz    = 320;
const int OFDMA_N_st           = 52;
const int OFDMA_N_sp           = 4;
const int OFDMA_N_sd           = OFDMA_N_st - OFDMA_N_sp;

//global static (initialized once and used as constants forever)
/* static variables */

static  int  pilot_ary[OFDMA_N_sp][3];
static  unsigned int  subcarrier_ary[OFDMA_N_sd][3];
static  bool     OFDMA_done_once = false;
static   int     sub_plus_pilot_ary        [OFDMA_N_st][3];
static   double  complex_carrier_bb        [OFDMA_ARY_SZ*2];


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

static int OFDMA_binNumber(int subCarrierBin)
{
	if (subCarrierBin < 0)
		return subCarrierBin + OFDMA_Tx_sample_sz;
	else
		return subCarrierBin;
}


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

static void OFDMA_Build_subcarrier_and_pilot_arrays()
{
	// Build pilot and sub-carrier database arrays.

	for (int i=0; i<OFDMA_N_st; ++i)
	{
		sub_plus_pilot_ary[i][0]=0;
		sub_plus_pilot_ary[i][1]=0;
		sub_plus_pilot_ary[i][2]=0;
	}

	for (int i=0; i<OFDMA_N_sd; ++i)
	{
		subcarrier_ary[i][0]=0;
		subcarrier_ary[i][1]=0;
		subcarrier_ary[i][2]=0;
	}

	for (int i=0; i<OFDMA_N_sp; ++i)
	{
		pilot_ary[i][0] = 0;
		pilot_ary[i][1] = 0;
		pilot_ary[i][2] = 0;
	}

	// remember to use element [3] for modulation type.
	// BPSK or QAM etc.

	int count = 0, pilCount = 0, indexCount = 0;
	int binNumber;

	for (int index = 1; index <= OFDMA_N_st+1; ++index)	  // was 53
	{
		int i = index - 27;		   // ary_offset = 27
		binNumber = i;	// Why binNumber and i ??

		if (i != 0)
		{
			indexCount = indexCount+1;

			if ((i == -21) || (i == -7) || (i == 7) || (i == 21))
			{
				pilCount = pilCount+1;

				pilot_ary[pilCount-1][0] = binNumber;
				pilot_ary[pilCount-1][1] = OFDMA_binNumber(binNumber);//was i

				if (i == 21)
					pilot_ary[pilCount-1][2] = -1;
				else
					pilot_ary[pilCount-1][2] = 1;

				sub_plus_pilot_ary[indexCount-1][0] = pilot_ary[pilCount-1][0];
				sub_plus_pilot_ary[indexCount-1][1] = pilot_ary[pilCount-1][1];
				sub_plus_pilot_ary[indexCount-1][2] = pilot_ary[pilCount-1][2];
			}
			else
			{
				count = count+1;

				subcarrier_ary[count-1][0] = binNumber;
				subcarrier_ary[count-1][1] = OFDMA_binNumber(binNumber);//was i
				sub_plus_pilot_ary[indexCount-1][0] = subcarrier_ary[count-1][0];
				sub_plus_pilot_ary[indexCount-1][1] = subcarrier_ary[count-1][1];
				sub_plus_pilot_ary[indexCount-1][2] = subcarrier_ary[count-1][2];
			}
		}
	}
}   


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

inline void clearArray(void *array, int bytes)
{
	memset(array, 0, bytes);
}


inline void clearDoubleArray(double *array, int size)
{
	clearArray(array, size*sizeof(double));
}


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

static void copyVector(const double *from, unsigned int fromStart, unsigned int fromInc,
					   double *to, unsigned int toStart, unsigned int toInc, unsigned int numElements)
{
	from += fromStart;
	to   += toStart;

	for (unsigned int i = 0; i < numElements; ++i, from += fromInc, to += toInc)
		*to = *from;
}


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

static void OFDMA_do_stuff_once()
{

	double     c [OFDMA_ARY_SZ];
	double     s [OFDMA_ARY_SZ];

	pthread_mutex_lock (&ofdm_done);
	if (!OFDMA_done_once)
	{
		OFDMA_Build_subcarrier_and_pilot_arrays();

		clearArray(c, sizeof(c));
		clearArray(s, sizeof(s));
		c [(2*OFDMA_ARY_SZ/4)]  = 1.0;
		s [(2*OFDMA_ARY_SZ/4)+1]  = 1.0;

		LTXC::Cosmos::Math::InverseFft(c, c, OFDMA_ARY_SZ);
		LTXC::Cosmos::Math::InverseFft(s, s, OFDMA_ARY_SZ);

		copyVector (c, 0, 1, complex_carrier_bb, 0, 2, OFDMA_ARY_SZ);
		copyVector (s, 0, 1, complex_carrier_bb, 1, 2, OFDMA_ARY_SZ);

		OFDMA_done_once = true;
	}
	pthread_mutex_unlock (&ofdm_done);
}


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

static double sum(double *ptr, unsigned int numElements)
{
	double total = 0.0;

	for (unsigned i = 0; i < numElements; ++i)
		total += *(ptr++);

	return total;
}


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

static void OFDMA_calc_evm (double *cmplx_fft_in, int in_size, double *cmplx_fft_ref, int symbol_number, int total_symbols,
			    double *evm_per_symbol, double plot_constellation[][2], 
			    double &OFDMA_evm_measured, double *total_power_evm)
{
	double   * msr_in          = NULL;           
	double   * ref_in          = NULL;       
	double   * diff_fft_in     = NULL;    
	double   * mag_sqr         = NULL;        
	double   * mag_sqr_dbg     = NULL;         
	int      k;
	double    var_cart          [2];
	double    var_cart_ref      [2];

	int      index;
	double    scale;

	double    rms_ref;
	double    rms_msr;
	double    ratio_cart        [2];
	double    ratio_polar       [2];

	int      x1, x2;

	double    power_sum_dbg;
	double    correction_phase;
	double    real;
	double    imag;
	double    *complex_phase  = NULL;       
	double    *new_fft_in     = NULL;       
	double pilot_deg[OFDMA_N_sp];

	double    local_constellation[OFDMA_N_st][2]; 

	int i,j;
	double temp;


	msr_in = new double[OFDMA_Tx_sample_sz*2];
	ref_in = new double[OFDMA_Tx_sample_sz*2];
	diff_fft_in = new double[OFDMA_Tx_sample_sz*2];
	complex_phase = new double[OFDMA_Tx_sample_sz*2];
	new_fft_in = new double[OFDMA_Tx_sample_sz*2];

	mag_sqr_dbg = new double[OFDMA_Tx_sample_sz-1];
	mag_sqr = new double[OFDMA_N_st];

	LTXC::Cosmos::Math::InverseFft((std::complex<double>*)cmplx_fft_in, (std::complex<double>*)msr_in, in_size/2);
	LTXC::Cosmos::Math::InverseFft((std::complex<double>*)cmplx_fft_ref, (std::complex<double>*)ref_in, in_size/2);

	clearArray(pilot_deg, sizeof(pilot_deg));

	correction_phase = 0.0;

	for (k = 0; k< OFDMA_N_sp; k++)
	{
		index                   = pilot_ary [k][1];

		//     k = 1 index = 235 k = 2 index = 249  k = 3 index =   7  k = 4 index =  21  
		var_cart[0]                = cmplx_fft_in  [2*index];
		var_cart[1]                = cmplx_fft_in  [2*index+1];
		var_cart_ref[0]            = cmplx_fft_ref [2*index];
		var_cart_ref[1]            = cmplx_fft_ref [2*index+1];
		LTXC::Math::ComplexDivide ((std::complex<double>*)var_cart_ref, (std::complex<double>*)var_cart,(std::complex<double>*)ratio_cart, 1);

		//cartesian_to_polar
		ratio_polar[0]= sqrt(pow(ratio_cart[0],2)+ pow(ratio_cart[1],2));
		if (!ratio_cart[0] && !ratio_cart[1])
			ratio_polar[1]=0.0;
		else
			ratio_polar[1] = atan2(ratio_cart[1],ratio_cart[0])*RAD_TO_DEG;


		pilot_deg [k]           = ratio_polar[1];
		correction_phase        = correction_phase + ratio_polar[1];
	}
	correction_phase = correction_phase/static_cast<double>(OFDMA_N_sp);
	clearDoubleArray(complex_phase,OFDMA_Tx_sample_sz*2);

	real= static_cast<double>(cos(correction_phase*M_PI/180));
	imag=static_cast<double>(sin(static_cast<double>(correction_phase*M_PI/180)));
	//vp_set
	for (double* complex_phase_ = complex_phase; (complex_phase_ - complex_phase)<in_size;complex_phase_+=2)
	{
		*complex_phase_ = real;
		*(complex_phase_ + 1) = imag;
	}
	clearDoubleArray(new_fft_in,OFDMA_Tx_sample_sz*2);

	LTXC::Math::ComplexMultiply ((std::complex<double>*)cmplx_fft_in, (std::complex<double>*)complex_phase, (std::complex<double>*)new_fft_in, in_size/2);
	for (double* cmplx_fft_in_ = cmplx_fft_in, *new_fft_in_ = new_fft_in; 
		(new_fft_in_ - new_fft_in)<OFDMA_Tx_sample_sz*2; cmplx_fft_in_++, new_fft_in_++)
	{
		*cmplx_fft_in_ = *new_fft_in_;
	}

	LTXC::Cosmos::Math::InverseFft((std::complex<double>*)new_fft_in, (std::complex<double>*)msr_in, OFDMA_Tx_sample_sz);
// presision for msr_in is 1e-5	
	temp=0;
	for (double* msr_in_ = msr_in; (msr_in_ - msr_in) < OFDMA_Tx_sample_sz * 2; msr_in_++)
	{
		temp += *msr_in_ * (*msr_in_);
	}
	rms_msr = static_cast<double>(sqrt(static_cast<double>(temp)));
	temp=0;
	for (double* ref_in_ = ref_in; (ref_in_ - ref_in) < OFDMA_Tx_sample_sz * 2; ref_in_++)
	{
		temp += *ref_in_ * (*ref_in_);
	}
	rms_ref=sqrt(temp);
	scale = rms_ref/rms_msr;

	for (double* msr_in_ = msr_in; (msr_in_ - msr_in) < OFDMA_Tx_sample_sz * 2; msr_in_++)
	{
		*msr_in_= *msr_in_ * scale;
	}
	LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)msr_in, (std::complex<double>*)cmplx_fft_in, OFDMA_Tx_sample_sz);

	for (double* diff_fft_in_ = diff_fft_in, *cmplx_fft_ref_ = cmplx_fft_ref, *cmplx_fft_in_ = cmplx_fft_in;
		(diff_fft_in_ - diff_fft_in) < in_size; diff_fft_in_++, cmplx_fft_ref_++, cmplx_fft_in_++)
	{
		*diff_fft_in_ = (*cmplx_fft_ref_) - (*cmplx_fft_in_);
	}


	clearDoubleArray(mag_sqr,OFDMA_N_st);
	clearDoubleArray(mag_sqr_dbg,OFDMA_Tx_sample_sz-1);

	//vp_mgsq      --find magnitude.
	for (double* mag_sqr_dbg_ = mag_sqr_dbg, *diff_fft_in_2 = diff_fft_in + 2, *diff_fft_in_3 = diff_fft_in + 3;
		(mag_sqr_dbg_ - mag_sqr_dbg) < OFDMA_Tx_sample_sz-1; mag_sqr_dbg_++,diff_fft_in_2+=2,diff_fft_in_3+=2)
	{
		*mag_sqr_dbg_ = (*diff_fft_in_2 * (*diff_fft_in_2))+(*diff_fft_in_3 * (*diff_fft_in_3));
	}
	x1= sub_plus_pilot_ary[OFDMA_N_st-1][1]+1;	 // 26 + 1
	x2= sub_plus_pilot_ary[0][1]-1;		   // 229
	for (double* mag_sqr_dbg_ = mag_sqr_dbg + x1 - 1; (mag_sqr_dbg_ - mag_sqr_dbg - x1 + 1) < (x2 - x1); mag_sqr_dbg_++)
	{
		*mag_sqr_dbg_ = 0.0;
	}

	//vp_sum 
	power_sum_dbg=sum(mag_sqr_dbg,OFDMA_Tx_sample_sz-1);
	power_sum_dbg /= static_cast<double>(OFDMA_N_st);

	for (double* total_power_evm_ = total_power_evm; (total_power_evm_ - total_power_evm) < OFDMA_N_st; total_power_evm_++)
	{
		*total_power_evm_ = *total_power_evm_ + power_sum_dbg;
	}
	if (symbol_number == total_symbols)
	{
		OFDMA_evm_measured = sum(total_power_evm,OFDMA_N_st)/static_cast<double>(OFDMA_N_st)/static_cast<double>(total_symbols);
		OFDMA_evm_measured = sqrt(OFDMA_evm_measured)*100.0;  // percent    
		*evm_per_symbol = OFDMA_evm_measured;
	}
	else if ((symbol_number >0)&&(symbol_number<= total_symbols))
	{
		*evm_per_symbol = 100.0*sqrt(sum(total_power_evm,OFDMA_N_st)/static_cast<double>(OFDMA_N_st)/static_cast<double>(symbol_number-0));
	}
	// if plot constellation then
	for (k = 0; k<OFDMA_N_st; k++)
	{
		index                       =sub_plus_pilot_ary [k][1];
		local_constellation     [k][0] = cmplx_fft_in  [2*index];
		local_constellation     [k][1] = cmplx_fft_in  [2*index+1];
	}
	for (i=(symbol_number-1)*OFDMA_N_st,j=0; i<symbol_number*OFDMA_N_st; ++i, ++j)
	{
		plot_constellation[i][0] = local_constellation[j][0];
		plot_constellation[i][1] = local_constellation[j][1];
	}

	delete []msr_in;
	delete []ref_in;
	delete []diff_fft_in;
	delete []complex_phase;
	delete []new_fft_in;
	delete []mag_sqr_dbg;
	delete []mag_sqr;
}      


//-----------------------------------------------------------------------------
// 
// Inputs:
// in_ary - an array with time-domained measered data
// ref_ary - an array with reference time-domained waveform
// sample_rate - expression with the sample rate
// num_symbols - expression with the number of symbols in ref_ary
// 
// Outputs:
// constell - an array for constellation plot complex pairs. If NULL - does not calculated.
// 
// The function returns a scalar number that is an Error Vector Magnitude (EVM) of an 
// Orthogonal Frequency Division Multiplex (OFDM) modulated signal.
//
//-----------------------------------------------------------------------------

double LTXC::Evm::OfdmEvm(double* in_ary, const double* ref_ary, int in_size, double sample_rate, int num_symbols, double* constell)
{
	double   *ref_ary_fft    = new double[in_size];
	double   *in_ary_fft     = new double[in_size];
	double   *c              = new double[in_size];
	double   *x              = new double[in_size];
	double   *in_complex     = new double[2*in_size];
	double   *in_complex_bb  = new double[2*in_size];
	double   *ref_complex    = new double[2*in_size];
	double   *product        = new double[2*in_size];
	double   *cartesian      = new double[2*in_size];
	double   *ref_complex_bb = new double[2*in_size]; 
	double   *sum_iq         = new double[OFDMA_Tx_sample_sz*2];
	double   *ref_iq         = new double[OFDMA_Tx_sample_sz*2];
	double   *cmplx_fft_in   = new double[OFDMA_Tx_sample_sz*2];
	double   *cmplx_fft_ref  = new double[OFDMA_Tx_sample_sz*2];
	double   *mask_ary       = new double[OFDMA_Tx_sample_sz*2];
	double   *total_power_evm= new double[OFDMA_N_st];
	double   *evm_msr        = new double[LTXC::Evm::OFDMA_MAX_SYMBOL];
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
	int     elem        ;   
	double   temp            ;

	double   OFDMA_evm_measured = 0.0;

	double   plot_constellation[OFDMA_MAX_SYMBOL*OFDMA_N_st][2];
	double   *chan_freq_resp_cmplx = new double[2*OFDMA_Tx_sample_sz ];
	double   *sum_iq_1    = new double[OFDMA_Tx_sample_sz*2];
	double   *sum_iq_2    = new double[OFDMA_Tx_sample_sz*2];
	double   *sum_iq_cfft = new double[OFDMA_Tx_sample_sz*2];
	double   *ref_iq_cfft = new double[OFDMA_Tx_sample_sz*2];
	double   *corr_iq     = new double[OFDMA_Tx_sample_sz*2];

	OFDMA_do_stuff_once();

	clearDoubleArray(ref_complex,in_size*2);
	clearDoubleArray(product,in_size*2);

	copyVector(ref_ary,0,1,ref_complex,0,2,in_size);

	LTXC::Math::ComplexMultiply((std::complex<double>*)ref_complex, (std::complex<double>*)complex_carrier_bb, (std::complex<double>*)product, in_size);
	LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)product , (std::complex<double>*)cartesian, in_size);
	c_bin = in_size/4;
	start_index = 2*c_bin;
	stop_index = 2*in_size -2*c_bin;
	for (double* cartesian_ = cartesian + start_index; (cartesian_ - cartesian - start_index) < (stop_index - start_index); cartesian_++)
	{
		*cartesian_ = 0.0;
	}

	LTXC::Cosmos::Math::InverseFft((std::complex<double>*)cartesian, (std::complex<double>*)ref_complex_bb, in_size);

	for (double* ref_complex_bb_ = ref_complex_bb; (ref_complex_bb_ - ref_complex_bb) < in_size * 2; ref_complex_bb_++)
	{
		*ref_complex_bb_ *= 2.0;
	}
	LTXC::Cosmos::Math::ScaledFft(ref_ary, ref_ary_fft, in_size);

	//vp_neg 
	for (int i=0; i<((in_size/2)-1); ++i)
		ref_ary_fft[3+(i*2)]=-ref_ary_fft[3+(i*2)];

	LTXC::Cosmos::Math::ScaledFft(in_ary, in_ary_fft, in_size);
	in_ary_fft [1] = 0.0;	 // remove nyquist signal
	clearDoubleArray(c,in_size);

	LTXC::Math::ComplexMultiply ((std::complex<double>*)&ref_ary_fft[2], (std::complex<double>*)&in_ary_fft[2], (std::complex<double>*)&c[2], in_size/2-1);
	LTXC::Cosmos::Math::InverseFft(c, c, in_size);

	//vp_abs 
	for (double* c_ = c; (c_ - c) < in_size; c_++)
	{
		*c_=fabs(*c_);
	}
	clearDoubleArray(in_complex,in_size*2);
	for (double* in_complex_ = in_complex, *in_ary_ = (double*)in_ary; (in_complex_ - in_complex)<in_size; in_complex_++, in_ary_++)
	{
		*in_complex_= *in_ary_;
		*(in_complex_ + in_size) = *in_ary_;
	}

	//vp_maxi 
	position=0;
	temp=c[0];
	for (double* c_ = c; (c_ - c) < in_size; c_++)
	{
		if (*c_ > temp)
		{
			temp = *c_;
			position = (c_ - c);
		}
	}
	for (double *in_complex_ = in_complex + position+1, *in_ary_ = in_ary; 
		/*(in_complex_ - (in_complex + position+1)) < position+in_size+1;*/ 
		(in_ary_ - in_ary) < in_size;
		in_ary_++, in_complex_++)
	{
		*in_ary_ = *in_complex_;
	}
	if (OFDMA_ARY_SZ<in_size) //JPK: Note, OFDMA_ARY_SZ is made large enough for 95 sym max
		elem=OFDMA_ARY_SZ;
	else
		elem=in_size;

	for (double* x_ = x, *in_ary_ = in_ary; (x_ - x) < elem; x_++, in_ary_++)
	{
		*x_ = *in_ary_;
	}

	clearDoubleArray(in_complex,elem*2);
	clearDoubleArray(in_complex_bb,elem*2);
	copyVector (x, 0, 1, in_complex,  0, 2, elem);
	clearDoubleArray(product,elem*2);

	LTXC::Math::ComplexMultiply ((std::complex<double>*)in_complex, (std::complex<double>*)complex_carrier_bb, (std::complex<double>*)product, elem);
	LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)product, (std::complex<double>*)cartesian, elem);

	c_bin        = elem/4/2;
	start_index  = 2*c_bin+1;
	stop_index   = 2*elem -2*c_bin;
	for (double* cartesian_ = cartesian + start_index-1, i = start_index-1; i < stop_index; cartesian_++, ++i)
	{
		*cartesian_ = 0.0;
	}
	//cartesian [1:2] = 0.0
	LTXC::Cosmos::Math::InverseFft((std::complex<double>*)cartesian, (std::complex<double>*)in_complex_bb, elem);
	for (double* in_complex_bb_ = in_complex_bb; (in_complex_bb_ - in_complex_bb)<elem*2; in_complex_bb_++)
	{
		*in_complex_bb_ *= 2.0;
	}

	start_index = 2*(768)+1;
	stop_index  = start_index+2*OFDMA_Tx_sample_sz-1;
	for (double* sum_iq_1_ = sum_iq_1, *in_complex_bb_ = in_complex_bb + start_index-1; 
		(sum_iq_1_ - sum_iq_1) < (stop_index-start_index+1); sum_iq_1_++,in_complex_bb_++)
	{
		*sum_iq_1_= *in_complex_bb_;
	}

	start_index = 2*(1024)+1;
	stop_index  = start_index+2*OFDMA_Tx_sample_sz-1;
	for (double* sum_iq_2_ = sum_iq_2, *in_complex_bb_ = in_complex_bb + start_index-1;
		(sum_iq_2_ - sum_iq_2)<(stop_index-start_index+1); sum_iq_2_++,in_complex_bb_++)
	{
		*sum_iq_2_= *in_complex_bb_;
	}
	for (double* sum_iq_ = sum_iq, *sum_iq_1_ = sum_iq_1, *sum_iq_2_ = sum_iq_2;
		(sum_iq_ - sum_iq) < OFDMA_Tx_sample_sz*2;
		sum_iq_++, sum_iq_1_++, sum_iq_2_++)
	{
		*sum_iq_ = 0.5*(*sum_iq_1_ + *sum_iq_2_);
	}
	id_start_index = 2*(768)+1;
	id_stop_index  = id_start_index+2*OFDMA_Tx_sample_sz-1;

	for (double* ref_iq_ = ref_iq, *ref_complex_bb_ = ref_complex_bb + id_start_index-1;
		(ref_iq_ - ref_iq)<(id_stop_index-id_start_index+1); ref_iq_++,ref_complex_bb_++)
	{
		*ref_iq_ = *ref_complex_bb_;
	}

	LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)ref_iq, (std::complex<double>*)ref_iq_cfft, OFDMA_Tx_sample_sz);
	LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)sum_iq, (std::complex<double>*)sum_iq_cfft, OFDMA_Tx_sample_sz);

	clearDoubleArray(mask_ary,OFDMA_Tx_sample_sz*2);
	clearDoubleArray(chan_freq_resp_cmplx,2*OFDMA_Tx_sample_sz);

	LTXC::Math::ComplexDivide ((std::complex<double>*)ref_iq_cfft, (std::complex<double>*)sum_iq_cfft, (std::complex<double>*)chan_freq_resp_cmplx, 27);
	LTXC::Math::ComplexDivide ((std::complex<double>*)&ref_iq_cfft[2*OFDMA_Tx_sample_sz-2*26], (std::complex<double>*)&sum_iq_cfft[2*OFDMA_Tx_sample_sz-2*26], 
							   (std::complex<double>*)&chan_freq_resp_cmplx[2*OFDMA_Tx_sample_sz-2*26], 26);


	if (num_symbols > OFDMA_MAX_SYMBOL)
		num_symbols = OFDMA_MAX_SYMBOL;		  // legacy code.

	num_blocks  = num_symbols;

	clearDoubleArray(evm_msr,OFDMA_MAX_SYMBOL);	 //This is fine
	index = 2*(OFDMA_data_start-1)+1;

	for (int i=0; i<num_symbols*OFDMA_N_st; ++i)
	{
		plot_constellation[i][0]  = -1.0;
		plot_constellation[i][1]  = -1.0;
	}

	clearDoubleArray(total_power_evm,OFDMA_N_st);

	for (m = 1; m<= num_blocks; m++)
	{
		start_index = index       + (m-1)*2*OFDMA_T_symbol_sz; 
		stop_index  = start_index + 2*OFDMA_Tx_sample_sz-1;
		for (double *sum_iq_ = sum_iq, *ref_iq_ = ref_iq, *in_complex_bb_ = in_complex_bb + start_index-1, *ref_complex_bb_ = ref_complex_bb + start_index-1;
			(sum_iq_ - sum_iq)<(stop_index-start_index+1);
			sum_iq_++, ref_iq_++, in_complex_bb_++, ref_complex_bb_++)
		{
			*sum_iq_ = *in_complex_bb_;
			*ref_iq_ = *ref_complex_bb_;
		}

		LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)sum_iq, (std::complex<double>*)sum_iq_cfft, OFDMA_Tx_sample_sz);
		LTXC::Cosmos::Math::ScaledFft((std::complex<double>*)ref_iq, (std::complex<double>*)ref_iq_cfft, OFDMA_Tx_sample_sz);

		num_bins= OFDMA_Tx_sample_sz-1;

		clearDoubleArray(corr_iq,OFDMA_Tx_sample_sz*2);
		LTXC::Math::ComplexMultiply ((std::complex<double>*)&sum_iq_cfft[2], (std::complex<double>*)&chan_freq_resp_cmplx[2], (std::complex<double>*)&corr_iq[2], num_bins);
		for (double* cmplx_fft_in_ = cmplx_fft_in, *cmplx_fft_ref_ = cmplx_fft_ref, *corr_iq_ = corr_iq, *ref_iq_cfft_ = ref_iq_cfft;
			(cmplx_fft_in_ - cmplx_fft_in)<OFDMA_Tx_sample_sz*2; cmplx_fft_in_++, cmplx_fft_ref_++, corr_iq_++, ref_iq_cfft_++)
		{
			*cmplx_fft_in_= *corr_iq_ * static_cast<double>(static_cast<double>(OFDMA_Tx_sample_sz)/4.0);
			*cmplx_fft_ref_= *ref_iq_cfft_ * static_cast<double>(static_cast<double>(OFDMA_Tx_sample_sz)/4.0);
		}
		symbol_number = m;
		OFDMA_calc_evm (cmplx_fft_in, OFDMA_Tx_sample_sz*2,cmplx_fft_ref, symbol_number,num_symbols,
				&evm_msr[symbol_number-1],plot_constellation,
				OFDMA_evm_measured, total_power_evm);
	}

	if (constell)
	{
		for (int i=0, k=0; k < ((2* num_symbols *OFDMA_N_st) -1); ++i, k+=2)
		{
			constell[k] = plot_constellation[i][0];
			constell[k+1] = plot_constellation[i][1];
		} 
	}

	delete []ref_ary_fft;
	delete []in_ary_fft;
	delete []c;
	delete []x;
	delete []in_complex;
	delete []in_complex_bb;
	delete []ref_complex;
	delete []product;
	delete []cartesian;
	delete []ref_complex_bb;
	delete []cmplx_fft_in;
	delete []cmplx_fft_ref;
	delete []mask_ary;
	delete []sum_iq;
	delete []ref_iq;
	delete []total_power_evm;
	delete []evm_msr;
	delete []chan_freq_resp_cmplx;
	delete []sum_iq_1;
	delete []sum_iq_2;
	delete []sum_iq_cfft;
	delete []ref_iq_cfft;
	delete []corr_iq;

	return OFDMA_evm_measured;
}

