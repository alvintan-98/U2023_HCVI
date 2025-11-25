/* 
 *  sbif.h -- Prototype include file for sbif.cxx
 *
 *  Revision History:
 *
 *  08-12-18    Albert  Added complex_to_real and real_to_complex bif
 *  04-11-19    keezel  Added gtoml_wave_analysis bif
 *
 *  02-08-18    son     Added DAC and ADC prototypes(LTXun22649)
 *  02-06-20    son     Added cartesian_to_polar and polar_to_cartesian 
 *                      prototypes(LTXun21639)
 *  02-03-28    son     Added pack_words_into_lword and split_lword_into_words 
 *                      prototypes(LTXun20030)
 *  01-11-15    aday    Added sine_bin, sine_frequency and float_to_int
 *  00-11-02    jjl     Added pick_segments prototype
 *  00-08-25    jjl     Added pick_elements prototype
 *  99-07-09    ll      Added fractional/float conversion prototypes
 *  97-01-27    gjr     Changed p_restricted_get_board to
 *                      p_restricted_get_boards.
 *  96-06-05    gjr     Added inventory sbif prototypes.
 *  96-04-26    bnk     Added pif sbif prototypes.
 *  21-Mar-95   jfs     Fixed p_dimsize entry for spr 5933.  
 *  15-Apr-92   FLB     Added p_f_tm_list.
 *  12-Dec-91	judd	ANSI Task Force: renamed 'polar' to 'sbif_polar'.
 *  07-Nov-91   Wendy	Created ANSI task force
 */
#ifndef SBIF_H 
#define SBIF_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx2.h" 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/********************** moved here from func_tab.cxx ***************************/
/*-h-   DOUBLE dbl (p) 
 * 
 *      E_TERM      *p      - term for which a double value is desired
 * 
 *      Dbl returns a double representation of the constant value 
 *      in p.  p must be an integer or real constant 
 */ 
 
#define dbl(p)  (((p)->e_type == L_FCON) ? p->value.vals.dn : ((DOUBLE) p->value.vals.val))
/********************** moved here from func_tab.cxx ***************************/


extern      VOID set_arr 
	(
	BOOL func, 
	STMT *s
	);
extern      VOID read_arr 
	(
	BOOL func, 
	STMT *s
	);
extern      VOID sbif_polar 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID cartesian_to_polar 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID polar_to_cartesian 
	(
	BOOL func, 
	E_TERM *term
	);

extern      VOID rms 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID avg 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID sum 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID array_to_val 
	(
	BOOL func, 
	E_TERM *term, 
	TDEF typ, 
	COUNT *typ_arr, 
	TEXT *name
	);
extern      VOID fft 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID demodulation_80211b(BOOL func, E_TERM *term);
extern      VOID p_call_c_library (BOOL, E_TERM *);
extern      VOID p_call_c_library_qsafe (BOOL, E_TERM *);
extern      VOID p_call_c_library_handle (BOOL, E_TERM *);
extern      VOID inverse_fft 
	(
	BOOL func, 
	E_TERM *term
	);
extern    VOID mag_cfft       ( BOOL func, E_TERM *term );
extern    VOID power_cfft     ( BOOL func, E_TERM *term );
extern      VOID complex_fft 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID inverse_complex_fft 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID gen_fft 
	(
	BOOL func, 
	E_TERM *term, 
	BOOL inverse, 
	BOOL complex
	);
extern      VOID power_fft 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID mag_fft 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID gen_power_fft 
	(
	BOOL func, 
	E_TERM *term, 
	BOOL mag
	);
extern      VOID gen_power_complex_fft 
	(
	BOOL func, 
	E_TERM *term, 
	BOOL mag
	);
extern      VOID check_fft_len 
	(
	LWORD   len, 
	BOOL complex
	);
extern      VOID fir_filter 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID fir_filter_open 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID correlation 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID dft 
	(
	BOOL func, 
	STMT *s
	);
extern      VOID correlated 
	(
	BOOL func, 
	STMT *s
	);
extern      VOID correlated_open 
	(
	BOOL func, 
	STMT *s
	);
extern      VOID p_dimsize 
	(
	BOOL func, 
	VOID *arg2
	);
extern      VOID transpose 
	(
	BOOL func, 
	STMT *s
	);
extern      ARG_LIST *need_expr_arg 
	(
	TDEF typ, 
	WORD flags
	);
extern      VOID p_tm_load_file 
	(
	BOOL func, 
	E_TERM *term
	);
extern      VOID p_f_tm_list 
    (
    BOOL    func, 
    E_TERM *term
    );

extern    VOID p_pif_cmd 
    (
    BOOL func, 
    STMT *s
    );

