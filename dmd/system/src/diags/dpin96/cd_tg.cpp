/*
	Author: Ovi Chitayat
	Content: Support for timing and format Diags

EG 04/03/02		Add BEST FIT ALGORITHM for K2 vernier
EG 09/13/02		Moved cd_ld_tset() & cd_ld_fset() to RT Project; left wrapers.
*/
#include <stdlib.h>
#include "cd_pg.h"
//#include "rt_cal.h"

UINT CdTgSysCh[2] = { 1, RT_VP_SYS_CH } ;
UINT CdTgAllCh[2] = { 1, RT_VP_ALL_CH } ;
UINT UtilChans[3] = { 2, RT_VP_UTIL_0, RT_VP_UTIL_1 } ;
UINT CdTgOddCh[2] = { 1, RT_VP_ODD_CH   } ;
UINT CdTgEvenCh[2] = { 1, RT_VP_EVEN_CH  } ;


UINT dlgUtilChans[3] = { 2, 0, 1 } ;

#if 0  // lisa  5/14/2004
static void
cd_chans_set_mode(UINT* vplist, RtSwMode mode)
{
	UINT chans[]= { 1, RT_VP_USER0 } ;
	UINT* vp ;
	RtSwCtrl ctrl ;

    vp = vplist ;
	if ( vplist[0] != 1 ) {
		pRT->w_rt_vp_set_vp_map(RT_VP_USER0, vplist);
		vp = chans ;
	}
	ctrl = RT_SW_DB_CTRL;
    pRT->w_rt_sw_set_ctrl_mode(0, vp, &ctrl, &mode);
    pRT->w_rt_pe_set_ssetp(0);
}
void cd_chans_out (UINT* vplist)
{
	cd_chans_set_mode (vplist, RT_SW_NORM);
};
void cd_chans_off (UINT* vplist)
{
	cd_chans_set_mode (vplist, RT_SW_OFF);
}
int
cd_get_slice_mode()
{
	int slices = 1 ;
	if ( CfgGetSysInfo(CFG_OMNICOUNT) == 2 ) slices = 2 ;
	return slices ;
}
#endif // lisa 5/14/2004


#if 0  // lisa 5/14/2004

void
cd_ld_time(UINT ch, UINT es, UINT edge, REAL time)
{
	UINT vplist[] =  { 1, ch };
	int val = SEC (time);
	switch (edge)
	{
		case T1: pRT->w_rt_tg_set_t1(vplist, es, &val); break;
		case T2: pRT->w_rt_tg_set_t2(vplist, es, &val); break;
		case T3: pRT->w_rt_tg_set_t3(vplist, es, &val); break;
		case T4: pRT->w_rt_tg_set_t4(vplist, es, &val); break;
		default: CD_ERROR(cd_ld_time: invalid edge); break;
	}
}
#endif // lisa 5/14/2004


#if 0 // lisa 5/14/2004
void
cd_set_default_period(UINT picoSecondPeriod)
{
	pRT->w_rt_conv_int_to_kalos(RT_CONV_TG_TSET,picoSecondPeriod, &picoSecondPeriod);
	pRT->w_K2write(ALL_OMNI, R_TG_DFLT_PER_VAL, picoSecondPeriod );
}
void 
cd_en_dis_default_period(RtTgEnaDis en_dis)
{
	pRT->w_K2write(ALL_OMNI, R_TG_FRC_DFLT_PER, (en_dis==RT_TG_ENABLE)?1:0 );
}
#endif // lisa 5/14/2004


