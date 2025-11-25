/* %I% %E% %U%  $Author: daver $ */

#ifndef _MSC_VER	/* Add /01/05/01 */

#ifndef DSP_H_INCLUDED
#define DSP_H_INCLUDED


/*+
 * 1.3.20 BOX: MT DSP library include file.
 *
 *****************************************************************
 *****************************************************************
 **                                                             **
 ** THIS PROGRAM IS THE PROPERTY OF TEKTRONIX, INC. OR          **
 ** OTHERS FROM WHOM TEKTRONIX HAS OBTAINED A LICENSING RIGHT,  **
 ** AND IS FURNISHED PURSUANT TO A WRITTEN LICENSE AGREEMENT.   **
 ** IT MAY NOT BE USED,  COPIED OR OTHERWISE REPRODUCED EXCEPT  **
 ** IN ACCORDANCE WITH THE TERMS AND CONDITIONS OF THAT         **
 ** AGREEMENT.                                                  **
 **                                                             **
 ** COPYRIGHT (C) TEKTRONIX, INC. 1988, 1989, 1990              **
 ** COPYRIGHT (C) CREDENCE SYSTEMS CORP. 1991                   **
 **                                                             **
 ** ALL RIGHTS RESERVED                                         **
 **                                                             **
 *****************************************************************
 *
-*/

#include "prim_types.h"

#endif


#else
#if (_MSC_VER>=1200)	/* Add 01/05/01 */

/* The following ifdef block is the standard way of creating macros which make exporting*/
/* from a DLL simpler. All files within this DLL are compiled with the DSP_EXPORTS*/
/* symbol defined on the command line. this symbol should not be defined on any project*/
/* that uses this DLL. This way any other project whose source files include this file see*/
/* DSP_API functions as being imported from a DLL, wheras this DLL sees symbols*/
/* defined with this macro as being exported.*/
#ifdef DSP_EXPORTS
#define DSP_API __declspec(dllexport)
#else
#define DSP_API __declspec(dllimport)
#endif

