#ifndef INCLUDE_DSP_REENTRANT_PROTO_H
#define INCLUDE_DSP_REENTRANT_PROTO_H

#if defined(__cplusplus)
extern "C"
{
#endif
#include <sys/types.h>
#include <stdio.h>
#include "tekspd.h"
/*
 * This file is the property of Credence Systems Corporation or
 * others from whom Credence has obtained a licensing right, and is
 * furnished pursuant to a written license agreement. It may not be
 * used, copied or otherwise reproduced except in accordance with
 * the terms and conditions of that agreement.
 *
 * Copyright (C) 2004 Credence Systems Corp.
 * All rights reserved.
 *
 * FILE
 *    Header file with customer visible DSP function prototypes for
 *    the reentrant version of the library.
 */

double acot(double x);

ERRORTYPE arr_to_wf(double *arrayptr, int size, int type, char *wfName, WavePtr_t * wave);

ERRORTYPE average_wf(WavePtr_t inWf, int numAverages, WavePtr_t outWf);

ERRORTYPE band_pass (double samp_freq, double low_freq, double high_freq, int length, char *hName, char *extName, WavePtr_t * h, WavePtr_t * ext, double *dev);

ERRORTYPE band_stop (double samp_freq, double low_freq, double high_freq, int length, char *hName, char *extName, WavePtr_t * h, WavePtr_t * ext, double *dev);

ERRORTYPE best_fit(WavePtr_t inWf, WavePtr_t inlWf, WavePtr_t dnlWf, double *offset, double *gain, double *lsb, double *chi2, double *sigDat, double *sigOffset, double *sigGain);

ERRORTYPE c_weight (double smpInterval, int length, char *name, WavePtr_t * outWf);

ERRORTYPE cconv(WavePtr_t in1, WavePtr_t in2, WavePtr_t out);

ERRORTYPE chebyshev(WavePtr_t inwav, int comp, double per, double twidth, double ripple, WavePtr_t outwav);

ERRORTYPE clamped_spline(WAVEFORM *in, int comp, CUBIC **poly);

ERRORTYPE clamp_spline_interp(WavePtr_t in, int comp, WavePtr_t out);

ERRORTYPE copy_wf(WavePtr_t inwave, char *newName, WavePtr_t * outwave);

double cot(double x);

ERRORTYPE create_wf(int size, int type, char *wfName, WavePtr_t * wave);

ERRORTYPE cross(WavePtr_t input, int comp, int start, int dir, double level, int n_cross, int n, int eoaa, double arr[]);

ERRORTYPE cross_wf(WavePtr_t input, int comp, int start, int dir, double level, int n_cross, int n, int eoaa, char *wfName, WavePtr_t * outWf);

ERRORTYPE deinterleave_wf_to_wf (WavePtr_t inWfs, int interleaveFactor, int outWfType, char *outWfsName, WavePtr_t outWfs[]);

ERRORTYPE demux_wf_to_wf(WavePtr_t inWf, int count, int maskArr[], int type, char *name, WavePtr_t outWfs[]);

ERRORTYPE diff(WavePtr_t in, WavePtr_t out);

ERRORTYPE dig_corr(WavePtr_t inWf, WavePtr_t corrWf, int bit_mask, double offset, double *corr_idx, int *status);

ERRORTYPE enob_meas(WavePtr_t wave, double full_scale, double eps_w, double eps_ph, double *bits);

ERRORTYPE fconv(WavePtr_t x, WavePtr_t y, WavePtr_t z);

ERRORTYPE fcorr(WavePtr_t x, WavePtr_t y, WavePtr_t z);

ERRORTYPE fft_1(WavePtr_t in, WavePtr_t out);

ERRORTYPE fft(WavePtr_t in, WavePtr_t out);

void      fr_poly(CUBIC *s);

ERRORTYPE free_wf(WavePtr_t wave);

int getFileParseOptions(void);

ERRORTYPE group_delay(WavePtr_t out_wf, WavePtr_t ref_wf, double bw_limit, char *grp_dly_wf_name, WavePtr_t * grp_dly_wf, char *freq_rsp_wf_name, WavePtr_t * freq_rsp_wf);

ERRORTYPE high_pass (double samp_freq, double pass_freq, int length, char *hName, char *extName, WavePtr_t * h, WavePtr_t * ext, double *dev);

ERRORTYPE histogram_wf_to_wf(WavePtr_t inWf, unsigned type, BOOLEAN_t zeroFlag, WavePtr_t outWf);

ERRORTYPE ifft_1(WavePtr_t in, WavePtr_t out);

ERRORTYPE ifft(WavePtr_t in, WavePtr_t out);

ERRORTYPE imd_meas (WavePtr_t wave, int count, double f1, double f2, double *result);

ERRORTYPE in_envelope (WavePtr_t upper, WavePtr_t lower, WavePtr_t wave, BOOLEAN_t * result);

ERRORTYPE inl_dnl_name_sine_meas (WavePtr_t histWf, double fullScale, double actlAmp, unsigned int missingCodeThreshold, char *dnlName, WavePtr_t * dnlWf, char *inlName, WavePtr_t * inlWf, double *retOffset_err, double *retFS_err, int *retMissingCodes);

ERRORTYPE inl_dnl_ramp_meas (unsigned int nbr_segs, WavePtr_t * lin_wf, unsigned int nbr_bits, unsigned int count, double ramp_mag, double vref, double awg_vos, WavePtr_t ret_hist_wf, WavePtr_t ret_dnl_wf, WavePtr_t ret_inl_wf, double *ret_offset_error, double *ret_gain_error);

ERRORTYPE inl_dnl_sine_meas (WavePtr_t histWf, double fullScale, double actlAmp, unsigned int missingCodeThreshold, WavePtr_t * dnlWf, WavePtr_t * inlWf, double *retOffset_err, double *retFS_err, int *retMissingCodes);

ERRORTYPE interleave_wf_to_wf (int interleaveFactor, WavePtr_t inWfs[], int outWfType, char *outWfName, WavePtr_t * outWf);

ERRORTYPE interpolate(WAVEFORM *in, int comp, SPLINEFUNC sf, CUBIC **poly, WAVEFORM *out);

ERRORTYPE kaiser(WavePtr_t inwav, int comp, double per, double att, WavePtr_t outwav);

ERRORTYPE linear_spline(WAVEFORM *in, int comp, CUBIC **poly);

ERRORTYPE low_pass (double samp_freq, double pass_freq, int length, char *hName, char *extName, WavePtr_t * h, WavePtr_t * ext, double *dev);

ERRORTYPE mag_meas(WavePtr_t wf_in, WavePtr_t filter, int count, int bin_array[], double mag_array[], double phase_array[]);

ERRORTYPE mean_std_idx_meas(WavePtr_t wav, int comp, int start, int stop, double *mean, double *std, double *var, double *rms);

ERRORTYPE mean_std_meas(WavePtr_t wav, int comp, double *mean, double *std, double *var, double *rms);

ERRORTYPE median_meas(WavePtr_t wav, int comp, double *median);

ERRORTYPE min_max_idx_meas(WavePtr_t wav, int comp, register int start, register int stop, double *minval, double *maxval, int *minloc, int *maxloc);

ERRORTYPE min_max_meas(WavePtr_t wav, int comp, double *minval, double *maxval, int *minloc, int *maxloc);

CUBIC    *dsp_mk_poly(int npoints);

ERRORTYPE mux_wf_to_wf(WavePtr_t inWf, int bitsPerSamp, int muxFactor, BOOLEAN_t lsb_first, int type, char *name, WavePtr_t * outWf);

ERRORTYPE natural_spline(WAVEFORM *in, int comp, CUBIC **poly);

ERRORTYPE natl_spline_interp (WAVEFORM *in, int comp, WAVEFORM *out);

ERRORTYPE os_meas(WavePtr_t wave, int comp, double deltat, double zone, BOOLEAN_t rising, double *overshoot, int *location);

ERRORTYPE p_weight (double smpInterval, int length, char *name, WavePtr_t * outWf);

ERRORTYPE par_wf_to_ser_wf(int wf_count, WavePtr_t par_wfs[], int frame, BOOLEAN_t lsb_first, int position, int wf_type, char *wf_name, WavePtr_t * ser_wf);

ERRORTYPE pls_amp(WavePtr_t wave, int comp, double lead, double trail, double ref, int n_av, double *ctr_level, double *ref_level);

ERRORTYPE pls_calc(WavePtr_t wave, int comp, double beg, double end, double top, double bottom, int n, double *level, double *params);

ERRORTYPE pls_dutyf(WavePtr_t wave, int comp, double beg, double end, int num_samples, double *dutyf);

ERRORTYPE pls_edge(WavePtr_t wave, int comp, double beg, double end, int n, double *lead, double *trail, double *lead2);

ERRORTYPE pls_freq(WavePtr_t wave, int comp, double beg, double end, int num_samples, double *freq);

ERRORTYPE pls_ftime(WavePtr_t wave, int comp, double beg, double end, double top, double bottom, int n, double *tlevel, double *arr);

ERRORTYPE pls_hist(WavePtr_t wave, int comp, double beg, double end, int hist, int n_bins, double *top, double *bottom);

ERRORTYPE pls_meas(WavePtr_t wave, int comp, double beg, double end, int hist, int n, double *tlevel, double *params);

ERRORTYPE pls_negpk(WavePtr_t wave, int comp, double beg, double end, double *pkloc, double *pkval);

ERRORTYPE pls_pamp(WavePtr_t wave, int comp, double beg, double end, int n_av, int n, double *top, double *bottom);

ERRORTYPE pls_period(WavePtr_t wave, int comp, double beg, double end, int num_samples, double *period);

ERRORTYPE pls_pkfind(WavePtr_t wave, int comp, double beg, double end, double rel_amp, double fract, double *pk_loc, double *pk_amp);

ERRORTYPE pls_pospk(WavePtr_t wave, int comp, double beg, double end, double *pkloc, double *pkval);

ERRORTYPE pls_rtime(WavePtr_t wave, int comp, double beg, double end, double top, double bottom, int n, double *tlevel, double *arr);

ERRORTYPE polar(WavePtr_t rect, WavePtr_t pol);
ERRORTYPE polar_1(WavePtr_t rect, WavePtr_t pol);

ERRORTYPE pt_interp(WAVEFORM *in, int comp, CUBIC *poly, double X, double *Y);

ERRORTYPE ratios_filt_meas(WavePtr_t wf, WavePtr_t filt, int fundamental_bin, int nbr_harm, double *rms_noise, double *SNR, double *SDR, double *SNDR, double *magFund, double *dcOffset);

ERRORTYPE ratios_meas (WavePtr_t wave, int nbr_harm, double *rms_noise, double *SNR, double *SDR, double *SNDR, double *magFund, double *dcOffset);

ERRORTYPE ratios_step_filt_meas (WavePtr_t inWf, double start, double window, double step, WavePtr_t filt, int fundamental_bin, int nbr_harm, WavePtr_t rms_noise, WavePtr_t SNR, WavePtr_t SDR, WavePtr_t SNDR, WavePtr_t magFund, WavePtr_t dcOffset);

ERRORTYPE ratios_step_meas (WavePtr_t inWf, double start, double window, double step, int nbr_harm, WavePtr_t rms_noise, WavePtr_t SNR, WavePtr_t SDR, WavePtr_t SNDR, WavePtr_t magFund, WavePtr_t dcOffset);

ERRORTYPE read_num(WavePtr_t wave, int comp, int index, double *num);

ERRORTYPE rectang(WavePtr_t pol, WavePtr_t rect);

ERRORTYPE reorder_wf(WavePtr_t wave_in, int in_cycles, int out_cycles, double phase, WavePtr_t wave_out, int *idx_start, int *idx_incr);

ERRORTYPE reverse(WavePtr_t in, WavePtr_t out);

ERRORTYPE scf_meas(WavePtr_t wave, double eps_w, double eps_ph, double startFreq, double *retAmp, double *retOffset, double *retFreq, double *retPhase);

ERRORTYPE segmented_ramp(WavePtr_t inWf, int nsegs, int nconst, BOOLEAN_t firstConst, int ahilo, int segSize, WavePtr_t outWf);

ERRORTYPE ser_wf_to_par_wf(WavePtr_t in_wf, int num_samples, int frame, BOOLEAN_t lsb_first, int position, int wf_count, int wf_type, char *wf_name, WavePtr_t par_wf[]);

void      setFP(double fp0, double fpn);

void setFileParseOptions(int nParseOptions);

ERRORTYPE sinc_interp (WavePtr_t in_wf, int fact, int filt_len, WavePtr_t out_wf);

ERRORTYPE sr_meas(WavePtr_t wave, int comp, double *slew_rate);

ERRORTYPE step_average_deinterleave_wf(WavePtr_t in, double start, double window, double step, int interleaveFactor, WavePtr_t out[]);

ERRORTYPE step_average_wf(WavePtr_t in, double start, double window, double step, WavePtr_t out);

ERRORTYPE step_pad_wf(WavePtr_t in, double start, double window, double step, WavePtr_t out);

ERRORTYPE taper(WavePtr_t inwav, int wd, double per, WavePtr_t outwav);

ERRORTYPE td_meas(WavePtr_t wave1, int comp1, double trigger1, BOOLEAN_t rising1, WavePtr_t wave2, int comp2, double trigger2, BOOLEAN_t rising2, double *delay);

ERRORTYPE te_meas_wf(WavePtr_t wf, double offset, int comp, double threshold, int num_cycles, BOOLEAN_t rising, double *first_edge_loc, int *num_cyc_returned, double *last_edge_loc);

ERRORTYPE ti_meas(WavePtr_t wave, int comp, double offset, double trigger, BOOLEAN_t rising, double *index);

ERRORTYPE tr_tf_meas(WavePtr_t wave, int comp, double high_trigger, double low_trigger, BOOLEAN_t rising, double *rf_time);

ERRORTYPE ts_meas(WavePtr_t wave, int comp, double trigger, double offset, BOOLEAN_t rising, double settle_time, double deltat, double zone, double delta, double *result);

ERRORTYPE tw_meas(WavePtr_t wave, int comp, double trigger1, BOOLEAN_t rising1, double trigger2, BOOLEAN_t rising2, double *width);

ERRORTYPE us_meas(WavePtr_t wave, int comp, double deltat, double zone, BOOLEAN_t rising, double *undershoot, int *location);

ERRORTYPE wc_add(WavePtr_t in, double rconst, WavePtr_t out);

ERRORTYPE wc_bi_clip(WavePtr_t source, double lower, double upper, int comp, WavePtr_t out);

ERRORTYPE wc_boolean(WavePtr_t inWf, int operation, int mask, WavePtr_t outWf);

ERRORTYPE wc_clip(WavePtr_t source, double clip, int comp, WavePtr_t out);

ERRORTYPE wc_div(WavePtr_t in, double rconst, WavePtr_t out);

ERRORTYPE wc_invert(WavePtr_t inWfm, double rconst, WavePtr_t outWfm);

ERRORTYPE wc_mult(WavePtr_t in, double rconst, WavePtr_t out);

ERRORTYPE wc_shift(WavePtr_t inWf, int direction, int numBits, WavePtr_t outWf);

ERRORTYPE wc_sub(WavePtr_t in, double rconst, WavePtr_t out);

ERRORTYPE wf_abs(WavePtr_t in, WavePtr_t out);

ERRORTYPE wf_add(WavePtr_t in1, WavePtr_t in2, WavePtr_t out);

ERRORTYPE wf_area(WavePtr_t wave, int first, int last, double *area);

ERRORTYPE wf_bi_clip(WavePtr_t source, WavePtr_t lower, WavePtr_t upper, int comp, WavePtr_t out);

ERRORTYPE wf_boolean(WavePtr_t in1, WavePtr_t in2, int operation, WavePtr_t out);

ERRORTYPE wf_clip(WavePtr_t source, WavePtr_t clip, int comp, WavePtr_t out);

ERRORTYPE wf_concat (WavePtr_t w_in1, WavePtr_t w_in2, char *wfName, WavePtr_t * w_out);

ERRORTYPE wf_cos(WavePtr_t in, WavePtr_t out);

ERRORTYPE wf_decimate (WavePtr_t in_wf, int dec_factor, WavePtr_t out_wf);

ERRORTYPE wf_decode (WavePtr_t inwf, int conv, WavePtr_t outwf, int optarg);

ERRORTYPE wf_div(WavePtr_t in1, WavePtr_t in2, WavePtr_t out);

ERRORTYPE wf_encode (WavePtr_t inwf, int conv, WavePtr_t outwf, int optarg);

ERRORTYPE wf_eq (WavePtr_t first, WavePtr_t second, double delta, BOOLEAN_t * result);

ERRORTYPE wf_exp(WavePtr_t in, double base, WavePtr_t out);

ERRORTYPE wf_get_name(WavePtr_t wf, char *ret_name);

ERRORTYPE wf_get_ph_units(WavePtr_t wf, char *ret_ph_units);

ERRORTYPE wf_get_size(WavePtr_t wf, int *ret_size);

ERRORTYPE wf_get_type(WavePtr_t wf, int *ret_type);

ERRORTYPE wf_get_x_offset(WavePtr_t wf, double *ret_x_offset);

ERRORTYPE wf_get_x_scale(WavePtr_t wf, double *ret_x_scale);

ERRORTYPE wf_get_x_units(WavePtr_t wf, char *ret_x_units);

ERRORTYPE wf_get_y_units(WavePtr_t wf, char *ret_y_units);

ERRORTYPE wf_gt(WavePtr_t first, WavePtr_t second, BOOLEAN_t * result);

ERRORTYPE wf_integr_s(WavePtr_t in, WavePtr_t out);

ERRORTYPE wf_integr_t(WavePtr_t in, WavePtr_t out);

ERRORTYPE wf_log(WavePtr_t in, double base, WavePtr_t out);

ERRORTYPE wf_lt(WavePtr_t first, WavePtr_t second, BOOLEAN_t * result);

ERRORTYPE wf_mult(WavePtr_t in1, WavePtr_t in2, WavePtr_t out);

ERRORTYPE wf_norm(WavePtr_t in, WavePtr_t out);

ERRORTYPE wf_power(WavePtr_t in, double exp, WavePtr_t out);

ERRORTYPE wf_set_name(WavePtr_t wf, char *new_name);

ERRORTYPE wf_set_ph_units(WavePtr_t wf, char *new_ph_units);

ERRORTYPE wf_set_x_offset(WavePtr_t wf, double new_x_offset);

ERRORTYPE wf_set_x_scale(WavePtr_t wf, double new_x_scale);

ERRORTYPE wf_set_x_units(WavePtr_t wf, char *new_x_units);

ERRORTYPE wf_set_y_units(WavePtr_t wf, char *new_y_units);

ERRORTYPE wf_splice(WavePtr_t in1, WavePtr_t in2, WavePtr_t out);

ERRORTYPE wf_split(WavePtr_t in, WavePtr_t out1, WavePtr_t out2);

ERRORTYPE wf_sqrt(WavePtr_t in, WavePtr_t out);

ERRORTYPE wf_sub(WavePtr_t in1, WavePtr_t in2, WavePtr_t out);

ERRORTYPE write_num(double num, int comp, int index, WavePtr_t wave);

ERRORTYPE xy_to_wf(int npoints, WavePtr_t xWf, WavePtr_t yWf, char *wfName, WavePtr_t * wave);

ERRORTYPE zone_wf(WavePtr_t wave, int begin, int end, char *wfName, WavePtr_t *subwave);


#if defined(__cplusplus)
}
#endif

#endif

