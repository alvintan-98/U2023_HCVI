/* File Name: rt_mc.cpp 
 */

#include <cstdlib>
#include <cstdio>
#include "rt_pg_internal.h"
#include "rt_mc.h"
#include "rt_i960.h"
//#include "hwconf.h"

#if 0  // Lisa  9/10/2004
static STATUS _rt_ox_set_sram_size_reg(UINT emu);
static STATUS _rt_ox_run_dma_save(UINT emu, RtOxDma *old_data);
static STATUS _rt_ox_run_dma_restore(UINT emu, RtOxDma old_data);
static STATUS _rt_ox_run_dma(UINT emu, RtOxDma data, REAL timeout);
#endif

STATUS rt_mc_reset(UINT emu)
{
	if (!rt_is_valid_emu(TRUE, emu, "rt_mc_reset"))
		return ERROR;

	K2write(emu, R_MC_RST, 1);

	return OK;
}

/* Lisa  9/10/2004 */
#if 0

STATUS rt_ox_set_sram_size_reg(UINT emu)
{
	UINT i;

	if (!rt_is_valid_emu(TRUE, emu, "rt_ox_set_sram_size_reg"))
		return ERROR;

	if (emu == EMU) {
		
		for (i=0; i<n_emu; i++) {
			if (_rt_ox_set_sram_size_reg(EMU0+i) == ERROR)
				return ERROR;
		}
		return OK;

	} else

		return (_rt_ox_set_sram_size_reg(emu));

}

static STATUS _rt_ox_set_sram_size_reg(UINT emu)
{
	UINT size;

	if (NvmSelectSlot(emu-EMU0)) {

		/* As of 1/15/2003, IDROM has only one SRAM size value, 
		   i.e., SRAM0 and SRAM1 have the same size. */
		size = NvmGetEmuRamSize(NV_SRAM0);
		switch (size) {
		case (512*1024):
			K2write(emu, R_OX_SM_SIZE, 0); 
			break;
		case (1024*1024):
			K2write(emu, R_OX_SM_SIZE, 1); 
			break;
		case (2048*1024):
			K2write(emu, R_OX_SM_SIZE, 2); 
			break;
		case (4096*1024):
			K2write(emu, R_OX_SM_SIZE, 3); 
			break;
		default:
			K2write(emu, R_OX_SM_SIZE, 0); 
			rt_print_error("RT_ERROR > _rt_ox_set_sram_size_reg(): SRAM size = %u (0x%x) on slot %u is invalid.", size, size, emu-MCFPGA0);
			break;
		}

		return OK;

	} else {

		rt_print_error("RT_ERROR > _rt_ox_set_sram_size_reg(): slot can not be selected.");
		return ERROR;

	}
}

STATUS rt_ox_get_sram_size_reg(UINT emu, UINT *val)
{
	if (!rt_is_valid_emu(FALSE, emu, "rt_ox_get_sram_size_reg"))
		return ERROR;
	if (rt_is_null_pointer(val, "val", "rt_ox_get_sram_size_reg")) 
		return ERROR;

	*val = K2read(emu, R_OX_SM_SIZE);

	return OK;
}

#endif

/**********
 * DRAM
 **********/

/**********
 * SRAM and DRAM
 **********/

#if 0 // Lisa   9/10/2004
static BOOL _valid_dma_cfg_one_emu(UINT emu, RtOxDmaCfg cfg, const char *funcName)
{
	RtOxCfgMod ox_mod;
	UINT cfg_max;

	rt_ox_get_mod(emu, &ox_mod);
	switch(ox_mod) {
	case RT_OX_COMB:
		cfg_max = RT_OX_COMB_E0E1S0S1;
		break;
	case RT_OX_BGND_LD:
		cfg_max = RT_OX_BGND_LD_E0E1S1;
		break;
	case RT_OX_MIX:
		cfg_max = RT_OX_MIX_E0E1S1;
		break;
	default:
		rt_print_error("RT_ERROR>_valid_dma_cfg_one_emu(): should never be here");
		break;
	}

	if (!rt_is_valid_value((UINT) cfg, cfg_max, "cfg", funcName))
		return FALSE;

	return TRUE;
}

static BOOL _rt_is_valid_dma_cfg(UINT emu, RtOxDmaCfg cfg, const char *funcName)
{
	UINT i;

	if (emu != EMU)
		return _valid_dma_cfg_one_emu(emu, cfg, funcName);
	
	for (i = 0; i < n_emu; i++) {
		if (!_valid_dma_cfg_one_emu(EMU0+i, cfg, funcName))
			return FALSE;
	}

	return TRUE;
}

STATUS rt_ox_set_dma_cfg(UINT emu, RtOxDmaCfg cfg)
{
	if (!rt_is_valid_emu(TRUE, emu, "rt_ox_set_dma_cfg"))
		return ERROR;
	if (!_rt_is_valid_dma_cfg(emu, cfg, "rt_ox_set_dma_cfg"))
		return ERROR;

	K2write(emu, R_OX_CONF, cfg);

	return OK;
}

STATUS rt_ox_get_dma_cfg(UINT emu, RtOxDmaCfg *cfg)
{
	if (!rt_is_valid_emu(FALSE, emu, "rt_ox_get_dma_cfg"))
		return ERROR;
	if (rt_is_null_pointer(cfg, "cfg", "rt_ox_get_dma_cfg")) 
		return ERROR;

	*cfg = K2read(emu, R_OX_CONF);

	return OK;
}

#endif  // Lisa  9/10/2004

