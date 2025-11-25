/*
	Author: Ovi Chitayat
	Content: OMNI channel slice run-time library implementation
	Doc: $Kalos2/doc/SPE/rt_tg.fm

Edit History:
		 OC created	
         EG Add	LFSR (Linear Feedback Shift Register) tool & example
08/26/02 EG moved cal_10_2p5() from Caldiag960 to RT project & integrate it with map_init
08/30/02 EG Move my "ROUTINES to MANIPULATE CAL_RAM resource" from Caldiag960
08/30/02 EG Move my "SHIFT_CAL routines" from Caldiag960
09/13/02 EG Add (moved from Caldiag project) rt_ld_tset() & rt_ld_fset()
09/24/02 EG Change rt_init_cal_ram() & rt_tg_init_misc() to use DEF_VAL_... macros
09/27/02 EG temporary disable min_delay table (redirect to max_delay table),
			until the verilog vernier model can support both max & min delay 
			(now (09/27/02) it supports only max delay) 
10/11/02 EG change/debug rt_fillAllFmt() to use properly F_Paths[][]
01/23/03 EG change bestFit3() input arguments to [fs] - (femto-seconds)
12/12/03 GLS modifed HiZ and EDM formats to fit DPIN96
03/23/04 HC implement signal-wise mask compare(global mask) function for DPIN96
            This action calls for the creation of 3 functions 
06/10/04 HC modify the format logic ram content to invert HZ bit when an environmental
            varibale is set
12/07/04 HC change the setting of the fail mode to separate the role of the High comparator
            and the low comparator
*/

#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <stdarg.h>
#ifdef TIMING_DEBUG
//for debug purposes only
#include <bitset>
#include <iostream>
//for debug purposes only
#endif
#include "rt_cal.h"
#include "rt_cd_fmt_lgc_macros.h"
#include "rt_pg_internal.h"
#include "rt_i960.h"
#include "CSCTesterMode.h"
#include <iomanip>
#include <fstream>
#include "rt_system.h"

//for debug purposes only
using namespace std;
//for debug purposes only


#define OMNI_FIX_READ_B4_WRITE	rt_vp_set_vp(RT_VP_NULL); 

#define E_VERNIER	1	/* 1 => real HW (Emil's behavioral model); 0 => Brian's behavioral model */

/*-----------------------------------------------------------------------*/

RtTgMuxMode g_muxMode			[N_SLICES_x18] [N_OMNI_CHNL];
BYTE g_GateDelay [N_OMNI_CHNL+2];
CalTlsbTime * p_F_CAL_RAM	[2] = { &F_CAL_RAM_MUX_OFF[0][0][0][0], &F_CAL_RAM_MUX_ON[0][0][0][0] };

static int SyncMode = 0 ;

#define SIMULATION ( ! g_tester_mapped )

#define DRV_EXP_CAL_INIT_VAL	0x80


#define lMin(a,b) ((a>b)?b:a) 
#define lMax(a,b) ((b>a)?b:a)

//##ModelId=3FCF75A500C4
typedef struct  {
	int fmt_lgc_mem_indx ;
	UINT fmt_lgc0  ;
	UINT fmt_lgc1	;
	const char* fmt_nmemonic ;
	const char* fmt_desc ;
	}FmtLgcData;
		

#define FMT_LGC_ENTERIES 64
#define FMT_LGC_INDX_MASK 0x3f
static FmtLgcData _fmtLgcData[FMT_LGC_ENTERIES] ;
static UINT lastFmt ;

const BYTE RT_FMT_DLV_N_PRE_ZBYTE = (BYTE)RT_FMT_DADDR_M ;
//const BYTE RT_FMT_DLV_N_PRE_ZBYTE_= (BYTE)RT_FMT_DLV_N_PRE_Z ;
const BYTE RT_FMT_DLV_N__PRE_ZBYTE = (BYTE)RT_FMT_DADDR_N ;
//const BYTE RT_FMT_DLV_N__PRE_ZBYTE_= (BYTE)RT_FMT_DLV_N__PRE_Z ;
const BYTE RT_FMT_DC_BYTE = (BYTE)RT_FMT_DC ;
const BYTE RT_FMT_DDF_BYTE = (BYTE)RT_FMT_DDF ;
const BYTE RT_FMT_LVM_HIZ_BYTE = (BYTE)RT_FMT_LVM_HIZ ;
const BYTE RT_FMT_DDG_M_BYTE = (BYTE)RT_FMT_DDG_M ;
const BYTE RT_FMT_DDG_M_BYTE_= (BYTE)RT_FMT_DDG_M_ ;
const BYTE RT_FMT_DDG_N_BYTE = (BYTE)RT_FMT_DDG_N ;
const BYTE RT_FMT_DDG_N_BYTE_= (BYTE)RT_FMT_DDG_N_ ;
const BYTE RT_FMT_DDG_O_BYTE = (BYTE)RT_FMT_DDG_O ;
const BYTE RT_FMT_DDG_O_BYTE_= (BYTE)RT_FMT_DDG_O_ ;
const BYTE RT_FMT_DDG_P_BYTE = (BYTE)RT_FMT_DDG_P ;
const BYTE RT_FMT_DDG_P_BYTE_= (BYTE)RT_FMT_DDG_P_ ;
const BYTE RT_FMT_DH_BYTE = (BYTE)RT_FMT_DH ;
const BYTE RT_FMT_DLV_M_BYTE = (BYTE)RT_FMT_DLV_M ;
const BYTE RT_FMT_DLV_M_BYTE_= (BYTE)RT_FMT_DLV_M_ ;
const BYTE RT_FMT_DLV_N_BYTE = (BYTE)RT_FMT_DLV_N ;
const BYTE RT_FMT_DLV_N_BYTE_= (BYTE)RT_FMT_DLV_N_ ;
const BYTE RT_FMT_DLV_O_BYTE = (BYTE)RT_FMT_DLV_O ;
const BYTE RT_FMT_DLV_O_BYTE_= (BYTE)RT_FMT_DLV_O_ ;
//const BYTE RT_FMT_DLV_P_BYTE = (BYTE)RT_FMT_DLV_P ;
const BYTE RT_FMT_DLV_P_BYTE_= (BYTE)RT_FMT_DLV_P_ ;
const BYTE RT_FMT_DSRC1_BYTE = (BYTE)RT_FMT_DSRC1 ;
const BYTE RT_FMT_DSRC1_BYTE_= (BYTE)RT_FMT_DSRC1_ ;
const BYTE RT_FMT_DSRC2_BYTE = (BYTE)RT_FMT_DSRC2 ;
const BYTE RT_FMT_DSRC2_BYTE_= (BYTE)RT_FMT_DSRC2_ ;
//const BYTE RT_FMT_DVHH_BYTE = (BYTE)RT_FMT_DVHH ;
const BYTE RT_FMT_DZ_BYTE = (BYTE)RT_FMT_DZ ;
const BYTE RT_FMT_EADDR_M_BYTE = (BYTE)RT_FMT_EADDR_M ;
const BYTE RT_FMT_EADDR_M_BYTE_= (BYTE)RT_FMT_EADDR_M_ ;
const BYTE RT_FMT_EADDR_N_BYTE = (BYTE)RT_FMT_EADDR_N ;
const BYTE RT_FMT_EADDR_N_BYTE_= (BYTE)RT_FMT_EADDR_N_ ;
const BYTE RT_FMT_EDG_M_BYTE = (BYTE)RT_FMT_EDG_M ;
const BYTE RT_FMT_EDG_M_BYTE_= (BYTE)RT_FMT_EDG_M_ ;
const BYTE RT_FMT_EDG_N_BYTE = (BYTE)RT_FMT_EDG_N ;
const BYTE RT_FMT_EDG_N_BYTE_= (BYTE)RT_FMT_EDG_N_ ;
const BYTE RT_FMT_EDG_O_BYTE = (BYTE)RT_FMT_EDG_O ;
const BYTE RT_FMT_EDG_O_BYTE_= (BYTE)RT_FMT_EDG_O_ ;
const BYTE RT_FMT_EDG_P_BYTE = (BYTE)RT_FMT_EDG_P ;
const BYTE RT_FMT_EDG_P_BYTE_= (BYTE)RT_FMT_EDG_P_ ;
const BYTE RT_FMT_ELVM_MLO_BYTE = (BYTE)RT_FMT_ELVN_MLO ;
const BYTE RT_FMT_EDMDUT_BYTE = (BYTE)RT_FMT_EDMDUT ; 
/*const BYTE RT_FMT_ED_HC_BYTE = (BYTE)RT_FMT_ED_HC ;
const BYTE RT_FMT_ED_LC_BYTE = (BYTE)RT_FMT_ED_LC ;
*/
const BYTE RT_FMT_MASK_M_BYTE = (BYTE)RT_FMT_MASK_M ;
const BYTE RT_FMT_MASK_N_BYTE = (BYTE)RT_FMT_MASK_N ;
const BYTE RT_FMT_EH_BYTE = (BYTE)RT_FMT_EH ;
const BYTE RT_FMT_EL_BYTE = (BYTE)RT_FMT_EL ;
const BYTE RT_FMT_ELV_M_BYTE = (BYTE)RT_FMT_ELV_M ;
const BYTE RT_FMT_ELV_M_BYTE_= (BYTE)RT_FMT_ELV_M_ ;
const BYTE RT_FMT_ELV_N_BYTE = (BYTE)RT_FMT_ELV_N ;
const BYTE RT_FMT_ELV_N_BYTE_= (BYTE)RT_FMT_ELV_N_ ;
const BYTE RT_FMT_ELV_O_BYTE = (BYTE)RT_FMT_ELV_O ;
const BYTE RT_FMT_ELV_O_BYTE_= (BYTE)RT_FMT_ELV_O_ ;
const BYTE RT_FMT_ELV_P_BYTE = (BYTE)RT_FMT_ELV_P ;
const BYTE RT_FMT_ELV_P_BYTE_= (BYTE)RT_FMT_ELV_P_ ;
const BYTE RT_FMT_EM_BYTE = (BYTE)RT_FMT_EM ;
const BYTE RT_FMT_ESRC1_BYTE = (BYTE)RT_FMT_ESRC1 ;
const BYTE RT_FMT_ESRC1_BYTE_= (BYTE)RT_FMT_ESRC1_ ;
const BYTE RT_FMT_ESRC2_BYTE = (BYTE)RT_FMT_ESRC2 ;
const BYTE RT_FMT_ESRC2_BYTE_= (BYTE)RT_FMT_ESRC2_ ;
const BYTE RT_FMT_EV_BYTE = (BYTE)RT_FMT_EV ;
const BYTE RT_FMT_OW_BYTE = (BYTE)RT_FMT_OW ;
const BYTE RT_FMT_DL_BYTE = (BYTE)RT_FMT_DL ;


void rt_init_CALRAM_TDR_structures(void);
/*---------------------------------------------------------------------------*/
void
rt_ld_tset(UINT* vp, UINT es, REAL per, REAL t1, REAL t2, REAL t3, REAL t4)
{
	UINT val1, val2, val3, val4, chan, chans, lclVp[2] ;
	lclVp[0] =  1 ;
	rt_tg_set_period(ALL_OMNI, es, SEC(per));
	val1 = SEC(t1); val2 = SEC(t2);
	val3 = SEC(t3); val4 = SEC(t4); 
	for ( chan = 0, chans = vp[0] ; chan < chans ; chan++ ){
		lclVp[1] = vp[chan+1] ;
		rt_tg_set_t1(lclVp, es, &val1);
		rt_tg_set_t2(lclVp, es, &val2);
		rt_tg_set_t3(lclVp, es, &val3);
		rt_tg_set_t4(lclVp, es, &val4);
	}
}



/*---------------------------------------------------------------------------*/
void
rt_ld_fset(UINT* vp, UINT es, RtTgFmt f1, RtTgFmt f2, RtTgFmt f3, RtTgFmt f4)
{
	UINT chan, chans, lclVp[2] ;
	lclVp[0] =  1 ;
	for ( chan = 0, chans = vp[0] ; chan < chans ; chan++ ){
		lclVp[1] = vp[chan+1] ;
		rt_tg_set_f1(lclVp, es, &f1 );
		rt_tg_set_f2(lclVp, es, &f2 );
		rt_tg_set_f3(lclVp, es, &f3 );
		rt_tg_set_f4(lclVp, es, &f4 );
	}
}

/*---------------------------------------------------------------------------*/
static void
rt_tg_clr_tg_hist_ram()
{
	UINT p[S_TG_HST_RAM];
	memset(p,'\0', sizeof(p) );	
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2burstwrite(ALL_OMNI,R_TG_HST_RAM, 0, S_TG_HST_RAM, p);
OMNI_FIX_READ_B4_WRITE
}
static void
_delay()
{
	/* 4 dummy cycles when switching region */
OMNI_FIX_READ_B4_WRITE
	K2write(ALL_OMNI,R_SYS_DUMMY, 0x0); 
	K2write(ALL_OMNI,R_SYS_DUMMY, 0x0);
	K2write(ALL_OMNI,R_SYS_DUMMY, 0x0); 
	K2write(ALL_OMNI,R_SYS_DUMMY, 0x0);
}

