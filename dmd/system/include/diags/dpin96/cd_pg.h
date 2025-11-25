/**********************************************************************
 * File:       cd_pg.h
 * Authors:    Joseph Phan, Lan Hu, Lisa Xiang
 * Date:       Created on 8/3/2001
 * Purpose:    This file is for used by pg caldiag group for 
 *             convenience of including all the necessary header files 
 *             and the commonly used functions by this group.
 **********************************************************************/

#ifndef cd_pg_DEFINED
#define cd_pg_DEFINED

#include <iomanip>
#include <vector>
#include <string>
#if defined(SPE_CONTROLLER_REV2)
#include "temp_datalog2.h"
#else
#endif
#include <assert.h>
#include <iostream>
#include <fstream>
#include "DPIN96CardImp.h"
#include "system/include/rtlib/ktypes_64.h"
#include <set>
#include <map>


#ifdef __cplusplus
extern "C" {
#endif

/* macro to exclude repeat 18 times at the beginning of a burst */
/* lisa  03-08-2004
#define NO_RPT18
*/


//##ModelId=406B6249020A
#define DSIMACTIVE   (CSCTesterMode::getInstance()->getTesterMode() == csc::keSimulation)

/* PG burst timeout values */
#define TIMEOUT_0S    0
#define TIMEOUT_S     0
#define TIMEOUT_L     0
#define TIMEOUT_XL    0
#define TIMEOUT_XXL   0
#if 0 //lisa  4/20/2004  Commented out since we don't have smart timer in Diamond.
#define TIMEOUT_S     (DSIMACTIVE ? 0 :   1.0e+12) // 327.68 us * 3000 = .98 sec
#define TIMEOUT_L     (DSIMACTIVE ? 0 :  42.9e+12) // Maximum value for timer 1, 2, 3
#define TIMEOUT_XL    (DSIMACTIVE ? 0 :  60.0e+12)
#define TIMEOUT_XXL   (DSIMACTIVE ? 0 : 120.0e+12)
#endif  

#define FAIL_CNT_MAX 10
#define BUF_SIZE     100 /* uram instruction buffer size */
#define PER_PF_MIN   410000 /* min period for diags using present fail */

typedef enum {
  CHK_HIST_CCTR       = 1<<0,
  CHK_HIST_LC0        = 1<<1,
  CHK_HIST_LC1        = 1<<2,
  CHK_HIST_LC2        = 1<<3,
  CHK_HIST_LC3        = 1<<4,
  CHK_HIST_RPT        = 1<<5,
  CHK_HIST_REF        = 1<<6,
  CHK_HIST_LVM_ADDR   = 1<<7,
  CHK_HIST_LVM_CCTR   = 1<<8,
  CHK_HIST_MATCH      = 1<<9,
  CHK_HIST_URAM       = 1<<10,
  CHK_HIST_ADD_M      = 1<<11,
  CHK_HIST_ADD_N      = 1<<12,
  CHK_HIST_DAT_M      = 1<<13,
  CHK_HIST_DAT_N      = 1<<14,
  CHK_HIST_STACK      = 1<<15,
  CHK_HIST_ARM_YES    = 1<<16,
  CHK_HIST_TRIG_YES   = 1<<17,
  CHK_HIST_PG_ALL     = 0x3ffff,
  CHK_HIST_REF16      = 1<<18,
  CHK_HIST_DDUT       = 1<<19,
  CHK_HIST_FDUT       = 1<<20
} ChkHistPg;

extern std::shared_ptr<UINT> cd_vplist;
extern REAL  cd_period;

#define MASK_32BIT    0xffffffff /* 32 bit mask */
#define MASK_36BIT    UCONST64(0xfffffffff)
#define MASK_48BIT    UCONST64(0xffffffffffff)
#define MASK_64BIT    UCONST64(0xffffffffffffffff)

//##ModelId=406B624901E3
typedef enum {
	CHK_DW_X1   = 1,
	CHK_DW_X2   = 2,
	CHK_DW_X4   = 4,
	CHK_DW_X8   = 8,
	CHK_DW_X9   = 9,
	CHK_DW_X16  = 16,
	CHK_DW_X18  = 18,
	CHK_DW_X32  = 32,
	CHK_DW_X36  = 36,
	CHK_DW_X48  = 48,
	CHK_DW_X64  = 64,
	CHK_DW_X72  = 72,
	CHK_DW_X96  = 96,
	CHK_DW_X192 = 192
} ChkDataWdth;

/***** LVM mode *****/
#define PHY2LGC_ADD_LVM48X1  4
#define PHY2LGC_ADD_LVM48X2  2
#define PHY2LGC_ADD_LVM96X1  2
#define PHY2LGC_ADD_LVM96X2  1

#define TGHST_A0  0x20 /* TG A pass and TG B/C/D is dl */
#define TGHST_A1  0x33 /* TG A fail and TG B/C/D is dl */
#define TGHST_B0  (TGHST_A0 << 6)
#define TGHST_B1  (TGHST_A1 << 6)
#define TGHST_C0  (TGHST_A0 << 12)
#define TGHST_C1  (TGHST_A1 << 12)
#define TGHST_D0  (TGHST_A0 << 18)
#define TGHST_D1  (TGHST_A1 << 18)

#define EXPA(data)     (((data >> (chan % N_OMNI_CHNL)) & (UINT64)1) ? TGHST_A1 : TGHST_A0)
#define EXPB(data)     (((data >> (chan % N_OMNI_CHNL)) & (UINT64)1) ? TGHST_B1 : TGHST_B0)
#define EXPC(data)     (((data >> (chan % N_OMNI_CHNL)) & (UINT64)1) ? TGHST_C1 : TGHST_C0)
#define EXPD(data)     (((data >> (chan % N_OMNI_CHNL)) & (UINT64)1) ? TGHST_D1 : TGHST_D0)
#define EXPA_INV(data) ((((~(data) & MASK_48BIT) >> (chan % N_OMNI_CHNL)) & (UINT64)1) ? TGHST_A1 : TGHST_A0)
#define EXPB_INV(data) ((((~(data) & MASK_48BIT) >> (chan % N_OMNI_CHNL)) & (UINT64)1) ? TGHST_B1 : TGHST_B0)
#define EXPC_INV(data) ((((~(data) & MASK_48BIT) >> (chan % N_OMNI_CHNL)) & (UINT64)1) ? TGHST_C1 : TGHST_C0)
#define EXPD_INV(data) ((((~(data) & MASK_48BIT) >> (chan % N_OMNI_CHNL)) & (UINT64)1) ? TGHST_D1 : TGHST_D0)
#define EXP_ABCD(data0, data1, data2, data3)     (EXPA(data0)    |EXPB(data1)    |EXPC(data2)    |EXPD(data3))
#define EXP_ABCD_INV(data0, data1, data2, data3) (EXPA_INV(data0)|EXPB_INV(data1)|EXPC_INV(data2)|EXPD_INV(data3))

/***** DBM mode *****/
#define PHY2LGC_ADD_DBMX36  8

/***** ECR mode *****/
#define PHY2LGC_ADD_ECRX1   256
#define PHY2LGC_ADD_ECRX2   128
#define PHY2LGC_ADD_ECRX4   64
#define PHY2LGC_ADD_ECRX8   32
#define PHY2LGC_ADD_ECRX9   32
#define PHY2LGC_ADD_ECRX16  16
#define PHY2LGC_ADD_ECRX18  16
#define PHY2LGC_ADD_ECRX32  8
#define PHY2LGC_ADD_ECRX36  8
#define PHY2LGC_ADD_ECRX48  4
#define PHY2LGC_ADD_ECRX64  4
#define PHY2LGC_ADD_ECRX72  4
#define PHY2LGC_ADD_ECRX96  2
#define PHY2LGC_ADD_ECRX192 1

/* LVM_PIPELINE, DBM_PIPELINE: 

   There is hardware LVM and DBM pipeline delay inside OMNI. On the  
   OMNI side, the uram instruction is read at rank 1 but the LVM/DBM
   data will be sent from EMU to OMNI at rank 18. The total delay 
   is the summation of the most recent 18 cycles' DUT periods. We 
   decided to use 30 cycles here just to give some extra room. The 
   software patgen burst needs to delay at least 30 cycles before 
   switching from one SRAM to the other SRAM in LVM background reload 
   mode so that OMNI and DRAM won't access the same SRAM at the same 
   time.

   Tip: Instead of summing the previous 18 cycle's periods and adding 
        extra 12 cycles for extra room, simply multiply the maximum 
		period value among all previous 18 cycles by 30.

   6/3/03 LH: We found out that DBM_PIPELINE=30 is not enough for
   LVM+DBM mixed mode (test block LVM_DBM.RLD_RLD) on real hardware.
   From experiment, 50 cycles is enough. To make LVM_PINELINE be
   consistent with DBM_PINELINE, we increase it as well.
   For bg reload tests that use either LVM or DBM mode, 30 cycle
   delay is fine.
 */
#define LVM_PIPELINE  50
#define DBM_PIPELINE  50
 
/* ECR_PIPELINE: 
   
   There is hardware ECR pipeline delay in both OMNI and EMU. On the  
   OMNI side, it takes summation of the most recent 41 cycles' DUT 
   periods in order for the ECR data to go through all the pipelines
   and reach its destination EMU. Once the ECR data is inside the EMU, 
   it takes extra 180ns to go through the RMW circuit before it is
   written into an SRAM. We decided to use 80 cycles here just to give 
   some extra room. The software patgen burst needs to delay at least
   80 cycles before switching from one SRAM to the other SRAM in ECR
   background reload mode so that OMNI and dRAM won't access the same
   SRAM at the same time.

   Tip: Instead of summing the previous 41 cycle's periods, 180ns (18 
        cycles at most) and extra 20 cycles (some extra time), simply 
		multiply the maximum period value among all previous 41 cycles 
		by 80.
 */
#define ECR_PIPELINE  80


/**********************************************************************
 *			Setup/Cleanup Routines
 * --------------------------------------------------------------------
 * chk_pg_pgsetup - sets the pg to some default states and prepares it 
 *                  for a burst
 * 
 * chk_pg_tgsetup - sets up the tg to run at the user selected 
 *                  period and generates a fail when a channel sees 
 *                  data=1 and generates a pass when a channel sees 
 *                  data=0 at eset=1. at eset=0 (default) no fail is generated.
 *
 * chk_pg_set_vplist - Extract information from run time for vplist. 
 *                     Only those channels which channel number < max_chan 
 *                     are picked for vplist. 
 *
 * chk_pg_cd_vplist_init - Initialize cd_vplist according to n_chnl after
 *                         system init.
 *
 * chk_pg_1brd_cd_vplist_init - Initialize cd_vplist according to n_chnl if
 *                              it is less than 96, otherwise, force it to 96.
 *
 * chk_pg_cd_vplist_free - Free the memory space which was dynamically 
 *                         allocated for cd_vplist during chk_pg_cd_vplist_init().
 *
 * chk_pg_cd_period_init - Initialize cd_period to 10ns.
 *
 * chk_pg_file_open - Open an output file for caldiag.
 *
 * chk_pg_file_close - Close the output file opened in chk_pg_file_open().
 * 
 * chk_pg_set_device_driver -
 *                             
 * chk_pg_diamond_init - Calls chk_pg_file_open, system("date"), 
 *                       chk_pg_set_device_driver, w_rt_init_vars,
 *                       chk_pg_cd_vplist_init, chk_pg_cd_period_init,
 *                       w_rt_kalos_init.
 *                             
 * chk_pg_diamond_close - Calls chk_pg_cd_vplist_free, chk_pg_file_close,
 *                        system("date").
 *
 * chk_pg_lvm_vector_to_word - Translates LVM vectors from array of RtMcLvm to
 *                             array of 32-bit words.
 *                             
 **********************************************************************/
extern void chk_pg_pgsetup(void);

#if 0 // commented out by lisa on 3/2/04 since EMU will be different on DPin96 board.
extern void chk_pg_dbmsetup(void);
extern void chk_pg_dbm_packing_x9(UINT *rawdat, UINT *packdat);
extern void chk_pg_dbm_packing_x18(UINT *rawdat, UINT *packdat);
extern void chk_pg_dbm_packing_x36(UINT64 *rawdat, UINT *packdat);
extern void chk_pg_ecrsetup(void);
extern void chk_pg_lvmsetup(UINT omni, UINT emu, RtOxCfgMod ox_mod, 
							RtOxDataWdth data_wdth);
extern void chk_pg_lvmclean(void);
#endif

extern void chk_pg_tgsetup(RtTgFmt f1_expect);
extern void chk_pg_stop_ir_setup(void);
// The following nine lines are added by lisa on 3/2/04
extern std::shared_ptr<UINT> cd_vplist;
extern void chk_pg_cd_vplist_init(void);
extern void chk_pg_1brd_cd_vplist_init(void);
extern void chk_pg_1brd_offset_cd_vplist_init(int boardOffset);
extern void chk_pg_cd_vplist_free(void);
extern void chk_pg_cd_period_init(void);
// extern std::ofstream f_out;
// extern STATUS chk_pg_file_open(void);
// extern void chk_pg_file_close(void);
extern CSCKalosRT* pRT;
extern CSCDPIN96CardImp * pDPIN96;
/*                       
 * This function sets up RA scan on EMU0. Only data width is a variable.
 * It sets:
 * 1. ECR combined mode for both SRAMs of 1 bit/pin.
 * 2. Enable RA, use normal scan mode
 * 3. Scan range: min/max col/row address is all zero
 * 4. Scan direction: increment, fast Y (one row at a time)
 * 5. Scan addr mux: diagonal (16 LSBs are for col addr, 16 MSBs are for row addr)
 * 6. Clear IO FC. IO FC should be updated in scan regardless update reg value,
 *    so set the reg to NO UPDATE to make sure the circuit is correct.
 */
extern void chk_pg_scan_setup(RtOxDataWdth data_wdth);

/**********************************************************************
 * utility functions
 */

#if 0 // commented out by lisa on 3/2/04 since EMU will be different on DPin96 board.
extern UINT chk_pg_read_emu_ram_size(UINT emu, EmuRamId ram);
extern void chk_pg_clear_emu_ram(UINT emu, EmuRamId ram, UINT sAddr, UINT nAddr);
extern BOOL chk_pg_is_valid_emu_config(UINT emu, UINT sram0_size, UINT sram1_size, 
									   UINT dram_size, const char *funcName);
#endif

/**********************************************************************
 *			Readback Routines - Regular
 * --------------------------------------------------------------------
 * Each routine do the following from one Omni:
 *    1. datalog readback resource
 *    2. read actual data by calling RT
 *    3. call dlg_btest
 *    4. increase test counter by INC_LEL1 
 *
 * Functions:
 *
 *   _acml_addr - ANC Accumulator RAM Address Counter
 *   _acml_ovfl - ANC Accumulator RAM Overflow
 *   _acml_ram  - ANC Accumulator RAM
 *
 *   _cg        - Counter Group
 *   _cg_ena    - Counter Group Enable
 *   _cg_idx    - Counter Group Index
 *   _cg_pre    - Counter Group Preset
 *   _cg_cmp    - Counter Group Compare
 *
 *   _pc        - Program Counter (uRAM Address)
 *   _rpt_ctr   - Repeat Counter
 *   _lc        - Loop Counter
 *   _cyc_ctr   - Cycle Counter
 *   _cyc_cmp   - Cycle Compare Register
 *   _ref_pre   - Refresh Preset Register
 *   _ref_add   - Refresh Interrup Address
 *
 *   _flag      - Flag
 *   _flag_en   - Flag Enable Register
 *   _comm      - Communication RAM (test multiple addresses)
 *
 *   _hist_cyc        - History RAM of Cycle Counter (test multiple 
 *                      addresses, same for other resources)
 *   _hist_lc         - History RAM of Loop Counters
 *   _hist_rpt        - History RAM of Repeat Counter
 *   _hist_ref        - History RAM of Refresh Counter (32-bit)
 *   _hist_ref16      - History RAM of Refresh Counter (16 LSBs)
 *   _hist_lvm_addr   - History RAM of LVM Address
 *   _hist_lvm_cyc    - History RAM of LVM Cycle Counter
 *   _hist_match      - History RAM of Match Counter
 *   _hist_pc         - History RAM of uRAM Address
 *   _hist_stack_addr - History RAM of Stack Address
 *   _hist_arm_yes    - History RAM of Arm Yes
 *   _hist_trig_yes   - History RAM of Trigger Yes
 *   _hist_ddut       - History RAM of Dead DUT Register
 *   _hist_fdut       - History RAM of Fail DUT Register
 *   _hist_addr_m     - History RAM of Address M
 *   _hist_addr_n     - History RAM of Address N
 *   _hist_data_m     - History RAM of Data M
 *   _hist_data_n     - History RAM of Data N
 *
 *   _stop_cond    - Stop Condition
 *   _scram_db_out - Databus Readback of Scrambler
 *   _fdut         - DUT Fail Register
 *   _ddut         - Dead DUT Register
 *
 *   _ir_reg       - Interrupt Request Register
 *   _ir_out       - Interrupt Request Output
 *   _bif_local_ir - BIF local interrupt request register
 *
 * Parameters:
 * 
 *   omni      - Which Omni Asic to read from. Only one of OMNI0, OMNI1, ..
 *               OMNI15 can be passed in, not or'ed of them.
 *   exp       - expected data (for UINT64, pass in data should be 
 *               UCONST64(0x112234567)
 *   exp_list  - array of expected data
 *   exp47_32  - 16 MSBs of 48-bit expected data
 *   exp31_0   - 32 LSBs of 48-bit expected data
 *   cg        - which one (or multiple) counter group(s) to readback 
 *               from, use enum RtCg.
 *   lc        - which one (or multiple) loop counter(s) to readback 
 *               from, use enum RtLc.
 *   addr      - RAM address
 *   startaddr - relative start address of the RAM
 *   endaddr   - relative end address of the RAM
 *   scr       - which one (or multiple) scrambler(s) to readback 
 *               from, use enum RtScr.
 *
 **********************************************************************/

/* ANC */
/* lisa  03-02-2004  There is no ANC in Diamond
extern void chk_pg_rdbk_acml_addr(UINT omni, UINT exp);
extern void chk_pg_rdbk_acml_ovfl(UINT omni, BOOL exp);
extern void chk_pg_rdbk_acml_ram (UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
*/

/* Counter Groups */
extern void chk_pg_rdbk_cg(UINT omni, UINT cg, UINT64 exp);
extern void chk_pg_rdbk_cg_ena(UINT omni, UINT cg, UINT64 exp);
extern void chk_pg_rdbk_cg_idx(UINT omni, UINT cg, UINT64 exp);
extern void chk_pg_rdbk_cg_pre(UINT omni, UINT cg, UINT64 exp);
extern void chk_pg_rdbk_cg_cmp(UINT omni, UINT cg, UINT64 exp);

/* Misc. Counters */
extern void chk_pg_rdbk_pc(UINT omni, UINT exp);
extern void chk_pg_rdbk_rpt_ctr(UINT omni, UINT exp);
extern void chk_pg_rdbk_lc(UINT omni, UINT lc, UINT exp);
extern void chk_pg_rdbk_cyc_ctr(UINT omni, UINT exp);
extern void chk_pg_rdbk_cyc_cmp(UINT omni, UINT exp);
extern void chk_pg_rdbk_ref_pre(UINT omni, UINT exp);
extern void chk_pg_rdbk_ref_add(UINT omni, UINT exp);

/* Flags */
extern void chk_pg_rdbk_flag(UINT omni, UINT64 exp);
extern void chk_pg_rdbk_flag_en(UINT omni, UINT64 exp);

/* Communication RAM */
extern void chk_pg_rdbk_comm(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list);

/* History RAM */
extern void chk_pg_rdbk_hist_stop_cntr(UINT omni, UINT exp);
extern void chk_pg_rdbk_hist_cyc(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_lc(UINT omni, UINT lc, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_rpt(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_ref(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_ref16(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_lvm_addr(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_lvm_cyc(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_match(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_pc(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_32bit_or_less(UINT omni, ChkHistPg histPg,
				UINT HW_A_addr, UINT startaddr, UINT endaddr, 
				UINT *exp_list);
extern void chk_pg_rdbk_hist_more_than_32bit(UINT omni, ChkHistPg histPg,
				UINT startaddr, UINT endaddr, UINT64 *exp_list);
extern void chk_pg_rdbk_hist_stack_addr(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_arm_yes(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_trig_yes(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_ddut(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_fdut(UINT omni, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_hist_addr_m(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list);
extern void chk_pg_rdbk_hist_addr_n(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list);
extern void chk_pg_rdbk_hist_data_m(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list);
extern void chk_pg_rdbk_hist_data_n(UINT omni, UINT startaddr, UINT endaddr, UINT64 *exp_list);

/* Stop */
extern void chk_pg_rdbk_stop_cond(UINT omni, UINT exp);

/* Scrambler */
extern void chk_pg_rdbk_scram_db_out(UINT omni, UINT scr, UINT exp47_32, UINT exp31_0);

/* Multi DUT */
extern void chk_pg_rdbk_fdut(UINT omni, UINT exp);
extern void chk_pg_rdbk_ddut(UINT omni, UINT exp);

/* Interrupt Request */
extern void chk_pg_rdbk_ir_reg(UINT omni, UINT exp);
extern void chk_pg_rdbk_ir_out(UINT omni, UINT exp);
extern void chk_pg_rdbk_bif_local_ir(UINT bif, UINT exp);
extern void chk_pg_mask_rdbk_bif_local_ir(UINT bif, UINT exp, UINT mask);

/* BIST Circuit */
extern void chk_pg_rdbk_bist_fail_flg(UINT emu, BOOL exp);
extern void chk_pg_rdbk_bist_fail_data(UINT emu);
extern void chk_pg_rdbk_bist_fail_data_exp(UINT emu, EmuRamData *exp);
extern void chk_pg_rdbk_bist_fail_data_act(UINT emu, EmuRamData *exp);
extern void chk_pg_rdbk_bist_fail_addr(UINT emu, UINT exp);

/* RA */
extern void chk_pg_rdbk_io_fc(UINT emu, UINT *io_list, UINT *exp_list);

// Commented out by lisa on 3/2/04
#if 0  
/* RA Scan */
extern void chk_pg_rdbk_scan_fail_addr_cnt(UINT emu, UINT exp);
extern void chk_pg_rdbk_scan_fail_row_addr(UINT emu, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_scan_fail_col_addr(UINT emu, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_scan_fail_io_cnt(UINT emu, UINT startaddr, UINT endaddr, UINT *exp_list);

/* isX36 - TRUE means data width is x36.
 *         FALSE means data width is not x36 and could be x1, x2, .. x32.
 *         It affects the datalog whether to print only 32 LSBs or also print 4 MSBs. */
extern void chk_pg_rdbk_scan_fail_data(UINT emu, UINT startaddr, UINT endaddr, UINT64 *exp_list, BOOL isX36);
#endif


/**********************************************************************
 *			Readback Routines - Special
 *
 **********************************************************************/

/*
 * dlg_hdr_by_vplist
 * -----------------
 * This function prints the header to appropriate slice window according
 * to the channels in vplist.
 * It handles normal channels only, no utility channels, no channel 
 * groups:
 *     chan 0-47 is slice 0, chan 48-95 is slice 1, etc.
 */
extern STATUS dlg_hdr_by_vplist(int which_hdr, UINT *vplist, const char *fmt, ...);

/* Interrupt Request 
 * this routine is shared by several stop-on-xx tests 
 * isStopOnFail - TRUE for stop-on-fail test, FALSE for other tests */
extern void chk_pg_stop_ir_rdbk(BOOL isStopOnFail);

/* Fail Counters
 * vplist - vplist[0] is number of elements that follow vplist[0],
 *          each rest elem indicates the indivual channels 0-96
 * exp    - expect value for all channels in vplist */
extern void chk_pg_rdbk_fcnt_a(UINT *vplist, UINT exp);
extern void chk_pg_rdbk_fcnt_b(UINT *vplist, UINT exp);

/* TG History Ram
 * vplist - vplist[0] is number of elements that follow vplist[0],
 *          each rest elem indicates the indivual channels 0-96
 * exp_list - per address expect values for all channels in vplist */
extern void chk_pg_rdbk_tg_a_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_tg_b_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_tg_c_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list);
extern void chk_pg_rdbk_tg_d_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list);
/*
 * TG_A_HST_FAIL: bit 0 of exp_list[];
 * TG_B_HST_FAIL: bit 1 of exp_list[];
 * TG_C_HST_FAIL: bit 2 of exp_list[];
 * TG_D_HST_FAIL: bit 3 of exp_list[];
 */
extern void chk_pg_rdbk_tg_hist_fail(UINT *vplist, UINT startaddr, UINT endaddr, UINT *exp_list);
/* TG LFSR
 * vplist - vplist[0] is number of elements that follow vplist[0],
 *          each rest elem indicates the indivual channels 0-96
 * exp_list - expect values for the channels in vplist */
extern void chk_pg_rdbk_LFSR(UINT *vplist, UINT *exp_list);

// Commented out by lisa on 3/2/04
#if 0
/* EMU Sram/Dram content */
extern void chk_pg_rdbk_ecr_emu(UINT emu, EmuRamId ram, UINT sAddr, 
						UINT nAddr, UINT dutWidth, UINT *exp_list);
#endif

/* 
 * MC Hidden Reload Switch Error
 * err - expect value for hidden reload switch error
 */
extern void chk_pg_rdbk_hidden_rld_sw_err(UINT mcfpga, BOOL err);

/* 
 * MC Fail Capture Cycle Counter
 * exp - expect value for the fail cycle counter
 */
extern void chk_pg_rdbk_fc_cyc_cntr(UINT mcfpga, UINT exp);

/* 
 * chk_pg_rdbk_fc_dram 
 * -------------------
 * mcfpga: MCFPGA0, MCFPGA1
 * sAddr: starting physical address of the fail capture DRAM
 * nAddr: total number of physical addresses to read from the 
 *        fail capture DRAM
 * wdth: only RT_MC_BIT_X3 is valid right now
 *       RT_MC_BIT_X4, RT_MC_BIT_X1, RT_MC_BIT_X2 are all invalid
 * exp_list: array of expected fail capture data. The size of the array
 *           should be equal to nAddr.
 *       typedef struct {
 *               uint64_t       dat[3]; // 48-bit channel fail capture data
 *               unsigned long  stil;   // STIL tag
 *       } RtMcFc;
 *       for 3-bit mode, only dat[0] is used.
 */
extern void chk_pg_rdbk_fc_dram(UINT mcfpga, UINT sAddr, UINT nAddr, 
                         RtMcBitMod wdth, RtMcFc *exp_list);


#ifdef __cplusplus
}
#endif

#endif /* cd_pg_DEFINED */
