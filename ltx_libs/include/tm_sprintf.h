extern int    tm_sprintf(char *s, const char *format, ...);
#ifdef SIM
#include <util/ltx_trans_path.h>
#include <stdio.h>
#define debug_printf printf
#else
extern void debug_printf(char *fmt, ...);
#endif
extern TEXT _bugbuf[];


/* #define TRAP_3 0x8C */
/* #define DBX_START 0xF80002 */
#ifdef SIM
#define TRAP2LTCMON
#else
#define TRAP2LTXMON asm(" move.l #$F80002,$8c"," trap #3")
#endif
#undef BUG

