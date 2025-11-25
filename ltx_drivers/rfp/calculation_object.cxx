//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// calculation_object.hxx  --  Calculations for the rfp on calibrated,
//                             measured data.
// 
//////////////////////////////////////////////////////////////////////

#include "rfp_std_lib_includes.h"
#include "include/ltx_std.h"
#include "include/tm_dsp_lib.ph"
#include "include/rfp.h"
#include "resbw_mode_tab.hxx"
#include "calculation_object.hxx"
#include "rfp_util.hxx"
#include "rfp_complex_math.hxx"

const FLOAT ONE_OVER_SQRT_2 = 0.70710678118654752440;

FLOAT *global_windows[MAX_HEAD_NUM][NUM_RFP_FILTER_WINDOWS];
FLOAT scratch_arr[RFP_MAX_SAMPLES];
FLOAT global_1p_m[RFP_MAX_ONEPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM];
FLOAT global_2p_m[RFP_MAX_TWOPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM];
RFP_LOCAL_VAR global_scratch;

PRIVATE FLOAT get_init_window_value ( RFP_FILTER_WINDOW win, LWORD max_pts, LWORD pt )
    {
    FLOAT coeff_dc    = 0.0;
    FLOAT coeff_fund  = 0.0;
    FLOAT coeff_harm2 = 0.0;
    FLOAT coeff_harm3 = 0.0;
    FLOAT pi_2n_div_N = (2.0 * RFP_PI * (FLOAT)pt) / ((FLOAT)max_pts);
    FLOAT ans;
        
    switch ( (RFP_FILTER_WINDOW) win )
        {
        case RFP_HANNING         :
            coeff_dc    =  +0.5;
            coeff_fund  =  -0.5;
            break;
        case RFP_HAMMING         :
            coeff_dc    =  +0.54;
            coeff_fund  =  -0.46;
            break;
        case RFP_BLACKMAN        :
            coeff_dc    =  +0.42;
            coeff_fund  =  -0.50;
            coeff_harm2 =  +0.08;
            break;
        case RFP_BLACKMAN_3_TERM :
            coeff_dc    =  +0.42323;
            coeff_fund  =  -0.49755;
            coeff_harm2 =  +0.07922;
            break;
        case RFP_BLACKMAN_4_TERM : 
            coeff_dc    =  +0.35875;
            coeff_fund  =  -0.48829;
            coeff_harm2 =  +0.14128;
            coeff_harm3 =  -0.01168;
            break;
        case RFP_ROSENFELD       :
            coeff_dc    =  +0.7236;
            coeff_fund  =  -0.9496;
            coeff_harm2 =  +0.2260;
            break;
        default :
            coeff_dc    = 1.0;
            break;
        }
    
    ans = coeff_dc +
          (coeff_fund  * cos(pi_2n_div_N)     ) +
          (coeff_harm2 * cos(pi_2n_div_N * 2) ) +
          (coeff_harm3 * cos(pi_2n_div_N * 3) ) ;

    return ans;
    }

LWORD RFP_CALCULATION_OBJECT::store_state   ( LWORD ss )
    {
    LWORD temp;
    temp = ss;
    return STS_OK;
    }
    
LWORD RFP_CALCULATION_OBJECT::restore_state ( LWORD ss )
    {
    LWORD temp;
    temp =ss;
    return STS_OK;
    }
    
LWORD RFP_CALCULATION_OBJECT::init ( TEXT *name, LWORD ss )
    {
    LWORD sts = STS_OK;
    LWORD n;
    LWORD win;
    LWORD hd_idx;
    LWORD hd;

    // First initialize the base object.
    RFP_BASE_OBJECT::init ( name, ss );

    // Create & Initialize the data windows
    for ( hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++ )
        {
        hd = hd_idx+1;
        for ( win = 0; win < NUM_RFP_FILTER_WINDOWS; win++ )
            {
            if ( (1 == hd) || (IS_USER_WINDOW(win)) )
                {
                // Create the window
                global_windows[hd_idx][win] = new FLOAT[RFP_MAX_SAMPLES];
                assert ( NULL != global_windows[hd_idx][win] );
                
                // Get the windowing array for this window
                for ( n = 0; n < RFP_MAX_SAMPLES; n++ )
                    {
                    scratch_arr[n] = get_init_window_value ( (RFP_FILTER_WINDOW)win,
                                                             RFP_MAX_SAMPLES, n );
                    }
                load_window_data ( hd, scratch_arr, (RFP_FILTER_WINDOW)win );
                }
            else  // Just point this window at a previously defined window.
                {
                global_windows[hd_idx][win] = global_windows[0][win];
                }
            }
        }
    return sts;
    }
    
LWORD RFP_CALCULATION_OBJECT::init_hw ( VOID )
    {
    LWORD sts = STS_OK;
    return sts;
    }

LWORD RFP_CALCULATION_OBJECT::calc_scalar_level ( RFP_LOCAL_VAR *var, RFP_LEVEL_CALCS calc, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    switch (calc)
        {
        case RFP_LEVEL:
        case RFP_DBMLEVEL:
        case RFP_WATTLEVEL:
            sts = get_rfp_scalar_level ( var, ans );
            break;
        case RFP_TOTAL_RMS:
        case RFP_TOTAL_RMS_DBM:
        case RFP_TOTAL_RMS_WATTS:
            sts = get_total_rms ( var, &ans[0] );
            ans[1] = 0.0;  // no imaginary components for rms
            break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_SETUP_DISAGREE);
            break;
        }

    return sts;
    }
    
LWORD RFP_CALCULATION_OBJECT::calc_scalar_units ( RFP_LEVEL_CALCS calc,
                                                  FLOAT input, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    switch (calc)
        {
        // Voltage
        case RFP_LEVEL:
        case RFP_TOTAL_RMS:
            *ans = input;
            break;
        case RFP_DBMLEVEL:
        case RFP_TOTAL_RMS_DBM:
            *ans = voltsToDbm ( input );
            break;
        case RFP_WATTLEVEL:
        case RFP_TOTAL_RMS_WATTS:
            *ans = voltsToWatts ( input );
            break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_SETUP_DISAGREE);
            break;
        }

    return sts;
    }
    
LWORD RFP_CALCULATION_OBJECT::get_rfp_scalar_level ( RFP_LOCAL_VAR *var, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    switch ( global_resbw_tab.get_dsp_func(var->resbw) )
        {
        // We convert from peak Voltage to rms for this
        case RFP_FFT:
        case RFP_FSVM:
            sts = get_rfp_fvm ( var, ans );
            if ( STS_OK == sts ) ans[0] *= ONE_OVER_SQRT_2;
            if ( STS_OK == sts ) ans[1] *= ONE_OVER_SQRT_2;
            break;
        case RFP_RMS:
            sts_fail ( &sts, __FILE__, __LINE__, RFP_FVM_ILLEGAL_FOR_THIS_RESBW);
            break;
        default:
            sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_SETUP_DISAGREE);
        }
    return sts;
    }