extern    VOID p_pif_string 
    (
    BOOL func, 
    STMT *s
    );

extern    ARG_LIST *pif_get_args ();
extern    ARG_LIST *need_string_lval ();

extern    VOID p_restricted_get_boards
    (
    BOOL func, 
    E_TERM *term
    );

extern    VOID p_iu_present 
    (
    BOOL func, 
    E_TERM *term
    );

extern    VOID p_get_scm_chans 
    (
    BOOL func, 
    E_TERM *term
    );

extern    VOID p_get_scm_connected_chans 
    (
    BOOL func, 
    E_TERM *term
    );

extern    VOID p_get_socket_adapter 
    (
    BOOL func, 
    STMT *s
    );

extern    VOID p_restricted_board_chans
    (
    BOOL func, 
    E_TERM *term
    );
    
extern    VOID p_volts_to_dbm
    (
    BOOL func, 
    E_TERM *term
    );

extern    VOID p_dbm_to_volts
    (
    BOOL func, 
    E_TERM *term
    );    

extern    VOID p_db_to_mag_ratio
    (
    BOOL func, 
    E_TERM *term
    );
    
extern    VOID p_mag_ratio_to_db
    (
    BOOL func, 
    E_TERM *term
    );
    
extern    VOID p_db_to_power_ratio
    (
    BOOL func, 
    E_TERM *term
    );
    
extern    VOID p_power_ratio_to_db
    (
    BOOL func, 
    E_TERM *term
    );

extern    VOID p_convert_multisite
    (
    BOOL func,
    STMT *term
    );

extern    VOID p_frac_to_float
    (
    BOOL func,
    E_TERM *term
    );

extern    VOID p_float_to_frac
    (
    BOOL func,
    E_TERM *term
    );


extern    VOID p_float_to_word_frac
    (
    BOOL func,
    E_TERM *term
    );

extern    VOID p_float_to_lword_frac
    (
    BOOL func,
    E_TERM *term
    );

extern    VOID p_frac_to_double
    (
    BOOL func,
    E_TERM *term
    );

extern    VOID p_double_to_frac
    (
    BOOL func,
    E_TERM *term
    );

extern    VOID p_double_to_word_frac
    (
    BOOL func,
    E_TERM *term
    );

extern    VOID p_double_to_lword_frac
    (
    BOOL func,
    E_TERM *term
    );

extern      VOID pick_elements_func
	(
	BOOL func, 
	STMT *s
	);

extern      VOID pick_segments_func
	(
	BOOL func, 
	STMT *s
	);
extern    VOID p_mask_bits
    (
    BOOL func, 
    STMT *s
    );
extern    VOID pack_words_into_lword
    (
    BOOL func, 
    E_TERM *term
    );
extern    VOID split_lword_into_words
    (
    BOOL func, 
    E_TERM *term
    );
extern    VOID dsp_meas_frequency
    (
    BOOL func, 
    E_TERM *term
    );

extern    VOID dsp_chan_imbalance
    (
    BOOL func, 
    E_TERM *term
    );
extern    VOID p_sine_bin       ( BOOL func, E_TERM *term );
extern    VOID p_sine_frequency ( BOOL func, E_TERM *term );
extern    VOID p_float_to_lword ( BOOL func, E_TERM *term );
extern    VOID p_double_to_lword( BOOL func, E_TERM *term );

extern VOID p_ltx_get_user_calspecs            (BOOL func, E_TERM *term);
extern VOID p_ltx_get_calfile_calspecs         (BOOL func, E_TERM *term);
extern VOID p_ltx_get_append_calspecs          (BOOL func, E_TERM *term);
extern VOID p_ltx_get_loaded_calspecs          (BOOL func, E_TERM *term);
extern VOID p_ltx_open_calfile                 (BOOL func, STMT *s);
extern VOID p_ltx_write_calfactor              (BOOL func, STMT *s);
extern VOID p_ltx_add_cal_inventory            (BOOL func, STMT *s);
extern VOID p_ltx_get_cal_age_days             (BOOL func, E_TERM *term);
extern VOID p_is_calfactor_present             (BOOL func, E_TERM *term);

extern VOID p_flip_bits                        (BOOL func, E_TERM *term);    
extern VOID p_adc_endpoint_analysis            (BOOL func, STMT *s);
extern VOID p_adc_endpoint_characterization    (BOOL func, STMT *s);
extern VOID p_adc_best_fit_analysis            (BOOL func, STMT *s);
extern VOID p_adc_best_fit_characterization    (BOOL func, STMT *s);
extern VOID p_dac_endpoint_analysis            (BOOL func, STMT *s);
extern VOID p_dac_endpoint_characterization    (BOOL func, STMT *s);
extern VOID p_dac_best_fit_analysis            (BOOL func, STMT *s);
extern VOID p_dac_best_fit_characterization    (BOOL func, STMT *s);

