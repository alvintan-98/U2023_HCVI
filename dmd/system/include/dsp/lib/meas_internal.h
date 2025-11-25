#ifndef MEAS_INTERNAL_H
#define MEAS_INTERNAL_H

#include "prim_types.h"
#include <sys/types.h>
#include <stdio.h>
#include "wav.h"

ERRORTYPE mean_std_meas (WAVEFORM *wav, int comp, double *mean, double *std, double *var, double *rms);
ERRORTYPE min_max_meas (WAVEFORM *wav, int comp, double *minval, double *maxval, int  *minloc, int  *maxloc);
ERRORTYPE inl_dnl_sine_meas (WAVEFORM *histWf, double fullScale,
	double actlAmp, unsigned int missingCodeThreshold,
	WAVEFORM **dnlWf, WAVEFORM **inlWf, double *retOffset_err,
	double *retFS_err, int *retMissingCodes);
ERRORTYPE mag_meas( WAVEFORM *wf_in, WAVEFORM *filter, int count, int bin_array[], double mag_array[], double phase_array[]);
ERRORTYPE enob_meas (WAVEFORM *wave, double full_scale, double eps_w, double eps_ph, double *bits);

#endif /* MEAS_INTERNAL_H */
