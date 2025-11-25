/* #pragma ident "@(#)initpcd.h	1.9 05/09/07 EDT" */
#ifndef _INITPCD_H
#define _INITPCD_H

#include "libedt.h"

#ifdef DOXYGEN_SHOW_UNDOC
/**
  * @weakgroup edt_undoc
  * @{
  */
#endif

void EDTAPI print_cmds() ;
int EDTAPI process_cmds() ;
int EDTAPI input_config_file() ;
int EDTAPI handle_args(int argc, char **argv) ;
/* for vxworks want command to be initpcd and don't want conflict */
#ifndef NO_MAIN
#define initpcd_fn(edt_p, cfg_file, no_exececute, no_load_bitfile, verbose) \
	initpcd(edt_p, cfg_file, no_exececute, no_load_bitfile, verbose)
#endif
int EDTAPI initpcd_fn(EdtDev *edt_p, char *cfg_file, int no_execute,
				int no_load_bitfile, int verbose) ;
int EDTAPI initpcd_str(char *cfg_str, int unit, int verbose) ;
int EDTAPI initpcd_file(char *filename, int unit, int nobitload, int verbose);

EDTAPI int input_config_str(char *cfg_str);

#ifdef DOXYGEN_SHOW_UNDOC
/** @} */ /* end weakgroup */
#endif

#endif /* _INITPCD_H */
