#ifndef CD_TG_H
#define CD_TG_H

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
//#include <rt_pg.h>
//#include <rt_tg.h>
//#include <rt_search.h>
#include "rt_common.h"
#include "/vobs/dmd/system/include/rtlib/ktypes_64.h"
#include "/vobs/dmd/system/include/rtlib/osid.h"
//#include "cd\datalog.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define TIMEOUT		1e+12	/* 1 second */

#define MIN_PER_UNCALED	80.0e-9


//##ModelId=40BE6586018E
typedef enum { DRVSIDE, EXPSIDE } CdCalDir ;
//##ModelId=40BE658601D4
typedef enum { LOOP_IN_OMNI, LOOP_SIM_AT_OMNI_OUT, LOOP_AT_PE } CdFailLoop ;

extern void cd_ld_time(UINT ch, UINT es, UINT edge, REAL time);
extern void cd_set_default_period(UINT picoSecondPeriod);
extern void cd_en_dis_default_period(RtTgEnaDis en_dis);
extern STATUS cd_inv_btest(UINT* vp, RtAddress addr, UINT mask, UINT offset, UINT exp);
extern STATUS cd_set_cal_reg(UINT vp, CdCalDir dir, RtTgEdge t, UINT val);
extern STATUS cd_set_cvrn_cal(UINT vp, CdCalDir dir, RtTgEdge t, UINT addr, UINT val);
extern void cd_clr_cal_ram();
extern void cd_clr_cal_reg();
extern void cd_wait_sim_writes();
extern int  cd_pg_busy();
extern void cd_timer_set_timer1_sec(double secs);
extern UINT cd_timer_get_timer1(); 
extern int cd_get_slice_mode();
extern void cd_chans_out(UINT* vplist);
extern void cd_chans_off(UINT* vplist);

extern UINT* cd_vplist;
extern REAL cd_period;
extern UINT CdTgAllCh[2] ;
extern UINT CdTgSysCh[2] ;
extern UINT CdTgOddCh[2] ;
extern UINT CdTgEvenCh[2] ;
extern UINT UtilChans[3] ;
extern UINT dlgUtilChans[3] ;
extern void BestFit3(int nano_v[], int pico_v[], int cvrn[]);
extern UINT * cd_get_LFSR(const UINT *vplist, UINT *LFSR);
extern void cd_delay(UINT usec);

#define COMPULSE_ACTIVE_TIME 200e-9
//##ModelId=40BE658601AC
typedef enum  {COM_PULSE_STEP = 2, COM_PULSE_PULSE, COM_PULSE_WINDOW} CdCpPattern;
extern STATUS compound_pulse_pattern 
	(CdCpPattern pat, UINT drv_fmt, RtTgEdge drv_edge, UINT cmp_fmt, RtTgEdge cmp_edge, REAL pulse);
STATUS expect_measure_pattern 
	(UINT drv_fmt, UINT term_fmt, REAL  pulse, BOOL thru_lb, REAL vo);
extern void cd_tset_pick (UINT* vp, UINT es, REAL per, RtTgEdge edgea, RtTgEdge edgeb, 
	REAL ta, REAL tb, REAL tc, REAL td);
extern void cd_fset_pick(UINT* vp, UINT es, RtTgEdge edgea, RtTgEdge edgeb,
	RtTgFmt fa, RtTgFmt fb, RtTgFmt fc, RtTgFmt fd);

#ifdef __cplusplus
}
#endif

#endif
