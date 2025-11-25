#ifndef RT_TG_H
#define RT_TG_H

/*
	Author: Ovi Chitayat
	Content: OMNI channel slice run-time library public interface
	Doc: $Kalos2/doc/rt_tg.h

08/30/02 EG Add defs/prototypes for my "ROUTINES to MANIPULATE CAL_RAM resource"
08/30/02 EG Add defs/prototypes for my "SHIFT_CAL routines"
09/13/02 EG Add (moved from Caldiag project) rt_ld_tset() & rt_ld_fset()
03/23/04 HC Add rt_tg_mask_expect_fmts(), rt_tg_unmask_expect_fmts() and 
            rt_tg_expect_fmts_mask_or_unmask() for signal-wise disable/enable 
            comparator
*/

#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rt_common.h"
#include "ktypes_64.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* interface to OMNI channel slice functionalities */

//##ModelId=3FCF75B30006
#define RT_FMT_NAME_LEN 8
#define RT_FMT_DESC_LEN 64
#define RT_FMT_TBL_SIZE 128
#define RT_FMT_TYPE_UNKNOWN 255
 
/*
 Determine how many array elements are needed to hold n items
*/
#define N_UINTELEM(n) (((n)+(sizeof(UINT)*8)-1) / (sizeof(UINT)*8))
 

#if 0 // lisa  5/14/2004  Moved into rt_common.h

/* Init value for R_TG_FMT_FAIL_MOD, sets it to accomodate seperate
   LC/HC response instead of regular ignore-fail or expect-valid
   this register is per edge, so some channels, some edges may still
   be used to do expect valid but this will not be the default.
*/
#define RT_TG_INIT_IGN_FAIL_MOD_SEP_LC_HC 0x55
#define RT_TG_INIT_IGN_FAIL_MOD_EXP_VLD	0xaa
#define RT_TG_INIT_IGN_FAIL_MOD_NORMAL 0x0

 
/* maximum value to program as timing value to an edge
the timing value register is 22bit =  0x3fffff
take away 0x1ff for period residue
take away 0xfff for maximum cal value 
take away 0xff  for maximum value for TG Offset register
anything greater than this is at risk of misprogramming. 
*/
#define RT_TG_MAX_TIM  0x3FED02
	

#define RT_TG_MIN_PERIOD		0x200 /*10ns*/
#define RT_TG_MAX_PERIOD		0xFFFFFF
#define RT_TG_MIN_KPERIOD		10000 /*10ns*/
#define RT_TG_MAX_KPERIOD		327679000 /*can go a wee bit over that...*/
#define RT_MAX_ESET				64
#define RT_MAX_FSET				256
#define RT_MAX_TSET				256
#define RT_TG_DEFAULT_PERIOD	0x400

#endif  //lisa 5/14/2004

#define RtTgGetTsetReg(T) ((T==T1)?R_TG_TS_RAM_A:(T==T2)?R_TG_TS_RAM_B:((T==T3)?R_TG_TS_RAM_C:((T==T4)?R_TG_TS_RAM_D:R_SYS_DUMMY)))
#define RtTgGetFsetReg(T) ((T==T1)?R_TG_FS_RAM_A:(T==T2)?R_TG_FS_RAM_B:((T==T3)?R_TG_FS_RAM_C:((T==T4)?R_TG_FS_RAM_D:R_SYS_DUMMY)))
#define RtTgGetE2ERegDrv(T) ((T==T1)?R_TG_A_DRV_CAL:(T==T2)?R_TG_B_DRV_CAL:((T==T3)?R_TG_C_DRV_CAL:((T==T4)?R_TG_D_DRV_CAL:R_SYS_DUMMY)))
#define RtTgGetE2ERegExp(T) ((T==T1)?R_TG_A_EXP_CAL:(T==T2)?R_TG_B_EXP_CAL:((T==T3)?R_TG_C_EXP_CAL:((T==T4)?R_TG_D_EXP_CAL:R_SYS_DUMMY)))
#define RtTgGetE2EReg(DRV,T) ((DRV==DRVSIDE)?RtTgGetE2ERegDrv(T):RtTgGetE2ERegExp(T))
#define RtTgGetCvrnDrvReg(T) ((T==T1)?R_TG_A_DRV_VRN_CAL_RAM:(T==T2)?R_TG_B_DRV_VRN_CAL_RAM:((T==T3)?R_TG_C_DRV_VRN_CAL_RAM:((T==T4)?R_TG_D_DRV_VRN_CAL_RAM:R_SYS_DUMMY)))
#define RtTgGetCvrnExpReg(T) ((T==T1)?R_TG_A_EXP_VRN_CAL_RAM:(T==T2)?R_TG_B_EXP_VRN_CAL_RAM:((T==T3)?R_TG_C_EXP_VRN_CAL_RAM:((T==T4)?R_TG_D_EXP_VRN_CAL_RAM:R_SYS_DUMMY)))
#define RtTgGetCvrnReg(DRV,T) ((DRV==DRVSIDE)?RtTgGetCvrnDrvReg(T):RtTgGetCvrnExpReg(T))


