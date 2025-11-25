#ifdef __STDC__
# define P_(s) s
#else
# define P_(s) ()
#endif

#if defined(vms)
	#  define Extern     globalref
	#  define ExternF	 globalref
#elif defined(_WIN32)
	
	#  define Extern	 extern
	
	#if defined(__cplusplus)
		#  define ExternF	 extern "C"
	#else
		#  define ExternF	 extern
	#endif
	
	#  define globaldef
#else
	#define Extern   extern
	
	#if defined(__cplusplus)
		#  define ExternF	 extern "C"
	#else
		#  define ExternF	 extern
	#endif	

	#  define globaldef
#endif

/* Following needed for function declarations further down */
typedef  ERRORTYPE (* SPLINEFUNC) P_((WAVEFORM *, int, CUBIC **));
typedef  double    (* DFUNC) P_((double));

/* adif_to_.c */
ExternF ERRORTYPE adif_to_wf P_((char *input_file, WAVEFORM **wave));

#ifdef DSP_LIBRARY

Extern FILE *infile;
Extern FILE *outfile;
Extern char msg[60];
ExternF double numeric P_((Numeric num));
Extern Dimension_ptr dimPtr;
Extern Dimension_ptr implicitDim[4];
Extern int implicitCount;
Extern int  implicitSize;
Extern Dimension_ptr explicitDim[4];
Extern int explicitCount;
Extern int explicitType[4];
Extern int type;
ExternF ERRORTYPE adifToWave P_((Adif_ptr adif, WAVEFORM **wave));
ExternF void getWaveData P_((double *arr, int type, int  limit));
ExternF unsigned recode P_((char *s));

#endif

/* average_wf.c */
ExternF ERRORTYPE average_wf P_((WAVEFORM *inWf, int numAverages, WAVEFORM *outWf));
ExternF ERRORTYPE step_average_wf P_((WAVEFORM *in, double start, double window, double step, WAVEFORM *out ));
ExternF ERRORTYPE step_average_deinterleave_wf P_((WAVEFORM *in, double start, double window, double step, int interleaveFactor, WAVEFORM* out[]));

/* alloc.c */
ExternF double *mk_array P_((int  size, int type, BOOLEAN_t initFlag));
ExternF void *mk_block P_((unsigned size));
ExternF char *mk_string P_((unsigned size));
ExternF void fr_array P_((double *arrayptr));
ExternF void fr_block P_((void *blkptr));
ExternF void fr_string P_((char *strptr));
/* arr_to_w.c */
ExternF ERRORTYPE arr_to_wf P_((double *arrayptr, int  size, int type,
	char *wfName, WAVEFORM **wave));
/* array.c */
ExternF ERRORTYPE _mk_dblarr P_((int  numelem, double **dblptr));
ExternF ERRORTYPE _fr_dblarr P_((double *dblptr));

#ifdef DSP_LIBRARY

/* awg_parse.c */
ExternF ERRORTYPE Awg_parse P_((FILE *fp, int *up, AWG_ACTIONS *awg_act));

#endif

/* cconv.c */
ExternF ERRORTYPE cconv(WAVEFORM *in1, WAVEFORM *in2, WAVEFORM *out);

/* chebyshev.c */
ExternF ERRORTYPE chebyshev P_((WAVEFORM *inwav, int comp, double per, double twidth, double ripple, WAVEFORM *outwav));
/* chkpolre.c */
ExternF ERRORTYPE _chkpolrec P_((WAVEFORM *rect, WAVEFORM *pol, int  *len));
/* wf_codes.c */
ExternF ERRORTYPE wf_decode P_((WAVEFORM *inwf, int conv, WAVEFORM *outwf,
	int optarg));
ExternF ERRORTYPE wf_encode P_((WAVEFORM *inwf, int conv, WAVEFORM *outwf,
	int optarg));

/* CompCheck.c */
ExternF ERRORTYPE wfCompCheck        ( WAVEFORM *wave, int comp ) ;
ExternF ERRORTYPE wfCompCheckNotLong ( WAVEFORM *wave, int comp );
ExternF ERRORTYPE wfCompCheckLong    ( WAVEFORM *wave, int comp );

/* concor.c */
ExternF ERRORTYPE fconv P_((WAVEFORM *x, WAVEFORM *y, WAVEFORM *z));
ExternF ERRORTYPE fcorr P_((WAVEFORM *x, WAVEFORM *y, WAVEFORM *z));
/* copy_mat.c */
ExternF ERRORTYPE copy_mat P_((MATRIX *inmat, MATRIX **outmat));
/* copy_wf.c */
ExternF ERRORTYPE copy_wf P_((WAVEFORM *inwave, char *newName, WAVEFORM **outwave));
/* cot.c */
ExternF double cot P_((double x));
ExternF double acot P_((double x));
/* cp_mat.c */
ExternF ERRORTYPE _cp_mat P_((MATRIX *inmat, MATRIX **outmat));
/* cp_mat_ar.c */
ExternF void _cp_mat_arr P_((MATRIX *inmat, MATRIX *outmat));
/* cp_struc.c */
ExternF void _cp_wdb P_((WAVEFORM *inwave, WAVEFORM *outwave));
/* cp_wf.c */
ExternF ERRORTYPE _cp_wf P_((WAVEFORM *inwave, WAVEFORM **outwave));
/* cp_wf_ar.c */
ExternF ERRORTYPE _cp_wf_arr P_((WAVEFORM *inwf, WAVEFORM *outwf));
/* create_mat.c */
ExternF ERRORTYPE create_mat P_((int  rows, int  cols, int type, MATRIX **matrix));
/* create_w.c */
ExternF ERRORTYPE create_wf P_((int  size, int type, char *wfName, WAVEFORM **wave));
ExternF ERRORTYPE create_uninit_wf P_((int  size, int type, char *wfName, WAVEFORM **wave));

/* cross.c */
ExternF ERRORTYPE cross(WAVEFORM *input, int comp, int start, int dir, double level, int n_cross, int n, int eoaa, double arr[]);
ExternF ERRORTYPE cross_wf(WAVEFORM *input, int comp, int start, int dir, double level, int n_cross, int n, int eoaa, char *wfName, WAVEFORM **outWf);

/* cubic.c */
ExternF void setFP(double fp0, double fpn);
ExternF CUBIC *mk_poly(int npoints);
ExternF void fr_poly(CUBIC *s);
ExternF ERRORTYPE linear_spline(WAVEFORM *in, int comp, CUBIC **poly);
ExternF ERRORTYPE natural_spline(WAVEFORM *in, int comp, CUBIC **poly);
ExternF ERRORTYPE clamped_spline(WAVEFORM *in, int comp, CUBIC **poly);
ExternF ERRORTYPE pt_interp(WAVEFORM *in, int comp, CUBIC *poly, double X, double *Y);
ExternF ERRORTYPE interpolate(WAVEFORM *in, int comp, SPLINEFUNC sf, CUBIC **poly, WAVEFORM *out);
ExternF ERRORTYPE xy_to_wf(int npoints, WAVEFORM *xWf, WAVEFORM *yWf, char *wfName, WAVEFORM **wave);
ExternF ERRORTYPE clamp_spline_interp(WAVEFORM *in, int comp, WAVEFORM *out);
ExternF ERRORTYPE natl_spline_interp(WAVEFORM *in, int comp, WAVEFORM *out);

