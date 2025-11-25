/**********************************************************************
 *  Module:     rt_pg_internal.c
 *  Author:     Lan Hu, Lisa Xiang
 *              Created on 5/16/2001
 *  	        Copyright 2001, Credence Systems Corp.
 *  Purpose:    This file implements Kalos 2 functions in 
 *              rt_pg_internal.h
 *
 **********************************************************************/

#include <string.h>
#include "rt_pg_internal.h"
#include "rt_system.h"
#include "stdio.h"
#include "rt_i960.h"

/*********************************************************************
 *         Public Function Implementation
 *********************************************************************/

/*
 * rt_is_valid_omni
 * ----------------
 */

BOOL rt_is_valid_omni(BOOL isSetFunc, UINT omni, const char *funcName)
{
	BOOL valid;

	if (isSetFunc)
		valid = ((omni >= OMNI0) && (omni <= OMNI_MAX)) || (omni == OMNI);
	else
		valid = (omni >= OMNI0) && (omni <= OMNI_MAX);

	if (!valid) {
		printf("RT_ERROR > %s(): omni = %u (0x%x) invalid\n", 
			funcName, omni, omni); 
		return (FALSE); 
	}
	return (TRUE);
}

/*
 * rt_is_valid_emu
 * rt_is_valid_emu_odd
 * -------------------
 */

BOOL rt_is_valid_emu(BOOL isSetFunc, UINT emu, const char *funcName)
{
	BOOL valid;

	if (isSetFunc)
		valid = ((emu >= MCFPGA0) && (emu <= MCFPGA_MAX)) || (emu == MCFPGA);
	else
		valid = (emu >= MCFPGA0) && (emu <= MCFPGA_MAX);

	if (!valid) {
		printf("RT_ERROR > %s(): emu = %u (0x%x) invalid\n", 
			funcName, emu, emu);  
		return (FALSE);
	}
	return (TRUE);
}
/*
 * rt_is_null_pointer
 * ------------------
 */

BOOL rt_is_null_pointer(const UINT *ptr, const char *ptrName, 
				const char *funcName)
{
	if (ptr == NULL) {
		printf("RT_ERROR > %s(): %s is NULL pointer\n", funcName, 
			ptrName);
		return (TRUE);
	}
	return (FALSE);
}

/*
 * rt_is_valid_value
 * -----------------
 */

BOOL rt_is_valid_value(UINT val, UINT maxVal, 
				const char *valName, const char *funcName)
{
	if (val > maxVal) {
		printf("RT_ERROR > %s(): %s = %u (0x%x) is an invalid value\n", 
			funcName, valName, val, val);  
		return (FALSE);
	}
	return (TRUE);
}

/*
 * rt_is_valid_value64
 * -------------------
 */

BOOL rt_is_valid_value64(UINT64 val, UINT64 maxVal, 
				const char *valName, const char *funcName)
{
	UINT msb = val >> 32;
	UINT lsb = (UINT) val;

	if (val > maxVal) {
		if (msb == 0)
			printf("RT_ERROR > %s(): %s = %u (0x%x) is an invalid value\n", 
				funcName, valName, lsb, lsb);     
		else
			printf("RT_ERROR > %s(): %s = 0x%x%x is an invalid value\n", 
				funcName, valName, msb, lsb);    
		return (FALSE);
	}
	return (TRUE);
}
/*
 * rt_is_valid_chnl (can be normal channel or utility channel)
 * ----------------
 */

BOOL 
rt_is_valid_chnl(UINT val, const char *listName, const char *funcName)
{
	if (val<n_chnl || (val>=RT_VP_UTIL_0 && val<RT_VP_UTIL_0+n_utchnl))
		return TRUE;

	printf("RT_ERROR > %s(): invalid channel %u in %s\n", 
		funcName, val, listName); 
	return FALSE;
}

/*
 * rt_is_valid_ram_offsets
 * -----------------------
 */