/*
typedef enum { RT_TG_ENABLE, RT_TG_DISABLE } RtTgEnaDis ;
typedef enum { RT_TG_SS0, RT_TG_SS1, RT_TG_BOTH_SS, RT_TG_BOTH_SS_SAME } RtTgSsBit ;
typedef enum { RT_TG_CNT_A, RT_TG_CNT_B, RT_TG_CNT_BOTH} RtTgFcounter ;
typedef enum { 
	RT_TG_FLEX_AND = 0x8,
	RT_TG_FLEX_OR  = 0xe,
	RT_TG_FLEX_NAND= 0x7,
	RT_TG_FLEX_NOR = 0x1,
	RT_TG_FLEX_XOR = 0x6,
	RT_TG_FLEX_NXOR= 0x9,
	RT_TG_FLEX_DDF= 0xd
} RtTgFlexGateMask ;
*/			   

/*
 * Source Select
 * -------------
 * RtTgSs -- for source select sources to TG
 */
/*
typedef enum {
	RT_TG_SS_LO= 0,
	RT_TG_SS_HI,
	RT_TG_SS_ADDRM,
	RT_TG_SS_ADDRN,
	RT_TG_SS_DATAM,
	RT_TG_SS_DATAN,
	RT_TG_SS_DATAO,
	RT_TG_SS_DATAP,
	RT_TG_SS_LVMM,
	RT_TG_SS_LVMN,
	RT_TG_SS_LVMO,
	RT_TG_SS_LVMP,
	RT_TG_SS_DDR,
	RT_TG_SS_FR
} RtTgSs;
*/