/* df_to_wf.c */
ExternF ERRORTYPE df_to_wf P_((char *fname, int ab, int inType, int soOften, int first, WAVEFORM **wave));
/* diff.c */
ExternF ERRORTYPE diff P_((WAVEFORM *in, WAVEFORM *out));
/* dig_corr.c */
ExternF ERRORTYPE dig_corr P_((WAVEFORM *inWf, WAVEFORM *corrWf, int bit_mask, double offset, double *corr_idx, int *status));
/* enob_meas.c */
ExternF ERRORTYPE enob_meas P_((WAVEFORM *wave, double full_scale, double eps_w, double eps_ph, double *bits));
/* eoaa.c */
ExternF double _getx P_((WAVEFORM *x, int comp, int  index, int eoaa));
ExternF ERRORTYPE _checkeoaa P_((int eoaa));
/* eq_fir.c */
ExternF ERRORTYPE eq_fir P_((FSPEC *fspec, double sampFreq, BOOLEAN_t fullh, WAVEFORM *h, WAVEFORM *ext, double *dev));
/* eq_fuser.c */
ExternF double eq_fmag P_((FSPEC *fspec, int bandno, double freq));
ExternF double eq_fweight P_((FSPEC *fspec, int bandno, double freq));
/* error.c */
ExternF void rpt_err P_((ERRORTYPE errType, int errNbr, ...));
ExternF void rpt_count P_((ERRORTYPE errtype, int  errcount, int errNbr, ...));
ExternF void set_err P_((char *funcname));
ExternF ERRORTYPE clr_err P_((ERRORTYPE error));
ExternF void _inc_fpe P_((void));
ExternF ERRORTYPE err_file P_((FILE *fileptr));
ExternF void enabl_fpe P_((void));
ExternF void dsabl_fpe P_((void));
ExternF void crash P_((void));
ExternF void setPrintFunc P_((ERRORTYPE (*)(ERRORTYPE, int, char*)));

ExternF void clr_error_status P_((void));
ExternF ERRORTYPE_t * get_error_status P_((void));

#ifdef DSP_LIBRARY

/* errors.c */
ExternF void adifInitializeErrors P_((void));
ExternF void adifFatalError P_((ScanState_ptr ssp, int e));
ExternF void adifSevereError P_((ScanState_ptr ssp, int e));
ExternF void adifWarningError P_((ScanState_ptr ssp, int e));
ExternF void printErrors P_((FILE *errorFile));
ExternF char *adifErrorCodeToString P_((int e));
ExternF char *adifTokenToString P_((int t));

#endif

/* fft.c */
ExternF ERRORTYPE fft P_((WAVEFORM *in, WAVEFORM *out));
/* fftsr.c */
ExternF void cbitr2 P_((double *real, double *imag, int  n, int m));
ExternF void _fftsr P_((double *x, double *y, int  n, int m));
/* filter.c */
ExternF ERRORTYPE low_pass P_((double samp_freq, double pass_freq, int  length,
	char *hName, char *extName, WAVEFORM **h, WAVEFORM **ext, double *dev));
ExternF ERRORTYPE high_pass P_((double samp_freq, double pass_freq, int  length,
	char *hName, char *extName, WAVEFORM **h, WAVEFORM **ext, double *dev));
ExternF ERRORTYPE band_pass P_((double samp_freq, double low_freq,
	double high_freq, int  length, char *hName, char *extName,
	WAVEFORM **h, WAVEFORM **ext, double *dev));
ExternF ERRORTYPE band_stop P_((double samp_freq, double low_freq,
	double high_freq, int  length, char *hName, char *extName,
	WAVEFORM **h, WAVEFORM **ext, double *dev));
ExternF ERRORTYPE c_weight P_((double smpInterval, int length, char *name,
	WAVEFORM **outWf));
ExternF ERRORTYPE p_weight P_((double smpInterval, int length, char *name,
	WAVEFORM **outWf));
/* fft_filt.c */
ExternF ERRORTYPE len_fft       ( WAVEFORM *in_wf, int len,       WAVEFORM **out_wf);
ExternF ERRORTYPE fft_filt      ( WAVEFORM *wave, WAVEFORM *filt, WAVEFORM **out );
ExternF ERRORTYPE freq          ( WAVEFORM *wave,                 WAVEFORM **cpx );
ExternF ERRORTYPE freq_filt     ( WAVEFORM *wave, WAVEFORM *filt, WAVEFORM **cpx );
ExternF ERRORTYPE freq_mag      ( WAVEFORM *wave,                 WAVEFORM **pol );
ExternF ERRORTYPE freq_mag_filt ( WAVEFORM *wave, WAVEFORM *filt, WAVEFORM **pol );

/* free_mat.c */
ExternF ERRORTYPE free_mat P_((MATRIX *mat));
/* free_wf.c */
ExternF ERRORTYPE free_wf P_((WAVEFORM *wave));
ExternF ERRORTYPE _wf_delete P_((WAVEFORM *wave));

#ifdef DSP_LIBRARY

/* file_extend.c */
ExternF char* file_extension P_((const char* in_name, const char* extension, BOOLEAN_t bAllowWhite));


/* functs.c */
ExternF int adifNextByte P_((void));
ExternF void adifPutByte P_((int c));
ExternF void adifAllocForDimension P_((int dimension, int  requestedSize));
ExternF void adifPutValue P_((int dimension, int  index, CurveNumber v));
ExternF CurveNumber adifGetValue P_((int dimension, int  index));
ExternF void adifFreeNumeric P_((Numeric n));
ExternF void adifFreeString32 P_((String32_ptr s));
ExternF void adifFreeDimension P_((Dimension_ptr dim));
ExternF void adifFreeIndependent P_((Independent_ptr ind));
ExternF void adifFreeDependent P_((Dependent_ptr dep));
ExternF void adifFreeTrace P_((Trace_ptr tr));
ExternF void adifFreeView P_((View_ptr vw));
ExternF void adifFreeDeltaDimension P_((DeltaDimension_ptr ddm));
ExternF void adifFreeDelta P_((Delta_ptr dlt));
ExternF void adifFreeCurve P_((Curve_ptr crv));
ExternF void adifFreePulse P_((Pulse_ptr pls));
ExternF void adifFreeValues P_((Values_ptr vls));
ExternF void adifFreeSine P_((Sine_ptr sn));
ExternF void adifFreeStatistics P_((Statistics_ptr st));
ExternF void adifFreeLocation P_((Location_ptr loc));
ExternF void adifFreeMeasurement P_((Measurements_ptr ms));
ExternF void adifFreeData P_((Data_ptr dt));
ExternF void adifFreeAdif P_((Adif_ptr adif));
ExternF Integer adifINT8ToInteger P_((unsigned byte));
ExternF Integer adifINT16ToInteger P_((unsigned * byte));
ExternF Integer adifINT32ToInteger P_((unsigned * byte));
ExternF Integer adifSINT16ToInteger P_((unsigned * byte));
ExternF Integer adifSINT32ToInteger P_((unsigned * byte));
ExternF Float adifSFP32ToFloat P_((unsigned * byte));
ExternF Float adifIFP32ToFloat P_((unsigned * byte));
ExternF Float adifSFP64ToFloat P_((unsigned * byte));
ExternF Float adifIFP64ToFloat P_((unsigned * byte));