BOOL rt_is_valid_ram_offsets(UINT startaddr, UINT endaddr, UINT size,
			const char *funcName)
{
	if (endaddr >= size) {
		printf("RT_ERROR > %s(): endaddr = %u (0x%x) exceeds max\n", 
			funcName, endaddr, endaddr); 
		return (FALSE);
	}
	if (startaddr > endaddr) {
		printf("RT_ERROR > %s(): startaddr exceeds endaddr\n", 
			funcName);
		return (FALSE);
	}
	return (TRUE);
}

#if 0 // We might port these two functions to caldiag960?

/*
 * rt_is_valid_emu_addr
 * --------------------
 */

BOOL rt_is_valid_emu_addr(UINT emu, EmuRamId ram, UINT addr, 
						  const char *addrName, const char *funcName)
{
	UINT i;

	if (emu == EMU) {

		for (i=0; i<n_emu; i++)
			if (!_rt_is_valid_emu_addr(EMU0+i, ram, addr, addrName, funcName))
				return FALSE;
		return TRUE;

	} else 
		return (_rt_is_valid_emu_addr(emu, ram, addr, addrName, funcName));
}

/*
 * _rt_is_valid_emu_addr
 * ---------------------
 * Check for one EMU only. 
 */
static BOOL _rt_is_valid_emu_addr(UINT emu, EmuRamId ram, UINT addr, 
						  const char *addrName, const char *funcName)
{
	UINT ram_size;
	char ram_name[20];

	if (!rt_is_valid_emu(FALSE, emu, "_rt_is_valid_emu_addr"))
		return FALSE;

	if (!NvmSelectSlot(emu-EMU0)) {
		printf("RT_ERROR > %s(): _rt_is_valid_emu_addr(): slot can not be selected.",
			funcName);
		return FALSE;
	}

	switch (ram) {
	case EMU_SRAM0:
		ram_size = NvmGetEmuRamSize(NV_SRAM0);
		strcpy(ram_name, "SRAM0");
		break;
	case EMU_SRAM1:
		ram_size = NvmGetEmuRamSize(NV_SRAM1);
		strcpy(ram_name, "SRAM1");
		break;
	case EMU_SRAM:
		ram_size = NvmGetEmuRamSize(NV_SRAM0) + NvmGetEmuRamSize(NV_SRAM1);
		strcpy(ram_name, "SRAM");
		break;
	case EMU_DRAM:
		ram_size = NvmGetEmuRamSize(NV_DRAM);
		strcpy(ram_name, "DRAM");
		break;
	default:
		printf("RT_ERROR > _rt_is_valid_emu_addr(): invalid ram value (%s=0x%x=%u) passed by %s",
			ram_name, ram_size, ram_size, funcName);
		return FALSE;
	}

	if (addr < ram_size)
		return TRUE;

	printf("RT_ERROR > %s(): invalid %s address (%s=0x%x=%u while %s size of EMU%u=0x%x=%u)",
		funcName, ram_name, addrName, addr, addr, ram_name, emu-EMU0, ram_size, ram_size);
	return FALSE;
}

#endif

/*
 * rt_is_valid_resource
 * --------------------
 */

BOOL rt_is_valid_resource(BOOL isSetFunc, UINT rsrc, 
				const char *rsrcName, UINT maxRsrcVal, 
				const char *funcName)
{
	UINT nth;
	BOOL valid = FALSE;

	if (isSetFunc)
		valid = (rsrc > 0) && (rsrc <= maxRsrcVal);
	else {
		for (nth = 1; (nth <= maxRsrcVal) && (nth != 0); nth <<= 1)
			valid |= (rsrc == nth);
	}

	if (!valid) {
		printf("RT_ERROR > %s(): %s = %u (0x%x) invalid\n", 
			funcName, rsrcName, rsrc, rsrc); 
		return FALSE;
	}
	return TRUE;
}
/*
 * rt_pg_set_null_vp
 * -----------------
 */

STATUS rt_pg_set_null_vp(void)
{
	return (rt_vp_set_vp(RT_VP_NULL));
}
