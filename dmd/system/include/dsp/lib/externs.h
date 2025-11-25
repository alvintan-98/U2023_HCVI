/*
 *  Copyright (c) Tektronix 1988-1990
 *  Copyright (c) 1991-2005 Credence Systems Corp.
 */

#ifndef INCLUDE_EXTERNS_H
#define INCLUDE_EXTERNS_H

#if defined(__cplusplus)
extern "C"
{
#endif
#include <sys/types.h>
#include <stdio.h>
#include "tekspd.h"
#include "system/include/dsp/lib/wav.h"
#include "system/include/dsp/lib/dsp_sys_controller_proto.h"

#ifdef __STDC__
# define P_(s) s
#else
# define P_(s) ()
#endif

#ifdef VXWORKS
#ifndef PUBLISH_CHOOK
#define PUBLISH_CHOOK
#endif
#else
#define PUBLISH_CHOOK extern
#endif /* ifdef VXWORKS */

/* adif_to_.c */
extern ERRORTYPE adif_to_wf (char *input_file, WAVEFORM **wave);

#ifdef DSP_LIBRARY

extern FILE *infile;
extern FILE *outfile;
extern char msg[60];
PUBLISH_CHOOK double numeric (Numeric num);
extern Dimension_ptr dimPtr;
extern Dimension_ptr implicitDim[4];
extern int implicitCount;
extern int  implicitSize;
extern Dimension_ptr explicitDim[4];
extern int explicitCount;
extern int explicitType[4];
extern int type;
PUBLISH_CHOOK ERRORTYPE adifToWave (Adif_ptr adif, WAVEFORM **wave);
PUBLISH_CHOOK void getWaveData (double *arr, int type, int  limit);
PUBLISH_CHOOK unsigned recode (char *s);

#endif


/* alloc.c */
PUBLISH_CHOOK double *mk_array (int  size, int type, BOOLEAN_t initFlag);
PUBLISH_CHOOK void *mk_block (unsigned size);
PUBLISH_CHOOK char *mk_string (unsigned size);
PUBLISH_CHOOK void fr_array (double *arrayptr);
PUBLISH_CHOOK void fr_block (void *blkptr);
PUBLISH_CHOOK void fr_string (char *strptr);

/* array.c */
PUBLISH_CHOOK ERRORTYPE _mk_dblarr (int  numelem, double **dblptr);
PUBLISH_CHOOK ERRORTYPE _fr_dblarr (double *dblptr);

#ifdef DSP_LIBRARY

/* awg_parse.c */
PUBLISH_CHOOK ERRORTYPE Awg_parse (FILE *fp, int *up, AWG_ACTIONS *awg_act);

#endif


/* chkpolre.c */
PUBLISH_CHOOK ERRORTYPE _chkpolrec (WAVEFORM *rect, WAVEFORM *pol, int  *len);

/* CompCheck.c */
PUBLISH_CHOOK ERRORTYPE wfCompCheck        ( WAVEFORM *wave, int comp ) ;

/* copy_mat.c */
PUBLISH_CHOOK ERRORTYPE copy_mat (MATRIX *inmat, MATRIX **outmat);

/* cp_mat.c */
PUBLISH_CHOOK ERRORTYPE _cp_mat (MATRIX *inmat, MATRIX **outmat);

/* cp_mat_ar.c */
PUBLISH_CHOOK void _cp_mat_arr (MATRIX *inmat, MATRIX *outmat);

/* cp_struc.c */
PUBLISH_CHOOK void _cp_wdb (WAVEFORM *inwave, WAVEFORM *outwave);

/* cp_wf.c */
PUBLISH_CHOOK ERRORTYPE _cp_wf (WAVEFORM *inwave, WAVEFORM **outwave);

/* cp_wf_ar.c */
PUBLISH_CHOOK ERRORTYPE _cp_wf_arr (WAVEFORM *inwf, WAVEFORM *outwf);

/* create_mat.c */
PUBLISH_CHOOK ERRORTYPE create_mat (int  rows, int  cols, int type, MATRIX **matrix);

/* create_w.c */
PUBLISH_CHOOK ERRORTYPE create_wf (int  size, int type, char *wfName, WAVEFORM **wave);
PUBLISH_CHOOK ERRORTYPE create_uninit_wf (int  size, int type, char *wfName, WAVEFORM **wave);

/* cubic.c */
PUBLISH_CHOOK void setFP(double fp0, double fpn);
PUBLISH_CHOOK CUBIC *mk_poly(int npoints);
PUBLISH_CHOOK void fr_poly(CUBIC *s);
#if !defined(VXWORKS)
ERRORTYPE natural_spline(WAVEFORM *in, int comp, CUBIC **poly);
ERRORTYPE clamped_spline(WAVEFORM *in, int comp, CUBIC **poly);
ERRORTYPE clamp_spline_interp(WAVEFORM *in, int comp, WAVEFORM *out);
#else
PUBLISH_CHOOK void clamped_spline(WAVEFORM *in, int comp, CUBIC **poly);
PUBLISH_CHOOK void clamp_spline_interp(WAVEFORM *in, int comp, WAVEFORM *out);
#endif /* !VXWORKS */
PUBLISH_CHOOK ERRORTYPE pt_interp(WAVEFORM *in, int comp, CUBIC *poly, double X, double *Y);
PUBLISH_CHOOK ERRORTYPE interpolate(WAVEFORM *in, int comp, SPLINEFUNC sf, CUBIC **poly, WAVEFORM *out);
PUBLISH_CHOOK ERRORTYPE natl_spline_interp(WAVEFORM *in, int comp, WAVEFORM *out);

/* df_to_wf.c */
PUBLISH_CHOOK ERRORTYPE df_to_wf (char *fname, int ab, int inType, int soOften, int first, WAVEFORM **wave);

/* eoaa.c */
PUBLISH_CHOOK double _getx (WAVEFORM *x, int comp, int  index, int eoaa);
PUBLISH_CHOOK ERRORTYPE _checkeoaa (int eoaa);

/* eq_fir.c */
PUBLISH_CHOOK ERRORTYPE eq_fir (FSPEC *fspec, double sampFreq, BOOLEAN_t fullh, WAVEFORM *h, WAVEFORM *ext, double *dev);

/* eq_fuser.c */
PUBLISH_CHOOK double eq_fmag (FSPEC *fspec, int bandno, double freq);
PUBLISH_CHOOK double eq_fweight (FSPEC *fspec, int bandno, double freq);

#ifdef DSP_REENTRANT
/* error_r.c */
PUBLISH_CHOOK ERRORTYPE dsp_decode_error (ERRORTYPE error, const char **cPtr);
#else
/* error.c */
PUBLISH_CHOOK void rpt_err (ERRORTYPE errType, int errNbr, ...);
PUBLISH_CHOOK void rpt_count (ERRORTYPE errtype, int  errcount, int errNbr, ...);
PUBLISH_CHOOK void set_err (char *funcname);
PUBLISH_CHOOK ERRORTYPE clr_err (ERRORTYPE error);
PUBLISH_CHOOK void _inc_fpe (void);
PUBLISH_CHOOK void enabl_fpe (void);
PUBLISH_CHOOK void dsabl_fpe (void);
PUBLISH_CHOOK void crash (void);
PUBLISH_CHOOK void setPrintFunc (ERRORTYPE (*)(ERRORTYPE, int, char*));

PUBLISH_CHOOK ERRORTYPE_t * get_error_status(void);
PUBLISH_CHOOK void clr_error_status (void);

#ifndef DSP_USE_ERROR_STATUS
PUBLISH_CHOOK ERRORTYPE err_file (FILE *fileptr);
#endif
#endif


#ifdef DSP_LIBRARY

/* errors.c */
PUBLISH_CHOOK void adifInitializeErrors (void);
PUBLISH_CHOOK void adifFatalError (ScanState_ptr ssp, int e);
PUBLISH_CHOOK void adifSevereError (ScanState_ptr ssp, int e);
PUBLISH_CHOOK void adifWarningError (ScanState_ptr ssp, int e);
PUBLISH_CHOOK void printErrors (FILE *errorFile);
PUBLISH_CHOOK char *adifErrorCodeToString (int e);
PUBLISH_CHOOK char *adifTokenToString (int t);

#endif

/* fftsr.c */
PUBLISH_CHOOK void cbitr2 (double *real, double *imag, int  n, int m);
PUBLISH_CHOOK void _fftsr (double *x, double *y, int  n, int m);

/* fft_filt.c */
PUBLISH_CHOOK ERRORTYPE len_fft       ( WAVEFORM *in_wf, int len,       WAVEFORM **out_wf);
PUBLISH_CHOOK ERRORTYPE fft_filt      ( WAVEFORM *wave, WAVEFORM *filt, WAVEFORM **out );
PUBLISH_CHOOK ERRORTYPE freq          ( WAVEFORM *wave,                 WAVEFORM **cpx );
PUBLISH_CHOOK ERRORTYPE freq_filt     ( WAVEFORM *wave, WAVEFORM *filt, WAVEFORM **cpx );
PUBLISH_CHOOK ERRORTYPE freq_mag      ( WAVEFORM *wave,                 WAVEFORM **pol );
PUBLISH_CHOOK ERRORTYPE freq_mag_filt ( WAVEFORM *wave, WAVEFORM *filt, WAVEFORM **pol );

/* free_mat.c */
PUBLISH_CHOOK ERRORTYPE free_mat (MATRIX *mat);

/* free_wf.c */
PUBLISH_CHOOK ERRORTYPE _wf_delete (WAVEFORM *wave);

#ifdef DSP_LIBRARY

/* file_extend.c */
#if !defined(VXWORKS)
PUBLISH_CHOOK char* file_extension (const char* in_name, const char* extension, BOOLEAN_t bAllowWhite);
#else
PUBLISH_CHOOK char *file_extension (char *in_name, char *extension);
#endif /* !VXWORKS */

/* functs.c */
PUBLISH_CHOOK int adifNextByte (void);
PUBLISH_CHOOK void adifPutByte (int c);
PUBLISH_CHOOK void adifAllocForDimension (int dimension, int  requestedSize);
PUBLISH_CHOOK void adifPutValue (int dimension, int  index, CurveNumber v);
PUBLISH_CHOOK CurveNumber adifGetValue (int dimension, int  index);
PUBLISH_CHOOK void adifFreeNumeric (Numeric n);
PUBLISH_CHOOK void adifFreeString32 (String32_ptr s);
PUBLISH_CHOOK void adifFreeDimension (Dimension_ptr dim);
PUBLISH_CHOOK void adifFreeIndependent (Independent_ptr ind);
PUBLISH_CHOOK void adifFreeDependent (Dependent_ptr dep);
PUBLISH_CHOOK void adifFreeTrace (Trace_ptr tr);
PUBLISH_CHOOK void adifFreeView (View_ptr vw);
PUBLISH_CHOOK void adifFreeDeltaDimension (DeltaDimension_ptr ddm);
PUBLISH_CHOOK void adifFreeDelta (Delta_ptr dlt);
PUBLISH_CHOOK void adifFreeCurve (Curve_ptr crv);
PUBLISH_CHOOK void adifFreePulse (Pulse_ptr pls);
PUBLISH_CHOOK void adifFreeValues (Values_ptr vls);
PUBLISH_CHOOK void adifFreeSine (Sine_ptr sn);
PUBLISH_CHOOK void adifFreeStatistics (Statistics_ptr st);
PUBLISH_CHOOK void adifFreeLocation (Location_ptr loc);
PUBLISH_CHOOK void adifFreeMeasurement (Measurements_ptr ms);
PUBLISH_CHOOK void adifFreeData (Data_ptr dt);
PUBLISH_CHOOK void adifFreeAdif (Adif_ptr adif);
PUBLISH_CHOOK Integer adifINT8ToInteger (unsigned byte);
PUBLISH_CHOOK Integer adifINT16ToInteger (unsigned * byte);
PUBLISH_CHOOK Integer adifINT32ToInteger (unsigned * byte);
PUBLISH_CHOOK Integer adifSINT16ToInteger (unsigned * byte);
PUBLISH_CHOOK Integer adifSINT32ToInteger (unsigned * byte);
PUBLISH_CHOOK Float adifSFP32ToFloat (unsigned * byte);
PUBLISH_CHOOK Float adifIFP32ToFloat (unsigned * byte);
PUBLISH_CHOOK Float adifSFP64ToFloat (unsigned * byte);
PUBLISH_CHOOK Float adifIFP64ToFloat (unsigned * byte);

#endif

/* gfft.c */
PUBLISH_CHOOK ERRORTYPE _gfft (double *xreal, double *ximag, int  alen, int  n, int m);
PUBLISH_CHOOK void _fftlen (int  wlen, int  *n, int *m);
PUBLISH_CHOOK void recurse (double *real, double *imag, int  n);

/* histogram.c */

#if defined(_TMS320C30) || defined(EMULATOR) || defined(_PPC7400)

PUBLISH_CHOOK ERRORTYPE histogram_cp_to_wf (unsigned captureAddress, int sampleCount, unsigned type, BOOLEAN_t zeroFlag, WAVEFORM *outWf);

#endif /* ifdef _TMS320C30 */


/* interleave_cp.c */

PUBLISH_CHOOK ERRORTYPE deinterleave_cp_to_wf (int offset,
	int samplesPerChannel, int interleaveFactor, int outWfType,
	char *outWfsName, WAVEFORM *outWfs[]);

/* irfft.c */
PUBLISH_CHOOK ERRORTYPE irfft (WAVEFORM *freq, WAVEFORM *time);

/* kaiser.c */
PUBLISH_CHOOK double Io (double x);
PUBLISH_CHOOK double kaiser_wndow (double beta, double iobeta, BOOLEAN_t odd, double n, double num);

/* inl_dnl_ramp_meas.c */
PUBLISH_CHOOK ERRORTYPE segments_to_wf (WAVEFORM **seg_wf, unsigned int  nbr_segs,
	unsigned int  nbr_bits, WAVEFORM *ret_hist_wf);
PUBLISH_CHOOK ERRORTYPE dnl_ramp (WAVEFORM *hist_wf, unsigned int  nbr_bits,
	WAVEFORM *ret_dnl_wf, double *ret_dnl_min_err, double *ret_dnl_max_err,
	unsigned int  *ret_dnl_min_loc, unsigned int  *ret_dnl_max_loc);
PUBLISH_CHOOK ERRORTYPE inl_ramp (WAVEFORM *hist_wf, WAVEFORM **seg_wf,
	WAVEFORM **weight_wf, unsigned int  nbr_segs, unsigned int  nbr_bits,
	WAVEFORM *ret_il_wf, WAVEFORM *ret_inl_wf, double *ret_inl_min_err,
	double *ret_inl_max_err, unsigned int  *ret_inl_min_loc,
	unsigned int  *ret_inl_max_loc);
PUBLISH_CHOOK ERRORTYPE offset_error_ramp (WAVEFORM *hist_wf, WAVEFORM *il_wf,
	unsigned int  nbr_bits, unsigned int  nbr_samples, double ramp_mag,
	double vref, double awg_vos, double *retOffsetError);
PUBLISH_CHOOK ERRORTYPE gain_error_ramp (WAVEFORM *hist_wf,
	unsigned int  nbr_bits, unsigned int  nbr_samples,
	unsigned int  count, double ramp_mag, double vref,
	double *retGainError);



/* marker.c */
/* 
   These functions are in a separate header file, marker_internal.h. 
*/
#include "marker_internal.h"

/* mc_arith.c */
PUBLISH_CHOOK ERRORTYPE mc_add (MATRIX *in, double rconst, MATRIX *out);
PUBLISH_CHOOK ERRORTYPE mc_sub (MATRIX *in, double rconst, MATRIX *out);
PUBLISH_CHOOK ERRORTYPE mc_mult (MATRIX *in, double rconst, MATRIX *out);
PUBLISH_CHOOK ERRORTYPE mc_div (MATRIX *in, double rconst, MATRIX *out);

/* mnprime.c */
PUBLISH_CHOOK ERRORTYPE mn_relative_prime (unsigned m, unsigned n,
	BOOLEAN_t *answer, unsigned count, unsigned *loM, unsigned *loN,
	unsigned *hiM, unsigned *hiN);

/* MuxDemux_cp.c */
PUBLISH_CHOOK ERRORTYPE demux_cp_to_wf( int offset,int samples,int count, int maskArr[], int type, char *name, WAVEFORM *outWfs[] );
PUBLISH_CHOOK ERRORTYPE mux_cp_to_wf(   int offset,int samples,int bitsPerSamp, int muxFactor, BOOLEAN_t lsb_first, int type, char *name, WAVEFORM **outWf );

/* orig_wdb.c */
PUBLISH_CHOOK ERRORTYPE _orig_wdb (int  size, int type, char *wfName, WAVEFORM **wave);

#ifdef DSP_LIBRARY

/* parser.c */
PUBLISH_CHOOK Adif_ptr adifParse (void);
PUBLISH_CHOOK Date_ptr DateValue (ParseState_ptr psp);
PUBLISH_CHOOK Time_ptr TimeValue (ParseState_ptr psp);

#endif

/* pls_ave.c */
PUBLISH_CHOOK ERRORTYPE pls_ave  (WAVEFORM* wave, int comp, int lead, int center, int trail, int n_av, int eoaa, double* level);

/* pls_calc.c */
PUBLISH_CHOOK ERRORTYPE _pls1_calc (WAVEFORM* wave, int comp, int first, int last, double top, double bottom, int n, int eoaa, double* tlevel, double* params);

/* pls_duty.c */
PUBLISH_CHOOK ERRORTYPE _pls1_dutyf (WAVEFORM* wave, int comp, int first, int last, double level, int num_samples, double* dutyf);

/* pls_edge.c */
PUBLISH_CHOOK ERRORTYPE _pls1_edg (WAVEFORM* wave, int comp, int l_index, int r_index, int dir, int n, int eoa, int* lead, int* trail, int* lead2);

/* pls_freq.c */
PUBLISH_CHOOK ERRORTYPE _pls1_freq (WAVEFORM* wave, int comp, int first, int last, double level, int num_samples, double* freq);

/* pls_hist.c */
PUBLISH_CHOOK ERRORTYPE _pls1_hist (WAVEFORM* wave, int comp, int l_index, int r_index, int hist, int n_bins, double* top, double* bottom);

/* pls_lvlf.c */
PUBLISH_CHOOK ERRORTYPE _lvlfnd (WAVEFORM* wave, int comp, int start, int dir, double level, int n, int eoaa, int* val);

/* pls_peri.c */
PUBLISH_CHOOK ERRORTYPE _pls1_period (WAVEFORM* wave, int comp, int first, int last, double level, int num_samples, double* period);

/* pls_posp.c */
PUBLISH_CHOOK double l1_interp (double data[], double x, int n);

/* pls_rout.c */
PUBLISH_CHOOK ERRORTYPE _inp_chk (WAVEFORM* wave, double beg, double end, int* dir, int* l_index, int* r_index);

/* pls_rtim.c */
PUBLISH_CHOOK ERRORTYPE _pls1_rtime (WAVEFORM* wave, int comp, int first, int last, double top, double bottom, int n, int eoaa, double* tlevel, double* arr);
PUBLISH_CHOOK ERRORTYPE _pls1_ftime (WAVEFORM* wave, int comp, int first, int last, double top, double bottom, int n, int eoaa, double* tlevel, double* arr);

/* polar.c */
PUBLISH_CHOOK void ptpol (double realnum, double imnum, double *magnum, double *phasenum);


#ifdef DSP_REENTRANT
/* randp_r.c */
PUBLISH_CHOOK double randu (int *prev_unum);
PUBLISH_CHOOK double randg (double mean, double std, int *prev_unum);
PUBLISH_CHOOK int initgaus (int  seed);
PUBLISH_CHOOK double randb (double prob, int *prev_num);
PUBLISH_CHOOK int initbin (int  seed);
#else
/* randp.c */
PUBLISH_CHOOK double randu (void);
PUBLISH_CHOOK void initunif (int  seed);
PUBLISH_CHOOK int  state_u (void);
PUBLISH_CHOOK double randg (double mean, double std);
PUBLISH_CHOOK void initgaus (int  seed);
PUBLISH_CHOOK int  state_g (void);
PUBLISH_CHOOK double randb (double prob);
PUBLISH_CHOOK void initbin (int  seed);
PUBLISH_CHOOK int  state_b (void);
#endif

/* ratios.c */
PUBLISH_CHOOK ERRORTYPE freq_mag (WAVEFORM *wave, WAVEFORM **pol);
PUBLISH_CHOOK ERRORTYPE weighted_max (WAVEFORM *wf, int nbr_harm,
  double *max, double *dcOffset, double *fundamental,
  double *noise, double *distortion);
PUBLISH_CHOOK ERRORTYPE weighted_max_filt (WAVEFORM * wf,WAVEFORM *filt,int
fundamental_bin, int nbr_harm,double *max,  double *dcOffset, double *fundamental, double *noise, double *distortion);

/* rectang.c */
PUBLISH_CHOOK void ptrect (double magnum, double phasenum, double *realnum, double *imnum);

/* rfft.c */
PUBLISH_CHOOK ERRORTYPE rfft (WAVEFORM *time, WAVEFORM *freq);


#ifdef DSP_LIBRARY

/* scan.c */
PUBLISH_CHOOK void adifInitScanner (ScanState_ptr ssp);
PUBLISH_CHOOK Token adifScan (ScanState_ptr ssp);
PUBLISH_CHOOK void adifComputeCRC (unsigned *crc, int b, unsigned * table);
PUBLISH_CHOOK void adifInitCRCLookupTable (Enumerated_Set checkType, unsigned * table);


#endif

/* scf_meas.c */
#ifdef DSP_REENTRANT
PUBLISH_CHOOK void compute_sine_curve (WAVEFORM *wave, double freq, double *retAmp, double *retOffset, double *retPhase, double *ymeanPtr);
#else
PUBLISH_CHOOK void compute_sine_curve (WAVEFORM *wave, double freq, double *retAmp, double *retOffset, double *retPhase);
#endif
/* ser_par.c */
#if defined(_TMS320C30) || defined(EMULATOR) || defined(_PPC7400)
PUBLISH_CHOOK ERRORTYPE ser_cp_to_par_wf (int offset, int num_samples, int frame, BOOLEAN_t lsb_first, int position, int wf_count, int wf_type, char *wf_name, WAVEFORM *par_wf[]);
PUBLISH_CHOOK ERRORTYPE par_cp_to_ser_wf (int offset, int num_samples, int frame, BOOLEAN_t lsb_first, int position, int wf_type, char *wf_name, WAVEFORM **ser_wf);
#endif

/* spline.c */
PUBLISH_CHOOK struct spline *alloc_spline (struct spline **s, int n);
PUBLISH_CHOOK void free_spline (struct spline *s);
PUBLISH_CHOOK int calc_spline (struct spline *s);
#ifdef DSP_REENTRANT
PUBLISH_CHOOK double eval_spline (struct spline *s, double u, int *index);
#else
PUBLISH_CHOOK double eval_spline (struct spline *s, double u);
#endif

/* te_meas.c */
PUBLISH_CHOOK ERRORTYPE te_meas_cp ( int offset, int num_samples, int position, double threshold, int num_cycles, BOOLEAN_t rising, int *first_edge_loc, int *num_cyc_returned, int *last_edge_loc );

/* units.c */
PUBLISH_CHOOK int ustrlen (char *s);
PUBLISH_CHOOK char *a_make_question (char *str);
PUBLISH_CHOOK char *a_div_units (char *s1, char *s2);
PUBLISH_CHOOK char *a_mult_units (char *s1, char *s2);
PUBLISH_CHOOK BOOLEAN_t cancel_units (char *str);
PUBLISH_CHOOK char *clean_units (char *str);
PUBLISH_CHOOK void clean_wfm (WAVEFORM *wf);
PUBLISH_CHOOK void copy_yunits (WAVEFORM *wf1, WAVEFORM *wf2);
PUBLISH_CHOOK char *den_cat (char *str, char *unit);
PUBLISH_CHOOK BOOLEAN_t den_repl (char *str, char *pattern, char *repl);
PUBLISH_CHOOK void div_units (char *num, char *den, char *buf);
PUBLISH_CHOOK void fft_units (int op, WAVEFORM *in, WAVEFORM *out);
PUBLISH_CHOOK char *getdenominator (char *thewholestr, char *buf, char *str, int *len_fnd);
PUBLISH_CHOOK char *getnumerator (char *buf, char *str, int *len_fnd);
PUBLISH_CHOOK char *getword (char *str, int *lenptr, BOOLEAN_t *qflag);
PUBLISH_CHOOK BOOLEAN_t group_units (char *gbuf, char *str, int ngrp);
PUBLISH_CHOOK BOOLEAN_t make_question (char *str);
PUBLISH_CHOOK void math2_units (int op, WAVEFORM *wf1, WAVEFORM *wf2, double dval);
PUBLISH_CHOOK void math3_units (int op, WAVEFORM *wf1, char *h2, char *v2, WAVEFORM *wf3);
PUBLISH_CHOOK void mult_units (char *s1, char *s2, char *buf);
PUBLISH_CHOOK int nearly_int (double n);
PUBLISH_CHOOK char *num_cat (char *str, char *unit);
PUBLISH_CHOOK BOOLEAN_t num_repl (char *str, char *pattern, char *repl);
PUBLISH_CHOOK void polrec_units (int op, WAVEFORM *in, WAVEFORM *out);
PUBLISH_CHOOK int str_extract (char *str, int n_ext, char *x_buf);
PUBLISH_CHOOK char *str_insert (char *buf, char *istr);
PUBLISH_CHOOK char *str_match (char *str, char *key, int xyz);
PUBLISH_CHOOK int units_cmp (char *str1, char *str2);


/* validcheck.c */
PUBLISH_CHOOK ERRORTYPE c_validateComp (WAVEFORM* wf, int comp);
PUBLISH_CHOOK ERRORTYPE c_validateWfs (WAVEFORM* wf1, WAVEFORM* wf2, BOOLEAN_t yFlag);
PUBLISH_CHOOK ERRORTYPE validWfCheck (WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE validcheck (WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE validcheckHelper (WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE validcheckLong (WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE sizecheck (WAVEFORM *wave, int minsize);

/* w_string.c */
PUBLISH_CHOOK void _del_strings (WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE _cp_strings (WAVEFORM *src, WAVEFORM *dst);
PUBLISH_CHOOK ERRORTYPE _cp_wstr (char *newstr, char **wstrloc);
PUBLISH_CHOOK void _del_wstr (char **wstrloc);

/* w_units.c */
PUBLISH_CHOOK ERRORTYPE wf_xunits (char *units, WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE wf_yunits (char *units, WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE wf_phunits (char *units, WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE wf_name (char *name, WAVEFORM *wave);


/* wf_awg.c */
PUBLISH_CHOOK ERRORTYPE wf_to_named_awg (char *name, WAVEFORM *wave, int ver, double minval, double maxval, unsigned int mincode, unsigned int maxcode);
PUBLISH_CHOOK ERRORTYPE wf_to_awg (WAVEFORM *wave, int ver, double minval, double maxval, unsigned int mincode, unsigned int maxcode);
PUBLISH_CHOOK ERRORTYPE awg_to_wf (char * filename, WAVEFORM **wave);
PUBLISH_CHOOK void awg_action_badFinish (int *up);
PUBLISH_CHOOK void awg_action_setPacketData (int *up, int packetId, int index, int data);
PUBLISH_CHOOK void awg_action_sequence (int *up, int packetId, int repeatCount, int waitFlag, int loopFlag, double cycleLength);

/* wf_capture.c */
PUBLISH_CHOOK ERRORTYPE cp_to_wf (char *filename, WAVEFORM **wave);

/* wf_conj.c */
PUBLISH_CHOOK ERRORTYPE wf_conj (WAVEFORM *in, WAVEFORM *out);

/* median_meas.c */
PUBLISH_CHOOK int cmpr (const void * x1, const void * x2);

/* wf_to_ad.c */
PUBLISH_CHOOK ERRORTYPE wf_to_adif ( WAVEFORM *wave, char *output_file, int ascii_mode);

/* wf_wav.c */
PUBLISH_CHOOK ERRORTYPE wf_to_afile (WAVEFORM *wave, char *filename, mk_list * list);
PUBLISH_CHOOK ERRORTYPE wf_to_file (WAVEFORM *wave, char *filename, mk_list * list);
PUBLISH_CHOOK ERRORTYPE file_to_wf (char *input_file, WAVEFORM **wave, mk_list ** list);

#ifdef DSP_LIBRARY

PUBLISH_CHOOK void put_string (FILE *fildes, char * the_string);
PUBLISH_CHOOK ERRORTYPE identification_stamp (FILE *fildes, WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE encode_stamp (FILE *fildes, WAVEFORM *wave);
PUBLISH_CHOOK BOOLEAN_t notnull (char *s);
PUBLISH_CHOOK ERRORTYPE x_dimension_stamp (FILE *fildes, WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE y_dimension_stamp (FILE *fildes, WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE trace_stamp (FILE *fildes, WAVEFORM *wave);
PUBLISH_CHOOK ERRORTYPE writearr (int ascmode, WAVEFORM *wave, FILE *fd);
PUBLISH_CHOOK ERRORTYPE data_stamp (FILE *fildes, WAVEFORM *wave, int ascmode);

#endif

/* wf_swav.c */
PUBLISH_CHOOK ERRORTYPE wf_to_swav (char *fileName, WAVEFORM *inWf, int parallelOutput, int nbrBits, double scaleFactor, double offset, int interleave_bitOrder, int encodeType);

/* wndow2.c */
PUBLISH_CHOOK double _wndow (int wd, double n, double num);
PUBLISH_CHOOK ERRORTYPE _wndowcheck (int wd);

/* zone_wf.c */
PUBLISH_CHOOK ERRORTYPE zone_wf (WAVEFORM *wave, int  begin, int  end,
  char *wfName, WAVEFORM **subwave);

/* wf_info.c*/ 
PUBLISH_CHOOK ERRORTYPE wf_set_info (
              WavePtr_t  wave,      /* pointer to waveform                 */
              char     * xunits,    /* X axis units                        */
              char     * yunits,    /* Y axis units                        */
              char     * phunits,   /* phase units                         */
              double     xscale,    /* X axis scale (sample interval)      */
              double     xoffset); /* X axis offset (in sample intervals) */

PUBLISH_CHOOK ERRORTYPE wf_get_info (
              WavePtr_t  wave,      /* pointer to waveform               */
              int      * asize,     /* number of elements in waveform    */
              int      * type,      /* waveform type (RREAL, CRECT, ...) */
              unsigned * aptr,      /* C30 memory address                */
              char     * name,      /* waveform name                     */
              char     * xunits,    /* X axis units                      */
              char     * yunits,    /* Y axis units                      */
              char     * phunits,   /* phase units                       */
              double   * xscale,    /* X axis scale (sample interval)    */
              double   * xoffset);  /*  axis offset (in sample intervals)*/

PUBLISH_CHOOK ERRORTYPE cross(
    WavePtr_t input, int comp, int start, int dir, double level, int n_cross,
    int n, int eoaa, double arr[]
);
PUBLISH_CHOOK ERRORTYPE cross_wf(
    WavePtr_t input, int comp, int start, int dir, double level, int n_cross,
    int n, int eoaa, char *wfName, WavePtr_t * outWf
);

#if defined(__cplusplus)
}
#endif

#endif /* INCLUDE_EXTERNS_H */


