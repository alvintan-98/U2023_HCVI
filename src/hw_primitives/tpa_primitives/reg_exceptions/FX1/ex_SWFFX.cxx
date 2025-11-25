/* *****************************************************************************
    Copyright (C) LTX Corporation 2001.  All rights reserved.      
 
    File: ex_SWFVX.cxx
 
    Created:  Vincent A. Schomemr
 
    Purpose: Register exception routines for SWFVX pseudo board.
 
    Example:
 
    Performance:
 
    Bugs:
 
    Limitations and Side Effects:
 
    Coding and Maintenance Information:
 
    History:
      03-08-01 vas Created (SPR LTXun15824)
      12-11-01 SS  Modified for PEPINFUN
      2002/11/08 -mpb-  LTXun24426 - Updated  FPSD calculation FAPRTD exception.
      2009/07/30 -mpb-  SPR 126341 - Added HSIOXBID exception.
 
   ***************************************************************************** */
#include <tpa_context.h>
#include <FX1_RegHandler.hxx>
#include <rtts_stubs.h>
#include "string.h"
#include "UTL_CommonPatExec.h"
#include <ev_TM_vi.hxx>
#include <tpa_stage3.h>

/* PECFX event codes (MSB ignored for Response events) */
#define EVx_NO_ACTION  0x0
#define EVx_LOW        0x2
#define EVx_HIGH       0x3
#define EVx_OFF	       0x4
#define EVx_ON	       0x5
#define EVx_ON_LOW     0x6
#define EVx_ON_HIGH    0x7
#define EVx_ES1_FLOAT  0x11
#define EVx_ES1_LOW    0x12
#define EVx_ES1_HIGH   0x13
#define EVx_OW_VALID   0x14
#define EVx_OW_FLOAT   0x15
#define EVx_OW_LOW     0x16
#define EVx_OW_HIGH    0x17
#define EVx_ES1_VALID  0x18
#define EVx_ES2_FLOAT  0x11   
#define EVx_ES2_LOW    0x12   
#define EVx_ES2_HIGH   0x13   
#define EVx_ES2_VALID  0x18
#define EVx_CW	       0x1C

enum EV_MrkFunction {
    EV_T1_DRIVE,
    EV_T2_DRIVE,
    EV_T3_DRIVE,
    EV_T4_DRIVE,
    EV_T1_COMPARE,
    EV_T2_COMPARE,
    EV_T3_COMPARE,
    EV_T4_COMPARE
};

static int evP_FunVxMode[] = {
    EVr_PEVX_NORMAL,     /* [0] = 0x30448, EVr_PE2_NORMAL    */
    EVr_PEVX_NORMAL,     /* [1] = 0x30448, EVr_PE2_NORMAL    */
    EVr_PEVX_LOAD_OFF,   /* [2] = 0x30648, EVr_PE2_LOAD_OFF  */
    EVr_PEVX_LOAD_ON,    /* [3] = 0x30548, EVr_PE2_LOAD_ON   */
    EVr_PEVX_DRIVE_LO,   /* [4] = 0x3045A, EVr_PE2_DRIVE_LO  */
    EVr_PEVX_PULL_DOWN,  /* [5] = 0x2044E, EVr_PE2_PULL_DOWN */
    EVr_PEVX_DRIVE_HI,   /* [6] = 0x3045B, EVr_PE2_DRIVE_HI  */
    EVr_PEVX_PULL_UP     /* [7] = 0x2044F, EVr_PE2_PULL_UP   */
};
static int evP_FunVxModeMask =  EVr_PE2_LOAD_MODE_MASK;		/* 0x337, Mask of the valid data fields */
int hwbusp_Address = 0;
static int hwbusp_data = 0;
static int hwbbuss_value = 0;
static int hwbbusa_value = 0;
static int hwbbusd_value = 0;
/* ***************************************************************************** */

void ev_wr_marker (reg_names timing_reg, int32 value, 
		   reg_names event_reg,  int32 event, int32 inst, boolean t13, boolean doSS = FALSE)
{
    if (!(value & EVr_AC_TGMARKER_MSK_EMR)) {
	// non-EMR (normal) mode
	int32 event_bits = (t13 == TRUE) ? (0xA0 | event) : ((0xA0 | event) << 16);
	evReg.Write (timing_reg, inst, value);
	evReg.Write (event_reg, inst, event_bits);
	ev_conf.ClearEMREvent (inst, event_reg, t13);
    }
    else {
	// EMR mode
	value = value - 0x20000;                                    // subtract the 2.56uS hardware overhead
	if (value < 0) value = 0;
	int32 value_msb = (value & EVr_AC_TGMARKER_MSK_EMR) >> EVr_AC_TGMARKER_BITS;
	int32 value_lsb = value & EVr_AC_TGMARKER_MSK;

	int32 event_bits_lower = (t13 == TRUE) ? (0xE0 | event) : ((0xE0 | event) << 16); // set EMR bits (only in the 'true' timeset)
	int32 event_bits_upper = (t13 == TRUE) ? (0xA0 | event) : ((0xA0 | event) << 16); // set the event in the upper timeset

	evReg.Write (timing_reg, inst, value_msb);
	evReg.Write (event_reg, inst, event_bits_lower);

	int fatsptr = ev_conf.GetCachedFATSPTR (inst);
	evReg.Write (FATSPTR, inst, EVr_BYPASS_CACHE | EVr_FATSPTR_WP | (fatsptr + 64));
	evReg.Write (timing_reg, inst, value_lsb);
	evReg.Write (event_reg, inst, event_bits_upper);
	evReg.Write (FATSPTR, inst, EVr_BYPASS_CACHE | EVr_FATSPTR_WP | fatsptr);         // restore the pointer

	ev_conf.SetEMREvent (inst, event, event_reg, t13, doSS);
    }
}

/* ***************************************************************************** */

int32 ev_rd_marker (reg_names timing_reg, int32 inst, EV_MrkFunction event_type)
{
    int32 ret = 0;
    int32 emr = 0;
    switch (event_type) {
    	case EV_T1_DRIVE:    emr = evReg.Read (TGD12EV, inst) & EVr_AC_TGEMR_T13;  break;
    	case EV_T2_DRIVE:    emr = evReg.Read (TGD12EV, inst) & EVr_AC_TGEMR_T24;  break;
    	case EV_T3_DRIVE:    emr = evReg.Read (TGD34EV, inst) & EVr_AC_TGEMR_T13;  break;
    	case EV_T4_DRIVE:    emr = evReg.Read (TGD34EV, inst) & EVr_AC_TGEMR_T24;  break;
    	case EV_T1_COMPARE:  emr = evReg.Read (TGR12EV, inst) & EVr_AC_TGEMR_T13;  break;
    	case EV_T2_COMPARE:  emr = evReg.Read (TGR12EV, inst) & EVr_AC_TGEMR_T24;  break;
    	case EV_T3_COMPARE:  emr = evReg.Read (TGR34EV, inst) & EVr_AC_TGEMR_T13;  break;
    	case EV_T4_COMPARE:  emr = evReg.Read (TGR34EV, inst) & EVr_AC_TGEMR_T24;  break;
        default: break;
    }
    if (emr == 0) {
	ret = evReg.Read (timing_reg, inst);
    }
    else {
	int32 value_msb = evReg.Read (timing_reg, inst);
	int fatsptr = ev_conf.GetCachedFATSPTR (inst);
	evReg.Write (FATSPTR, inst, EVr_BYPASS_CACHE | EVr_FATSPTR_WP | (fatsptr + 64));
	int32 value_lsb = evReg.Read (timing_reg, inst);
	evReg.Write (FATSPTR, inst, EVr_BYPASS_CACHE | EVr_FATSPTR_WP | fatsptr);         // restore the pointer
	ret = ((value_msb << EVr_AC_TGMARKER_BITS) | value_lsb) + 0x20000;                // add the 2.56uS hardware overhead
    }
    return ret;
}

/* ***************************************************************************** */

// Following functions are to be used for pseudo registers which are not supported
// on FX1 tester. They would always return 0 and write would be discarded.

int32 rd_ZERO (reg_names reg_name, int32 instance)
{
    TR_DEBUG3 (PAT_SIM, BIT_31, 0, "Read of register: %s, instance: %d (0x%08x) not supported.", EV_NS(reg_info[reg_name].name), instance, instance);
    return 0;
}

void wr_NO_WRITE (reg_names reg_name, int32 instance, int32 value)
{
    TR_DEBUG5 (PAT_SIM, BIT_31, 0, "Write of register: %s, instance: %d (0x%08x), value: %d (%08x) not supported.", EV_NS(reg_info[reg_name].name), instance, instance, value, value);
}

/* ***************************************************************************** */

extern bool hwp_hsio_do_slowdown;		// defined in FX1_hwp.cxx

int32 rd_EXECMODE (reg_names /*reg_name*/, int32 instance)
{
    return evReg.Read (EXECMD, instance) | (hwp_hsio_do_slowdown ? 0x10000 : 0);
}

void wr_EXECMODE (reg_names /*reg_name*/, int32 instance, int32 value)
{
    if (value & 0x10)
    	evReg.Write (EXECMD, instance, value);
    if (value & 0x20000)
	hwp_hsio_do_slowdown = (value & 0x10000) ? true : false;
}

void config_EXECMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_EXECMODE;
    wset[EVr_AllPinWriteReg] = wr_EXECMODE;
    wset[EVr_StoredStateReg] = wr_EXECMODE;
    wset[EVr_AllPinWriteSSReg] = wr_EXECMODE;
    evReg.Configure (reg, rd_EXECMODE, wset);
}

/* ***************************************************************************** */

int32 rd_TSPERIOD (reg_names /*reg*/, int32 instance)
{
    return evReg.Read (TSPER,instance);
}
 
void wr_TSPERIOD (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TSPER, instance, value & EVr_DNT_PERIOD_MASK);
}
 
void config_TSPERIOD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TSPERIOD;
    wset[EVr_AllPinWriteReg] = wr_TSPERIOD;
    wset[EVr_StoredStateReg] = wr_TSPERIOD;
    wset[EVr_AllPinWriteSSReg] = wr_TSPERIOD;
 
    evReg.Configure (reg, rd_TSPERIOD, wset);
}

void config_TSPERIOD_SVM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TSPERIOD;
    wset[EVr_AllPinWriteReg] = wr_TSPERIOD;
    wset[EVr_StoredStateReg] = wr_TSPERIOD;
    wset[EVr_AllPinWriteSSReg] = wr_TSPERIOD;
 
    evReg.Configure (reg, rd_TSPERIOD, wset);
}

/* ***************************************************************************** */

int32 rd_CPMPTR_D2 (reg_names /*reg*/, int32 instance)
{
    return (evReg.Read (CPMPTR, instance));
}
 
void wr_CPMPTR_D2 (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (CPMPTR, instance, value);
}
 
void config_CPMPTR_D2 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_CPMPTR_D2;
    wset[EVr_AllPinWriteReg] = wr_CPMPTR_D2;
    wset[EVr_StoredStateReg] = wr_CPMPTR_D2;
    wset[EVr_AllPinWriteSSReg] = wr_CPMPTR_D2;
 
    evReg.Configure (reg, rd_CPMPTR_D2, wset);
}

void config_CPMPTR_APG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_CPMPTR_D2;
    wset[EVr_AllPinWriteReg] = wr_CPMPTR_D2;
    wset[EVr_StoredStateReg] = wr_CPMPTR_D2;
    wset[EVr_AllPinWriteSSReg] = wr_CPMPTR_D2;
 
    evReg.Configure (reg, rd_CPMPTR_D2, wset);
}

/* ***************************************************************************** */

int32 rd_VXAMVCO4 (reg_names /*reg*/, int32 instance)
{
   if (instance > FX1_512PIN_MASK)
      evReg.Write (VXAMSU, instance, 0xC3000000);
   else
      evReg.Write (VXAMSU, instance, 0xC0000000);

   return evReg.Read (VXAMSU, instance) & 0xFFFF;
}
 
void wr_VXAMVCO4 (reg_names /*reg*/, int32 instance, int32 value)
{
   if (instance > FX1_512PIN_MASK)
      evReg.Write (VXAMSU, instance, (value & 0x1F) | 0xC3010000);
   else
      evReg.Write (VXAMSU, instance, (value & 0x1F) | 0xC0010000);

    ev_conf.SetAMVCO4(instance, value);
}
 
void config_VXAMVCO4 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_VXAMVCO4;
    wset[EVr_AllPinWriteReg] = wr_VXAMVCO4;
    wset[EVr_StoredStateReg] = wr_VXAMVCO4;
    wset[EVr_AllPinWriteSSReg] = wr_VXAMVCO4;
 
    evReg.Configure (reg, rd_VXAMVCO4, wset);
}

int32 rd_VXAMVCO16 (reg_names /*reg*/, int32 instance)
{
    evReg.Write (_VXAMSU16, instance, 0xC0000000);
    return evReg.Read (_VXAMSU16, instance) & 0xFFFF;
}
 
void wr_VXAMVCO16 (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (_VXAMSU16, instance, (value & 0x1F) | 0xC0010000);
    ev_conf.SetAMVCO16(instance, value);
}
 
void config_VXAMVCO16 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_VXAMVCO16;
    wset[EVr_AllPinWriteReg] = wr_VXAMVCO16;
    wset[EVr_StoredStateReg] = wr_VXAMVCO16;
    wset[EVr_AllPinWriteSSReg] = wr_VXAMVCO16;
 
    evReg.Configure (reg, rd_VXAMVCO16, wset);
}


/* ***************************************************************************** */

int32 rd_TSPERIOD_PTR (reg_names /*reg*/, int32 instance)
{
    return evReg.Read (TSPLTSA,instance);
}
 
void wr_TSPERIOD_PTR (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TSPLTSA, instance, (value & 0x3F));
}
 
void config_TSPERIOD_PTR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TSPERIOD_PTR;
    wset[EVr_AllPinWriteReg] = wr_TSPERIOD_PTR;
    wset[EVr_StoredStateReg] = wr_TSPERIOD_PTR;
    wset[EVr_AllPinWriteSSReg] = wr_TSPERIOD_PTR;
 
    evReg.Configure (reg, rd_TSPERIOD_PTR, wset);
}

/* ***************************************************************************** */

int32 rd_SQSP (reg_names /*reg*/, int32 instance)
{
    return evReg.Read (SQSTOP, instance);
}

void wr_SQSP (reg_names /*reg*/, int32 instance, int32 addr)	
{
    evReg.Write (SQSTOP, instance, (addr & 0x0FFFFFFF));
}

void config_SQSP (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_SQSP;
    wset[EVr_AllPinWriteReg] = wr_SQSP;
    wset[EVr_StoredStateReg] = wr_SQSP;
    wset[EVr_AllPinWriteSSReg] = wr_SQSP;
    evReg.Configure (reg, rd_SQSP, wset);
}

/* ***************************************************************************** */

int32 rd_FAPFMSK (reg_names /*reg*/, int32 instance)
{
    int32 rd_val = evReg.Read (FAPFM,instance);
    return ((rd_val >> ((instance % 16) * 2)) & 1); 
}
 
void wr_FAPFMSK (reg_names /*reg*/, int32 instance, int32 value)
{
    int32 wr_value = ((((value | 2) & 3) << ((instance % 16) * 2))); 
    evReg.Write (FAPFM, instance, wr_value);
}
 
void config_FAPFMSK (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_FAPFMSK;
    wset[EVr_AllPinWriteReg] = wr_FAPFMSK;
    wset[EVr_StoredStateReg] = wr_FAPFMSK;
    wset[EVr_AllPinWriteSSReg] = wr_FAPFMSK;
 
    evReg.Configure (reg, rd_FAPFMSK, wset);
}

/* ******************************************************************** */

static void evWriteRtdValue(int32 inst, int32 user_value)
{
    ev_conf.SetRtdValue(cxt->test_head, inst, user_value);  // cache the RTD value being set
    
    /* The following is an adjustment that is made for an extra pipe stage in the
       hardware (we think). The calibration of the compare moves by the difference
       between the 625pS base period (default or min) of the calibration point and the value of the
       actual base period. This can mean up to 156.25pS of offset at the 781.25pS base
       period (max base period) setting. The pin is passed into the GetBaseOffset method just to make
       it easier to apply a calibrated factor in the future, assuming we can find a
       way of measuring this parameter in the calibration software. */
    
    int32 value = user_value - ev_conf.GetBaseOffset (inst);
    // write the RTD value
    evReg.Write (SETUP, inst, ((value & 0xFFF) | 0x1000));
    TR_DEBUG3 (PAT_SIM, BIT_31, 0, "wr_FAPRTD/wr_FAPRTD_SS (instance : %d, user_value : 0x%x),  Register SETUP: 0x%x", inst, user_value, ((value & 0xFFF) | 0x1000));    
}

