#ifndef REG_EXCEPTIONS_H
#define REG_EXCEPTIONS_H
/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.      

    File: reg_exceptions.h

    Created:  Mark Deome,  Date 11-15-90

    Purpose: Register exception write / read declarations.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
         1/12/94 -mpb- Added D50 codes.
	07/13/94  vas  Added EVr_PS_INSTANCE
	 5/19/95  vas  Revised EVr_PPMU_MASK2 for D50
	12/27/95  vas  Added indirect register addresses for ASPU-HR
	01/16/96  vas  Renamed AS_BDSN and AS_BDID due to register name duplication
        12-16-96  vas  Deleted declarations of short register data routines for Delta Series (SPR LTXtr08407)
        12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
    
   ***************************************************************************** */
#include <stdio.h>
#include <assert.h>
#ifndef TR_TYPEDEFS
#include "tr_typedefs.h"
#endif
#ifndef TPA_CONTEXT_H
#include <tpa_context.h>
#endif
#include "reg_arrays.h"
#ifndef TESTER_CONFIG_H
#include "tester_config.h"
#endif
#ifndef RTUS_BIT_CODES_H
#include "rtus_bit_codes.h"
#endif
#ifndef TR_REG_BIT_VALUES_H
#include "tr_reg_bit_values.h"
#endif
#ifndef PRIMITIVES_H
#include "primitives.h"
#endif
#ifndef __HWP_H__
#include <hwp.h>
#endif

#ifndef TPA_H
#include <tpa.h>
#endif

#ifndef RTTS_MACROS_H
#include "rtts_macros.h"
#endif

/* ***************************************************************************** */
extern int first_hvdp_farm;
extern int evC_get_HVDP_type(int pin);

extern int32 *catch_mem_base;

#define CATCH_VALUE(reg_name,instance) catch_mem_base[reg_info[reg_name].catch_off + ((instance & reg_info[reg_name].addr_mask) / reg_info[reg_name].catch_divide)]
#define CATCH_WRITE(reg_name,instance,value) CATCH_VALUE(reg_name, instance) = (value) & reg_info[reg_name].write_mask
#define CATCH_POSITION(elem_addr,reg_name,instance) (elem_addr) = &CATCH_VALUE(reg_name,instance)
#define CALC_PIN_RANGE_OFFSET(status) ((status) ? EV_PR_HIGH : EV_PR_LOW)
#define UNIV_I_LSB 5e-9				/* Universal current range LSB */
#define UNIV_V_LSB 60e-9			/* Universal voltage range LSB */

#define EVr_PMU_ADDR_SHIFT	7

#define EVr_PMU_ADDR_MASK	0xC0

#define EVr_PS_VALID(pin) ((pin >= ev_FIRST_PS) && (pin <= ev_LAST_PS))
#define EVr_PS_INSTANCE(pin) (pin - ev_FIRST_PS)

#define EVr_FARM_FMT_MASK        0x300000
#define EVr_FARM_FMT_RZ          0x000000
#define EVr_FARM_FMT_RO          0x100000
#define EVr_FARM_FMT_NRZ         0x200000
#define EVr_FARM_FMT_SBC         0x300000
#define EVr_FARM_FMT_NO_CHANGE   0x000000
#define EVr_FARM_FMT_ARZ         0x100000
#define EVr_FARM_FMT_FRZ         0x200000
#define EVr_FARM_FMT_ANRZ        0x300000
#define EVr_FARM_RSP_MASK        0x300000
#define EVr_FARM_RSP_WINDOW      0x000000
#define EVr_FARM_RSP_EXT_WIN     0x100000
#define EVr_FARM_RSP_ACT_FLT     0x200000
#define EVr_FARM_RSP_FLT_ACT     0x300000
#define EVr_FARM_RSP_NOMASK      0x000000
#define EVr_FARM_RSP_MASK_FLOAT  0x100000
#define EVr_FARM_RSP_MASK_ACT    0x200000
#define EVr_FARM_RSP_MASK_BOTH   0x300000
#define EVr_FARM_PERIOD_NORM     0x000000
#define EVr_FARM_PERIOD_SYNC_CLK 0x000001
#define EVr_FARM_PERIOD_EXTENDED 0x200000
#define EVr_FARM_PERIOD_EXT_SC   0x200001
#define EVr_FARM_PERIOD_MASK     0x200001
#define EVr_FARM_PERIOD_SB       0x100000
#define EVr_FARM_PER_CNTR_BITS 0x000FFC00
#define EVr_FARM_PER_VERN_BITS 0x000003F8
#define EVr_FARM_PER_SIGN_EX   0x00000400
#define EVr_FARM_MRK_DATA_BITS 0x000FFFFF
#define EVr_FARM_MRK_VERN_BITS 0x000003FF
#define EVr_FARM_PERIOD_OFFSET	 20e-9


