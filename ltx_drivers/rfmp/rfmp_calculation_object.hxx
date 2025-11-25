//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// calculation_object.hxx  --  Calculations for the rfmp on calibrated,
//                             measured data.
// 
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC

#endif // CLASS_DOC


#ifndef RFMP_CALCULATION_OBJECT_HXX
#define RFMP_CALCULATION_OBJECT_HXX

#include "include/rfmp.h"
#include "rfmp_base_object.hxx"
#include "rfmp_resbw_mode_tab.hxx"

#define RE_AND_IM 2

class RFMP_CALCULATION_OBJECT : public RFMP_BASE_OBJECT
    {
private:

public:
    CONSTRUCTOR RFMP_CALCULATION_OBJECT ( VOID ) :  RFMP_BASE_OBJECT ()  { }
    ~RFMP_CALCULATION_OBJECT ( VOID ) { }
    LWORD  activate      ( WORD head ){WORD h; h=head;return STS_OK;}
    LWORD  deactivate    ( WORD head ){WORD h; h=head;return STS_OK;}
    LWORD  reinit        (WORD head){WORD h; h=head;return STS_OK;}

    LWORD init ( TEXT *name, LWORD ss );
    LWORD store_state   ( LWORD ss ) ;
    LWORD restore_state ( LWORD ss ) ;
    LWORD init_hw       ( VOID );

        
    LWORD calc_scalar_level ( RFMP_LOCAL_VAR *var, RFMP_LEVEL_CALCS calc,
                              FLOAT *ans, WORD dig );
        
    LWORD calc_scalar_units ( RFMP_LEVEL_CALCS calc,
                              FLOAT input, FLOAT *ans );
        
    LWORD get_rfmp_scalar_level ( RFMP_LOCAL_VAR *var,
                                  FLOAT *ans, WORD dig ) ;

    LWORD  calc_spectrum ( RFMP_LOCAL_VAR *var, RFMP_LEVEL_CALCS calc,
                          FLOAT *out_data, LWORD *data_pts, WORD dig ) ;
        

    LWORD get_total_rms ( RFMP_LOCAL_VAR *var, FLOAT *total_rms, WORD dig ) ;
    LWORD get_rfmp_fvm ( RFMP_LOCAL_VAR *var, FLOAT *ans, WORD dig ) ;
    LWORD get_rfmp_fft ( RFMP_LOCAL_VAR *in_var, FLOAT *out_data,
                         LWORD *data_pts, WORD dig  ) ;

    LWORD get_rfmp_pow_fft ( RFMP_LOCAL_VAR *in_var, FLOAT *out_data,
                             LWORD *data_pts, WORD dig  ) ;

    LWORD get_rfmp_fsvm ( RFMP_LOCAL_VAR *in_var, FLOAT *out_data,
                          LWORD *data_pts, WORD dig  );

    LWORD oneport_vector_calc ( FLOAT cmplx[2],
                                RFMP_LEVEL_CALCS calc, FLOAT ans[2] ) ;
    LWORD oneport_vector ( RFMP_LOCAL_VAR *inc, RFMP_LOCAL_VAR *ref,
                           FLOAT *ans, WORD dig ) ;
    LWORD twoport_vector ( RFMP_LOCAL_VAR *m1, RFMP_LOCAL_VAR *m2,
                           RFMP_LOCAL_VAR *m3, RFMP_LOCAL_VAR *m4,
                           RFMP_LOCAL_VAR *m5, RFMP_LOCAL_VAR *m6,
                           RFMP_LOCAL_VAR *m7, RFMP_LOCAL_VAR *m8,
                           FLOAT ans[2][2][2], WORD dig ) ;
        
    LWORD twoport_vector_calc(RFMP_LEVEL_CALCS calc,
                              WORD flags, FLOAT ans[2][2][2]);
        
    LWORD apply_oneport_cals (
                FLOAT ans_raw[2], 
                FLOAT cals[RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM],
                FLOAT ans[2] );

    LWORD apply_twoport_cals (
                FLOAT ans_raw[2][2][2], WORD cals_to_get,
                FLOAT cals[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM],
                FLOAT ans[2][2][2] );

    LWORD apply_twoport_08_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] );
        
    LWORD apply_twoport_12_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] );
        
    LWORD apply_twoport_16_term_cal (
            FLOAT s_m[2][2][2], 
            FLOAT cals[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM],
            FLOAT s_a[2][2][2] );
        
    LWORD get_rfmp_pow_fsvm( RFMP_LOCAL_VAR *in_var, FLOAT *out_data, LWORD *data_pts  ) ;
    LWORD calc_freq_offset ( RFMP_LOCAL_VAR *var, DOUBLE *ans,
                             FLOAT *volts, WORD dig ) ;
    LWORD load_window_data ( WORD hd, FLOAT *buf, RFMP_FILTER_WINDOW win);

    LWORD apply_window_to_data ( RFMP_FILTER_WINDOW win,
                                 RFMP_LOCAL_VAR *var, WORD dig);

    LWORD read_last_twoport ( RFMP_VOLTS_DBM units, 
          FLOAT meas_val[ RFMP_MAX_TWOPORT_MEASUREMENTS ][ NUM_RFMP_COMPLEX_NUM ] );
    LWORD read_last_oneport ( RFMP_VOLTS_DBM units, 
          FLOAT meas_val[ RFMP_MAX_ONEPORT_MEASUREMENTS ][ NUM_RFMP_COMPLEX_NUM ] );
        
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
        RFMP_LOCAL_VAR var;
        FLOAT ans;

        var.resbw = RFMP_RESBW_200;
        var.meas_samp = global_resbw_tab.get_meas_samples(var.resbw);
        
        get_sample_sine_wave ( &var );
        calc_scalar ( &var, RFMP_LEVEL, &ans );
        calc_scalar ( &var, RFMP_DBMLEVEL, &ans );
        calc_scalar ( &var, RFMP_TOTAL_RMS, &ans );
        }
        
    VOID get_sample_sine_wave ( RFMP_LOCAL_VAR *var )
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

#endif  // RFMP_CALCULATION_OBJECT_HXX