void wr_FAPRTD (reg_names, int32 inst, int32 user_value)
{
    evWriteRtdValue (inst, user_value);
}

void wr_FAPRTD_SS (reg_names /*reg*/, int32 inst, int32 user_value)
{
    evWriteRtdValue (inst, user_value);
}
 
int32 rd_FAPRTD (reg_names /*reg*/, int32 inst)
{   
    return (ev_conf.GetRtdValue(cxt->test_head, inst));
}
 
void config_FAPRTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_FAPRTD;
    wset[EVr_AllPinWriteReg] = wr_FAPRTD;
    wset[EVr_StoredStateReg] = wr_FAPRTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FAPRTD_SS;
    evReg.Configure (reg, rd_FAPRTD, wset);
}

/* ***************************************************************************** */

int32 rd_FASCPERIOD (reg_names /*reg*/, int32 instance)
{
    return ((evReg.Read (FASCPER, instance)) & 0x0FFFFFFF);
}
 
void wr_FASCPERIOD (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (FASCPER, instance, 0x10000000 | (value & 0x0FFFFFFF)); 
}
 
void config_FASCPERIOD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FASCPERIOD;
    wset[EVr_AllPinWriteReg] = wr_FASCPERIOD;
    wset[EVr_StoredStateReg] = wr_FASCPERIOD;
    wset[EVr_AllPinWriteSSReg] = wr_FASCPERIOD;
    evReg.Configure (reg, rd_FASCPERIOD, wset);
}

/* ******************************************************************** */

int32 rd_TTMODE (reg_names /*reg*/, int32 instance)
{
    return evReg.Read (CBALL,instance);
}
 
void wr_TTMODE (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (CBALL,instance, value & 0x3F);
}

void config_TTMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TTMODE;
    wset[EVr_AllPinWriteReg] = wr_TTMODE;
    wset[EVr_StoredStateReg] = wr_TTMODE;
    wset[EVr_AllPinWriteSSReg] = wr_TTMODE;
 
    evReg.Configure (reg, rd_TTMODE, wset);
}

/* ***************************************************************************** */

void wr__HWBUSP (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
  // hwbusp_Address = (value & 0x00FFFFFF) | 0xE0000000;
  //     hwbusp_Address = (value & 0x00FFFFFF) | (0xFF000000 & reg_info[TMTEST].reg_base_addr);
    hwbusp_Address =  (value & 0x00FFFFFF);
}

int32 rd__HWBUSP (reg_names /*reg*/, int32 /*instance*/)
{
    return hwbusp_Address;
}

void config__HWBUSP (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr__HWBUSP;
    wset[EVr_AllPinWriteReg] = wr__HWBUSP;
    wset[EVr_StoredStateReg] = wr__HWBUSP;
    wset[EVr_AllPinWriteSSReg] = wr__HWBUSP;
    evReg.Configure (reg, rd__HWBUSP, wset);
}

/* ***************************************************************************** */

extern int evH_reghandler_get_sim();

void wr__HWBUSD (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
    if (tr_sp->hwp_to_hw == 0)
    	hwbusp_data = value;
    else {
    	RTTS_TRACE2(TR_WRITE," **     wr__HWBUSD (0x%08X, 0x%08X)",hwbusp_Address,value);
    	if (evH_reghandler_get_sim() == false)
    	    ev_HssBox->poke(hwbusp_Address, (unsigned int) value);
    }
}

int32 rd__HWBUSD (reg_names /*reg*/, int32 /*instance*/)
{
    if (tr_sp->hwp_to_hw == 0)
        return (hwbusp_data);
    unsigned int result = 0;
    RTTS_TRACE1(TR_READ," **     rd__HWBUSD (0x%08X)",hwbusp_Address);
    if (evH_reghandler_get_sim())
	return 0;
    ev_HssBox->peek(hwbusp_Address, result);
    return result;
}

void config__HWBUSD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr__HWBUSD;
    wset[EVr_AllPinWriteReg] = wr__HWBUSD;
    wset[EVr_StoredStateReg] = wr__HWBUSD;
    wset[EVr_AllPinWriteSSReg] = wr__HWBUSD;
    evReg.Configure (reg, rd__HWBUSD, wset);
}

/* ***************************************************************************** */

void wr__HWBBUSS (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
     hwbbuss_value = value;
}

int32 rd__HWBBUSS (reg_names /*reg*/, int32 /*instance*/)
{
   return hwbbuss_value;
}

void config__HWBBUSS (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr__HWBBUSS;
    wset[EVr_AllPinWriteReg] = wr__HWBBUSS;
    wset[EVr_StoredStateReg] = wr__HWBBUSS;
    wset[EVr_AllPinWriteSSReg] = wr__HWBBUSS;
    evReg.Configure (reg, rd__HWBBUSS, wset);
}

/****************************************************************************** */

void wr__HWBBUSA (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
   hwbbusa_value =  value;
}

int32 rd__HWBBUSA (reg_names /*reg*/, int32 /*instance*/)
{
    return hwbbusa_value;
}

void config__HWBBUSA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr__HWBBUSA;
    wset[EVr_AllPinWriteReg] = wr__HWBBUSA;
    wset[EVr_StoredStateReg] = wr__HWBBUSA;
    wset[EVr_AllPinWriteSSReg] = wr__HWBBUSA;
    evReg.Configure (reg, rd__HWBBUSA, wset);
}

/****************************************************************************** */

void wr__HWBBUSD (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
    hwbbusd_value = value;
}

int32 rd__HWBBUSD (reg_names /*reg*/, int32 /*instance*/)
{
    return hwbbusd_value;
}

void config__HWBBUSD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr__HWBBUSD;
    wset[EVr_AllPinWriteReg] = wr__HWBBUSD;
    wset[EVr_StoredStateReg] = wr__HWBBUSD;
    wset[EVr_AllPinWriteSSReg] = wr__HWBBUSD;
    evReg.Configure (reg, rd__HWBBUSD, wset);
}

/* ***************************************************************************** */

int32 rd_GFCOUNT (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = evReg.Read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return evReg.Read (GFCNT, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_GFCOUNT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_GFCOUNT, wset);
}

/* ***************************************************************************** */

int32 rd_TSTCA (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = evReg.Read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return evReg.Read (_TSTCA16, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_TSTCA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_TSTCA, wset);
}

/* ***************************************************************************** */

int32 rd_TSTCB (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = evReg.Read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return evReg.Read (_TSTCB16, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_TSTCB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_TSTCB, wset);
}

/* ***************************************************************************** */

void wr_FATG1_DNOA (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_NO_ACTION, inst, TRUE);
}

void wr_FATG1_DNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_NO_ACTION, inst, TRUE, TRUE);
}

int32 rd_FATG1_DNOA (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD1, inst, EV_T1_DRIVE);
}

void config_FATG1_DNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_DNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG1_DNOA;
    wset[EVr_StoredStateReg] = wr_FATG1_DNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_DNOA_SS;
    evReg.Configure (reg, rd_FATG1_DNOA, wset);
}

/* ***************************************************************************** */

void wr_FATG1_RNOA (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_NO_ACTION, inst, TRUE);
}

void wr_FATG1_RNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_NO_ACTION, inst, TRUE, TRUE);
}

int32 rd_FATG1_RNOA (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_RNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_RNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG1_RNOA;
    wset[EVr_StoredStateReg] = wr_FATG1_RNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_RNOA_SS;
    evReg.Configure (reg, rd_FATG1_RNOA, wset);
}

/* ******************************************************************** */

void wr_FATG1_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_LOW, inst, TRUE);
}

void wr_FATG1_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_LOW, inst, TRUE, TRUE);
}

int32 rd_FATG1_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD1, inst, EV_T1_DRIVE);
}

void config_FATG1_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_L;
    wset[EVr_StoredStateReg] = wr_FATG1_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_L_SS;
    evReg.Configure (reg, rd_FATG1_L, wset);
}

/* ******************************************************************** */

void wr_FATG1_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_HIGH, inst, TRUE);
}

void wr_FATG1_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_HIGH, inst, TRUE, TRUE);
}

int32 rd_FATG1_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD1, inst, EV_T1_DRIVE);
}

void config_FATG1_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_H;
    wset[EVr_StoredStateReg] = wr_FATG1_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_H_SS;
    evReg.Configure (reg, rd_FATG1_H, wset);
}

/* ******************************************************************** */

void wr_FATG1_OFF (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_OFF, inst, TRUE);
}

void wr_FATG1_OFF_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_OFF, inst, TRUE, TRUE);
}

int32 rd_FATG1_OFF (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD1, inst, EV_T1_DRIVE);
}

void config_FATG1_OFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OFF;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OFF;
    wset[EVr_StoredStateReg] = wr_FATG1_OFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OFF_SS;
    evReg.Configure (reg, rd_FATG1_OFF, wset);
}

/* ******************************************************************** */

void wr_FATG1_ON (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_ON, inst, TRUE);
}

void wr_FATG1_ON_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_ON, inst, TRUE, TRUE);
}

int32 rd_FATG1_ON (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD1, inst, EV_T1_DRIVE);
}

void config_FATG1_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ON;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ON;
    wset[EVr_StoredStateReg] = wr_FATG1_ON_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ON_SS;
    evReg.Configure (reg, rd_FATG1_ON, wset);
}

/* ******************************************************************** */

void wr_FATG1_ON_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_ON_LOW, inst, TRUE);
}

void wr_FATG1_ON_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_ON_LOW, inst, TRUE, TRUE);
}

int32 rd_FATG1_ON_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD1, inst, EV_T1_DRIVE);
}

void config_FATG1_ON_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG1_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ON_L_SS;
    evReg.Configure (reg, rd_FATG1_ON_L, wset);
}

/* ******************************************************************** */

void wr_FATG1_ON_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_ON_HIGH, inst, TRUE);
}

void wr_FATG1_ON_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD1, value, TGD12EV, EVx_ON_HIGH, inst, TRUE, TRUE);
}

int32 rd_FATG1_ON_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD1, inst, EV_T1_DRIVE);
}

void config_FATG1_ON_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG1_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ON_H_SS;
    evReg.Configure (reg, rd_FATG1_ON_H, wset);
}

/* ******************************************************************** */

void wr_FATG1_ES1F (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_FLOAT, inst, TRUE);
}

void wr_FATG1_ES1F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_FLOAT, inst, TRUE, TRUE);
}

int32 rd_FATG1_ES1F (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_ES1F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ES1F;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ES1F;
    wset[EVr_StoredStateReg] = wr_FATG1_ES1F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ES1F_SS;
    evReg.Configure (reg, rd_FATG1_ES1F, wset);
}

/* ******************************************************************** */

void wr_FATG1_ES1L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_LOW, inst, TRUE);
}

void wr_FATG1_ES1L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_LOW, inst, TRUE, TRUE);
}

int32 rd_FATG1_ES1L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_ES1L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ES1L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ES1L;
    wset[EVr_StoredStateReg] = wr_FATG1_ES1L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ES1L_SS;
    evReg.Configure (reg, rd_FATG1_ES1L, wset);
}

/* ******************************************************************** */

void wr_FATG1_ES1H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_HIGH, inst, TRUE);
}

void wr_FATG1_ES1H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_HIGH, inst, TRUE, TRUE);
}

int32 rd_FATG1_ES1H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_ES1H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ES1H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ES1H;
    wset[EVr_StoredStateReg] = wr_FATG1_ES1H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ES1H_SS;
    evReg.Configure (reg, rd_FATG1_ES1H, wset);
}

/* ******************************************************************** */

void wr_FATG1_ES1V (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_VALID, inst, TRUE);
}

void wr_FATG1_ES1V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_VALID, inst, TRUE, TRUE);
}

int32 rd_FATG1_ES1V (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_ES1V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ES1V;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ES1V;
    wset[EVr_StoredStateReg] = wr_FATG1_ES1V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ES1V_SS;
    evReg.Configure (reg, rd_FATG1_ES1V, wset);
}


/* ******************************************************************** */

void wr_FATG1_OW_V (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_OW_VALID, inst, TRUE);
}

void wr_FATG1_OW_V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_OW_VALID, inst, TRUE, TRUE);
}

int32 rd_FATG1_OW_V (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_OW_V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OW_V;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OW_V;
    wset[EVr_StoredStateReg] = wr_FATG1_OW_V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OW_V_SS;
    evReg.Configure (reg, rd_FATG1_OW_V, wset);
}

/* ******************************************************************** */

void wr_FATG1_OW_F (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_OW_FLOAT, inst, TRUE);
}

void wr_FATG1_OW_F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_OW_FLOAT, inst, TRUE, TRUE);
}

int32 rd_FATG1_OW_F (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_OW_F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OW_F;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OW_F;
    wset[EVr_StoredStateReg] = wr_FATG1_OW_F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OW_F_SS;
    evReg.Configure (reg, rd_FATG1_OW_F, wset);
}

/* ******************************************************************** */

void wr_FATG1_OW_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_OW_LOW, inst, TRUE);
}

void wr_FATG1_OW_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_OW_LOW, inst, TRUE, TRUE);
}

int32 rd_FATG1_OW_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_OW_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OW_L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OW_L;
    wset[EVr_StoredStateReg] = wr_FATG1_OW_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OW_L_SS;
    evReg.Configure (reg, rd_FATG1_OW_L, wset);
}

/* ******************************************************************** */

void wr_FATG1_OW_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_OW_HIGH, inst, TRUE);
}

void wr_FATG1_OW_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_OW_HIGH, inst, TRUE, TRUE);
}

int32 rd_FATG1_OW_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void config_FATG1_OW_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OW_H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OW_H;
    wset[EVr_StoredStateReg] = wr_FATG1_OW_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OW_H_SS;
    evReg.Configure (reg, rd_FATG1_OW_H, wset);
}

/* ******************************************************************** */

void wr_FATG1_DWC (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TGD1,instance,value);
}

int32 rd_FATG1_DWC (reg_names /*reg*/, int32 instance)
{
    return ev_rd_marker(TGD1, instance, EV_T1_DRIVE);
}

void config_FATG1_DWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = wr_FATG1_DWC;
    wset[EVr_AllPinWriteReg] = wr_FATG1_DWC;
    wset[EVr_StoredStateReg] = wr_FATG1_DWC;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_DWC;
    evReg.Configure (reg, rd_FATG1_DWC, wset);
}
/* ******************************************************************** */

void wr_FATG1_RWC (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TGR1,instance,value);
}

int32 rd_FATG1_RWC (reg_names /*reg*/, int32 instance)
{
    return ev_rd_marker(TGR1, instance, EV_T1_COMPARE);
}

void config_FATG1_RWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = wr_FATG1_RWC;
    wset[EVr_AllPinWriteReg] = wr_FATG1_RWC;
    wset[EVr_StoredStateReg] = wr_FATG1_RWC;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_RWC;
    evReg.Configure (reg, rd_FATG1_RWC, wset);
}
/* ******************************************************************** */

void wr_FATG2_DNOA (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_NO_ACTION, inst, FALSE);
}

void wr_FATG2_DNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_NO_ACTION, inst, FALSE, TRUE);
}

int32 rd_FATG2_DNOA (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD2, inst, EV_T2_DRIVE);
}

void config_FATG2_DNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_DNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG2_DNOA;
    wset[EVr_StoredStateReg] = wr_FATG2_DNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_DNOA_SS;
    evReg.Configure (reg, rd_FATG2_DNOA, wset);
}

/* ******************************************************************** */

void wr_FATG2_RNOA (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_NO_ACTION, inst, FALSE);
}

void wr_FATG2_RNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_NO_ACTION, inst, FALSE, TRUE);
}

int32 rd_FATG2_RNOA (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_RNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_RNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG2_RNOA;
    wset[EVr_StoredStateReg] = wr_FATG2_RNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_RNOA_SS;
    evReg.Configure (reg, rd_FATG2_RNOA, wset);
}
/* ******************************************************************** */

void wr_FATG2_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_LOW, inst, FALSE);
}

void wr_FATG2_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_LOW, inst, FALSE, TRUE);
}

int32 rd_FATG2_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD2, inst, EV_T2_DRIVE);
}

void config_FATG2_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_L;
    wset[EVr_StoredStateReg] = wr_FATG2_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_L_SS;
    evReg.Configure (reg, rd_FATG2_L, wset);
}

/* ******************************************************************** */

void wr_FATG2_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_HIGH, inst, FALSE);
}

void wr_FATG2_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_HIGH, inst, FALSE, TRUE);
}