/* KII Edges */
//typedef enum { T1=0, T2, T3, T4 } RtTgEdge ;
//#define RT_TG_EXP_BIT 0x80
//#define RT_TG_FMT_LGC_MASK 0x7f
/*
typedef enum {
	// Drive Formats 
	RT_FMT_DL=0,
	RT_FMT_DH,
	RT_FMT_DADDR_M,
	RT_FMT_DADDR_N,
	RT_FMT_DDG_M,

	RT_FMT_DDG_N, // 5 
	RT_FMT_DDG_O,
	RT_FMT_DDG_P,
	RT_FMT_DLV_M,
	RT_FMT_DLV_N,

	RT_FMT_DLV_O, // 10 
	RT_FMT_DLV_P,
	RT_FMT_DSRC1,
	RT_FMT_DSRC2,
	RT_FMT_DZ,

	RT_FMT_DDF,		// 15 
	RT_FMT_DVHH,
	RT_FMT_DADDR_M_,
	RT_FMT_DADDR_N_,
	RT_FMT_DDG_M_,

	RT_FMT_DDG_N_,	// 20 
	RT_FMT_DDG_O_,
	RT_FMT_DDG_P_,
	RT_FMT_DLV_M_,
	RT_FMT_DLV_N_,

	RT_FMT_DLV_O_,	// 25 
	RT_FMT_DLV_P_,
	RT_FMT_DSRC1_,
	RT_FMT_DSRC2_,
	RT_FMT_LVM_HIZ,

	// Compare Formats 
	RT_FMT_EL	= ( RT_FMT_LVM_HIZ + 1 ) | RT_TG_EXP_BIT, // 30 
	RT_FMT_EH ,
	RT_FMT_EADDR_M,
	RT_FMT_EADDR_N,
	RT_FMT_EDG_M,

	RT_FMT_EDG_N,	// 35 
	RT_FMT_EDG_O,
	RT_FMT_EDG_P,
	RT_FMT_ELV_M,
	RT_FMT_ELV_N,

	RT_FMT_ELV_O,	// 40 
	RT_FMT_ELV_P,
	RT_FMT_ESRC1,
	RT_FMT_ESRC2,	
	RT_FMT_OW ,

	RT_FMT_DC,		// 45 
	RT_FMT_EM,
	RT_FMT_EADDR_M_,
	RT_FMT_EADDR_N_,
	RT_FMT_EDG_M_,

	RT_FMT_EDG_N_,	// 50 
	RT_FMT_EDG_O_,
	RT_FMT_EDG_P_,
	RT_FMT_ELV_M_,
	RT_FMT_ELV_N_,

	RT_FMT_ELV_O_,	//  55 
	RT_FMT_ELV_P_,
	RT_FMT_ESRC1_,
	RT_FMT_ESRC2_,
	RT_FMT_ELVN_MLO,	
	
	RT_FMT_EDMDUT,  // 60 Multi DUT, 
//	RT_FMT_ED_LC,
//	RT_FMT_ED_HC,
	
	RT_FMT_MASK_M,
	RT_FMT_MASK_N,
	RT_FMT_EV,
	
	// insert new formats above this comment 
	RT_FMT_E_SPR,
	
	RT_FMT_E_SPR_END = 64|RT_TG_EXP_BIT
} RtTgFmt;
*/

/*
#define RT_FMT_DIS_EDGE	(64 | RT_FMT_DC)
#define RT_FMT_DCNT	RT_FMT_DIS_EDGE // this does edge disable which has the net effect of dcnt 
#define RT_FMT_DMDUT RT_FMT_DSRC1 
#define N_DRV_FMTS	(RT_FMT_EL&0x3F)
*/

/*
typedef enum {
	RT_TG_ERR_LOOP_DD_TO_COMP_LO = 0x1,
	RT_TG_ERR_LOOP_DD_TO_COMP_HI = 0x2
} RtTgErrLoop ;

// arg to function 'rt_set_ev_hc_lc_mode' that controls wheather 
//an expect edge does expect valid, independent compares for LC and 
//HC or normal expect. see bitchart TG_FMT_FAIL_MOD 
typedef enum { NORM_FAIL_MOD=0, LC_HC_FAIL_MOD=0x1, EV_FAIL_MOD=0x2 } RtTgFailMod ;
 

typedef enum {
	RT_SS_LO,
	RT_SS_HI,
	RT_SS_ADM,
	RT_SS_ADN,
	RT_SS_DGM,
	RT_SS_DGN,
	RT_SS_DGO,
	RT_SS_DGP,
	RT_SS_LVM,
	RT_SS_LVN,
	RT_SS_LVO,
	RT_SS_LVP,
	RT_SS_DEAD,
	RT_SS_FAIL,
	RT_SS_SPR1,
	RT_SS_SPR2
} rt_ss ;

typedef struct  {
	UINT period;
	UINT t1;
	UINT t2;
	UINT t3;
	UINT t4;
	RtTgFmt f1;
	RtTgFmt f2;
	RtTgFmt f3;
	RtTgFmt f4; 
}RtTimFmt;

typedef enum { 
	RtTgEnRstDd=0x1, 
	RtTgEnRstDHiz=0x2,
	RtTgEnRstMisc=0x4,
	RtTgEnRstEHiz=0x8,
	RtTgEnRstWinEn=0x10
} FmtrRstFlags;

typedef enum {RT_TG_FRC_DD_LO=0, RT_TG_FRC_DD_HI=1} RtTgFrcDD;
typedef enum {RT_TG_FRC_HIZ_LO=0, RT_TG_FRC_HIZ_HI=1} RtTgFrcHIZ;

enum RtTgOutMxSel{
	RT_TG_OUT_MX_A = 1<<0,
 	RT_TG_OUT_MX_B = 1<<1,
	RT_TG_OUT_MX_C = 1<<2,
	RT_TG_OUT_MX_D = 1<<3,
 	RT_TG_OUT_MX_ALL = 0xf
};


typedef enum {
    RT_TG_OUT_MX_IN_ZERO = 0,
    RT_TG_OUT_MX_IN_OR = 1,
    RT_TG_OUT_MX_IN_A = 2,
    RT_TG_OUT_MX_IN_B = 3,
    RT_TG_OUT_MX_IN_C = 4,
    RT_TG_OUT_MX_IN_D = 5,
    RT_TG_OUT_MX_IN_MAT = 6,
    RT_TG_OUT_MX_IN_DGM = 7
} RtTgOutMxSrc;


typedef enum { ExpType, DrvType, DCType, DZType, EDisType } RtEdgeModeType;

*/