void
rt_init_cal_ram()
{
	UINT i , j, jj, p[S_TG_CAL_RAM/4]  ;
	j = S_TG_CAL_RAM / 4 ;
/*	memset(p,'\0', (S_TG_CAL_RAM / 4 ) * sizeof(int) );*/
	jj = j / 2 - 2;	/* because we have 4 less DRV than CMP formats */
	for (i=0; i<jj; i++)		p[i] = DEF_VAL_DRV_CAL_RAM;
	for (i=jj; i<j; i++)		p[i] = DEF_VAL_CMP_CAL_RAM;
	for ( i = 0 ; i < N_DRV_FMTS ; i++ ) 
		p[i] = DEF_VAL_DRV_CAL_RAM;
	for ( i = N_DRV_FMTS ; i < S_TG_CAL_RAM0/2 ; i++ ) 
		p[i] = DEF_VAL_CMP_CAL_RAM;
	for ( i = S_TG_CAL_RAM0/2 ; i < (N_DRV_FMTS + S_TG_CAL_RAM0/2 ); i++ ) 
		p[i] = DEF_VAL_DRV_CAL_RAM;
	for ( i = (N_DRV_FMTS + S_TG_CAL_RAM0/2 ) ; i < S_TG_CAL_RAM0 ; i++ ) 
		p[i] = DEF_VAL_CMP_CAL_RAM;
	_delay();
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2burstwrite(OMNI, R_TG_CAL_RAM0, 0, S_TG_CAL_RAM0, p);
	_delay();
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2burstwrite(OMNI, R_TG_CAL_RAM1, 0, S_TG_CAL_RAM1, p);
	_delay();
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2burstwrite(OMNI, R_TG_CAL_RAM2, 0, S_TG_CAL_RAM2, p);
	_delay();
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2burstwrite(OMNI, R_TG_CAL_RAM3, 0, S_TG_CAL_RAM3, p);
	/*
	for ( i = 0 ; i < 4 ; i++ ){
		K2burstwrite(ALL_OMNI,R_TG_CAL_RAM, i*j, j, p);
		_delay();
	}*/
OMNI_FIX_READ_B4_WRITE
}

void
rt_init_cvrn_ram()
{
//#if 1
    if ( (CSCTesterMode::getInstance())->getTesterMode() == csc::keOnline) {
void rt_cal_10_2p5();
void rt_init_cvrn_ram_VSSver111();
//    printf("\n===============================\n"
//             " GENERATE DEFAULT CVRN VALUES"
//           "\n=================================\n");
    rt_cal_10_2p5();
    rt_init_cvrn_ram_VSSver111();
//#else    
    } else {
	UINT* VernierPalette ;
	UINT VernierPalette_tt[128] = { /* _tt 10ps, 127ps */
		00000, 0X002, 0X004, 0X006, 0X008, 0X00A, 0X00C, 0X021, 
		0X023, 0X025, 0X027, 0X029, 0X02B, 0X040, 0X042, 0X044, 
		0X046, 0X048, 0X04A, 0X04C, 0X061, 0X063, 0X065, 0X067, 
		0X069, 0X06B, 0X080, 0X082, 0X084, 0X086, 0X088, 0X08A, 
		0X08C, 0X0A1, 0X0A3, 0X0A5, 0X0A7, 0X0A9, 0X0AB, 0X0C0, 
		0X0C2, 0X0C4, 0X0C6, 0X0C8, 0X0CA, 0X0CC, 0X0E1, 0X0E3, 
		0X0E5, 0X0E7, 0X0E9, 0X0EB, 0X100, 0X102, 0X104, 0X106, 
		0X108, 0X10A, 0X10C, 0X121, 0X123, 0X125, 0X127, 0X129, 
		0X12B, 0X140, 0X142, 0X144, 0X146, 0X148, 0X14A, 0X14C, 
		0X161, 0X163, 0X165, 0X167, 0X169, 0X16B, 0X180, 0X182, 
		0X184, 0X186, 0X188, 0X18A, 0X18C, 0X1A1, 0X1A3, 0X1A5, 
		0X1A7, 0X1A9, 0X1AB, 0X1C0, 0X1C2, 0X1C4, 0X1C6, 0X1C8, 
		0X1CA, 0X1CC, 0X1E1, 0X1E3, 0X1E5, 0X1E7, 0X1E9, 0X1EB, 
		0X200, 0X202, 0X204, 0X206, 0X208, 0X20A, 0X1F8, 0X221, 
		0X223, 0X225, 0X227, 0X229, 0X22B, 0X240, 0X242, 0X244, 
		0X246, 0X248, 0X24A, 0X238, 0X261, 0X263, 0X265, 0X267 }; 
	UINT VernierPalette_ss[128] = { /* _ss 13ps, 164ps */
		00000, 0X002, 0X003, 0X005, 0X006, 0X008, 0X009, 0X00B, 
		0X00C, 0X021, 0X00F, 0X024, 0X012, 0X027, 0X015, 0X02A, 
		0X018, 0X02D, 0X01B, 0X030, 0X01E, 0X033, 0X048, 0X036, 
		0X04B, 0X039, 0X04E, 0X03C, 0X051, 0X03F, 0X054, 0X069, 
		0X057, 0X06C, 0X05A, 0X082, 0X05D, 0X085, 0X073, 0X088, 
		0X076, 0X08B, 0X0A0, 0X08E, 0X0A3, 0X091, 0X0A6, 0X094, 
		0X0A9, 0X097, 0X0AC, 0X0C1, 0X0AF, 0X0C4, 0X0B2, 0X0C7, 
		0X0B5, 0X0CA, 0X0B8, 0X0CD, 0X0BB, 0X0D0, 0X0BE, 0X0D3, 
		0X0E8, 0X0D6, 0X0EB, 0X0D9, 0X0EE, 0X0DC, 0X0F1, 0X0DF, 
		0X0F4, 0X109, 0X0F7, 0X10C, 0X0FA, 0X122, 0X0FD, 0X125, 
		0X127, 0X128, 0X12A, 0X12B, 0X140, 0X12E, 0X143, 0X131, 
		0X146, 0X134, 0X149, 0X137, 0X14C, 0X161, 0X14F, 0X164, 
		0X152, 0X167, 0X155, 0X16A, 0X158, 0X16D, 0X15B, 0X170, 
		0X15E, 0X173, 0X188, 0X176, 0X18B, 0X179, 0X18E, 0X17C, 
		0X191, 0X17F, 0X194, 0X1A9, 0X197, 0X1AC, 0X19A, 0X1C2, 
		0X19D, 0X1C5, 0X1C7, 0X1C8, 0X1CA, 0X1CB, 0X1E0, 0X1CE };
//  gls 10/1/03
//	if ( CfgGetSysInfo(CFG_KSIMGATETYPE) == KS_BEHAVIORAL )
		VernierPalette = VernierPalette_ss ;
//	else
//		VernierPalette = VernierPalette_tt ;
	if ( g_tester_mapped ) VernierPalette = VernierPalette_tt ;
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2burstwrite(ALL_OMNI,R_TG_ALL_VRN_CAL_RAM, 0, S_TG_ALL_VRN_CAL_RAM, VernierPalette);
OMNI_FIX_READ_B4_WRITE
//#endif
    } // end if ( (CSCTesterMode::getInstance())->getTesterMode() == csc::keOnline)
}

void
rt_init_cvrn_ram_VSSver111()
{
#if E_VERNIER	/* 1 => real HW (Emil's behavioral model); 0 => Brian's behavioral model */

#if 1	/*  0->use tables; 1->calculate tables =f(gate delay delivered by clk10_2p5() cal */
REAL GATE_DLY, PICO_DLY;
UINT i, r, p, chans=48, cvrn[128];
int nano_v[32], pico_v[5];
	/* calculate  average gate delay (for all ch, excluding utility ones) */
	for (GATE_DLY=0, i=0; i<chans; i++) GATE_DLY += (g_GateDelay[i]+1);
	GATE_DLY /= chans;
	GATE_DLY = 2500000 / GATE_DLY;	/* average 1 Gate Delay in [ps] */
	PICO_DLY = GATE_DLY / 12.5;
/*printf("\n AVERAGE for %d channels: GATE_DLY=%g [ps] PICO_DLY=%g [ps]",
		chans, GATE_DLY/1000, PICO_DLY/1000);*/
    for (r=0; r<32; r++) {
        nano_v[r] = (int)(GATE_DLY + 0.5);
    }
    for (p=0; p<5; p++) {
        pico_v[p] = (int)((1<<p) * PICO_DLY + 0.5);
    }

    rt_BestFit3(nano_v, pico_v, cvrn);
#if 0
	for (i=120; i<128; i++) {
		printf("\n CVRN[%3d] = %#04X", i, cvrn[i]);
	}
	printf("\n");
#endif
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2burstwrite(ALL_OMNI,R_TG_ALL_VRN_CAL_RAM, 0, S_TG_ALL_VRN_CAL_RAM, cvrn);
	return;

#else //#if 1	/*  0->use tables; 1->calculate tables =f(gate delay delivered by clk10_2p5() cal */
	
	if (
		CfgGetSysInfo(CFG_KSIMGATETYPE) == KS_BEHAVIORAL
		/* next 2 line (when enabled) temporary disables max&min_delay
		table (redirect to max_delay table),
		until the verilog vernier model can support both max & min delay
		(now (09/27/02) it supports only max delay) */
		|| CfgGetSysInfo(CFG_KSIMGATETYPE) == KS_OMNIMAX 
		|| CfgGetSysInfo(CFG_KSIMGATETYPE) == KS_OMNIMIN 
		) {
#  if 1	/* 0 -> use "ss" cvrn table; 1 -> use "tt" cvrn table */
		UINT VernierPalette[128] = { /* _tt 10ps, 127ps */
		00000, 0X002, 0X004, 0X006, 0X008, 0X00A, 0X00C, 0X021, 
		0X023, 0X025, 0X027, 0X029, 0X02B, 0X040, 0X042, 0X044, 
		0X046, 0X048, 0X04A, 0X04C, 0X061, 0X063, 0X065, 0X067, 
		0X069, 0X06B, 0X080, 0X082, 0X084, 0X086, 0X088, 0X08A, 
		0X08C, 0X0A1, 0X0A3, 0X0A5, 0X0A7, 0X0A9, 0X0AB, 0X0C0, 
		0X0C2, 0X0C4, 0X0C6, 0X0C8, 0X0CA, 0X0CC, 0X0E1, 0X0E3, 
		0X0E5, 0X0E7, 0X0E9, 0X0EB, 0X100, 0X102, 0X104, 0X106, 
		0X108, 0X10A, 0X10C, 0X121, 0X123, 0X125, 0X127, 0X129, 
		0X12B, 0X140, 0X142, 0X144, 0X146, 0X148, 0X14A, 0X14C, 
		0X161, 0X163, 0X165, 0X167, 0X169, 0X16B, 0X180, 0X182, 
		0X184, 0X186, 0X188, 0X18A, 0X18C, 0X1A1, 0X1A3, 0X1A5, 
		0X1A7, 0X1A9, 0X1AB, 0X1C0, 0X1C2, 0X1C4, 0X1C6, 0X1C8, 
		0X1CA, 0X1CC, 0X1E1, 0X1E3, 0X1E5, 0X1E7, 0X1E9, 0X1EB, 
		0X200, 0X202, 0X204, 0X206, 0X208, 0X20A, 0X1F8, 0X221, 
		0X223, 0X225, 0X227, 0X229, 0X22B, 0X240, 0X242, 0X244, 
		0X246, 0X248, 0X24A, 0X238, 0X261, 0X263, 0X265, 0X267 }; 
		rt_vp_set_vp(RT_VP_SYS_CH);
		K2burstwrite(ALL_OMNI,R_TG_ALL_VRN_CAL_RAM, 0, S_TG_ALL_VRN_CAL_RAM, VernierPalette);
#  else // if 1	/* 0 -> use "ss" cvrn table; 1 -> use "tt" cvrn table */
		UINT VernierPalette[128] = { /* _ss 13ps, 164ps */
		00000, 0X002, 0X003, 0X005, 0X006, 0X008, 0X009, 0X00B, 
		0X00C, 0X021, 0X00F, 0X024, 0X012, 0X027, 0X015, 0X02A, 
		0X018, 0X02D, 0X01B, 0X030, 0X01E, 0X033, 0X048, 0X036, 
		0X04B, 0X039, 0X04E, 0X03C, 0X051, 0X03F, 0X054, 0X069, 
		0X057, 0X06C, 0X05A, 0X082, 0X05D, 0X085, 0X073, 0X088, 
		0X076, 0X08B, 0X0A0, 0X08E, 0X0A3, 0X091, 0X0A6, 0X094, 
		0X0A9, 0X097, 0X0AC, 0X0C1, 0X0AF, 0X0C4, 0X0B2, 0X0C7, 
		0X0B5, 0X0CA, 0X0B8, 0X0CD, 0X0BB, 0X0D0, 0X0BE, 0X0D3, 
		0X0E8, 0X0D6, 0X0EB, 0X0D9, 0X0EE, 0X0DC, 0X0F1, 0X0DF, 
		0X0F4, 0X109, 0X0F7, 0X10C, 0X0FA, 0X122, 0X0FD, 0X125, 
		0X127, 0X128, 0X12A, 0X12B, 0X140, 0X12E, 0X143, 0X131, 
		0X146, 0X134, 0X149, 0X137, 0X14C, 0X161, 0X14F, 0X164, 
		0X152, 0X167, 0X155, 0X16A, 0X158, 0X16D, 0X15B, 0X170, 
		0X15E, 0X173, 0X188, 0X176, 0X18B, 0X179, 0X18E, 0X17C, 
		0X191, 0X17F, 0X194, 0X1A9, 0X197, 0X1AC, 0X19A, 0X1C2, 
		0X19D, 0X1C5, 0X1C7, 0X1C8, 0X1CA, 0X1CB, 0X1E0, 0X1CE }; 
		rt_vp_set_vp(RT_VP_SYS_CH);
		K2burstwrite(ALL_OMNI,R_TG_ALL_VRN_CAL_RAM, 0, S_TG_ALL_VRN_CAL_RAM, VernierPalette);
#  endif // if 1	/* 0 -> use "ss" cvrn table; 1 -> use "tt" cvrn table */
	} else if ( CfgGetSysInfo(CFG_KSIMGATETYPE) == KS_OMNIMIN ) {
		UINT VernierPalette[128] = { /* _ff 8ps, 100ps */
		00000, 0X003, 0X005, 0X007, 0X00A, 0X020, 0X022, 0X011, 
		0X027, 0X016, 0X02C, 0X042, 0X044, 0X047, 0X049, 0X038, 
		0X04E, 0X064, 0X053, 0X069, 0X058, 0X081, 0X084, 0X086, 
		0X075, 0X08B, 0X0A1, 0X090, 0X0A6, 0X0A8, 0X0AB, 0X0AD, 
		0X0C3, 0X0B2, 0X0C8, 0X0B7, 0X0CD, 0X0E3, 0X0E5, 0X0E8, 
		0X0EA, 0X100, 0X0EF, 0X105, 0X0F4, 0X10A, 0X120, 0X122, 
		0X125, 0X127, 0X116, 0X12C, 0X142, 0X131, 0X147, 0X149, 
		0X14C, 0X14E, 0X164, 0X153, 0X169, 0X158, 0X16E, 0X184, 
		0X186, 0X189, 0X18B, 0X1A1, 0X190, 0X1A6, 0X195, 0X1AB, 
		0X1C1, 0X1C3, 0X1B2, 0X1C8, 0X1B7, 0X1CD, 0X1E3, 0X1D2, 
		0X1E8, 0X1EA, 0X200, 0X1EF, 0X205, 0X1F4, 0X20A, 0X220, 
		0X20F, 0X225, 0X227, 0X216, 0X22C, 0X242, 0X231, 0X247, 
		0X236, 0X24C, 0X262, 0X264, 0X253, 0X269, 0X258, 0X26E, 
		0X284, 0X273, 0X289, 0X28B, 0X2A1, 0X290, 0X2A6, 0X295, 
		0X2AB, 0X2C1, 0X2B0, 0X2C6, 0X2C8, 0X2B7, 0X2CD, 0X2E3, 
		0X2D2, 0X2E8, 0X2D7, 0X300, 0X303, 0X305, 0X2F4, 0X30A };
		rt_vp_set_vp(RT_VP_SYS_CH);
		K2burstwrite(ALL_OMNI,R_TG_ALL_VRN_CAL_RAM, 0, S_TG_ALL_VRN_CAL_RAM, VernierPalette);
	} else if ( CfgGetSysInfo(CFG_KSIMGATETYPE) == KS_OMNIMAX ) {
		UINT VernierPalette[128] = { /* _ss 13ps, 164ps */
		00000, 0X002, 0X003, 0X005, 0X006, 0X008, 0X009, 0X00B, 
		0X00C, 0X021, 0X00F, 0X024, 0X012, 0X027, 0X015, 0X02A, 
		0X018, 0X02D, 0X01B, 0X030, 0X01E, 0X033, 0X048, 0X036, 
		0X04B, 0X039, 0X04E, 0X03C, 0X051, 0X03F, 0X054, 0X069, 
		0X057, 0X06C, 0X05A, 0X082, 0X05D, 0X085, 0X073, 0X088, 
		0X076, 0X08B, 0X0A0, 0X08E, 0X0A3, 0X091, 0X0A6, 0X094, 
		0X0A9, 0X097, 0X0AC, 0X0C1, 0X0AF, 0X0C4, 0X0B2, 0X0C7, 
		0X0B5, 0X0CA, 0X0B8, 0X0CD, 0X0BB, 0X0D0, 0X0BE, 0X0D3, 
		0X0E8, 0X0D6, 0X0EB, 0X0D9, 0X0EE, 0X0DC, 0X0F1, 0X0DF, 
		0X0F4, 0X109, 0X0F7, 0X10C, 0X0FA, 0X122, 0X0FD, 0X125, 
		0X127, 0X128, 0X12A, 0X12B, 0X140, 0X12E, 0X143, 0X131, 
		0X146, 0X134, 0X149, 0X137, 0X14C, 0X161, 0X14F, 0X164, 
		0X152, 0X167, 0X155, 0X16A, 0X158, 0X16D, 0X15B, 0X170, 
		0X15E, 0X173, 0X188, 0X176, 0X18B, 0X179, 0X18E, 0X17C, 
		0X191, 0X17F, 0X194, 0X1A9, 0X197, 0X1AC, 0X19A, 0X1C2, 
		0X19D, 0X1C5, 0X1C7, 0X1C8, 0X1CA, 0X1CB, 0X1E0, 0X1CE }; 
		rt_vp_set_vp(RT_VP_SYS_CH);
		K2burstwrite(ALL_OMNI,R_TG_ALL_VRN_CAL_RAM, 0, S_TG_ALL_VRN_CAL_RAM, VernierPalette);
	}
	
#endif //#if 1	/*  0->use tables; 1->calculate tables =f(gate delay delivered by clk10_2p5() cal */

#else // #if E_VERNIER	/* 1 => real HW (Emil's behavioral model); 0 => Brian's behavioral model */
	UINT p[S_TG_ALL_VRN_CAL_RAM];
	int i;
	REAL j;
	rt_vp_set_vp(RT_VP_SYS_CH);
	for ( i = 0; i < S_TG_ALL_VRN_CAL_RAM; i++ ){
		/* This needs to be revisited when behavioral model is replaced
			with actual model from hung 
		j = 2.44*i ;   19.5325 / 8   */
		j = i ;
		p[i] = (UINT)j;
	}
	K2burstwrite(ALL_OMNI,R_TG_ALL_VRN_CAL_RAM, 0, S_TG_ALL_VRN_CAL_RAM, p);
#endif // #if E_VERNIER	/* 1 => real HW (Emil's behavioral model); 0 => Brian's behavioral model */

OMNI_FIX_READ_B4_WRITE
}