#endif

/* gfft.c */
ExternF ERRORTYPE _gfft P_((double *xreal, double *ximag, int  alen, int  n, int m));
ExternF void _fftlen P_((int  wlen, int  *n, int *m));
ExternF void recurse P_((double *real, double *imag, int  n));

/* GroupDelay.c */
ExternF ERRORTYPE group_delay( WAVEFORM *out_wf, WAVEFORM *ref_wf, double bw_limit, char *grp_dly_wf_name, WAVEFORM **grp_dly_wf, char *freq_rsp_wf_name, WAVEFORM **freq_rsp_wf );

/* histogram.c */

#if defined(_TMS320C30) || defined(EMULATOR)

ExternF ERRORTYPE histogram_cp_to_wf P_((unsigned captureAddress, int sampleCount, unsigned type, BOOLEAN_t zeroFlag, WAVEFORM *outWf));

#endif /* ifdef _TMS320C30 */

ExternF ERRORTYPE histogram_wf_to_wf P_((WAVEFORM *inWf, unsigned type, BOOLEAN_t zeroFlag, WAVEFORM *outWf));

/* ifft.c */
ExternF ERRORTYPE ifft P_((WAVEFORM *in, WAVEFORM *out));
/* int.c */
ExternF ERRORTYPE wf_integr_s P_((WAVEFORM *in, WAVEFORM *out));
ExternF ERRORTYPE w_integr_sf P_((DFUNC func, double first, double last, WAVEFORM *out));
ExternF ERRORTYPE wf_integr_t P_((WAVEFORM *in, WAVEFORM *out));
ExternF ERRORTYPE w_integr_tf P_((DFUNC func, double first, double last, WAVEFORM *out));
ExternF ERRORTYPE wf_area P_((WAVEFORM *wave, int  first, int  last, double *area));

/* interleave.c */

ExternF ERRORTYPE deinterleave_wf_to_wf P_((WAVEFORM *inWfs,
	int interleaveFactor, int outWfType, char *outWfsName,
	WAVEFORM *outWfs[]));
ExternF ERRORTYPE interleave_wf_to_wf P_((int interleaveFactor,
	WAVEFORM *inWfs[], int outWfType, char *outWfName, WAVEFORM **outWf));

/* interleave_cp.c */

ExternF ERRORTYPE deinterleave_cp_to_wf P_((int offset,
	int samplesPerChannel, int interleaveFactor, int outWfType,
	char *outWfsName, WAVEFORM *outWfs[]));
/* irfft.c */
ExternF ERRORTYPE irfft P_((WAVEFORM *freq, WAVEFORM *time));
/* kaiser.c */
ExternF double Io P_((double x));
ExternF double kaiser_wndow P_((double beta, double iobeta, BOOLEAN_t odd, double n, double num));
ExternF ERRORTYPE kaiser P_((WAVEFORM *inwav, int comp, double per, double att, WAVEFORM *outwav));

/* inl_dnl_ramp_meas.c */
ExternF ERRORTYPE segments_to_wf P_((WAVEFORM **seg_wf, unsigned int  nbr_segs,
	unsigned int  nbr_bits, WAVEFORM *ret_hist_wf));
ExternF ERRORTYPE dnl_ramp P_((WAVEFORM *hist_wf, unsigned int  nbr_bits,
	WAVEFORM *ret_dnl_wf, double *ret_dnl_min_err, double *ret_dnl_max_err,
	unsigned int  *ret_dnl_min_loc, unsigned int  *ret_dnl_max_loc));
ExternF ERRORTYPE inl_ramp P_((WAVEFORM *hist_wf, WAVEFORM **seg_wf,
	WAVEFORM **weight_wf, unsigned int  nbr_segs, unsigned int  nbr_bits,
	WAVEFORM *ret_il_wf, WAVEFORM *ret_inl_wf, double *ret_inl_min_err,
	double *ret_inl_max_err, unsigned int  *ret_inl_min_loc,
	unsigned int  *ret_inl_max_loc));
ExternF ERRORTYPE offset_error_ramp P_((WAVEFORM *hist_wf, WAVEFORM *il_wf,
	unsigned int  nbr_bits, unsigned int  nbr_samples, double ramp_mag,
	double vref, double awg_vos, double *retOffsetError));
ExternF ERRORTYPE gain_error_ramp P_((WAVEFORM *hist_wf,
	unsigned int  nbr_bits, unsigned int  nbr_samples,
	unsigned int  count, double ramp_mag, double vref,
	double *retGainError));
ExternF ERRORTYPE inl_dnl_ramp_meas P_(( unsigned int  nbr_segs,
	WAVEFORM  **lin_wf, unsigned int  nbr_bits, unsigned int  count,
	double ramp_mag, double vref,
	double awg_vos, WAVEFORM *ret_hist_wf, WAVEFORM *ret_dnl_wf,
	WAVEFORM *ret_inl_wf, double *ret_offset_error,
	double *ret_gain_error));

/* dnl_sine_meas.c */
ExternF ERRORTYPE inl_dnl_sine_meas P_((WAVEFORM *histWf, double fullScale,
	double actlAmp, unsigned int missingCodeThreshold,
	WAVEFORM **dnlWf, WAVEFORM **inlWf, double *retOffset_err,
	double *retFS_err, int *retMissingCodes));
ExternF ERRORTYPE inl_dnl_name_sine_meas P_((WAVEFORM* histWf, double fullScale,
	double actlAmp, unsigned int missingCodeThreshold, char* dnlName,
	WAVEFORM** dnlWf, char* inlName, WAVEFORM** inlWf,
	double* retOffset_err, double* retFS_err, int* retMissingCodes));
ExternF ERRORTYPE dnl_sine_meas P_((int *hist, int length, double full_scale,
	double amplitude, int num_bits, double *result));

