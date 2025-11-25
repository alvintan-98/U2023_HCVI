//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// calculation_object.hxx  --  Calculations for the rfp on calibrated,
//                             measured data.
// 
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC

#endif // CLASS_DOC


#ifndef RFP_CALCULATION_OBJECT_HXX
#define RFP_CALCULATION_OBJECT_HXX

#include "include/rfp.h"
#include "rfp_base_object.hxx"
#include "resbw_mode_tab.hxx"

#define RE_AND_IM 2

class RFP_CALCULATION_OBJECT : public RFP_BASE_OBJECT
    {
private:

public:
    CONSTRUCTOR RFP_CALCULATION_OBJECT ( VOID ) :  RFP_BASE_OBJECT ()  { }
    ~RFP_CALCULATION_OBJECT ( VOID ) { }
    LWORD  activate      ( WORD head ){WORD h; h=head;return STS_OK;}
    LWORD  deactivate    ( WORD head ){WORD h; h=head;return STS_OK;}
    LWORD  reinit        (WORD head){WORD h; h=head;return STS_OK;}

    LWORD init ( TEXT *name, LWORD ss );
    LWORD store_state   ( LWORD ss ) ;
    LWORD restore_state ( LWORD ss ) ;
    LWORD init_hw       ( VOID );

        
    LWORD calc_scalar_level ( RFP_LOCAL_VAR *var, RFP_LEVEL_CALCS calc,
                              FLOAT *ans );
        
    LWORD calc_scalar_units ( RFP_LEVEL_CALCS calc,
                              FLOAT input, FLOAT *ans );
        
    LWORD get_rfp_scalar_level ( RFP_LOCAL_VAR *var, FLOAT *ans ) ;

    LWORD  calc_spectrum ( RFP_LOCAL_VAR *var, RFP_LEVEL_CALCS calc,
                          FLOAT *out_data, LWORD *data_pts ) ;
        

    LWORD get_total_rms ( RFP_LOCAL_VAR *var, FLOAT *total_rms ) ;
    LWORD get_rfp_fvm ( RFP_LOCAL_VAR *var, FLOAT *ans ) ;
    LWORD get_rfp_fft ( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  ) ;

    LWORD get_rfp_pow_fft ( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  ) ;

    LWORD get_rfp_fsvm ( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  );

    LWORD oneport_vector_calc ( FLOAT cmplx[2],
                                RFP_LEVEL_CALCS calc, FLOAT ans[2] ) ;
    LWORD oneport_vector ( RFP_LOCAL_VAR *inc, RFP_LOCAL_VAR *ref, FLOAT *ans ) ;
    LWORD twoport_vector ( RFP_LOCAL_VAR *m1, RFP_LOCAL_VAR *m2,
                           RFP_LOCAL_VAR *m3, RFP_LOCAL_VAR *m4,
                           RFP_LOCAL_VAR *m5, RFP_LOCAL_VAR *m6,
                           RFP_LOCAL_VAR *m7, RFP_LOCAL_VAR *m8,
                           FLOAT ans[2][2][2] ) ;
        
    LWORD twoport_vector_calc(RFP_LEVEL_CALCS calc,
                              WORD flags, FLOAT ans[2][2][2]);
        
    LWORD apply_oneport_cals (
                FLOAT ans_raw[2], 
                FLOAT cals[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
                FLOAT ans[2] );

    LWORD apply_twoport_cals (
                FLOAT ans_raw[2][2][2], WORD cals_to_get,
                FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
                FLOAT ans[2][2][2] );

    LWORD apply_twoport_08_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] );
        
    LWORD apply_twoport_12_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] );
        
    LWORD apply_twoport_16_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] );
        
    LWORD get_rfp_pow_fsvm( RFP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  ) ;
    LWORD calc_freq_offset ( RFP_LOCAL_VAR *var, DOUBLE *ans, FLOAT *volts ) ;
    LWORD load_window_data ( WORD hd, FLOAT *buf, RFP_FILTER_WINDOW win);

    LWORD apply_window_to_data ( RFP_FILTER_WINDOW win, RFP_LOCAL_VAR *var);

    LWORD read_last_twoport ( RFP_VOLTS_DBM units, 
          FLOAT meas_val[ RFP_MAX_TWOPORT_MEASUREMENTS ][ NUM_RFP_COMPLEX_NUM ] );
    LWORD read_last_oneport ( RFP_VOLTS_DBM units, 
          FLOAT meas_val[ RFP_MAX_ONEPORT_MEASUREMENTS ][ NUM_RFP_COMPLEX_NUM ] );
        
    // Every object
    LWORD  ltx_only_contains_reg ( LWORD id, BOOL *has_reg )
        {
        LWORD i;
        BOOL * h;
        i = id;
        h =has_reg;
        return STS_OK;
        }
        
    LWORD  ltx_only_reg_write ( LWORD id, LWORD data, LWORD mask )
        {
        LWORD i;
        LWORD d;
        LWORD m;
        i = id;
        d = data;
        m =mask;
        return STS_OK;
        }
        
    LWORD  ltx_only_reg_read ( LWORD id, LWORD *val )
        {
        LWORD i;
        LWORD * v;
        i = id;
        v =val;
        return STS_OK;
        }

        
#ifdef TEST_OUT_FFT_AND_DFT_FUNCTIONS
    VOID test_me ( VOID )
        {
        RFP_LOCAL_VAR var;
        FLOAT ans;

        var.resbw = RFP_RESBW_200;
        var.meas_samp = global_resbw_tab.get_meas_samples(var.resbw);
        
        get_sample_sine_wave ( &var );
        calc_scalar ( &var, RFP_LEVEL, &ans );
        calc_scalar ( &var, RFP_DBMLEVEL, &ans );
        calc_scalar ( &var, RFP_TOTAL_RMS, &ans );
        }
        
    VOID get_sample_sine_wave ( RFP_LOCAL_VAR *var )
        {
        FLOAT num_cycles = global_resbw_tab.get_harmonic(var->resbw);
        FLOAT two_pi = 3.1415927 * 2.0;
        FLOAT deg_incr = ( two_pi * num_cycles ) / (FLOAT)var->meas_samp;
        FLOAT ampl     = 3.5;
        
        for ( WORD i = 0; i < var->meas_samp; i++ )
            {
            var->meas_data[i] = ampl * sin ( (FLOAT)i * deg_incr );
            }
        }
#endif // TEST_OUT_FFT_AND_DFT_FUNCTIONS
    };

#endif  // RFP_CALCULATION_OBJECT_HXX