extern const BYTE RT_FMT_DADDR_M_BYTE ;
extern const BYTE RT_FMT_DADDR_M_BYTE_;
extern const BYTE RT_FMT_DADDR_N_BYTE ;
extern const BYTE RT_FMT_DADDR_N_BYTE_;
extern const BYTE RT_FMT_DC_BYTE ;
extern const BYTE RT_FMT_DDF_BYTE ;
extern const BYTE RT_FMT_LVM_HIZ_BYTE;
extern const BYTE RT_FMT_DDG_M_BYTE ;
extern const BYTE RT_FMT_DDG_M_BYTE_;
extern const BYTE RT_FMT_DDG_N_BYTE ;
extern const BYTE RT_FMT_DDG_N_BYTE_;
extern const BYTE RT_FMT_DDG_O_BYTE ;
extern const BYTE RT_FMT_DDG_O_BYTE_;
extern const BYTE RT_FMT_DDG_P_BYTE ;
extern const BYTE RT_FMT_DDG_P_BYTE_;
extern const BYTE RT_FMT_DH_BYTE ;
extern const BYTE RT_FMT_DLV_M_BYTE ;
extern const BYTE RT_FMT_DLV_M_BYTE_;
extern const BYTE RT_FMT_DLV_N_BYTE ;
extern const BYTE RT_FMT_DLV_N_BYTE_;
extern const BYTE RT_FMT_DLV_O_BYTE ;
extern const BYTE RT_FMT_DLV_O_BYTE_;
extern const BYTE RT_FMT_DLV_P_BYTE ;
extern const BYTE RT_FMT_DLV_P_BYTE_;
extern const BYTE RT_FMT_DSRC1_BYTE ;
extern const BYTE RT_FMT_DSRC1_BYTE_;
extern const BYTE RT_FMT_DSRC2_BYTE ;
extern const BYTE RT_FMT_DSRC2_BYTE_;
extern const BYTE RT_FMT_DVHH_BYTE ;
extern const BYTE RT_FMT_DZ_BYTE ;
extern const BYTE RT_FMT_EADDR_M_BYTE ;
extern const BYTE RT_FMT_EADDR_M_BYTE_;
extern const BYTE RT_FMT_EADDR_N_BYTE ;
extern const BYTE RT_FMT_EADDR_N_BYTE_;
extern const BYTE RT_FMT_EDG_M_BYTE ;
extern const BYTE RT_FMT_EDG_M_BYTE_;
extern const BYTE RT_FMT_EDG_N_BYTE ;
extern const BYTE RT_FMT_EDG_N_BYTE_;
extern const BYTE RT_FMT_EDG_O_BYTE ;
extern const BYTE RT_FMT_EDG_O_BYTE_;
extern const BYTE RT_FMT_EDG_P_BYTE ;
extern const BYTE RT_FMT_EDG_P_BYTE_;
extern const BYTE RT_FMT_ELVN_MLO_BYTE ;
extern const BYTE RT_FMT_EDMDUT_BYTE ;
/*
extern const BYTE RT_FMT_ED_HC_BYTE ;
extern const BYTE RT_FMT_ED_LC_BYTE ;
*/
extern const BYTE RT_FMT_MASK_M_BYTE ;
extern const BYTE RT_FMT_MASK_N_BYTE ;
extern const BYTE RT_FMT_EH_BYTE ;
extern const BYTE RT_FMT_EL_BYTE ;
extern const BYTE RT_FMT_ELV_M_BYTE ;
extern const BYTE RT_FMT_ELV_M_BYTE_;
extern const BYTE RT_FMT_ELV_N_BYTE ;
extern const BYTE RT_FMT_ELV_N_BYTE_;
extern const BYTE RT_FMT_ELV_O_BYTE ;
extern const BYTE RT_FMT_ELV_O_BYTE_;
extern const BYTE RT_FMT_ELV_P_BYTE ;
extern const BYTE RT_FMT_ELV_P_BYTE_;
extern const BYTE RT_FMT_EM_BYTE ;
extern const BYTE RT_FMT_ESRC1_BYTE ;
extern const BYTE RT_FMT_ESRC1_BYTE_;
extern const BYTE RT_FMT_ESRC2_BYTE ;
extern const BYTE RT_FMT_ESRC2_BYTE_;
extern const BYTE RT_FMT_EV_BYTE ;
extern const BYTE RT_FMT_OW_BYTE ;
extern const BYTE RT_FMT_DL_BYTE ;