/* mag_meas.c */
ExternF ERRORTYPE mag_meas( WAVEFORM *wf_in, WAVEFORM *filter, int count, int bin_array[], double mag_array[], double phase_array[]);

/* marker.c */
ExternF ERRORTYPE Mk_createMarkerList P_((mk_list ** list));
ExternF ERRORTYPE Mk_addMarker P_((mk_list * list, double xCoord, double yCoord, char * type, char * label));
ExternF ERRORTYPE Mk_viewType P_((mk_list * list, char ** type));
ExternF ERRORTYPE Mk_viewTypes P_((mk_list * list, char *** types, int * count));
ExternF ERRORTYPE Mk_viewCoord P_((mk_list * list, double * xCoord, double * yCoord));
ExternF ERRORTYPE Mk_viewLabel P_((mk_list * list, char ** label));
ExternF ERRORTYPE Mk_modifyCoord P_((mk_list * list, double xCoord, double yCoord));
ExternF ERRORTYPE Mk_modifyLabel P_((mk_list * list, char * label));
ExternF ERRORTYPE Mk_addIntData P_((mk_list * list, char * label, int data));
ExternF ERRORTYPE Mk_addDblData P_((mk_list * list, char * label, double data));
ExternF ERRORTYPE Mk_addTextData P_((mk_list * list, char * label, char * data));
ExternF ERRORTYPE Mk_viewIntData P_((mk_list * list, char * label, int * data));
ExternF ERRORTYPE Mk_viewDblData P_((mk_list * list, char * label, double * data));
ExternF ERRORTYPE Mk_viewTextData P_((mk_list * list, char * label, char ** data));
ExternF ERRORTYPE Mk_modifyIntData P_((mk_list * list, char * label, int data));
ExternF ERRORTYPE Mk_modifyDblData P_((mk_list * list, char * label, double data));
ExternF ERRORTYPE Mk_modifyTextData P_((mk_list * list, char * label, char * data));
ExternF ERRORTYPE Mk_deleteData P_((mk_list * list, char * dataLabel));
ExternF ERRORTYPE Mk_deleteMarker P_((mk_list * list));
ExternF ERRORTYPE Mk_deleteList P_((mk_list * list));
ExternF ERRORTYPE Mk_copyList P_((mk_list * oldList, mk_list ** newList));
ExternF ERRORTYPE Mk_findFirst P_((mk_list * list, char * type));
ExternF ERRORTYPE Mk_findNext P_((mk_list * list, char * type));
ExternF ERRORTYPE Mk_findPrev P_((mk_list * list, char * type));
ExternF ERRORTYPE Mk_findLocation P_((mk_list * list, char * type, double startCoord));
ExternF ERRORTYPE Mk_viewCurr P_((mk_list * list, MARKER_POS * curr));
ExternF ERRORTYPE Mk_setCurr P_((mk_list * list, MARKER_POS curr));
ExternF ERRORTYPE Mk_viewDataCount P_((mk_list * list, int * count));
ExternF ERRORTYPE Mk_viewData P_((mk_list * list, int * count, mk_data_def * data));

/* mc_arith.c */
ExternF ERRORTYPE mc_add P_((MATRIX *in, double rconst, MATRIX *out));
ExternF ERRORTYPE mc_sub P_((MATRIX *in, double rconst, MATRIX *out));
ExternF ERRORTYPE mc_mult P_((MATRIX *in, double rconst, MATRIX *out));
ExternF ERRORTYPE mc_div P_((MATRIX *in, double rconst, MATRIX *out));
/* mean_std_meas.c */
ExternF ERRORTYPE mean_std_meas P_((WAVEFORM *wav, int comp, double *mean, double *std, double *var, double *rms));
ExternF ERRORTYPE mean_std_idx_meas P_((WAVEFORM *wav, int comp, int start, int stop, double *mean, double *std, double *var, double *rms));

/* min_max_meas.c */
ExternF ERRORTYPE min_max_meas P_((WAVEFORM *wav, int comp, double *minval, double *maxval, int  *minloc, int  *maxloc));
ExternF ERRORTYPE min_max_idx_meas P_((WAVEFORM *wav, int comp, register int start, register int stop, double *minval, double *maxval, int  *minloc, int  *maxloc));
/* mnprime.c */
ExternF ERRORTYPE mn_relative_prime P_((unsigned m, unsigned n,
	BOOLEAN_t *answer, unsigned count, unsigned *loM, unsigned *loN,
	unsigned *hiM, unsigned *hiN));

/* MuxDemux.c */
ExternF ERRORTYPE demux_wf_to_wf( WAVEFORM *inWf,        int count, int maskArr[], int type, char *name, WAVEFORM *outWfs[] );
ExternF ERRORTYPE mux_wf_to_wf  ( WAVEFORM *inWf,        int bitsPerSamp, int muxFactor, BOOLEAN_t lsb_first, int type, char *name, WAVEFORM **outWf );

/* MuxDemux_cp.c */
ExternF ERRORTYPE demux_cp_to_wf( int offset,int samples,int count, int maskArr[], int type, char *name, WAVEFORM *outWfs[] );
ExternF ERRORTYPE mux_cp_to_wf(   int offset,int samples,int bitsPerSamp, int muxFactor, BOOLEAN_t lsb_first, int type, char *name, WAVEFORM **outWf );

/* num.c */
ExternF ERRORTYPE read_num P_((WAVEFORM *wave, int comp, int  index, double *num));
ExternF ERRORTYPE write_num P_((double num, int comp, int  index, WAVEFORM *wave));

/* options.c */
ExternF int getFileParseOptions(void);
ExternF void setFileParseOptions(int nParseOptions);

/* orig_wdb.c */
ExternF ERRORTYPE _orig_wdb P_((int  size, int type, char *wfName, WAVEFORM **wave));
/* os_meas.c */
ExternF ERRORTYPE os_meas P_((WAVEFORM *wave, int comp, double deltat, double zone, BOOLEAN_t rising, double *overshoot, int  *location));
ExternF ERRORTYPE us_meas P_((WAVEFORM *wave, int comp, double deltat, double zone, BOOLEAN_t rising, double *undershoot, int  *location));

#ifdef DSP_LIBRARY

/* parser.c */
ExternF Adif_ptr adifParse P_((void));
ExternF Date_ptr DateValue P_((ParseState_ptr psp));
ExternF Time_ptr TimeValue P_((ParseState_ptr psp));

#endif

