#ifndef rt_pg_DEFINED
#define rt_pg_DEFINED


#include "rt_global.h"


#ifdef __cplusplus
extern "C" {
#endif


/* 
 * macros defined for loadding pg uram 
 */
#define PG0_PRE(x)      rt_pg_asm_uram(PG0, #x)
#define PG1_PRE(x)      rt_pg_asm_uram(PG1, #x)
#define PG2_PRE(x)      rt_pg_asm_uram(PG2, #x)

/***********************************
 ***       	PG Sub System        ***
 ***********************************/
/* 
 * opcodes defined for cal-diag 
 */
#define PG_INCR    (0)
#define PG_BLP0    (1)
#define PG_BLP1    (2)
#define PG_BLP2    (3)
#define PG_BLP3    (4)
#define PG_ELP0	   (5)
#define PG_ELP1	   (6)
#define PG_ELP2	   (7)
#define PG_ELP3	   (8)
#define PG_REPT	   (9)
#define PG_JUMP	   (10)
#define PG_STOP	   (11)

/* 
 * this opcode enables the extend cycle for current cycle,
 * need to be or'ed with above opcode 
 */
#define PG_ECE    (1<<10)


/* 
 * next cycle address control 
 */
enum RtPgBrcnd {
  PG_BRCND_INC   = 0x0,
  PG_BRCND_BRA   = 0x1,
  PG_BRCND_CALL  = 0x2,
  PG_BRCND_RET   = 0x3,
  PG_BRCND_INCC  = 0x4,
  PG_BRCND_BRC   = 0x5,
  PG_BRCND_CALLC = 0x6,
  PG_BRCND_RETC  = 0x7,
};

/* 
 * load control 
 */
enum RtPgLdt {
  PG_LDT_LRMA     = 0x00,
  PG_LDT_LRMB     = 0x01,
  PG_LDT_LRMC     = 0x02,
  PG_LDT_LCMA     = 0x04,
  PG_LDT_LCMB     = 0x05,
  PG_LDT_LCMC     = 0x06,
  PG_LDT_LCCA     = 0x08,
  PG_LDT_LCCB     = 0x09,
  PG_LDT_LCCC     = 0x0a,
  PG_LDT_LCPA     = 0x0c,
  PG_LDT_LCPB     = 0x0d,
  PG_LDT_LCPC     = 0x0e,
  PG_LDT_LCA      = 0x10,
  PG_LDT_LCB      = 0x11,
  PG_LDT_LCC      = 0x12,
  PG_LDT_LRER     = 0x13,
  PG_LDT_LMRA     = 0x14,
  PG_LDT_LMRB     = 0x15,
  PG_LDT_LMRC     = 0x16,
  PG_LDT_LMRABC   = 0x17,
  PG_LDT_LRP      = 0x18,
  PG_LDT_LLC      = 0x19,
  PG_LDT_LIA      = 0x1a,
  PG_LDT_LVC      = 0x1b,
  PG_LDT_LVCC     = 0x1c,
  PG_LDT_LAI      = 0x1d,
  PG_LDT_LRR      = 0x1e,
  PG_LDT_PVMD     = 0x1f,
};


/*
 * PG uRAM, used for PMODE0, DBM, ECR
 */
typedef struct {
  /* URAM 5 */
  UINT pvmen;
  UINT boft;
  UINT bof;
  UINT blp3;
  UINT blp2;
  UINT blp1;
  UINT blp0;
  UINT neq;
  UINT cntsel;
  UINT cf;
  UINT stop;
  /* URAM 4 */
  UINT rpt;
  UINT ece;
  UINT brcnd;
  UINT brad;
  UINT vhh;
  UINT loadd1;  /* upper 20bit, corss URAM4, URAM3 */
  /* URAM 3 */
  UINT loadd0;  /* lowr 20bit */
  UINT svmie;
  UINT encyc;
  UINT cainvc;
  /* URAM 2 */
  UINT cafcz;   /* cross URAM3 and URAM 2 */
  UINT cafcy;
  UINT cafcx;
  UINT cfcz;
  UINT cfcy;
  UINT cfcx;
  UINT calc;
  UINT cainvb;
  UINT cafbz;
  UINT cafby;
  UINT cafbx;
  UINT cfbz;
  UINT cfby;
  UINT cfbx;
  UINT calb;
  /* URAM 1 */
  UINT cainva;
  UINT cafaz;
  UINT cafay;
  UINT cafax;
  UINT cfaz;
  UINT cfay;
  UINT cfax;
  UINT cala;
  UINT lda;
  UINT lpsel;
  UINT ldt;
  UINT das;
  UINT ads;
  /* URAM 0 */
  UINT outss;
  UINT datsel2;
  UINT datsel1;
  UINT sync;
  UINT enbrortc;
} PgUram;


/* 
 * PG SVM, (uRAM for PVM' SVM mode)
 * certain uRAM fields are not used by SVM, 
 * which are: das, vhh, svmie, lda, lp3, pvmen[1], URAMF[12]
 */
typedef struct {
  /* URAM 5 */
  UINT lvmen;
  UINT boft;
  UINT bof;
  UINT blp3;
  UINT blp2;
  UINT blp1;
  UINT blp0;
  UINT neq;
  UINT cntsel;
  UINT cf;
  UINT stop;
  /* URAM 4 */
  UINT rpt;
  UINT ece;
  UINT brcnd;
  UINT brad;
  UINT svmd1;   /* upper 24bit, cross URAM4, URAM3, URAM1 */
  /* URAM 3 */
  UINT svmd0;   /* lower 24bit */
  UINT encyc;
  UINT cainvc;
  /* URAM 2 */
  UINT cafcz;   /* cross URAM3 and URAM 2 */
  UINT cafcy;
  UINT cafcx;
  UINT cfcz;
  UINT cfcy;
  UINT cfcx;
  UINT calc;
  UINT cainvb;
  UINT cafbz;
  UINT cafby;
  UINT cafbx;
  UINT cfbz;
  UINT cfby;
  UINT cfbx;
  UINT calb;
  /* URAM 1 */
  UINT cainva;
  UINT cafaz;
  UINT cafay;
  UINT cafax;
  UINT cfaz;
  UINT cfay;
  UINT cfax;
  UINT cala;
  UINT ads;
  /* URAM 0 */
  UINT outss;
  UINT tset;
  UINT fset;
  UINT ignf;
  UINT svmr;
  UINT sync;
  UINT enecr;
} PgSvm;


/* 
 * PG LVM, used for PVM's LVM mode
 */
typedef struct {
  UINT rept;
  UINT lvmd0;
  UINT lvmd1;
  UINT ignf;
  UINT fsetp;
  UINT tsetp;
  UINT ece;
} PgLvm;


/*
 * source select 
 */
typedef enum {
  RT_PG_SS_PORT_1,
  RT_PG_SS_PORT_2,
} RtPgSsPort;

typedef enum {
  RT_PG_SS_SSRAM_A,
  RT_PG_SS_SSRAM_B,
} RtPgSsRam;

typedef enum {
  RT_PG_SS_ENABLE_SSRAM,
  RT_PG_SS_ENABLE_STACTL,
} RtPgSsEnable;

typedef enum {
  RT_PG_SS_LVMFIFO   = 0,
  RT_PG_SS_PVM2      = 1,
  RT_PG_SS_PVM1      = 2,
  RT_PG_SS_TOPOB     = 3,
  RT_PG_SS_TOPOA     = 4,
  RT_PG_SS_SCRAMB    = 5,
  RT_PG_SS_SCRAMA    = 6,
  RT_PG_SS_FLNL      = 7,
} RtPgSs;

typedef enum {
  RT_PG_SS_SSRAM        = 0x0,
  RT_PG_SS_FRC_LVMFIFO  = 0x8 | RT_PG_SS_LVMFIFO,
  RT_PG_SS_FRC_PVM2     = 0x8 | RT_PG_SS_PVM2,
  RT_PG_SS_FRC_PVM1     = 0x8 | RT_PG_SS_PVM1,
  RT_PG_SS_FRC_TOPOB    = 0x8 | RT_PG_SS_TOPOB,
  RT_PG_SS_FRC_TOPOA    = 0x8 | RT_PG_SS_TOPOA,
  RT_PG_SS_FRC_SCRAMB   = 0x8 | RT_PG_SS_SCRAMB,
  RT_PG_SS_FRC_SCRAMA   = 0x8 | RT_PG_SS_SCRAMA,
  RT_PG_SS_FRC_FLNL     = 0x8 | RT_PG_SS_FLNL,
} RtPgSsCtrl;


/*
 * data generator 
 */
enum RtPgDg {
  RT_PG_DG_A = 1<<0,
  RT_PG_DG_B = 1<<1,
};

enum RtPgDgRam {
  RT_PG_DGRAM_WD0 = 1<<0,
  RT_PG_DGRAM_WD1 = 1<<1,
  RT_PG_DGRAM_WD2 = 1<<2,
  RT_PG_DGRAM_WD3 = 1<<3,
  RT_PG_DGRAM_WD4 = 1<<4,
  /* aliases */
  RT_PG_DGRAM_CTRL     = RT_PG_DGRAM_WD0,
  RT_PG_DGRAM_inCA_XOR = RT_PG_DGRAM_WD1,
  RT_PG_DGRAM_inCB_XOR = RT_PG_DGRAM_WD2,
  RT_PG_DGRAM_inRAM    = RT_PG_DGRAM_WD3,
  RT_PG_DGRAM_outRAM   = RT_PG_DGRAM_WD4,
};

typedef enum {
  RT_DG_inCA    = 0,
  RT_DG_inCB    = 1,
  RT_DG_inRAM   = 2,
  RT_DG_inREG   = 3,
  RT_DG_inCOIN  = 4,
} RtPgDgIn;

typedef enum {
  RT_DG_outALU    = 0,
  RT_DG_outRAM    = 1,
  RT_DG_outDBM0   = 2,
  RT_DG_outDBM1   = 3,
} RtPgDgOut;

typedef enum {
  RT_PG_DG_ALU,
  RT_PG_DG_SHIFT,
  RT_PG_DG_SERIAL,
} RtPgDgPath;

typedef struct {
  RtPgDgPath path;
  union {
    struct { /* valid when path = RT_PG_DG_ALU */
      UINT function;
      RtPgDgIn inA;
      RtPgDgIn inB;
    } alu;
    struct { /* valid when path = RT_PG_DG_SHIFT */
      UINT function;
      RtPgDgIn inA;   	
      RtDutWdth dutWdth;
      UINT shfIn;
	} shift;
    struct { /* valid when path = RT_PG_DG_SERIAL */
      UINT shfFunc;
      UINT shfIn;
    } serial;
  } dataPath;
  RtPgDgOut out;
} RtPgDgCtrl;


/* 
 * scramble and topo
 */
enum RtPgScram {
  RT_SCRAM_SCRAMA = 0,
  RT_SCRAM_SCRAMB = 8,
  RT_SCRAM_SCRAMC = 16,
  RT_SCRAM_DIRECT = 26,
};


/*
 * counter groups 
 */
#define CG_NULL 0xffffffff

enum RtPgCg {
  RT_PG_CGA = 1<<0,
  RT_PG_CGB = 1<<1,
  RT_PG_CGC = 1<<2,
};


/*
 * misc. counters 
 */
enum RtPgLp {
  RT_PG_LP0 = 1<<0,
  RT_PG_LP1 = 1<<1,
  RT_PG_LP2 = 1<<2,
  RT_PG_LP3 = 1<<3,
};

typedef struct {
  BOOL cnt_boc;
  BOOL sof_ena;
  UINT cyc_cmp;
} RtPgCc;

#define PG_CYC_CMP_SOD(pmode, dutCyc)   \
    {(pmode==PMODE0) ? (dutCyc + 21 - 14) : (dutCyc - (21-12))}

#define PG_CYC_CMP_SOF(dutCyc) (dutCyc - 52 + 21)


/*
 * static controls 
 */
typedef struct {
  RtPgMode pmode;
  union {
    struct {
      UINT int_ena;  /* interrupt enable  */
      UINT eabr_ena; /* ext. abort enable */
      UINT stop_ena; /* stop enable       */
      UINT bra_ena;  /* branch enable     */
      BOOL sstep;    /* single step       */
      UINT lstop;
      UINT stop_dly;
      UINT lpvm;     /* when PVM is invoked */
      UINT pvm_dly;
    } pmode0;
    struct {
      UINT int_ena;
      UINT stop_ena;
      BOOL stop_enabort;
      UINT lstop;
     } pmode1;
    struct {
      UINT int_ena;
    } pmode2;
    struct {
      UINT int_ena;
    } pmode3;
  } ctrl;
} RtPgCtrl;

/* used by eabr_ena: one or the or'ing of them*/    
enum RtPgEabr {
  RT_PG_EABR_NONE = 0,
  RT_PG_EABR_EPG2 = 1<<0,
  RT_PG_EABR_EPG1 = 1<<1,
};

/* used by int_ena: one or the or'ing of them */
enum RtPgInt {
  RT_PG_INT_NONE  = 0,
  RT_PG_INT_STOP  = 1<<0,  /* PMODE0_1  */
  RT_PG_INT_LVMHF = 1<<1,  /* PMODE0_1  */
  RT_PG_INT_SOC   = 1<<2,  /* PMODE0_1  */
  RT_PG_INT_NVMABR= 1<<3,  /* PMODE0    */
  RT_PG_INT_FPABR = 1<<4,  /* PMODE1_3  */
  RT_PG_INT_FPINT = 1<<5,  /* PMODE1_3  */
  RT_PG_INT_EPG2  = 1<<6,  /* PMODE0    */
  RT_PG_INT_EPG1  = 1<<7,  /* PMODE0    */
};

/* used by stop_ena: one or the or'ing of them */
enum RtPgStop {
  RT_PG_STOP_NONE = 0,
  RT_PG_STOP_CYCC = 1<<0,
  RT_PG_STOP_SF   = 1<<1,
};

/* used by bra_ena: one of them, no or'ing is allowed */
typedef enum {
  RT_PG_BRA_NONE = 0,
  RT_PG_BRA_BOA  = 1,
  RT_PG_BRA_BRI  = 2,
} RtPgBraEna;

/* used by lstop: one of them, no or'ing is allowed */
typedef enum {
  RT_PG_LSTOP_1     = 0,
  RT_PG_LSTOP_1_EOC = 1,
  RT_PG_LSTOP_2_EOC = 2,
  RT_PG_LSTOP_4_EOC = 3,
} RtPgLstop;

/* used by lpvm: one of them, no or'ing is allowed */
typedef enum {
  RT_PG_LPVM_1     = 0,
  RT_PG_LPVM_1_EOC = 1,
  RT_PG_LPVM_2_EOC = 2,
} RtPgLpvm;

/* used by resets */
enum RtRst{
  /* global resets */
  RT_RST_PG     = 1<<0,
  RT_RST_FP     = 1<<1,
  /* channel resets */
  RT_RST_CHANFP = 1<<2,
  RT_RST_CHANPE = 1<<3,
  /* resets to do minimum pipeline cleanup */
  RT_RST_RESUME = 1<<4,
  /*save force pe set up in tg*/
  RT_SAVE_FRC_PE_DATA = 1<<5
};


/* 
 * error capture and fail processing
 */
typedef enum {
  RT_FP16_0,
  RT_FP16_1,
  RT_FP16_2,
  RT_FP16_3,
  RT_FP16_4,
  RT_FP16_5,
  RT_FP16_6,
  RT_FP16_7,
  RT_FP16_8,
  RT_FP16_9,
  RT_FP16_10,
  RT_FP16_11,
  RT_FP16_12,
  RT_FP16_13,
  RT_FP16_14,
  RT_FP16_15,
  RT_FP16_16,
  RT_FP16_17,
#ifdef KALOS96
  RT_FP16_18,
  RT_FP16_19,
  RT_FP16_20,
  RT_FP16_21,
  RT_FP16_22,
  RT_FP16_23,
  RT_FP16_24,
  RT_FP16_25,
  RT_FP16_26,
  RT_FP16_27,
  RT_FP16_28,
  RT_FP16_29,
  RT_FP16_30,
  RT_FP16_31,
  RT_FP16_32,
  RT_FP16_33,
  RT_FP16_34,
  RT_FP16_35,
#endif
  RT_FP32_0 = RT_FP16_0  | 0x1000,
  RT_FP32_1 = RT_FP16_2  | 0x1000,
  RT_FP32_2 = RT_FP16_4  | 0x1000,
  RT_FP32_3 = RT_FP16_6  | 0x1000,
  RT_FP32_4 = RT_FP16_8  | 0x1000,
  RT_FP32_5 = RT_FP16_10 | 0x1000,
  RT_FP32_6 = RT_FP16_12 | 0x1000,
  RT_FP32_7 = RT_FP16_14 | 0x1000,
  RT_FP32_8 = RT_FP16_16 | 0x1000,
#ifdef KALOS96
  RT_FP32_9   = RT_FP16_18  | 0x1000,
  RT_FP32_10 = RT_FP16_20  | 0x1000,
  RT_FP32_11 = RT_FP16_22  | 0x1000,
  RT_FP32_12 = RT_FP16_24  | 0x1000,
  RT_FP32_13 = RT_FP16_26  | 0x1000,
  RT_FP32_14 = RT_FP16_28 | 0x1000,
  RT_FP32_15 = RT_FP16_30 | 0x1000,
  RT_FP32_16 = RT_FP16_32 | 0x1000,
  RT_FP32_17 = RT_FP16_34 | 0x1000,
#endif
} RtFp;

typedef enum {
  RT_FP_MODE_NON_ECR,
  RT_FP_MODE_ECR_ACCUM1,
  RT_FP_MODE_ECR_ACCUM0,
  RT_FP_MODE_ECR_SCAN,
  RT_FP_MODE_ECR_SEED0,
  RT_FP_MODE_ECR_SEED1,
} RtFpMode;

typedef enum {
  RT_FP_ENA_FRC_ON,
  RT_FP_ENA_FRC_OFF,
  RT_FP_ENA_ENECR_CH38HI,
  RT_FP_ENA_ENECR_CH38LO,
} RtFpEna;

typedef enum {
  RT_ECR_QUAD_SPEED = 0x0,
  RT_ECR_HALF_SPEED = 0x1,
  RT_ECR_FULL_SPEED = 0x2,
} RtEcrCyc;

typedef struct {
  UINT failBit;
  UINT fcntCmp;
  UINT rcntCmp;   
} RtFpSetup;



/* 
 * external function declarations 
 */

/* static controls */
extern STATUS rt_pg_set_ctrl(int pg, RtPgCtrl ctrl);
extern STATUS rt_pg_start(int pc, UINT reset, REAL timeout);
extern STATUS rt_pg_stop();
extern STATUS rt_pg_start_pmode(int *pglist, int *pclist, RtPgMode *pmodelist, UINT reset, REAL timeout);
extern STATUS rt_pg_stop_pmode(int *pglist, RtPgMode *pmodelist);
extern STATUS rt_pg_start_scan(int pg, INT pc, UINT reset, REAL timeout);
extern STATUS rt_pg_stop_scan(int pg);
extern STATUS rt_pg_get_busy(BOOL *busy);
extern STATUS rt_pg_get_scan_busy(int pg, BOOL *busy);
extern STATUS rt_pg_get_interrupt(int pg, UINT *interrupt);
extern STATUS rt_pg_set_interrupt_addr(UINT addr);
extern STATUS rt_pg_get_interrupt_addr(UINT *addr);

#if 1
extern STATUS rt_pg_start_pvm(int *pglist, int *pclist, UINT reset, REAL timeout);
extern STATUS rt_pg_stop_pvm(int *pglist);
#endif 

/* channel muxes */
extern STATUS rt_pg_set_p2_mux(int pg, UINT *vplist, UINT *datalist);
extern STATUS rt_pg_get_p2_mux(int pg, UINT *vplist, UINT *datalist);
extern STATUS rt_pg_set_flnl_mux(int pg, UINT *vplist, UINT *datalist);
extern STATUS rt_pg_get_flnl_mux(int pg, UINT *vplist, UINT *datalist); 
extern STATUS rt_pg_set_lvmfifo_mux(int pg, UINT *vplist, UINT *datalist);
extern STATUS rt_pg_get_lvmfifo_mux(int pg, UINT *vplist, UINT *datalist); 
extern STATUS rt_pg_set_topo_outA_mux(int pg, UINT *vplist, UINT *datalist);
extern STATUS rt_pg_get_topo_outA_mux(int pg, UINT *vplist, UINT *datalist); 
extern STATUS rt_pg_set_topo_outB_mux(int pg, UINT *vplist, UINT *datalist);
extern STATUS rt_pg_get_topo_outB_mux(int pg, UINT *vplist, UINT *datalist); 
extern STATUS rt_pg_set_scram_outA_mux(int pg, UINT *vplist, UINT *datalist);
extern STATUS rt_pg_get_scram_outA_mux(int pg, UINT *vplist, UINT *datalist); 
extern STATUS rt_pg_set_scram_outB_mux(int pg, UINT *vplist, UINT *datalist);
extern STATUS rt_pg_get_scram_outB_mux(int pg, UINT *vplist, UINT *datalist); 


/* source select */
extern STATUS rt_pg_set_ss_enable(int pg, RtPgSsPort port, UINT *vplist, RtPgSsEnable *enalist);
extern STATUS rt_pg_get_ss_enable(int pg, RtPgSsPort port, UINT *vplist, RtPgSsEnable *enalist);
extern STATUS rt_pg_set_ss_stactl(int pg, RtPgSsPort port, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_get_ss_stactl(int pg, RtPgSsPort port, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_set_ss_ssram (int pg, RtPgSsPort port, RtPgSsRam ram, UINT addr, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_get_ss_ssram (int pg, RtPgSsPort port, RtPgSsRam ram, UINT addr, UINT *vplist, RtPgSs *datalist);

extern STATUS rt_pg_set_ss_ctrl_P1(int pg, UINT *vplist, RtPgSsCtrl *datalist);
extern STATUS rt_pg_get_ss_ctrl_P1(int pg, UINT *vplist, RtPgSsCtrl *datalist); 
extern STATUS rt_pg_set_ss_ctrl_P2(int pg, UINT *vplist, RtPgSsCtrl *datalist);
extern STATUS rt_pg_get_ss_ctrl_P2(int pg, UINT *vplist, RtPgSsCtrl *datalist); 
extern STATUS rt_pg_set_ss_ramA_P1(int pg, UINT addr, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_get_ss_ramA_P1(int pg, UINT addr, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_set_ss_ramB_P1(int pg, UINT addr, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_get_ss_ramB_P1(int pg, UINT addr, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_set_ss_ramA_P2(int pg, UINT addr, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_get_ss_ramA_P2(int pg, UINT addr, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_set_ss_ramB_P2(int pg, UINT addr, UINT *vplist, RtPgSs *datalist);
extern STATUS rt_pg_get_ss_ramB_P2(int pg, UINT addr, UINT *vplist, RtPgSs *datalist);


/* data generators */
extern STATUS rt_pg_set_dg_inCA_mux(int pg, int dg, UINT bit, UINT sel);
extern STATUS rt_pg_get_dg_inCA_mux(int pg, int dg, UINT bit, UINT *sel);
extern STATUS rt_pg_set_dg_inCB_mux(int pg, int dg, UINT bit, UINT sel);
extern STATUS rt_pg_get_dg_inCB_mux(int pg, int dg, UINT bit, UINT *sel); 
extern STATUS rt_pg_set_dg_inCOIN_mux(int pg, int dg, UINT bit, UINT muxA, UINT muxB);
extern STATUS rt_pg_get_dg_inCOIN_mux(int pg, int dg, UINT bit, UINT *muxA, UINT *muxB); 
extern STATUS rt_pg_set_dg_inReg(int pg, int dg, UINT mainReg, UINT altReg);
extern STATUS rt_pg_get_dg_inReg(int pg, int dg, UINT *mainReg, UINT *altReg); 

extern STATUS rt_pg_pack_dgram_inCAXor(UINT data);
extern STATUS rt_pg_pack_dgram_inCBXor(UINT data);
extern STATUS rt_pg_pack_dgram_inRAM(UINT data);
extern STATUS rt_pg_pack_dgram_outRAM(UINT data);
extern STATUS rt_pg_pack_dgram_ctrl(RtPgDgCtrl data);
extern STATUS rt_pg_load_dgram(int pg, int dg, UINT addr, UINT word);
extern STATUS rt_pg_get_dgram(int pg, int dg, UINT addr, UINT word, UINT *data); 


/* topo */
extern STATUS rt_pg_set_topo_inA_mux(int pg, UINT bit, UINT sel);
extern STATUS rt_pg_get_topo_inA_mux(int pg, UINT bit, UINT *sel);
extern STATUS rt_pg_set_topo_inB_mux(int pg, UINT bit, UINT sel);
extern STATUS rt_pg_get_topo_inB_mux(int pg, UINT bit, UINT *sel);

extern STATUS rt_pg_set_topo_ramA(int pg, UINT addr, UINT data);
extern STATUS rt_pg_get_topo_ramA(int pg, UINT addr, UINT *data);
extern STATUS rt_pg_set_topo_ramB(int pg, UINT addr, UINT data);
extern STATUS rt_pg_get_topo_ramB(int pg, UINT addr, UINT *data);


/* scram */
extern STATUS rt_pg_set_scram_inA_mux(int pg, UINT bit, UINT sel);
extern STATUS rt_pg_get_scram_inA_mux(int pg, UINT bit, UINT *sel);
extern STATUS rt_pg_set_scram_inB_mux(int pg, UINT bit, UINT sel);
extern STATUS rt_pg_get_scram_inB_mux(int pg, UINT bit, UINT *sel);
extern STATUS rt_pg_set_scram_inC_mux(int pg, UINT bit, UINT sel);
extern STATUS rt_pg_get_scram_inC_mux(int pg, UINT bit, UINT *sel);

extern STATUS rt_pg_set_scram_ramA(int pg, UINT addr, UINT data);
extern STATUS rt_pg_get_scram_ramA(int pg, UINT addr, UINT *data);
extern STATUS rt_pg_set_scram_ramB(int pg, UINT addr, UINT data);
extern STATUS rt_pg_get_scram_ramB(int pg, UINT addr, UINT *data);
extern STATUS rt_pg_set_scram_ramC(int pg, UINT addr, UINT data);
extern STATUS rt_pg_get_scram_ramC (int pg, UINT addr, UINT *data);


/* counter groups */
extern STATUS rt_pg_set_cg_ctr(int pg, int cg, UINT z, UINT y, UINT x);
extern STATUS rt_pg_get_cg_ctr(int pg, int cg, UINT *z, UINT *y, UINT *x);
extern STATUS rt_pg_set_cg_inv(int pg, int cg, BOOL z, BOOL y, BOOL x);
extern STATUS rt_pg_get_cg_inv(int pg, int cg, BOOL *z, BOOL *y, BOOL *x);
extern STATUS rt_pg_set_cg_pre(int pg, int cg, UINT z, UINT y, UINT x);
extern STATUS rt_pg_get_cg_pre(int pg, int cg, UINT *z, UINT *y, UINT *x);
extern STATUS rt_pg_set_cg_cmp(int pg, int cg, UINT z, UINT y, UINT x);
extern STATUS rt_pg_get_cg_cmp(int pg, int cg, UINT *z, UINT *y, UINT *x);
extern STATUS rt_pg_set_cg_msk(int pg, int cg, UINT z, UINT y, UINT x);
extern STATUS rt_pg_get_cg_msk(int pg, int cg, UINT *z, UINT *y, UINT *x);
extern STATUS rt_pg_set_cg_mskreg(int pg, int cg, UINT z, UINT y, UINT x);
extern STATUS rt_pg_get_cg_mskreg(int pg, int cg, UINT *z, UINT *y, UINT *x);


/* misc. counters */
extern STATUS rt_pg_set_rpt_reg(UINT rpt_cnt_pres);
extern STATUS rt_pg_get_rpt_reg(UINT *rpt_cnt_pres);
extern STATUS rt_pg_get_rpt_ctr(int pg, UINT *rpt_cnt);
extern STATUS rt_pg_set_loop_ctr(int pg, int lc, UINT loop_cnt);
extern STATUS rt_pg_get_loop_ctr(int pg, int lc, UINT *loop_cnt);
extern STATUS rt_pg_set_cyc_ctr_ctrl(int pg, RtPgCc cc);
extern STATUS rt_pg_get_cyc_ctr_ctrl(int pg, RtPgCc *cc);
extern STATUS rt_pg_get_cyc_ctr(int pg, UINT *cur_cnt);
extern STATUS rt_pg_set_ref_pre(UINT cnt);
extern STATUS rt_pg_get_ref_pre(UINT *cnt);
extern STATUS rt_pg_get_ref_ctr(UINT *cnt);


/* uRAM */
extern STATUS rt_pg_pack_uram(PgUram);
extern STATUS rt_pg_unpack_uram(PgUram *pgUram);
extern STATUS rt_pg_pack_svm(PgSvm);
extern STATUS rt_pg_unpack_svm(PgSvm *pgSvm);
extern STATUS rt_pg_load_uram(int pg, UINT pc);
extern STATUS rt_pg_read_uram(int pg, UINT pc);
extern STATUS rt_pg_load_svmdata(int pg, UINT addr, UINT b47_32, UINT b31_0);

extern STATUS rt_pg_get_uram_default(PgUram *);
extern STATUS rt_pg_asm_uram(int pg, const char *);  /* pg only */
extern STATUS rt_asm_uram(int pg, const char*);      /* pg and tg */
extern STATUS rt_uram_load(int pg, UINT pc);


/* SRAM */
extern STATUS rt_pg_pack_sram_dbm(RtDutWdth dutWdth, UINT quadAddr, UINT dutAddr, UINT data);
extern STATUS rt_pg_unpack_sram_dbm_ecr(RtDutWdth dutWdth, UINT quadAddr, UINT dutAddr, UINT *data);
extern STATUS rt_pg_pack_sram_lvm(PgLvm pgLvm);
extern STATUS rt_pg_unpack_sram_lvm(PgLvm *pgLvm);
extern STATUS rt_pg_load_sram(int sram, UINT bank, UINT addr);
extern STATUS rt_pg_read_sram(int sram, UINT bank, UINT addr);


/* fail processing */
extern STATUS rt_pg_set_fp_ctrl(int pg, RtFpMode mode, RtFpEna ena);
extern STATUS rt_pg_set_fp_ecrSpecific (int pg, RtEcrCyc ecrCyc);
extern STATUS rt_pg_get_fp_ecrSpecific (int pg, RtEcrCyc *ecrCyc);
extern STATUS rt_pg_set_fp_failBit(int pg, RtFp fp, UINT failBit);
extern STATUS rt_pg_get_fp_failBit(int pg, RtFp fp, UINT *failBit);
extern STATUS rt_pg_set_fp_fcntCmp(int pg, RtFp fp, UINT fcntCmp);
extern STATUS rt_pg_get_fp_fcntCmp(int pg, RtFp fp, UINT *fcntCmp);
extern STATUS rt_pg_set_fp_rcntCmp(int pg, RtFp fp, UINT rcntCmp);
extern STATUS rt_pg_get_fp_rcntCmp(int pg, RtFp fp, UINT *rcntCmp);
extern STATUS rt_pg_set_fp_all(int pg, RtFp fp, RtFpSetup setup);
extern STATUS rt_pg_get_fp_fcnt(int pg, RtFp fp, UINT *fcnt);
extern STATUS rt_pg_get_fp_rcnt(int pg, RtFp fp, UINT *rcnt);
extern STATUS rt_pg_get_fp_fifo(int pg, RtFp fp, UINT addr, UINT *fcnt);
extern STATUS rt_pg_set_fp_ecreceSpecific(int pg);
extern STATUS rt_pg_restore_fp_ecreceSpecific(int pg);

/* multple NVM DUT */
extern STATUS rt_pg_set_nvm_ctrl(int pg, NvmDut *dutlist);


/* misc settings */
extern STATUS rt_pg_set_streg(int pg, UINT bit24_47, UINT bit0_23);
extern STATUS rt_pg_get_streg(int pg, UINT *bit24_47, UINT *bit0_23);
extern STATUS rt_pg_set_dutwdth(int pg, RtDutWdth dutWdth);
extern STATUS rt_pg_get_dutwdth(int pg, RtDutWdth *dutWdth);

/*functions for fmm showbitz*/
extern STATUS rt_pg_clearsram( int pg);
extern STATUS rt_pg_setup_failmem( int pg, int pcstart, int pcstop, int trigger, int offset, UINT *vplist);
extern STATUS rt_pg_enable_failmem( int pg, int pcstart, int pcstop);
extern STATUS rt_pg_disable_failmem( int pg, int pcstart, int pcstop);


#ifdef __cplusplus
}
#endif

#endif /* rt_pg_DEFINED */