LWORD RFP_CALCULATION_OBJECT:: calc_spectrum ( RFP_LOCAL_VAR *var, RFP_LEVEL_CALCS calc,
                      FLOAT *out_data, LWORD *data_pts )
    {
    LWORD i;
    LWORD sts = STS_OK;
    if ( RFP_RMS == (DSP_MEASUREMENT_TYPE)global_resbw_tab.get_dsp_func (var->resbw) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_FVM_ILLEGAL_FOR_THIS_RESBW);
        }
    else
        {
        switch (calc)
            {
            case RFP_SPECTRUM:
                if ( RFP_FFT ==  (DSP_MEASUREMENT_TYPE)global_resbw_tab.get_dsp_func(var->resbw ) )
                    {
                    sts = get_rfp_fft ( var, out_data, data_pts  ); // no-op?
                    }
                else
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_FFT_BAD_LENGTH);
                    // sts = get_rfp_fsvm ( var, out_data, data_pts );
                    }
                break;
            case RFP_MAG_SPECTRUM:
            case RFP_DBM_MAG_SPECTRUM:
            case RFP_WATTS_MAG_SPECTRUM:
                if ( RFP_FFT == (DSP_MEASUREMENT_TYPE)global_resbw_tab.get_dsp_func(var->resbw ) )
                    {
                    sts = get_rfp_pow_fft ( var, out_data, data_pts );  //Something else entirely
                    }
                else
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFP_FFT_BAD_LENGTH);
                    // sts = get_rfp_pow_fsvm ( var, out_data, data_pts );
                    }
                
                // Convert level to rms
                if ( STS_OK == sts )
                    {
                    for ( i = 0; i < *data_pts; i++ )   out_data[i] *= ONE_OVER_SQRT_2;

                    if ( (RFP_DBM_MAG_SPECTRUM == calc) && (STS_OK == sts) )
                        {
                        // Convert level to dbm
                        for ( i = 0; i < *data_pts; i++ )   out_data[i] = voltsToDbm ( out_data[i] );
                        }
                    else if ( (RFP_WATTS_MAG_SPECTRUM == calc) && (STS_OK == sts) )
                        {
                        // Convert level to watts
                        for ( i = 0; i < *data_pts; i++ )  out_data[i] = voltsToWatts ( out_data[i] );
                        }
                    }
                break;
            default:
                sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_SETUP_DISAGREE);
                break;
            }
        }
    return sts;
    }
    

/*-h-  LWORD get_total_rms ( RFP_LOCAL_VAR *var, FLOAT *total_rms ) 
 * 
 *       *var       - The local var input
 *       *total_rms - The answer output
 *
 *  This calculates the total rms.
 */
LWORD RFP_CALCULATION_OBJECT::get_total_rms ( RFP_LOCAL_VAR *var, FLOAT *total_rms )
    {
    LWORD sts = STS_OK;
    WORD  i;
    FLOAT tot_avg;
    FLOAT tot_sum;
    FLOAT ac_component;
    FLOAT ac_sqr_sum;

    // First get the average, which corresponds to the dc component.
    tot_sum = 0.0;
    for ( i = 0; i < var->meas_samp; i++ )
        {
        tot_sum += var->meas_data[i];
        }
    tot_avg = tot_sum / FLOAT(var->meas_samp);

    // Now, get the total rms by taking the root mean square
    ac_sqr_sum = 0.0;
    for ( i = 0; i < var->meas_samp; i++ )
        {
        ac_component = var->meas_data[i] - tot_avg;
        ac_sqr_sum  += (ac_component * ac_component);
        }
    *total_rms = sqrt ( ac_sqr_sum / FLOAT(var->meas_samp) );
    
    return sts;
    }

/*-h-  LWORD get_rfp_fvm ( RFP_LOCAL_VAR *var, FLOAT *ans ) 
 * 
 *       *var - The local variable input
 *       *ans - The float output
 *
 *  This function takes advantage of the cached sin-cos arrays
 *  in the resbw table to very quickly calculate the level.
 */
LWORD RFP_CALCULATION_OBJECT::get_rfp_fvm ( RFP_LOCAL_VAR *var, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    global_resbw_tab.get_fvm ( var->resbw, var->meas_data, ans );
    return sts;
    }

/*-h-  LWORD get_rfp_fft ( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts ) 
 * 
 *       *in_var   - Takes a local variable input
 *       *out_data - The outgoing data array
 *       data_pts  - The number of data pts out
 *  This calculates the fft of the input array.
 */
LWORD RFP_CALCULATION_OBJECT::get_rfp_fft ( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  )
    {
    LWORD sts = STS_OK;
    
    // As far as I can tell, this function takes an array in, and returns
    // the result in the same array.  The code to do so is pretty cryptic.
    // First copy the data into out_var so the original data is not
    // corrupted and do the fft on the scratch array.
    *data_pts = in_var->meas_samp;
    memcpy ( out_data, in_var->meas_data, in_var->meas_samp * sizeof(FLOAT) );
    tm_flt_fft ( out_data, (INT)in_var->meas_samp );
    return sts;
    }

LWORD RFP_CALCULATION_OBJECT::get_rfp_pow_fft ( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  )
    {
    LWORD sts = STS_OK;
    LWORD   i, pfft_start_idx;
    
    // As far as I can tell, this function takes an array in, and returns
    // the result in the same array.  The code to do so is pretty cryptic.
    // First copy the data into out_var so the original data is not
    // corrupted and do the fft on the scratch array.
    *data_pts      = 1 + (in_var->meas_samp / 2);
    pfft_start_idx = (in_var->meas_samp / 2) - 1;
    memcpy ( out_data, in_var->meas_data, in_var->meas_samp * sizeof(FLOAT) );
    pfft_r_f ( out_data, (INT)in_var->meas_samp, YES );
    for (i = 0; i < *data_pts; i++)
        {
        // We can do this since we are basically copying the tail data
        // to the head of the array.
        out_data[i] = out_data[pfft_start_idx + i];
        }
    return sts;
    }

LWORD RFP_CALCULATION_OBJECT::get_rfp_fsvm ( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  )
    {
    LWORD sts = STS_OK;
    *data_pts = in_var->meas_samp;
    RFP_LOCAL_VAR *_var; FLOAT *_data;
    _var = in_var;  _data = out_data;
#ifdef WAIT_FOR_MORE_INFO
    INT harmonic;
    for ( LWORD i = 0; i < in_var->meas_samp; i = i + 2 )
        {
        harmonic = 
        tm_flt_fvm(in_var->meas_data, out_data, in_var->meas_samp, INT harmonic);
        }
#endif
    return sts;
    }