/* pls_amp.c */
ExternF ERRORTYPE pls_amp P_((WAVEFORM* wave, int comp, double lead, double trail, double ref, int n_av, double* ctr_level, double* ref_level));
/* pls_ave.c */
ExternF ERRORTYPE pls_ave  P_((WAVEFORM* wave, int comp, int lead, int center, int trail, int n_av, int eoaa, double* level));
/* pls_calc.c */
ExternF ERRORTYPE _pls1_calc P_((WAVEFORM* wave, int comp, int first, int last, double top, double bottom, int n, int eoaa, double* tlevel, double* params));
ExternF ERRORTYPE pls_calc P_((WAVEFORM* wave, int comp, double beg, double end, double top, double bottom, int n, double* level, double* params));
/* pls_duty.c */
ExternF ERRORTYPE _pls1_dutyf P_((WAVEFORM* wave, int comp, int first, int last, double level, int num_samples, double* dutyf));
ExternF ERRORTYPE pls_dutyf P_((WAVEFORM* wave, int comp, double beg, double end, int num_samples, double* dutyf));
/* pls_edge.c */
ExternF ERRORTYPE _pls1_edg P_((WAVEFORM* wave, int comp, int l_index, int r_index, int dir, int n, int eoa, int* lead, int* trail, int* lead2));
ExternF ERRORTYPE pls_edge P_((WAVEFORM* wave, int comp, double beg, double end, int n, double* lead, double* trail, double* lead2));
/* pls_freq.c */
ExternF ERRORTYPE _pls1_freq P_((WAVEFORM* wave, int comp, int first, int last, double level, int num_samples, double* freq));
ExternF ERRORTYPE pls_freq P_((WAVEFORM* wave, int comp, double beg, double end, int num_samples, double* freq));
/* pls_hist.c */
ExternF ERRORTYPE _pls1_hist P_((WAVEFORM* wave, int comp, int l_index, int r_index, int hist, int n_bins, double* top, double* bottom));
ExternF ERRORTYPE pls_hist P_((WAVEFORM* wave, int comp, double beg, double end, int hist, int n_bins, double* top, double* bottom));
/* pls_lvlf.c */
ExternF ERRORTYPE _lvlfnd P_((WAVEFORM* wave, int comp, int start, int dir, double level, int n, int eoaa, int* val));
/* pls_meas.c */
ExternF ERRORTYPE pls_meas P_((WAVEFORM* wave, int comp, double beg, double end, int hist, int n, double* tlevel, double* params));
/* pls_negp.c */
ExternF ERRORTYPE pls_negpk P_((WAVEFORM* wave, int comp, double beg, double end, double* pkloc, double* pkval));
/* pls_pamp.c */
ExternF ERRORTYPE pls_pamp P_((WAVEFORM* wave, int comp, double beg, double end, int n_av, int n, double* top, double* bottom));
/* pls_peri.c */
ExternF ERRORTYPE _pls1_period P_((WAVEFORM* wave, int comp, int first, int last, double level, int num_samples, double* period));
ExternF ERRORTYPE pls_period P_((WAVEFORM* wave, int comp, double beg, double end, int num_samples, double* period));
/* pls_pkfi.c */
ExternF ERRORTYPE pls_pkfind P_((WAVEFORM* wave, int comp, double beg, double end, double rel_amp, double fract, double* pk_loc, double* pk_amp));
/* pls_posp.c */
ExternF double l1_interp P_((double data[], double x, int n));
ExternF ERRORTYPE pls_pospk P_((WAVEFORM* wave, int comp, double beg, double end, double* pkloc, double* pkval));
/* pls_rout.c */
ExternF ERRORTYPE _inp_chk P_((WAVEFORM* wave, double beg, double end, int* dir, int* l_index, int* r_index));
/* pls_rtim.c */
ExternF ERRORTYPE _pls1_rtime P_((WAVEFORM* wave, int comp, int first, int last, double top, double bottom, int n, int eoaa, double* tlevel, double* arr));
ExternF ERRORTYPE _pls1_ftime P_((WAVEFORM* wave, int comp, int first, int last, double top, double bottom, int n, int eoaa, double* tlevel, double* arr));
ExternF ERRORTYPE pls_rtime P_((WAVEFORM* wave, int comp, double beg, double end, double top, double bottom, int n, double* tlevel, double* arr));
ExternF ERRORTYPE pls_ftime P_((WAVEFORM* wave, int comp, double beg, double end, double top, double bottom, int n, double* tlevel, double* arr));

/* polar.c */
ExternF void ptpol P_((double realnum, double imnum, double *magnum, double *phasenum));
ExternF ERRORTYPE polar P_((WAVEFORM *rect, WAVEFORM *pol));

/* ramp.c */
ExternF ERRORTYPE segmented_ramp P_((WavePtr_t inWf, int nsegs, int nconst, BOOLEAN_t firstConst, int ahilo, int segSize, WavePtr_t outWf));
ExternF ERRORTYPE best_fit P_((WavePtr_t inWf, WavePtr_t inlWf, WavePtr_t dnlWf, double* offset, double* gain, double* lsb, double* chi2, double* sigDat, double* sigOffset, double* sigGain));

/* randp.c */
ExternF double randu P_((void));
ExternF void initunif P_((int  seed));
ExternF int  state_u P_((void));
ExternF double randg P_((double mean, double std));
ExternF void initgaus P_((int  seed));
ExternF int  state_g P_((void));
ExternF double randb P_((double prob));
ExternF void initbin P_((int  seed));
ExternF int  state_b P_((void));

/* ratios.c */
ExternF ERRORTYPE freq_mag P_((WAVEFORM *wave, WAVEFORM **pol));
ExternF ERRORTYPE weighted_max P_((WAVEFORM *wf, int nbr_harm,
	double *max, double *dcOffset, double *fundamental,
	double *noise, double *distortion));
ExternF ERRORTYPE weighted_max_filt (WAVEFORM * wf,WAVEFORM *filt,int
fundamental_bin, int nbr_harm,double *max,  double *dcOffset, double *fundamental, double *noise, double *distortion);
ExternF ERRORTYPE ratios_meas P_((WAVEFORM *wave, int nbr_harm,
	double *rms_noise, double *SNR, double *SDR, double *SNDR,
	double *magFund, double *dcOffset));
ExternF ERRORTYPE ratios_filt_meas (WAVEFORM * wf,WAVEFORM *filt,int
fundamental_bin, int nbr_harm,double *rms_noise, double *SNR,   double *SDR,     double *SNDR, double *magFund, double *dcOffset);
ExternF ERRORTYPE imd_meas P_((WAVEFORM *wave, int count, double f1,
	double f2, double *result));
ExternF ERRORTYPE ratios_step_meas P_((WAVEFORM *inWf, double start, double window, double step,
	int nbr_harm,
	WAVEFORM *rms_noise, WAVEFORM *SNR, WAVEFORM *SDR, WAVEFORM *SNDR, WAVEFORM *magFund, WAVEFORM *dcOffset));
ExternF ERRORTYPE ratios_step_filt_meas P_((WAVEFORM *inWf, double start, double window, double step,
	WAVEFORM *filt, int fundamental_bin, int nbr_harm,
	WAVEFORM *rms_noise, WAVEFORM *SNR, WAVEFORM *SDR, WAVEFORM *SNDR, WAVEFORM *magFund, WAVEFORM *dcOffset));

