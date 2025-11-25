/*
 * File:    rt_pg.h
 * ----------------
 * Created on 1/8/2001 by Joseph Phan
 *
 * This interface defines pattern generator run time functions for 
 * Kalos II Omni chips.
 *
 * Refer to VSS$/Kalos2/doc/rt_pg.fm document for detail explanations.
 */

#ifndef rt_pg_DEFINED
#define rt_pg_DEFINED

#include "rt_common.h"
#include "system/include/rtlib/ktypes_64.h"

#ifdef __cplusplus
extern "C" {
#endif

/********************************************************************
 **     Part I - Types and Constants                               **
 ********************************************************************/

//##ModelId=3FCF75B102B6
#if 0
/* These two macro should be defined in some other .h file. */
#define N_ARM 16 /*number of arm event values*/
#define N_TRIG 16 /*number of trigger event values*/
#endif


/*
 * Static Controls
 * ---------------
 * RtRst      - Resets
 * RtStopCond - for seven stop conditions
 * RtBraCond  - for 34 branch conditions and branch invert
 */

/*
enum RtRst{
  RT_RST_NONE = 0,
  RT_RST_PG   = 1<<0,
  RT_RST_FP   = 1<<1
 };
*/

/*
typedef struct {
	BOOL ur_stop;
	BOOL bra;
	BOOL no_bra;
	BOOL cyc_cmp;
	BOOL fail;
	BOOL match;
	BOOL mdut;
} RtStopCond;
*/

/*
typedef struct {
	BOOL sf;
	BOOL pf;
	BOOL lc0;
	BOOL lc1;
	BOOL lc2;
	BOOL lc3;
	BOOL cg;
	BOOL flg;
	BOOL lvm;
	BOOL mat;
	BOOL anc_bz;
	BOOL dram_bz;
	BOOL em0_ecr;
	BOOL em1_ecr;
	BOOL blk0;
	BOOL blk1;
	BOOL no_sf;
	BOOL no_pf;
	BOOL no_lc0;
	BOOL no_lc1;
	BOOL no_lc2;
	BOOL no_lc3;
	BOOL no_cg;
	BOOL no_flg;
	BOOL no_lvm;
	BOOL no_mat;
	BOOL no_anc_bz;
	BOOL no_dram_bz;
	BOOL no_em0_ecr;
	BOOL no_em1_ecr;
	BOOL no_blk0;
	BOOL no_blk1;
	BOOL mdf;
	BOOL no_mdf;
	BOOL inv;
} RtBraCond;
*/

/*
 * Misc. Counters
 * --------------
 * RtLc      -- macros for four Loop Counters
 * RtMiscCtr -- Misc. counter values
 */

/*
enum RtLc {
  RT_LC0    = 1<<0,
  RT_LC1    = 1<<1,
  RT_LC2    = 1<<2,
  RT_LC3    = 1<<3,
  RT_LC_ALL = 0xf
};


typedef struct {
	UINT rpt_cnt;
	UINT lc0_cnt;
	UINT lc1_cnt;
	UINT lc2_cnt;
	UINT lc3_cnt;
	BOOL cyc_boc;
	UINT cyc_cmp;
	BOOL cyc_stop;
	UINT cyc_cnt;
	BOOL ref_boc;
	UINT ref_addr;
	UINT ref_cnt;
} RtMiscCtr;
*/

/*
 * Counter Groups
 * --------------
 * CG_NULL -- value -1
 * RtCg    -- macros for six counter groups
 */

/*
#define CG_NULL 0xffffffff

enum RtCg {
  RT_CGA = 1<<0,
  RT_CGB = 1<<1,
  RT_CGC = 1<<2,
  RT_CGD = 1<<3,
  RT_CGE = 1<<4,
  RT_CGF = 1<<5,
  RT_CG_ALL = 0x3f
};
*/

/*
 * Data Generator (DG)
 * -------------------
 * RtDg    -- macros for two DGs
 * RtDgRam -- DG RAM data words
 * RtDgIn  -- DG input sources for the two 5:1 input muxes
 * RtDgOut -- DG output, i.e. the sources of the 2:1 ALU Switch On mux
 * RtDgDbmSel -- sources for the two 3:1 DBM Switch Off muxes
 * RtDgPath   -- specifies the data flow inside the DG
 * RtDgCtrl   -- DG control word
 */
/*

enum RtDg {
  RT_DG_M   = 1<<0,
  RT_DG_N   = 1<<1,
  RT_DG_ALL = 3
};


enum RtDgRam {
  RT_DGRAM0    = 1<<0,
  RT_DGRAM1    = 1<<1,
  RT_DGRAM2    = 1<<2,
  RT_DGRAM3    = 1<<3,
  RT_DGRAM4    = 1<<4,
  RT_DGRAM5    = 1<<5,
  RT_DGRAM6    = 1<<6,
  RT_DGRAM7    = 1<<7,
  RT_DGRAM8    = 1<<8,
  RT_DGRAM_ALL = 0x1ff,
  // aliases 
  RT_DGRAM_inJ_XOR_0 = RT_DGRAM0,
  RT_DGRAM_inJ_XOR_1 = RT_DGRAM1,
  RT_DGRAM_inK_XOR_0 = RT_DGRAM2,
  RT_DGRAM_inK_XOR_1 = RT_DGRAM3,
  RT_DGRAM_inRAM_0   = RT_DGRAM4,
  RT_DGRAM_inRAM_1   = RT_DGRAM5,
  RT_DGRAM_CTRL      = RT_DGRAM6,
  RT_DGRAM_outRAM_0  = RT_DGRAM7,
  RT_DGRAM_outRAM_1  = RT_DGRAM8
};
*/

/*
typedef enum {
  RT_DG_inJ        = 0,
  RT_DG_inK        = 1,
  RT_DG_inRAM      = 2,
  RT_DG_inREG      = 3,
  RT_DG_inCOIN     = 4,
  RT_DG_inCOIN_NOR = 5
} RtDgIn;


typedef enum {
  RT_DG_ALU   = 0,
  RT_DG_SHIFT = 1
} RtDgAluShfSel;

typedef enum {
  RT_DG_SHL = 0,
  RT_DG_SHR = 1,
  RT_DG_RTL = 2,
  RT_DG_RTR = 3
} RtDgShfMod;


typedef enum {
  RT_DG_SHF_X1  = 0,
  RT_DG_SHF_X2  = 1,
  RT_DG_SHF_X4  = 2,
  RT_DG_SHF_X8  = 3,
  RT_DG_SHF_X9  = 4,
  RT_DG_SHF_X16 = 5,
  RT_DG_SHF_X18 = 6,
  RT_DG_SHF_X32 = 7,
  RT_DG_SHF_X36 = 8
} RtDgShfSel;


typedef enum {
  RT_DG_outALU = 0,
  RT_DG_outRAM = 1
} RtDgOut;


typedef enum {
  RT_DG_SEL_DGOUT = 0,
  RT_DG_SEL_DBM0  = 1,
  RT_DG_SEL_DBM1  = 2,
  RT_DG_SEL_MIX   = 3
} RtDgDbmSel;


typedef struct {
  UINT          aluFunc;
  RtDgIn        inA;
  RtDgIn        inB;
  RtDgAluShfSel aluShfSel;
  UINT          shfIn;
  RtDgShfMod    shfMod;
  RtDgShfSel    shfSel;
  RtDgOut       out;
  RtDgDbmSel    dbmSel0;
  RtDgDbmSel    dbmSel1;
} RtDgCtrl;
*/

/*
 * Topo
 * ----
 * RtTopo -- macros for the two TOPOs
 */
/*
enum RtTopo {
  RT_TOPO_M   = 1<<0,
  RT_TOPO_N   = 1<<1,
  RT_TOPO_ALL = 3
};
*/

/* 
 * Scramble
 * --------
 * RtScr   -- macros for the two scramblers
 * RtScram -- start bit for each of the scramble RAMs
 */

/*
enum RtScr {
  RT_SCR_M   = 1<<0,
  RT_SCR_N   = 1<<1,
  RT_SCR_ALL = 3
};

enum RtScram {
  RT_SCRAM_DIRECT =  0,
  RT_SCRAM_SCRAMA = 40,
  RT_SCRAM_SCRAMB = 50,
  RT_SCRAM_SCRAMC = 60,
  RT_SCRAM_LO     = 70,
  RT_SCRAM_HI     = 71
};
*/

/*
 * Channel Muxes
 * -------------
 * RtTopoOut -- macros for channel data mux M, O, N, P
 */

/*
enum RtTopoOut {
	RT_TOPO_OUT_M   = 1<<0,
	RT_TOPO_OUT_O   = 1<<1,
	RT_TOPO_OUT_N   = 1<<2,
	RT_TOPO_OUT_P   = 1<<3,
	RT_TOPO_OUT_ALL = 0xf
};
*/

/*
 * History RAM
 * -----------
 * RtHistPg      -- PG History RAM target section macros
 * RtHistArm     -- History RAM arm event macros
 * RtHistTrig    -- History RAM trigger event macros
 * RtHistArmTrig -- History RAM arm or trigger event value registers
 * RtHistCtrl    -- History RAM control field values
 */
/*
extern UINT g_hist_stop_cyc_cnt; // history ram stop cycle counter made global mostly for showbitz use


enum RtHistPg {
  RT_HIST_CCTR       = 1<<0,
  RT_HIST_LC0        = 1<<1,
  RT_HIST_LC1        = 1<<2,
  RT_HIST_LC2        = 1<<3,
  RT_HIST_LC3        = 1<<4,
  RT_HIST_RPT        = 1<<5,
  RT_HIST_REF        = 1<<6,
  RT_HIST_LVM_ADDR   = 1<<7,
  RT_HIST_LVM_CCTR   = 1<<8,
  RT_HIST_MATCH_URAM = 1<<9,
  RT_HIST_DATA0      = 1<<10,
  RT_HIST_DATA1      = 1<<11,
  RT_HIST_DATA2      = 1<<12,
  RT_HIST_DATA3      = 1<<13,
  RT_HIST_DATA4      = 1<<14,
  RT_HIST_PG_ALL     = 0x7fff
};


enum RtHistArm {
  RT_HIST_ARM_LC0       = 1<<0,
  RT_HIST_ARM_LC1       = 1<<1,
  RT_HIST_ARM_LC2       = 1<<2,
  RT_HIST_ARM_LC3       = 1<<3,
  RT_HIST_ARM_URAM_ADDR = 1<<4,
  RT_HIST_ARM_RPT       = 1<<5,
  RT_HIST_ARM_CCTR      = 1<<6,
  RT_HIST_ARM_REF       = 1<<7,
  RT_HIST_ARM_STACK     = 1<<8,
  RT_HIST_ARM_LVM_ADDR  = 1<<9,
  RT_HIST_ARM_MATCH     = 1<<10,
  RT_HIST_ARM_LVM_CCTR  = 1<<11,
  RT_HIST_ARM_ADDR_M    = 1<<12,
  RT_HIST_ARM_ADDR_N    = 1<<13,
  RT_HIST_ARM_DATA_M    = 1<<14,
  RT_HIST_ARM_DATA_N    = 1<<15,
  RT_HIST_ARM_ALL       = 0xffff
 };


enum RtHistTrig {
  RT_HIST_TRIG_LC0       = 1<<0,
  RT_HIST_TRIG_LC1       = 1<<1,
  RT_HIST_TRIG_LC2       = 1<<2,
  RT_HIST_TRIG_LC3       = 1<<3,
  RT_HIST_TRIG_URAM_ADDR = 1<<4,
  RT_HIST_TRIG_RPT       = 1<<5,
  RT_HIST_TRIG_CCTR      = 1<<6,
  RT_HIST_TRIG_REF       = 1<<7,
  RT_HIST_TRIG_STACK     = 1<<8,
  RT_HIST_TRIG_LVM_ADDR  = 1<<9,
  RT_HIST_TRIG_MATCH     = 1<<10,
  RT_HIST_TRIG_LVM_CCTR  = 1<<11,
  RT_HIST_TRIG_ADDR_M    = 1<<12,
  RT_HIST_TRIG_ADDR_N    = 1<<13,
  RT_HIST_TRIG_DATA_M    = 1<<14,
  RT_HIST_TRIG_DATA_N    = 1<<15,
  RT_HIST_TRIG_SF        = 1<<16,
  RT_HIST_TRIG_ALL       = 0x1ffff
 };
*/


 /*
typedef struct {
  UINT lc0;
  UINT lc1;
  UINT lc2;
  UINT lc3;
  UINT uram_addr;
  UINT rpt;
  UINT cctr;
  UINT ref;
  UINT stack;
  UINT lvm_addr;
  UINT match;
  UINT lvm_cctr;
  UINT addr_m;
  UINT addr_n;
  UINT data_m;
  UINT data_n;
  UINT addr_data_msb;// data_n[35:32], data_m[35:32], addr_n[39:32], addr_m[39:32]
} RtHistArmTrig;
*/

/*

typedef struct {
  UINT stop_cyc_cnt;
  char arm_first_cyc;
  char trig_first_cyc;
  char stv_on;
  char sof_on;
  char tga_exp; //a set will set all channels the same. a get will get from channel 0
  char tgb_exp; //a set will set all channels the same. a get will get from channel 0
  char tgc_exp; //a set will set all channels the same. a get will get from channel 0
  char tgd_exp; //a set will set all channels the same. a get will get from channel 0
  BOOL ref_sel_16bit;
} RtHistCtrl;
*/

/*
 * Block Bypass
 * ------------
 * RtBlkCtrSel -- select address counter for block fail
 * RtBlkCfg    -- for block fail configuration
 */

/*
enum RtBlkCtrSel {
  RT_BLK_ZERO = 0x0,
  RT_BLK_CGAX = 0x5,
  RT_BLK_CGAY = 0x6,
  RT_BLK_CGAZ = 0x7,
  RT_BLK_CGBX = 0x9,
  RT_BLK_CGBY = 0xa,
  RT_BLK_CGBZ = 0xb,
  RT_BLK_CGCX = 0xd,
  RT_BLK_CGCY = 0xe,
  RT_BLK_CGCZ = 0xf,
  RT_BLK_CGDX = 0x11,
  RT_BLK_CGDY = 0x12,
  RT_BLK_CGDZ = 0x13,
  RT_BLK_CGEX = 0x15,
  RT_BLK_CGEY = 0x16,
  RT_BLK_CGEZ = 0x17,
  RT_BLK_CGFX = 0x19,
  RT_BLK_CGFY = 0x1a,
  RT_BLK_CGFZ = 0x1b
};


enum RtBlkCfg {
	RT_BLK_CFG_ZERO = 0,
	RT_BLK_CFG_NOR  = 1,
	RT_BLK_CFG_XOR  = 6,
	RT_BLK_CFG_NAND = 7,
	RT_BLK_CFG_AND  = 8,
	RT_BLK_CFG_XNOR = 9,
	RT_BLK_CFG_OR   = 14,
	RT_BLK_CFG_ONE  = 15
};
*/

/* 
 * Interrupt Request
 * -----------------
 * RtIrEn -- 
 */

/*
enum RtIrEn {
  RT_IR_EN_STOP = 1<<0,
  RT_IR_EN_SF   = 1<<1,
  RT_IR_EN_FLG  = 1<<2,
  RT_IR_EN_ALL  = 0x7
};
*/

/*
 * Multi DUT 
 * ---------
 * RtMdut        -- for eight DUTs in Multi DUT circuitry
 * RtMdutEn      -- macros for eight DUTs for DUT enable selection
 * RtMdutSet     -- chose which Multi DUT load set select reg to deal with
 * RtMdutLoadSet -- load decodes for Multi DUT Load Set Select Register
 * RtMdutCtrl    -- Multi DUT control fields
 */

/*
typedef enum {
  RT_MD_DUT0 = 0,
  RT_MD_DUT1 = 1,
  RT_MD_DUT2 = 2,
  RT_MD_DUT3 = 3,
  RT_MD_DUT4 = 4,
  RT_MD_DUT5 = 5,
  RT_MD_DUT6 = 6,
  RT_MD_DUT7 = 7,
  RT_MD_ZERO = 8
} RtMdut;


enum RtMdutEn {
  RT_MD_EN_NONE = 0,
  RT_MD_EN_DUT0 = 1<<0,
  RT_MD_EN_DUT1 = 1<<1,
  RT_MD_EN_DUT2 = 1<<2,
  RT_MD_EN_DUT3 = 1<<3,
  RT_MD_EN_DUT4 = 1<<4,
  RT_MD_EN_DUT5 = 1<<5,
  RT_MD_EN_DUT6 = 1<<6,
  RT_MD_EN_DUT7 = 1<<7,
  RT_MD_EN_ALL  = 0xff
};


enum RtMdutSet {
  RT_MD_SET0    = 1<<0,
  RT_MD_SET1    = 1<<1,
  RT_MD_SET2    = 1<<2,
  RT_MD_SET3    = 1<<3,
  RT_MD_SET_ALL = 0xf
};


enum RtMdutLoadSet {
  RT_MD_LD_STAY	= 0,
  RT_MD_LD_NEW	= 1, 
  RT_MD_LD_FAIL	= 2,
  RT_MD_LD_AND	= 3,
  RT_MD_LD_OR	= 4,
  RT_MD_LD_XOR	= 5,
  RT_MD_LD_NOR	= 6
};


typedef struct {
  BOOL sf_one; // TRUE=sf from one omnis; FALSE=sf from all omni
  BOOL pf;     // TRUE=select pf; FALSE=select sf
  UINT dut_en; // RtMdutEn enum
  BOOL rst_en;
  UINT set0;
  UINT set1;
  UINT set2;
  UINT set3;
  UINT fdut;     // use enum RtMdutEn
  UINT fdut_inv; // use enum RtMdutEn
  UINT ddut;     // use enum RtMdutEn
  UINT cfg0;
  UINT cfg1;
  BOOL stop_en;
} RtMdutCtrl;
*/

/*
 * EMU Controller
 * --------------
 * RtEmu        -- for the two EMUs per board
 * RtDbmAddrSrc -- DBM address source mux macros
 * RtEcrAddrSrc -- ECR address source mux macros
 * RtEmuMod     -- EMU Address and Data Main/Alt Mode macros
 * RtEmuCfg     -- Select one of the sets from PG_EM_FF_ES_MX0/1/2/3, 
 *                 PG_EM_FF_DAT_MX0/1/2/3, PG_EM_ACT0/1/2/3
 * RtEmuDataMuxDbm -- for the four DBM data muxes
 * RtEmuDataMuxLvm -- for the four LVM data muxes
 * RtEmuCfgCtrl    -- for active, ftset and data configuration 
 *                    controlled by uram bits.
 */

/*
typedef enum {
	RT_EMU0    = 1<<0,
	RT_EMU1    = 1<<1,
	RT_EMU_ALL = 3
} RtEmu;


typedef enum {
  RT_DBM_ADDR_SRC_LOG_M = 0,
  RT_DBM_ADDR_SRC_LOG_N = 1,
  RT_DBM_ADDR_SRC_DG_M  = 2,
  RT_DBM_ADDR_SRC_DG_N  = 3
} RtDbmAddrSrc;


typedef enum {
  RT_ECR_ADDR_SRC_LOG_M = 0,
  RT_ECR_ADDR_SRC_LOG_N = 1
} RtEcrAddrSrc;


typedef enum {
  RT_EMU_MOD_ALG = 0,
  RT_EMU_MOD_LVM = 1,
  RT_EMU_MOD_DBM = 2,
  RT_EMU_MOD_ECR = 3
} RtEmuMod;


enum RtEmuCfg{
	RT_EMU_CFG0	= 1<<0,
	RT_EMU_CFG1	= 1<<1,
	RT_EMU_CFG2	= 1<<2,
	RT_EMU_CFG3	= 1<<3,
	RT_EMU_CFG_ALL = 0xf
};


typedef struct {
	UINT dbm0_dgm;
	UINT dbm0_dgn;
	UINT dbm1_dgm;
	UINT dbm1_dgn;
} RtEmuDataMuxDbm;


typedef struct {
	UINT lvm_m;
	UINT lvm_n;
	UINT lvm_o;
	UINT lvm_p;
} RtEmuDataMuxLvm;


typedef struct {
	BOOL act_en;
	BOOL ftset_emu1;
	UINT dbm0_dgm;
	UINT dbm0_dgn;
	UINT dbm1_dgm;
	UINT dbm1_dgn;
	UINT lvm_m;
	UINT lvm_n;
	UINT lvm_o;
	UINT lvm_p;
} RtEmuCfgCtrl;
*/

/********************************************************************
 **     Part II - External Function Declarations                   **
 ********************************************************************/
/*
 * Analog Controller Interface
 */

extern STATUS rt_pg_set_anc_stack(UINT omni, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_pg_get_anc_stack(UINT omni, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_pg_set_anc_stack_addr(UINT omni, UINT addr);
extern STATUS rt_pg_get_anc_stack_addr(UINT omni, UINT *addr);
extern STATUS rt_pg_set_anc_stack_overflow(UINT omni, BOOL ovflow);
extern STATUS rt_pg_get_anc_stack_overflow(UINT omni, BOOL *ovflow);

/*
 * Static Controls
 */
extern STATUS rt_pg_start(UINT omni, UINT uram_addr, UINT reset, REAL timeout);
extern STATUS rt_pg_precondition_for_pat_burst(UINT omni, UINT uram_addr, UINT reset);
// Trigger to start the patgen bursts on all OMNIs of all DPIN96 boards.
extern STATUS rt_pg_stop(void);
extern STATUS rt_pg_get_busy(BOOL *busy);  
extern STATUS rt_pg_wait(REAL timeout, BOOL bStopOnTimeout);  
extern STATUS rt_pg_init(void);
extern STATUS rt_pg_set_stop_on_fail(UINT omni, BOOL sof);
extern STATUS rt_pg_set_tot_sf(UINT omni, BOOL  sf_one);

/*
 * uRAM
 * ----
 */
extern STATUS rt_uram_init(void);
extern STATUS rt_pg_get_uram_addr(UINT omni, UINT *uram_addr);
extern STATUS rt_pg_set_loop_ctr(UINT omni, UINT lc, UINT loop_cnt); 
extern STATUS rt_pg_set_cyc_ctr_clk(UINT omni, BOOL cyc_boc);
extern STATUS rt_pg_set_cyc_ctr_stop(UINT omni, BOOL stop_en);

/*
 * Counter Groups
 * --------------
 * K I : ctr  inv  pre  cmp  msk  mskreg   -
 * K II: ctr   -   pre  cmp  ena    -     idx
 * Counter, Preset Reg, Compare Reg, Enable Reg, Index Reg
 */

extern STATUS rt_pg_set_cg_ctr(UINT omni, UINT cg, UINT z, UINT y, UINT x);
extern STATUS rt_pg_get_cg_ctr(UINT omni, UINT cg, UINT *z, UINT *y, UINT *x);
extern STATUS rt_pg_set_cg_ena(UINT omni, UINT cg, UINT z, UINT y, UINT x);

/*
 * Communication RAM
 * -----------------
 * Two OMNIs per board, one Communication RAM per OMNI,
 */ 

extern STATUS rt_pg_clear_comm_ram(UINT omni);

/*
 * History RAM
 * -----------
 * Two OMNIs per board, one PG History RAM per OMNI, one TG History RAM 
 * per channel.
 */

extern STATUS rt_hist_set_arm_en(UINT omni, UINT arm, UINT arm_en);
extern STATUS rt_hist_set_arm_val(UINT omni, UINT arm, UINT64 *arm_val);

extern STATUS rt_hist_set_trig_en(UINT omni, UINT trig, UINT trig_en);
extern STATUS rt_hist_set_trig_val(UINT omni, UINT trig, UINT64 *trig_val);

extern STATUS rt_hist_set_ctrl(UINT omni, RtHistCtrl ctrl);
extern STATUS rt_hist_set_arm_first_cyc(UINT omni, BOOL first_cyc);
extern STATUS rt_hist_set_trig_first_cyc(UINT omni, BOOL first_cyc);
extern STATUS rt_hist_set_cyc_ctr(UINT omni, UINT cyc_cnt);

extern STATUS rt_hist_clear(UINT omni); /* clear entire hist ram */
extern STATUS rt_hist_set_addr(UINT omni, UINT addr); /* set addr cntr of pg and tg hist ram */
extern STATUS rt_hist_get_pg(UINT omni, UINT histPg, UINT startaddr, UINT endaddr, UINT *datalist);
/*
 * Interrupt Request
 */
extern STATUS rt_pg_set_ir_global_mask(UINT omni, UINT gmask); /*use enum RtIrEn*/

/*
 * Block Bypass 
 * ------------
 * Two OMNIs per board, two Block Bypass sections per OMNI.
 * Each Block Bypass section is for one DUT.
 */

extern STATUS rt_pg_set_blk_cg_sel0(UINT omni, UINT sel_cg);
extern STATUS rt_pg_get_blk_cg_sel0(UINT omni, UINT *sel_cg);
extern STATUS rt_pg_set_blk_cg_sel1(UINT omni, UINT sel_cg);
extern STATUS rt_pg_get_blk_cg_sel1(UINT omni, UINT *sel_cg);
extern STATUS rt_pg_set_blk_pfsf_sel(UINT omni, BOOL  sel_pf);
extern STATUS rt_pg_get_blk_pfsf_sel(UINT omni, BOOL *sel_pf);
extern STATUS rt_pg_set_blk_md_en(UINT omni, BOOL  md_en);
extern STATUS rt_pg_get_blk_md_en(UINT omni, BOOL *md_en);
extern STATUS rt_pg_set_blk_cfg0(UINT omni, UINT cfg);
extern STATUS rt_pg_get_blk_cfg0(UINT omni, UINT *cfg);
extern STATUS rt_pg_set_blk_cfg1(UINT omni, UINT cfg);
extern STATUS rt_pg_get_blk_cfg1(UINT omni, UINT *cfg);
extern STATUS rt_pg_clear_blk_ram0(UINT omni);
extern STATUS rt_pg_clear_blk_ram1(UINT omni);
extern STATUS rt_pg_set_blk_ram0(UINT omni, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_pg_get_blk_ram0(UINT omni, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_pg_set_blk_ram1(UINT omni, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_pg_get_blk_ram1(UINT omni, UINT startaddr, UINT endaddr, UINT *datalist);


/*
 * EMU Controller
 */

extern STATUS rt_pg_set_emu_addr_main_mod(UINT omni, RtEmuMod mod);
extern STATUS rt_pg_set_emu_addr_alt_mod(UINT omni, RtEmuMod mod);
/*???extern STATUS rt_pg_set_emu_port_passive(UINT omni, UINT cfg, UINT port);
extern STATUS rt_pg_get_emu_port_passive(UINT omni, UINT cfg, UINT *port);*/

/* Fset/Tset Control */
extern STATUS rt_pg_set_emu_ftset_sel(UINT omni, UINT cfg, BOOL emu1);  
/* Data Control */
extern STATUS rt_pg_set_emu_data_main_mod(UINT omni, RtEmu emu, RtEmuMod mod);
extern STATUS rt_pg_set_emu_data_alt_mod(UINT omni, RtEmu emu, RtEmuMod mod);
extern STATUS rt_pg_set_emu_data_mux_lvm(UINT omni, UINT cfg, RtEmuDataMuxLvm sel);
extern STATUS rt_pg_set_emu_xae_en(UINT omni, BOOL xae_en);

/*
 * Fail Processing
 */


#ifdef __cplusplus
}
#endif

#endif /* rt_pg_DEFINED */