int32 rd_FATG2_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD2, inst, EV_T2_DRIVE);
}

void config_FATG2_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_H;
    wset[EVr_StoredStateReg] = wr_FATG2_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_H_SS;
    evReg.Configure (reg, rd_FATG2_H, wset);
}

/* ******************************************************************** */

void wr_FATG2_OFF (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_OFF, inst, FALSE);
}

void wr_FATG2_OFF_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_OFF, inst, FALSE, TRUE);
}

int32 rd_FATG2_OFF (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD2, inst, EV_T2_DRIVE);
}

void config_FATG2_OFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_OFF;
    wset[EVr_AllPinWriteReg] = wr_FATG2_OFF;
    wset[EVr_StoredStateReg] = wr_FATG2_OFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_OFF_SS;
    evReg.Configure (reg, rd_FATG2_OFF, wset);
}

/* ******************************************************************** */

void wr_FATG2_ON (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_ON, inst, FALSE);
}

void wr_FATG2_ON_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_ON, inst, FALSE, TRUE);
}

int32 rd_FATG2_ON (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD2, inst, EV_T2_DRIVE);
}

void config_FATG2_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ON;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ON;
    wset[EVr_StoredStateReg] = wr_FATG2_ON_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ON_SS;
    evReg.Configure (reg, rd_FATG2_ON, wset);
}

/* ******************************************************************** */

void wr_FATG2_ON_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_ON_LOW, inst, FALSE);
}

void wr_FATG2_ON_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_ON_LOW, inst, FALSE, TRUE);
}

int32 rd_FATG2_ON_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD2, inst, EV_T2_DRIVE);
}

void config_FATG2_ON_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG2_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ON_L_SS;
    evReg.Configure (reg, rd_FATG2_ON_L, wset);
}

/* ******************************************************************** */

void wr_FATG2_ON_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_ON_HIGH, inst, FALSE);
}

void wr_FATG2_ON_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD2, value, TGD12EV, EVx_ON_HIGH, inst, FALSE, TRUE);
}

int32 rd_FATG2_ON_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD2, inst, EV_T2_DRIVE);
}

void config_FATG2_ON_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG2_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ON_H_SS;
    evReg.Configure (reg, rd_FATG2_ON_H, wset);
}

/* ******************************************************************** */

void wr_FATG2_ES2F (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_FLOAT, inst, FALSE);
}

void wr_FATG2_ES2F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_FLOAT, inst, FALSE, TRUE);
}

int32 rd_FATG2_ES2F (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_ES2F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ES2F;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ES2F;
    wset[EVr_StoredStateReg] = wr_FATG2_ES2F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ES2F_SS;
    evReg.Configure (reg, rd_FATG2_ES2F, wset);
}

/* ******************************************************************** */

void wr_FATG2_ES2L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_LOW, inst, FALSE);
}

void wr_FATG2_ES2L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_LOW, inst, FALSE, TRUE);
}

int32 rd_FATG2_ES2L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_ES2L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ES2L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ES2L;
    wset[EVr_StoredStateReg] = wr_FATG2_ES2L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ES2L_SS;
    evReg.Configure (reg, rd_FATG2_ES2L, wset);
}

/* ******************************************************************** */

void wr_FATG2_ES2H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_HIGH, inst, FALSE);
}

void wr_FATG2_ES2H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_HIGH, inst, FALSE, TRUE);
}

int32 rd_FATG2_ES2H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_ES2H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ES2H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ES2H;
    wset[EVr_StoredStateReg] = wr_FATG2_ES2H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ES2H_SS;
    evReg.Configure (reg, rd_FATG2_ES2H, wset);
}

/* ******************************************************************** */

void wr_FATG2_ES2V (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_VALID, inst, FALSE);
}

void wr_FATG2_ES2V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_VALID, inst, FALSE, TRUE);
}

int32 rd_FATG2_ES2V (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_ES2V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ES2V;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ES2V;
    wset[EVr_StoredStateReg] = wr_FATG2_ES2V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ES2V_SS;
    evReg.Configure (reg, rd_FATG2_ES2V, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE);
}

void wr_FATG2_CW_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG2_CW (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_CW (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_SS;
    evReg.Configure (reg, rd_FATG2_CW, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW_V (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE);
}

void wr_FATG2_CW_V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG2_CW_V (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_CW_V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW_V;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW_V;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_V_SS;
    evReg.Configure (reg, rd_FATG2_CW_V, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW_F (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE);
}

void wr_FATG2_CW_F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG2_CW_F (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_CW_F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW_F;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW_F;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_F_SS;
    evReg.Configure (reg, rd_FATG2_CW_F, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE);
}

void wr_FATG2_CW_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG2_CW_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_CW_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW_L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW_L;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_L_SS;
    evReg.Configure (reg, rd_FATG2_CW_L, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE);
}

void wr_FATG2_CW_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG2_CW_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void config_FATG2_CW_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW_H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW_H;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_H_SS;
    evReg.Configure (reg, rd_FATG2_CW_H, wset);
}

/* ******************************************************************** */

void wr_FATG2_DWC (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TGD2,instance,value);
}

int32 rd_FATG2_DWC (reg_names /*reg*/, int32 instance)
{
    return ev_rd_marker(TGD2, instance, EV_T2_DRIVE);
}

void config_FATG2_DWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = wr_FATG2_DWC;
    wset[EVr_AllPinWriteReg] = wr_FATG2_DWC;
    wset[EVr_StoredStateReg] = wr_FATG2_DWC;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_DWC;
    evReg.Configure (reg, rd_FATG2_DWC, wset);
}

/* ******************************************************************** */

void wr_FATG2_RWC (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TGR2,instance,value);
}

int32 rd_FATG2_RWC (reg_names /*reg*/, int32 instance)
{
    return ev_rd_marker(TGR2, instance, EV_T2_COMPARE);
}

void config_FATG2_RWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = wr_FATG2_RWC;
    wset[EVr_AllPinWriteReg] = wr_FATG2_RWC;
    wset[EVr_StoredStateReg] = wr_FATG2_RWC;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_RWC;
    evReg.Configure (reg, rd_FATG2_RWC, wset);
}
/* ******************************************************************** */


void wr_FATG3_DNOA (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_NO_ACTION, inst, TRUE);
}

void wr_FATG3_DNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_NO_ACTION, inst, TRUE, TRUE);
}

int32 rd_FATG3_DNOA (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD3, inst, EV_T3_DRIVE);
}

void config_FATG3_DNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_DNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG3_DNOA;
    wset[EVr_StoredStateReg] = wr_FATG3_DNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_DNOA_SS;
    evReg.Configure (reg, rd_FATG3_DNOA, wset);
}

/* ******************************************************************** */

void wr_FATG3_RNOA (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_NO_ACTION, inst, TRUE);
}

void wr_FATG3_RNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_NO_ACTION, inst, TRUE, TRUE);
}

int32 rd_FATG3_RNOA (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_RNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_RNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG3_RNOA;
    wset[EVr_StoredStateReg] = wr_FATG3_RNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_RNOA_SS;
    evReg.Configure (reg, rd_FATG3_RNOA, wset);
}

/* ******************************************************************** */

void wr_FATG3_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_LOW, inst, TRUE);
}

void wr_FATG3_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_LOW, inst, TRUE, TRUE);
}

int32 rd_FATG3_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD3, inst, EV_T3_DRIVE);
}

void config_FATG3_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_L;
    wset[EVr_StoredStateReg] = wr_FATG3_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_L_SS;
    evReg.Configure (reg, rd_FATG3_L, wset);
}

/* ******************************************************************** */

void wr_FATG3_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_HIGH, inst, TRUE);
}

void wr_FATG3_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_HIGH, inst, TRUE, TRUE);
}

int32 rd_FATG3_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD3, inst, EV_T3_DRIVE);
}

void config_FATG3_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_H;
    wset[EVr_StoredStateReg] = wr_FATG3_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_H_SS;
    evReg.Configure (reg, rd_FATG3_H, wset);
}

/* ******************************************************************** */

void wr_FATG3_OFF (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_OFF, inst, TRUE);
}

void wr_FATG3_OFF_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_OFF, inst, TRUE, TRUE);
}

int32 rd_FATG3_OFF (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD3, inst, EV_T3_DRIVE);
}

void config_FATG3_OFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OFF;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OFF;
    wset[EVr_StoredStateReg] = wr_FATG3_OFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OFF_SS;
    evReg.Configure (reg, rd_FATG3_OFF, wset);
}

/* ******************************************************************** */

void wr_FATG3_ON (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_ON, inst, TRUE);
}

void wr_FATG3_ON_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_ON, inst, TRUE, TRUE);
}

int32 rd_FATG3_ON (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD3, inst, EV_T3_DRIVE);
}

void config_FATG3_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ON;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ON;
    wset[EVr_StoredStateReg] = wr_FATG3_ON_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ON_SS;
    evReg.Configure (reg, rd_FATG3_ON, wset);
}

/* ******************************************************************** */

void wr_FATG3_ON_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_ON_LOW, inst, TRUE);
}

void wr_FATG3_ON_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_ON_LOW, inst, TRUE, TRUE);
}

int32 rd_FATG3_ON_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD3, inst, EV_T3_DRIVE);
}

void config_FATG3_ON_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG3_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ON_L_SS;
    evReg.Configure (reg, rd_FATG3_ON_L, wset);
}

/* ******************************************************************** */

void wr_FATG3_ON_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_ON_HIGH, inst, TRUE);
}

void wr_FATG3_ON_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD3, value, TGD34EV, EVx_ON_HIGH, inst, TRUE, TRUE);
}

int32 rd_FATG3_ON_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD3, inst, EV_T3_DRIVE);
}

void config_FATG3_ON_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG3_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ON_H_SS;
    evReg.Configure (reg, rd_FATG3_ON_H, wset);
}

/* ******************************************************************** */

void wr_FATG3_ES1F (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_FLOAT, inst, TRUE);
}

void wr_FATG3_ES1F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_FLOAT, inst, TRUE, TRUE);
}

int32 rd_FATG3_ES1F (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_ES1F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ES1F;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ES1F;
    wset[EVr_StoredStateReg] = wr_FATG3_ES1F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ES1F_SS;
    evReg.Configure (reg, rd_FATG3_ES1F, wset);
}

/* ******************************************************************** */

void wr_FATG3_ES1L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_LOW, inst, TRUE);
}

void wr_FATG3_ES1L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_LOW, inst, TRUE, TRUE);
}

int32 rd_FATG3_ES1L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_ES1L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ES1L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ES1L;
    wset[EVr_StoredStateReg] = wr_FATG3_ES1L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ES1L_SS;
    evReg.Configure (reg, rd_FATG3_ES1L, wset);
}

/* ******************************************************************** */

void wr_FATG3_ES1H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_HIGH, inst, TRUE);
}

void wr_FATG3_ES1H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_HIGH, inst, TRUE, TRUE);
}

int32 rd_FATG3_ES1H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_ES1H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ES1H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ES1H;
    wset[EVr_StoredStateReg] = wr_FATG3_ES1H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ES1H_SS;
    evReg.Configure (reg, rd_FATG3_ES1H, wset);
}

/* ******************************************************************** */

void wr_FATG3_ES1V (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_VALID, inst, TRUE);
}

void wr_FATG3_ES1V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_VALID, inst, TRUE, TRUE);
}

int32 rd_FATG3_ES1V (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_ES1V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ES1V;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ES1V;
    wset[EVr_StoredStateReg] = wr_FATG3_ES1V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ES1V_SS;
    evReg.Configure (reg, rd_FATG3_ES1V, wset);
}

/* ******************************************************************** */

void wr_FATG3_OW_V (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_OW_VALID, inst, TRUE);
}

void wr_FATG3_OW_V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_OW_VALID, inst, TRUE, TRUE);
}

int32 rd_FATG3_OW_V (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_OW_V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OW_V;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OW_V;
    wset[EVr_StoredStateReg] = wr_FATG3_OW_V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OW_V_SS;
    evReg.Configure (reg, rd_FATG3_OW_V, wset);
}

/* ******************************************************************** */

void wr_FATG3_OW_F (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_OW_FLOAT, inst, TRUE);
}

void wr_FATG3_OW_F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_OW_FLOAT, inst, TRUE, TRUE);
}

int32 rd_FATG3_OW_F (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_OW_F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OW_F;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OW_F;
    wset[EVr_StoredStateReg] = wr_FATG3_OW_F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OW_F_SS;
    evReg.Configure (reg, rd_FATG3_OW_F, wset);
}

/* ******************************************************************** */

void wr_FATG3_OW_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_OW_LOW, inst, TRUE);
}

void wr_FATG3_OW_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_OW_LOW, inst, TRUE, TRUE);
}

int32 rd_FATG3_OW_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_OW_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OW_L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OW_L;
    wset[EVr_StoredStateReg] = wr_FATG3_OW_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OW_L_SS;
    evReg.Configure (reg, rd_FATG3_OW_L, wset);
}

/* ******************************************************************** */

void wr_FATG3_OW_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_OW_HIGH, inst, TRUE);
}

void wr_FATG3_OW_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_OW_HIGH, inst, TRUE, TRUE);
}

int32 rd_FATG3_OW_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void config_FATG3_OW_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OW_H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OW_H;
    wset[EVr_StoredStateReg] = wr_FATG3_OW_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OW_H_SS;
    evReg.Configure (reg, rd_FATG3_OW_H, wset);
}

/* ******************************************************************** */

void wr_FATG3_DWC (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TGD3,instance,value);
}

int32 rd_FATG3_DWC (reg_names /*reg*/, int32 instance)
{
    return ev_rd_marker(TGD3, instance, EV_T3_DRIVE);
}

void config_FATG3_DWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = wr_FATG3_DWC;
    wset[EVr_AllPinWriteReg] = wr_FATG3_DWC;
    wset[EVr_StoredStateReg] = wr_FATG3_DWC;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_DWC;
    evReg.Configure (reg, rd_FATG3_DWC, wset);
}

/* ******************************************************************** */

void wr_FATG3_RWC (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TGR3,instance,value);
}

int32 rd_FATG3_RWC (reg_names /*reg*/, int32 instance)
{
    return ev_rd_marker(TGR3, instance, EV_T3_COMPARE);
}

void config_FATG3_RWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = wr_FATG3_RWC;
    wset[EVr_AllPinWriteReg] = wr_FATG3_RWC;
    wset[EVr_StoredStateReg] = wr_FATG3_RWC;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_RWC;
    evReg.Configure (reg, rd_FATG3_RWC, wset);
}
/* ******************************************************************** */

void wr_FATG4_DNOA (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_NO_ACTION, inst, FALSE);
}

void wr_FATG4_DNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_NO_ACTION, inst, FALSE, TRUE);
}

int32 rd_FATG4_DNOA (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD4, inst, EV_T4_DRIVE);
}

void config_FATG4_DNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_DNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG4_DNOA;
    wset[EVr_StoredStateReg] = wr_FATG4_DNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_DNOA_SS;
    evReg.Configure (reg, rd_FATG4_DNOA, wset);
}

/* ******************************************************************** */

void wr_FATG4_RNOA (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_NO_ACTION, inst, FALSE);
}

void wr_FATG4_RNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_NO_ACTION, inst, FALSE, TRUE);
}

int32 rd_FATG4_RNOA (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_RNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_RNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG4_RNOA;
    wset[EVr_StoredStateReg] = wr_FATG4_RNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_RNOA_SS;
    evReg.Configure (reg, rd_FATG4_RNOA, wset);
}

/* ******************************************************************** */

void wr_FATG4_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_LOW, inst, FALSE);
}

void wr_FATG4_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_LOW, inst, FALSE, TRUE);
}

int32 rd_FATG4_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD4, inst, EV_T4_DRIVE);
}

void config_FATG4_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_L;
    wset[EVr_StoredStateReg] = wr_FATG4_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_L_SS;
    evReg.Configure (reg, rd_FATG4_L, wset);
}

/* ******************************************************************** */

void wr_FATG4_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_HIGH, inst, FALSE);
}

void wr_FATG4_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_HIGH, inst, FALSE, TRUE);
}

int32 rd_FATG4_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD4, inst, EV_T4_DRIVE);
}

void config_FATG4_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_H;
    wset[EVr_StoredStateReg] = wr_FATG4_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_H_SS;
    evReg.Configure (reg, rd_FATG4_H, wset);
}

/* ******************************************************************** */

void wr_FATG4_OFF (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_OFF, inst, FALSE);
}

void wr_FATG4_OFF_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_OFF, inst, FALSE, TRUE);
}

int32 rd_FATG4_OFF (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD4, inst, EV_T4_DRIVE);
}

