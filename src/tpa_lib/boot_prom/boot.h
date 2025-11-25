#ifndef BOOT_H
#define BOOT_H
static char *BOOT_H_SCCS = "%Z% %G% %I% %M% Trillium";

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#define INTERRUPT_JUMP_TABLE 0x1000
#define TRAP_TABLE 0x400

#define DEFAULT_VME_BASE_ADDR	0x8000	/* default address to put the base address in */
#define DEFAULT_TPA_SLOT_NUMBER	0x02	/* default address to put the base address in */

extern void monitor_stack();	/* monitor the stack and record the maximum */
extern void clk1_tick();	/* tick of one clock tick on the MC68230 timer */


extern void init_clock();		/* initiallize system clock */
extern unsigned long stop_clock();		/* stop system clock and return ticks */

extern int boot_routine(long call_number, void *arg, void *ret);

#define BOOT_CACHE_OFF	0

#endif
