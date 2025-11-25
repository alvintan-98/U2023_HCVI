include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDawt_dsp

CPPSOURCES := 

CSOURCES := \
	adif_to_.c \
	alloc.c \
	array.c \
	arr_to_w.c \
	average_wf.c \
	cconv.c \
	chebyshev.c \
	chkpolre.c \
	compcheck.c \
	concor.c \
	copy_wf.c \
	cot.c \
	cp_struc.c \
	cp_wf_ar.c \
	cp_wf.c \
	create_w.c \
	cross.c \
	cubic.c \
	df_to_wf.c \
	diff.c \
	dig_corr.c \
	dnl_sine_meas.c \
	enob_meas.c \
	eoaa.c \
	eq_fir.c \
	eq_fuser.c \
	error.c \
	errors.c \
	fft.c \
	fft_filt.c \
	fftsr.c \
	file_extend.c \
	filter.c \
	free_wf.c \
	functs.c \
	gfft.c \
	group_delay.c \
	histogram.c \
	ifft.c \
	inl_dnl_ramp_meas.c \
	int.c \
	interleave.c \
	irfft.c \
	kaiser.c \
	mag_meas.c \
	marker.c \
	mean_std_meas.c \
	median_meas.c \
	min_max_meas.c \
	mnprime.c \
	muxdemux.c \
	num.c \
	options.c \
	orig_wdb.c \
	os_meas.c \
	parser.c \
	pls_amp.c \
	pls_ave.c \
	pls_calc.c \
	pls_duty.c \
	pls_edge.c \
	pls_freq.c \
	pls_hist.c \
	pls_lvlf.c \
	pls_meas.c \
	pls_negp.c \
	pls_pamp.c \
	pls_peri.c \
	pls_pkfi.c \
	pls_posp.c \
	pls_rout.c \
	pls_rtim.c \
	polar.c \
	ramp.c \
	randp.c \
	ratios.c \
	rectang.c \
	reorder.c \
	reverse.c \
	rfft.c \
	scan.c \
	scf_meas.c \
	ser_par.c \
	spline.c \
	sr_meas.c \
	step_pad_wf.c \
	taper.c \
	te_meas_wf.c \
	trigger.c \
	units.c \
	validcheck.c \
	wav_lex.c \
	wav_parse.c \
	wc_arith.c \
	wc_boolean.c \
	wc_shift.c \
	wf_abs.c \
	wf_access.c \
	wf_arith.c \
	wf_boolean.c \
	wf_codes.c \
	wf_comp.c \
	wf_concat.c \
	wf_cos.c \
	wf_decimate.c \
	wf_exp.c \
	wf_log.c \
	wf_norm.c \
	wf_power.c \
	wf_segment.c \
	wf_splice.c \
	wf_split.c \
	wf_sqrt.c \
	wf_wav.c \
	w_interp.c \
	wndow2.c \
	w_string.c \
	w_units.c \
	zone_wf.c

CPPINCS := \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include/dsp/lib \
	-I/vobs/dmd/system/include \


CPPDEFS := \
	-ansi \
	-DDSP_LIBRARY \
	-DDSP_REENTRANT \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