void config_FATG4_OFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_OFF;
    wset[EVr_AllPinWriteReg] = wr_FATG4_OFF;
    wset[EVr_StoredStateReg] = wr_FATG4_OFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_OFF_SS;
    evReg.Configure (reg, rd_FATG4_OFF, wset);
}

/* ******************************************************************** */

void wr_FATG4_ON (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_ON, inst, FALSE);
}

void wr_FATG4_ON_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_ON, inst, FALSE, TRUE);
}

int32 rd_FATG4_ON (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD4, inst, EV_T4_DRIVE);
}

void config_FATG4_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ON;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ON;
    wset[EVr_StoredStateReg] = wr_FATG4_ON_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ON_SS;
    evReg.Configure (reg, rd_FATG4_ON, wset);
}

/* ******************************************************************** */

void wr_FATG4_ON_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_ON_LOW, inst, FALSE);
}

void wr_FATG4_ON_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_ON_LOW, inst, FALSE, TRUE);
}

int32 rd_FATG4_ON_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD4, inst, EV_T4_DRIVE);
}

void config_FATG4_ON_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG4_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ON_L_SS;
    evReg.Configure (reg, rd_FATG4_ON_L, wset);
}

/* ******************************************************************** */

void wr_FATG4_ON_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_ON_HIGH, inst, FALSE);
}

void wr_FATG4_ON_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGD4, value, TGD34EV, EVx_ON_HIGH, inst, FALSE, TRUE);
}

int32 rd_FATG4_ON_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGD4, inst, EV_T4_DRIVE);
}

void config_FATG4_ON_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG4_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ON_H_SS;
    evReg.Configure (reg, rd_FATG4_ON_H, wset);
}

/* ******************************************************************** */
void wr_FATG4_CW (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE);
}

void wr_FATG4_CW_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG4_CW (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_CW (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_SS;
    evReg.Configure (reg, rd_FATG4_CW, wset);
}

/* ******************************************************************** */

void wr_FATG4_CW_V (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE);
}

void wr_FATG4_CW_V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG4_CW_V (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_CW_V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW_V;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW_V;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_V_SS;
    evReg.Configure (reg, rd_FATG4_CW_V, wset);
}

/* ******************************************************************** */

void wr_FATG4_CW_F (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE);
}

void wr_FATG4_CW_F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG4_CW_F (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_CW_F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW_F;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW_F;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_F_SS;
    evReg.Configure (reg, rd_FATG4_CW_F, wset);
}

/* ******************************************************************** */

void wr_FATG4_CW_L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE);
}

void wr_FATG4_CW_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG4_CW_L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_CW_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW_L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW_L;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_L_SS;
    evReg.Configure (reg, rd_FATG4_CW_L, wset);
}

/* ******************************************************************** */

void wr_FATG4_CW_H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE);
}

void wr_FATG4_CW_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_CW, inst, FALSE, TRUE);
}

int32 rd_FATG4_CW_H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_CW_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW_H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW_H;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_H_SS;
    evReg.Configure (reg, rd_FATG4_CW_H, wset);
}

/* ******************************************************************** */

void wr_FATG4_ES2F (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_FLOAT, inst, FALSE);
}

void wr_FATG4_ES2F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_FLOAT, inst, FALSE, TRUE);
}

int32 rd_FATG4_ES2F (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_ES2F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ES2F;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ES2F;
    wset[EVr_StoredStateReg] = wr_FATG4_ES2F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ES2F_SS;
    evReg.Configure (reg, rd_FATG4_ES2F, wset);
}

/* ******************************************************************** */

void wr_FATG4_ES2L (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_LOW, inst, FALSE);
}

void wr_FATG4_ES2L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_LOW, inst, FALSE, TRUE);
}

int32 rd_FATG4_ES2L (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_ES2L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ES2L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ES2L;
    wset[EVr_StoredStateReg] = wr_FATG4_ES2L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ES2L_SS;
    evReg.Configure (reg, rd_FATG4_ES2L, wset);
}

/* ******************************************************************** */

void wr_FATG4_ES2H (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_HIGH, inst, FALSE);
}

void wr_FATG4_ES2H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_HIGH, inst, FALSE, TRUE);
}

int32 rd_FATG4_ES2H (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_ES2H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ES2H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ES2H;
    wset[EVr_StoredStateReg] = wr_FATG4_ES2H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ES2H_SS;
    evReg.Configure (reg, rd_FATG4_ES2H, wset);
}

/* ******************************************************************** */

void wr_FATG4_ES2V (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_VALID, inst, FALSE);
}

void wr_FATG4_ES2V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_VALID, inst, FALSE, TRUE);
}

int32 rd_FATG4_ES2V (reg_names /*reg*/, int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void config_FATG4_ES2V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ES2V;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ES2V;
    wset[EVr_StoredStateReg] = wr_FATG4_ES2V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ES2V_SS;
    evReg.Configure (reg, rd_FATG4_ES2V, wset);
}

/* ******************************************************************** */

void wr_FATG4_DWC (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TGD4,instance,value);
}

int32 rd_FATG4_DWC (reg_names /*reg*/, int32 instance)
{
    return ev_rd_marker(TGD4, instance, EV_T4_DRIVE);
}

void config_FATG4_DWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = wr_FATG4_DWC;
    wset[EVr_AllPinWriteReg] = wr_FATG4_DWC;
    wset[EVr_StoredStateReg] = wr_FATG4_DWC;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_DWC;
    evReg.Configure (reg, rd_FATG4_DWC, wset);
}

/* ******************************************************************** */

void wr_FATG4_RWC (reg_names /*reg*/, int32 instance, int32 value)
{
    evReg.Write (TGR4,instance,value);
}

int32 rd_FATG4_RWC (reg_names /*reg*/, int32 instance)
{
    return ev_rd_marker(TGR4, instance, EV_T4_COMPARE);
}

void config_FATG4_RWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = wr_FATG4_RWC;
    wset[EVr_AllPinWriteReg] = wr_FATG4_RWC;
    wset[EVr_StoredStateReg] = wr_FATG4_RWC;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_RWC;

    evReg.Configure (reg, rd_FATG4_RWC, wset);
}

/* ******************************************************************** */

void wr_FATGEV_NOA (reg_names /*reg*/, int32 /*inst*/, int32 value)
{
    evReg.Write (CBALL, 0, 3);
    evReg.Write (FATSPTR, 0, 0x80 | value);
    evReg.Write (TGD12EV, 0, 0xA000A0);
    evReg.Write (TGD34EV, 0, 0xA000A0);
    evReg.Write (TGR12EV, 0, 0xA000A0);
    evReg.Write (TGR34EV, 0, 0xA000A0);
    evReg.Write (CBALL, 0, 2);
}

void wr_FATGEV_NOA_APW (reg_names /*reg*/, int32 /*inst*/, int32 value)
{
    evReg.Write (FATSPTR, 0, 0x80 | value);
    evReg.Write (TGD12EV, 0, 0xA000A0);
    evReg.Write (TGD34EV, 0, 0xA000A0);
    evReg.Write (TGR12EV, 0, 0xA000A0);
    evReg.Write (TGR34EV, 0, 0xA000A0);
}

int32 rd_FATGEV_NOA (reg_names /*reg*/, int32 inst)
{
    return evReg.Read (FATSPTR, inst);
}

void config_FATGEV_NOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATGEV_NOA;
    wset[EVr_AllPinWriteReg] = wr_FATGEV_NOA_APW;
    wset[EVr_StoredStateReg] = wr_FATGEV_NOA;
    wset[EVr_AllPinWriteSSReg] = wr_FATGEV_NOA_APW;
    evReg.Configure (reg, rd_FATGEV_NOA, wset);
}

/* ******************************************************************** */

static int32 read_PTS_PER () {

    return (ev_conf.GetBasePeriodStepsLR ());
}

int32 rd_PTS_PER (reg_names /*reg*/, int32 /*instance*/)
{
    return (read_PTS_PER());  /* just return the cached base period value in 0.1Hz steps */
}

void wr_PTS_PER (reg_names /*reg*/, int32 /*instance*/, int32 steps)	
{
    ev_conf.SetBasePeriod (steps);
}

void
config_PTS_PER (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PTS_PER;
    wset[EVr_AllPinWriteReg] = wr_PTS_PER;
    wset[EVr_StoredStateReg] = wr_PTS_PER;
    wset[EVr_AllPinWriteSSReg] = wr_PTS_PER;
    evReg.Configure (reg, rd_PTS_PER, wset);
}

/* ******************************************************************** */

int32 rd_BASE_PER (reg_names /*reg*/, int32 /*instance*/)
{
    return (read_PTS_PER());  /* just return the cached base period value in 0.1Hz steps */
}

void wr_BASE_PER (reg_names /*reg*/, int32 /*instance*/, int32 steps)	
{
    if (ev_conf.SetBasePeriod (steps))
	ev_conf.UpdateRTD ();
}

void
config_BASE_PER (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_BASE_PER;
    wset[EVr_AllPinWriteReg] = wr_BASE_PER;
    wset[EVr_StoredStateReg] = wr_BASE_PER;
    wset[EVr_AllPinWriteSSReg] = wr_BASE_PER;
    evReg.Configure (reg, rd_BASE_PER, wset);
}

/* ******************************************************************** */

static int base_per_2_val;

int32 rd_BASE_PER_2 (reg_names /*reg*/, int32 /*instance*/)
{
    return base_per_2_val; // temp code
//return (read_PTS_PER());  /* just return the cached base period value in 0.1Hz steps */
}

void wr_BASE_PER_2 (reg_names /*reg*/, int32 /*instance*/, int32 steps)	
{
     base_per_2_val = steps; // temp code
     ev_set_refclk_freq (1, steps);
    //    if (ev_conf.SetBasePeriod (steps))
    //	ev_conf.UpdateRTD ();
}

void wr_BASE_PER_2_SS (reg_names /*reg*/, int32 /*instance*/, int32 /*steps*/)
{
    //if (ev_conf.SetBasePeriod (steps))
    //	ev_conf.UpdateRTD ();
}


void
config_BASE_PER_2 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_BASE_PER_2;
    wset[EVr_AllPinWriteReg] = wr_BASE_PER_2;
    wset[EVr_StoredStateReg] = wr_BASE_PER_2_SS;
    wset[EVr_AllPinWriteSSReg] = wr_BASE_PER_2_SS;
    evReg.Configure (reg, rd_BASE_PER_2, wset);
}

/* ***************************************************************************** */

void wr_PEPINFUN (reg_names /*reg_name*/, int32 instance, int32 value)
{
    if (value & 0x8)                          /* Loadmode changing */
        evReg.Write (PEMODE, instance, evP_FunVxMode[value & 7]);	// As PEMODE is s/w psuedo register, use evReg.Write instead of evReg.Write
    if (value & 0xA0)                         /* Measure and DCL relay */
        evReg.Write (PERLY, instance, ((value >> 4) & 0xF));
}
 
int32 rd_PEPINFUN (reg_names /*reg_name*/, int32 instance)
{
    int ModeData =0, ii = 0;
 
    int ret = 0;

    /* Process LoadMode */
    ModeData = evReg.Read (PEMODE, instance);	// As PEMODE is s/w psuedo register, use evReg.Read instead of evReg.Read
    ModeData = ModeData & evP_FunVxModeMask;
    for (ii = 0; ii < sizeof (evP_FunVxMode) / sizeof (int); ii++) {
	if (ModeData == (evP_FunVxMode[ii] & evP_FunVxModeMask))
	    break;
    }
    ret |= (ii & 0x7);

    int Relays = evReg.Read (PERLY, instance) ;  /* Measure and DCL relay */
        
    ret |= ((Relays << 4) & 0xF0);

    if((ev_conf.GetFXBoardChanMap (instance) == EVb_PECFXHV) || (ev_conf.GetFXBoardChanMap (instance) == EVb_PECHS)
	|| (ev_conf.GetFXBoardChanMap (instance) == EVb_PECFX2)) {
	int active = ev_GetActiveInstrument(instance);
	ret |= (active << 8);
    }
    // PPMU HiZ Mode bit
    if (ev_conf.GetPPmuHiZMode (instance))
    {
	int32 ppmucr = evReg.Read (PPMUCR, instance);
	if (!(ppmucr & EVr_PPMU_MASK) && !(ppmucr & EVr_PPMU_VFORCE_BIT)) // if PPMU is disabled and in voltage force mode
	    ret |= (0x1 << 10);
    }

    return ret;
}   
 
void config_PEPINFUN (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PEPINFUN;
    wset[EVr_AllPinWriteReg] = wr_PEPINFUN;
    wset[EVr_StoredStateReg] = wr_PEPINFUN;
    wset[EVr_AllPinWriteSSReg] = wr_PEPINFUN;
    evReg.Configure (reg, rd_PEPINFUN, wset);
}

/* ***************************************************************************** */

int32 rd_PEXBID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x08000000;
    return ret;
}   
 
void config_PEXBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_PEXBID, wset);
}

/* ***************************************************************************** */

int32 rd_VXBDID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x08000000;
    return ret;
}   
 
void config_VXBDID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_VXBDID, wset);
}

/* ***************************************************************************** */

int32 rd_FACBID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x08000000;
    return ret;
}   
 
void config_FACBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_FACBID, wset);
}

/* ***************************************************************************** */

int32 rd_TMBBID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x10000000;
    return ret;
}   
 
void config_TMBBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_TMBBID, wset);
}

/* ***************************************************************************** */

int32 rd_PSBID (reg_names /*reg_name*/, int32 instance)
{
    if ((instance >= ev_FIRST_PS) && (instance <= ev_LAST_PS)) {
    	if ((instance >= DPS1) && (instance <= DPS12))
       	    return ((EVb_SDPS << 24) | (1 << 19));
    	if ((instance >= CPS1) && (instance <= CPS32))
       	    return ((EVb_SCPS << 24) | (1 << 19));
    	if ((instance >= PPS1) && (instance <= PPS32))
       	    return ((EVb_SCPS << 24) | (1 << 19));    // dont know if is PPS or not?
    }
    return 0;
}
 
void config_PSBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_PSBID, wset);
}

/* ***************************************************************************** */

int32 rd_HSIOXBID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x20000000;
    return ret;
}   
 
void config_HSIOXBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_HSIOXBID, wset);
}

/* ***************************************************************************** */

int32 rd_PETMU (reg_names /*reg_name*/, int32 instance)
{
  int chdata = ((instance >> 1 ) & 7 ) | 0x8;
  // Temporary code - This need to be updated for FX1
  //  evReg.Write (PETMUX, instance, chdata | (chdata << 4));
  //int PETMU_data =  evReg.Read (PETMUCH, instance);
  int PETMU_data =0;

  return PETMU_data;
}
 
void wr_PETMU(reg_names /*reg_name*/, int32 instance, int32 /*value*/)
{
  int chdata = ((instance >> 1 ) & 7 ) | 0x8;
  // Temporary code - This need to be updated for FX1
  // evReg.Write (PETMUX, instance, chdata | (chdata << 4));
  //evReg.Write (PETMUCH, instance, value);
}
 

void config_PETMU (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PETMU;
    wset[EVr_AllPinWriteReg] = wr_PETMU;
    wset[EVr_StoredStateReg] = wr_PETMU;
    wset[EVr_AllPinWriteSSReg] = wr_PETMU;
    evReg.Configure (reg, rd_PETMU, wset);
}

/* ***************************************************************************** */

int32 rd_CPMALOG (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = evReg.Read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return evReg.Read (CPMALD, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_CPMALOG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_CPMALOG, wset);
}

/* ***************************************************************************** */

int32 rd_DPMALOG (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = evReg.Read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return evReg.Read (DPMALD, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_DPMALOG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg] = wr_NO_WRITE;
    wset[EVr_StoredStateReg] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_DPMALOG, wset);
}

/* ***************************************************************************** */

void wr_VSEGEN (reg_names /* reg */, int32 /* instance */, int32 value)
{
	// No longer used
}

void wr_VSEGEN_SS (reg_names reg, int32 instance, int32 value)
{
	// No longer used
}

void config_VSEGEN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_VSEGEN;
    wset[EVr_AllPinWriteReg] = wr_VSEGEN;
    wset[EVr_StoredStateReg] = wr_VSEGEN_SS;
    wset[EVr_AllPinWriteSSReg] = wr_VSEGEN_SS;
    evReg.Configure (reg, rd_ZERO, wset);
}

/* ***************************************************************************** */

int32 rd_SQCPM (reg_names /* reg */, int32 /* instance */)
{
    return EVr_SQCPM_RESERVED_ADDR;
}