/* rectang.c */
ExternF void ptrect P_((double magnum, double phasenum, double *realnum, double *imnum));
ExternF ERRORTYPE rectang P_((WAVEFORM *pol, WAVEFORM *rect));

/* reorder.c */
ExternF ERRORTYPE reorder_wf ( WAVEFORM *wave_in, int in_cycles,
            int out_cycles, double phase, WAVEFORM *wave_out,
            int *idx_start, int *idx_incr);

/* rfft.c */
ExternF ERRORTYPE rfft P_((WAVEFORM *time, WAVEFORM *freq));

#ifdef DSP_LIBRARY

/* scan.c */
ExternF void adifInitScanner P_((ScanState_ptr ssp));
ExternF Token adifScan P_((ScanState_ptr ssp));
ExternF void adifComputeCRC P_((unsigned *crc, int b, unsigned * table));
ExternF void adifInitCRCLookupTable P_((Enumerated_Set checkType, unsigned * table));

#endif

/* scf_meas.c */
ExternF void compute_sine_curve P_((WAVEFORM *wave, double freq, double *retAmp, double *retOffset, double *retPhase));
ExternF ERRORTYPE scf_meas P_((WAVEFORM *wave, double eps_w, double eps_ph, double startFreq, double *retAmp, double *retOffset, double *retFreq, double *retPhase));

/* ser_par.c */
#if defined(_TMS320C30) || defined(EMULATOR)
ExternF ERRORTYPE ser_cp_to_par_wf P_((int offset, int num_samples, int frame, BOOLEAN_t lsb_first, int position, int wf_count, int wf_type, char *wf_name, WAVEFORM *par_wf[]));
ExternF ERRORTYPE par_cp_to_ser_wf P_((int offset, int num_samples, int frame, BOOLEAN_t lsb_first, int position, int wf_type, char *wf_name, WAVEFORM **ser_wf));
#endif
ExternF ERRORTYPE ser_wf_to_par_wf P_((WAVEFORM *in_wf, int num_samples, int frame, BOOLEAN_t lsb_first, int position, int wf_count, int wf_type, char *wf_name, WAVEFORM *par_wf[]));
ExternF ERRORTYPE par_wf_to_ser_wf P_((int wf_count, WAVEFORM *par_wfs[], int frame, BOOLEAN_t lsb_first, int position, int wf_type, char *wf_name, WAVEFORM **ser_wf));

/* spline.c */
ExternF struct spline *alloc_spline P_((struct spline **s, int n));
ExternF void free_spline P_((struct spline *s));
ExternF int calc_spline P_((struct spline *s));
ExternF double eval_spline P_((struct spline *s, double u));
/* taper.c */
ExternF ERRORTYPE taper P_((WAVEFORM *inwav, int wd, double per, WAVEFORM *outwav));

/* step_pad_wf.c */
ExternF ERRORTYPE step_pad_wf P_((WAVEFORM *in, double start, double window, double step, WAVEFORM *out ));

/* te_meas.c */
ExternF ERRORTYPE te_meas_wf ( WAVEFORM *wf, double offset, int comp, double threshold, int num_cycles, BOOLEAN_t rising, double *first_edge_loc, int *num_cyc_returned, double *last_edge_loc) ;
ExternF ERRORTYPE te_meas_cp ( int offset, int num_samples, int position, double threshold, int num_cycles, BOOLEAN_t rising, int *first_edge_loc, int *num_cyc_returned, int *last_edge_loc );

/* trigger.c */
ExternF ERRORTYPE ti_meas P_((WAVEFORM *wave, int comp, double  offset, double trigger, BOOLEAN_t rising, double *index));
ExternF ERRORTYPE tr_tf_meas P_((WAVEFORM *wave, int comp, double high_trigger, double low_trigger, BOOLEAN_t rising, double *rf_time));
ExternF ERRORTYPE td_meas P_((WAVEFORM *wave1, int comp1, double trigger1, BOOLEAN_t rising1, WAVEFORM *wave2, int comp2, double trigger2, BOOLEAN_t rising2, double *delay));
ExternF ERRORTYPE tw_meas P_((WAVEFORM *wave, int comp, double trigger1, BOOLEAN_t rising1, double trigger2, BOOLEAN_t rising2, double *width));
ExternF ERRORTYPE ts_meas P_((WAVEFORM *wave, int comp, double trigger, double  offset, BOOLEAN_t rising, double settle_time, double deltat, double zone, double delta, double *result));
/* units.c */
ExternF int ustrlen P_((char *s));
ExternF char *a_make_question P_((char *str));
ExternF char *a_div_units P_((char *s1, char *s2));
ExternF char *a_mult_units P_((char *s1, char *s2));
ExternF BOOLEAN_t cancel_units P_((char *str));
ExternF char *clean_units P_((char *str));
ExternF void clean_wfm P_((WAVEFORM *wf));
ExternF void copy_yunits P_((WAVEFORM *wf1, WAVEFORM *wf2));
ExternF char *den_cat P_((char *str, char *unit));
ExternF BOOLEAN_t den_repl P_((char *str, char *pattern, char *repl));
ExternF void div_units P_((char *num, char *den, char *buf));
ExternF void fft_units P_((int op, WAVEFORM *in, WAVEFORM *out));
ExternF char *getdenominator P_((char *thewholestr, char *buf, char *str, int *len_fnd));
ExternF char *getnumerator P_((char *buf, char *str, int *len_fnd));
ExternF char *getword P_((char *str, int *lenptr, BOOLEAN_t *qflag));
ExternF BOOLEAN_t group_units P_((char *gbuf, char *str, int ngrp));
ExternF BOOLEAN_t make_question P_((char *str));
ExternF void math2_units P_((int op, WAVEFORM *wf1, WAVEFORM *wf2, double dval));
ExternF void math3_units P_((int op, WAVEFORM *wf1, char *h2, char *v2, WAVEFORM *wf3));
ExternF void mult_units P_((char *s1, char *s2, char *buf));
ExternF int nearly_int P_((double n));
ExternF char *num_cat P_((char *str, char *unit));
ExternF BOOLEAN_t num_repl P_((char *str, char *pattern, char *repl));
ExternF void polrec_units P_((int op, WAVEFORM *in, WAVEFORM *out));
ExternF int str_extract P_((char *str, int n_ext, char *x_buf));
ExternF char *str_insert P_((char *buf, char *istr));
ExternF char *str_match P_((char *str, char *key, int xyz));
ExternF int units_cmp P_((char *str1, char *str2));
/* validcheck.c */
ExternF ERRORTYPE c_validateComp P_((WAVEFORM* wf, int comp));
ExternF ERRORTYPE c_validateWfs P_((WAVEFORM* wf1, WAVEFORM* wf2, BOOLEAN_t yFlag));
ExternF ERRORTYPE validWfCheck P_((WAVEFORM *wave));
ExternF ERRORTYPE validcheck P_((WAVEFORM *wave));
ExternF ERRORTYPE validcheckHelper P_((WAVEFORM *wave));
ExternF ERRORTYPE validcheckLong P_((WAVEFORM *wave));
ExternF ERRORTYPE sizecheck P_((WAVEFORM *wave, int minsize));
/* vax_convert.c */
ExternF void convert_float_to_VAX P_((void *a_pointer));
ExternF void convert_double_to_VAX P_((void *a_pointer));
ExternF void convert_float_from_VAX P_((void *float_ptr));
ExternF void convert_double_from_VAX P_((void *double_num));
/* vax_plot.c */
ExternF void wf_plot P_((WAVEFORM *w, int comp));

