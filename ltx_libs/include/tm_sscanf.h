/*ltx_sscanf.h*/

#ifdef SIM
#include <util/ltx_trans_path.h>
#include <stdio.h>
#define tm_sscanf sscanf
#else
extern int tm_sscanf(const char *str, char const *fmt, ...);
#endif
