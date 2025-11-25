#ifndef _WF_INTERNAL_H_
#define _WF_INTERNAL_H_

#include "prim_types.h"
#include <sys/types.h>
#include <stdio.h>

ERRORTYPE arr_to_wf (double *arrayptr, int  size, int type,
        char *wfName, WAVEFORM **wave); 
ERRORTYPE create_wf (int size, int type, char *wfName, WAVEFORM **wave);
ERRORTYPE free_wf (WAVEFORM *wave);
ERRORTYPE wf_set_x_scale  (WAVEFORM *wf, double  new_x_scale);
ERRORTYPE wf_set_x_units  (WAVEFORM *wf, char   *new_x_units);
ERRORTYPE wf_set_y_units  (WAVEFORM *wf, char   *new_y_units);
ERRORTYPE wf_to_afile (WAVEFORM *wave, char *filename,  mk_list *list);
ERRORTYPE wf_to_file (WAVEFORM *wave, char *filename, mk_list *list);
ERRORTYPE file_to_wf (char *filename, WAVEFORM **wave, mk_list **list);
ERRORTYPE wf_mult (WAVEFORM *in1, WAVEFORM *in2, WAVEFORM *out);
ERRORTYPE histogram_wf_to_wf (WAVEFORM *inWf, unsigned type, BOOLEAN_t zeroFlag, WAVEFORM *outWf);
ERRORTYPE wf_get_x_scale  (WAVEFORM *wf, double *ret_x_scale);
double* mk_array (int size, int type, BOOLEAN_t initFlag);

#endif