/* wf_abs.c */
ExternF ERRORTYPE wf_abs P_((WAVEFORM *in, WAVEFORM *out));
/* wf_access.c */
ExternF ERRORTYPE wf_get_size     P_((WAVEFORM *wf, int    *ret_size));
ExternF ERRORTYPE wf_get_type     P_((WAVEFORM *wf, int    *ret_type));
ExternF ERRORTYPE wf_get_x_scale  P_((WAVEFORM *wf, double *ret_x_scale));
ExternF ERRORTYPE wf_set_x_scale  P_((WAVEFORM *wf, double  new_x_scale));
ExternF ERRORTYPE wf_get_x_offset P_((WAVEFORM *wf, double *ret_x_offset));
ExternF ERRORTYPE wf_set_x_offset P_((WAVEFORM *wf, double  new_x_offset));
ExternF ERRORTYPE wf_get_name     P_((WAVEFORM *wf, char   *ret_name));
ExternF ERRORTYPE wf_set_name     P_((WAVEFORM *wf, char   *new_name));
ExternF ERRORTYPE wf_get_x_units  P_((WAVEFORM *wf, char   *ret_x_units));
ExternF ERRORTYPE wf_set_x_units  P_((WAVEFORM *wf, char   *new_x_units));
ExternF ERRORTYPE wf_get_y_units  P_((WAVEFORM *wf, char   *ret_y_units));
ExternF ERRORTYPE wf_set_y_units  P_((WAVEFORM *wf, char   *new_y_units));
ExternF ERRORTYPE wf_get_ph_units P_((WAVEFORM *wf, char   *ret_ph_units));
ExternF ERRORTYPE wf_set_ph_units P_((WAVEFORM *wf, char   *new_ph_units));
/* wf_arith.c */
ExternF ERRORTYPE wf_add P_((WAVEFORM *in1, WAVEFORM *in2, WAVEFORM *out));
ExternF ERRORTYPE wf_sub P_((WAVEFORM *in1, WAVEFORM *in2, WAVEFORM *out));
ExternF ERRORTYPE wf_mult P_((WAVEFORM *in1, WAVEFORM *in2, WAVEFORM *out));
ExternF ERRORTYPE wf_div P_((WAVEFORM *in1, WAVEFORM *in2, WAVEFORM *out));
ExternF ERRORTYPE wf_clip P_((WAVEFORM *source, WAVEFORM *clip, int comp, WAVEFORM *out));
ExternF ERRORTYPE wf_bi_clip P_((WAVEFORM* source, WAVEFORM* lower, WAVEFORM* upper, int comp, WAVEFORM* out));
/* wf_boolean.c */
ExternF ERRORTYPE wf_boolean P_((WAVEFORM *in1, WAVEFORM *in2, int operation, WAVEFORM *out));
/* wf_comp.c */
ExternF ERRORTYPE wf_gt P_((WAVEFORM *first, WAVEFORM *second, BOOLEAN_t *result));
ExternF ERRORTYPE wf_lt P_((WAVEFORM *first, WAVEFORM *second, BOOLEAN_t *result));
ExternF ERRORTYPE wf_eq P_((WAVEFORM *first, WAVEFORM *second, double delta,
	BOOLEAN_t *result));
ExternF ERRORTYPE in_envelope P_((WAVEFORM *upper, WAVEFORM *lower,
	WAVEFORM *wave, BOOLEAN_t *result));
/* wf_concat.c */
ExternF ERRORTYPE wf_concat P_((WAVEFORM *w_in1, WAVEFORM *w_in2, char *wfName,
	WAVEFORM **w_out));
/* wf_cos.c */
ExternF ERRORTYPE wf_cos P_((WAVEFORM *in, WAVEFORM *out));
/* wf_segment.c */
ExternF ERRORTYPE wf_segment P_((WAVEFORM *w_in, int idx_lo, int idx_hi,
	char *wfName, WAVEFORM **w_out));
/* wf_decimate.c */
ExternF ERRORTYPE wf_decimate P_((WAVEFORM *in_wf, int dec_factor,
	WAVEFORM *out_wf));
/* wf_exp.c */
ExternF ERRORTYPE wf_exp P_((WAVEFORM *in, double base, WAVEFORM *out));
/* w_interp.c */
ExternF ERRORTYPE sinc_interp P_((WAVEFORM *in_wf, int fact, int filt_len,
	WAVEFORM *out_wf));
/* wf_log.c */
ExternF ERRORTYPE wf_log P_((WAVEFORM *in, double base, WAVEFORM *out));
/* wf_norm.c */
ExternF ERRORTYPE wf_norm P_((WAVEFORM *in, WAVEFORM *out));
/* wf_power.c */
ExternF ERRORTYPE wf_power P_((WAVEFORM *in, double exp, WAVEFORM *out));
/* wf_sqrt.c */
ExternF ERRORTYPE wf_sqrt P_((WAVEFORM *in, WAVEFORM *out));
/* w_string.c */
ExternF void _del_strings P_((WAVEFORM *wave));
ExternF ERRORTYPE _cp_strings P_((WAVEFORM *src, WAVEFORM *dst));
ExternF ERRORTYPE _cp_wstr P_((char *newstr, char **wstrloc));
ExternF void _del_wstr P_((char **wstrloc));
/* w_units.c */
ExternF ERRORTYPE wf_xunits P_((char *units, WAVEFORM *wave));
ExternF ERRORTYPE wf_yunits P_((char *units, WAVEFORM *wave));
ExternF ERRORTYPE wf_phunits P_((char *units, WAVEFORM *wave));
ExternF ERRORTYPE wf_name P_((char *name, WAVEFORM *wave));
/* wc_arith.c */
ExternF ERRORTYPE wc_add P_((WAVEFORM *in, double rconst, WAVEFORM *out));
ExternF ERRORTYPE wc_sub P_((WAVEFORM *in, double rconst, WAVEFORM *out));
ExternF ERRORTYPE wc_mult P_((WAVEFORM *in, double rconst, WAVEFORM *out));
ExternF ERRORTYPE wc_div P_((WAVEFORM *in, double rconst, WAVEFORM *out));
ExternF ERRORTYPE wc_clip P_((WAVEFORM *source, double clip, int comp, WAVEFORM *out));
ExternF ERRORTYPE wc_bi_clip P_((WAVEFORM* source, double lower, double upper, int comp, WAVEFORM* out));
ExternF ERRORTYPE wc_invert P_((WAVEFORM *inWfm, double rconst, WAVEFORM *outWfm));