#if 0 //lisa 5/14/2004
STATUS
cd_inv_btest(UINT* vp, RtAddress addr, UINT mask, UINT offset, UINT exp)
{
	unsigned long test_num, btest_test_num ;
	STATUS status = OK ;
	UINT act, inv_act, inv_exp ;
	UINT i, chan, chans, f_act[MAX_CHANNELS] ;
	
	test_num = TPEGetTestCount();
	btest_test_num = TPEGetTestCount() % CHAN_TEST ;
	btest_test_num += NON_CHAN ;
	if ( pRT->w_rt_vp_set_vp_map(RT_VP_CD1, vp) == ERROR ) return ERROR;
	pRT->w_rt_vp_set_vp(RT_VP_CD1);
	inv_exp = ~exp & mask ;
	pRT->w_K2write(ALL_OMNI, R_OM_INV_RD, 0);
	act = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
	dlg_hdr(HDR1,"Invert ReadBack off");
	TPESetTestCount(btest_test_num);
	if ( dlg_btest(RtGetRegAddress(addr), act, exp) ){
		status = ERROR ;
		chans = vp[0] ;
		for ( i = 0 ; i < chans ; i++ ){
			chan = vp[i+1] ;
			pRT->w_rt_vp_set_vp(chan);
			f_act[i] = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
		}
		btest_test_num++ ; test_num++ ;
		TPESetTestCount(test_num);
		dlg_pbtest48(RtGetRegAddress(addr), vp, f_act, exp);
	}
	else { btest_test_num+=2 ; test_num+=2 ; };	
	if ( exp == 0 ) { TPESetTestCount(test_num+2); return status ; }
	pRT->w_rt_vp_set_vp(RT_VP_CD1);
	pRT->w_K2write(ALL_OMNI, R_OM_INV_RD, 1);
	inv_act = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
	dlg_hdr(HDR1,"Invert ReadBack on");
	TPESetTestCount(btest_test_num);
	if ( dlg_btest(RtGetRegAddress(addr), inv_act, inv_exp) ){
		status = ERROR ;
		chans = vp[0] ;
		for ( i = 0 ; i < chans ; i++ ){
			chan = vp[i+1] ;
			pRT->w_rt_vp_set_vp(chan);
			f_act[i] = mask & pRT->w_K2readOffset(ALL_OMNI, addr, offset);
		}
		btest_test_num++ ; test_num++ ;
		TPESetTestCount(test_num);
		dlg_pbtest48(RtGetRegAddress(addr), vp, f_act, inv_exp);
	}
	else { btest_test_num+=2 ; test_num+=2 ; };	
	TPESetTestCount(test_num);
	pRT->w_K2write(ALL_OMNI, R_OM_INV_RD, 0);
	cd_wait_sim_writes();  /* don't return before inv rd is shut off */
	return status ;
}
#endif // lisa 5/14/2004

static int timing_cal_dirty = 0 ;


#if 0 //lisa 5/14/2004
STATUS 
cd_set_cal_reg(UINT vp, CdCalDir dir, RtTgEdge t, UINT val)
{
	pRT->w_rt_vp_set_vp(vp);
	pRT->w_K2write(ALL_OMNI, RtTgGetE2EReg(dir,t), val );
	return OK ;
}
void
cd_clr_cal_reg()
{
	RtTgEdge t ;
	for ( t = T1 ; t <= T4 ; t++ ){
		cd_set_cal_reg(RT_VP_SYS_CH,DRVSIDE,t,0);
		cd_set_cal_reg(RT_VP_SYS_CH,EXPSIDE,t,0);
	}
}
STATUS 
cd_set_cvrn_cal(UINT vp, CdCalDir dir, RtTgEdge t, UINT addr, UINT val)
{
	pRT->w_rt_vp_set_vp(vp);
	pRT->w_K2writeOffset(ALL_OMNI, RtTgGetCvrnReg(dir,t), addr, val );
	return OK;
}


static RtAddress cal_ram_addr[] = 
	{R_TG_CAL_RAM0,R_TG_CAL_RAM1,R_TG_CAL_RAM2,R_TG_CAL_RAM3};
void
cd_clr_cal_ram()
{
	UINT i , p[S_TG_CAL_RAM0] = {0} ;
	pRT->w_rt_vp_set_vp(RT_VP_SYS_CH);
	for ( i = 0 ; i < 4 ; i++ )
		pRT->w_K2burstwrite(ALL_OMNI,cal_ram_addr[i], 0, S_TG_CAL_RAM0, p);
	cd_timing_cal_invalid();
}
#endif // lisa 5/14/2004


#if 0 //lisa  5/14/2004
void
cd_wait_sim_writes()
{
	/* Causes pending writes to execute before next read is
	   allowed to happen
	*/
	pRT->w_K2read(OMNI0, R_OM_RST);
}

int
cd_pg_busy()
{
	BOOL busy;
	pRT->w_rt_pg_get_busy(&busy);
	return busy;
}

void
cd_timer_set_timer1_sec(double secs) 
{
  pRT->w_K2write(K_BIF, R_BIF_TIMER1, (int)(secs * 10e-9));
}
UINT
cd_timer_get_timer1() 
{
  return pRT->w_K2read(K_BIF, R_BIF_TIMER1) ;
}


/*-------------------------------------------------------------------------*/
UINT * cd_get_LFSR(const UINT *vplist, UINT *LFSR)
{
	UINT j, n = vplist[0];
	for (j = 0; j < n; j++) {
		pRT->w_rt_vp_set_vp(vplist[j+1]);
		LFSR[j] = pRT->w_K2read(ALL_OMNI, R_TG_FP_LF_SHFT); // read LFSR
	}
	return LFSR;
}