extern STATUS rt_tg_init();
extern void rt_init_cvrn_ram();
extern void rt_init_drv_exp_cal();
extern void rt_init_cal_ram();
extern void rt_tg_init_ss();
extern STATUS rt_tg_set_pe_driver_state(UINT* vplist, RtTgFrcDD* dd_list, RtTgFrcHIZ* hiz_list);
extern STATUS rt_tg_set_t1(UINT *vplist, UINT tset_addr, UINT* timVal);
extern STATUS rt_tg_get_t1(UINT *vplist, UINT tset_addr, UINT* timVal);
extern STATUS rt_tg_set_t2(UINT *vplist, UINT tset_addr, UINT* timVal);
extern STATUS rt_tg_get_t2(UINT *vplist, UINT tset_addr, UINT* timVal);
extern STATUS rt_tg_set_t3(UINT *vplist, UINT tset_addr, UINT* timVal);
extern STATUS rt_tg_get_t3(UINT *vplist, UINT tset_addr, UINT* timVal);
extern STATUS rt_tg_set_t4(UINT *vplist, UINT tset_addr, UINT* timVal);
extern STATUS rt_tg_get_t4(UINT *vplist, UINT tset_addr, UINT* timVal);
extern STATUS rt_tg_set_chan_ena_dis_edge(UINT* vplist, RtTgEnaDis* enaDisFlag);
extern STATUS rt_tg_set_f1(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_get_f1(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_set_f2(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_get_f2(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_set_f3(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_get_f3(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_set_f4(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_get_f4(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_set_period(UINT section, UINT per_mem_addr, UINT period);
extern STATUS rt_tg_get_period(UINT section, UINT per_mem_addr, UINT *period);
extern STATUS rt_tg_get_a_fcnt(UINT *vplist, UINT *FailCountList);
extern STATUS rt_tg_get_fcnt(RtTgFcounter counter, UINT *vplist, UINT *FailCountListA, UINT *FailCountListB);
extern STATUS rt_set_err_loop(UINT* vplist, RtTgErrLoop* mask);
extern STATUS rt_set_err_loop_same(UINT vp, RtTgErrLoop mask);
extern STATUS rt_tg_set_tg_out_mx(UINT section, UINT mux, RtTgOutMxSrc *src);



/*---------------------------------------------------------------------------*/
/* EG: K2 Utiliy ROUTINES to MANIPULATE CAL_RAM resource */

/*
typedef UINT * TVplist;

typedef enum { DRV_SIDE=0, EXP_SIDE=1} TDrvExp;

typedef enum {MUX_MODE_OFF, MUX_MODE_ON} RtTgMuxMode;
*/

#define N_SLICES_x16	16
#define N_SLICES_x18	18
#define TG_FMT_IN_SIZE	7
#define F_CAL_RAM(sl,ch,T,fmt)	(p_F_CAL_RAM[ g_muxMode[sl][ch] ])[(sl)*N_OMNI_CHNL*4*TG_FMT_IN_SIZE+(ch)*4*TG_FMT_IN_SIZE+(T)*TG_FMT_IN_SIZE+(fmt)]


/*---------------------------------------------------------------------------*/
/* EG: K2 SHIFT_CAL routines  */

//##ModelId=3FCF75B50171
#define TLSB	(19.53125e-12)			/* K2 Timing Resolution [ps]*/
#define DEF_VAL_MUX_MODE		0		/* default value to set ch to NORMAL mode */
#define DEF_VAL_CAL_REG			0x80		/* 0x80 */
#define DEF_VAL_CMP_CAL_RAM		0xC00		/* 0x800 */
//#define DEF_VAL_DRV_CAL_RAM		0x600		/* 0x800 */
#define DEF_VAL_DRV_CAL_RAM             0x3E8   /* 20NS  CR 45521 */        
#define DEF_VAL_D2C_INT_LOOP	51		/* 51*[TLSB=19.53125ps]~=1ns */
#define DEF_VAL_D2C_EXT_LOOP	151		/* 151*[TLSB=19.53125ps]~=2.95ns */
#define DEF_VAL_D2C_PE_LOOP		512		/* 512*[TLSB=19.53125ps]=10ns */
#define DEF_VAL_RISE_TIME		2.0e-9	/* 2.0 [ns] - used when TDR reference meas. fail */
#define HIGH_VAL_PATHS			10e-9	/* 10 [ns] - max PATH for TDR cal (only affect datalog). */
#define HIGH_VAL_S2S_DSK		5e-9	/* 5 [ns] - max deskew between boards */

/*
typedef enum {ACT_SET, ACT_ADD, ACT_SUB, ACT_MIN, ACT_MAX, ACT_ISVALID} TAct;
// cko change T_1 to TEdge_T_1.. Conflict name between TEdge and RtTgEdge 
typedef enum {T_1=0, T_2=1, T_3=2, T_4=3, T_ALL} TEdge;

typedef enum {
	CAL_DL=0x1, CAL_DH=0x2, CAL_DZ=0x4, CAL_DVHH=0x8, 
	CAL_EL=0x10, CAL_EH=0x20, CAL_OW=0x40,
	CAL_DRV=0xF, CAL_CMP=0x70, CAL_ALL=0x7F 
} TRes;
*/

extern RtTgMuxMode g_muxMode				[N_SLICES_x18] [N_OMNI_CHNL];
/*extern CalTlsbTime * p_F_CAL_RAM[2];*/
extern void rt_ld_tset(UINT* vp, UINT es, REAL per, REAL t1, REAL t2, REAL t3, REAL t4);
extern void rt_ld_fset(UINT* vp, UINT es, RtTgFmt f1, RtTgFmt f2, RtTgFmt f3, RtTgFmt f4);
#define RT_FSET        rt_ld_fset
#define RT_TSET        rt_ld_tset


/*---------------------------------------------------------------------------*/
/* EG K2 Vernier BestFit algorithm */
extern void rt_BestFit3(int nano_v[], int pico_v[], UINT cvrn[]);

/*---------------------------------------------------------------------------*/
/* EG LFSR interface definitions */

//##ModelId=3FCF75A800FB
typedef unsigned char RT_BIT;
//##ModelId=3FCF75B900B9
typedef unsigned short int reg16;

/* seeds the sign. anlzr and initializes hw for current vp, this has to be called before pg burst*/
extern void  rt_LFSR_init(reg16 _seed); 
/* feed in a single bit to the LFSR simulator */
extern reg16 rt_LFSR_shift(RT_BIT in); 
/* calculates EXPECTED result from all bits processed so far*/
extern reg16 rt_LFSR_calc_out(); 
/* feeds from stream and read exp sign.*/
extern reg16 rt_LFSR_calc(UINT num, RT_BIT *stream);


/* EG TDR & S2S definitions */
//##ModelId=3FCF75B5035C
typedef struct {REAL ref; BOOL valid;} TDR_meas_time;
//##ModelId=3FCF75B502E4
typedef struct {REAL period; REAL t1,t2,t3,t4; RtTgFmt f1,f2,f3,f4;} TDR_TimFmt;


#ifdef __cplusplus
}
#endif
#endif
