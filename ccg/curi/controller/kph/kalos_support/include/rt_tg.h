#ifndef rt_tg_DEFINED
#define rt_tg_DEFINED

#include "rt_global.h"

#ifdef __cplusplus
extern "C" {
#endif


/* 
 * convert channel to TG# 
 */
#define TG_ASIC(x)   (TG0 + ((x)/N_TGCHNL))
#define SYS_MODE_NORMAL		0
#define SYS_MODE_EXPANDED	1


/**************************
 **        Formats       **
 **************************/
/*
 * following macros are determined based the the mapping
 * of format logic RAM.  the value of each macro equals 
 * to the address of a format logic RAM location which
 * are mapped to generate the correspoing pin format.
 */
typedef enum {
  /* Drive Formats */
  RT_FMT_DL   = 0,
  RT_FMT_DH   = 1,
  RT_FMT_DD   = 2,
  RT_FMT_DD_  = 3,
  RT_FMT_DZ   = 4,
  RT_FMT_DVHH = 5,
  RT_FMT_DCNT = 7,
  /* Compare Formats */
  RT_FMT_EL   = 8,
  RT_FMT_EH   = 9,
  RT_FMT_ED   = 10,
  RT_FMT_ED_  = 11,
  RT_FMT_EM   = 12,
  RT_FMT_DC   = 13,
  RT_FMT_OW   = 14,
  RT_FMT_ECNT = 15,
} RtTgFmt;
 
#define  RT_FMT_ST   RT_FMT_ECNT 


/**************************
 **         uRAM         **
 **************************/
typedef struct {
  UINT fsetp;
  UINT tsetp;
  UINT ignf;
  UINT wr_ena;
  UINT wr_val;
  UINT vp;
} TgUram;

/* 
 * write enable for channel uram 
 */
enum RtTgUramWrEna {
  RT_TG_WR_SWMUX0 = 0x2,
  RT_TG_WR_SWMUX1 = 0x1,
  RT_TG_WR_CHIGNF = 0x3,
  RT_TG_WR_NONE	  = 0x0,
};

/*
 * write value for channel uram. it should reflect
 * mappings defined in RtSwReg in rt_analog.h
 */
enum RtTgUramWrVal {
  /* VIHH */
  RT_TG_WR_SWMUX0_VIHH = 0,
  RT_TG_WR_SWMUX1_VIHH = 0,
  /* RLOAD */
  RT_TG_WR_SWMUX0_RLOAD = 1,
  RT_TG_WR_SWMUX1_RLOAD = 0,
  /* PPMU MIH */
  RT_TG_WR_SWMUX0_PPMUH = 0,
  RT_TG_WR_SWMUX1_PPMUH = 1,
  /* PPMU MIL */
  RT_TG_WR_SWMUX0_PPMUL = 1,
  RT_TG_WR_SWMUX1_PPMUL = 1,
  /* channel IGNF */
  RT_TG_WR_CHIGNF_ENA = 1,
  RT_TG_WR_CHIGNF_DIS = 0,
};


/**************************
 **     Main and Alt     **
 **************************/
enum RtMainAlt {
  MAIN     = 0,
  ALT      = 1,
  MAIN_ALT = 2,
  /* alias */
  RT_TG_MAIN = 0,
  RT_TG_ALT  = 1,
  RT_TG_ALT_ALWAYS = 2
};

#define   TG_SUB_SYSTEM			 0
#define	  MIN_ECE_TIM			 16000       /* 16 nsec */


/**************************
 **     Timing/Format    **
 **************************/
struct RtTimFmtSetup {
  UINT tset_addr;
  INT  t1_val;
  INT  t2_val;
  UINT fset_addr;		
  RtTgFmt t1_fmt;
  RtTgFmt t2_fmt;
  UINT pset_addr;     /* this is period tset-addr*/
  UINT which_per;
  INT  per_val;
};


/**************************
 **        Misc.         **
 **************************/
typedef enum {
  RT_TG_FRC_DD_HI = 0x21,
  RT_TG_FRC_DD_LO = 0x20,
} RtTgFrcDD;

typedef enum {
  RT_TG_FRC_HIZ_HI = 0x42,
  RT_TG_FRC_HIZ_LO = 0x40,
} RtTgFrcHIZ;

typedef enum {
  RT_TG_FRC_CMP_HI,
  RT_TG_FRC_CMP_LO,
} RtTgFrcCmp;

/**************************
 **    Default Period.   **
 **************************/
enum RtDfltPerCats
{
	DP_NOENABLE = 1<<4,  /* ignore enable parameter */
	DP_NOVALUE =  1<<5   /* ignore value parameter */
};

/*******************************
 **    Rank and SCF Enable.   **
 ******************************/
enum RtRankCats
{
	RANK_START=1,
	RANK_STOP=2
};
enum RtScfCats
{
	SCF_START=1,
	SCF_STOP=2
};

/**********************
 **    Calibration   **
 *********************/
enum RtCvrnCats
{
	CVRN_T1_DE = 1,
	CVRN_T1_DO = 2, 
	CVRN_T1_EE = 3, 
	CVRN_T1_EO = 4, 
	CVRN_T2_DE = 5, 
	CVRN_T2_DO = 6, 
	CVRN_T2_EE = 7, 
	CVRN_T2_EO = 8
};
enum RtCalCats
{
	CAL_T1 = 1,
	CAL_T2 = 2
};

/* 
 * uram 
 */
extern STATUS rt_tg_pack_uram(TgUram tgUram);
extern STATUS rt_tg_unpack_uram(TgUram *tgUram);
extern STATUS rt_tg_load_uram(UINT pc);
extern STATUS rt_tg_read_uram(int tg, UINT pc);
extern STATUS rt_tg_get_uram_default(TgUram* tgUram);


/* 
 * fail processing 
 */
extern STATUS rt_tg_set_sf_bitSel(UINT *pinlist, UINT *bitlist);
extern STATUS rt_tg_set_sf_bitSel_ECR(RtDutWdth dutWdth, UINT *pinlist);
extern STATUS rt_tg_set_sf_bitSel_NVM(RtDutWdth dutWdth, NvmDut *dutlist);
extern STATUS rt_tg_get_fcnt(UINT *vplist, UINT *fcnt);
extern STATUS rt_tg_get_fmode(UINT *vplist, BYTE *fmode);
extern STATUS rt_tg_set_fmode(UINT *vplist, BYTE *fmode);
extern STATUS rt_tg_get_fcntl(UINT *vplist, BYTE *fcntl);
extern STATUS rt_tg_set_fcntl(UINT *vplist, BYTE *fcntl);
extern STATUS rt_tg_get_cr(UINT *vplist, BYTE *cr);
extern STATUS rt_tg_set_elsteering(UINT val, UINT which);
extern STATUS rt_tg_get_elsteering(UINT *val, UINT which);


/* 
 * timing and format rt prototypes 
 */
extern STATUS rt_tg_set_period(UINT which_per, UINT tset_Addr, INT *value);
extern STATUS rt_tg_get_period(UINT which_per, UINT tset_addr, INT *value);
extern STATUS rt_tg_set_per_tset_plt(UINT plt_addr, UINT tset_addr_val, UINT which_per);
extern STATUS rt_tg_get_per_tset_plt(UINT plt_addr, UINT *tset_addr_val, UINT which_per);
extern STATUS rt_tg_set_asic_period(UINT which_asic, UINT which_per, UINT tset_addr, INT *value);
extern STATUS rt_tg_get_asic_period(UINT which_asic, UINT which_per, UINT tset_addr, INT *value);
extern STATUS rt_tg_set_asic_per_tset_plt(UINT which_asic,UINT plt_addr, UINT tset_addr_val, UINT which_per);
extern STATUS rt_tg_get_asic_per_tset_plt(UINT which_asic,UINT plt_addr, UINT *tset_addr_val, UINT which_per);
extern STATUS rt_tg_set_t1(UINT *vplist, UINT tset_addr, INT *value);
extern STATUS rt_tg_get_t1(UINT *vplist, UINT tset_addr, INT *value);
extern STATUS rt_tg_set_t2(UINT *vplist, UINT tset_addr, INT *value);
extern STATUS rt_tg_get_t2(UINT *vplist, UINT tset_addr, INT *value);
extern STATUS rt_tg_set_t3(UINT *vplist, UINT tset_addr, INT *value);
extern STATUS rt_tg_get_t3(UINT *vplist, UINT tset_addr, INT *value);
extern STATUS rt_tg_set_t4(UINT *vplist, UINT tset_addr, INT *value);
extern STATUS rt_tg_get_t4(UINT *vplist, UINT tset_addr, INT *value);

extern STATUS rt_tg_set_tset_plt(UINT *vplist, UINT tset_plt_addr, UINT *tset_addr_val);
extern STATUS rt_tg_get_tset_plt(UINT *vplist, UINT tset_plt_addr, UINT *tset_addr_val);
extern STATUS rt_tg_set_fset_plt(UINT *vplist, UINT fset_plt_addr, UINT *fset_addr_val);
extern STATUS rt_tg_get_fset_plt(UINT *vplist, UINT fset_plt_addr, UINT *fset_addr_val);

extern STATUS rt_tg_set_t1_fmt(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_get_t1_fmt(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_set_t2_fmt(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);
extern STATUS rt_tg_get_t2_fmt(UINT *vplist, UINT fset_addr, RtTgFmt *fmtlist);

extern STATUS rt_tg_set_t1_t2(UINT *vplist, UINT tset_addr, INT *t1_val, INT *t2_val);
extern STATUS rt_tg_get_t1_t2(UINT *vplist, UINT tset_addr, INT *t1_val, INT *t2_val);
extern STATUS rt_tg_set_fmt1_fmt2(UINT *vplist, UINT fset_addr, RtTgFmt *fmt1_val, RtTgFmt *fmt2_val);
extern STATUS rt_tg_get_fmt1_fmt2(UINT *vplist, UINT fset_addr, RtTgFmt *fmt1_val, RtTgFmt *fmt2_val);

extern STATUS rt_tg_set_all(UINT *vplist, struct RtTimFmtSetup *timfmtSetup);

extern STATUS rt_tg_get_fmtlogic(UINT *vplist, UINT fset_addr, UINT *fmt1, UINT *fmt2);
extern void   rt_init_all_dc(void);
extern STATUS rt_tg_init_fmt_logic_memory(void);
extern STATUS rt_tg_dis_low_comp(void);
extern STATUS rt_tg_dis_high_comp(void);
/* 
 * timing and format for ECE mode 
 */
extern STATUS rt_tg_set_tim_ece(UINT *vplist, UINT tset_addr,
					INT *t1_val, INT *t2_val,
					INT *t3_val, INT *t4_val);
extern STATUS rt_tg_set_fmt_ece(UINT *vplist, UINT fset_addr,
					UINT *fmt1_val, UINT *fmt2_val,
					UINT *fmt3_val, UINT *fmt4_val);

/*
 * misc. 
 */
extern STATUS rt_tg_set_pe_init(UINT *vplist, UINT *dd_list, UINT *hiz_list);
extern STATUS rt_tg_set_force_pe(UINT *vplist, RtTgFrcDD dd, RtTgFrcHIZ hiz);
extern STATUS rt_tg_set_force_cmp(UINT *vplist, RtTgFrcCmp val);
extern STATUS rt_tg_get_frcpedata(UINT* vplist, UINT16 *data);
extern STATUS rt_tg_set_frcpedata(UINT* vplist, UINT16 *data);
extern STATUS rt_tg_get_mainalt_en(UINT *vplist, BYTE *values);
extern STATUS rt_tg_set_mainalt_en(UINT *vplist, BYTE *values);
extern STATUS rt_tg_get_i960busen(BOOL* val, UINT which);
extern STATUS rt_tg_set_i960busen(BOOL val, UINT which);
extern STATUS rt_tg_get_pipemode(UINT* val, UINT which);
extern STATUS rt_tg_set_pipemode(UINT val, UINT which);
extern STATUS rt_tg_get_sfexpmode(UINT* val, UINT which);
extern STATUS rt_tg_set_sfexpmode(UINT val, UINT which);
extern STATUS rt_tg_get_dfltper(INT* val, BOOL *enable, UINT which);
extern STATUS rt_tg_set_dfltper(INT val, BOOL enable, UINT which);
extern STATUS rt_tg_get_ranken(UINT addr, UINT16 *val, UINT which);
extern STATUS rt_tg_set_ranken(UINT addr, UINT16 val, UINT which);
extern STATUS rt_tg_get_scfen(UINT addr, UINT16 *val, UINT which);
extern STATUS rt_tg_set_scfen(UINT addr, UINT16 val, UINT which);

#if 0
extern STATUS rt_tg_set_force_sw(UINT *vplist, RtSwCtrl ctrl);
#endif

/*
 * calibration 
 */
extern STATUS rt_tg_get_cvrn_delay(UINT* vplist, UINT16* delay, UINT which);
extern STATUS rt_tg_set_cvrn_delay(UINT* vplist, UINT16* delay, UINT which);
extern STATUS rt_tg_get_cvrn(UINT* vplist, UINT addr, UINT16 *cvrn, UINT which);
extern STATUS rt_tg_set_cvrn(UINT* vplist, UINT addr, UINT16 *cvrn, UINT which);
extern STATUS rt_tg_get_cal(UINT* vplist, UINT addr, UINT16 *caldata, UINT which);
extern STATUS rt_tg_set_cal(UINT* vplist, UINT addr, UINT16 *caldata, UINT which);
extern STATUS rt_tg_get_cvrntest(UINT* val, UINT which);
extern STATUS rt_tg_set_cvrntest(UINT val, UINT which);

/*
 * HSC
*/
extern STATUS rt_tg_set_hsc_off(void);
extern STATUS rt_tg_set_hsc(UINT mode, REAL offset, REAL sub_period, UINT tset_addr, UINT fset_addr);

/*
 * Functions which access asic-mapped registers use a "which" 
 * argument to control operation. The argument is a series of bitfields. 
 * The 1st 26 bits (lsbs) are function-specific. The upper 6 bits are 
 * the TG asic to access. The macro below accesses the TG bitfield. From
 * the caller's perspective TGFIELD(0) means asic 0, TGFIELD(1) means
 * asic 1, etc. TGFIELD(-1) means ALL ASICS. This is the same as not
 * specifying a TGFIELD macro at all in the "which" argument.
 */
#define TGFIELD(n) (((unsigned)((n)+1))<<26)
#define GETTGFIELD(n) ((int)(((unsigned)(n))>>26&0x3F) -1)

#ifdef __cplusplus
}
#endif

#endif /* rt_tg_DEFINED */