void
cd_delay(UINT usec)
{
	int i = usec ;
	do {
		pRT->w_rt_timer_clear_smart_timer();
		pRT->w_rt_timer_set_smart_timer_usec((i>500000)?500000:i);
		pRT->w_rt_timer_wait_smart_timer();
		i -= 500000 ;

	}while ( i > 0 );
}
/* The expect edge measurement pattern sets up a pattern to be used with and       */
/* odd/even load baord to characterize expect edge timing.  The assumptins is that */
/* there will be a search on the expect edge timing.                               */
STATUS expect_measure_pattern 
	(UINT drv_fmt, UINT term_fmt, REAL  pulse, BOOL thru_lb, REAL vo)
{
	UINT passive_fmt, cmp_fmt, cmp_xmit, cmp_recv;
	REAL vol = -1, voh = 6;
		
	switch (drv_fmt)
	{
		case RT_FMT_DH: 
			passive_fmt = RT_FMT_DL; cmp_fmt = RT_FMT_EH; voh = vo; break;
		case RT_FMT_DL: 
			passive_fmt = RT_FMT_DH; cmp_fmt = RT_FMT_EL; vol = vo; break;
		default: ASSERT (FALSE); return ERROR;
	};
	
	pRT->w_rt_lvl_set_voh_real(CdTgAllCh, &voh);
	pRT->w_rt_lvl_set_vol_real(CdTgAllCh, &vol);
	
	CD_TSET(CdTgAllCh, 0, 2 * COMPULSE_ACTIVE_TIME, 
		0, COMPULSE_ACTIVE_TIME - pulse, COMPULSE_ACTIVE_TIME, COMPULSE_ACTIVE_TIME);
	
	cmp_xmit = cmp_recv = RT_FMT_DC;
	if (thru_lb)
		cmp_recv = cmp_fmt;
	else
		cmp_xmit = cmp_fmt;
	/* fset 0 drives with even channels, recieves with odd. */
	CD_FSET(CdTgEvenCh, 0, drv_fmt, passive_fmt, drv_fmt, cmp_xmit);
	CD_FSET(CdTgOddCh, 0 , term_fmt, term_fmt, term_fmt, cmp_recv);
	/* The other way for fset 1 */
	CD_FSET(CdTgOddCh, 1, drv_fmt, passive_fmt, drv_fmt, cmp_xmit);
	CD_FSET(CdTgEvenCh, 1 , term_fmt, term_fmt, term_fmt, cmp_recv);

	pRT->w_rt_asm_init(TRUE);

	pRT->w_rt_asm_uram ("loop: tset=0 fset=0 fca_en ");
	pRT->w_rt_asm_uram ("      tset=0 fset=1 fca_en goto loop if [!LC0]");
	pRT->w_rt_asm_uram ("      stop");
	
	if (pRT->w_rt_asm_load(OMNI, 0)==ERROR)
	{
		CD_ERROR ("Uram assembler error");
		return ERROR;
	}
	return OK;
}
static void unused_edges (RtTgEdge edgea, RtTgEdge edgeb, RtTgEdge *edgec, RtTgEdge *edged)
{
	*edgec = T1;
	while (*edgec == edgea || *edgec == edgeb)
		++*edgec;
	*edged = 1 + *edgec;;
	while (*edged == edgea || *edged == edgeb)
		++*edged;
	
}
/* tset pick and fset pick let us define timing sets and format sets using edges as */
/* parameters.  the two edges select the locations of the first two times or        */
/* formats in the parameter list.  The remaining two are places in the left over    */
/* slots.                                                                           */
void 
cd_tset_pick (UINT* vp, UINT es, REAL per, RtTgEdge edgea, RtTgEdge edgeb, 
	REAL ta, REAL tb, REAL tc, REAL td)
{
	REAL times[4];
	RtTgEdge edgec, edged;

	unused_edges (edgea, edgeb, &edgec, &edged);
	times[edgea] = ta;
	times[edgeb] = tb;
	times[edgec] = tc;
	times[edged] = td;
	CD_TSET(vp, es, per, times[T1], times[T2], times[T3], times[T4]);
}
void 
cd_fset_pick(UINT* vp, UINT es, RtTgEdge edgea, RtTgEdge edgeb,
	RtTgFmt fa, RtTgFmt fb, RtTgFmt fc, RtTgFmt fd)
{
	RtTgFmt fmts[4];
	RtTgEdge edgec, edged;

	unused_edges (edgea, edgeb, &edgec, &edged);
	fmts[edgea] = fa;
	fmts[edgeb] = fb;
	fmts[edgec] = fc;
	fmts[edged] = fd;
	CD_FSET(vp, es, fmts[T1], fmts[T2], fmts[T3], fmts[T4]);
}
/* Compound pulse pattern builds a burst with a cycle for each pin in cd_vplist. */
/* At each cycle If step is true, the drive format is executed on all channels    */
/* except the current channel.  If step is false, the current channel is the only */
/* one which uses the drive format.                                               */
STATUS compound_pulse_pattern 
	(CdCpPattern pat, UINT drv_fmt, UINT drv_edge, UINT cmp_fmt, UINT cmp_edge, REAL offset)
{
	UINT 
		passive_fmt,   /* Drive format to turn the edge off */
		sync_ch[] = { 1, RT_VP_UTIL_0 } ; /* Sync Channel vplist */
	char buf[80]; 
	int j;
	const REAL 
		prop_delay = 7.5 * 180e-12,	/* AC Cal Board Delay */
		term_tweak = 700e-12;		/* Adjustment for recieve terminations */

	switch (drv_fmt)
	{
		case RT_FMT_DH: passive_fmt = RT_FMT_DL; break;
		case RT_FMT_DL: passive_fmt = RT_FMT_DH; break;
		default: ASSERT (FALSE); return ERROR;
	};

	/* Everybody shares the tset */
	cd_tset_pick(CdTgAllCh, 0, 2 * COMPULSE_ACTIVE_TIME, drv_edge, cmp_edge,
		COMPULSE_ACTIVE_TIME - prop_delay,						 /* drv  */
		COMPULSE_ACTIVE_TIME + prop_delay - term_tweak,			 /* cmp  */
		COMPULSE_ACTIVE_TIME - prop_delay + offset, /* lead */
		0);														 /* zero */

	pRT->w_rt_asm_init(TRUE);
	for (j = 1; j <= cd_vplist[0]; ++j)
	{
		UINT ch = cd_vplist[j];
		UINT vplist[] =  { 1, ch };
		
		/* Each channel gets its own fset. */
		switch (pat)
		{
			case COM_PULSE_STEP: 
					/* drv     cmp       lead       zero */
				cd_fset_pick(CdTgAllCh, ch, drv_edge, cmp_edge,	 /* Other Channels */
					drv_fmt,   RT_FMT_DC, passive_fmt, drv_fmt);
				cd_fset_pick(vplist, ch, drv_edge,  cmp_edge,	 /* Active Channel */
					RT_FMT_DC, cmp_fmt,  RT_FMT_DC, passive_fmt);
			break;
			case COM_PULSE_PULSE: 
					/* drv     cmp       lead       zero */
				cd_fset_pick(CdTgAllCh, ch, drv_edge, cmp_edge,	 /* Other Channels */
					RT_FMT_DC, RT_FMT_DC, RT_FMT_DC, passive_fmt);
				cd_fset_pick(vplist, ch, drv_edge,  cmp_edge,	 /* Active Channel */
					drv_fmt,   cmp_fmt,   RT_FMT_DC, passive_fmt);
			break;
			case COM_PULSE_WINDOW: 
					/* drv     cmp       trail      zero */
				cd_fset_pick(CdTgAllCh, ch, drv_edge, cmp_edge,	 /* Other Channels */
					drv_fmt,     RT_FMT_DC, RT_FMT_DC, passive_fmt);
				cd_fset_pick(vplist, ch, drv_edge,  cmp_edge,	 /* Active Channel */
					RT_FMT_DIS_EDGE, RT_FMT_OW, cmp_fmt,  passive_fmt);
			break;
			default: ASSERT (FALSE); return ERROR;
		}
		CD_FSET(sync_ch, ch, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL, RT_FMT_DL);
		sprintf(buf, "fset=%d fca_en", ch);
		pRT->w_rt_asm_uram (buf);
	}

	pRT->w_rt_asm_uram ("stop");
	if (pRT->w_rt_asm_load(OMNI, 0)==ERROR)
	{
		CD_ERROR ("Uram assembler error");
		return ERROR;
	}

	pRT->w_rt_asm_init(FALSE);
	sprintf(buf, "%d: goto 0 if [!LC0]", cd_vplist[0] - 1);
	pRT->w_rt_asm_uram (buf);
	if (pRT->w_rt_asm_load(OMNI, 0)==ERROR)
	{
		CD_ERROR ("Uram assembler error");
		return ERROR;
	}

	/* Debug Flag int1 sets channel which gets the scope sync. */
	CD_FSET(sync_ch, cd_debug_flags.int1, 
		RT_FMT_DL, RT_FMT_DL, RT_FMT_DH,            RT_FMT_DL);
	CD_TSET(sync_ch, 0, 2 * COMPULSE_ACTIVE_TIME, 
		0,         5e-9,      COMPULSE_ACTIVE_TIME, 10e-9);

	return OK;
}
#endif // lisa 5/14/2004