void wr_SQCPM (reg_names /* reg */, int32 /* instance */, int32 value)
{
    // Cache the DPASTR before setting it
    int32 saved_dpastr = evReg.Read (DPASTR, 0);
    // Program the CPM END Seqence table entry
    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX);
    evReg.Write (DPASTR, 0, EVr_SQCPM_RESERVED_ADDR);
    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX);
    evReg.Write (SQSO, 0, EVP_SEQ_CPM_PAT);
    evReg.Write (SQSA, 0, EVP_SEQ_END_BIT);
    evReg.Write (SQCN, 0, value);
    // Now program the Sequence start/stop addresses
    evReg.Write (SQST, 0, EVr_SQCPM_RESERVED_ADDR);
    // As SQSP is s/w psuedo register, use evReg.Write instead of evReg.Write
    evReg.Write (SQSP, 0, EVr_SQCPM_RESERVED_ADDR);
    // Restore the cached DPASTR pointer
    evReg.Write (DPASTR, 0, saved_dpastr);
}

void config_SQCPM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_SQCPM;
    wset[EVr_AllPinWriteReg] = wr_SQCPM;
    wset[EVr_StoredStateReg] = wr_SQCPM;
    wset[EVr_AllPinWriteSSReg] = wr_SQCPM;
    evReg.Configure (reg, rd_SQCPM, wset);
}

/* ***************************************************************************** */

int32 rd_SEGCXT (reg_names /* reg */, int32 /* instance */)
{
    return 0;
}

void wr_SEGCXT (reg_names /* reg */, int32 /* instance */, int32 value)
{
	// No longer used
}

void wr_SEGCXT_SS (reg_names reg, int32 instance, int32 value)
{
	// No longer used
}

void config_SEGCXT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_SEGCXT;
    wset[EVr_AllPinWriteReg] = wr_SEGCXT;
    wset[EVr_StoredStateReg] = wr_SEGCXT_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SEGCXT_SS;
    evReg.Configure (reg, rd_SEGCXT, wset);
}

/* ***************************************************************************** */

// Note : SPEDIFF is not supported on FX1 tester.
void config_SPEDIFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg  ] = wr_NO_WRITE;
    wset[EVr_StoredStateReg  ] = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_ZERO, wset);
}

/* ***************************************************************************** */

#define EVc_SSVER_LSB		2.5e-12
#define EVc_SSVER_COARSE_LSB	90e-12
#define EVc_SSVER_FINE_LSB	2.5e-12
#define EVc_SS_EXT_OFFSET	((int32) (2e-9 / EVc_SSVER_LSB))

static void evComputeSSCal(int32 value, const tr_float_t *CBits, const tr_float_t *FBits, int32 &coarse, int32 &fine)
{
    tr_float_t fval = value * EVc_SSVER_LSB;
    if ((CBits != NULL) && (FBits != NULL)) {
    	coarse = 0;
	int ii = 0;
    	for (ii = (EVc_NUM_SS_VERN_BITS - 1); ii >= 0; ii--) {
            if (fval >= CBits[ii]) {
            	fval -= CBits[ii];
            	coarse |= (1 << ii);
            }
    	}
    	fine = 0;
    	for (ii = (EVc_NUM_SS_VERN_BITS - 1); ii >= 0; ii--) {
            if (fval >= FBits[ii]) {
            	fval -= FBits[ii];
            	fine |= (1 << ii);
            }
	}
    }
    else {
    	coarse = int32 (fval / EVc_SSVER_COARSE_LSB);
    	double rem = fval - (coarse * EVc_SSVER_COARSE_LSB);
    	fine = int32 (rem / EVc_SSVER_FINE_LSB);
    }
}

static int32 evReadSSCal(int32 coarse, int32 fine, const tr_float_t *CBits, const tr_float_t *FBits)
{
    int32 ret = 0;
    
    if ((CBits != NULL) && (FBits != NULL)) {
	tr_float_t val = 0.0;
	int ii = 0;
    	for (ii = (EVc_NUM_SS_VERN_BITS - 1); ii >= 0; ii--)
	    if (coarse & (1 << ii))
		val += CBits[ii];
    	for (ii = (EVc_NUM_SS_VERN_BITS - 1); ii >= 0; ii--)
	    if (fine & (1 << ii))
		val += FBits[ii];
	ret = (int32)(val / EVc_SSVER_LSB);
    }
    else {
    	double val = coarse * EVc_SSVER_COARSE_LSB;
    	ret = (int32)((val / EVc_SSVER_LSB) + fine);
    }
    return ret;
}

static int32 ev_PETMUCH_Mask[] = { 0x18, 0x3 };

/* We update the RTD value with the user offset for the clock delay and the
   data vernier value for the pin. */

static void evUpdateRtdValues(int32 tch, int32 value, boolean IsExternal = FALSE)
{
    int32 pediff = ev_conf.GetCachedPEDIFF(tch);
    if (pediff & 0x2000) {
    	tr_float_t fclock = value * EVc_SSVER_LSB;
	boolean IsExternal1 = IsExternal;
	 // Temporary code - This need to be updated for FX1
	//	int32 petmuch = evReg.Read(PETMUCH, tch);
//	for (int ii = 0; ii < 2; ii++) {
//	    if (petmuch & ev_PETMUCH_Mask[ii]) {		/* only if it's enabled to source sync */
	//	    	int32 rtd_val = ev_conf.GetRtdValue(0, tch+ii);
		//	    	tr_float_t frtd = (rtd_val / ev_conf.GetMarkerMulti()) - ev_conf.GetSSRtdAddition(tch+ii);

		//	    	tr_float_t fdata = evGetSSDataCal(tch+ii, (pediff & 0x10000) ? FALSE : TRUE, IsExternal, petmuch);
		//	    	if (fdata == TR_NO_FLOAT)
		  //	    	    fdata = 0.0;

		//	    	ev_conf.SetSSRtdAddition(tch+ii, fclock + fdata);
		//	    	tr_float_t fnew_rtd = fclock + frtd + fdata;
		//	    	int32 new_rtd_value = (int32)(fnew_rtd * ev_conf.GetMarkerMulti());
		//	    	evWriteRtdValue(tch+ii, new_rtd_value);
		//    }
    //	}
    }
}

/* ***************************************************************************** */

int32 rd_SSCVER (reg_names, int32 instance)
{
    int32 vbits = ev_conf.GetSSClkMode (instance);
    if (vbits != 0) {
	int bd = (((instance >= 0) && (instance < MAX_TESTER_PINS)) ? instance / PINS_PER_PE : 
			((instance >= SSCP0) && (instance <= SSCP_CLOCK)) ? instance - SSCP0 :
			((instance >= SSCN0) && (instance <= SSCN_CLOCK)) ? instance - SSCN0 : 0);
	boolean IsExternal = ((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK)) ? TRUE : FALSE;
	int32 offset = (IsExternal) ? EVc_SS_EXT_OFFSET : 0;		/* external clocks start at 2nS */
	 // Temporary code - This need to be updated for FX1
	/*	for (int ii = 0; ii < (PINS_PER_PE/2); ii++) {
	    if (vbits & (1 << ii)) {
		int32 tch = (bd * PINS_PER_PE) + (ii * 2);
    		int32 coarse = evReg.Read(PESSCCA, tch);
    		int32 fine = evReg.Read(PESSCFA, tch);
    		const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_ClkCoarse(tch);
    		const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_ClkFine(tch);
		int32 value = evReadSSCal(coarse, fine, cbits, fbits) - offset;
		if (value < 0)
		    value = 0;
		return value;
	    }
	} */
    }
    return 0;
}

void wr_SSCVER(reg_names, int32 instance, int32 value)
{
    int32 vbits = ev_conf.GetSSClkMode (instance);
    if (vbits != 0) {
    	int32 coarse, fine;
	int bd = (((instance >= 0) && (instance < MAX_TESTER_PINS)) ? instance / PINS_PER_PE : 
			((instance >= SSCP0) && (instance <= SSCP_CLOCK)) ? instance - SSCP0 :
			((instance >= SSCN0) && (instance <= SSCN_CLOCK)) ? instance - SSCN0 : 0);
	boolean IsExternal = ((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK)) ? TRUE : FALSE;
	ev_conf.SetSSClockValue(instance, value * EVc_SSVER_LSB);
	int32 real_value = (IsExternal) ? value + EVc_SS_EXT_OFFSET : value;	/* external clock starts at 2nS */
	for (int ii = 0; ii < (PINS_PER_PE/2); ii++) {
	    if (vbits & (1 << ii)) {
		int32 tch = (bd * PINS_PER_PE) + (ii * 2);
    		const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_ClkCoarse(tch);
    		const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_ClkFine(tch);
    		evComputeSSCal(real_value, cbits, fbits, coarse, fine);
		 // Temporary code - This need to be updated for FX1
		//	evReg.Write(PESSCCA, tch, coarse);
		// 	evReg.Write(PESSCFA, tch, fine);
		evUpdateRtdValues(tch, value, IsExternal);
	    }
	}
    }
}

void wr_SSCVER_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
}

void config_SSCVER (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_SSCVER;
    wset[EVr_AllPinWriteReg] = wr_SSCVER;
    wset[EVr_StoredStateReg] = wr_SSCVER_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SSCVER_SS;
    evReg.Configure (reg, rd_SSCVER, wset);
}


int32 rd_RCVER (reg_names, int32 /*instance*/)
{
    return 0;
}

void wr_RCVER(reg_names, int32 instance, int32 value)
{
}

void wr_RCVER_SS (reg_names reg, int32 instance, int32 value)
{
}

void config_RCVER (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_RCVER;
    wset[EVr_AllPinWriteReg] = wr_RCVER;
    wset[EVr_StoredStateReg] = wr_RCVER_SS;
    wset[EVr_AllPinWriteSSReg] = wr_RCVER_SS;
    evReg.Configure (reg, rd_RCVER, wset);
}
/* ***************************************************************************** */

int32 rd_SSHVER (reg_names, int32 instance)
{
  int32 coarse = 0,fine = 0;
     // Temporary code - This need to be updated for FX1
  // coarse = evReg.Read(PESSHCA, instance);
  // fine = evReg.Read(PESSHFA, instance);
    const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_CHCoarse(instance);
    const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_CHFine(instance);
     return evReadSSCal(coarse, fine, cbits, fbits);
}

void wr_SSHVER(reg_names /*reg_name*/, int32 instance, int32 value)
{
   if (value == 0xFFFE)  //This is to allow the cal factor to be cleared
   {
      ev_scal.GetTiming()->LoadCell(instance, EVc_BFT_SS_IntClkOff_DDRH, 0, 0.0);
      ev_scal.GetTiming()->LoadCell(instance, EVc_BFT_SS_ExtClkOff_DDRH, 0, 0.0);
   }
    const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_CHCoarse(instance);
    const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_CHFine(instance);
    int32 coarse, fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
}

void wr_SSHVER_SS (reg_names, int32 instance, int32 value)
{
    const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_CHCoarse(instance);
    const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_CHFine(instance);
    int32 coarse, fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
}

void config_SSVERDDRH (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_SSHVER;
    wset[EVr_AllPinWriteReg] = wr_SSHVER;
    wset[EVr_StoredStateReg] = wr_SSHVER_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SSHVER_SS;
    evReg.Configure (reg, rd_SSHVER, wset);
}

/* ***************************************************************************** */

int32 rd_SSLVER (reg_names, int32 instance)
{
  int32 coarse=0 ,fine =0;
    const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_CLCoarse(instance);
    const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_CLFine(instance);
    return evReadSSCal(coarse, fine, cbits, fbits);
}

void wr_SSLVER(reg_names /*reg_name*/, int32 instance, int32 value)
{
   if (value == 0xFFFE)  //This is to allow the cal factor to be cleared
   {
      ev_scal.GetTiming()->LoadCell(instance, EVc_BFT_SS_IntClkOff_DDRL, 0, 0.0);
      ev_scal.GetTiming()->LoadCell(instance, EVc_BFT_SS_ExtClkOff_DDRL, 0, 0.0);
   }
    const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_CLCoarse(instance);
    const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_CLFine(instance);
    int32 coarse, fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
}

void wr_SSLVER_SS (reg_names, int32 instance, int32 value)
{
    const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_CLCoarse(instance);
    const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_CLFine(instance);
    int32 coarse , fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
}

void config_SSVERDDRL (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_SSLVER;
    wset[EVr_AllPinWriteReg] = wr_SSLVER;
    wset[EVr_StoredStateReg] = wr_SSLVER_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SSLVER_SS;
    evReg.Configure (reg, rd_SSLVER, wset);
}

/* ***************************************************************************** */

int32 rd_SSVERSDR (reg_names, int32 instance)
{
    int32 coarse =0 , fine =0 ;
    const tr_float_t *cbits = (instance & 1) ? ev_scal.GetTiming()->GetSS_CLCoarse(instance) : ev_scal.GetTiming()->GetSS_CHCoarse(instance);
    const tr_float_t *fbits = (instance & 1) ? ev_scal.GetTiming()->GetSS_CLFine(instance) : ev_scal.GetTiming()->GetSS_CHFine(instance);
    return evReadSSCal(coarse, fine, cbits, fbits);
}

void wr_SSVERSDR(reg_names /*reg_name*/, int32 instance, int32 value)
{
   if (value == 0xFFFE)  //This is to allow the cal factor to be cleared
   {
      ev_scal.GetTiming()->LoadCell(instance, EVc_BFT_SS_IntClkOff_SDR, 0, 0.0);
      ev_scal.GetTiming()->LoadCell(instance, EVc_BFT_SS_ExtClkOff_SDR, 0, 0.0);
   }
    const tr_float_t *cbits = (instance & 1) ? ev_scal.GetTiming()->GetSS_CLCoarse(instance) : ev_scal.GetTiming()->GetSS_CHCoarse(instance);
    const tr_float_t *fbits = (instance & 1) ? ev_scal.GetTiming()->GetSS_CLFine(instance) : ev_scal.GetTiming()->GetSS_CHFine(instance);
    int32 coarse, fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
}

void wr_SSVERSDR_SS (reg_names, int32 instance, int32 value)
{
    const tr_float_t *cbits = (instance & 1) ? ev_scal.GetTiming()->GetSS_CLCoarse(instance) : ev_scal.GetTiming()->GetSS_CHCoarse(instance);
    const tr_float_t *fbits = (instance & 1) ? ev_scal.GetTiming()->GetSS_CLFine(instance) : ev_scal.GetTiming()->GetSS_CHFine(instance);
    int32 coarse, fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
}

void config_SSVERSDR (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_SSVERSDR;
    wset[EVr_AllPinWriteReg] = wr_SSVERSDR;
    wset[EVr_StoredStateReg] = wr_SSVERSDR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SSVERSDR_SS;
    evReg.Configure (reg, rd_SSVERSDR, wset);
}

/* ***************************************************************************** */

int32 rd_DCTestReg (reg_names reg, int32 instance)
{
    return ev_conf.GetDCTestCacheValue (reg, instance);
}

void wr_DCTestReg (reg_names reg, int32 instance, int32 value)
{
    ev_conf.UpdateDCTestCache (reg, instance, value);
}

void wr_DCTestReg_AP (reg_names reg, int32 instance, int32 value)
{
    ev_conf.UpdateDCTestCache (reg, instance, value, FALSE, TRUE);
}

void wr_DCTestReg_SS (reg_names reg, int32 instance, int32 value)
{
    ev_conf.UpdateDCTestCache (reg, instance, value, TRUE);
}

void wr_DCTestReg_SS_AP (reg_names reg, int32 instance, int32 value)
{
    ev_conf.UpdateDCTestCache (reg, instance, value, TRUE, TRUE);
}

void config_SWCLRCACHE (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWFORCEVALI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWFORCEVALV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWFORCERNGI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWFORCERNGV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWMEASRNGI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWMEASRNGV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWLOCLAMPI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWLOCLAMPV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWHICLAMPI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWHICLAMPV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWLOLIMITI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWLOLIMITV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWHILIMITI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

void config_SWHILIMITV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCTestReg;
    wset[EVr_AllPinWriteReg]   = wr_DCTestReg_AP;
    wset[EVr_StoredStateReg]   = wr_DCTestReg_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCTestReg_SS_AP;
    evReg.Configure (reg, rd_DCTestReg, wset);
}

/* ***************************************************************************** */
int32 rd_SSMD (reg_names /*reg*/, int32 instance)
{
    return ev_conf.GetMCLSSDataMode (instance, TRUE);
}