extern VOID p_tally                            (BOOL func, STMT *s);
extern VOID p_weight                           (BOOL func, STMT *s);
extern VOID p_average_every_n                  (BOOL func, STMT *s);
extern VOID p_running_average                  (BOOL func, STMT *s);

extern VOID linear_regression                  (BOOL func, E_TERM *term);
extern VOID cadence_abs                        (BOOL func, E_TERM *term);
extern VOID cadence_acs                        (BOOL func, E_TERM *term);
extern VOID cadence_asn                        (BOOL func, E_TERM *term);
extern VOID cadence_atn                        (BOOL func, E_TERM *term);
extern VOID cadence_atn2                       (BOOL func, E_TERM *term);
extern VOID cadence_cos                        (BOOL func, E_TERM *term);
extern VOID cadence_deg                        (BOOL func, E_TERM *term);
extern VOID cadence_exp                        (BOOL func, E_TERM *term);
extern VOID cadence_ln                         (BOOL func, E_TERM *term);
extern VOID cadence_log                        (BOOL func, E_TERM *term);
extern VOID cadence_max                        (BOOL func, E_TERM *term);
extern VOID cadence_min                        (BOOL func, E_TERM *term);
extern VOID cadence_rad                        (BOOL func, E_TERM *term);
extern VOID cadence_sgn                        (BOOL func, E_TERM *term);
extern VOID cadence_sin                        (BOOL func, E_TERM *term);
extern VOID cadence_sqr                        (BOOL func, E_TERM *term);
extern VOID cadence_tan                        (BOOL func, E_TERM *term);
extern VOID p_ofdm_evm                         (BOOL func, E_TERM *term);
extern VOID p_ofdm_evm_2                       (BOOL func, E_TERM *term);
extern VOID p_settling_time_calc               (BOOL func, E_TERM *term);

extern VOID p_get_hw_baseline (BOOL func, E_TERM *term);
extern VOID p_get_test_pins (BOOL func, VOID *arg2);
extern VOID p_phase_noise                 (BOOL func, E_TERM *term);

extern VOID p_find_object(BOOL func, E_TERM *term);
extern VOID p_valid_object(BOOL func, E_TERM *term);

extern VOID p_calc_wave_ac_params               (BOOL func, STMT *s);
extern VOID p_char_wave_ac_params               (BOOL func, STMT *s);
extern VOID p_calc_eq_wave_ac_params            (BOOL func, STMT *s);
extern VOID p_char_eq_wave_ac_params            (BOOL func, STMT *s);
extern VOID p_calc_rand_jit                     (BOOL func, STMT *s);
extern VOID p_char_rand_jit                     (BOOL func, STMT *s);
extern VOID p_calc_eye_ddj                      (BOOL func, STMT *s);
extern VOID p_char_eye_ddj                      (BOOL func, STMT *s);
extern VOID p_calc_tj_ber                       (BOOL func, STMT *s);
extern VOID p_calc_jit_spectrm                  (BOOL func, STMT *s);
extern VOID p_char_jit_spectrm                  (BOOL func, STMT *s);
extern VOID p_calc_eq_eye_ddj                   (BOOL func, STMT *s);
extern VOID p_char_eq_eye_ddj                   (BOOL func, STMT *s);
extern VOID p_calc_subrate_jit                  (BOOL func, STMT *s);

extern VOID p_log_find_column                   (BOOL func, E_TERM *term);
extern VOID p_log_find_row                      (BOOL func, E_TERM *term);

extern VOID p_log_read_real                     (BOOL func, E_TERM *term);
extern VOID p_log_read_integer                  (BOOL func, E_TERM *term);
extern VOID p_log_read_text                     (BOOL func, E_TERM *term);

extern VOID p_log_write_real                    (BOOL func, STMT *s);
extern VOID p_log_write_integer                 (BOOL func, STMT *s);
extern VOID p_log_write_text                    (BOOL func, STMT *s);
extern VOID p_up_sample                         (BOOL func, STMT *term);
extern VOID p_utp_averaged                      (BOOL func, STMT *term);
extern VOID p_decimate                          (BOOL func, STMT *term);

extern VOID p_create_dig_rf_packets             (BOOL func, VOID *s);
extern VOID p_debug_dig_rf_packets              (BOOL func, STMT *s);

extern VOID p_awt_read                          (BOOL func, STMT *s);
extern VOID p_awt_write                         (BOOL func, STMT *s);
        
#ifdef _LTX_CXX
    }
#endif

#endif