#define EVr_PMU_CONFIG_CA(channel) (cxt->PmuConfig()[(channel) >> EVr_PMU_ADDR_SHIFT])
#define EVr_PMU_CONFIG(inst) (inst = (EVr_PMU_CONFIG_CA(inst) << EVr_PMU_ADDR_SHIFT))

#define EVr_PS_CONFIG(inst) (inst - ev_FIRST_PS)

#define EVr_PPMU_SHIFT          3         /* 2^3 pins per PE */
#define EVr_PPMU_MASK1          0x1

#define EVr_PPMU_MASK2          0x1F0    

#define EVr_PPMU_CONFIG_CA(channel) ((channel & EVr_PPMU_MASK1) | ((channel & EVr_PPMU_MASK2) >> EVr_PPMU_SHIFT)) 
#define EVr_PPMU_CONFIG(inst) (inst = (EVr_PPMU_CONFIG_CA(inst) << EVr_PPMU_SHIFT))
#define EVr_DSPC_CONFIG(inst) (((inst & EVr_PPMU_MASK1) << EVr_PPMU_SHIFT) | (inst & EVr_PPMU_MASK2))

#ifdef __STDC__			/* if ANSI C */
#define HWP_WR_STUB(routine) void routine(reg_names reg_name, int32 instance, int32 value)
#define HWP_RD_STUB(routine) int32 routine(reg_names reg_name, int32 instance)
#else
#define HWP_WR_STUB(routine) void routine()
#define HWP_RD_STUB(routine) int32 routine()
#endif

/* ***************************************************************************** */
HWP_WR_STUB(wr_catch_wpb);
HWP_WR_STUB(wr_catch_std);
HWP_RD_STUB(rd_catch_std);

#if defined __STDC__ || defined __cplusplus                 /* if ANSI C */
int32 get_value_in_new_range(reg_names old_range, reg_names new_range, int32 instance, int32 old_value);
#else
int32 get_value_in_new_range();
#endif

/* ***************************************************************************** */
/*  ASPU-HR Board Indirect Register Addresses                                    */
/* ***************************************************************************** */
#define AS_MDCTRIM 0x0001  /* Measure DC Trim Register */
#define AS_SDCTRIM 0x0002  /* Source DC Trim Register */
#define AS_FPROG   0x0008  /* Filter Programming Register */
#define AS_MTRIM   0x0009  /* Linearity Trim Register */
#define AS_MGAIN   0x000A  /* Measure Gain Selection Register */
#define AS_SGAIN   0x000B  /* Source Gain Selection Register */
#define AS_SCON    0x000C  /* Source Configuration Register */
#define AS_MCON    0x000D  /* Measure Configuration Register */
#define AS_BD_SN   0x000E  /* Board Serial Number Register */
#define AS_BD_ID   0x000F  /* Board ID Register */



/* ***************************************************************************** */
#endif				/* ifndef REG_EXCEPTIONS_H */