/* wc_boolean.c */
ExternF ERRORTYPE wc_boolean( WAVEFORM * inWf, int operation, int mask, WAVEFORM * outWf );

/* wc_shift.c */
ExternF ERRORTYPE wc_shift( WAVEFORM * inWf, int direction, int numBits, WAVEFORM * outWf );

/* wf_awg.c */
ExternF ERRORTYPE wf_to_named_awg P_((char *name, WAVEFORM *wave, int ver, double minval, double maxval, unsigned long mincode, unsigned long maxcode));
ExternF ERRORTYPE wf_to_awg P_((WAVEFORM *wave, int ver, double minval, double maxval, unsigned long mincode, unsigned long maxcode));
ExternF ERRORTYPE awg_to_wf P_((char * filename, WAVEFORM **wave));
ExternF void awg_action_error P_((char *message));
ExternF void awg_action_start P_((int *up));
ExternF void awg_action_finish P_((int *up));
ExternF void awg_action_badFinish P_((int *up));
ExternF void awg_action_setName P_((int *up, char *name));
ExternF void awg_action_setSize P_((int *up, int size));
ExternF void awg_action_setNumPackets P_((int *up, int num_packets));
ExternF void awg_action_setAmplitude P_((int *up, double amplitude));
ExternF void awg_action_setOffset P_((int *up, double offset));
ExternF void awg_action_setScale P_((int *up, double scale));
ExternF void awg_action_declarePacket P_((int *up, int packetId, char *name, char *comment, int length));
ExternF void awg_action_setPacketData P_((int *up, int packetId, int index, int data));
ExternF void awg_action_sequence P_((int *up, int packetId, int repeatCount, int waitFlag, int loopFlag, double cycleLength));
/* wf_capture.c */
ExternF ERRORTYPE cp_to_wf P_((char *filename, WAVEFORM **wave));
/* wf_conj.c */
ExternF ERRORTYPE wf_conj P_((WAVEFORM *in, WAVEFORM *out));
/* median_meas.c */
ExternF int cmpr P_((const void * x1, const void * x2));
ExternF ERRORTYPE median_meas P_((WAVEFORM *wav, int comp, double *median));
/* wf_plot.c */
ExternF void init_core P_((char ** argv));
ExternF void close_core P_((void));
ExternF void show_axis P_((void));
ExternF void set_max P_((double x, double y));
ExternF void compute_scale P_((double *y, int comp, int  nx));
ExternF void wf_plot P_((WAVEFORM *w, int comp));
/* reverse.c */
ExternF ERRORTYPE reverse P_((WAVEFORM *in, WAVEFORM *out));
/* sr_meas.c */
ExternF ERRORTYPE sr_meas P_((WAVEFORM *wave, int comp, double *slew_rate));
/* wf_splice.c */
ExternF ERRORTYPE wf_splice P_((WAVEFORM *in1, WAVEFORM *in2, WAVEFORM *out));
/* wf_split.c */
ExternF ERRORTYPE wf_split P_((WAVEFORM *in, WAVEFORM *out1, WAVEFORM *out2));

/* wf_to_ad.c */
ExternF ERRORTYPE wf_to_adif P_(( WAVEFORM *wave, char *output_file, int ascii_mode));


/* wf_wav.c */
ExternF ERRORTYPE wf_to_afile P_((WAVEFORM *wave, char *filename, mk_list * list));
ExternF ERRORTYPE wf_to_file P_((WAVEFORM *wave, char *filename, mk_list * list));
ExternF ERRORTYPE file_to_wf P_((char *input_file, WAVEFORM **wave, mk_list ** list));

#ifdef DSP_LIBRARY

ExternF void put_string P_((FILE *fildes, char * the_string));
ExternF ERRORTYPE identification_stamp P_((FILE *fildes, WAVEFORM *wave));
ExternF ERRORTYPE encode_stamp P_((FILE *fildes, WAVEFORM *wave));
ExternF BOOLEAN_t notnull P_((char *s));
ExternF ERRORTYPE x_dimension_stamp P_((FILE *fildes, WAVEFORM *wave));
ExternF ERRORTYPE y_dimension_stamp P_((FILE *fildes, WAVEFORM *wave));
ExternF ERRORTYPE trace_stamp P_((FILE *fildes, WAVEFORM *wave));
ExternF ERRORTYPE writearr P_((int ascmode, WAVEFORM *wave, FILE *fd));
ExternF ERRORTYPE data_stamp P_((FILE *fildes, WAVEFORM *wave, int ascmode));

#endif

/* wf_swav.c */
ExternF ERRORTYPE wf_to_swav P_((char *fileName, WAVEFORM *inWf, int parallelOutput, int nbrBits, double scaleFactor, double offset, int interleave_bitOrder, int encodeType));
/* wndow2.c */
ExternF double _wndow P_((int wd, double n, double num));
ExternF ERRORTYPE _wndowcheck P_((int wd));
/* zone_wf.c */
ExternF ERRORTYPE zone_wf P_((WAVEFORM *wave, int  begin, int  end,
	char *wfName, WAVEFORM **subwave));

/* wf_info.c*/

ERRORTYPE
wf_set_info P_((WavePtr_t  wave,      /* pointer to waveform                 */
	            char     * xunits,    /* X axis units                        */
	            char     * yunits,    /* Y axis units                        */
	            char     * phunits,   /* phase units                         */
	            double     xscale,    /* X axis scale (sample interval)      */
	            double     xoffset)); /* X axis offset (in sample intervals) */

ERRORTYPE
wf_get_info P_((WavePtr_t  wave,      /* pointer to waveform               */
	            int      * asize,     /* number of elements in waveform    */
	            int      * type,      /* waveform type (RREAL, CRECT, ...) */
	            unsigned * aptr,      /* C30 memory address                */
	            char     * name,      /* waveform name                     */
	            char     * xunits,    /* X axis units                      */
	            char     * yunits,    /* Y axis units                      */
	            char     * phunits,   /* phase units                       */
	            double   * xscale,    /* X axis scale (sample interval)    */
	            double   * xoffset)); /*  axis offset (in sample intervals)*/

/* wf_stil.c */
ExternF ERRORTYPE wf_to_stil P_((char *fileName, WAVEFORM *inWf, int parallelOutput, int nbrBits, double scaleFactor, double offset, int interleave_bitOrder, int encodeType));
