
#include "cvidef.h"


/* = Sample Oscilloscope Include File ===================================== */
int CVIFUNC scope_init (int);
int CVIFUNC scope_close (void);
int CVIFUNC scope_config (int, double, int, double);
int CVIFUNC scope_read_waveform (int, double [128], double *, double *);

extern int scope_err;