void wr_SSMD (reg_names /*reg*/, int32 instance, int32 value)
{
    if (value & 0x20) {
	int32 bibb_val = (value & 0x10) ? (EVs_SS_CNTRL_WP | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_WP;
	int ddr_mode = ev_conf.SetMCLSSDataMode (instance, value & 0x1f);
	if (ddr_mode == EVs_PIN_IS_DDR3) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	}
	else if (ddr_mode == EVs_PIN_IS_DDR4) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	}
	else {
	  // evReg.Write (PEBIBBCT, instance, bibb_val);
	}
    }
}

void wr_SSMD_AP (reg_names /*reg*/, int32 instance, int32 value)
{
    if (value & 0x20) {
	int32 bibb_val = (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_WP | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_WP;
	int ddr_mode = ev_conf.SetMCLSSDataMode (instance, value & 0x1F);
	if (ddr_mode == EVs_PIN_IS_DDR3) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	}
	else if (ddr_mode == EVs_PIN_IS_DDR4) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	}
	else {
	  // evReg.Write (PEBIBBCT, instance, bibb_val);
	}
    }
}

void wr_SSMD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    if (value & 0x20) {
	int32 bibb_val = (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_WP | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_WP;
	int ddr_mode = ev_conf.SetMCLSSDataMode (instance, value & 0x1f);
	if (ddr_mode == EVs_PIN_IS_DDR3) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	}
	else if (ddr_mode == EVs_PIN_IS_DDR4) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	}
	else {
	  //  tr_write_SS (PEBIBBCT, instance, bibb_val);
	}
    }
}
 
void wr_SSMD_SS_AP (reg_names /*reg*/, int32 instance, int32 value)
{
    if (value & 0x20) {
	int32 bibb_val = (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_WP | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_WP;
	int ddr_mode = ev_conf.SetMCLSSDataMode (instance, value & 0x1f);
	if (ddr_mode == EVs_PIN_IS_DDR3) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	}
	else if (ddr_mode == EVs_PIN_IS_DDR4) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	}
	else {
	  // tr_write_SS (PEBIBBCT, instance, bibb_val);
	}
    }
}
 
void
config_SSMD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_SSMD;
    wset[EVr_AllPinWriteReg] = wr_SSMD_AP;
    wset[EVr_StoredStateReg] = wr_SSMD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SSMD_SS_AP;
    evReg.Configure (reg, rd_SSMD, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefIRange (reg_names /* reg */, int32 instance)
{
    int32 return_value = 0;
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	return_value = evReg.Read (PPMUCR, instance) & EVr_FX1_PPMU_IRANGE_MASK;
    }
    return (return_value);
}

void wr_DCRefIRange (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	evReg.Write (PPMUCR, instance, value);
	ev_conf.UpdateDCRefCache (SWIREFRNG, instance, value);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWIREFRNG, instance, value);
    }
}

void wr_DCRefIRange_SS (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	evReg.Write (PPMUCR, instance, value);
	ev_conf.UpdateDCRefCache (SWIREFRNG, instance, value, TRUE, FALSE);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWIREFRNG, instance, value, TRUE, FALSE);
    }
}

void config_SWIREFRNG (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefIRange;
    wset[EVr_AllPinWriteReg]   = wr_DCRefIRange;
    wset[EVr_StoredStateReg]   = wr_DCRefIRange_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefIRange_SS;
    evReg.Configure (reg, rd_DCRefIRange, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefVRange (reg_names /* reg */, int32 /* instance */)
{
    return 0;
}

void wr_DCRefVRange (reg_names /* reg */, int32 instance, int32  value )
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// No voltage range. Set the Highest Current range (50mA)
	evReg.Write (PPMUCR, instance, EVr_PPMU_25MA_RANGE);
	ev_conf.UpdateDCRefCache (SWVREFRNG, instance, EVr_PPMU_25MA_RANGE);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWVREFRNG, instance, value);
    }
}

void wr_DCRefVRange_SS (reg_names /* reg */, int32 instance, int32  value )
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// No voltage range. Set the Highest Current range (50mA)
	evReg.Write (PPMUCR, instance, EVr_PPMU_25MA_RANGE);
	ev_conf.UpdateDCRefCache (SWVREFRNG, instance, EVr_PPMU_25MA_RANGE, TRUE, FALSE);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWVREFRNG, instance, value, TRUE, FALSE);
    }
}

void config_SWVREFRNG (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefVRange;
    wset[EVr_AllPinWriteReg]   = wr_DCRefVRange;
    wset[EVr_StoredStateReg]   = wr_DCRefVRange_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefVRange_SS;
    evReg.Configure (reg, rd_DCRefVRange, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefVClampLow (reg_names /* reg */, int32 instance)
{
    int32 return_value = 0;
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	return_value = evReg.Read (PEPPCL, instance);
    }
    return (return_value);
}

void wr_DCRefVClampLow (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	if (value < EVr_FX1_PPMU_CLAMP_LO) {
	    value = EVr_FX1_PPMU_CLAMP_LO;
	}
	else if (value > EVr_FX1_PPMU_CLAMP_HI) {
	    value = EVr_FX1_PPMU_CLAMP_HI;
	}
	evReg.Write (PEPPCL, instance, value);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWVREFCLAMPLO, instance, value);
    }
}

void config_SWVREFCLAMPLO (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefVClampLow;
    wset[EVr_AllPinWriteReg]   = wr_DCRefVClampLow;
    wset[EVr_StoredStateReg]   = wr_DCRefVClampLow;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefVClampLow;
    evReg.Configure (reg, rd_DCRefVClampLow, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefVClampHigh (reg_names /* reg */, int32 instance)
{
    int32 return_value = 0;
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	    return_value = evReg.Read (PEPPCH, instance);
    }
    return (return_value);
}

void wr_DCRefVClampHigh (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	if (value < EVr_FX1_PPMU_CLAMP_LO) {
	    value = EVr_FX1_PPMU_CLAMP_LO;
	}
	else if (value > EVr_FX1_PPMU_CLAMP_HI) {
	    value = EVr_FX1_PPMU_CLAMP_HI;
	}
	evReg.Write (PEPPCH, instance, value);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWVREFCLAMPHI, instance, value);
    }
}

void config_SWVREFCLAMPHI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefVClampHigh;
    wset[EVr_AllPinWriteReg]   = wr_DCRefVClampHigh;
    wset[EVr_StoredStateReg]   = wr_DCRefVClampHigh;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefVClampHigh;
    evReg.Configure (reg, rd_DCRefVClampHigh, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefIClampLow (reg_names /* reg */, int32 /* instance */)
{
    return 0;
}

void wr_DCRefIClampLow (reg_names /* reg */, int32 instance, int32  value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// No current clamps. Put the voltage clamp to lowest value
	evReg.Write (PEPPCL, instance, EVr_FX1_PPMU_CLAMP_LO);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWIREFCLAMPLO, instance, value);
    }
}

void config_SWIREFCLAMPLO (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefIClampLow;
    wset[EVr_AllPinWriteReg]   = wr_DCRefIClampLow;
    wset[EVr_StoredStateReg]   = wr_DCRefIClampLow;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefIClampLow;
    evReg.Configure (reg, rd_DCRefIClampLow, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefIClampHigh (reg_names /* reg */, int32 /* instance */)
{
    return 0;
}

void wr_DCRefIClampHigh (reg_names /* reg */, int32 instance, int32  value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// No current clamps. Put the voltage clamp to highest value
	evReg.Write (PEPPCH, instance, EVr_FX1_PPMU_CLAMP_HI);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWIREFCLAMPHI, instance, value);
    }
}

void config_SWIREFCLAMPHI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefIClampHigh;
    wset[EVr_AllPinWriteReg]   = wr_DCRefIClampHigh;
    wset[EVr_StoredStateReg]   = wr_DCRefIClampHigh;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefIClampHigh;
    evReg.Configure (reg, rd_DCRefIClampHigh, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefModeV (reg_names /* reg */, int32 instance)
{
    int32 return_value = 0;
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	int32 ppmucr_value = evReg.Read (PPMUCR, instance);
	return_value = (ppmucr_value & EVr_PPMU_VFORCE_BIT) ? 1 : 0;
    }
    else if(ev_VI_TM::ValidVI(instance)){
	return 1;	
    }
    return (return_value);
}

void wr_DCRefModeV (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// Force Voltage Mode
	evReg.Write (PPMUCR, instance, EVr_PPMU_VFORCE_MODE);	// Force Voltage
	ev_conf.UpdateDCRefCache (SWDCREFMDV, instance, EVr_PPMU_VFORCE_MODE);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWDCREFMDV, instance, value);
    }
}

void wr_DCRefModeV_SS (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// Force Voltage Mode
	evReg.Write (PPMUCR, instance, EVr_PPMU_VFORCE_MODE);	// Force Voltage
	ev_conf.UpdateDCRefCache (SWDCREFMDV, instance, EVr_PPMU_VFORCE_MODE, TRUE, FALSE);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWDCREFMDV, instance, value, TRUE, FALSE);
    }
}

void config_SWDCREFMDV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefModeV;
    wset[EVr_AllPinWriteReg]   = wr_DCRefModeV;
    wset[EVr_StoredStateReg]   = wr_DCRefModeV_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefModeV_SS;
    evReg.Configure (reg, rd_DCRefModeV, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefModeI (reg_names /* reg */, int32 instance)
{
    int32 return_value = 0;
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	int32 ppmucr_value = evReg.Read (PPMUCR, instance);
	return_value = (ppmucr_value & EVr_PPMU_VFORCE_BIT) ? 0 : 1;
    }
    else if(ev_VI_TM::ValidVI(instance)){
	return 0;	
    }
    return (return_value);
}

void wr_DCRefModeI (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	evReg.Write (PPMUCR, instance, EVr_PPMU_IFORCE_MODE);	// Force Current
	ev_conf.UpdateDCRefCache (SWDCREFMDI, instance, EVr_PPMU_IFORCE_MODE);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWDCREFMDI, instance, value);
    }
}

void wr_DCRefModeI_SS (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	evReg.Write (PPMUCR, instance, EVr_PPMU_IFORCE_MODE);	// Force Current
	ev_conf.UpdateDCRefCache (SWDCREFMDI, instance, EVr_PPMU_IFORCE_MODE, TRUE, FALSE);
    }
    else if(ev_VI_TM::ValidVI(instance)){
	ev_conf.UpdateDCRefCache (SWDCREFMDI, instance, value, TRUE, FALSE);
    }
}

void config_SWDCREFMDI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefModeI;
    wset[EVr_AllPinWriteReg]   = wr_DCRefModeI;
    wset[EVr_StoredStateReg]   = wr_DCRefModeI_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefModeI_SS;
    evReg.Configure (reg, rd_DCRefModeI, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefFI (reg_names /* reg */, int32 instance) {
    
    int32 return_value = 0;
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	return_value = evReg.Read (PEPPMUFI, instance);
    }
    
    return return_value;    
}

void wr_DCRefFI (reg_names /* reg */, int32 instance, int32 value) {
    
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
  	evReg.Write (PEPPMUFI, instance, value);
	ev_conf.UpdateDCRefCache (SWDCREFFI, instance, value); 
    }
    else if(ev_VI_TM::ValidVI(instance)) {
	ev_conf.UpdateDCRefCache (SWDCREFFI, instance, value);
    }
}

void wr_DCRefFI_SS (reg_names /* reg */, int32 instance, int32 value) {

    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
  	evReg.Write (PEPPMUFI, instance, value);
	ev_conf.UpdateDCRefCache (SWDCREFFI, instance, value); 
    }
    else if(ev_VI_TM::ValidVI(instance)) {
	ev_conf.UpdateDCRefCache (SWDCREFFI, instance, value, TRUE, FALSE);
    }
}

void config_SWDCREFFI (reg_names reg) {    
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefFI;
    wset[EVr_AllPinWriteReg]   = wr_DCRefFI;
    wset[EVr_StoredStateReg]   = wr_DCRefFI_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefFI_SS;
    evReg.Configure (reg, rd_DCRefFI, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefFV (reg_names /* reg */, int32 instance) {

    int32 return_value = 0;
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	return_value = evReg.Read (PEPPMUFV, instance);
    }

    return return_value;
}

void wr_DCRefFV (reg_names /* reg */, int32 instance, int32 value) {

    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
  	evReg.Write (PEPPMUFV, instance, value);
	ev_conf.UpdateDCRefCache (SWDCREFFV, instance, value); 
    }
    else if(ev_VI_TM::ValidVI(instance)) {
	ev_conf.UpdateDCRefCache (SWDCREFFV, instance, value);
    }
}

void wr_DCRefFV_SS (reg_names /* reg */, int32 instance, int32 value) {

    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
  	evReg.Write (PEPPMUFV, instance, value);
	ev_conf.UpdateDCRefCache (SWDCREFFV, instance, value); 
    }
    else if(ev_VI_TM::ValidVI(instance)) {
	ev_conf.UpdateDCRefCache (SWDCREFFV, instance, value);
    }
}

void config_SWDCREFFV (reg_names reg) {
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefFV;
    wset[EVr_AllPinWriteReg]   = wr_DCRefFV;
    wset[EVr_StoredStateReg]   = wr_DCRefFV_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefFV_SS;
    evReg.Configure (reg, rd_DCRefFV, wset);
}

/* ***************************************************************************** */

int32 rd_FATG1_IES1H (reg_names, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void wr_FATG1_IES1H (reg_names, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_HIGH, inst, TRUE);
}

void config_FATG1_IES1H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_FATG1_IES1H;
    wset[EVr_AllPinWriteReg]   = wr_FATG1_IES1H;
    wset[EVr_StoredStateReg]   = wr_FATG1_IES1H;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_IES1H;
    evReg.Configure (reg, rd_FATG1_IES1H, wset);
}

/* ***************************************************************************** */

int32 rd_FATG1_IES1L (reg_names, int32 inst)
{
    return ev_rd_marker(TGR1, inst, EV_T1_COMPARE);
}

void wr_FATG1_IES1L (reg_names, int32 inst, int32 value)
{
    ev_wr_marker(TGR1, value, TGR12EV, EVx_ES1_LOW, inst, TRUE);
}

void config_FATG1_IES1L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_FATG1_IES1L;
    wset[EVr_AllPinWriteReg]   = wr_FATG1_IES1L;
    wset[EVr_StoredStateReg]   = wr_FATG1_IES1L;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_IES1L;
    evReg.Configure (reg, rd_FATG1_IES1L, wset);
}

/* ***************************************************************************** */

int32 rd_FATG2_IES2H (reg_names, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void wr_FATG2_IES2H (reg_names, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_HIGH, inst, FALSE);
}

void config_FATG2_IES2H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_FATG2_IES2H;
    wset[EVr_AllPinWriteReg]   = wr_FATG2_IES2H;
    wset[EVr_StoredStateReg]   = wr_FATG2_IES2H;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_IES2H;
    evReg.Configure (reg, rd_FATG2_IES2H, wset);
}

/* ***************************************************************************** */

int32 rd_FATG2_IES2L (reg_names, int32 inst)
{
    return ev_rd_marker(TGR2, inst, EV_T2_COMPARE);
}

void wr_FATG2_IES2L (reg_names, int32 inst, int32 value)
{
    ev_wr_marker(TGR2, value, TGR12EV, EVx_ES2_LOW, inst, FALSE);
}

void config_FATG2_IES2L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_FATG2_IES2L;
    wset[EVr_AllPinWriteReg]   = wr_FATG2_IES2L;
    wset[EVr_StoredStateReg]   = wr_FATG2_IES2L;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_IES2L;
    evReg.Configure (reg, rd_FATG2_IES2L, wset);
}

/* ***************************************************************************** */

int32 rd_FATG3_IES1H (reg_names, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void wr_FATG3_IES1H (reg_names, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_HIGH, inst, TRUE);
}

void config_FATG3_IES1H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_FATG3_IES1H;
    wset[EVr_AllPinWriteReg]   = wr_FATG3_IES1H;
    wset[EVr_StoredStateReg]   = wr_FATG3_IES1H;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_IES1H;
    evReg.Configure (reg, rd_FATG3_IES1H, wset);
}

/* ***************************************************************************** */

int32 rd_FATG3_IES1L (reg_names, int32 inst)
{
    return ev_rd_marker(TGR3, inst, EV_T3_COMPARE);
}

void wr_FATG3_IES1L (reg_names, int32 inst, int32 value)
{
    ev_wr_marker(TGR3, value, TGR34EV, EVx_ES1_LOW, inst, TRUE);
}

void config_FATG3_IES1L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_FATG3_IES1L;
    wset[EVr_AllPinWriteReg]   = wr_FATG3_IES1L;
    wset[EVr_StoredStateReg]   = wr_FATG3_IES1L;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_IES1L;
    evReg.Configure (reg, rd_FATG3_IES1L, wset);
}