#if 0 // Lisa   9/10/2004
STATUS rt_ox_start_dma(UINT emu, REAL timeout)
{
	BOOL busy;

	if (!rt_is_valid_emu(TRUE, emu, "rt_ox_start_dma"))
		return ERROR;

	rt_ox_get_sram_stat(emu, &busy);
	if (busy) {
		rt_print_error("RT_ERROR > rt_ox_start_dma(): SRAM(s) is/are already busy before func call.");
		return ERROR;
	}
	rt_ox_get_dram_stat(emu, &busy);
	if (busy) {
		rt_print_error("RT_ERROR > rt_ox_start_dma(): DRAM(s) is/are already busy before func call.");
		return ERROR;
	}

	K2write(emu, R_OX_DMA_STRT, 1); /* value 1 or 0 are all fine */

	if (rt_ox_wait_dram(emu, timeout) == ERROR)
		return ERROR;
	if (rt_ox_wait_sram(emu, timeout) == ERROR)
		return ERROR;

	return OK;
}


STATUS rt_ox_run_dma(UINT emu, RtOxDma data, BOOL restore, REAL timeout)
{
	UINT i;
	RtOxDma *old_data;
	REAL new_timeout;
	STATUS ret_val=OK;
	
	if (!restore) /* do not need to save and restore */

		return (_rt_ox_run_dma(emu, data, timeout));
	
	else { /* need to save and restore */
	
		/* save old values */
		if (emu == EMU) {

			old_data = (RtOxDma *)calloc(n_emu, sizeof(RtOxDma));
			for (i=0; i<n_emu; i++) {
				if (_rt_ox_run_dma_save(EMU0+i, old_data+i) == ERROR) {
					free (old_data);
					return ERROR;
				}
			}

		} else {

			old_data = (RtOxDma *)calloc(1, sizeof(RtOxDma));
			if (_rt_ox_run_dma_save(emu, old_data) == ERROR) {
				free (old_data);
				return ERROR;
			}
		
		}

		if (timeout >= 0.0)  /* run DMA using timeout */
			new_timeout = timeout;
		else  /* run DMA forcing timeout to 0.0 */
			new_timeout = 0.0; 

		if (_rt_ox_run_dma(emu, data, new_timeout) == ERROR) 
			ret_val = ERROR;

		/* restore old values */
		if (emu == EMU) {

			for (i=0; i<n_emu; i++) {
		
				if (_rt_ox_run_dma_restore(EMU0+i, *(old_data+i)) == ERROR) 
					ret_val = ERROR;
		
			} 
			
		} else {

			if (_rt_ox_run_dma_restore(emu, *old_data) == ERROR)
				ret_val = ERROR;
			
		}

		free (old_data);
		return ret_val;

	} /* end of save, run dma, restore */

}


static STATUS _rt_ox_run_dma_save(UINT emu, RtOxDma *old_data)
{
	if (rt_ox_get_sram_mod(emu, EMU_SRAM0, &(old_data->sram0_mod)) == ERROR)
		return ERROR;
	if (rt_ox_get_sram_mod(emu, EMU_SRAM1, &(old_data->sram1_mod)) == ERROR)
		return ERROR;
	if (rt_ox_get_mod(emu, &(old_data->emu_mod)) == ERROR)
		return ERROR;
	if (rt_ox_get_dma_cfg(emu, &(old_data->dma_cfg)) == ERROR)
		return ERROR;

	return OK;
}


static STATUS _rt_ox_run_dma_restore(UINT emu, RtOxDma old_data)
{
	if (rt_ox_set_sram_mod(emu, EMU_SRAM0, old_data.sram0_mod) == ERROR)
		return ERROR;
	if (rt_ox_set_sram_mod(emu, EMU_SRAM1, old_data.sram1_mod) == ERROR)
		return ERROR;
	if (rt_ox_set_mod(emu, old_data.emu_mod) == ERROR)
		return ERROR;
	if (rt_ox_set_dma_cfg(emu, old_data.dma_cfg) == ERROR)
		return ERROR;

	return OK;
}


static STATUS _rt_ox_run_dma(UINT emu, RtOxDma data, REAL timeout)
{
	if (rt_ox_set_sram_mod(emu, EMU_SRAM0, data.sram0_mod) == ERROR)
		return ERROR;
	if (rt_ox_set_sram_mod(emu, EMU_SRAM1, data.sram1_mod) == ERROR)
		return ERROR;
	if (rt_ox_set_mod(emu, data.emu_mod) == ERROR)
		return ERROR;
	if (rt_ox_set_dma_cfg(emu, data.dma_cfg) == ERROR)
		return ERROR;
	if (rt_ox_set_dram_addr_min(emu, data.dram_addr) == ERROR)
		return ERROR;
	if (rt_ox_set_sram_addr_min(emu, data.sram_addr) == ERROR)
		return ERROR;
	if (rt_ox_set_dma_dpth(emu, data.size) == ERROR)
		return ERROR;
	if (rt_ox_start_dma(emu, timeout) == ERROR)
		return ERROR;

	return OK;
}


STATUS rt_ox_run_dma_dir(UINT emu, RtOxDma data, BOOL sm2dm, REAL timeout)
{
	if (sm2dm)  /* DMA transfer is from SRAM to DRAM. */
		data.sram0_mod = RT_EMU_MOD_ECR;
	else   /* DMA transfer is from DRAM to SRAM. */
		data.sram0_mod = RT_EMU_MOD_DBM;

	data.sram1_mod = data.sram0_mod;
	data.emu_mod = RT_OX_COMB;

	return (rt_ox_run_dma(emu, data, TRUE, timeout));
}

#endif  // Lisa   9/10/2004

#define BUF_SIZE  100
#define MASK_48BIT  UCONST64(0xffffffffffff)
#define MASK_RPT 0xfff
#define MASK_FTSET 0xff
#define MASK_STIL 0x7fff