void
rt_init_drv_exp_cal()
{
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2write(ALL_OMNI, R_TG_A_DRV_CAL, DRV_EXP_CAL_INIT_VAL);
	K2write(ALL_OMNI, R_TG_B_DRV_CAL, DRV_EXP_CAL_INIT_VAL);
	K2write(ALL_OMNI, R_TG_C_DRV_CAL, DRV_EXP_CAL_INIT_VAL);
	K2write(ALL_OMNI, R_TG_D_DRV_CAL, DRV_EXP_CAL_INIT_VAL);
	K2write(ALL_OMNI, R_TG_A_EXP_CAL, DRV_EXP_CAL_INIT_VAL);
	K2write(ALL_OMNI, R_TG_B_EXP_CAL, DRV_EXP_CAL_INIT_VAL);
	K2write(ALL_OMNI, R_TG_C_EXP_CAL, DRV_EXP_CAL_INIT_VAL);
	K2write(ALL_OMNI, R_TG_D_EXP_CAL, DRV_EXP_CAL_INIT_VAL);

OMNI_FIX_READ_B4_WRITE
}
static void
rt_reset_per_osc()
{
	K2write(ALL_OMNI, R_TG_DFLT_PER_VAL, RT_TG_DEFAULT_PERIOD); 
	K2write(ALL_OMNI,R_SYS_DUMMY, 0x0); 
	K2write(ALL_OMNI,R_SYS_DUMMY, 0x0);
	K2write(ALL_OMNI, R_TG_STRT_PER, 0x1);	
}

static void
rt_tg_reset_fifos()
{
	UINT p[S_TG_A_FF_DRV_DAT] ;

	memset(p,'\0', sizeof(p));	
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2burstwrite(ALL_OMNI, R_TG_A_FF_DRV_DAT, 0, S_TG_A_FF_DRV_DAT, p );
	K2burstwrite(ALL_OMNI, R_TG_B_FF_DRV_DAT, 0, S_TG_B_FF_DRV_DAT, p );
	K2burstwrite(ALL_OMNI, R_TG_C_FF_DRV_DAT, 0, S_TG_C_FF_DRV_DAT, p );
	K2burstwrite(ALL_OMNI, R_TG_D_FF_DRV_DAT, 0, S_TG_D_FF_DRV_DAT, p );
	
	K2burstwrite(ALL_OMNI, R_TG_A_FF_EXP_DAT, 0, S_TG_A_FF_EXP_DAT, p );
	K2burstwrite(ALL_OMNI, R_TG_B_FF_EXP_DAT, 0, S_TG_B_FF_EXP_DAT, p );
	K2burstwrite(ALL_OMNI, R_TG_C_FF_EXP_DAT, 0, S_TG_C_FF_EXP_DAT, p );
	K2burstwrite(ALL_OMNI, R_TG_D_FF_EXP_DAT, 0, S_TG_D_FF_EXP_DAT, p );

	K2burstwrite(ALL_OMNI, R_TG_A_FF_DRV_VRN, 0, S_TG_A_FF_DRV_VRN, p );
	K2burstwrite(ALL_OMNI, R_TG_B_FF_DRV_VRN, 0, S_TG_B_FF_DRV_VRN, p );
	K2burstwrite(ALL_OMNI, R_TG_C_FF_DRV_VRN, 0, S_TG_C_FF_DRV_VRN, p );
	K2burstwrite(ALL_OMNI, R_TG_D_FF_DRV_VRN, 0, S_TG_D_FF_DRV_VRN, p );
	
	K2burstwrite(ALL_OMNI, R_TG_A_FF_EXP_VRN, 0, S_TG_A_FF_EXP_VRN, p );
	K2burstwrite(ALL_OMNI, R_TG_B_FF_EXP_VRN, 0, S_TG_B_FF_EXP_VRN, p );
	K2burstwrite(ALL_OMNI, R_TG_C_FF_EXP_VRN, 0, S_TG_C_FF_EXP_VRN, p );
	K2burstwrite(ALL_OMNI, R_TG_D_FF_EXP_VRN, 0, S_TG_D_FF_EXP_VRN, p );
	
	K2burstwrite(ALL_OMNI, R_TG_A_FF_STB, 0, S_TG_A_FF_STB, p );
	K2burstwrite(ALL_OMNI, R_TG_B_FF_STB, 0, S_TG_B_FF_STB, p );
	K2burstwrite(ALL_OMNI, R_TG_C_FF_STB, 0, S_TG_C_FF_STB, p );
	K2burstwrite(ALL_OMNI, R_TG_D_FF_STB, 0, S_TG_D_FF_STB, p );
OMNI_FIX_READ_B4_WRITE
	return;
}