extern "C" {
    unsigned int DSP_API average_wf (struct waveform *, int, struct waveform *);
    unsigned int DSP_API step_average_wf (struct waveform *, double, double, double, struct waveform * );
    unsigned int DSP_API step_average_deinterleave_wf (struct waveform *, double, double, double, int, struct waveform *);
    unsigned int DSP_API arr_to_wf (double *, int , int, char *, struct waveform * *);
    /* cconv.c */
    unsigned int DSP_API cconv(struct waveform *, struct waveform *, struct waveform *);
    /* chebyshev.c */
    unsigned int DSP_API chebyshev (struct waveform *, int, double, double, double, struct waveform *);
    /* wf_codes.c */
    unsigned int DSP_API wf_decode (struct waveform *, int, struct waveform *, int);
    unsigned int DSP_API wf_encode (struct waveform *, int, struct waveform *, int);
    /* concor.c */
    unsigned int DSP_API fconv (struct waveform *, struct waveform *, struct waveform *);
    unsigned int DSP_API fcorr (struct waveform *, struct waveform *, struct waveform *);
    /* copy_wf.c */
    unsigned int DSP_API copy_wf (struct waveform *, char *, struct waveform * *);
    /* create_w.c */
    unsigned int DSP_API create_wf (int , int, char *, struct waveform * *);
    /* cross.c */
    unsigned int DSP_API cross(struct waveform *, int, int, int, double, int, int, int , double);
    unsigned int DSP_API cross_wf(struct waveform *, int , int , int, double, int, int, int, char *, struct waveform * *);
    /* cubic.c */
    unsigned int DSP_API xy_to_wf(int npoints, struct waveform *, struct waveform *, char *, struct waveform *);
    /* diff.c */
    unsigned int DSP_API diff (struct waveform *, struct waveform *);
    /* dig_corr.c */
    unsigned int DSP_API dig_corr (struct waveform *, struct waveform *, int, double, double *, int *);
    /* enob_meas.c */
    unsigned int DSP_API enob_meas (struct waveform *, double, double, double, double *);
	/* fft.c */
	unsigned int DSP_API fft (struct waveform *, struct waveform *);
	/* filter.c */
	unsigned int DSP_API low_pass (double, double, int , char *, char *, struct waveform * *, struct waveform * *, double *);
	unsigned DSP_API int high_pass (double, double, int , char * , char *, struct waveform * *, struct waveform * *, double *);
	unsigned int DSP_API band_pass (double , double , double , int  , char *, char *, struct waveform * *, struct waveform * *, double *);
	unsigned int DSP_API band_stop (double , double , double , int  , char *, char *, struct waveform * *, struct waveform * *, double *);
	unsigned int DSP_API c_weight (double , int , char *, struct waveform * *);
	unsigned int DSP_API p_weight (double , int , char *, struct waveform * *);
	/* free_wf.c */
	unsigned int DSP_API free_wf (struct waveform *);
	/* GroupDelay.c */
	unsigned int DSP_API group_delay( struct waveform *, struct waveform *, double , char *, struct waveform * *, char *, struct waveform * *);
	unsigned int DSP_API histogram_wf_to_wf (struct waveform *, unsigned , BOOLEAN, struct waveform *);
	/* ifft.c */
	unsigned int DSP_API ifft (struct waveform *, struct waveform *);
	/* int.c */
	unsigned int DSP_API wf_integr_s (struct waveform *, struct waveform *);
	unsigned int DSP_API wf_integr_t (struct waveform *, struct waveform *);
	unsigned int DSP_API wf_area (struct waveform *, int  , int  , double *);
	/* interleave.c */
	unsigned int DSP_API deinterleave_wf_to_wf (struct waveform *, int , int , char *, struct waveform *);
	unsigned int DSP_API interleave_wf_to_wf (int ,	struct waveform *, int , char *, struct waveform * *);
	/* kaiser.c */
	unsigned int DSP_API kaiser (struct waveform *, int , double , double , struct waveform *);
	/* inl_dnl_ramp_meas.c */
	unsigned int DSP_API inl_dnl_ramp_meas (unsigned int,struct waveform * *,unsigned int,unsigned int,double ,double ,double ,struct waveform * *,struct waveform * *,struct waveform *,double *,double *);
	/* dnl_sine_meas.c */
	unsigned int DSP_API inl_dnl_sine_meas (struct waveform *, double ,	double , unsigned int, struct waveform * *, struct waveform * *, double *, double *, int *);
	/* mag_meas.c */
	unsigned int DSP_API mag_meas( struct waveform *, struct waveform *, int , int , double , double );
	/* mean_std_meas.c */
	unsigned int DSP_API mean_std_meas (struct waveform *, int , double *, double *, double *, double *);
	unsigned int DSP_API mean_std_idx_meas (struct waveform *, int , int , int , double *, double *, double *, double *);
	/* min_max_meas.c */
	unsigned int DSP_API min_max_meas (struct waveform *, int , double *, double *, int  *, int  *);
	unsigned int DSP_API min_max_idx_meas (struct waveform *, int , register int , register int , double *, double *, int  *, int  *);
	/* MuxDemux.c */
	unsigned int DSP_API demux_wf_to_wf( struct waveform *,        int , int , int , char *, struct waveform *);
	unsigned int DSP_API mux_wf_to_wf  ( struct waveform *,        int , int , BOOLEAN, int , char *, struct waveform * *);
	/* num.c */
	unsigned int DSP_API read_num (struct waveform *, int , int  , double *);
	unsigned int DSP_API write_num (double, int, int, struct waveform *);
	/* os_meas.c */
	unsigned int DSP_API os_meas (struct waveform *, int , double , double , BOOLEAN, double *, int  *);
	unsigned int DSP_API us_meas (struct waveform *, int , double , double , BOOLEAN, double *, int  *);
	/* pls_amp.c */
	unsigned int DSP_API pls_amp (struct waveform *, int, double, double, double, int, double*, double*);
	/* pls_ave.c */
	unsigned int DSP_API pls_ave  (struct waveform *, int, int, int, int, int, int, double*);
	/* pls_calc.c */
	unsigned int pls_calc (struct waveform *, int , double , double , double , double , int , double* , double* );
	/* pls_duty.c */
	unsigned int DSP_API pls_dutyf (struct waveform *, int , double , double , int , double* );
	/* pls_edge.c */
	unsigned int pls_edge (struct waveform *, int , double , double , int , double* , double* , double* );
	/* pls_freq.c */
	unsigned int DSP_API pls_freq (struct waveform *, int , double , double , int , double* );
	/* pls_hist.c */
	unsigned int DSP_API pls_hist (struct waveform *, int , double , double , int , int , double* , double* );
	/* pls_meas.c */
	unsigned int DSP_API pls_meas (struct waveform *, int , double , double , int , int , double* , double* );
	/* pls_negp.c */
	unsigned int DSP_API pls_negpk (struct waveform *, int , double , double , double* , double* );
	/* pls_pamp.c */
	unsigned int DSP_API pls_pamp (struct waveform *, int , double , double , int , int , double* , double* );
	/* pls_peri.c */
	unsigned int DSP_API pls_period (struct waveform *, int , double , double , int , double* );
	/* pls_pkfi.c */
	unsigned int DSP_API pls_pkfind (struct waveform *, int , double , double , double , double , double* , double* );
	/* pls_posp.c */
	unsigned int DSP_API pls_pospk (struct waveform *, int , double , double , double* , double* );
	/* pls_rtim.c */
	unsigned int DSP_API pls_rtime (struct waveform *, int , double , double , double , double , int , double* , double* );
	unsigned int DSP_API pls_ftime (struct waveform *, int , double , double , double , double , int , double* , double* );
	/* polar.c */
	unsigned int DSP_API polar (struct waveform *, struct waveform *);
	/* ramp.c */
	unsigned int DSP_API best_fit (struct waveform *, struct waveform *, struct waveform *, double* , double* , double* , double* , double* , double* , double* );
	/* ratios.c */
	unsigned int DSP_API ratios_meas (struct waveform *, int ,double *, double *, double *, double *, double *, double *);
	unsigned int DSP_API ratios_filt_meas (struct waveform *,struct waveform *,int, int ,double *, double *,   double *,     double *, double *, double *);
	unsigned int DSP_API imd_meas (struct waveform *, int , double , double , double *);
	unsigned int DSP_API ratios_step_meas (struct waveform *, double, double, double, int, struct waveform *, struct waveform *, struct waveform *, struct waveform *, struct waveform *, struct waveform *);
	unsigned int DSP_API ratios_step_filt_meas (struct waveform *, double, double, double, struct waveform *, int , int , struct waveform *, struct waveform *, struct waveform *, struct waveform *, struct waveform *, struct waveform *);
	/* reorder.c */
	unsigned int DSP_API reorder_wf ( struct waveform *, int ,int , double , struct waveform *, int *, int *);
	/* scf_meas.c */
	unsigned int DSP_API scf_meas (struct waveform *, double , double , double , double *, double *, double *, double *);
	/* ser_par.c */
	unsigned int DSP_API ser_wf_to_par_wf (struct waveform *, int , int , BOOLEAN, int , int , int , char *, struct waveform *);
	unsigned int DSP_API par_wf_to_ser_wf (int , struct waveform *, int , BOOLEAN, int , int , char *, struct waveform * *);
	/* taper.c */
	unsigned int DSP_API taper (struct waveform *, int , double , struct waveform *);
	/* step_pad_wf.c */
	unsigned int DSP_API step_pad_wf (struct waveform *, double , double , double , struct waveform * );
	/* te_meas.c */
	unsigned int DSP_API te_meas_wf ( struct waveform *, double , int , double , int , BOOLEAN, double *, int *, double *) ;
	/* trigger.c */
	unsigned int DSP_API ti_meas (struct waveform *, int , double  , double , BOOLEAN, double *);
	unsigned int DSP_API tr_tf_meas (struct waveform *, int , double , double , BOOLEAN, double *);
	unsigned int DSP_API td_meas (struct waveform *, int , double , BOOLEAN, struct waveform *, int , double , BOOLEAN, double *);
	unsigned int DSP_API tw_meas (struct waveform *, int , double , BOOLEAN, double , BOOLEAN, double *);
	unsigned int DSP_API ts_meas (struct waveform *, int , double , double  , BOOLEAN, double , double , double , double , double *);
	/* wf_abs.c */
	unsigned int DSP_API wf_abs (struct waveform *, struct waveform *);
	/* wf_access.c */
	unsigned int DSP_API wf_get_size     (struct waveform *, int    *);
	unsigned int DSP_API wf_get_type     (struct waveform *, int    *);
	unsigned int DSP_API wf_get_x_scale  (struct waveform *, double *);
	unsigned int DSP_API wf_set_x_scale  (struct waveform *, double  );
	unsigned int DSP_API wf_get_x_offset (struct waveform *, double *);
	unsigned int DSP_API wf_set_x_offset (struct waveform *, double  );
	unsigned int DSP_API wf_get_name     (struct waveform *, char   *);
	unsigned int DSP_API wf_set_name     (struct waveform *, char   *);
	unsigned int DSP_API wf_get_x_units  (struct waveform *, char   *);
	unsigned int DSP_API wf_set_x_units  (struct waveform *, char   *);
	unsigned int DSP_API wf_get_y_units  (struct waveform *, char   *);
	unsigned int DSP_API wf_set_y_units  (struct waveform *, char   *);
	unsigned int DSP_API wf_get_ph_units (struct waveform *, char   *);
	unsigned int DSP_API wf_set_ph_units (struct waveform *, char   *);
	/* wf_arith.c */
	unsigned int DSP_API wf_add (struct waveform *, struct waveform *, struct waveform *);
	unsigned int DSP_API wf_sub (struct waveform *, struct waveform *, struct waveform *);
	unsigned int DSP_API wf_mult (struct waveform *, struct waveform *, struct waveform *);
	unsigned int DSP_API wf_div (struct waveform *, struct waveform *, struct waveform *);
	unsigned int DSP_API wf_clip (struct waveform *, struct waveform *, int , struct waveform *);
	/* wf_boolean.c */
	unsigned int DSP_API wf_boolean (struct waveform *, struct waveform *, int , struct waveform *);
	/* wf_comp.c */
	unsigned int DSP_API wf_gt (struct waveform *, struct waveform *, BOOLEAN *result);
	unsigned int DSP_API wf_lt (struct waveform *, struct waveform *, BOOLEAN *result);
	unsigned int DSP_API wf_eq (struct waveform *, struct waveform *, double , BOOLEAN *);
	unsigned int DSP_API in_envelope (struct waveform *, struct waveform *, struct waveform *, BOOLEAN *);
	/* wf_concat.c */
	unsigned int DSP_API wf_concat (struct waveform *, struct waveform *, char *, struct waveform * *);
	/* wf_cos.c */
	unsigned int DSP_API wf_cos (struct waveform *, struct waveform *);
	/* wf_decimate.c */
	unsigned int DSP_API wf_decimate (struct waveform *, int ,struct waveform *);
	/* wf_exp.c */
	unsigned int DSP_API wf_exp (struct waveform *, double , struct waveform *);
	/* w_interp.c */
	unsigned int DSP_API sinc_interp (struct waveform *, int , int , struct waveform *);
	/* wf_log.c */
	unsigned int DSP_API wf_log (struct waveform *, double , struct waveform *);
	/* wf_norm.c */
	unsigned int DSP_API wf_norm (struct waveform *, struct waveform *);
	/* wf_to_stil.c */
 unsigned int DSP_API wf_to_stil (char *, struct waveform *, int , int , double , double , int , int );
	/* wf_power.c */
	unsigned int DSP_API wf_power (struct waveform *, double , struct waveform *);
	/* wf_sqrt.c */
	unsigned int DSP_API wf_sqrt (struct waveform *, struct waveform *);
	/* wc_arith.c */
	unsigned int DSP_API wc_add (struct waveform *, double , struct waveform *);
	unsigned int DSP_API wc_sub (struct waveform *, double , struct waveform *);
	unsigned int DSP_API wc_mult (struct waveform *, double , struct waveform *);
	unsigned int DSP_API wc_div (struct waveform *, double , struct waveform *);
	unsigned int DSP_API wc_clip (struct waveform *, double , int comp, struct waveform *);
	unsigned int DSP_API wc_invert (struct waveform *, double , struct waveform *);
	/* wc_boolean.c */
	unsigned int DSP_API wc_boolean( struct waveform *, int , int , struct waveform * );
	/* wc_shift.c */
	unsigned int DSP_API wc_shift( struct waveform *, int , int , struct waveform * );
	/* median_meas.c */
	unsigned int DSP_API median_meas (struct waveform *, int , double *);
	/* reverse.c */
	unsigned int DSP_API reverse (struct waveform *, struct waveform *);
	/* sr_meas.c */
	unsigned int DSP_API sr_meas (struct waveform *, int , double *);
	/* wf_splice.c */
	unsigned int DSP_API wf_splice (struct waveform *, struct waveform *, struct waveform *);
	/* wf_split.c */
	unsigned int DSP_API wf_split (struct waveform *, struct waveform *, struct waveform *);
	/* wf_wav.c */
	unsigned int DSP_API wf_to_afile (struct waveform *, char *, struct mk_list *);
	unsigned int DSP_API wf_to_file (struct waveform *, char *, struct mk_list *);
	unsigned int DSP_API file_to_wf (char *, struct waveform * *, mk_list * *);
	/* wf_swav.c */
	unsigned int DSP_API wf_to_swav (char *, struct waveform *, int , int , double , double , int , int );
	/* zone_wf.c */
	unsigned int DSP_API zone_wf (struct waveform *, int  , int  , char *, struct waveform * *);
	/* wf_info.c*/ 
	unsigned int DSP_API wf_set_info (struct waveform * , char * ,char * ,char * ,double, double);
	unsigned int DSP_API wf_get_info (struct waveform * , int * , int * , unsigned * , char * ,	char * , char * ,char * , double * , double *);
}
#endif
#endif