LWORD RFP_CALCULATION_OBJECT::oneport_vector_calc ( FLOAT cmplx[2], 
                                RFP_LEVEL_CALCS calc, FLOAT ans[2] )
    {
    LWORD sts = STS_OK;
    FLOAT mag;
    FLOAT phase;
    if ( STS_OK == sts )
        {
        switch (calc)
            {
            case RFP_REFLECTION_COEFF:
                ans[RFP_COS_IDX] = cmplx[RFP_COS_IDX];
                ans[RFP_SIN_IDX] = cmplx[RFP_SIN_IDX];
                break;
            case RFP_REFLECTION_COEFF_POLAR:
            case RFP_REFLECTION_COEFF_LOGPOLAR:
            case RFP_RETURN_LOSS_CALC:
            case RFP_VSWR:
                mag = (FLOAT) sqrt ( (cmplx[RFP_COS_IDX] * cmplx[RFP_COS_IDX]) +
                                     (cmplx[RFP_SIN_IDX] * cmplx[RFP_SIN_IDX]) );
                // Note that 0 < mag < 1, since 0 would be a perfect match, and 1 would
                // be a perfect reflection.  If mag is outside this range, set it
                // inside the range so a segfault doesn't occur
                if      ( 0.0 >= mag ) mag = 0.000000000001;
                else if ( 1.0 <= mag ) mag = 0.999999999999;

                phase  = (FLOAT) atan2 ( cmplx[RFP_SIN_IDX], cmplx[RFP_COS_IDX] );
                ans[1] = (180 * phase) / RFP_PI ;
                if      ( RFP_REFLECTION_COEFF_POLAR    == calc )  ans[0] = mag;
                else if ( RFP_REFLECTION_COEFF_LOGPOLAR == calc )  ans[0] = 20 * log10( mag );
                else if ( RFP_RETURN_LOSS_CALC          == calc )  ans[0] = -20 * log10( mag );
                else if ( RFP_VSWR                      == calc )  ans[0] = (1+mag)/(1-mag);
                break;
            default:
                sts_fail ( &sts, __FILE__, __LINE__, RFP_MEAS_AND_MEAS_SETUP_DISAGREE);
                break;
            }
        }

    return sts;
    }
    
/*-h- LWORD oneport_vector ( RFP_LOCAL_VAR *inc, RFP_LOCAL_VAR *ref, FLOAT *ans ) 
 * 
 *       *inc - The incident data
 *       *ref - The reflected data
 *       *ans - The answer
 *
 *  Returns the reflection coefficient in the form A + Bj, where A = ans[0],
 *  and B = ans[1].
 */
LWORD RFP_CALCULATION_OBJECT::oneport_vector ( RFP_LOCAL_VAR *inc, RFP_LOCAL_VAR *ref, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    
    global_resbw_tab.get_fvm ( inc->resbw, inc->meas_data, global_1p_m[0] );
    global_resbw_tab.get_fvm ( ref->resbw, ref->meas_data, global_1p_m[1] );

    /* Divide reflected by incident */
    sts = complex_divide ( global_1p_m[1], global_1p_m[0], ans );

    return sts;
    }


/*-h-  LWORD twoport_vector ( RFP_LOCAL_VAR *m1, RFP_LOCAL_VAR *m2,
 *   RFP_LOCAL_VAR *m3, RFP_LOCAL_VAR *m4, RFP_LOCAL_VAR *m5,
 *   RFP_LOCAL_VAR *m6, RFP_LOCAL_VAR *m7, RFP_LOCAL_VAR *m8, RFP_LEVEL_CALCS calc, WORD flags, FLOAT ans[2][2][2] ) 
 * 
 *       *m1 - m8     - The measure data
 *       calc         - The calc type
 *       ans[2][2][2] - The answer to pass out
 *
 *  Returns a twoport vector result.
 */
LWORD RFP_CALCULATION_OBJECT::twoport_vector ( RFP_LOCAL_VAR *m1, RFP_LOCAL_VAR *m2,
                       RFP_LOCAL_VAR *m3, RFP_LOCAL_VAR *m4,
                       RFP_LOCAL_VAR *m5, RFP_LOCAL_VAR *m6,
                       RFP_LOCAL_VAR *m7, RFP_LOCAL_VAR *m8,
                       FLOAT ans[2][2][2] )
    {
    RFP_LOCAL_VAR *m_input[8] = { m1, m2, m3, m4, m5, m6, m7, m8 };
    FLOAT  denom[RE_AND_IM];
    FLOAT  numer[RE_AND_IM];
    FLOAT  tmp1[RE_AND_IM];
    FLOAT  tmp2[RE_AND_IM];
    LWORD  sts = STS_OK;
    LWORD  i;

    // Process the fvms to turn the data into 8 complex floats
    for ( i = 0; i < 8; i++ )
        {
        global_resbw_tab.get_fvm ( m_input[i]->resbw, m_input[i]->meas_data,
                                   global_2p_m[i] );
        }

    //#define SIMPLE_COEFFS
#ifdef SIMPLE_COEFFS
    // Get S11
    if ( STS_OK == sts ) sts = complex_divide   (global_2p_m[5], global_2p_m[4], ans[0][0]);

    // Get S21
    if ( STS_OK == sts ) sts = complex_divide   (global_2p_m[7], global_2p_m[4], ans[1][0]);

    // Get S12
    if ( STS_OK == sts ) sts = complex_divide   (global_2p_m[0], global_2p_m[3], ans[0][1]);

    // Get S22
    if ( STS_OK == sts ) sts = complex_divide   (global_2p_m[2], global_2p_m[3], ans[1][1]);
#else
    // Get the common denominator
    if ( STS_OK == sts ) sts =  complex_multiply ( global_2p_m[3], global_2p_m[4], tmp1 );
    if ( STS_OK == sts ) sts =  complex_multiply ( global_2p_m[1], global_2p_m[6], tmp2 );
    if ( STS_OK == sts ) sts =  complex_subtract ( tmp1, tmp2, denom  );

    // Get S11
    if ( STS_OK == sts ) sts = complex_multiply (global_2p_m[3], global_2p_m[5], tmp1);
    if ( STS_OK == sts ) sts = complex_multiply (global_2p_m[0], global_2p_m[6], tmp2);
    if ( STS_OK == sts ) sts = complex_subtract (tmp1, tmp2, numer);
    if ( STS_OK == sts ) sts = complex_divide   (numer, denom, ans[0][0]);

    // Get S21
    if ( STS_OK == sts ) sts = complex_multiply (global_2p_m[3], global_2p_m[7], tmp1);
    if ( STS_OK == sts ) sts = complex_multiply (global_2p_m[2], global_2p_m[6], tmp2);
    if ( STS_OK == sts ) sts = complex_subtract (tmp1, tmp2, numer);
    if ( STS_OK == sts ) sts = complex_divide   (numer, denom, ans[1][0]);

    // Get S12
    if ( STS_OK == sts ) sts = complex_multiply (global_2p_m[0], global_2p_m[4], tmp1);
    if ( STS_OK == sts ) sts = complex_multiply (global_2p_m[1], global_2p_m[5], tmp2);
    if ( STS_OK == sts ) sts = complex_subtract (tmp1, tmp2, numer);
    if ( STS_OK == sts ) sts = complex_divide   (numer, denom, ans[0][1]);

    // Get S22
    if ( STS_OK == sts ) sts = complex_multiply (global_2p_m[2], global_2p_m[4], tmp1);
    if ( STS_OK == sts ) sts = complex_multiply (global_2p_m[1], global_2p_m[7], tmp2);
    if ( STS_OK == sts ) sts = complex_subtract (tmp1, tmp2, numer);
    if ( STS_OK == sts ) sts = complex_divide   (numer, denom, ans[1][1]);
#endif // SIMPLE_COEFFS
    return sts;
    }