void
rt_tg_init_fmt_logic_rams()
{
	/*Following the KI model (and a good measure of housekeeping, 
	drive formats occupy the lower half of format
	logic ram and expect formats take the upper half. There is nothing in OMNI
	that makes that a necessity, any location may be either a drive or an expect
	format and that is determined solely by content and not location. OC
	*/
	int i;
	unsigned int ram0, ram1 ;
	RtTgFmt fmt ;
        
	rt_vp_set_vp(RT_VP_SYS_CH);

        //DIAMOND USED FORMAT
        ram0 =  L<<DD ;
	ram1 = (H<<DE)|(H<<IGNF) ;
	fmt = RT_FMT_DL;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DL" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2L - Drive Low";
	

        //DIAMOND USED FORMAT
        ram0 = H<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(H<<SCAL) ;
	fmt = RT_FMT_DH;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DH" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2H - Drive High";
	

	ram0 = AD_M<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(AD_M<<SCAL) ;
	fmt = RT_FMT_DADDR_M;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_ADDR_M" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2ADDR_M - Drive Address Gen. M";	
	
	
	ram0 = AD_N<<DD  ;
	ram1 = (H<<DE)|(H<<IGNF)|(AD_N<<SCAL) ;
	fmt = RT_FMT_DADDR_N;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_ADDR_N" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2ADDR_N - Drive Address Gen. N";
	
	
	ram0 = DG_M<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(DG_M<<SCAL) ;
	fmt = RT_FMT_DDG_M;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_M" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2DG_M - Drive Data Gen M";
	
	
	ram0 = DG_N<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(DG_N<<SCAL);
	fmt = RT_FMT_DDG_N;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_N" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2DG_N - Drive Data Gen N";
	
	
	ram0 = DG_O<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(DG_O<<SCAL) ;
	fmt = RT_FMT_DDG_O;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_O" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2DG_O - Drive Data Gen O";
	
	
	ram0 = DG_P<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(DG_P<<SCAL) ;
	fmt = RT_FMT_DDG_P;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_P" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2DG_P - Drive Data Gen P";


        //DIAMOND USED FORMAT
        //The HIZ state will not follow the previous, because
        //in the case of double pulse mode, the HIZ mode from
        //the previous edge might be high which will cause the
        //whole cycle to be HIZed instead of driver enabled
        ram0 = (LV_M<<DD); 
	ram1 = (H<<DE)|(H<<IGNF)|(LV_M<<SCAL) ;
	fmt = RT_FMT_DLV_M;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_M" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2LV_M - Drive LVM M";	
	

        //DIAMOND USED FORMAT
	ram0 = (LV_N<<DD)|(PREV<<HZ);
	ram1 = (H<<DE)|(H<<IGNF)|(LV_N<<SCAL) ;
	fmt = RT_FMT_DLV_N;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_N" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2LV_N - Drive LVM N";
	
	
	ram0 = LV_O<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(LV_O<<SCAL) ;
	fmt = RT_FMT_DLV_O;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_O" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2LV_O - Drive LVM O";
	
	
	//ram0 = LV_P<<DD ;
	//ram1 = (H<<DE)|(H<<IGNF)|(LV_P<<SCAL) ;
	//fmt = RT_FMT_DLV_P;
	//K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	//K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_P" ;
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2LV_P - Drive LVM P";
	
	
	ram0 = SRC1<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(SRC1<<SCAL) ;
	fmt = RT_FMT_DSRC1;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_SS1" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2_SS1 - Drive Source Select Bit 1";	
	
	
	ram0 = SRC2<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(SRC2<<SCAL) ;
	fmt = RT_FMT_DSRC2;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_SS2" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2_SS2 - Drive Source Select Bit 2";
		
	
	
	ram0 = FMUX<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|(SRC1<<FMX)|(SRC1<<SCAL);
	fmt = RT_FMT_DDF;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_FMUX" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2FMUX - Drive Fail Mux - Flex Gate at mapinit default";
			
	
	ram0 = (H<<HZ )|( PREV << DD) ;
	ram1 = (H<<DE)|(H<<IGNF) ;
	fmt = RT_FMT_DZ;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_HZ" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2HiZ";	
	
	
	//ram0 = (H<<MSC )|( PREV << DD);
	//ram1 = (H<<DE)|(H<<IGNF)|(H<<SCAL);
	//fmt = RT_FMT_DVHH;
	//K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	//K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DVHH" ;
	//_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2VHH - Drive VHH";
	
     
	/* drv inv */	
	ram0 = ((INV|AD_M)<<DD);
	ram1 = (H<<DE)|(H<<IGNF)|((INV|AD_M)<<SCAL) ;
	fmt = RT_FMT_DLV_N_PRE_Z;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_ADR_M_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2ADR_M_ - Drive Invert Address Gen M";	

	
	ram0 = ((INV|AD_N)<<DD);
	ram1 = (H<<DE)|(H<<IGNF)|((INV|AD_N)<<SCAL) ;
	fmt = RT_FMT_DLV_N__PRE_Z;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_ADR_N_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2ADR_N_ - Drive Invert Address Gen N";	
	
	ram0 = (INV|DG_M)<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|((INV|DG_M)<<SCAL);
	fmt = RT_FMT_DDG_M_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_M_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2DG_M_ - Drive Invert Data Gen M";
	
	
	ram0 = (INV|DG_N)<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|((INV|DG_N)<<SCAL) ;
	fmt = RT_FMT_DDG_N_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_N_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2DG_N_ - Drive Invert Data Gen N";
	
	
	ram0 = (INV|DG_O)<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|((INV|DG_O)<<SCAL);
	fmt = RT_FMT_DDG_O_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_O_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2DG_O_ - Drive Invert Data Gen O";
	
	
	ram0 = (INV|DG_P)<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|((INV|DG_P)<<SCAL);
	fmt = RT_FMT_DDG_P_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_DG_P_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2DG_P_ - Drive Invert Data Gen P";
	
	
        //DIAMOND USED FORMAT
	ram0 = ((INV|LV_M)<<DD)|(PREV<<HZ);
	ram1 = (H<<DE)|(H<<IGNF)|((INV|LV_M)<<SCAL);
	fmt = RT_FMT_DLV_M_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_M_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2LV_M_ - Drive Invert LVM M";
	
	
        //DIAMOND USED FORMAT
	ram0 = ((INV|LV_N)<<DD)|(PREV<<HZ);
	ram1 = (H<<DE)|(H<<IGNF)|((INV|LV_N)<<SCAL) ;
	fmt = RT_FMT_DLV_N_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_N_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2LV_N_ - Drive Invert LVM N";
	
	
	ram0 = (INV|LV_O)<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|((INV|LV_O)<<SCAL) ;
	fmt = RT_FMT_DLV_O_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_O_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2LV_O_ - Drive Invert LVM O";
	
	
	ram0 = (INV|LV_P)<<DD  ;
	ram1 = (H<<DE)|(H<<IGNF)|((INV|LV_P)<<SCAL) ;
	fmt = RT_FMT_DLV_P_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_LV_P_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2LV_P_ - Drive Invert LVM P";	
	
	
	ram0 = (INV|SRC1)<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|((INV|SRC1)<<SCAL);
	fmt = RT_FMT_DSRC1_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_SS1_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2_SS1_ - Drive Invert Source Select Bit 1";
	
	
	ram0 = (INV|SRC2)<<DD ;
	ram1 = (H<<DE)|(H<<IGNF)|((INV|SRC2)<<SCAL);
	fmt = RT_FMT_DSRC2_;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "D_SS2_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "G2_SS2_ - Drive Invert Source Select Bit 2";	
	
	
        //DIAMOND USED FORMAT
        ram0 = (LV_M<<HZ )|( PREV << DD) ;
	ram1 = (H<<DE)|(H<<IGNF) ;
	fmt = RT_FMT_LVM_HIZ;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "LVM_HIZ" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "LVM HiZ";

#define PREV_D_Z_MSC ((PREV<< DD)|(PREV<<HZ)|(PREV<<MSC))
	
	
	ram0 = PREV_D_Z_MSC ; 
	ram1 = (H<<CW); 
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EL) ;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EL" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Low";
	
	
	ram0 = (H<<LC)|(H<<HC)|PREV_D_Z_MSC ;
	ram1 = H<<CW|H<<SCAL ;
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EH); 
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EH" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect High";	
	
	
	ram0 = (AD_M<<LC)|(AD_M<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(AD_M<<SCAL);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EADDR_M); 
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_ADDR_M" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect address gen M";
	
	
	ram0 = (AD_N<<LC)|(AD_N<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(AD_N<<SCAL) ;
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EADDR_N);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_ADDR_N" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect address gen N";
	
	
	ram0 = (DG_M<<LC)|(DG_M<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(DG_M<<SCAL);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_M);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_M" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Data gen M";
	
	
	ram0 = (DG_N<<LC)|(DG_N<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(DG_N<<SCAL) ;
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_N);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_N" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Data gen N";
	
	
	ram0 = (DG_O<<LC)|(DG_O<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(DG_O<<SCAL);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_O);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_O" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Data gen O";
	
	
	ram0 = (DG_P<<LC)|(DG_P<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(DG_P<<SCAL);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_P);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_P" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Data gen P";
	
	
	ram0 = (LV_M<<LC)|(LV_M<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(LV_M<<SCAL);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_ELV_M);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_M" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect LV M";
	
	
	ram0 = (LV_N<<LC)|(LV_N<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(LV_N<<SCAL);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_N) ;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_N" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect LV N";
	
	
	ram0 = (LV_O<<LC)|(LV_O<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(LV_O<<SCAL);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_ELV_O);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_O" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect LV O";
	
	
	ram0 = (LV_P<<LC)|(LV_P<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(LV_P<<SCAL);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_P);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_P" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect LV P";
	
	
	ram0 = (SRC1<<LC)|(SRC1<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(SRC1<<SCAL);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_ESRC1);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_SS1" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Source Select Bit 1";
	
	
	ram0 = (SRC2<<LC)|(SRC2<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(SRC2<<SCAL);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ESRC2);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_SS2" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Source Select Bit 2";
	
	
	ram0 = PREV_D_Z_MSC ;
	ram1 = (H<<OW)|(H<<IGNF);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_OW);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "OW" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Open Window";
	
	
	ram0 = (L<<LC)|(L<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<IGNF)|(H<<CW) ;
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_DC);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DC" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Don't Care";
	

        //DIAMOND USED FORMAT
	ram0 = (H<<LC)|(L<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(H<<SCAL);
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EM);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EM" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Midband";

	/* exp inv */
	ram0 = ((INV|AD_M)<<LC)|((INV|AD_M)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|((INV|AD_M)<<SCAL) ;
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EADDR_M_) ;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_AD_M_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert Address Gen M";

	ram0 = ((INV|AD_N)<<LC)|((INV|AD_N)<<HC)|PREV_D_Z_MSC;
	ram1 = (H<<CW)|((INV|AD_N)<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EADDR_N_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_AD_N_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert Address Gen N";
	
	ram0 = ((INV|DG_M)<<LC)|((INV|DG_M)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(DG_M<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_M_) ;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_M_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert Data Gen M";
	
	ram0 = ((INV|DG_N)<<LC)|((INV|DG_N)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(DG_N<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_EDG_N_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_N_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert Data Gen N";
	
	ram0 = ((INV|DG_O)<<LC)|((INV|DG_O)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(DG_O<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EDG_O_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_O_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert Data Gen O";
	
	ram0 = ((INV|DG_P)<<LC)|((INV|DG_P)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(DG_P<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EDG_P_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_DG_P_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert Data Gen P";
	
	ram0 = ((INV|LV_M)<<LC)|((INV|LV_M)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(LV_M<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_M_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_M_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert LV M";
	
	ram0 = ((INV|LV_N)<<LC)|((INV|LV_N)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(LV_N<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_N_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_N_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert LV N";
	
	ram0 = ((INV|LV_O)<<LC)|((INV|LV_O)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(LV_O<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELV_O_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_O_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert LV O";
	
	ram0 = ((INV|LV_P)<<LC)|((INV|LV_P)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(LV_P<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt) (RT_TG_FMT_LGC_MASK & RT_FMT_ELV_P_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_LV_P_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert LV P";

	ram0 = ((INV|SRC1)<<LC)|((INV|SRC1)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(SRC1<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ESRC1_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_SS1_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert Source Select 1";
	
	ram0 = ((INV|SRC2)<<LC)|((INV|SRC2)<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(SRC2<<SCAL);
	ram1 |= (ram0 & 0x1000000)?LC_INV:0; /* ram0 is 24bit, if overflow LC inv bit is set...*/
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ESRC2_);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "E_SS2_" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Invert Source Select 2";
	
	
        //DIAMOND USED FORMAT
	ram0 = (LV_N<<LC)|(LV_N<<HC)|PREV_D_Z_MSC;
        //hcai 12/6/2004 modified for independent compare of the high comparator 
        //and low comparator CR CSC00046482
        //piped the data from LVN to the force fail bit so expect high will only
        //look at the high compare and expect low will only look at the low 
        //compare
	ram1 = (H<<CW)|(LV_O<<IGNF)|(LV_N<<FF)|(LV_N<<SCAL);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_ELVN_MLO);

	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "ELVN_MLO" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Data Mask - Data from LV_N mask from LV_O";
	
	
	ram0 = (SRC1<<LC)|(SRC1<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(SRC2<<IGNF)|(SRC1<<SCAL);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EDMDUT);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EDMDUT" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Data Mask Multi DUT - Data from SS1 mask from SS2";
	
/*	
	ram0 = (SRC1<<LC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW);
	fmt = RT_TG_FMT_LGC_MASK&RT_FMT_ED_LC;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "ED_LC" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Data Lo Cmp,Ignore Hi Cmp, see TG_FMT_FAIL_MOD";

	ram0 = (SRC1<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(H<<FF)|(H<<SCAL);
	fmt = RT_TG_FMT_LGC_MASK&RT_FMT_ED_HC;
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "ED_HC" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Data Hi Cmp,Ignore Lo Cmp, see TG_FMT_FAIL_MOD";

*/
	ram0 = (DG_M<<LC)|(DG_M<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW) |(LV_M<<IGNF) ;
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_MASK_M);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "MASK_M" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect DG_M, MASK LVM";

	ram0 = (DG_N<<LC)|(DG_N<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW) |(LV_M<<IGNF) ;
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_MASK_N);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "MASK_N" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect DG_N, MASK LVM";


        //DIAMOND USED FORMAT
	ram0 = (H<<HC)|PREV_D_Z_MSC ;
	ram1 = (H<<CW)|(H<<FF)|(H<<SCAL);
	fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & RT_FMT_EV);
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
	K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0  & M_TG_FMT_LOG_RAM0 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "EV" ;
	_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Expect Valid";

	if ( RT_FMT_E_SPR > RT_FMT_E_SPR_END )
		printf("RT_ERROR > rt_tg_init_fmt_logic_rams too many defined expect formats\n");
	i = RT_FMT_E_SPR & RT_TG_FMT_LGC_MASK ;
	lastFmt = i-1 ;
	while ( i < ( RT_FMT_E_SPR_END & RT_TG_FMT_LGC_MASK ) ) {
		printf("spare format %d initialized to DC\n", i);
		ram0 =  PREV_D_Z_MSC ;
		ram1 = H<<IGNF ;
		fmt = (RtTgFmt)(RT_TG_FMT_LGC_MASK & i);
		K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM0, fmt, ram0 );
		K2writeOffset(ALL_OMNI, R_TG_FMT_LOG_RAM1, fmt , ram1 );
		_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc_mem_indx = fmt ;
		_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc0 = ram0 ;
		_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_lgc1 = ram1 ;
		_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_nmemonic =  "DC" ;
		_fmtLgcData[fmt%FMT_LGC_ENTERIES].fmt_desc = "Spare - initialized to DC";	
		i++;
	}
        
        //for debugging purposes only
        #ifdef TIMING_DEBUG
        for(i = 0; i<FMT_LGC_ENTERIES; i++){
          printf("fmt_nmemonic       : %s\n", _fmtLgcData[i].fmt_nmemonic);
          printf("fmt_desc           : %s\n", _fmtLgcData[i].fmt_desc);
          printf("fmt_lgc_mem_index  : %d\n", _fmtLgcData[i].fmt_lgc_mem_indx);
          cout <<"fmt_lgc_ram_0      : " << bitset<24>(_fmtLgcData[i].fmt_lgc0) << endl;
          cout <<"fmt_lgc_ram_1      : " << bitset<32>(_fmtLgcData[i].fmt_lgc1) << endl;
          cout << endl;
        }
        #endif

OMNI_FIX_READ_B4_WRITE
}
static void
rt_tg_init_misc()
{
	int i ;
	rt_vp_set_vp(RT_VP_SYS_CH);
	K2write(ALL_OMNI, R_TG_FMT_DRV_DD, 0x0 ); /*init formatter flops*/
	K2write(ALL_OMNI, R_TG_FMT_DRV_HIZ, 0x0 );
	K2write(ALL_OMNI, R_TG_FMT_DRV_MISC, 0x0 );
	K2write(ALL_OMNI, R_TG_FMT_EXP_HIZ, 0x0 );
	K2write(ALL_OMNI, R_TG_FMT_EXP_WIND, 0x0 );
	K2write(ALL_OMNI, R_TG_SW_CLK_SRC, 0x0 );
	K2write(ALL_OMNI, R_TG_FMT_RST_EN, 0x0); /* Disable pg_reset of all formatter flip-flops */
	K2write(ALL_OMNI, R_TG_FMT_HIZ_MOD, 0x1); /* Enable hiz format control by drive edge */
	K2write(ALL_OMNI, R_TG_DBG_LO_CMPR, 0x0); /* normal operation of error loop - at PE */
	K2write(ALL_OMNI, R_TG_DBG_HI_CMPR, 0x0); /* normal operation of error loop - at PE */
	K2write(ALL_OMNI, R_TG_HST_MOD, 0xf); /* expect data gets stored in history ram */
	K2write(ALL_OMNI, R_TG_SCF_CMP, 0x17); /* scf - ask brian */
	K2write(ALL_OMNI, R_TG_EVEN_ODD_CH_MX_MOD, DEF_VAL_MUX_MODE); /* don't come out muxing */
	K2write(ALL_OMNI, R_TG_EDGES_DIS, 0x0); /* enable all edges */
	K2write(ALL_OMNI, R_TG_FAIL_MX_PF, RT_TG_FLEX_DDF); /* tb_init.v does 'OR' r18t5_fail_mux_bit and pf */
	for ( i = 0 ; i < S_TG_LATE_FF_RAM - 1 ; i++ )
		K2writeOffset(ALL_OMNI, R_TG_LATE_FF_RAM, i, 0); /* debug only */
	K2write(ALL_OMNI, R_TG_DBG_SW_CFG, 0); /* mux0 and mux1, pw and setup times, cal to replace later */
	K2write(ALL_OMNI, R_TG_DBG_SW_MX, 0); /* starts state machine to control sw asic, bang on it for the hech of it */
        //hcai 12/6/2004 added for independent compare of the high comparator 
        //and low comparator CR CSC00046482 on the 'D' edge only
        //cout << "writing " << RT_TG_INIT_IGN_FAIL_MOD_EXP_VLD << " to all omni address " << R_TG_FMT_FAIL_MOD << endl;
	//K2write(ALL_OMNI, R_TG_FMT_FAIL_MOD, RT_TG_INIT_IGN_FAIL_MOD_EXP_VLD );
        //cout << "writing " << RT_TG_INIT_IGN_FAIL_MOD_SEP_LC_HC_D << " to all omni address " << R_TG_FMT_FAIL_MOD << endl;
        K2write(ALL_OMNI, R_TG_FMT_FAIL_MOD, RT_TG_INIT_IGN_FAIL_MOD_SEP_LC_HC_D);
	K2write(ALL_OMNI, R_TG_OUT_MX_A, 0x2); /* this routes data into the omni (the tg slice) from  */
	K2write(ALL_OMNI, R_TG_OUT_MX_B, 0x3); /* four possible sources, i think... */
	K2write(ALL_OMNI, R_TG_OUT_MX_C, 0x4);
	K2write(ALL_OMNI, R_TG_OUT_MX_D, 0x5);
	K2write(ALL_OMNI, R_TG_DBG_SS_DATA_MX, 0x0 ); /* format data inject from ss bus to replace
												  data that normally comes from pg data data
												  sources */
	K2write(ALL_OMNI, R_TG_VRN_SDB_MOD, (SyncMode)?1:0 ); /* 5ns tg refire rate */
OMNI_FIX_READ_B4_WRITE
}

void
rt_tg_init_ss()
{
	int i;
	rt_vp_set_vp(RT_VP_SYS_CH);
	/* this inits both ss bits to same selection */
	for ( i = 0; i < S_TG_SS_RAM; i++ )
		K2writeOffset(ALL_OMNI, R_TG_SS_RAM, i, (i%16)|((i%16)<<4) );		
OMNI_FIX_READ_B4_WRITE
}


#define EVEN_UTIL(i) (abs(i-RT_VP_UTIL_0)%2==0)


static STATUS
rt_tg_init_fs_ts_value_ram()
{
	UINT i ;
	UINT timbuf[S_TG_TS_RAM_A] ;
	UINT fmtbuf[S_TG_FS_RAM_A] ;
	rt_vp_set_vp(RT_VP_SYS_CH);
	/* all DL */
	for ( i = 0; i < S_TG_TS_RAM_A; i++ ) {
		fmtbuf[i] = RT_FMT_DL; 
		timbuf[i]=(i%4)*RT_TG_DEFAULT_PERIOD/4;
	}


	/* cko fix for compilation error 
	K2burstwrite(ALL_OMNI, R_TG_FS_RAM_A, 0, S_TG_FS_RAM_A, (void*)fmtbuf);
	K2burstwrite(ALL_OMNI, R_TG_FS_RAM_B, 0, S_TG_FS_RAM_B, (void*)fmtbuf);
	K2burstwrite(ALL_OMNI, R_TG_FS_RAM_C, 0, S_TG_FS_RAM_C, (void*)fmtbuf);
	K2burstwrite(ALL_OMNI, R_TG_FS_RAM_D, 0, S_TG_FS_RAM_D, (void*)fmtbuf);
	
	K2burstwrite(ALL_OMNI, R_TG_TS_RAM_A, 0, S_TG_TS_RAM_A, (void*)timbuf);
	K2burstwrite(ALL_OMNI, R_TG_TS_RAM_B, 0, S_TG_TS_RAM_B, (void*)timbuf);
	K2burstwrite(ALL_OMNI, R_TG_TS_RAM_C, 0, S_TG_TS_RAM_C, (void*)timbuf);
	K2burstwrite(ALL_OMNI, R_TG_TS_RAM_D, 0, S_TG_TS_RAM_D, (void*)timbuf);
	*/	
       
       	
	K2burstwrite(ALL_OMNI, R_TG_FS_RAM_A, 0, S_TG_FS_RAM_A, (UINT*)fmtbuf);
	K2burstwrite(ALL_OMNI, R_TG_FS_RAM_B, 0, S_TG_FS_RAM_B, (UINT*)fmtbuf);
	K2burstwrite(ALL_OMNI, R_TG_FS_RAM_C, 0, S_TG_FS_RAM_C, (UINT*)fmtbuf);
	K2burstwrite(ALL_OMNI, R_TG_FS_RAM_D, 0, S_TG_FS_RAM_D, (UINT*)fmtbuf);
	
	K2burstwrite(ALL_OMNI, R_TG_TS_RAM_A, 0, S_TG_TS_RAM_A, (UINT*)timbuf);
	K2burstwrite(ALL_OMNI, R_TG_TS_RAM_B, 0, S_TG_TS_RAM_B, (UINT*)timbuf);
	K2burstwrite(ALL_OMNI, R_TG_TS_RAM_C, 0, S_TG_TS_RAM_C, (UINT*)timbuf);
	K2burstwrite(ALL_OMNI, R_TG_TS_RAM_D, 0, S_TG_TS_RAM_D, (UINT*)timbuf);
	
	OMNI_FIX_READ_B4_WRITE
	return OK;
}

static STATUS
rt_tg_init_period_mem()
{
	
	int i, timbuf[S_TG_PER_RAM];
OMNI_FIX_READ_B4_WRITE
	for ( i = 0 ; i < S_TG_PER_RAM ; i++ ) timbuf[i] = RT_TG_DEFAULT_PERIOD ;
	K2burstwrite(ALL_OMNI, R_TG_PER_RAM, 0, S_TG_PER_RAM, (UINT*)&timbuf);
	return OK;
}
/* this is to be called by the mode switching code AFTER
n_omni has been assigned the final value.
The mode switching code is that code is is called upon
to change the 'ganging' of omni's  */
void
rt_set_sf_pf_anc()
{
	UINT omni = n_omni ;

   

    // cko this is for DPIN96  CR25939
    K2write( OMNI, R_PG_SF_DEL_2,     0x0 );
    K2write( OMNI, R_PG_SF_BACK_DEL_2,0x0 );
    K2write( OMNI, R_PG_PF_STRT,      0x1 );
    K2write( OMNI, R_PG_SF_STRT,      0x1 );
    K2write( OMNI, R_PG_PF_END,       0x0 );
    K2write( OMNI, R_PG_SF_END,       0x0 );


    //  cko comment out, because  for Kalos only
    for ( omni = OMNI0 ; omni < n_omni+OMNI0 ; omni++ ) {

        /* cko
		switch ( omni%4 ) { // here using even/odd 10ns clock. This
							//	allows syncing of omni's on different
							//	boards 
			default:
			case 0 : case 3 :
				K2write(omni, R_PG_SF_DEL_2, 0x1 );
				K2write(omni, R_PG_SF_BACK_DEL_2, 0x1 );
				break;
			case 1 : case 2 :
				K2write(omni, R_PG_SF_DEL_2, 0x0 );
				K2write(omni, R_PG_SF_BACK_DEL_2, 0x0 );
				break;
		}
        

		switch ( omni ) {	
        case OMNI0 :
                // cko comment out, because Kalos model CR25939
				//K2write( omni, R_PG_PF_STRT, 0x1);
				//K2write( omni, R_PG_SF_STRT, 0x1);
				K2write( omni, R_PG_ANC_BSY_STRT, 0x1);
				//K2write( omni, R_PG_PF_END, 0x0);
				//K2write( omni, R_PG_SF_END, 0x0);
				K2write( omni, R_PG_ANC_BSY_END, 0x0);
				break;
        default:
                // cko comment out, because Kalos model CR25939
				//K2write( omni, R_PG_PF_STRT, 0x0);
				//K2write( omni, R_PG_SF_STRT, 0x0);
				K2write( omni, R_PG_ANC_BSY_STRT, 0x0);
				//K2write( omni, R_PG_PF_END, 0x0);
				//K2write( omni, R_PG_SF_END, 0x0);
				K2write( omni, R_PG_ANC_BSY_END, 0x0);
				break;
		}
        */


        // cko CR25939
		//K2write(omni, R_PG_SF_BACK_OUT_DEL, omni );
		//K2write(omni, R_PG_SF_BACK_DEL, 30 - omni );
		
		//K2write(omni, R_PG_SF_DEL, omni );
		K2write(omni, R_PG_SF_IN_DEL, 30 - omni );

        // cko CR25939
		//K2write(omni, R_PG_ANC_BSY_BACK_OUT_DEL, omni );
		//K2write(omni, R_PG_ANC_BSY_BACK_DEL, 30 - omni );

        K2write(OMNI, R_PG_SF_DEL, 0x1); 
        K2write(OMNI, R_PG_SF_BACK_DEL, 0x16); 
        K2write(OMNI, R_PG_SF_BACK_OUT_DEL, 0x8); 

        K2write( OMNI0, R_PG_DEL_MX, 0x1); 
        K2write( OMNI1, R_PG_DEL_MX, 0x0); 

		/*  cko
		K2write(omni, R_PG_ANC_BSY_DEL, omni );
		K2write(omni, R_PG_ANC_BSY_IN_DEL, 30 - omni );
        */

	} // for loop



	/* last in chain */
    // cko  CR25939
	//K2write( n_omni-OMNI0-1, R_PG_PF_END, 0x1);
	//K2write( n_omni-OMNI0-1, R_PG_SF_END, 0x1);
	//K2write( n_omni-OMNI0-1, R_PG_ANC_BSY_END, 0x1);

}
	
STATUS
rt_tg_init()
{
	void rt_cal_10_2p5();
	UINT dummy ;

        //printf("TG Init Start...\n");

        /* lisa 6/1/2004
	rt_db_omni_onyx_startup();
        */
	dummy = K2read(OMNI0, R_OM_VP_RAM0);/* block execution until verilog catches up */
//  cko  02/27/04
//  rt_tg_init_vp() is empty function. Init VP is done in system_init.
//  rt_tg_init_vp();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);/* do it in multiple points to allow multi -*/
//	gls 10/1/03
//	vector_log("#RUNTASK c2p5_mapcal\n");
//	if (CfgGetSysInfo(CFG_KSIMGATETG)) rt_cal_10_2p5();
//	else 
       // rt_tg_init_2p5_vrn();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);/* pin configurations to complete map without -*/
	rt_tg_clr_tg_hist_ram();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);/* being killed by Jesse's network activity -*/
	rt_init_cal_ram();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);/* watchdog */
	rt_init_cvrn_ram();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);
	rt_init_drv_exp_cal();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);
    rt_reset_per_osc();
 	dummy = K2read(OMNI0, R_OM_VP_RAM0);
	rt_tg_init_fs_ts_value_ram();
	dummy = K2read(OMNI0, R_OM_VP_RAM0); /* exec time up to here - KSIM(omni, GameMin, 48ch): 6 hours*/
	rt_tg_init_fmt_logic_rams();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);
	rt_tg_reset_fifos();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);
	rt_tg_init_misc();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);
	rt_tg_init_ss();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);
	rt_tg_init_period_mem();
	dummy = K2read(OMNI0, R_OM_VP_RAM0);
	//rt_tg_init_sync_chan();
	//dummy = K2read(OMNI0, R_OM_VP_RAM0);
    rt_set_sf_pf_anc();
	dummy = K2read(OMNI0, R_OM_VP_RAM0); 
	rt_init_CALRAM_TDR_structures();
	return OK;	/* exec time up to here - KSIM(omni, GameMin, 48ch): 12 hours 35 min*/
}


static STATUS
rt_tg_set_get_pe_driver_state(UINT* vplist, RtTgFrcDD* dd_list, RtTgFrcHIZ* hiz_list, int read)
{
	int	chans, i;
	STATUS status = OK;
#ifndef RT_TG_DISABLE_ERR_CHECK
	if ( vplist == NULL ) 
		printf("RT_ERROR > rt_tg_set_pe_driver_state: vplist null pointer %d", status=ERROR);
	if ( dd_list == NULL )
		printf("RT_ERROR > rt_tg_set_pe_driver_state: dd_list null pointer %d", status=ERROR);
	if ( hiz_list == NULL ) 
		printf("RT_ERROR > rt_tg_set_pe_driver_state: hiz_list null pointer %d", status=ERROR);
	if ( status != OK ) return ERROR;
#endif
	chans = *vplist; 
	vplist++;
	if ( read ) {
		for ( i = 0; i < chans; i++, vplist++, dd_list++, hiz_list++ ) {
			rt_vp_set_vp(*vplist);
			*dd_list = (RtTgFrcDD)K2read(ALL_OMNI, R_TG_FMT_DRV_DD);
			*hiz_list = (RtTgFrcHIZ)K2read(ALL_OMNI, R_TG_FMT_DRV_HIZ);
		}
	}
	else{
		for ( i = 0; i < chans; i++, vplist++, dd_list++, hiz_list++ ) {
			rt_vp_set_vp(*vplist);
			K2write(ALL_OMNI, R_TG_FMT_DRV_DD, *dd_list);
			K2write(ALL_OMNI, R_TG_FMT_DRV_HIZ, *hiz_list);
		}
	}
OMNI_FIX_READ_B4_WRITE
	return status; 
}
STATUS
rt_tg_set_pe_driver_state(UINT* vplist, RtTgFrcDD* dd_list, RtTgFrcHIZ* hiz_list)
{
		return rt_tg_set_get_pe_driver_state(vplist, dd_list, hiz_list, 0);
}
static int
invalidTn(RtTgEdge tn)
{
	switch (tn) {
		case T1: case T2: case T3: case T4: return 0;
		default: return 1;
	}
}
static STATUS 
rt_tg_set_get_Tn(UINT *vplist, UINT tset_addr, UINT* timVal, RtTgEdge tn, int read)
{
	UINT tmpVal ;
	STATUS status = OK ;
	int chans, i;
#ifndef RT_TG_DISABLE_ERR_CHECK
	if ( vplist == NULL ) 
		printf("RT_ERROR > %s%d: vplist null pointer %d\n", 
			(read)?"rt_tg_get_t":"rt_tg_set_t",tn+1,status=ERROR);
	if ( invalidTn(tn) )
		printf("RT_ERROR > %s: bad edge %d err %d\n",  
			(read)?"rt_tg_get_Tn":"rt_tg_set_Tn",tn, status=ERROR);
	if ( tset_addr >= RT_MAX_TSET ) 
		printf("RT_ERROR > %s%d: hiz_list null pointer %d eset %u\n",  
			(read)?"rt_tg_get_t":"rt_tg_set_t",tn+1,
			status=ERROR, tset_addr );
	if ( status != OK ) return ERROR;
#endif
	chans = *vplist; 
	vplist++;
	if ( read ) {
		for ( i = 0; i < chans; i++, vplist++, timVal++ ) {
			rt_vp_set_vp(*vplist);
			*timVal = K2readOffset(ALL_OMNI, RtTgGetTsetReg(tn), tset_addr );
			rt_conv_kalos_to_int(RT_CONV_TG_TSET,*timVal, (int *)timVal);
		}
	}
	else{
		for ( i = 0; i < chans; i++, vplist++, timVal++ ) {
			rt_vp_set_vp(*vplist);
			rt_conv_int_to_kalos(RT_CONV_TG_TSET,*timVal, &tmpVal);
			if ( tmpVal >= RT_TG_MAX_TIM ) {
				printf("RT_ERROR > rt_tg_set_get_Tn chan %u tset_addr %u  val 0x%x edge %d\n", 
					*vplist, tset_addr, tmpVal, tn);
				status = ERROR ;
			}
			K2writeOffset(ALL_OMNI, RtTgGetTsetReg(tn), tset_addr, tmpVal);
			
		}
	}
OMNI_FIX_READ_B4_WRITE
	return status ;
}
STATUS 
rt_tg_set_t1(UINT *vplist, UINT tset_addr, UINT* timVal)
{
	return rt_tg_set_get_Tn(vplist, tset_addr, timVal, T1, 0);
}
STATUS 
rt_tg_get_t1(UINT *vplist, UINT tset_addr, UINT* timVal)
{
	return rt_tg_set_get_Tn(vplist, tset_addr, timVal, T1, 1);
}
STATUS 
rt_tg_set_t2(UINT *vplist, UINT tset_addr, UINT* timVal)
{
	return rt_tg_set_get_Tn(vplist, tset_addr, timVal, T2, 0);
}
STATUS 
rt_tg_get_t2(UINT *vplist, UINT tset_addr, UINT* timVal)
{
	return rt_tg_set_get_Tn(vplist, tset_addr, timVal, T2, 1);
}
STATUS 
rt_tg_set_t3(UINT *vplist, UINT tset_addr, UINT* timVal)
{
	return rt_tg_set_get_Tn(vplist, tset_addr, timVal, T3, 0);
}
STATUS 
rt_tg_get_t3(UINT *vplist, UINT tset_addr, UINT* timVal)
{
	return rt_tg_set_get_Tn(vplist, tset_addr, timVal, T3, 1);
}
STATUS 
rt_tg_set_t4(UINT *vplist, UINT tset_addr, UINT* timVal)
{
	return rt_tg_set_get_Tn(vplist, tset_addr, timVal, T4, 0);
}
STATUS 
rt_tg_get_t4(UINT *vplist, UINT tset_addr, UINT* timVal)
{
	return rt_tg_set_get_Tn(vplist, tset_addr, timVal, T4, 1);
}

STATUS 
rt_tg_set_chan_ena_dis_edge(UINT* vplist, RtTgEnaDis* enaDisFlag)
{
	int	chans, i;
	STATUS status = OK;
#ifndef RT_TG_DISABLE_ERR_CHECK
	if ( vplist == NULL ) 
		printf("RT_ERROR > %s: bad vplist %n err %d\n", 
			"rt_tg_set_chan_ena_dis_edge", (int*)vplist, status=ERROR);  //SPR 161389
	if ( status != OK ) return ERROR;
#endif
	chans = *vplist; 
	vplist++;
	for ( i = 0; i < chans; i++, vplist++,enaDisFlag++  ) {
		rt_vp_set_vp(*vplist);
		K2write(ALL_OMNI, R_TG_EDGES_DIS, (*enaDisFlag==RT_TG_DISABLE)?M_TG_EDGES_DIS:0x0);
	}
OMNI_FIX_READ_B4_WRITE
	return status; 
}
static STATUS
rt_tg_set_get_Fn(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist, RtTgEdge tn, int read)
{
	STATUS status=OK;
	int chans, i;
#if 0
	char* nm ;
	char* desc;
#endif
#ifndef RT_TG_DISABLE_ERR_CHECK
	if ( vplist == NULL ) 
		printf("RT_ERROR > %s%d: vplist null pointer %n err %d\n", 
			(read)?"rt_tg_get_t":"rt_tg_set_t",tn+1, vplist, status=ERROR);  //SPR 161389
	if ( invalidTn(tn) )
		printf("RT_ERROR > %s: bad edge %d err %d\n",  
			(read)?"rt_tg_get_Fn":"rt_tg_set_Fn",tn, status=ERROR);
	if ( fset_addr >= RT_MAX_FSET ) 
		printf("RT_ERROR > %s%d: hiz_list null pointer %d fset %u\n",  
			(read)?"rt_tg_get_t":"rt_tg_set_t",tn+1,
			status=ERROR, fset_addr );
	if ( status != OK ) return ERROR;
#endif
	chans = *vplist; 
	vplist++;
	if ( read ) {
		for ( i = 0; i < chans; i++, vplist++, fmtlist++ ) {
			rt_vp_set_vp(*vplist);
			*fmtlist = (RtTgFmt)K2readOffset(ALL_OMNI, RtTgGetFsetReg(tn), fset_addr );
		}
	}
	else{
		for ( i = 0; i < chans; i++, vplist++, fmtlist++ ) {
#if 0
			rt_tg_fmt_get_name(0,(*fmtlist)&RT_TG_FMT_LGC_MASK,&nm, &desc);
			printf("chan %d writing %s fset reg 0x%x offset 0x%x\n", *vplist, nm, RtGetRegAddress(RtTgGetFsetReg(tn)), fset_addr); 
#endif
			rt_vp_set_vp(*vplist);
			K2writeOffset(ALL_OMNI, RtTgGetFsetReg(tn), fset_addr, *fmtlist );
		}
	}
OMNI_FIX_READ_B4_WRITE
	return OK;
}
STATUS 
rt_tg_set_f1(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist)
{
	return rt_tg_set_get_Fn(vplist, fset_addr, fmtlist, T1, 0);
}
STATUS 
rt_tg_get_f1(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist)
{
	return rt_tg_set_get_Fn(vplist, fset_addr, fmtlist, T1, 1); 
}
STATUS 
rt_tg_set_f2(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist)
{
	return rt_tg_set_get_Fn(vplist, fset_addr, fmtlist, T2, 0); 
}
STATUS 
rt_tg_get_f2(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist)
{
	return rt_tg_set_get_Fn(vplist, fset_addr, fmtlist, T2, 1); 
}
STATUS 
rt_tg_set_f3(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist)
{
	return rt_tg_set_get_Fn(vplist, fset_addr, fmtlist, T3, 0); 
}
STATUS 
rt_tg_get_f3(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist)
{
	return rt_tg_set_get_Fn(vplist, fset_addr, fmtlist, T3, 1); 
}
STATUS 
rt_tg_set_f4(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist)
{
	return rt_tg_set_get_Fn(vplist, fset_addr, fmtlist, T4, 0); 
}
STATUS 
rt_tg_get_f4(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist)
{
	return rt_tg_set_get_Fn(vplist, fset_addr, fmtlist, T4, 1); 
}
static STATUS 
rt_tg_set_get_period(UINT omni, UINT eset_addr, UINT *period, int read)
{
	UINT lPeriod=0;
	STATUS status = OK;
	if ( !read ) rt_conv_int_to_kalos(RT_CONV_TG_TSET,*period, &lPeriod);
#ifndef RT_TG_DISABLE_ERR_CHECK
	if ( omni != ALL_OMNI )
		if ( omni > OMNI15 )
			printf("RT_ERROR > rt_tg_set_get_period: invalid omni chip id \
%u err %d\n", omni, status=ERROR );
	if ( eset_addr >= S_TG_PER_RAM ) 
		printf("RT_ERROR > %s: eset_indx too large err %d indx %u\n",  
			(read)?"rt_tg_get_period":"rt_tg_set_period",
			status=ERROR, eset_addr );
	if ( !read )
		if ( lPeriod > M_TG_PER_RAM || lPeriod < RT_TG_MIN_PERIOD )
			printf("RT_ERROR > %s: period value illegal err %d period %u converted %u\n",
				(read)?"rt_tg_get_period":"rt_tg_set_period",
				status=ERROR, *period, lPeriod );

	if ( status != OK ) return ERROR;
#endif
OMNI_FIX_READ_B4_WRITE
	if ( read ){
		*period = K2readOffset(omni, R_TG_PER_RAM, eset_addr);
		rt_conv_kalos_to_int(RT_CONV_TG_TSET,*period, (int *)period);
	}
	else{
		K2writeOffset(omni, R_TG_PER_RAM, eset_addr, lPeriod );
	}
	return status; 
}
STATUS 
rt_tg_get_period(UINT omni_section, UINT eset_addr, UINT *periodp)
{
	return rt_tg_set_get_period(omni_section, eset_addr, periodp, 1);
}
STATUS 
rt_tg_set_period(UINT omni_section,UINT eset_addr, UINT period)
{
	return rt_tg_set_get_period(omni_section, eset_addr, &period, 0); 
}
static STATUS 
rt_tg_get_fcnt_reg(UINT *vplist, UINT *FailCountList, RtAddress reg)
{
	int	chans, i;
	STATUS status = OK;
#ifndef RT_TG_DISABLE_ERR_CHECK
	if ( vplist == NULL || FailCountList == NULL )
		printf("RT_ERROR > %s reg is %ld: null in arguments err %d vplist %n buf %n\n",
			"rt_tg_get_fcnt", reinterpret_cast<intptr_t>(reg), status=ERROR, vplist, FailCountList);  
	if (status != OK ) return ERROR;
#endif
	chans = *vplist; 
	vplist++;
	for ( i = 0; i < chans; i++, vplist++, FailCountList++ ) {
		rt_vp_set_vp(*vplist);
		*FailCountList = K2read(ALL_OMNI, reg );
	}
OMNI_FIX_READ_B4_WRITE
	return status; 
}
STATUS 
rt_tg_get_a_fcnt(UINT *vplist, UINT *FailCountList)
{
	return rt_tg_get_fcnt_reg(vplist, FailCountList, R_TG_FP_FC_A);
}
STATUS 
rt_tg_get_fcnt(RtTgFcounter counter, UINT *vplist, UINT *FailCountListA, UINT *FailCountListB)
{
	RtAddress reg ;
	STATUS status;
	UINT* buf ;
	switch ( counter ) {
		default:
		case RT_TG_CNT_A:
			reg = R_TG_FP_FC_A ;
			buf = FailCountListA ;
			break;
		case RT_TG_CNT_B:
			reg = R_TG_FP_FC_B ;
			buf = FailCountListB ;
			break;
		case RT_TG_CNT_BOTH:
			status = rt_tg_get_fcnt_reg(vplist, FailCountListA, R_TG_FP_FC_A);
			status |= rt_tg_get_fcnt_reg(vplist, FailCountListB, R_TG_FP_FC_B);
			return status;
			break;
	}
	return rt_tg_get_fcnt_reg(vplist, buf, reg);
}
/* the comparator data that goes to error processing is
mux from either the actual comaprators or a local loop.
The local loop data is dd_bit unless hiz_bit is high.
If hiz bit is high (when local loop data is enabled)
the comp-lo gets a VCC and the comp-hi gets a GND.
For common diag applications hiz_bit should be driven low
and then the local loop data is purely dd_bit. If hiz_bit is kept
low and the enable bit is asserted, dd_bit get piped into
the comp data error processing input. Also, typically, diag
would want both comp inputs to be fed from dd_bit, so both
EL and EH can be used to detect transitions in dd_bit.
So, the following is true if hiz_bit is held low:
A mask of 0x1 enables dd_bit to go to comp-lo fp inputs (use EL).
A mask of 0x2 enables dd_bit to go to comp-hi fp inputs (use EH).
A mask of 0x3 enables dd_bit to go to both comp fp inputs (use either EL or EH).
If hiz_bit is high:
A mask of 0x1 enables VCC to go to comp-lo fp inputs (EL fails always).
A mask of 0x2 enables GND to go to comp-hi fp inputs (EH fails always).
A mask of 0x3 enables VCC and GND to go to comp-lo and comp-hi respectively(both EL and EH fail always).
  The following is true regardless of hiz_bit state:
A value of 0 restores normal operation, PE comparators deliver data to fp.

  int vp[] = { 1, RT_VP_EVEN_CH };
  rt_set_err_loop(vp, RT_TG_ERR_LOOP_DD_TO_COMP_LO );
  sets all even channels' comp-lo fp input to get data from dd_bit.
  where
  rt_set_err_loop(vp, 0x0 );
  restores these channels to normal operation
*/
STATUS
rt_set_err_loop(UINT* vplist, RtTgErrLoop* mask)
{
	int	chans, i;
	STATUS status = OK;
#ifndef RT_TG_DISABLE_ERR_CHECK
	if ( vplist == NULL  ) 
		printf("RT_ERROR > rt_err_loop: null vplist %n err %d", vplist, status=ERROR);  //SPR 161389
	if ( status != OK ) return ERROR;
#endif
	chans = *vplist; 
	vplist++;
	for ( i = 0; i < chans; i++, vplist++, mask++ ) {
		rt_vp_set_vp(*vplist);
		K2write(ALL_OMNI, R_TG_DBG_LO_CMPR, (*mask & RT_TG_ERR_LOOP_DD_TO_COMP_LO)?0xf:0);
		K2write(ALL_OMNI, R_TG_DBG_HI_CMPR, (*mask & RT_TG_ERR_LOOP_DD_TO_COMP_HI)?0xf:0);
		if (  K2read(ALL_OMNI, R_TG_DBG_LO_CMPR ) != ((*mask & RT_TG_ERR_LOOP_DD_TO_COMP_LO)?0xf:0) )
			printf("RT_ERROR > rt_err_loop: failed to write mask %d to chn %u LO cmp err %d\n",
					(*mask & RT_TG_ERR_LOOP_DD_TO_COMP_LO)?0xf:0, *vplist, status=ERROR);
		if (  K2read(ALL_OMNI, R_TG_DBG_HI_CMPR ) != ((*mask & RT_TG_ERR_LOOP_DD_TO_COMP_HI)?0xf:0) )
			printf("RT_ERROR > rt_err_loop: failed to write mask %d to chn %u HI cmp err %d\n",
					(*mask & RT_TG_ERR_LOOP_DD_TO_COMP_HI)?0xf:0, *vplist, status=ERROR);
					
	}
OMNI_FIX_READ_B4_WRITE
	return status; 
}
STATUS
rt_set_err_loop_same(UINT vp, RtTgErrLoop mask)
{
	STATUS status = OK ;
	rt_vp_set_vp(vp);
	K2write(ALL_OMNI, R_TG_DBG_LO_CMPR, (mask & RT_TG_ERR_LOOP_DD_TO_COMP_LO)?0xf:0);
	K2write(ALL_OMNI, R_TG_DBG_HI_CMPR, (mask & RT_TG_ERR_LOOP_DD_TO_COMP_HI)?0xf:0);
	if (  K2read(ALL_OMNI, R_TG_DBG_LO_CMPR ) != ((mask & RT_TG_ERR_LOOP_DD_TO_COMP_LO)?0xf:0) )
		printf("RT_ERROR > rt_set_err_loop_same: failed to write mask %d to vp %u LO cmp err %d\n",
				(mask & RT_TG_ERR_LOOP_DD_TO_COMP_LO)?0xf:0, vp, status=ERROR);
	if (  K2read(ALL_OMNI, R_TG_DBG_HI_CMPR ) != ((mask & RT_TG_ERR_LOOP_DD_TO_COMP_HI)?0xf:0) )
		printf("RT_ERROR > rt_set_err_loop_same: failed to write mask %d to vp %u HI cmp err %d\n",
				(mask & RT_TG_ERR_LOOP_DD_TO_COMP_HI)?0xf:0, vp, status=ERROR);
OMNI_FIX_READ_B4_WRITE
	return status ;

}
STATUS 
rt_tg_set_tg_out_mx(UINT omni_section, UINT mux, RtTgOutMxSrc *src)
{
  UINT i, j, mask;
  char valName[100];

  if (!rt_is_valid_omni(TRUE, omni_section, "rt_tg_set_tg_out_mx"))
	  return ERROR;

  if (!rt_is_valid_resource(TRUE, mux, "mux", RT_TG_OUT_MX_ALL, 
	         "rt_tg_set_tg_out_mx"))
	  return ERROR;
	
  if (rt_is_null_pointer((UINT *)src, "src", "rt_tg_set_tg_out_mx"))
	  return ERROR;
 	
  /* j represents the total number of tg out muxes specified in "mux". */
  j = 0;
  mask = 1;
  for (i=0; i<=3; i++) {
	  if (mux & (mask<<i)) { 
		  sprintf(valName, "src[%u]", j);
		  if (!rt_is_valid_value(src[j], RT_TG_OUT_MX_IN_DGM, valName, "rt_tg_set_tg_out_mx"))
			  return ERROR;
		  j++;
	  }
  }

  i = 0;
  if (mux & RT_TG_OUT_MX_A) {
	  K2write(omni_section, R_TG_OUT_MX_A, src[i]);
	  i++;
  }

  if (mux & RT_TG_OUT_MX_B) {
	  K2write(omni_section, R_TG_OUT_MX_B, src[i]);
	  i++;
  }

  if (mux & RT_TG_OUT_MX_C) {
	  K2write(omni_section, R_TG_OUT_MX_C, src[i]);
	  i++;
  }

  if (mux & RT_TG_OUT_MX_D) {
	  K2write(omni_section, R_TG_OUT_MX_D, src[i]);
	  i++;
  }

  return OK;
}
/*---------------------------------------------------------------------------*/
/*																			 */
/*																			 */
/*	LFSR (Linear Feedback Shift Register) tool & example (EG)				 */
/*																			 */
/*																			 */
/*---------------------------------------------------------------------------*/
static reg16 seed;

/*---------------------------------------------------------------------------*/
void rt_LFSR_init(reg16 _seed) 
{ 
	seed = _seed; 
	/* VERY IMPORTANT: this function uses current vp */
	K2write	(ALL_OMNI, R_TG_FP_LF_SHFT, _seed); // init LFSR 
}

/*---------------------------------------------------------------------------*/
reg16 rt_LFSR_calc_out() { return seed; }

/*---------------------------------------------------------------------------*/
reg16 rt_LFSR_shift(RT_BIT in)
{
    RT_BIT fb = (RT_BIT)((seed&0x400 ? 1 : 0) ^ (seed&0x1000 ? 1 : 0)
            ^ (seed&0x2000 ? 1 : 0) ^ (seed&0x8000 ? 1 : 0));
    seed <<=1; seed |= in ^ fb;
    return seed;
}

/*---------------------------------------------------------------------------*/
reg16 rt_LFSR_calc(UINT num, RT_BIT *stream)
{
UINT i;
	for (i=0; i<num; i++)	rt_LFSR_shift(stream[i]);
	return rt_LFSR_calc_out();
}

/*---------------------------------------------------------------------------*/

/*
Edit History:
08/19/02 EG	initial experimental (debug) version (PASS chan-gate-level-simulation)
08/26/02 EG moved from Caldiag960 to RT project
		 EG the cal_10_2p5() calibration was integrated in map_init() 
11/06/02 EG removed the old outdated comments; some other refinements
*/


#define READ_NUM	10
#define STABLE_NUM	7
#define INC_DLY		1	/* USE ONLY GATES (1 Gate_delay~=(100..164) ps) - DON'T CHANGE !!! */
#define TRY_NUM		(3000/(INC_DLY*100))	/* must be great than (2.5ns/(INC_DLY*100ps)) */


//SPR 142431
//Make set_dly real function and add omniNum arg
//Remove define for _read_FF and put register read in calling function.
static void set_dly(UINT dly, UINT omniNum = OMNI0)
{
#if E_VERNIER	/* 1 => real HW (Emil's behavioral model); 0 => Brian's behavioral model */
   UINT _dly = (dly < 32) ? ((dly/INC_DLY)<<5) : (((dly-31)/INC_DLY) << 15) | 0x3E0;
#else						/* Real Hardware */
   UINT _dly = (dly < 128) ? dly : ((dly-127) << 10) | 127;
#endif

   K2write(omniNum, R_TG_CLK10_2P5_CAL_VAL, _dly);
}

UINT cal10_delays[N_OMNI_CHNL+3];
static UINT delay10;

/*-----------------------------------------------------------------------*/
static int read_FF(UINT omniNum = OMNI0) 
{
UINT state, prev_state, read_cnt=0, stable_cnt = 0; 
	prev_state = K2read(omniNum, R_TG_CLK10_2P5_CAL_RDBK);
	read_cnt = 1;
	do {
		state = K2read(omniNum, R_TG_CLK10_2P5_CAL_RDBK);
		read_cnt++;
		if (state == prev_state)	stable_cnt++;
		else						{ prev_state = state; stable_cnt = 0; }	
	} while (stable_cnt <  STABLE_NUM && read_cnt <= READ_NUM);
	return (stable_cnt < STABLE_NUM) ? -1 : (int) state;
}

/*-----------------------------------------------------------------------*/
static int wait_lvl(UINT lvl, UINT omniNum = OMNI0)
{
int state;
UINT try_cnt = 0;
	while(1) { 
           set_dly(delay10, omniNum);
		state = read_FF(omniNum);
		try_cnt++;
		if (state != lvl && try_cnt <= TRY_NUM)	delay10 += INC_DLY;
		else									break;
	}
	return ( state == lvl && try_cnt <= TRY_NUM) ? 0 : -1;
}

/*-----------------------------------------------------------------------*/
static void rt_cal_10_2p5_disp_error(UINT stage, UINT ch)
{
	g_GateDelay[ch] = 0;
	printf("\nRT_ERROR > rt_cal_10_2p5() func in file %s:"
		"clk10_dly cal FAIL for ch# %u in stage %u",__FILE__, ch, stage);
}


/*-----------------------------------------------------------------------*/
void rt_cal_10_2p5()
{
	UINT ch, N, dly, chan, chans, first_rise=0, second_rise=0, cal_delay=0, vplist[N_OMNI_CHNL+2+1];
	UINT first_fall ;
	T_CLK10_CLK2P5 * clk10_clk2p5;
//      gls 10/2/03
//	if ( CfgGetSysInfo(CFG_OMNICOUNT) != 1 )	return;
	for (ch=0; ch<N_OMNI_CHNL; ch++)
	{
           cal10_delays[ch] = 0;
           vplist[ch+1]=ch;
        }
	vplist[N_OMNI_CHNL + 1] = RT_VP_UTIL_0; cal10_delays[N_OMNI_CHNL + 1] = 0;
	vplist[N_OMNI_CHNL + 2] = RT_VP_UTIL_1; cal10_delays[N_OMNI_CHNL + 2] = 0;
	vplist[0] = N_OMNI_CHNL + 2;
	rt_vp_set_vp(RT_VP_SYS_CH);	
	chans = vplist[0];
//	if ( ! g_tester_mapped ) chans=1;

        //SPR 142431
        //Add OMNI loop to run cal on both OMNIs
        for (UINT omniCnt = 0;  omniCnt < 2; omniCnt++)
        {
           UINT omniNum = (omniCnt == 0) ? OMNI0 : OMNI1;

           for ( ch = 0 ; ch < chans ; ch++ )
           {
              chan = vplist[ch+1];
              if (omniCnt == 0)
                 rt_vp_set_vp(chan);
              else
              {
                 if (ch > 47)
                    continue;  //Skip upper omni utility channels
                 rt_vp_set_vp(48+chan);
              }

              set_dly(0, omniNum);
              delay10 = 0;

              if (chan == RT_VP_UTIL_0 || chan == RT_VP_UTIL_1)
              {
                 //Set pointer to utility channel
                 chan -= RT_VP_UTIL_0;
                 clk10_clk2p5 = &F_CLK10_CLK2P5_Util[chan];
              }
              else
              {
                 //Set pointer to tester channel
                 clk10_clk2p5 = &F_CLK10_CLK2P5_Chan[chan];
              }

              //Set value to default
              *clk10_clk2p5 = F_CLK10_CLK2P5_Default;

              //Run calibration
              if (wait_lvl(0, omniNum) != 0)
              {
                 rt_cal_10_2p5_disp_error(1, ch);
                 continue;
              }
              if (wait_lvl(1, omniNum) == 0)
                 first_rise = delay10;
              else
              {
                 rt_cal_10_2p5_disp_error(2, ch);
                 continue;
              }

              if (wait_lvl(0, omniNum) != 0)
              {
                 rt_cal_10_2p5_disp_error(3, ch);
                 continue;
              }

              first_fall = delay10 ;
              if (wait_lvl(1, omniNum) == 0)
                 second_rise = delay10;
              else
              {
                 rt_cal_10_2p5_disp_error(4, ch);
                 continue;
              }

              //Calculate delay
              cal_delay = first_rise + (( UINT )((second_rise-first_rise)/2.5 + INC_DLY/2.0) / INC_DLY) * INC_DLY ;
              cal10_delays[ch] = cal_delay;

              //Update hardware
              set_dly(cal_delay, omniNum);

              dly = (cal_delay < 32) ? ((cal_delay/INC_DLY)<<5) : (((cal_delay-31)/INC_DLY) << 15) | 0x3E0;

              //Update global GateDelay structure.  This is only consumed
              //by rt_cal_10_2p5_disp_error and rt_init_cvrn_ram_VSSver111
              g_GateDelay[ch] = N = second_rise-first_rise;

              //Update data stucture.
              //NOTE: This does not appear to be used any more in that the 
              //functions that access it for writing to the HW are currently
              //commented out
              clk10_clk2p5->cal_value = dly;
              clk10_clk2p5->num_gates_2p5ns = N;
              clk10_clk2p5->num_gates_posPW = first_fall-first_rise;
              clk10_clk2p5->valid = TRUE;

#ifdef DEBUG_CLK10
		printf("\n ch = %2d \"clk10_2p5 Vernier Value\" = %#4X (%d [Gates])", chan, dly, cal_delay);
		printf("\t\t1 Gate delay = (%3d..%3d) ps\n", 2500/(N+2), 2500/(N-0));
		printf("\nCH%d clk2p5 positive/negative pulse width [gates] = <%d/%d>\n", chan, first_fall-first_rise, second_rise-first_fall);		
#endif
           }  //channel loop 
	}  //OMNI loop

	if ( 0/* ! g_tester_mapped */ ) {	/* 0 -> do nothing; 1 -> distribute the ch0 value to all channnels */ 
/**/	chans = vplist[0];
/**/	for ( ch = 0 ; ch < chans ; ch++ ){
/**/		cal10_delays[ch] = cal_delay;
/**/		g_GateDelay[ch] = N;
/**/		if ( ch < n_chnl ) {
				rt_vp_set_vp(vplist[ch+1]);
				set_dly(cal_delay);
			}
/**/	}
/**/	printf("\n For all %d channels was applied \"clk10_2p5 Vernier Value\" = %#4X (%d [Gates])",
/**/		chans, dly, cal_delay);
	}
OMNI_FIX_READ_B4_WRITE
}

/*-----------------------------------------------------------------------*/
void rt_init_CALRAM_TDR_structures(void)	/* this function init CALRAM & TDR Flash structures */
{
int ch, sl,fmt;
//RtTgEdge T;
unsigned int T;
	for (ch=0; ch<N_OMNI_CHNL; ch++) {
		F_RiseTimeRef[ch].val = 0;
		F_RiseTimeRef[ch].valid = FALSE;
		for (sl=0; sl<N_SLICES_x18; sl++) {
			F_Paths[sl][ch].val = 0;
			F_Paths[sl][ch].valid = TRUE;
			g_muxMode[sl][ch] = MUX_MODE_OFF;
			for (T=T1; T<=T4; ((T))++ ) {
				for (fmt=0; fmt<4; fmt++) { /* init DRV base formats */
					F_CAL_RAM_MUX_OFF[sl][ch][T][fmt].val	= DEF_VAL_DRV_CAL_RAM;
					F_CAL_RAM_MUX_OFF[sl][ch][T][fmt].valid = TRUE;
					F_CAL_RAM_MUX_ON [sl][ch][T][fmt].val	= DEF_VAL_DRV_CAL_RAM;
					F_CAL_RAM_MUX_ON [sl][ch][T][fmt].valid	= TRUE;
				}
				for (fmt=4; fmt<7; fmt++) { /* init CMP base formats */
					F_CAL_RAM_MUX_OFF[sl][ch][T][fmt].val	= DEF_VAL_CMP_CAL_RAM;
					F_CAL_RAM_MUX_OFF[sl][ch][T][fmt].valid = TRUE;
					F_CAL_RAM_MUX_ON [sl][ch][T][fmt].val	= DEF_VAL_CMP_CAL_RAM;
					F_CAL_RAM_MUX_ON [sl][ch][T][fmt].valid = TRUE;
				}
			}
		}
	}
}


#define __TEST__	1

/*---------------------------------------------------------------------------*/
/*
	Author: Emil Goranov
	Content: K2 Utiliy ROUTINES to MANIPULATE CAL_RAM resource

	EDIT HISTORY:
	07/09/02 EG	Started (add void fillAllFmt(RtTgMuxMode muxMode); )
	07/12/02 EG	Add shift_cal routines
	08/28/02 EG Extend test_routines and debug shift_cal

	ROUTINES to MANIPULATE CAL_RAM resource
	=======================================

	These routines are intended to be used in:
	1) S2S calibration
	2) DIB cal
	3) Shift Cal
	4) User Point Cal
	
	There are only a few (7) main formats (DL, DH, DZ, DVHH, EL, EH, OW)
	All other formats are just simple copy of one of these formats.
	The only exceptions are EM = EV = (EL + EH) / 2.
	The strategy for manupulating of all 64 formats is to do the actions
	only over the main formats and then to distribute them to the rest of (all
	dependent) formats. This is much more effective, than to do the actions
	over all 64 formats.
	There are two routines, which fill out all dependent formats from main ones.
		void _fillAllFmt(TVplist vplist, RtTgMuxMode muxMode);
		void fillAllFmt(RtTgMuxMode muxMode);
	There are also routines which operate only over the main formats and do
	five different actions: 
		ADD		-	add  a value(s) to the specified items resources
		SUB		-	subtract a value(s) to the specified items resources
		SET		-	set a value(s) to the specified items resources
		MIN		-	find maximum value in the specified items resources
		MAX		-	find maximum value in the specified items resources
	They are:
		UINT rt_shift_cal_ex (RtTgMuxMode muxMode, TVplist vplist, TEdge edge, 
								TRes res, UINT valist[], TAct act)
		UINT rt_shift_cal (RtTgMuxMode muxMode, TVplist vplist, TEdge edge, 
								TRes res, UINT val, TAct act)

	DEBUG VARIABLES:			use for...				default(=0)			
	==================================================================
	cd_debug_flags.int1	-	number of channels		cd_vplist[0]
	cd_debug_flags.int2	-	force FAST EXECUTION	FULL COVERAGE

void rt_fillAllFmt_ex(TVplist vplist);
void rt_fillAllFmt(void);
*/

static RtTgFmt TG_FMT_IN [TG_FMT_IN_SIZE] = {
	RT_FMT_DL,		RT_FMT_DH,		RT_FMT_DZ,			RT_FMT_DZ, 
	RT_FMT_EL,		RT_FMT_EH,		RT_FMT_OW }; 


/* defined in file rt_tg.h*/
//#undef  F_CAL_RAM(sl,ch,T,fmt)
#undef  F_CAL_RAM
#define F_CAL_RAM(sl,ch,T,fmt)	((p_F_CAL_RAM[ g_muxMode[sl][ch] ])[(sl)*N_OMNI_CHNL*4*TG_FMT_IN_SIZE+(ch)*4*TG_FMT_IN_SIZE+(T)*TG_FMT_IN_SIZE+(fmt)].val)
/**/
#define TG_FMT_OUT_SIZE	64
static RtTgFmt TG_FMT_OUT [TG_FMT_OUT_SIZE] = { 
	RT_FMT_DL,		RT_FMT_DH,		RT_FMT_DADDR_M,		RT_FMT_DADDR_N,		RT_FMT_DDG_M,
	RT_FMT_DDG_N,	RT_FMT_DDG_O,	RT_FMT_DDG_P,		RT_FMT_DLV_M,		RT_FMT_DLV_N,
	RT_FMT_DLV_O,  	RT_FMT_DSRC1,		RT_FMT_DSRC2,		RT_FMT_DZ,
	RT_FMT_DDF,   	RT_FMT_DLV_N_PRE_Z,  RT_FMT_DADDR_M_,	RT_FMT_DLV_N__PRE_Z,	RT_FMT_DADDR_N_, RT_FMT_DDG_M_,
	RT_FMT_DDG_N_,	RT_FMT_DDG_O_,	RT_FMT_DDG_P_,		RT_FMT_DLV_M_,		RT_FMT_DLV_N_,
	RT_FMT_DLV_O_,	RT_FMT_DLV_P_,	RT_FMT_DSRC1_,		RT_FMT_DSRC2_,		RT_FMT_LVM_HIZ,
	/* Compare Formats */
	RT_FMT_EL,		RT_FMT_EH ,		RT_FMT_EADDR_M,		RT_FMT_EADDR_N,		RT_FMT_EDG_M,
	RT_FMT_EDG_N,	RT_FMT_EDG_O,	RT_FMT_EDG_P,		RT_FMT_ELV_M,		RT_FMT_ELV_N,
	RT_FMT_ELV_O,	RT_FMT_ELV_P,	RT_FMT_ESRC1,		RT_FMT_ESRC2,		RT_FMT_OW ,
	RT_FMT_DC,		RT_FMT_EM,		RT_FMT_EADDR_M_,	RT_FMT_EADDR_N_,	RT_FMT_EDG_M_,
	RT_FMT_EDG_N_,	RT_FMT_EDG_O_,	RT_FMT_EDG_P_,		RT_FMT_ELV_M_,		RT_FMT_ELV_N_,
	RT_FMT_ELV_O_,	RT_FMT_ELV_P_,	RT_FMT_ESRC1_,		RT_FMT_ESRC2_,		RT_FMT_ELVN_MLO,	
	RT_FMT_EDMDUT,  RT_FMT_MASK_M,	RT_FMT_MASK_N,		RT_FMT_EV };
	/* RT_FMT_ED_LC,	RT_FMT_ED_HC, */	
static int tr_fmt_el, tr_fmt_eh, tr_fmt_dl, tr_fmt_dh, tr_fmt_dz, tr_fmt_ow; 
static UINT CAL_RAM_IMG[128/*2data_bit*64fmt*/]; /* buffer for one temp ch - Kburstwrite()*/



/*
K2 SHIFT_CAL routines - EG 07/12/02
==================
Synopsys:	Perform five different actions over CAL_RAM & CAL resources
		1) SET_VALUE	- used for clear & set default values
		2) SHIFT_UP		- shift cal values up (add) 
		3) SHIFT_DOWN	- shift cal values down (subtract)
		4) GET_MIN		- get minimum value (need before SHIFT_DOWN)
		5) GET_MAX		- get maximum value (need before SHIFT_UP)
Usage:		"Customers" for these routines are:
		1) "Load Board Correction" - compensate for different ch paths
		2) "TDR Corrections" - compensate for extra interface delays
		3) "Shift Cal" - optimization for tester highest possible frequence
Interface:	The interface is optimized for above mention "customers", i.e.
			the actions are performed on channel base (separate value per channel)
			over selectable resource (for example: for CAL RAM - from single 
			"format", through "driver" or "comparator" side up to entire resourse).
Notes:	1) "vplist" parameter is not intended to support virtual pin groups like
			RT_VP_ALL_CH, etc. so please provide correct vplist (one chanel per item)
		2) "valist" parameter send or receive data to/from resource, and it is 
			allowed to be NULL for ACT_MIN and ACT_MAX actions, in order to prevent 
			reading of calibration values when no need from them (for example: 
			"just get min value").
		3)	when "valist" is used to read data from resource, it stores data only 
			for last simple (single) format in resource group, so correct way of
			using it is to call this feature with single format (this is an extra feature
			which is not need for any existing "customer" routine)
 (NOT TESTED! - will be used after 02/15/03)

UINT rt_shift_cal_ex	(TVplist vplist, TEdge edge, TRes res, UINT valist[], TAct act);
UINT rt_shift_cal		(TVplist vplist, TEdge edge, TRes res, UINT val,	  TAct act);
*/

static CalTlsbTime * pp_F_CAL_RAM_shift_cal;

#define F_CAL_RAM_SHIFT_CAL(sl,ch,T,fmt)	(pp_F_CAL_RAM_shift_cal[(sl)*N_OMNI_CHNL*4*TG_FMT_IN_SIZE+(ch)*4*TG_FMT_IN_SIZE+(T)*TG_FMT_IN_SIZE+(fmt)].val)
#define F_CAL_RAM_SHIFT_CAL_valid(sl,ch,T,fmt)	(pp_F_CAL_RAM_shift_cal[(sl)*N_OMNI_CHNL*4*TG_FMT_IN_SIZE+(ch)*4*TG_FMT_IN_SIZE+(T)*TG_FMT_IN_SIZE+(fmt)].valid)
/*---------------------------------------------------------------------------*/
/*
		BEST FIT ALGORITHM for K2 vernier - EG 04/03/02
	Simulated results: 
	inputs:	nano_tap = 90..110 ps, pico_tap[n] = (2^n)*(7..9) ps
	max absolute output	errors are less than 5 ps
	Parameters:
	inputs:	nano_v[]	- 32 nano tap delays [fs] (ex: {100000, 100000...})  
			pico_v[]	- 5  pico tap delays [fs] (ex: {8000, 16000, 32000...})
	ouput:	cvrn[]		- 128 values to be loaded in vernier RAM
*/
void rt_BestFit3(int nano_v[], int pico_v[], UINT cvrn[])
{
int i, j, vv, dva, xx, nano, n, x, jj=0, exp, min_dva, pico; 
static int pico_dly[32], nano_dly[32], v[1024];
    for (pico=0; pico<32; pico++) {
        pico_dly[pico] = 0;
        for (i=0; i < 5; i++) {
            if (pico & (1<<i))    pico_dly[pico] += pico_v[i];
        }
    }
   nano_dly[0] = 0;
    for (nano=1; nano<32; nano++) {
        nano_dly[nano] = nano_dly[nano-1] + nano_v[nano-1];
    }
    for (nano=0; nano<32; nano++) {
        for (pico=0; pico<32; pico++) {
/**/            int idx = ((nano<<5)& 0x3E0) | pico;    
            v[idx] = nano_dly[nano] + pico_dly[pico];
/**/            if (pico & (1<<4))               v[idx] = 0;
        }
    }
    cvrn[0] = 0;
    for (n=1, xx=1; n<128; n++) {
        exp = (int) (n*19531.25+0.5);
        x = xx;
        for (j=x+127, min_dva=1000000; j>=x; j--) {
            vv = v[j];
            dva = abs(exp - vv);
            if (min_dva > dva)
                { min_dva = dva; jj = j; }
            if (vv > exp)
                xx = j;
        }
        cvrn[n] = jj;
    }
}

/*---------------------------------------------------------------------------*/
/* (note: random() is defined in stdlib.h only for C++) - this simul. code *//*
void tesBestFit3()
{
int r, p, nano_v[32], pico_v[5], cvrn[128];
    for (r=0; r<32; r++) {
        nano_v[r] = 90 + random(21);
    }
    for (p=0; p<5; p++) {
        pico_v[p] = (1<<p)*(7 + random(3));
    }
    rt_BestFit3(nano_v, pico_v, cvrn);
	for (r=0; r<128; r++) {
		printf("\nstep=%3d  nano=%2d  pico=%2d", r, (cvrn[r]>>5)&0x1F, cvrn[r]&0x1F);
	}
OMNI_FIX_READ_B4_WRITE*/
/*---------------------------------------------------------------------------*/