/* ***************************************************************************** */

int32 rd_FATG4_IES2H (reg_names , int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void wr_FATG4_IES2H (reg_names , int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_HIGH, inst, FALSE);
}

void config_FATG4_IES2H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_FATG4_IES2H;
    wset[EVr_AllPinWriteReg]   = wr_FATG4_IES2H;
    wset[EVr_StoredStateReg]   = wr_FATG4_IES2H;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_IES2H;
    evReg.Configure (reg, rd_FATG4_IES2H, wset);
}

/* ***************************************************************************** */

int32 rd_FATG4_IES2L (reg_names , int32 inst)
{
    return ev_rd_marker(TGR4, inst, EV_T4_COMPARE);
}

void wr_FATG4_IES2L (reg_names , int32 inst, int32 value)
{
    ev_wr_marker(TGR4, value, TGR34EV, EVx_ES2_LOW, inst, FALSE);
}

void config_FATG4_IES2L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_FATG4_IES2L;
    wset[EVr_AllPinWriteReg]   = wr_FATG4_IES2L;
    wset[EVr_StoredStateReg]   = wr_FATG4_IES2L;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_IES2L;
    evReg.Configure (reg, rd_FATG4_IES2L, wset);
}

/* ***************************************************************************** */


/* ***************************************************************************** */

void GetPemodeCacheUpdateValues (int32 old_PEMODE_value, int32 &value, int32 &restored_cached_PEMODE_value)
{
    if ((value & BIT_21) == 0) {
	value &= ~(BIT_20);		// mask out the HVTT field (if no WP)
	restored_cached_PEMODE_value |= (old_PEMODE_value & (BIT_20));
    }
    if ((value & BIT_17) == 0) {
	value &= ~(BIT_16);		// mask out the RL field (if no WP)
	restored_cached_PEMODE_value |= (old_PEMODE_value & (BIT_16));
    }
    if ((value & BIT_10) == 0) {
	value &= ~(BIT_9 | BIT_8);	// mask out the LOAD field (if no WP)
	restored_cached_PEMODE_value |= (old_PEMODE_value & (BIT_9 | BIT_8));
    }
    if ((value & BIT_6) == 0) {
	value &= ~(BIT_5 | BIT_4);	// mask out the DIO field (if no WP)
	restored_cached_PEMODE_value |= (old_PEMODE_value & (BIT_5 | BIT_4));
    }
    if ((value & BIT_3) == 0) {
	value &= ~(BIT_2 | BIT_1 | BIT_0);	// mask out the DHL field (if no WP)
	restored_cached_PEMODE_value |= (old_PEMODE_value & (BIT_2 | BIT_1 | BIT_0));
    }
}
 
int32 rd_PEMODE (reg_names /* reg */, int32 instance)
{
    // At present return the cached PEMODE value.
    // If that does not seems to work as other modifying DCLCR, FAFMTMD directly
    // update this service to interpret the PEMODE base on current setting of DCLCR and FAFMTMD.
    return (ev_conf.GetCachedPEMODE (instance));
}
 
void wr_PEMODE (reg_names /* reg */, int32 instance, int32 value)
{
    if (value & (BIT_21 | BIT_17 | BIT_10 | BIT_6 | BIT_3)) {
	value &= (0x0033077F);		// mask out unused/reserved fields
	int32 old_PEMODE_value = ev_conf.GetCachedPEMODE (instance);
	int32 restored_cached_PEMODE_value = 0;	// cached PEMODE value which needs to be restored (as not updated)
	GetPemodeCacheUpdateValues (old_PEMODE_value, value, restored_cached_PEMODE_value);
	boolean FAFMTMD_Data_changed = FALSE, program_PEVTRM = FALSE;
	int32 new_FAFMTMD_value = 0, new_PEVTRM_value = 0;
	if ((value & BIT_3) != 0) {
	    switch (value & (BIT_2 | BIT_1 | BIT_0)) {
		case 0x0: { // Normal
		    int32 cached_PSeq_FAFMTMD_value = ev_conf.GetCachedPSeqFAFMTMD (instance);
		    new_FAFMTMD_value |= (BIT_5 | (cached_PSeq_FAFMTMD_value & (BIT_3 | BIT_2)));	// Restore the "Force Data" defined by PSeq
		    FAFMTMD_Data_changed = TRUE;
		}
		break;
		case 0x2: // Always Low
		case 0x5: // Always Low
		    new_FAFMTMD_value |= (BIT_5 | BIT_3);
		    FAFMTMD_Data_changed = TRUE;
		    break;
		case 0x3: // Always High
		case 0x4: // Always High
		    new_FAFMTMD_value |= (BIT_5 | (BIT_3 | BIT_2));
		    FAFMTMD_Data_changed = TRUE;
		    break;
		case 0x6: // Pull down mode
		    new_PEVTRM_value = ev_conf.GetCachedPEVPDN (instance);
		    program_PEVTRM = TRUE;
		    break;
		case 0x7: // Pull up mode
		    new_PEVTRM_value = ev_conf.GetCachedPEVPUP (instance);
		    program_PEVTRM = TRUE;
		case 0x1: // Not used
		default: // Invalid value
		    break;
	    }
	    if (program_PEVTRM == FALSE) {
		// Check whether we are coming out of Pullup/Pulldown mode
		// If so restore the PEVTRM from cached Vterm value
		switch (old_PEMODE_value & (BIT_2 | BIT_1 | BIT_0)) {
		    case 0x6: // Old was Pulldown mode
		    case 0x7: // Old was Pullup mode
			new_PEVTRM_value = ev_conf.GetCachedPEVTRM (instance);
			program_PEVTRM = TRUE;
			break;
		    default: // Old was not in Pullup/Pulldown mode
			break;
		}
	    }
	}
	boolean FAFMTMD_Driver_changed = FALSE;
	if ((value & BIT_6) != 0) {
	    switch (value & (BIT_5 | BIT_4)) {
		case 0x00: { // Normal
		    int32 cached_PSeq_FAFMTMD_value = ev_conf.GetCachedPSeqFAFMTMD (instance);
		    new_FAFMTMD_value |= (BIT_5 | (cached_PSeq_FAFMTMD_value & (BIT_1 | BIT_0)));	// Restore the "Force Driver" defined by PSeq
		    FAFMTMD_Driver_changed = TRUE;
		}
		break;
		case 0x10: // Always On
		    new_FAFMTMD_value |= (BIT_5 | (BIT_1 | BIT_0));
		    FAFMTMD_Driver_changed = TRUE;
		    break;
		case 0x20: // Always Off
		    new_FAFMTMD_value |= (BIT_5 | BIT_1);
		    FAFMTMD_Driver_changed = TRUE;
		    break;
		case 0x30: // Not used
		default:   // Invalid value
		    break;
	    }
	}
	int32 new_DCLCR_value = 0;
	if ((value & BIT_10) != 0) {
	    switch (value & (BIT_9 | BIT_8)) {
		case 0x000: // Normal
		    new_DCLCR_value |= (BIT_3 | BIT_1);
		    break;
		case 0x100: // Always On
		    new_DCLCR_value |= ((BIT_3 | BIT_1) | BIT_0);
		    break;
		case 0x200: // Always Off
		    new_DCLCR_value |= (BIT_3 | BIT_2);
		    break;
		case 0x300: // Undefined
		default:    // Invalid value
		    break;
	    }
	}
	if ((value & BIT_21) != 0) {
	    switch (value & BIT_20) {   // Note : 0 is VTT Enable, 1 is HiZ
		case 0x000000: // HVTT enable driver goes to 50ohm load to DVT
		    new_DCLCR_value |= (BIT_25 | BIT_24 | BIT_8 | BIT_7); 
		    tpa_dpr->SetCachedTermMode (instance, 1);
		    break;
		case 0x100000: // HVTT enable driver goes to HiZ state
		    new_DCLCR_value |= (BIT_25 | BIT_8);
		    tpa_dpr->SetCachedTermMode (instance, 0);
		    break;
		default: // Invalid value
		    break;
	    }
	}
	if ((value & BIT_17) != 0) {
	    switch (value & BIT_16) {	// Note : 0 is VTT Enable, 1 is HiZ
		case 0x00000: // VTT enable driver goes to 50ohm load to DVT
		    new_DCLCR_value |= (BIT_8 | BIT_7);
		    break;
		case 0x10000: // VTT enable driver goes to HiZ state
		    new_DCLCR_value |= (BIT_8);
		    break;
		default: // Invalid value
		    break;
	    }
	}
	if (program_PEVTRM == TRUE) {
	    // Use tr_write () to write to hardwared directly (skipping the
	    // exception for PEVTRM so as it doesnot update the PEVTRM cache)
	    ev_conf.QueueDACPoll (instance);
	    tr_write (PEVTRM, instance, new_PEVTRM_value);
	}
	if (new_FAFMTMD_value != 0) {
	    int32 cached_FAFMTMD_value = ev_conf.GetCachedFAFMTMD (instance);
	    if (FAFMTMD_Data_changed == FALSE) {
		new_FAFMTMD_value |= (cached_FAFMTMD_value & (BIT_3 | BIT_2));	// Restore the "Force Data"
	    }
	    if (FAFMTMD_Driver_changed == FALSE) {
		new_FAFMTMD_value |= (cached_FAFMTMD_value & (BIT_1 | BIT_0));	// Restore the "Force Driver"
	    }
	    evReg.Write (FAFMTMD, instance, new_FAFMTMD_value);	// Use evReg.Write () as exception is defined for FAFMTMD
	}
	if (new_DCLCR_value != 0) {
	    new_DCLCR_value |= (BIT_10 | BIT_8);
	    evReg.Write (DCLCR, instance, new_DCLCR_value);	// Use evReg.Write () as exception is defined for DCLCR
	}
	// Update the PEMODE cache with new value setting along with earlier
	// settings which have not been changed
	ev_conf.SetCachedPEMODE (instance, (restored_cached_PEMODE_value | value) & 0x00110337);
    }
}
 
void wr_PEMODE_AP (reg_names reg, int32 instance, int32 value)
{
    // At present use the single pin write.
    // If called from AllPinWrite, need to code it.
    wr_PEMODE (reg, instance, value);
}

void wr_PEMODE_SS (reg_names reg, int32 instance, int32 value)
{
    // At present use the exception for Stored State.
    // If found its Stored Stated, revisit to make it efficient.
    ev_SS_Exception (reg, instance, value);
}

void wr_PEMODE_SS_AP (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
}

void config_PEMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_PEMODE;
    wset[EVr_AllPinWriteReg] = wr_PEMODE_AP;
    wset[EVr_StoredStateReg] = wr_PEMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEMODE_SS_AP;
 
    evReg.Configure (reg, rd_PEMODE, wset);
}

/* ***************************************************************************** */

int32 rd_PEVPUP (reg_names /* reg */, int32 instance)
{
    return (ev_conf.GetCachedPEVPUP (instance));
}
 
void wr_PEVPUP (reg_names /* reg */, int32 instance, int32 value)
{
    ev_conf.SetCachedPEVPUP (instance, value);
    if ((ev_conf.GetCachedPEMODE (instance) & 0x7) == 0x7) {
	// Currently in Pullup mode, so program PEVTRM
	// Use tr_write () to write to hardwared directly (skipping the
	// exception for PEVTRM so as it doesnot update the PEVTRM cache)
	ev_conf.QueueDACPoll (instance);
	tr_write (PEVTRM, instance, value);
    }
}

void wr_PEVPUP_SS (reg_names /* reg */, int32 instance, int32 value)
{
    ev_conf.SetCachedPEVPUP (instance, value, TRUE);
    if ((ev_conf.GetCachedPEMODE (instance) & 0x7) == 0x7) {
	// Currently in Pullup mode, so program PEVTRM
	// Use tr_write_SS () to write to hardwared directly (skipping the
	// exception for PEVTRM so as it doesnot update the PEVTRM cache)
	ev_conf.QueueDACPoll (instance);
	tr_write_SS (PEVTRM, instance, value);
    }
}

void config_PEVPUP (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_PEVPUP;
    wset[EVr_AllPinWriteReg] = wr_PEVPUP;
    wset[EVr_StoredStateReg] = wr_PEVPUP_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEVPUP_SS;
 
    evReg.Configure (reg, rd_PEVPUP, wset);
}

/* ***************************************************************************** */

int32 rd_PEVPDN (reg_names /* reg */, int32 instance)
{
    return (ev_conf.GetCachedPEVPDN (instance));
}
 
void wr_PEVPDN (reg_names /* reg */, int32 instance, int32 value)
{
    ev_conf.SetCachedPEVPDN (instance, value);
    if ((ev_conf.GetCachedPEMODE (instance) & 0x7) == 0x6) {
	// Currently in Pulldown mode, so program PEVTRM
	// Use tr_write () to write to hardwared directly (skipping the
	// exception for PEVTRM so as it doesnot update the PEVTRM cache)
	ev_conf.QueueDACPoll (instance);
	tr_write (PEVTRM, instance, value);
    }
}

void wr_PEVPDN_SS (reg_names /* reg */, int32 instance, int32 value)
{
    ev_conf.SetCachedPEVPDN (instance, value, TRUE);
    if ((ev_conf.GetCachedPEMODE (instance) & 0x7) == 0x6) {
	// Currently in Pulldown mode, so program PEVTRM
	// Use tr_write_SS () to write to hardwared directly (skipping the
	// exception for PEVTRM so as it doesnot update the PEVTRM cache)
	ev_conf.QueueDACPoll (instance);
	tr_write_SS (PEVTRM, instance, value);
    }
}

void config_PEVPDN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_PEVPDN;
    wset[EVr_AllPinWriteReg] = wr_PEVPDN;
    wset[EVr_StoredStateReg] = wr_PEVPDN_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEVPDN_SS;
 
    evReg.Configure (reg, rd_PEVPDN, wset);
}

/* ***************************************************************************** */

int32 FATSPTR_MSD_Convert (int32 fatsptr_value)
{
    //return ((fatsptr_value & 0xFFFFFF9F) | ((fatsptr_value << 1) & 0x40) | ((fatsptr_value >> 1) & 0x20));
    return (fatsptr_value);  // this original PATGEN bug was fixed in the PEBIBB released with R14.0.1 (10/2005)
}

int32 rd_FATSPTR_MSD (reg_names /*reg*/, int32 instance)
{
    return (FATSPTR_MSD_Convert (tr_read (FATSPTR, instance)));
}
 
void wr_FATSPTR_MSD (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write(FATSPTR, instance, FATSPTR_MSD_Convert (value)); 
}
 
void config_FATSPTR_MSD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATSPTR_MSD;
    wset[EVr_AllPinWriteReg] = wr_FATSPTR_MSD;
    wset[EVr_StoredStateReg] = wr_FATSPTR_MSD;
    wset[EVr_AllPinWriteSSReg] = wr_FATSPTR_MSD;
    evReg.Configure (reg, rd_FATSPTR_MSD, wset);
}

/* ***************************************************************************** */

extern int ReadZeros (reg_names reg, int instance);	// Defined in RegHandler.cxx
extern ev_PattSysStatus ev_CheckToStopPattern (bool);	// Defined in TS_ExecSupport.cxx

void wr_SWABORTPAT (reg_names /* reg */, int32 /* instance */, int32 /* value */)
{
    ev_CheckToStopPattern ();  // if pattern is running then stop it.
}

void wr_SWABORTPAT_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
}

void config_SWABORTPAT (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_SWABORTPAT;
    wset[EVr_AllPinWriteReg]   = wr_SWABORTPAT;
    wset[EVr_StoredStateReg]   = wr_SWABORTPAT_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SWABORTPAT_SS;
    evReg.Configure (reg, ReadZeros, wset);
}

/* ***************************************************************************** */

int32 rd_DPASTRS (reg_names /*reg_name*/, int32 instance)
{
    return (tr_read (DPASTR, instance));
}

void wr_DPASTRS (reg_names /*reg_name*/, int32 instance, int32 value)
{
    tr_write (DPASTR, instance, value);		// Use tr_write (...), so as it doesn't call DPASTR exception
}

void wr_DPASTRS_SS (reg_names /*reg_name*/, int32 instance, int32 value)
{
    tr_write_SS (DPASTR, instance, value);	// Use tr_write (...), so as it doesn't call DPASTR exception
}

void config_DPASTRS (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DPASTRS;
    wset[EVr_AllPinWriteReg]   = wr_DPASTRS;
    wset[EVr_StoredStateReg]   = wr_DPASTRS_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DPASTRS_SS;
    evReg.Configure (reg, rd_DPASTRS, wset);
}