LWORD RFP_CALCULATION_OBJECT::twoport_vector_calc(RFP_LEVEL_CALCS calc, WORD flags, FLOAT ans[2][2][2])
    {
    LWORD  sts = STS_OK;
    FLOAT  phase;
    FLOAT  mag;
    LWORD i,j;

    if ( STS_OK == sts )
        {
        if ( (flags & FL_POLAR) || (flags & FL_LOGPOLAR) )
            {
            for ( i=0; i<2; i++ )
                {
                for ( j=0; j<2; j++ )
                    {
                    mag = (FLOAT) sqrt ( (ans[i][j][0] * ans[i][j][0]) +
                                         (ans[i][j][1] * ans[i][j][1]) );
                    //  Where ans(real,imag)   imag          real
                    phase  = (FLOAT) atan2 ( ans[i][j][1], ans[i][j][0] );
                    ans[i][j][1] = (180 * phase) / RFP_PI ;
                    if ( flags & FL_POLAR )  ans[i][j][0] = mag;
                    else /* LOGPOLAR*/       ans[i][j][0] = 20 * log10( mag );
                    }
                }
            }
        else if ( flags & FL_CARTESIAN ) /* leave alone */;
        else    sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        }
    
    if ( STS_OK == sts )
        {
        if      ( RFP_SCATTER_PARAM      == calc ) ;
        else if ( RFP_TRANSMISSION_PARAM == calc ) ;
        else
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            }
        }

    return sts;
    }
   
    
LWORD RFP_CALCULATION_OBJECT::get_rfp_pow_fsvm( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  )
    {
    LWORD sts = STS_OK;
    RFP_LOCAL_VAR *_var; FLOAT *_data; LWORD *_pts;
    _var = in_var; _data = out_data; _pts = data_pts;
    return sts;
    }

/*-h-  LWORD calc_freq_offset ( RFP_LOCAL_VAR *var, DOUBLE *ans, FLOAT *volts ) 
 * 
 *       *var   - The incoming variable
 *       *ans   - The frequency offset from the LO as calculated
 *       *volts - The RMS voltage level of the top frequency bins
 *
 *  This function calculates a frequency offset from LO and a voltage level (rms) at that
 *  frequency.  
 */
LWORD RFP_CALCULATION_OBJECT::calc_freq_offset ( RFP_LOCAL_VAR *var, DOUBLE *ans, FLOAT *volts )
    {
    LWORD sts = STS_OK;
    RFP_LOCAL_VAR *scratch;
    LWORD          num_pts;
    LWORD          i;
    FLOAT          max_val;
    LWORD          max_idx;
    LWORD          idx_from_end;

    scratch = &global_scratch;

    // Copy the incoming data to scratch, and make it a power of 2
    *scratch = *var;
    scratch->meas_samp = get_nearest_power_of_n_below ( scratch->meas_samp, 2 );
    
    // Apply the window to the data
    sts = apply_window_to_data ( RFP_ROSENFELD, scratch );
    if ( STS_OK != sts ) return sts;

    // Get the mag-fft
    sts = get_rfp_pow_fft ( scratch, scratch_arr, &num_pts );
    if ( STS_OK != sts ) return sts;

    // Convert levels to rms
    for ( i = 0; i < num_pts; i++ )  scratch_arr[i] *= ONE_OVER_SQRT_2;

    // Find the max bin index
    max_val = 0.0;
    max_idx = 0;
    for ( i = 0; i < num_pts; i++ )
        {
        if ( scratch_arr[i] > max_val )
            {
            max_val = scratch_arr[i];
            max_idx = i;
            }
        }
    // Get the distance from either end of the array
    if ( max_idx > num_pts/2 ) idx_from_end = (num_pts-1) - max_idx;
    else                       idx_from_end = max_idx;

    // Taken directly from Cadence code.  This is supposed to be some sort
    // of algebraic interpolation of the dsp bin.
    FLOAT work_var1;
    FLOAT work_var2;
    FLOAT msr_harm ;
    DOUBLE hz_per_bin;
    
    if ( idx_from_end < 2 ) work_var2 = 0.0;
    else work_var2 = 0.475 * (scratch_arr[max_idx+2] - scratch_arr[max_idx-2]);

    if ( idx_from_end < 1 ) work_var1 = 0.0;
    else work_var1 = (scratch_arr[max_idx+1] - scratch_arr[max_idx-1]);
    
    msr_harm   = (FLOAT)(max_idx) + ( ((work_var1-work_var2)*1.22453)/max_val );
    hz_per_bin = global_resbw_tab.get_samp_freq(scratch->resbw) / DOUBLE(scratch->meas_samp);
    *ans       = msr_harm * hz_per_bin;

    // Lastly, calculate the power.  If possible, include 2 bins to either side
    FLOAT pwr_volts_sq = 0;
    
    if ( idx_from_end > 1 )
        {
        pwr_volts_sq += scratch_arr[max_idx+2] * scratch_arr[max_idx+2];
        pwr_volts_sq += scratch_arr[max_idx-2] * scratch_arr[max_idx-2];
        }
    if ( idx_from_end > 0 )
        {
        pwr_volts_sq += scratch_arr[max_idx+1] * scratch_arr[max_idx+1];
        pwr_volts_sq += scratch_arr[max_idx-1] * scratch_arr[max_idx-1];
        }
    pwr_volts_sq += scratch_arr[max_idx] * scratch_arr[max_idx];

    *volts = sqrt(pwr_volts_sq);
    return sts;
    }

