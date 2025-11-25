/**********************************************************************
 *  File:       rt_mc.h
 *  Purpose:    This interface defines run time functions for Kalos II 
 *              Onyx chips.
 *  Document:   VSS$/Kalos2/Doc/rt_pg.fm
 **********************************************************************/

#ifndef rt_ox_DEFINED
#define rt_ox_DEFINED

#include "system/include/rtlib/rt_common.h"
#include "system/include/rtlib/ktypes_64.h"

#ifdef __cplusplus
extern "C" {
#endif

#if 0  // Lisa  9/10/2004

/********************************************************************
 **     Part I - Types and Constants                               **
 ********************************************************************/

/*
 * EMU
 * ---
 * RtOxCfgMod   -- EMU level mode: combined, background reload and mixed
 * RtOxEdg      -- EMU edge mode: edges per cycle that EMU can provide to OMNI
 * RtOxDataWdth -- SRAM data width
 * RtOxDmaCfg   -- Which SRAM will do DMA with DRAM
 * RtOxDma      -- DMA setting before start the operation
 */

typedef enum {
	RT_OX_COMB    = 0,
	RT_OX_BGND_LD = 1,
	RT_OX_MIX     = 2
} RtOxCfgMod;

#define RT_OX_EMU_ODD  2000 /* all odd EMUs controlled by one ETX */

typedef enum {
	RT_OX_EDG_X1 = 0,
	RT_OX_EDG_X2 = 1
} RtOxEdg;

typedef enum {
	RT_OX_ECR_X1   = 0,
	RT_OX_ECR_X2   = 1,
	RT_OX_ECR_X4   = 2,
	RT_OX_ECR_X8   = 3,
	RT_OX_ECR_X9   = 4,
	RT_OX_ECR_X16  = 5,
	RT_OX_ECR_X18  = 6,
	RT_OX_ECR_X32  = 7,
	RT_OX_ECR_X36  = 8,
	RT_OX_ECR_X48  = 9,
	RT_OX_ECR_X64  = 10,
	RT_OX_ECR_X72  = 11,
	RT_OX_ECR_X96  = 12,
	RT_OX_ECR_X192 = 13,
	RT_OX_DBM_X1   = RT_OX_ECR_X1,
	RT_OX_DBM_X2   = RT_OX_ECR_X2,
	RT_OX_DBM_X4   = RT_OX_ECR_X4,
	RT_OX_DBM_X8   = RT_OX_ECR_X8,
	RT_OX_DBM_X9   = RT_OX_ECR_X9,
	RT_OX_DBM_X16  = RT_OX_ECR_X16,
	RT_OX_DBM_X18  = RT_OX_ECR_X18,
	RT_OX_DBM_X32  = RT_OX_ECR_X32,
	RT_OX_DBM_X36  = RT_OX_ECR_X36,
	RT_OX_DBM_X64  = RT_OX_ECR_X64,
	RT_OX_DBM_X72  = RT_OX_ECR_X72,
	RT_OX_LVM_96X1 = RT_OX_ECR_X1,
	RT_OX_LVM_96X2 = RT_OX_ECR_X2,
	RT_OX_LVM_48X1 = RT_OX_ECR_X4,
	RT_OX_LVM_48X2 = RT_OX_ECR_X8
} RtOxDataWdth;

typedef enum {
	RT_OX_BGND_LD_E0S0      = 0, // Partitioned Mode, SRAM0 of EMU0
	RT_OX_BGND_LD_E0S1      = 1, // Partitioned Mode, SRAM1 of EMU0
	RT_OX_BGND_LD_E1S0      = 2, // Partitioned Mode, SRAM0 of EMU1
	RT_OX_BGND_LD_E1S1      = 3, // Partitioned Mode, SRAM1 of EMU1
	RT_OX_BGND_LD_E0E1S0    = 4, // Partitioned Mode, SRAM0 of both EMUs
	RT_OX_BGND_LD_E0S0_E1S1 = 5, // Partitioned Mode, SRAM0 of EMU0 and SRAM1 of EMU1
	RT_OX_BGND_LD_E0S1_E1S0 = 6, // Partitioned Mode, SRAM1 of EMU0 and SRAM0 of EMU1
	RT_OX_BGND_LD_E0E1S1    = 7, // Partitioned Mode, SRAM1 of both EMUs
	RT_OX_MIX_E0E1S0    = RT_OX_BGND_LD_E0S0, // Complex Mode, SRAM0 of both EMUs
	RT_OX_MIX_E0E1S1    = RT_OX_BGND_LD_E0S1, // Complex Mode, SRAM1 of both EMUs
	RT_OX_COMB_E0S0S1   = RT_OX_BGND_LD_E0S0, // Combined Mode, SRAM0+SRAM1 of EMU0
	RT_OX_COMB_E1S0S1   = RT_OX_BGND_LD_E0S1, // Combined Mode, SRAM0+SRAM1 of EMU1
	RT_OX_COMB_E0E1S0S1 = RT_OX_BGND_LD_E1S0  // Combined Mode, SRAM0+SRAM1 of both EMUs
} RtOxDmaCfg; 

typedef struct {
	RtEmuMod    sram0_mod;
    RtEmuMod    sram1_mod;
/* emu_mod has to be set BEFORE dma_cfg! */
	RtOxCfgMod emu_mod;   // together with dma_cfg determine which SRAM to work with DRAM
	RtOxDmaCfg dma_cfg;
	UINT       dram_addr; // DRAM start address
	UINT       sram_addr; // DRAM start address
	UINT       size;      // dma depth
} RtOxDma;

/*
 * LVM mode
 * --------
 */
#define PHY2LGC_ADD_MAX 4

typedef struct {
	UINT64 dat[PHY2LGC_ADD_MAX];
	UINT   rpt[PHY2LGC_ADD_MAX];
	UINT   tset[PHY2LGC_ADD_MAX];
	UINT   fset[PHY2LGC_ADD_MAX];
	BOOL   stv[PHY2LGC_ADD_MAX];
	BOOL   scop[PHY2LGC_ADD_MAX];
	BOOL   ignf[PHY2LGC_ADD_MAX];
} RtOxLvm;

/*
 * BIST
 * ----
 * RtOxBistMod  -- BIST mode
 * RtOxBistShft -- BIST shift mode
 * RtOxBist     -- BIST setting before start the process
 * RtOxBistFail -- BIST readback data after the process
 */

typedef enum {
	RT_OX_BIST_RD    = 0,
	RT_OX_BIST_WR    = 1
} RtOxBistMod;

typedef struct {
	EmuRamData   dat_1st; /* nine UINT */
	RtOxBistMod  mod;
	BOOL shft;
	BOOL inv;
	UINT startaddr; /* for SRAM, bank 0 and bank 1 comprise a whole addr space */
	UINT endaddr;
} RtOxBist;

typedef struct {
	UINT addr;
	EmuRamData exp;
	EmuRamData act;
} RtOxBistFail;

/*
 * RA - RFC, CFC, TFC, SFC
 * -----------------------
 * RtOxRaAddr   -- RA address
 * RtOxUpdtMod  -- RA update mode
 * RtOxFailCntr -- RA fail counter (count/overflow)
 */
#define RT_OX_RFC_N_SCTR	S_OX_RA_RFC_ADD_ACTV  // number of RFC or SFC sectors
#define RT_OX_CFC_N_SCTR	S_OX_RA_CFC_ADD_ACTV  // number of CFC sectors

enum RtOxRaAddr {
	RT_OX_ADDR_COL = 0,
	RT_OX_ADDR_ROW = 16,
	RT_OX_ADDR_LO  = 32,
	RT_OX_ADDR_HI  = 33
};

typedef enum {
	RT_OX_UPDT_NO  = 0, // no change
	RT_OX_UPDT_DEC = 1, // decrement
	RT_OX_UPDT_INC = 2  // increment
} RtOxUpdtMod;

typedef struct {
	UINT cntr;   // RFC: bit[7:0], CFC: bit[7:0], SFC: bit[16:0]
	BOOL ovflow; // RFC: bit[8],   CFC: bit[8],   SFC: bit[17]
} RtOxFailCntr;

/*
 * RA - SCAN
 * ---------
 * RtOxScanMod -- RA scan mode
 */

typedef enum {
	RT_OX_SCAN_NORM  = 0, // OX_RA_CLR_SET_EN[0]=0
	RT_OX_SCAN_CLEAR = 1, // OX_RA_CLR_SET_EN[0]=1, OX_RA_CLR_SET_EN[1]=0
	RT_OX_SCAN_SET   = 2  // OX_RA_CLR_SET_EN[0]=0, OX_RA_CLR_SET_EN[1]=1
} RtOxScanMod;

#endif  // Lisa  9/10/2004

/********************************************************************
 **     Part II - External Function Declarations                   **
 ********************************************************************/

/*
 * EMU
 * ---
 */
extern STATUS rt_mc_reset(UINT emu); // no waiting time is needed; reset only register based reg/mem
/*
 * SRAM
 * ----
 */

#if 0 // Lisa  9/10/2004
extern STATUS rt_ox_set_sram_size_reg(UINT emu);
extern STATUS rt_ox_get_sram_size_reg(UINT emu, UINT *val);
#endif

/*
 * DRAM
 * ----
 */
/*
 * SRAM and DRAM
 * -------------
 */

extern STATUS rt_ox_start_sram_clear(UINT emu, REAL timeout);
extern STATUS rt_ox_start_dram_clear(UINT emu, REAL timeout);

/* 1. wait until finish
 * 2. func behaves the same when ram=EMU_SRAM0/EMU_SRAM1/EMU_SRAM */
extern STATUS rt_ox_clear_emu_ram(UINT emu, EmuRamId ram, UINT startaddr, UINT endaddr);

#if 0 // Lisa  9/10/2004
extern STATUS rt_ox_set_dma_cfg(UINT emu, RtOxDmaCfg cfg); // need to set OX_MEM_MOD (rt_ox_set_mod()) first!
extern STATUS rt_ox_get_dma_cfg(UINT emu, RtOxDmaCfg *cfg);
#endif
#if 0 // Lisa  9/10/2004
extern STATUS rt_ox_start_dma(UINT emu, REAL timeout);

/* helper func that combines all other dma individual set functions */
extern STATUS rt_ox_run_dma(UINT emu, RtOxDma data, BOOL restore, REAL timeout);
/* special function for software group */
extern STATUS rt_ox_run_dma_dir(UINT emu, RtOxDma data, BOOL sm2dm, REAL timeout);
#endif 
/*
 * BIST
 * ----
 * SRAM BIST address is combined address space for SRAM0 and SRAM1,
 * i.e. to test SRAM0, start address = 0 and end address = sram0_size - 1,
 * to test SRAM1, start address = sram0_size and end address = (sram0_size + sram1_size - 1)
 */

extern STATUS rt_ox_set_bist_mod(UINT emu, RtOxBistMod mod);
extern STATUS rt_ox_get_bist_mod(UINT emu, RtOxBistMod *mod);
extern STATUS rt_ox_set_bist_data(UINT emu, EmuRamData data);
extern STATUS rt_ox_get_bist_data(UINT emu, EmuRamData *data);
extern STATUS rt_ox_set_bist_shft_en(UINT emu, BOOL shft); 
extern STATUS rt_ox_get_bist_shft_en(UINT emu, BOOL *shft);
extern STATUS rt_ox_set_bist_carry_inv(UINT emu, BOOL inv); 
extern STATUS rt_ox_get_bist_carry_inv(UINT emu, BOOL *inv);
extern STATUS rt_ox_set_sram_bist(UINT emu, RtOxBist data);
extern STATUS rt_ox_get_sram_bist(UINT emu, RtOxBist *data);
extern STATUS rt_ox_set_dram_bist(UINT emu, RtOxBist data);
extern STATUS rt_ox_get_dram_bist(UINT emu, RtOxBist *data);

extern STATUS rt_ox_start_sram_bist(UINT emu, REAL timeout);
extern STATUS rt_ox_start_dram_bist(UINT emu, REAL timeout);

extern STATUS rt_ox_get_bist_fail_flag(UINT emu, BOOL *fail);
extern STATUS rt_ox_get_bist_fail_addr(UINT emu, UINT *addr);
extern STATUS rt_ox_get_bist_fail_data_exp(UINT emu, EmuRamData *data); 
extern STATUS rt_ox_get_bist_fail_data_act(UINT emu, EmuRamData *data); 
extern STATUS rt_ox_get_bist_fail(UINT emu, RtOxBistFail *data);

/*
 * LVM
 * ---
 */

extern STATUS rt_ox_load_lvm_ram(UINT emu, EmuRamId ram, UINT addr, RtOxDataWdth wdth, 
					RtOxLvm *pLvm, UINT patSize, UINT fillSize);
extern STATUS rt_ox_load_lvm(UINT emu, EmuRamId ram, UINT addr, RtOxDataWdth wdth, 
					RtOxLvm lvm);

// Added by Lisa  9/14/2004
/*
 * Loads LVM data into SRAM or DRAM for multiple physical locations.
 *
 * emu: MCFPGA0, MCFPGA1, MCFPGA
 *
 * ram: EMU_SRAM0, EMU_SRAM1, EMU_DRAM
 *
 * addr: starting physical address of the ram in terms of 256-bit wide
 *
 * wdth: RT_MC_BIT_X3, RT_MC_BIT_X4, RT_MC_BIT_X1, RT_MC_BIT_X2
 *
 * xorMod: normally we use 0 
 *
 * pLvm: 
 *       typedef struct {
 *               uint64_t       dat[4]; // 48-bit data
 *               unsigned long  rpt;
 *               unsigned long  tset;
 *               unsigned long  fset;
 *               unsigned long  stil;
 *               BOOL           stv;
 *               BOOL           scop;
 *               BOOL           ignf;
 *               BOOL           fc_start;
 *               BOOL           fc_end;
 *       } RtMcLvm;
 *
 *       for 3-bit mode, only dat[0], dat[1], dat[2] are used;
 *       for 4-bit mode, all dat[0] to dat[3] are used;
 *       for 1-bit mode, only dat[0] is used;
 *       for 2-bit mode, only dat[0] and dat[1] are used;
 *
 * vecSize: total number of elements in *pLvm. That is, total number
 *          of vectors to be written into ram.
 *
 * fillSize: total number of vectors to write in ram. If fillSize
 *           is greater than vecSize, then the image in pLvm is
 *           replicated until totally "fillSize" number of vectors
 *           are written.
 */
/*
 * DBM
 * ---
 */

extern STATUS rt_ox_load_dbm_ram(UINT emu, EmuRamId ram, UINT dutWidth, UINT sAddr, 
					UINT *pDbm, UINT patSize, UINT fillSize);
/*
 * Loads one LVM vector.
 */
extern STATUS rt_ox_load_dbm(UINT emu, EmuRamId ram, UINT dutWidth, UINT sAddr, 
					UINT *pDbm);

/*
 * RA
 * --
 */

extern STATUS rt_ox_set_ox_io_mux(UINT emu, UINT *bitlist, UINT *datalist);
extern STATUS rt_ox_get_ox_io_mux(UINT emu, UINT *bitlist, UINT *datalist);
extern STATUS rt_ox_set_io_compress(UINT emu, UINT *bitlist, UINT64 *datalist);
extern STATUS rt_ox_get_io_compress(UINT emu, UINT *bitlist, UINT64 *datalist);
extern STATUS rt_ox_set_ra_en(UINT emu, BOOL ra_en);
extern STATUS rt_ox_get_ra_en(UINT emu, BOOL *ra_en);
extern STATUS rt_ox_get_ra_fcnt_clear_stat(UINT emu, BOOL *busy);
extern STATUS rt_ox_start_ra_fcnt_clear(UINT emu, REAL timeout); 
extern STATUS rt_ox_get_sfc(UINT emu, UINT *sectorlist, UINT startaddr, UINT endaddr, RtOxFailCntr *datalist);
extern STATUS rt_ox_set_sid_addr_mux(UINT emu, UINT *bitlist, UINT *datalist); /* datalist: RtOxRaAddr */
extern STATUS rt_ox_get_sid_addr_mux(UINT emu, UINT *bitlist, UINT *datalist);
extern STATUS rt_ox_set_sid_ram(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_get_sid_ram(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_get_io_fc(UINT emu, UINT *iolist, UINT *datalist);
extern STATUS rt_ox_clear_io_fc(UINT emu);
extern STATUS rt_ox_set_updt_mod(UINT emu, RtOxUpdtMod mod);
extern STATUS rt_ox_get_updt_mod(UINT emu, RtOxUpdtMod *mod);

/*
 * RA - CFC
 * --------
 * "iolist" takes values from 0 to 35.
 */

extern STATUS rt_ox_get_cfc(UINT emu, UINT *iolist, UINT startaddr, UINT endaddr, RtOxFailCntr *datalist);
extern STATUS rt_ox_set_cfc_addr_mux(UINT emu, UINT *bitlist, UINT *datalist);
extern STATUS rt_ox_get_cfc_addr_mux(UINT emu, UINT *bitlist, UINT *datalist);
extern STATUS rt_ox_set_cfc_addr_mask(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_get_cfc_addr_mask(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_set_cfc_addr_allc(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_get_cfc_addr_allc(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_set_cfc_actv_addr(UINT emu, UINT *iolist, UINT *datalist);
extern STATUS rt_ox_get_cfc_actv_addr(UINT emu, UINT *iolist, UINT *datalist);
extern STATUS rt_ox_set_cfc_bit_sel_mux(UINT emu, UINT *iolist, UINT *datalist);
extern STATUS rt_ox_get_cfc_bit_sel_mux(UINT emu, UINT *iolist, UINT *datalist);

/*
 * RA - RFC
 * --------
 * "sectorlist" takes values ranging from 0 to 3.
 */

extern STATUS rt_ox_get_rfc(UINT emu, UINT *sectorlist, UINT startaddr, UINT endaddr, RtOxFailCntr *datalist);
extern STATUS rt_ox_set_rfc_addr_mux(UINT emu, UINT *bitlist, UINT *datalist);
extern STATUS rt_ox_get_rfc_addr_mux(UINT emu, UINT *bitlist, UINT *datalist);
extern STATUS rt_ox_set_rfc_addr_mask(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_get_rfc_addr_mask(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_set_rfc_addr_allc(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_get_rfc_addr_allc(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist);
extern STATUS rt_ox_set_rfc_actv_addr(UINT emu, UINT *sectorlist, UINT *datalist);
extern STATUS rt_ox_get_rfc_actv_addr(UINT emu, UINT *sectorlist, UINT *datalist);
extern STATUS rt_ox_set_rfc_bit_sel(UINT emu, UINT *sectorlist, UINT64 *datalist);
extern STATUS rt_ox_get_rfc_bit_sel(UINT emu, UINT *sectorlist, UINT64 *datalist);

/*
 * RA - SCAN
 * ---------
 */

extern STATUS rt_ox_set_scan_mod(UINT emu, RtOxScanMod mod);
extern STATUS rt_ox_get_scan_mod(UINT emu, RtOxScanMod *mod);
extern STATUS rt_ox_set_scan_row_addr_min(UINT emu, UINT addr);
extern STATUS rt_ox_get_scan_row_addr_min(UINT emu, UINT *addr);
extern STATUS rt_ox_set_scan_row_addr_max(UINT emu, UINT addr);
extern STATUS rt_ox_get_scan_row_addr_max(UINT emu, UINT *addr);
extern STATUS rt_ox_set_scan_col_addr_min(UINT emu, UINT addr);
extern STATUS rt_ox_get_scan_col_addr_min(UINT emu, UINT *addr);
extern STATUS rt_ox_set_scan_col_addr_max(UINT emu, UINT addr);
extern STATUS rt_ox_get_scan_col_addr_max(UINT emu, UINT *addr);
extern STATUS rt_ox_set_scan_dir_dec(UINT emu, BOOL dec);
extern STATUS rt_ox_get_scan_dir_dec(UINT emu, BOOL *dec);
extern STATUS rt_ox_set_scan_dir_fast_col(UINT emu, BOOL fast_col);
extern STATUS rt_ox_get_scan_dir_fast_col(UINT emu, BOOL *fast_col);
extern STATUS rt_ox_set_scan_addr_mux(UINT emu, UINT *bitlist, UINT *datalist); // datalist: RtOxRaAddr
extern STATUS rt_ox_get_scan_addr_mux(UINT emu, UINT *bitlist, UINT *datalist);
extern STATUS rt_ox_set_scan_clr_set_data(UINT emu, UINT64 val);
extern STATUS rt_ox_get_scan_clr_set_data(UINT emu, UINT64 *val);

extern STATUS rt_ox_get_scan_stat(UINT emu, BOOL *busy);
extern STATUS rt_ox_start_scan(UINT emu, REAL timeout);

extern STATUS rt_ox_get_scan_fail_overflow(UINT emu, BOOL *ovflow);
extern STATUS rt_ox_get_scan_fail_addr_cnt(UINT emu, UINT *val); // totalfail address count
extern STATUS rt_ox_get_scan_fail_row_addr(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist); // row fail addresses
extern STATUS rt_ox_get_scan_fail_col_addr(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist); // column fail addresses
extern STATUS rt_ox_get_scan_fail_cnt(UINT emu, UINT startaddr, UINT endaddr, UINT *datalist); // total fails per fail address
extern STATUS rt_ox_get_scan_fail_data(UINT emu, UINT startaddr, UINT endaddr, UINT64 *datalist); // IO fails per fail address

#ifdef __cplusplus
}
#endif

#endif /* rt_ox_DEFINED */