/* ***************************************************************************** */

int32 rd_TSBUSY (reg_names /*reg_name*/, int32 instance)
{
    return evReg.Read(TSSMODE, 0);
}

void config_TSBUSY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_NO_WRITE;
    wset[EVr_AllPinWriteReg]   = wr_NO_WRITE;
    wset[EVr_StoredStateReg]   = wr_NO_WRITE;
    wset[EVr_AllPinWriteSSReg] = wr_NO_WRITE;
    evReg.Configure (reg, rd_TSBUSY, wset);
}

/* ***************************************************************************** */

int32 rd_TSEGCXT (reg_names /* reg */, int32 /* instance */)
{
    return cxt -> GetSegmentMasterPin(0);;
}

void wr_TSEGCXT (reg_names /* reg */, int32 /* instance */, int32 value)
{
    if (value & 0x10000000) {
        int seg_num = (value >> 16) & 0xF;
        int bd_num = (value & 0x1F);
        cxt -> SetSegmentMasterPin(seg_num, bd_num * PINS_PER_PE);
    }
}

void wr_TSEGCXT_SS (reg_names reg, int32 instance, int32 value)
{
}

void config_TSEGCXT (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_TSEGCXT;
    wset[EVr_AllPinWriteReg]   = wr_TSEGCXT;
    wset[EVr_StoredStateReg]   = wr_TSEGCXT_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TSEGCXT_SS;
    evReg.Configure (reg, rd_TSEGCXT, wset);
}

/* ***************************************************************************** */

int32 rd_SWCALMODE (reg_names /*reg*/, int32 /*instance*/)
{
    return (ev_conf.GetCachedSWCALMODE ());
}
 
void wr_SWCALMODE (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
    ev_conf.SetCachedSWCALMODE (value, FALSE);
}

void wr_SWCALMODE_SS (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
    ev_conf.SetCachedSWCALMODE (value, TRUE);
}
 
void config_SWCALMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_SWCALMODE;
    wset[EVr_AllPinWriteReg] = wr_SWCALMODE;
    wset[EVr_StoredStateReg] = wr_SWCALMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SWCALMODE_SS;
    evReg.Configure (reg, rd_SWCALMODE, wset);
}

/* ***************************************************************************** */

int32 rd_TSECCXT (reg_names /* reg */, int32 /* instance */)
{
    // Unison does not use TSECCXT.
    // Instead use model support API UTLRuntimeSupport::GetActiveSection()
    return 0;
}

void wr_TSECCXT (reg_names /* reg */, int32 /* instance */, int32 /* value */)
{
    // Unison does not use TSECCXT.
    // Instead use model support API UTLRuntimeSupport::GetActiveSection()
}

void wr_TSECCXT_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
}

void config_TSECCXT (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_TSECCXT;
    wset[EVr_AllPinWriteReg]   = wr_TSECCXT;
    wset[EVr_StoredStateReg]   = wr_TSECCXT_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TSECCXT_SS;
    evReg.Configure (reg, rd_TSECCXT, wset);
}

/* ***************************************************************************** */

int32 rd_SWATTNCTL (reg_names /* reg */, int32 instance)
{
    // Get the value from the cache
    return (cxt -> GetAttenuatorRlyOnFlag (instance));
}

void wr_SWATTNCTL (reg_names /* reg */, int32 instance, int32 value)
{
    // Save the value to the cache
    cxt -> SetAttenuatorRlyOnFlag (instance, value);
}

void wr_SWATTNCTL_SS (reg_names /* reg */, int32 instance, int32 value)
{
    // Save the value to the cache
    cxt -> SetAttenuatorRlyOnFlag (instance, value, TRUE);
}

void
config_SWATTNCTL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_SWATTNCTL;
    wset[EVr_AllPinWriteReg]   = wr_SWATTNCTL;
    wset[EVr_StoredStateReg]   = wr_SWATTNCTL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SWATTNCTL_SS;
    evReg.Configure (reg, rd_SWATTNCTL, wset);
}

/* ******************************************************************** */

void config_FATG1_L_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG1_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ON_L_SS;
    evReg.Configure (reg, rd_FATG1_ON_L, wset);
}

/* ******************************************************************** */

void config_FATG1_H_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG1_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ON_H_SS;
    evReg.Configure (reg, rd_FATG1_ON_H, wset);
}

/* ******************************************************************** */

void config_FATG2_L_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG2_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ON_L_SS;
    evReg.Configure (reg, rd_FATG2_ON_L, wset);
}

/* ******************************************************************** */

void config_FATG2_H_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG2_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ON_H_SS;
    evReg.Configure (reg, rd_FATG2_ON_H, wset);
}

/* ******************************************************************** */

void config_FATG3_L_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG3_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ON_L_SS;
    evReg.Configure (reg, rd_FATG3_ON_L, wset);
}

/* ******************************************************************** */

void config_FATG3_H_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG3_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ON_H_SS;
    evReg.Configure (reg, rd_FATG3_ON_H, wset);
}

/* ******************************************************************** */

void config_FATG4_L_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG4_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ON_L_SS;
    evReg.Configure (reg, rd_FATG4_ON_L, wset);
}

/* ******************************************************************** */

void config_FATG4_H_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG4_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ON_H_SS;
    evReg.Configure (reg, rd_FATG4_ON_H, wset);
}

/* ***************************************************************************** */

void wr_PSTREVMODE (reg_names , int32 , int32 )
{
    for ( int ii= 0; ii < MAX_TESTER_PINS_LIMIT/PINS_PER_PE; ii++) {
        int channel = ii*PINS_PER_PE;
        if ( ev_conf.FXSlot32ModeChanMap[ii] ) {
	  //tr_write (_PSTREV16, channel, 0xC0000000);
	    tr_write (PEBIBBMD,  channel, 0xC0000000);
	    //tr_write (_PSTREV16, (FX1_MAX_TESTER_PINS + channel), 0xC0000000);	    
	    for (int jj = 0; jj < PINS_PER_PE; jj+=4 )
	      {
		tr_write (_PSTREV4, (channel+jj), 0xC0000000);
		//tr_write (_PSTREV4, (FX1_MAX_TESTER_PINS+channel+jj), 0xC0000000);
	      }
	}
	else {
	  //tr_write (_PSTREV16, channel, 0x80000000);
	    tr_write (PEBIBBMD,  channel, 0x80000000);
	    //tr_write (_PSTREV16, (FX1_MAX_TESTER_PINS + channel), 0x80000000);	  
	    for (int jj = 0; jj < PINS_PER_PE; jj+=4 )
	      {
		tr_write (_PSTREV4, (channel+jj), 0x80000000);
		//tr_write (_PSTREV4, (FX1_MAX_TESTER_PINS+channel+jj), 0x80000000);
	      }
	}
    }
     ev_delay (10e-3);
}

void wr_PSTREVMODE_SS (reg_names reg, int32 inst, int32 value)
{
    for ( int ii= 0; ii < MAX_TESTER_PINS_LIMIT/PINS_PER_PE; ii++) {
        int channel = ii*PINS_PER_PE;
        if ( ev_conf.FXSlot32ModeChanMap[ii] ) {
	  //tr_write (_PSTREV16, channel, 0xC0000000);
	    tr_write (PEBIBBMD,  channel, 0xC0000000);
	    // tr_write (_PSTREV16, (FX1_MAX_TESTER_PINS + channel), 0xC0000000);	    
	    for (int jj = 0; jj < PINS_PER_PE; jj+=4 )
	      {
		tr_write (_PSTREV4, (channel+jj), 0xC0000000);
		//tr_write (_PSTREV4, (FX1_MAX_TESTER_PINS+channel+jj), 0xC0000000);
	      }
	}
	else {
	  //tr_write (_PSTREV16, channel, 0x80000000);
	    // tr_write (_PSTREV16, (FX1_MAX_TESTER_PINS + channel), 0x80000000);
	    tr_write (PEBIBBMD,  channel, 0x80000000);	  
	    for (int jj = 0; jj < PINS_PER_PE; jj+=4 )
	      {
		tr_write (_PSTREV4, (channel+jj), 0x80000000);
		//tr_write (_PSTREV4, (FX1_MAX_TESTER_PINS+channel+jj), 0x80000000);
	      }
	}
    }
     ev_delay (10e-3);
}

int32 rd_PSTREVMODE ( reg_names, int32 )
{
    int32 value = 0;
    for ( int ii= 0; ii < MAX_TESTER_PINS_LIMIT/PINS_PER_PE; ii++) {
        int32 value1 = tr_read (_PSTREV16, ii*PINS_PER_PE);
	if (value1 & 0x40000000)
	  value |= (1 << (ii & 0x1F));
    }
    return (value);
}

void config_PSTREVMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_PSTREVMODE;
    wset[EVr_AllPinWriteReg  ] = wr_PSTREVMODE;
    wset[EVr_StoredStateReg  ] = wr_PSTREVMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PSTREVMODE_SS;
    evReg.Configure (reg, rd_PSTREVMODE, wset);
}

/* ***************************************************************************** */

void wr_VSITEEN (reg_names /* reg */, int32 /* instance */, int32 value)
{
}

void wr_VSITEEN_SS (reg_names reg, int32 instance, int32 value)
{
}

void config_VSITEEN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_VSITEEN;
    wset[EVr_AllPinWriteReg  ] = wr_VSITEEN;
    wset[EVr_StoredStateReg  ] = wr_VSITEEN_SS;
    wset[EVr_AllPinWriteSSReg] = wr_VSITEEN_SS;
    evReg.Configure (reg, rd_ZERO, wset);
}

/* ***************************************************************************** */

void wr_DSPCNL (reg_names /*reg*/, int32 instance, int32 value)
{
    if (value & 0x4) {
	int tpin = instance;
	if ((ev_conf.GetFXBoardChanMap (instance) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap (instance) == EVb_PECFX2)) {
	    if (instance >= FX1_MAX_TESTER_PINS)
		tpin = instance - FX1_MAX_TESTER_PINS;
	    evReg.Write (PMDP, tpin^1, (value & 0x7));
	}
	evReg.Write (PMDP, tpin, (value & 0x7));
    }
}
 
void wr_DSPCNL_AP (reg_names /*reg*/, int32 instance, int32 value)
{
    if (value & 0x4)
	evReg.Write (PMDP, instance, (value & 0x7));
}
 
int32 rd_DSPCNL (reg_names /*reg*/, int32 instance)
{
    int32 pmdp_val = 0;
    if (instance >= FX1_MAX_TESTER_PINS)
	pmdp_val = (evReg.Read (PMDP, instance-FX1_MAX_TESTER_PINS) & 0x7);
    else
	pmdp_val = (evReg.Read (PMDP, instance) & 0x7);
    return (pmdp_val);
}
 
void config_DSPCNL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_DSPCNL;
    wset[EVr_AllPinWriteReg  ] = wr_DSPCNL_AP;
    wset[EVr_StoredStateReg  ] = wr_DSPCNL;
    wset[EVr_AllPinWriteSSReg] = wr_DSPCNL_AP;
    evReg.Configure (reg, rd_DSPCNL, wset);
}

/* ***************************************************************************** */


int32 rd_SITEID (reg_names /* reg */, int32 instance)
{
    bool shared;
    int32 ret = cxt -> GetSiteManager().GetSiteInfo(instance, shared);
    return (ret | ((shared) ? 0x10000 : 0));
}

void wr_SITEID (reg_names /* reg */, int32 /* instance */, int32 value)
{
}

void config_SITEID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_SITEID;
    wset[EVr_AllPinWriteReg]   = wr_SITEID;
    wset[EVr_StoredStateReg]   = wr_SITEID;
    wset[EVr_AllPinWriteSSReg] = wr_SITEID;
    evReg.Configure (reg, rd_SITEID, wset);
}

int32 rd_FAFFLG1 (reg_names /* reg */, int32 instance)
{
    if (evReg.InAllPin()) {
	evReg.Write (CBALL, 0, 2);
	int32 ret = cxt -> GetSiteManager().GetSiteFails(0);
	evReg.Write (CBALL, 0, 3);
	return ret;
    }
    return cxt -> GetSiteManager().GetSiteFails(instance / PINS_PER_PE, 0);
}

void wr_FAFFLG1 (reg_names /* reg */, int32 /* instance */, int32 value)
{
}

void config_FAFFLG1 (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FAFFLG1;
    wset[EVr_AllPinWriteReg]   = wr_FAFFLG1;
    wset[EVr_StoredStateReg]   = wr_FAFFLG1;
    wset[EVr_AllPinWriteSSReg] = wr_FAFFLG1;
    evReg.Configure (reg, rd_FAFFLG1, wset);
}

int32 rd_FAFFLG2 (reg_names /* reg */, int32 instance)
{
    if (evReg.InAllPin()) {
	evReg.Write (CBALL, 0, 2);
	int32 ret = cxt -> GetSiteManager().GetSiteFails(1);
	evReg.Write (CBALL, 0, 3);
	return ret;
    }
    return cxt -> GetSiteManager().GetSiteFails(instance / PINS_PER_PE, 1);
}

void wr_FAFFLG2 (reg_names /* reg */, int32 /* instance */, int32 value)
{
}

void config_FAFFLG2 (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FAFFLG2;
    wset[EVr_AllPinWriteReg]   = wr_FAFFLG2;
    wset[EVr_StoredStateReg]   = wr_FAFFLG2;
    wset[EVr_AllPinWriteSSReg] = wr_FAFFLG2;
    evReg.Configure (reg, rd_FAFFLG2, wset);
}

// ***************************************************************************** 

void wr_PEFWSYNC (reg_names /* reg */, int32 /* instance */, int32 /* value */)
{
}

int32 rd_PEFWSYNC (reg_names /* reg */, int32 instance)
{
    if (evReg.InAllPin()) {
	evReg.Write (CBALL, 0, 2);
	boolean ret2 = ev_conf.SyncToFirmware();
	evReg.Write (CBALL, 0, 3);
	return ret2 ? 1 : 0;
    }
    boolean ret = ev_conf.SyncToFirmware();
    return ret ? 1 : 0;
}

void config_PEFWSYNC (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_PEFWSYNC;
    wset[EVr_AllPinWriteReg]   = wr_PEFWSYNC;
    wset[EVr_StoredStateReg]   = wr_PEFWSYNC;
    wset[EVr_AllPinWriteSSReg] = wr_PEFWSYNC;
    evReg.Configure (reg, rd_PEFWSYNC, wset);
}

/* ***************************************************************************** */

static void dummy_NoOperation (reg_names /* reg */, int /* t_pin */, int /* value */)
{
    // Intentionally left blank
}

static int dummy_ReadZeros (reg_names /* reg */, int /* t_pin */)
{
    // Intentionally left blank
    return 0;
}

/* ***************************************************************************** */

void config_SWHSIORCLK (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = dummy_NoOperation;
    wset[EVr_AllPinWriteReg]   = dummy_NoOperation;
    wset[EVr_StoredStateReg]   = dummy_NoOperation;
    wset[EVr_AllPinWriteSSReg] = dummy_NoOperation;
    evReg.Configure (reg, dummy_ReadZeros, wset);
}

/* ***************************************************************************** */

void config_SWHSIOMNSR (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = dummy_NoOperation;
    wset[EVr_AllPinWriteReg]   = dummy_NoOperation;
    wset[EVr_StoredStateReg]   = dummy_NoOperation;
    wset[EVr_AllPinWriteSSReg] = dummy_NoOperation;
    evReg.Configure (reg, dummy_ReadZeros, wset);
}

/* ***************************************************************************** */

void config_SWHSIORCST (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = dummy_NoOperation;
    wset[EVr_AllPinWriteReg]   = dummy_NoOperation;
    wset[EVr_StoredStateReg]   = dummy_NoOperation;
    wset[EVr_AllPinWriteSSReg] = dummy_NoOperation;
    evReg.Configure (reg, dummy_ReadZeros, wset);
}

/* ***************************************************************************** */

void wr_SWSYNCKEY (reg_names /* reg */, int32 instance, int32 value)
{
    // Use tr_write (REG_NAME, instance, value);
}

void wr_SWSYNCKEY_SS (reg_names /* reg */, int32 instance, int32 value)
{
    // Use tr_write_SS (REG_NAME, instance, value);
}

void
config_SWSYNCKEY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = wr_SWSYNCKEY;
    wset[EVr_AllPinWriteReg]   = wr_SWSYNCKEY;
    wset[EVr_StoredStateReg]   = wr_SWSYNCKEY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SWSYNCKEY_SS;
    evReg.Configure (reg, rd_ZERO, wset);
}
/* ****************************************************************************  */