/*-h- LWORD RFP_CALCULATION_OBJECT::load_window_data ( WORD hd, FLOAT *buf, RFP_FILTER_WINDOW win) 
 * 
 *       *buf - The buffer containing the window data
 *       win  - The type of window it is
 *
 *  This function loads up the desired window with the window data
 */
LWORD RFP_CALCULATION_OBJECT::load_window_data ( WORD hd, FLOAT *buf, RFP_FILTER_WINDOW win)
    {
    LWORD sts = STS_OK;
    LWORD i;
    FLOAT rms_sum;
    FLOAT scale_val;
    WORD hd_idx = hd - 1;

    // Get the windowing array for this window
    rms_sum = 0;
    for ( i = 0; i < RFP_MAX_SAMPLES; i++ )
        {
        global_windows[hd_idx][win][i] = buf[i];
        rms_sum += buf[i] * buf[i];
        }
    
    // Get the scale value to back out the attenuation due to the window,
    // and apply it back to the window.
    if ( 0 != rms_sum ) scale_val = 1 / sqrt ( rms_sum / RFP_MAX_SAMPLES );
    else                scale_val = 1;

    // Apply the scale factor
    for ( i = 0; i < RFP_MAX_SAMPLES; i++ )  
        {
        global_windows[hd_idx][win][i] *= scale_val;
        }
    
    return sts;
    }

/*-h- LWORD RFP_CALCULATION_OBJECT::apply_window_to_data ( RFP_FILTER_WINDOW win, RFP_LOCAL_VAR *var) 
 * 
 *       win  - The window type to apply
 *       *var - The in_out local variable, which is overwritten
 *
 *  Applies the specified window to the data.  Relies on the fact that
 *  any data input will be a factor of RFP_MAX_SAMPLES.
 *  NOTE: This function overwrites the local variable.
 */
LWORD RFP_CALCULATION_OBJECT::apply_window_to_data ( RFP_FILTER_WINDOW win,
                                                     RFP_LOCAL_VAR *var)
    {
    LWORD sts = STS_OK;
    LWORD step;
    LWORD i;
    LWORD win_index;
    LWORD hd_idx = get_current_head() - 1;
    FLOAT scale, lo_val, hi_val, slope, fracidx, diffidx;
    LWORD lo_idx, hi_idx;
    
    if ( RFP_NO_WINDOWING == win ) return sts;

    if ( ( NULL == var ) || ( 0 == var->meas_samp ) || ( win >= NUM_RFP_FILTER_WINDOWS ) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return sts;
        }

    // If it is an even power of 2, use cached window values
    if ( 0 == (RFP_MAX_SAMPLES % var->meas_samp) )
        {
        step = RFP_MAX_SAMPLES / var->meas_samp;
        for ( i = 0; i < var->meas_samp; i++)
            {
            win_index = i * step;
            var->meas_data[i] *= global_windows[hd_idx][win][win_index];
            }
        }
    else // it is not an even power of 2, interpolate cached vals
        {
        scale  = FLOAT(RFP_MAX_SAMPLES) / FLOAT(var->meas_samp);
        for ( i = 0; i < var->meas_samp; i++)
            {
            fracidx = FLOAT(i) * scale;
            lo_idx  = LWORD( fracidx );
            hi_idx  = lo_idx+1;
            lo_val  = global_windows[hd_idx][win][lo_idx];
            hi_val  = global_windows[hd_idx][win][hi_idx];
            slope   = hi_val - lo_val;
            diffidx = fracidx - FLOAT(lo_idx);
            var->meas_data[i] *= ( lo_val + (diffidx * slope) );
            }
        }
    return sts;
    }

LWORD RFP_CALCULATION_OBJECT::read_last_twoport (RFP_VOLTS_DBM units, 
          FLOAT meas_val[RFP_MAX_TWOPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  i, j;

    for ( i = 0; i < RFP_MAX_TWOPORT_MEASUREMENTS; i++ )
        {
        for ( j = 0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            // Get the raw measurement and convert to Vrms
            meas_val[i][j] = global_2p_m[i][j] * ONE_OVER_SQRT_2;
            switch (units)
                {
                case RFP_WATTS :
                    meas_val[i][j] = voltsToWatts ( meas_val[i][j] );
                    break;
                case RFP_DBM :
                    meas_val[i][j] = voltsToDbm ( meas_val[i][j] );
                    break;
                case  RFP_VOLTS : // fallthrough and do nothing.
                default:
                    break;
                }
            }
        }
    return sts;
    }

LWORD RFP_CALCULATION_OBJECT::read_last_oneport (RFP_VOLTS_DBM units, 
          FLOAT meas_val[RFP_MAX_ONEPORT_MEASUREMENTS][NUM_RFP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    WORD  i, j;

    for ( i = 0; i < RFP_MAX_ONEPORT_MEASUREMENTS; i++ )
        {
        for ( j = 0; j < NUM_RFP_COMPLEX_NUM; j++)
            {
            // Get the raw measurement and convert to Vrms
            meas_val[i][j] = global_1p_m[i][j] * ONE_OVER_SQRT_2;
            switch (units)
                {
                case RFP_WATTS :
                    meas_val[i][j] = voltsToWatts ( meas_val[i][j] );
                    break;
                case RFP_DBM :
                    meas_val[i][j] = voltsToDbm ( meas_val[i][j] );
                    break;
                case  RFP_VOLTS : // fallthrough and do nothing.
                default:
                    break;
                }
            }
        }
    return sts;
    }


/*-h- LWORD RFP_CALCULATION_OBJECT::apply_oneport_cals ( FLOAT s_m[2], FLOAT cals[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM], FLOAT s_a[2] ) 
 * 
 *       s_m  - measured (eawd) s-params raw
 *       cals - error terms
 *       s_a  - corrected s-params 
 * 
 */
LWORD RFP_CALCULATION_OBJECT::apply_oneport_cals (
            FLOAT s_m[2],
            FLOAT cals[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
            FLOAT s_a[2] )
    {
    LWORD sts = STS_OK;

    // Scratch variables
    FLOAT  a[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  b[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  c[NUM_RFP_COMPLEX_NUM] ;

    // Get 'a':CADENCE: a              =  s_m - cals[EDF]
    sts = complex_subtract ( s_m  , cals[RFP_03_EDF] , a    ); if (STS_OK != sts ) return sts;
    
    // Get 'b':CADENCE: b              =  cMult (cals[ESF], a)
    sts = complex_multiply ( cals[RFP_03_ESF] , a, b    ); if (STS_OK != sts ) return sts;
    
    // Get 'c':CADENCE: c              =  b + cals[ERF]
    sts = complex_add      ( b , cals[RFP_03_ERF] , c   ); if (STS_OK != sts ) return sts;
    
    // Get 's':CADENCE: s_a            =  cDiv (a, c)
    sts = complex_divide   ( a  , c, s_a ); 

    return sts;
    }

/*-h- LWORD RFP_CALCULATION_OBJECT::apply_twoport_cals ( FLOAT s_m[2][2][2], WORD cals_to_get, FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM], FLOAT s_a[2][2][2] ) 
 * 
 *       s_m         - measured (eawd) s-params raw
 *       cals_to_get - The number of error terms
 *       cals        - error terms
 *       s_a         - corrected s-params 
 */
LWORD RFP_CALCULATION_OBJECT::apply_twoport_cals (
            FLOAT s_m[2][2][2], WORD cals_to_get,
            FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] )
    {
    LWORD sts = STS_OK;
    switch (cals_to_get)
        {
        case 8:  //  8-term cal
            sts = apply_twoport_08_term_cal ( s_m, cals, s_a );
            break;
        case 12: // 12-term cal
            sts = apply_twoport_12_term_cal ( s_m, cals, s_a );
            break;
        case 16: // 16-term cal
            sts = apply_twoport_16_term_cal ( s_m, cals, s_a );
            break;
        default :
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            break;
        }
    return sts;
    }


/*-h- LWORD RFP_CALCULATION_OBJECT::apply_twoport_08_term_cal ( FLOAT s_m[2][2][2], FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM], FLOAT s_a[2][2][2] ) 
 * 
 *       s_m  - measured (eawd) s-params raw
 *       cals - error terms
 *       s_a  - corrected s-params 
 */
LWORD RFP_CALCULATION_OBJECT::apply_twoport_08_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] )
    {
    LWORD sts = STS_OK;

    // To change the sign of the number
    FLOAT opp[NUM_RFP_COMPLEX_NUM] = { -1.0, 0.0 };

    // Scratch variables
    FLOAT  a[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  b[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  c[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  d[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  e[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  f[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  g[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  h[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  det [NUM_RFP_COMPLEX_NUM] ;
    FLOAT  scr1[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  scr2[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  scr3[NUM_RFP_COMPLEX_NUM] ;
    
    ////////////////////////////////////////////////////////////////////////////////
    // Get the intermediate calculation variables a through h
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'a':CADENCE: a         =  cMult (s_m[1,1], t[5]) - t[1]
    sts = complex_multiply ( s_m[0][0], cals[RFP_08_05] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1     , cals[RFP_08_01] , a       ); if (STS_OK != sts ) return sts;

    // Get 'b':CADENCE: b         =  cMult (s_m[1,2], t[6])
    sts = complex_multiply ( s_m[0][1], cals[RFP_08_06] , b       ); if (STS_OK != sts ) return sts;

    // Get 'c':CADENCE: c         =  cMult (s_m[2,1], t[5])
    sts = complex_multiply ( s_m[1][0], cals[RFP_08_05] , c       ); if (STS_OK != sts ) return sts;

    // Get 'd':CADENCE: d         =  cMult (s_m[2,2], t[6]) - t[2]
    sts = complex_multiply ( s_m[1][1], cals[RFP_08_06] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1     , cals[RFP_08_02] , d       ); if (STS_OK != sts ) return sts;

    // Get 'e':CADENCE: e         =  t[3] - cMult (s_m[1,1], t[7])
    sts = complex_multiply ( s_m[0][0]     , cals[RFP_08_07] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( cals[RFP_08_03] , scr1          , e       ); if (STS_OK != sts ) return sts;
    
    // Get 'f':CADENCE: f         =         cMult (-1. * s_m[1,2], t[8])
    sts = complex_multiply ( s_m[0][1] , opp           , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr1      , cals[RFP_08_08] , f    ); if (STS_OK != sts ) return sts;
    
    // Get 'g':CADENCE: g         =         cMult (-1. * s_m[2,1], t[7])
    sts = complex_multiply ( s_m[1][0] , opp           , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr1      , cals[RFP_08_07] , g    ); if (STS_OK != sts ) return sts;
    
    // Get 'h':CADENCE: h         =  t[4] - cMult (s_m[2,2], t[8])
    sts = complex_multiply ( s_m[1][1]     , cals[RFP_08_08] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( cals[RFP_08_04] , scr1          , h       ); if (STS_OK != sts ) return sts;
             
    ////////////////////////////////////////////////////////////////////////////////
    // Get the determinant, 'det'
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'det':CADENCE: det       =  cMult (a, d) - cMult (b, c)  -- determinant
    sts = complex_multiply ( a    , d    , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( b    , c    , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1 , scr2 , det     ); if (STS_OK != sts ) return sts;
             
    // Get 's11':CADENCE: s_a[1,1]  =  cDiv (cMult (d, e) - cMult (b, g), det)
    sts = complex_multiply ( d    , e    , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( b    , g    , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1 , scr2 , scr3      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3 , det  , s_a[0][0] ); if (STS_OK != sts ) return sts;
    
    // Get 's12':CADENCE: s_a[1,2]  =  cDiv (cMult (d, f) - cMult (b, h), det)
    sts = complex_multiply ( d    , f    , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( b    , h    , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1 , scr2 , scr3      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3 , det  , s_a[0][1] ); if (STS_OK != sts ) return sts;
    
    // Get 's21':CADENCE: s_a[2,1]  =  cDiv (cMult (a, g) - cMult (e, c), det)
    sts = complex_multiply ( a    , g    , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( e    , c    , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1 , scr2 , scr3      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3 , det  , s_a[1][0] ); if (STS_OK != sts ) return sts;
    
    // Get 's22':CADENCE: s_a[2,2]  =  cDiv (cMult (a, h) - cMult (f, c), det)
    sts = complex_multiply ( a    , h    , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( f    , c    , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1 , scr2 , scr3      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3 , det  , s_a[1][1] ); if (STS_OK != sts ) return sts;

    return sts;
    }

/*-h- LWORD RFP_CALCULATION_OBJECT::apply_twoport_12_term_cal ( FLOAT s_m[2][2][2], FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM], FLOAT s_a[2][2][2] ) 
 * 
 *       s_m  - measured (eawd) s-params raw
 *       cals - error terms
 *       s_a  - corrected s-params 
 */
LWORD RFP_CALCULATION_OBJECT::apply_twoport_12_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] )
    {
    LWORD sts = STS_OK;

    FLOAT  c_1[NUM_RFP_COMPLEX_NUM]  = { 1.0, 0.0 }; // 1 + j0
    FLOAT  det[NUM_RFP_COMPLEX_NUM] ; // determinant

    // Scratch calculation variables
    FLOAT  a[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  b[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  c[NUM_RFP_COMPLEX_NUM] ;

    FLOAT  scr1[NUM_RFP_COMPLEX_NUM];
    FLOAT  scr2[NUM_RFP_COMPLEX_NUM];
    FLOAT  scr3[NUM_RFP_COMPLEX_NUM];
    FLOAT  scr4[NUM_RFP_COMPLEX_NUM];
    
    ////////////////////////////////////////////////////////////////////////////////
    // Get the determinant.  Alternate scr1 and 2 in the calculations
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'a':CADENCE: a = c_1 + cMult (cDiv (s_m[1 ,1] - cals[DF] , cals[RF]) , cals[SF])
    sts = complex_subtract ( s_m[0][0], cals[RFP_12_DF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_RF] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2     , cals[RFP_12_SF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1     , c_1           , a    ); if (STS_OK != sts ) return sts;
                                                                              
    // Get 'b':CADENCE: b =  c_1 + cMult (cDiv (s_m[2 ,2] - cals[DR] , cals[RR]) , cals[SR])
    sts = complex_subtract ( s_m[1][1], cals[RFP_12_DR] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_RR] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2     , cals[RFP_12_SR] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1     , c_1           , b    ); if (STS_OK != sts ) return sts;
    
    // Get 'c':CADENCE: c =  cMult (cMult (cMult (cDiv (s_m[2 ,1] - cals[XF] , cals[TF]) , cDiv (s_m[1 ,2] - cals[XR] , cals[TR])) ,cals[LF]) , cals[LR])
    sts = complex_subtract ( s_m[1][0], cals[RFP_12_XF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( s_m[0][1], cals[RFP_12_XR] , scr3 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_TF] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3     , cals[RFP_12_TR] , scr4 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2     , scr4          , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr1     , cals[RFP_12_LF] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2     , cals[RFP_12_LR] , c    ); if (STS_OK != sts ) return sts;
    
    // Get 'det':CADENCE: det  =  cMult (a , b) - c
    sts = complex_multiply ( a        , b        , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1     , c        , det  ); if (STS_OK != sts ) return sts;

    ////////////////////////////////////////////////////////////////////////////////
    // Get S11.  Alternate scr1 and 2 in the calculations
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'a':CADENCE: a    =  cDiv (s_m[1 ,1] - cals[DF] , cals[RF])
    sts = complex_subtract ( s_m[0][0], cals[RFP_12_DF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_RF] , a    ); if (STS_OK != sts ) return sts;
    
    // Get 'b':CADENCE: b    =  c_1 + cMult (cDiv (s_m[2 ,2] - cals[DR] , cals[RR]) , cals[SR])
    sts = complex_subtract ( s_m[1][1], cals[RFP_12_DR] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_RR] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2     , cals[RFP_12_SR] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1     , c_1           , b    ); if (STS_OK != sts ) return sts;
    
    // Get 'c':CADENCE: c    =  cMult (cMult (cDiv (s_m[2 ,1] - cals[XF] , cals[TF]) , cDiv (s_m[1 ,2] - cals[XR] , cals[TR])) , cals[LF])
    sts = complex_subtract ( s_m[1][0], cals[RFP_12_XF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( s_m[0][1], cals[RFP_12_XR] , scr3 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_TF] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3     , cals[RFP_12_TR] , scr4 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2     , scr4          , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr1     , cals[RFP_12_LF] , c    ); if (STS_OK != sts ) return sts;
    
    // Get 's':CADENCE: s_a[1 ,1]  =  cDiv (cMult (a , b) - c , det)
    sts = complex_multiply ( a        , b        , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1     , c        , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr2     , det      , s_a[0][0] ); if (STS_OK != sts ) return sts;
                    
    ////////////////////////////////////////////////////////////////////////////////
    // Get S12.  Alternate scr1 and 2 in the calculations
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'a':CADENCE: a =  c_1 + cMult (cDiv (s_m[1,1] - cals[DF], cals[RF]), cals[SF] - cals[LR])
    sts = complex_subtract ( s_m[0][0]     , cals[RFP_12_DF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( cals[RFP_12_SF] , cals[RFP_12_LR] , scr3 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1          , cals[RFP_12_RF] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2          , scr3          , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1          , c_1           , a    ); if (STS_OK != sts ) return sts;
    
    // Get 'b':CADENCE: b   =  cDiv (s_m[1,2] - cals[XR], cals[TR])
    sts = complex_subtract ( s_m[0][1], cals[RFP_12_XR] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_TR] , b    ); if (STS_OK != sts ) return sts;

    // Get 's':CADENCE: s_a[1 ,2]  =  cDiv (cMult (a , b) , det)
    sts = complex_multiply ( a        , b        , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , det      , s_a[0][1] ); if (STS_OK != sts ) return sts;

    
    ////////////////////////////////////////////////////////////////////////////////
    // Get S21.  Alternate scr1 and 2 in the calculations
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'a':CADENCE: a =  c_1 + cMult (cDiv (s_m[2,2] - cals[DR], cals[RR]), cals[SR] - cals[LF])
    sts = complex_subtract ( s_m[1][1]     , cals[RFP_12_DR] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( cals[RFP_12_SR] , cals[RFP_12_LF] , scr3 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1          , cals[RFP_12_RR] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2          , scr3          , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1          , c_1           , a    ); if (STS_OK != sts ) return sts;

    // Get 'b':CADENCE: b =  cDiv (s_m[2,1] - cals[XF], cals[TF])
    sts = complex_subtract ( s_m[1][0], cals[RFP_12_XF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_TF] , b    ); if (STS_OK != sts ) return sts;

    // Get 's':CADENCE: s_a[2 ,1]  =  cDiv (cMult (a , b) , det)
    sts = complex_multiply ( a        , b        , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , det      , s_a[1][0] ); if (STS_OK != sts ) return sts;
                    
    ////////////////////////////////////////////////////////////////////////////////
    // Get S22.  Alternate scr1 and 2 in the calculations
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'a':CADENCE: a         =  cDiv (s_m[2 ,2] - cals[DR] , cals[RR])
    sts = complex_subtract ( s_m[1][1], cals[RFP_12_DR] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_RR] , a    ); if (STS_OK != sts ) return sts;

    // Get 'b':CADENCE: b         =  c_1 + cMult (cDiv (s_m[1 ,1] - cals[DF] , cals[RF]) , cals[SF])
    sts = complex_subtract ( s_m[0][0], cals[RFP_12_DF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_RF] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2     , cals[RFP_12_SF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1     , c_1           , b    ); if (STS_OK != sts ) return sts;

    // Get 'c':CADENCE: c         =  cMult (cMult (cDiv (s_m[2 ,1] - cals[XF] , cals[TF]) , cDiv (s_m[1 ,2] - cals[XR] , cals[TR])) , cals[LR])
    sts = complex_subtract ( s_m[1][0], cals[RFP_12_XF] , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( s_m[0][1], cals[RFP_12_XR] , scr3 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr1     , cals[RFP_12_TF] , scr2 ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3     , cals[RFP_12_TR] , scr4 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr2     , scr4          , scr1 ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( scr1     , cals[RFP_12_LR] , c    ); if (STS_OK != sts ) return sts;

    // Get 's':CADENCE: s_a[2 ,2]  =  cDiv (cMult (a , b) - c , det)
    sts = complex_multiply ( a        , b        , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1     , c        , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr2     , det      , s_a[1][1] ); if (STS_OK != sts ) return sts;

    return sts;
    }



LWORD RFP_CALCULATION_OBJECT::apply_twoport_16_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] )
    {
    LWORD sts = STS_OK;

    // Scratch variables
    FLOAT  a[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  b[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  c[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  d[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  e[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  f[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  g[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  h[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  det [NUM_RFP_COMPLEX_NUM] ;
    FLOAT  scr1[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  scr2[NUM_RFP_COMPLEX_NUM] ;
    FLOAT  scr3[NUM_RFP_COMPLEX_NUM] ;

    ////////////////////////////////////////////////////////////////////////////////
    // Get the intermediate calculation variables a through h
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'a':CADENCE: a =  cMult (s_m[1 ,1] , cals[ 9]) + cMult (s_m[1 ,2] , cals[11]) - cals[1]
    sts = complex_multiply ( s_m[0][0], cals[RFP_16_09] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( s_m[0][1], cals[RFP_16_11] , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1     , scr2          , scr3    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr3     , cals[RFP_16_01] , a       ); if (STS_OK != sts ) return sts;
    
    // Get 'b':CADENCE: b =  cMult (s_m[1 ,1] , cals[10]) + cMult (s_m[1 ,2] , cals[12]) - cals[2]
    sts = complex_multiply ( s_m[0][0], cals[RFP_16_10] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( s_m[0][1], cals[RFP_16_12] , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1     , scr2          , scr3    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr3     , cals[RFP_16_02] , b       ); if (STS_OK != sts ) return sts;

    // Get 'c':CADENCE: c =  cMult (s_m[2 ,1] , cals[ 9]) + cMult (s_m[2 ,2] , cals[11]) - cals[3]
    sts = complex_multiply ( s_m[1][0], cals[RFP_16_09] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( s_m[1][1], cals[RFP_16_11] , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1     , scr2          , scr3    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr3     , cals[RFP_16_03] , c       ); if (STS_OK != sts ) return sts;

    // Get 'd':CADENCE: d =  cMult (s_m[2 ,1] , cals[10]) + cMult (s_m[2 ,2] , cals[12]) - cals[4]
    sts = complex_multiply ( s_m[1][0], cals[RFP_16_10] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( s_m[1][1], cals[RFP_16_12] , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_add      ( scr1     , scr2          , scr3    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr3     , cals[RFP_16_04] , d       ); if (STS_OK != sts ) return sts;
                         
    // Get 'e':CADENCE: e =  ( cals[5] - cMult (s_m[1 ,1] , cals[13]) ) - cMult (s_m[1 ,2] , cals[15])
    sts = complex_multiply ( s_m[0][0]     , cals[RFP_16_13] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( s_m[0][1]     , cals[RFP_16_15] , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( cals[RFP_16_05] , scr1          , scr3    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr3          , scr2          , e       ); if (STS_OK != sts ) return sts;
    
    // Get 'f':CADENCE: f =  ( cals[6] - cMult (s_m[1 ,1] , cals[14]) ) - cMult (s_m[1 ,2] , cals[16])
    sts = complex_multiply ( s_m[0][0]     , cals[RFP_16_14] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( s_m[0][1]     , cals[RFP_16_16] , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( cals[RFP_16_06] , scr1          , scr3    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr3          , scr2          , f       ); if (STS_OK != sts ) return sts;
    
    // Get 'g':CADENCE: g =  ( cals[7] - cMult (s_m[2 ,1] , cals[13]) ) - cMult (s_m[2 ,2] , cals[15])
    sts = complex_multiply ( s_m[1][0]     , cals[RFP_16_13] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( s_m[1][1]     , cals[RFP_16_15] , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( cals[RFP_16_07] , scr1          , scr3    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr3          , scr2          , g       ); if (STS_OK != sts ) return sts;
    
    // Get 'h':CADENCE: h =  ( cals[8] - cMult (s_m[2 ,1] , cals[14]) ) - cMult (s_m[2 ,2] , cals[16])
    sts = complex_multiply ( s_m[1][0]     , cals[RFP_16_14] , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( s_m[1][1]     , cals[RFP_16_16] , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( cals[RFP_16_08] , scr1          , scr3    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr3          , scr2          , h       ); if (STS_OK != sts ) return sts;

    ////////////////////////////////////////////////////////////////////////////////
    // Get the determinant, 'det'
    ////////////////////////////////////////////////////////////////////////////////
    // Get 'det':CADENCE: det =  cMult (a , d) - cMult (b , c)  // determinant
    sts = complex_multiply ( a     , d    , scr1    ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( b     , c    , scr2    ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1  , scr2 , det     ); if (STS_OK != sts ) return sts;
             
    // Get 's11':CADENCE: s_a[1 ,1]  =  cDiv (cMult (d , e) - cMult (b , g) , det)
    sts = complex_multiply ( d     , e      , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( b     , g      , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1  , scr2   , scr3      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3  , det    , s_a[0][0] ); if (STS_OK != sts ) return sts;
    
    // Get 's12':CADENCE: s_a[1 ,2]  =  cDiv (cMult (d , f) - cMult (b , h) , det)
    sts = complex_multiply ( d     , f      , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( b     , h      , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1  , scr2   , scr3      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3  , det    , s_a[0][1] ); if (STS_OK != sts ) return sts;
    
    // Get 's21':CADENCE: s_a[2 ,1]  =  cDiv (cMult (a , g) - cMult (e , c) , det)
    sts = complex_multiply ( a     , g      , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( e     , c      , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1  , scr2   , scr3      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3  , det    , s_a[1][0] ); if (STS_OK != sts ) return sts;
    
    // Get 's22':CADENCE: s_a[2 ,2]  =  cDiv (cMult (a , h) - cMult (f , c) , det)
    sts = complex_multiply ( a     , h      , scr1      ); if (STS_OK != sts ) return sts;
    sts = complex_multiply ( f     , c      , scr2      ); if (STS_OK != sts ) return sts;
    sts = complex_subtract ( scr1  , scr2   , scr3      ); if (STS_OK != sts ) return sts;
    sts = complex_divide   ( scr3  , det    , s_a[1][1] ); if (STS_OK != sts ) return sts;

    return sts;
    }







