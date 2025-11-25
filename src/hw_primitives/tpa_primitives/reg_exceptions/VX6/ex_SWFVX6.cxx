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
 
   ***************************************************************************** */
#include <primitives.h>
#include <hwp.h>
#include <pin_group.h>
#include <tpa_context.h>
#include <tpa_test_context.h>
#include <tester_config.h>
#include <RegHandler.hxx>
#include <ev_ltsmap.h>
#include <rtts_macros.h>
#include <pattern_exec.hxx>

/* PECVX event codes */
#define EVx_NO_ACTION  0x0
#define EVx_LOW	 0x2
#define EVx_HIGH       0x3
#define EVx_OFF	 0x4
#define EVx_ON	 0x5
#define EVx_ON_LOW     0x6
#define EVx_ON_HIGH    0x7
#define EVx_ES1_FLOAT  0x11
#define EVx_ES1_LOW    0x12
#define EVx_ES1_HIGH   0x13
#define EVx_OW_VALID   0x14
#define EVx_OW_FLOAT   0x15
#define EVx_OW_LOW     0x16
#define EVx_OW_HIGH    0x17
#define EVx_ES2_FLOAT  0x11   
#define EVx_ES2_LOW    0x12   
#define EVx_ES2_HIGH   0x13   
#define EVx_CW	 0x1C

static int evP_FunVxMode[] = {
    EVr_PEVX_NORMAL,     /* 0x448, EVr_PE2_NORMAL    */
    EVr_PEVX_NORMAL,     /* 0x448, EVr_PE2_NORMAL    */
    EVr_PEVX_LOAD_OFF,   /* 0x648, EVr_PE2_LOAD_OFF  */
    EVr_PEVX_LOAD_ON,    /* 0x548, EVr_PE2_LOAD_ON   */
    EVr_PEVX_DRIVE_LO,   /* 0x45A, EVr_PE2_DRIVE_LO  */
    EVr_PEVX_PULL_DOWN,  /* 0x45E, EVr_PE2_PULL_DOWN */
    EVr_PEVX_DRIVE_HI,   /* 0x45B, EVr_PE2_DRIVE_HI  */
    EVr_PEVX_PULL_UP     /* 0x45F, EVr_PE2_PULL_UP   */
};
static int evP_FunVxModeMask =  EVr_PE2_LOAD_MODE_MASK;		/* 0x337, Mask of the valid data fields */
int hwbusp_Address = 0;
static int hwbusp_data = 0;

/* ***************************************************************************** */

int32 rd_EXECMODE (reg_names /*reg_name*/, int32 instance)
{
    return tr_read (EXECMD, instance);
}

void wr_EXECMODE (reg_names /*reg_name*/, int32 instance, int32 value)
{
    tr_write (EXECMD, instance, value);
}

void wr_EXECMODE_SS (reg_names /*reg_name*/, int32 instance, int32 value)
{
    tr_write_SS (EXECMD, instance, value);
}

void config_EXECMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_EXECMODE;
    wset[EVr_AllPinWriteReg] = wr_EXECMODE;
    wset[EVr_StoredStateReg] = wr_EXECMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_EXECMODE_SS;
    evReg.Configure (reg, rd_EXECMODE, wset);
}

/* ***************************************************************************** */

int32 rd_PEPPMUFI (reg_names /*reg_name*/, int32 /*instance*/)
{
  return 0; 
}

void wr_PEPPMUFI (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
  // add code here
}

void wr_PEPPMUFI_SS (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
  // add code here
}

void config_PEPPMUFI (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEPPMUFI;
    wset[EVr_AllPinWriteReg] = wr_PEPPMUFI;
    wset[EVr_StoredStateReg] = wr_PEPPMUFI_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEPPMUFI_SS;
    evReg.Configure (reg, rd_PEPPMUFI, wset);
}

/* ***************************************************************************** */

int32 rd_TSPERIOD (reg_names /*reg*/, int32 instance)
{
    return tr_read (TSPER,instance);
}
 
void wr_TSPERIOD (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write (TSPER, instance, value & EVr_DNT_PERIOD_MASK);
}
 
void wr_TSPERIOD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write_SS (TSPER, instance, value & EVr_DNT_PERIOD_MASK);
}

void config_TSPERIOD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TSPERIOD;
    wset[EVr_AllPinWriteReg] = wr_TSPERIOD;
    wset[EVr_StoredStateReg] = wr_TSPERIOD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TSPERIOD_SS;
 
    evReg.Configure (reg, rd_TSPERIOD, wset);
}

/* ***************************************************************************** */

int32 rd_TSPERIOD_SVM (reg_names /*reg*/, int32 instance)
{
    return tr_read (TSPER,instance);
}
 
void wr_TSPERIOD_SVM (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write (TSPER, instance, value & EVr_DNT_PERIOD_MASK);
}
 
void wr_TSPERIOD_SVM_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write_SS (TSPER, instance, value & EVr_DNT_PERIOD_MASK);
}

void config_TSPERIOD_SVM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TSPERIOD_SVM;
    wset[EVr_AllPinWriteReg] = wr_TSPERIOD_SVM;
    wset[EVr_StoredStateReg] = wr_TSPERIOD_SVM_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TSPERIOD_SVM_SS;
 
    evReg.Configure (reg, rd_TSPERIOD_SVM, wset);
}

/* ***************************************************************************** */

int32 rd_CPMPTR_D2 (reg_names /*reg*/, int32 instance)
{

    return (tr_read (CPMPTR,instance));

}
 
void wr_CPMPTR_D2 (reg_names /*reg*/, int32 instance, int32 value)
{

    tr_write (CPMPTR, instance, value);

}
 
void wr_CPMPTR_D2_SS (reg_names /*reg*/, int32 instance, int32 value)
{
  tr_write_SS (CPMPTR, instance, (value >> 1) & 0xFFFFFFFE);
}

void config_CPMPTR_D2 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_CPMPTR_D2;
    wset[EVr_AllPinWriteReg] = wr_CPMPTR_D2;
    wset[EVr_StoredStateReg] = wr_CPMPTR_D2_SS;
    wset[EVr_AllPinWriteSSReg] = wr_CPMPTR_D2_SS;
 
    evReg.Configure (reg, rd_CPMPTR_D2, wset);
}

/* ***************************************************************************** */

int32 rd_CPMPTR_APG (reg_names /*reg*/, int32 instance)
{

    return (tr_read (CPMPTR,instance));

}

void wr_CPMPTR_APG (reg_names /*reg*/, int32 instance, int32 value)
{

      tr_write (CPMPTR, instance, value);

}
 
void wr_CPMPTR_APG_SS (reg_names /*reg*/, int32 instance, int32 value)
{
  tr_write_SS (CPMPTR, instance, value >> 1);
}

void config_CPMPTR_APG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_CPMPTR_APG;
    wset[EVr_AllPinWriteReg] = wr_CPMPTR_APG;
    wset[EVr_StoredStateReg] = wr_CPMPTR_APG_SS;
    wset[EVr_AllPinWriteSSReg] = wr_CPMPTR_APG_SS;
 
    evReg.Configure (reg, rd_CPMPTR_APG, wset);
}

/* ***************************************************************************** */

int32 rd_TSPERIOD_PTR (reg_names /*reg*/, int32 instance)
{
    return tr_read (TSPLTSA,instance);
}
 
void wr_TSPERIOD_PTR (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write (TSPLTSA,instance,value&0x3F);
}
 
void wr_TSPERIOD_PTR_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write_SS (TSPLTSA,instance,value&0x3F);
}

void config_TSPERIOD_PTR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TSPERIOD_PTR;
    wset[EVr_AllPinWriteReg] = wr_TSPERIOD_PTR;
    wset[EVr_StoredStateReg] = wr_TSPERIOD_PTR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TSPERIOD_PTR_SS;
 
    evReg.Configure (reg, rd_TSPERIOD_PTR, wset);
}

/* ***************************************************************************** */

int32 rd_SQSP (reg_names /*reg*/, int32 instance)
{
    return tr_read (SQSTOP, instance);
}

void wr_SQSP (reg_names /*reg*/, int32 instance, int32 addr)	
{
    tr_write (SQSTOP, instance, addr & 0x0FFFFFFF);
}

void wr_SQSP_SS (reg_names /*reg*/, int32 instance, int32 addr)
{
    tr_write_SS (SQSTOP, instance, addr & 0x0FFFFFFF);
}

void config_SQSP (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_SQSP;
    wset[EVr_AllPinWriteReg] = wr_SQSP;
    wset[EVr_StoredStateReg] = wr_SQSP_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SQSP_SS;
    evReg.Configure (reg, rd_SQSP, wset);
}

/* ***************************************************************************** */

int32 rd_FAPFMSK (reg_names /*reg*/, int32 instance)
{
    int32 rd_val = tr_read (FAPFM,instance);
    return ((rd_val >> ((instance % 16) * 2)) & 1); 
}
 
void wr_FAPFMSK (reg_names /*reg*/, int32 instance, int32 value)
{
    int32 wr_value = ((((value | 2) & 3) << ((instance % 16) * 2))); 
    tr_write (FAPFM,instance,wr_value);
}
 
void wr_FAPFMSK_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    int32 wr_value = ((((value | 2) & 3) << ((instance % 16) * 2))); 
    tr_write_SS (FAPFM,instance,wr_value);
}
 
void config_FAPFMSK (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_FAPFMSK;
    wset[EVr_AllPinWriteReg] = wr_FAPFMSK;
    wset[EVr_StoredStateReg] = wr_FAPFMSK_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FAPFMSK_SS;
 
    evReg.Configure (reg, rd_FAPFMSK, wset);
}

/* ******************************************************************** */

static void evWriteRtdValue(int32 inst, int32 user_value)
{

    ev_conf.SetRtdValue(cxt->test_head, inst, user_value);  // cache the RTD value being set
    /* The following is an adjustment that is made for an extra pipe stage in the
       hardware (we think). The calibration of the compare moves by the difference
       between the 800pS base period of the calibration point and the value of the
       actual base period. This can mean up to 200pS of offset at the 1nS base
       period setting. The pin is passed into the GetBaseOffset method just to make
       it easier to apply a calibrated factor in the future, assuming we can find a
       way of measureing this parameter in the calibration software. */
    
    int32 value = user_value - ev_conf.GetBaseOffset (inst);

    int32 rtd_val = (value & 0xFFF) >> 7;  // Remove the sub 1 base tick (i.e less than 800ps) components from RTD.
				           // See register FAPRTD for details.

    // calculate & write the fps_val with resolution of 4 base ticks (3.2ns)
    int fps_val = 0;
    fps_val = (ev_scal.GetTiming () -> GetFPS_Tgen (inst) + rtd_val) >> 2;

//    if (ev_conf.GetExecMode() != EVP_ExecuteNormal)  //Add one more tick if in DVM mode
//       fps_val++;

    // Check that the calculated value of fps is within the limits of
    // min and max values that VXFPSD can hold for any channel.
    if (fps_val < 0) {	
	fps_val = 0;
    }
    else if (fps_val > 31) {
	fps_val = 31;
    }

    // write the RTD value
    tr_write (SETUP, inst, ((value & 0xFFF) | 0x1000));
 
    TR_DEBUG6 (PAT_SIM, BIT_31, 0, "wr_FAPRTD (instance : %d, value : 0x%x),  Register SETUP: 0x%x, Register VXFPSD: 0x%x, ev_conf.GetFailClockDelay (): %d, GetFPS_Tgenx (): %d",
               inst, value, ((value & 0xFFF) | 0x1000),
	       (fps_val | 0x20) << ((inst & 3) * 6) , ev_conf.GetFailClockDelay (), ev_scal.GetTiming () -> GetFPS_Tgen (inst));
}

void wr_FAPRTD (reg_names, int32 inst, int32 user_value)
{
    ev_conf.SetSSRtdAddition(inst, 0.0);
    evWriteRtdValue (inst, user_value);
}

void wr_FAPRTD_SS (reg_names /*reg*/, int32 inst, int32 user_value)
{
    ev_conf.SetRtdValue(cxt->test_head, inst, user_value);  // cache the RTD value being set
    
    /* The following is an adjustment that is made for an extra pipe stage in the
       hardware (we think). The calibration of the compare moves by the difference
       between the 800pS base period of the calibration point and the value of the
       actual base period. This can mean up to 200pS of offset at the 1nS base
       period setting. The pin is passed into the GetBaseOffset method just to make
       it easier to apply a calibrated factor in the future, assuming we can find a
       way of measureing this parameter in the calibration software. */
    
    int32 value = user_value - ev_conf.GetBaseOffset (inst);

    int32 rtd_val = (value & 0xFFF) >> 7;  // Remove the sub 1 base tick (i.e non 800ps) components from RTD.
				           // See register FAPRTD for details.

    int fps_val = 0;
    // calculate & write the fps_val with resolution of 4 base ticks (3.2ns)
    fps_val = (ev_scal.GetTiming () -> GetFPS_Tgen (inst) + rtd_val) >> 2;

//    if (ev_conf.GetExecMode() != EVP_ExecuteNormal)  //Add one more tick if in DVM mode
//       fps_val++;

    // Check that the calculated value of fps is within the limits of
    // min and max values that VXFPSD can hold for any channel.
    if (fps_val < 0) {	
	fps_val = 0;
    }
    else if (fps_val > 31) {
	fps_val = 31;
    }

    // write the RTD value
    tr_write (SETUP, inst, ((value & 0xFFF) | 0x1000));
 
    TR_DEBUG6 (PAT_SIM, BIT_31, 0, "wr_FAPRTD_SS (instance : %d, value : 0x%x),  Register SETUP: 0x%x, Register VXFPSD: 0x%x, ev_conf.GetFailClockDelay (): %d, GetFPS_Tgenx (): %d",
               inst, value, ((value & 0xFFF) | 0x1000),
	       (fps_val | 0x20) << ((inst & 3) * 6) , ev_conf.GetFailClockDelay (), ev_scal.GetTiming () -> GetFPS_Tgen (inst));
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
    return ((tr_read (FASCPER, instance)) & 0x0fffffff);
}
 
void wr_FASCPERIOD (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write (FASCPER, instance, 0x20000000 | (value & 0x0fffffff)); 
}
 
void wr_FASCPERIOD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write_SS (FASCPER, instance, 0x20000000 | (value & 0x0fffffff)); 
}
 
void config_FASCPERIOD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FASCPERIOD;
    wset[EVr_AllPinWriteReg] = wr_FASCPERIOD;
    wset[EVr_StoredStateReg] = wr_FASCPERIOD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FASCPERIOD_SS;
    evReg.Configure (reg, rd_FASCPERIOD, wset);
}

/* ******************************************************************** */

int32 rd_TTMODE (reg_names /*reg*/, int32 instance)
{
    return tr_read (CBALL,instance);
}
 
void wr_TTMODE (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write (CBALL,instance, value & 0x3F);
}
 
void wr_TTMODE_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write_SS (CBALL,instance, value & 0x3F);
}

void config_TTMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TTMODE;
    wset[EVr_AllPinWriteReg] = wr_TTMODE;
    wset[EVr_StoredStateReg] = wr_TTMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TTMODE_SS;
 
    evReg.Configure (reg, rd_TTMODE, wset);
}

/* ***************************************************************************** */

void wr__HWBUSP (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
  // hwbusp_Address = (value & 0x00FFFFFF) | 0xE0000000;
  //     hwbusp_Address = (value & 0x00FFFFFF) | (0xFF000000 & reg_info[TMTEST].reg_base_addr);
      hwbusp_Address =  ev_TLBD_Pointer + (value & 0x00FFFFFF);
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

void wr__HWBUSD (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
#if defined (PHASE_TPA_SIM)
  hwbusp_data = value;
#else
  RTTS_TRACE2(TR_WRITE," **     wr__HWBUSD (0x%08X, 0x%08X)",hwbusp_Address,value);
  *((int32 *) hwbusp_Address) = (int32) value;  
#endif
}

int32 rd__HWBUSD (reg_names /*reg*/, int32 /*instance*/)
{
#if defined (PHASE_TPA_SIM)
  return (hwbusp_data);
#else
  RTTS_TRACE1(TR_READ," **     rd__HWBUSD (0x%08X)",hwbusp_Address);
  return (*((int32 *) hwbusp_Address));
#endif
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

void wr_GFCOUNT (reg_names /*reg*/, int32 /*instance*/, int32 /*value*/)
{
}

int32 rd_GFCOUNT (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = tr_read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return tr_read (GFCNT, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_GFCOUNT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_GFCOUNT;
    wset[EVr_AllPinWriteReg] = wr_GFCOUNT;
    wset[EVr_StoredStateReg] = wr_GFCOUNT;
    wset[EVr_AllPinWriteSSReg] = wr_GFCOUNT;
    evReg.Configure (reg, rd_GFCOUNT, wset);
}
/* ***************************************************************************** */

void wr_TSTCA (reg_names /*reg*/, int32 /*instance*/, int32 /*value*/)
{
}

int32 rd_TSTCA (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = tr_read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return tr_read (_TSTCA16, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_TSTCA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCA;
    wset[EVr_AllPinWriteReg] = wr_TSTCA;
    wset[EVr_StoredStateReg] = wr_TSTCA;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCA;
    evReg.Configure (reg, rd_TSTCA, wset);
}

void config__TSTCA4 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCA;
    wset[EVr_AllPinWriteReg] = wr_TSTCA;
    wset[EVr_StoredStateReg] = wr_TSTCA;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCA;
    evReg.Configure (reg, rd_TSTCA, wset);
}

void config__TSTCA16 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCA;
    wset[EVr_AllPinWriteReg] = wr_TSTCA;
    wset[EVr_StoredStateReg] = wr_TSTCA;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCA;
    evReg.Configure (reg, rd_TSTCA, wset);
}

void config__TSTCAAB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCA;
    wset[EVr_AllPinWriteReg] = wr_TSTCA;
    wset[EVr_StoredStateReg] = wr_TSTCA;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCA;
    evReg.Configure (reg, rd_TSTCA, wset);
}

void config__TSTCAAC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCA;
    wset[EVr_AllPinWriteReg] = wr_TSTCA;
    wset[EVr_StoredStateReg] = wr_TSTCA;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCA;
    evReg.Configure (reg, rd_TSTCA, wset);
}

/* ***************************************************************************** */

void wr_TSTCB (reg_names /*reg*/, int32 /*instance*/, int32 /*value*/)
{
}

int32 rd_TSTCB (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = tr_read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return tr_read (_TSTCB16, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_TSTCB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCB;
    wset[EVr_AllPinWriteReg] = wr_TSTCB;
    wset[EVr_StoredStateReg] = wr_TSTCB;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCB;
    evReg.Configure (reg, rd_TSTCB, wset);
}

void config__TSTCB4 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCB;
    wset[EVr_AllPinWriteReg] = wr_TSTCB;
    wset[EVr_StoredStateReg] = wr_TSTCB;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCB;
    evReg.Configure (reg, rd_TSTCB, wset);
}

void config__TSTCB16 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCB;
    wset[EVr_AllPinWriteReg] = wr_TSTCB;
    wset[EVr_StoredStateReg] = wr_TSTCB;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCB;
    evReg.Configure (reg, rd_TSTCB, wset);
}

void config__TSTCBAB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCB;
    wset[EVr_AllPinWriteReg] = wr_TSTCB;
    wset[EVr_StoredStateReg] = wr_TSTCB;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCB;
    evReg.Configure (reg, rd_TSTCB, wset);
}

void config__TSTCBAC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TSTCB;
    wset[EVr_AllPinWriteReg] = wr_TSTCB;
    wset[EVr_StoredStateReg] = wr_TSTCB;
    wset[EVr_AllPinWriteSSReg] = wr_TSTCB;
    evReg.Configure (reg, rd_TSTCB, wset);
}

/* ***************************************************************************** */

int32 rd_TGD1 (reg_names, int32 instance)
{
    return tr_read (TGD1, instance);
}

int32 rd_TGD2 (reg_names, int32 instance)
{
    return tr_read (TGD2, instance);
}

int32 rd_TGD3 (reg_names, int32 instance)
{
    return tr_read (TGD3, instance);
}

int32 rd_TGD4 (reg_names, int32 instance)
{
   return tr_read (TGD4, instance);
}

/* ***************************************************************************** */

int32 rd_TGR1 (reg_names, int32 instance)
{
    return tr_read (TGR1, instance);
}

int32 rd_TGR2 (reg_names, int32 instance)
{
    return tr_read (TGR2, instance);
}

int32 rd_TGR3 (reg_names, int32 instance)
{
    return tr_read (TGR3, instance);
}

int32 rd_TGR4 (reg_names, int32 instance)
{
   return tr_read (TGR4, instance);
}
/* ***************************************************************************** */

void wr_FATG1_DNOA (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD1, inst, value);
        write_sim_reg (TGD12EV, inst, 0x20 | EVx_NO_ACTION);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    *((unsigned32 *) reg_addr) = (unsigned32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((unsigned32 *) reg_addr) = (unsigned32) (0x20 | EVx_NO_ACTION);
#endif
}

void wr_FATG1_DNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD1, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_NO_ACTION));
}

int32 rd_FATG1_DNOA (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_DNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_DNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG1_DNOA;
    wset[EVr_StoredStateReg] = wr_FATG1_DNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_DNOA_SS;
    evReg.Configure (reg, rd_TGD1, wset);
}

/* ***************************************************************************** */

void wr_FATG1_RNOA (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR1, inst, value);
        write_sim_reg (TGR12EV, inst, 0x20 | EVx_NO_ACTION);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    *((unsigned32 *) reg_addr) = (unsigned32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((unsigned32 *) reg_addr) = (unsigned32) (0x20 | EVx_NO_ACTION);
#endif
}

void wr_FATG1_RNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_NO_ACTION));
}

int32 rd_FATG1_RNOA (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_RNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_RNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG1_RNOA;
    wset[EVr_StoredStateReg] = wr_FATG1_RNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_RNOA_SS;
    evReg.Configure (reg, rd_TGR1, wset);
}

/* ******************************************************************** */

void wr_FATG1_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD1, inst, value);
        write_sim_reg (TGD12EV, inst, 0x20 | EVx_LOW);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_LOW);
#endif
}

void wr_FATG1_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD1, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_LOW));
}

int32 rd_FATG1_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_L;
    wset[EVr_StoredStateReg] = wr_FATG1_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_L_SS;
    evReg.Configure (reg, rd_TGD1, wset);
}

/* ******************************************************************** */

void wr_FATG1_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD1, inst, value);
        write_sim_reg (TGD12EV, inst, 0x20 | EVx_HIGH);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_HIGH);
#endif
}

void wr_FATG1_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD1, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_HIGH));
}

int32 rd_FATG1_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_H;
    wset[EVr_StoredStateReg] = wr_FATG1_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_H_SS;
    evReg.Configure (reg, rd_TGD1, wset);
}

/* ******************************************************************** */

void wr_FATG1_OFF (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD1, inst, value);
        write_sim_reg (TGD12EV, inst, 0x20 | EVx_OFF);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OFF);
#endif
}

void wr_FATG1_OFF_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD1, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_OFF));
}

int32 rd_FATG1_OFF (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_OFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OFF;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OFF;
    wset[EVr_StoredStateReg] = wr_FATG1_OFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OFF_SS;
    evReg.Configure (reg, rd_TGD1, wset);
}

/* ******************************************************************** */

void wr_FATG1_ON (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD1, inst, value);
        write_sim_reg (TGD12EV, inst, 0x20 | EVx_ON);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ON);
#endif
}

void wr_FATG1_ON_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD1, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_ON));
}

int32 rd_FATG1_ON (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ON;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ON;
    wset[EVr_StoredStateReg] = wr_FATG1_ON_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ON_SS;
    evReg.Configure (reg, rd_TGD1, wset);
}

/* ******************************************************************** */

void wr_FATG1_ON_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD1, inst, value);
        write_sim_reg (TGD12EV, inst, 0x20 | EVx_ON_LOW);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ON_LOW);
#endif
}

void wr_FATG1_ON_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD1, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_ON_LOW));
}

int32 rd_FATG1_ON_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_ON_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG1_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ON_L_SS;
    evReg.Configure (reg, rd_TGD1, wset);
}

/* ******************************************************************** */

void wr_FATG1_ON_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD1, inst, value);
        write_sim_reg (TGD12EV, inst, 0x20 | EVx_ON_HIGH);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ON_HIGH);
#endif
}

void wr_FATG1_ON_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD1, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_ON_HIGH));
}

int32 rd_FATG1_ON_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD1].reg_base_addr + ((inst & reg_info[TGD1].addr_mask) << reg_info[TGD1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_ON_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG1_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ON_H_SS;
    evReg.Configure (reg, rd_TGD1, wset);
}

/* ******************************************************************** */

void wr_FATG1_ES1F (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR1, inst, value);
        write_sim_reg (TGR12EV, inst, 0x20 | EVx_ES1_FLOAT);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES1_FLOAT);
#endif
}

void wr_FATG1_ES1F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_ES1_FLOAT));
}

int32 rd_FATG1_ES1F (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_ES1F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ES1F;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ES1F;
    wset[EVr_StoredStateReg] = wr_FATG1_ES1F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ES1F_SS;
    evReg.Configure (reg, rd_TGR1, wset);
}

/* ******************************************************************** */

void wr_FATG1_ES1L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR1, inst, value);
        write_sim_reg (TGR12EV, inst, 0x20 | EVx_ES1_LOW);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES1_LOW);
#endif
}

void wr_FATG1_ES1L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_ES1_LOW));
}

int32 rd_FATG1_ES1L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_ES1L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ES1L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ES1L;
    wset[EVr_StoredStateReg] = wr_FATG1_ES1L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ES1L_SS;
    evReg.Configure (reg, rd_TGR1, wset);
}

/* ******************************************************************** */

void wr_FATG1_ES1H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR1, inst, value);
        write_sim_reg (TGR12EV, inst, 0x20 | EVx_ES1_HIGH);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES1_HIGH);
#endif
}

void wr_FATG1_ES1H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_ES1_HIGH));
}

int32 rd_FATG1_ES1H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_ES1H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_ES1H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_ES1H;
    wset[EVr_StoredStateReg] = wr_FATG1_ES1H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_ES1H_SS;
    evReg.Configure (reg, rd_TGR1, wset);
}

/* ******************************************************************** */

void wr_FATG1_OW_V (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR1, inst, value);
        write_sim_reg (TGR12EV, inst, 0x20 | EVx_OW_VALID);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OW_VALID);
#endif
}

void wr_FATG1_OW_V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_OW_VALID));
}

int32 rd_FATG1_OW_V (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_OW_V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OW_V;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OW_V;
    wset[EVr_StoredStateReg] = wr_FATG1_OW_V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OW_V_SS;
    evReg.Configure (reg, rd_TGR1, wset);
}

/* ******************************************************************** */

void wr_FATG1_OW_F (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR1, inst, value);
        write_sim_reg (TGR12EV, inst, 0x20 | EVx_OW_FLOAT);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OW_FLOAT);
#endif
}

void wr_FATG1_OW_F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_OW_FLOAT));
}

int32 rd_FATG1_OW_F (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_OW_F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OW_F;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OW_F;
    wset[EVr_StoredStateReg] = wr_FATG1_OW_F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OW_F_SS;
    evReg.Configure (reg, rd_TGR1, wset);
}

/* ******************************************************************** */

void wr_FATG1_OW_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR1, inst, value);
        write_sim_reg (TGR12EV, inst, 0x20 | EVx_OW_LOW);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OW_LOW);
#endif
}

void wr_FATG1_OW_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_OW_LOW));
}

int32 rd_FATG1_OW_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_OW_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OW_L;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OW_L;
    wset[EVr_StoredStateReg] = wr_FATG1_OW_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OW_L_SS;
    evReg.Configure (reg, rd_TGR1, wset);
}

/* ******************************************************************** */

void wr_FATG1_OW_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR1, inst, value);
        write_sim_reg (TGR12EV, inst, 0x20 | EVx_OW_HIGH);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OW_HIGH);
#endif
}

void wr_FATG1_OW_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_OW_HIGH));
}

int32 rd_FATG1_OW_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR1, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR1].reg_base_addr + ((inst & reg_info[TGR1].addr_mask) << reg_info[TGR1].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG1_OW_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1_OW_H;
    wset[EVr_AllPinWriteReg] = wr_FATG1_OW_H;
    wset[EVr_StoredStateReg] = wr_FATG1_OW_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_OW_H_SS;
    evReg.Configure (reg, rd_TGR1, wset);
}

/* ******************************************************************** */

void
config_FATG1_DWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;

    evReg.Configure (reg, rd_TGD1, wset);
}
/* ******************************************************************** */

void
config_FATG1_RWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;

    evReg.Configure (reg, rd_TGR1, wset);
}
/* ******************************************************************** */

void wr_FATG2_DNOA (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD2, inst, value);
        write_sim_reg (TGD12EV, inst, (0x20 | EVx_NO_ACTION) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_NO_ACTION) << 16);
#endif
}

void wr_FATG2_DNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD2, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_NO_ACTION) << 16);
}

int32 rd_FATG2_DNOA (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_DNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_DNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG2_DNOA;
    wset[EVr_StoredStateReg] = wr_FATG2_DNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_DNOA_SS;
    evReg.Configure (reg, rd_TGD2, wset);
}

/* ******************************************************************** */

void wr_FATG2_RNOA (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_NO_ACTION) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_NO_ACTION) << 16);
#endif
}

void wr_FATG2_RNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_NO_ACTION) << 16);
}

int32 rd_FATG2_RNOA (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_RNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_RNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG2_RNOA;
    wset[EVr_StoredStateReg] = wr_FATG2_RNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_RNOA_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}
/* ******************************************************************** */

void wr_FATG2_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD2, inst, value);
        write_sim_reg (TGD12EV, inst, (0x20 | EVx_LOW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_LOW) << 16);
#endif
}

void wr_FATG2_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD2, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_LOW) << 16);
}

int32 rd_FATG2_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_L;
    wset[EVr_StoredStateReg] = wr_FATG2_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_L_SS;
    evReg.Configure (reg, rd_TGD2, wset);
}

/* ******************************************************************** */

void wr_FATG2_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD2, inst, value);
        write_sim_reg (TGD12EV, inst, (0x20 | EVx_HIGH) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_HIGH) << 16);
#endif
}

void wr_FATG2_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD2, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_HIGH) << 16);
}

int32 rd_FATG2_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_H;
    wset[EVr_StoredStateReg] = wr_FATG2_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_H_SS;
    evReg.Configure (reg, rd_TGD2, wset);
}

/* ******************************************************************** */

void wr_FATG2_OFF (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD2, inst, value);
        write_sim_reg (TGD12EV, inst, (0x20 | EVx_OFF) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_OFF) << 16);
#endif
}

void wr_FATG2_OFF_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD2, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_OFF) << 16);
}

int32 rd_FATG2_OFF (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_OFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_OFF;
    wset[EVr_AllPinWriteReg] = wr_FATG2_OFF;
    wset[EVr_StoredStateReg] = wr_FATG2_OFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_OFF_SS;
    evReg.Configure (reg, rd_TGD2, wset);
}

/* ******************************************************************** */

void wr_FATG2_ON (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD2, inst, value);
        write_sim_reg (TGD12EV, inst, (0x20 | EVx_ON) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ON) << 16);
#endif
}

void wr_FATG2_ON_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD2, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_ON) << 16);
}

int32 rd_FATG2_ON (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ON;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ON;
    wset[EVr_StoredStateReg] = wr_FATG2_ON_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ON_SS;
    evReg.Configure (reg, rd_TGD2, wset);
}

/* ******************************************************************** */

void wr_FATG2_ON_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD2, inst, value);
        write_sim_reg (TGD12EV, inst, (0x20 | EVx_ON_LOW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ON_LOW) << 16);
#endif
}

void wr_FATG2_ON_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD2, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_ON_LOW) << 16);
}

int32 rd_FATG2_ON_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_ON_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG2_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ON_L_SS;
    evReg.Configure (reg, rd_TGD2, wset);
}

/* ******************************************************************** */

void wr_FATG2_ON_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD2, inst, value);
        write_sim_reg (TGD12EV, inst, (0x20 | EVx_ON_HIGH) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD12EV].reg_base_addr + ((inst & reg_info[TGD12EV].addr_mask) << reg_info[TGD12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ON_HIGH) << 16);
#endif
}

void wr_FATG2_ON_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD2, inst, value);
    ev_FastMarkerWriteSS (TGD12EV, inst, (0x20 | EVx_ON_HIGH) << 16);
}

int32 rd_FATG2_ON_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD2].reg_base_addr + ((inst & reg_info[TGD2].addr_mask) << reg_info[TGD2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_ON_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG2_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ON_H_SS;
    evReg.Configure (reg, rd_TGD2, wset);
}

/* ******************************************************************** */

void wr_FATG2_ES2F (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_ES2_FLOAT) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES2_FLOAT) << 16;
#endif
}

void wr_FATG2_ES2F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_ES2_FLOAT) << 16);
}

int32 rd_FATG2_ES2F (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_ES2F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ES2F;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ES2F;
    wset[EVr_StoredStateReg] = wr_FATG2_ES2F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ES2F_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}

/* ******************************************************************** */

void wr_FATG2_ES2L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_ES2_LOW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES2_LOW) << 16;
#endif
}

void wr_FATG2_ES2L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_ES2_LOW) << 16);
}

int32 rd_FATG2_ES2L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_ES2L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ES2L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ES2L;
    wset[EVr_StoredStateReg] = wr_FATG2_ES2L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ES2L_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}

/* ******************************************************************** */

void wr_FATG2_ES2H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_ES2_HIGH) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES2_HIGH) << 16;
#endif
}

void wr_FATG2_ES2H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_ES2_HIGH) << 16);
}

int32 rd_FATG2_ES2H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_ES2H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_ES2H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_ES2H;
    wset[EVr_StoredStateReg] = wr_FATG2_ES2H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_ES2H_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_CW) << 16;
#endif
}

void wr_FATG2_CW_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG2_CW (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_CW (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW_V (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_CW) << 16);
#endif
}

void wr_FATG2_CW_V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG2_CW_V (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_CW_V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW_V;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW_V;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_V_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW_F (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_CW) << 16);
#endif
}

void wr_FATG2_CW_F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG2_CW_F (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_CW_F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW_F;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW_F;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_F_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_CW) << 16);
#endif
}

void wr_FATG2_CW_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG2_CW_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_CW_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW_L;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW_L;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_L_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}

/* ******************************************************************** */

void wr_FATG2_CW_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR2, inst, value);
        write_sim_reg (TGR12EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR12EV].reg_base_addr + ((inst & reg_info[TGR12EV].addr_mask) << reg_info[TGR12EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_CW) << 16);
#endif
}

void wr_FATG2_CW_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, inst, value);
    ev_FastMarkerWriteSS (TGR12EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG2_CW_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR2, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR2].reg_base_addr + ((inst & reg_info[TGR2].addr_mask) << reg_info[TGR2].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG2_CW_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2_CW_H;
    wset[EVr_AllPinWriteReg] = wr_FATG2_CW_H;
    wset[EVr_StoredStateReg] = wr_FATG2_CW_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_CW_H_SS;
    evReg.Configure (reg, rd_TGR2, wset);
}

/* ******************************************************************** */

void
config_FATG2_DWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;

    evReg.Configure (reg, rd_TGD2, wset);
}
/* ******************************************************************** */

void
config_FATG2_RWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;

    evReg.Configure (reg, rd_TGR2, wset);
}
/* ******************************************************************** */


void wr_FATG3_DNOA (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD3, inst, value);
        write_sim_reg (TGD34EV, inst, 0x20 | EVx_NO_ACTION);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_NO_ACTION);
#endif
}

void wr_FATG3_DNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD3, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_NO_ACTION));
}

int32 rd_FATG3_DNOA (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_DNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_DNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG3_DNOA;
    wset[EVr_StoredStateReg] = wr_FATG3_DNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_DNOA_SS;
    evReg.Configure (reg, rd_TGD3, wset);
}

/* ******************************************************************** */

void wr_FATG3_RNOA (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR3, inst, value);
        write_sim_reg (TGR34EV, inst, 0x20 | EVx_NO_ACTION);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_NO_ACTION);
#endif
}

void wr_FATG3_RNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_NO_ACTION));
}

int32 rd_FATG3_RNOA (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_RNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_RNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG3_RNOA;
    wset[EVr_StoredStateReg] = wr_FATG3_RNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_RNOA_SS;
    evReg.Configure (reg, rd_TGR3, wset);
}

/* ******************************************************************** */

void wr_FATG3_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD3, inst, value);
        write_sim_reg (TGD34EV, inst, 0x20 | EVx_LOW);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_LOW);
#endif
}

void wr_FATG3_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD3, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_LOW));
}

int32 rd_FATG3_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_L;
    wset[EVr_StoredStateReg] = wr_FATG3_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_L_SS;
    evReg.Configure (reg, rd_TGD3, wset);
}

/* ******************************************************************** */

void wr_FATG3_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD3, inst, value);
        write_sim_reg (TGD34EV, inst, 0x20 | EVx_HIGH);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_HIGH);
#endif
}

void wr_FATG3_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD3, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_HIGH));
}

int32 rd_FATG3_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_H;
    wset[EVr_StoredStateReg] = wr_FATG3_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_H_SS;
    evReg.Configure (reg, rd_TGD3, wset);
}

/* ******************************************************************** */

void wr_FATG3_OFF (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD3, inst, value);
        write_sim_reg (TGD34EV, inst, 0x20 | EVx_OFF);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OFF);
#endif
}

void wr_FATG3_OFF_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD3, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_OFF));
}

int32 rd_FATG3_OFF (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_OFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OFF;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OFF;
    wset[EVr_StoredStateReg] = wr_FATG3_OFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OFF_SS;
    evReg.Configure (reg, rd_TGD3, wset);
}

/* ******************************************************************** */

void wr_FATG3_ON (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD3, inst, value);
        write_sim_reg (TGD34EV, inst, 0x20 | EVx_ON);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ON);
#endif
}

void wr_FATG3_ON_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD3, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_ON));
}

int32 rd_FATG3_ON (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ON;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ON;
    wset[EVr_StoredStateReg] = wr_FATG3_ON_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ON_SS;
    evReg.Configure (reg, rd_TGD3, wset);
}

/* ******************************************************************** */

void wr_FATG3_ON_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD3, inst, value);
        write_sim_reg (TGD34EV, inst, 0x20 | EVx_ON_LOW);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ON_LOW);
#endif
}

void wr_FATG3_ON_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD3, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_ON_LOW));
}

int32 rd_FATG3_ON_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_ON_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG3_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ON_L_SS;
    evReg.Configure (reg, rd_TGD3, wset);
}

/* ******************************************************************** */

void wr_FATG3_ON_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD3, inst, value);
        write_sim_reg (TGD34EV, inst, 0x20 | EVx_ON_HIGH);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ON_HIGH);
#endif
}

void wr_FATG3_ON_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD3, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_ON_HIGH));
}

int32 rd_FATG3_ON_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD3].reg_base_addr + ((inst & reg_info[TGD3].addr_mask) << reg_info[TGD3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_ON_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG3_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ON_H_SS;
    evReg.Configure (reg, rd_TGD3, wset);
}

/* ******************************************************************** */

void wr_FATG3_ES1F (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR3, inst, value);
        write_sim_reg (TGR34EV, inst, 0x20 | EVx_ES1_FLOAT);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES1_FLOAT);
#endif
}

void wr_FATG3_ES1F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_ES1_FLOAT));
}

int32 rd_FATG3_ES1F (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_ES1F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ES1F;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ES1F;
    wset[EVr_StoredStateReg] = wr_FATG3_ES1F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ES1F_SS;
    evReg.Configure (reg, rd_TGR3, wset);
}

/* ******************************************************************** */

void wr_FATG3_ES1L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR3, inst, value);
        write_sim_reg (TGR34EV, inst, 0x20 | EVx_ES1_LOW);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES1_LOW);
#endif
}

void wr_FATG3_ES1L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_ES1_LOW));
}

int32 rd_FATG3_ES1L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_ES1L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ES1L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ES1L;
    wset[EVr_StoredStateReg] = wr_FATG3_ES1L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ES1L_SS;
    evReg.Configure (reg, rd_TGR3, wset);
}

/* ******************************************************************** */

void wr_FATG3_ES1H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR3, inst, value);
        write_sim_reg (TGR34EV, inst, 0x20 | EVx_ES1_HIGH);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_ES1_HIGH);
#endif
}

void wr_FATG3_ES1H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_ES1_HIGH));
}

int32 rd_FATG3_ES1H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_ES1H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_ES1H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_ES1H;
    wset[EVr_StoredStateReg] = wr_FATG3_ES1H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_ES1H_SS;
    evReg.Configure (reg, rd_TGR3, wset);
}

/* ******************************************************************** */

void wr_FATG3_OW_V (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR3, inst, value);
        write_sim_reg (TGR34EV, inst, 0x20 | EVx_OW_VALID);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OW_VALID);
#endif
}

void wr_FATG3_OW_V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_OW_VALID));
}

int32 rd_FATG3_OW_V (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_OW_V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OW_V;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OW_V;
    wset[EVr_StoredStateReg] = wr_FATG3_OW_V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OW_V_SS;
    evReg.Configure (reg, rd_TGR3, wset);
}

/* ******************************************************************** */

void wr_FATG3_OW_F (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR3, inst, value);
        write_sim_reg (TGR34EV, inst, 0x20 | EVx_OW_FLOAT);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OW_FLOAT);
#endif
}

void wr_FATG3_OW_F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_OW_FLOAT));
}

int32 rd_FATG3_OW_F (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_OW_F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OW_F;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OW_F;
    wset[EVr_StoredStateReg] = wr_FATG3_OW_F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OW_F_SS;
    evReg.Configure (reg, rd_TGR3, wset);
}

/* ******************************************************************** */

void wr_FATG3_OW_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR3, inst, value);
        write_sim_reg (TGR34EV, inst, 0x20 | EVx_OW_LOW);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OW_LOW);
#endif
}

void wr_FATG3_OW_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_OW_LOW));
}

int32 rd_FATG3_OW_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_OW_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OW_L;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OW_L;
    wset[EVr_StoredStateReg] = wr_FATG3_OW_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OW_L_SS;
    evReg.Configure (reg, rd_TGR3, wset);
}

/* ******************************************************************** */

void wr_FATG3_OW_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR3, inst, value);
        write_sim_reg (TGR34EV, inst, 0x20 | EVx_OW_HIGH);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_OW_HIGH);
#endif
}

void wr_FATG3_OW_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_OW_HIGH));
}

int32 rd_FATG3_OW_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR3, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR3].reg_base_addr + ((inst & reg_info[TGR3].addr_mask) << reg_info[TGR3].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG3_OW_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3_OW_H;
    wset[EVr_AllPinWriteReg] = wr_FATG3_OW_H;
    wset[EVr_StoredStateReg] = wr_FATG3_OW_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_OW_H_SS;
    evReg.Configure (reg, rd_TGR3, wset);
}

/* ******************************************************************** */

void
config_FATG3_DWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;

    evReg.Configure (reg, rd_TGD3, wset);
}

/* ******************************************************************** */

void
config_FATG3_RWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;

    evReg.Configure (reg, rd_TGR3, wset);
}
/* ******************************************************************** */

void wr_FATG4_DNOA (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD4, inst, value);
        write_sim_reg (TGD34EV, inst, (0x20 | EVx_NO_ACTION) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_NO_ACTION) << 16);
#endif
}

void wr_FATG4_DNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD4, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_NO_ACTION) << 16);
}

int32 rd_FATG4_DNOA (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_DNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_DNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG4_DNOA;
    wset[EVr_StoredStateReg] = wr_FATG4_DNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_DNOA_SS;
    evReg.Configure (reg, rd_TGD4, wset);
}

/* ******************************************************************** */

void wr_FATG4_RNOA (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_NO_ACTION) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_NO_ACTION) << 16);
#endif
}

void wr_FATG4_RNOA_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_NO_ACTION) << 16);
}

int32 rd_FATG4_RNOA (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_RNOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_RNOA;
    wset[EVr_AllPinWriteReg] = wr_FATG4_RNOA;
    wset[EVr_StoredStateReg] = wr_FATG4_RNOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_RNOA_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void wr_FATG4_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD4, inst, value);
        write_sim_reg (TGD34EV, inst, (0x20 | EVx_LOW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_LOW) << 16);
#endif
}

void wr_FATG4_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD4, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_LOW) << 16);
}

int32 rd_FATG4_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_L;
    wset[EVr_StoredStateReg] = wr_FATG4_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_L_SS;
    evReg.Configure (reg, rd_TGD4, wset);
}

/* ******************************************************************** */

void wr_FATG4_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD4, inst, value);
        write_sim_reg (TGD34EV, inst, (0x20 | EVx_HIGH) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_HIGH) << 16);
#endif
}

void wr_FATG4_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD4, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_HIGH) << 16);
}

int32 rd_FATG4_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_H;
    wset[EVr_StoredStateReg] = wr_FATG4_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_H_SS;
    evReg.Configure (reg, rd_TGD4, wset);
}

/* ******************************************************************** */

void wr_FATG4_OFF (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD4, inst, value);
        write_sim_reg (TGD34EV, inst, (0x20 | EVx_OFF) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_OFF) << 16);
#endif
}

void wr_FATG4_OFF_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD4, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_OFF) << 16);
}

int32 rd_FATG4_OFF (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_OFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_OFF;
    wset[EVr_AllPinWriteReg] = wr_FATG4_OFF;
    wset[EVr_StoredStateReg] = wr_FATG4_OFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_OFF_SS;
    evReg.Configure (reg, rd_TGD4, wset);
}

/* ******************************************************************** */

void wr_FATG4_ON (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD4, inst, value);
        write_sim_reg (TGD34EV, inst, (0x20 | EVx_ON) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ON) << 16);
#endif
}

void wr_FATG4_ON_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD4, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_ON) << 16);
}

int32 rd_FATG4_ON (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_ON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ON;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ON;
    wset[EVr_StoredStateReg] = wr_FATG4_ON_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ON_SS;
    evReg.Configure (reg, rd_TGD4, wset);
}

/* ******************************************************************** */

void wr_FATG4_ON_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD4, inst, value);
        write_sim_reg (TGD34EV, inst, (0x20 | EVx_ON_LOW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ON_LOW) << 16);
#endif
}

void wr_FATG4_ON_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD4, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_ON_LOW) << 16);
}

int32 rd_FATG4_ON_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_ON_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ON_L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ON_L;
    wset[EVr_StoredStateReg] = wr_FATG4_ON_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ON_L_SS;
    evReg.Configure (reg, rd_TGD4, wset);
}

/* ******************************************************************** */

void wr_FATG4_ON_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGD4, inst, value);
        write_sim_reg (TGD34EV, inst, (0x20 | EVx_ON_HIGH) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGD34EV].reg_base_addr + ((inst & reg_info[TGD34EV].addr_mask) << reg_info[TGD34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ON_HIGH) << 16);
#endif
}

void wr_FATG4_ON_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGD4, inst, value);
    ev_FastMarkerWriteSS (TGD34EV, inst, (0x20 | EVx_ON_HIGH) << 16);
}

int32 rd_FATG4_ON_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGD4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGD4].reg_base_addr + ((inst & reg_info[TGD4].addr_mask) << reg_info[TGD4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_ON_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ON_H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ON_H;
    wset[EVr_StoredStateReg] = wr_FATG4_ON_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ON_H_SS;
    evReg.Configure (reg, rd_TGD4, wset);
}

/* ******************************************************************** */
void wr_FATG4_CW (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) (0x20 | EVx_CW) << 16;
#endif
}

void wr_FATG4_CW_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG4_CW (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_CW (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void wr_FATG4_CW_V (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_CW) << 16);
#endif
}

void wr_FATG4_CW_V_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG4_CW_V (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_CW_V (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW_V;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW_V;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_V_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_V_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void wr_FATG4_CW_F (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_CW) << 16);
#endif
}

void wr_FATG4_CW_F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG4_CW_F (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_CW_F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW_F;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW_F;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_F_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void wr_FATG4_CW_L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_CW) << 16);
#endif
}

void wr_FATG4_CW_L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG4_CW_L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_CW_L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW_L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW_L;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_L_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void wr_FATG4_CW_H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_CW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_CW) << 16);
#endif
}

void wr_FATG4_CW_H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_CW) << 16);
}

int32 rd_FATG4_CW_H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_CW_H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_CW_H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_CW_H;
    wset[EVr_StoredStateReg] = wr_FATG4_CW_H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_CW_H_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void wr_FATG4_ES2F (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_ES2_FLOAT) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ES2_FLOAT) << 16);
#endif
}

void wr_FATG4_ES2F_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_ES2_FLOAT) << 16);
}

int32 rd_FATG4_ES2F (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_ES2F (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ES2F;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ES2F;
    wset[EVr_StoredStateReg] = wr_FATG4_ES2F_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ES2F_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void wr_FATG4_ES2L (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_ES2_LOW) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ES2_LOW) << 16);
#endif
}

void wr_FATG4_ES2L_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_ES2_LOW) << 16);
}

int32 rd_FATG4_ES2L (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_ES2L (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ES2L;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ES2L;
    wset[EVr_StoredStateReg] = wr_FATG4_ES2L_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ES2L_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void wr_FATG4_ES2H (reg_names /*reg*/, int32 inst, int32 value)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim) {
        write_sim_reg (TGR4, inst, value);
        write_sim_reg (TGR34EV, inst, (0x20 | EVx_ES2_HIGH) << 16);
    }
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    *((int32 *) reg_addr) = (int32) value;
    reg_addr = reg_info[TGR34EV].reg_base_addr + ((inst & reg_info[TGR34EV].addr_mask) << reg_info[TGR34EV].addr_shift);
    *((int32 *) reg_addr) = (int32) ((0x20 | EVx_ES2_HIGH) << 16);
#endif
}

void wr_FATG4_ES2H_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, inst, value);
    ev_FastMarkerWriteSS (TGR34EV, inst, (0x20 | EVx_ES2_HIGH) << 16);
}

int32 rd_FATG4_ES2H (reg_names /*reg*/, int32 inst)
{
#if defined(PHASE_TPA_SIM) 
    if (tr_sp -> hwp_to_reg_sim)
        return read_sim_reg (TGR4, inst);
    return 0;
#elif defined(PHASE_TPA)
    unsigned32 reg_addr = reg_info[TGR4].reg_base_addr + ((inst & reg_info[TGR4].addr_mask) << reg_info[TGR4].addr_shift);
    return *((int32 *) reg_addr);
#else
    return 0;
#endif
}

void config_FATG4_ES2H (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4_ES2H;
    wset[EVr_AllPinWriteReg] = wr_FATG4_ES2H;
    wset[EVr_StoredStateReg] = wr_FATG4_ES2H_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_ES2H_SS;
    evReg.Configure (reg, rd_TGR4, wset);
}

/* ******************************************************************** */

void
config_FATG4_DWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;

    evReg.Configure (reg, rd_TGD4, wset);
}

/* ******************************************************************** */

void
config_FATG4_RWC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    // This is a pseudo register to facilitate special calibration

    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;

    evReg.Configure (reg, rd_TGR4, wset);
}
/* ******************************************************************** */

void wr_FATGEV_NOA (reg_names /*reg*/, int32 /*inst*/, int32 value)
{
    tr_write (CBALL, 0, 3);
    tr_write (FATSPTR, 0, 0x80 | value); 
    tr_write (TGD12EV, 0, 0xA000A0);
    tr_write (TGD34EV, 0, 0xA000A0);
    tr_write (TGR12EV, 0, 0xA000A0);
    tr_write (TGR34EV, 0, 0xA000A0);
    tr_write (CBALL, 0, 2);
}

void wr_FATGEV_NOA_APW (reg_names /*reg*/, int32 /*inst*/, int32 value)
{
    tr_write (FATSPTR, 0, 0x80 | value); 
    tr_write (TGD12EV, 0, 0xA000A0);
    tr_write (TGD34EV, 0, 0xA000A0);
    tr_write (TGR12EV, 0, 0xA000A0);
    tr_write (TGR34EV, 0, 0xA000A0);
}

void wr_FATGEV_NOA_SS (reg_names /*reg*/, int32 /*inst*/, int32 value)
{
    ev_FastMarkerWriteSS (CBALL, 0, 3);
    ev_FastMarkerWriteSS (FATSPTR, 0, 0x80 | value);
    ev_FastMarkerWriteSS (TGD12EV, 0, 0xA000A0);
    ev_FastMarkerWriteSS (TGD34EV, 0, 0xA000A0);
    ev_FastMarkerWriteSS (TGR12EV, 0, 0xA000A0);
    ev_FastMarkerWriteSS (TGR34EV, 0, 0xA000A0);
    ev_FastMarkerWriteSS (CBALL, 0, 2);
}

void wr_FATGEV_NOA_APW_SS (reg_names /*reg*/, int32 /*inst*/, int32 value)
{
    ev_FastMarkerWriteSS (FATSPTR, 0, 0x80 | value); 
    ev_FastMarkerWriteSS (TGD12EV, 0, 0xA000A0);
    ev_FastMarkerWriteSS (TGD34EV, 0, 0xA000A0);
    ev_FastMarkerWriteSS (TGR12EV, 0, 0xA000A0);
    ev_FastMarkerWriteSS (TGR34EV, 0, 0xA000A0);
}

int32 rd_FATGEV_NOA (reg_names /*reg*/, int32 inst)
{
    return tr_read (FATSPTR, inst);
}

void config_FATGEV_NOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATGEV_NOA;
    wset[EVr_AllPinWriteReg] = wr_FATGEV_NOA_APW;
    wset[EVr_StoredStateReg] = wr_FATGEV_NOA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATGEV_NOA_APW_SS;
    evReg.Configure (reg, rd_FATGEV_NOA, wset);
}

/* ******************************************************************** */

static int32 read_PTS_PER () {

    return (ev_conf.GetBasePeriodSteps ());
}

static void write_PTS_PER (int32 steps)	{
    ev_conf.SetBasePeriodSteps (steps / 10);  /* only steps of 1 Hz are used */
    TR_DEBUG2 (CLOCK, BIT_13, 0, "write_PTS_PER::Number of ticks away from %fMHz in steps of 0.1Hz are %d", PTS_CLOCK_DEFAULT/1e6, steps);
    double Freq = (double) (PTS_CLOCK_DEFAULT - (steps / 10));
    TR_DEBUG1 (CLOCK, BIT_13, 0, "write_PTS_PER::Program frequency to %sHz", feng (Freq));
    double base_per = (double) (1.0 / (Freq * PTS_TO_TGEN_CONVERSION_FACTOR));
    TR_DEBUG1 (CLOCK, BIT_13, 0, "write_PTS_PER::Program base period to %sS", feng (base_per));
    ev_conf.SetBasePeriod (base_per);
}

int32 rd_PTS_PER (reg_names /*reg*/, int32 /*instance*/)
{
    return (read_PTS_PER());  /* just return the cached base period value in 0.1Hz steps */
}

void wr_PTS_PER (reg_names /*reg*/, int32 /*instance*/, int32 steps)	
{
    ev_conf.SetBasePeriod (steps);
}

void wr_PTS_PER_SS (reg_names /*reg*/, int32 /*instance*/, int32 steps)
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
    wset[EVr_StoredStateReg] = wr_PTS_PER_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PTS_PER_SS;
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

void wr_BASE_PER_SS (reg_names /*reg*/, int32 /*instance*/, int32 steps)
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
    wset[EVr_StoredStateReg] = wr_BASE_PER_SS;
    wset[EVr_AllPinWriteSSReg] = wr_BASE_PER_SS;
    evReg.Configure (reg, rd_BASE_PER, wset);
}

/* ******************************************************************** */

#if defined(VX4_TEMPNT) || defined (VX6)
static int base_per_2_val;

int32 rd_BASE_PER_2 (reg_names /*reg*/, int32 /*instance*/)
{
    return base_per_2_val; // temp code
//return (read_PTS_PER());  /* just return the cached base period value in 0.1Hz steps */
}

void wr_BASE_PER_2 (reg_names /*reg*/, int32 /*instance*/, int32 steps)	
{
     base_per_2_val = steps; // temp code
    //    if (ev_conf.SetBasePeriod (steps))
    //	ev_conf.UpdateRTD ();
}

void wr_BASE_PER_2_SS (reg_names /*reg*/, int32 /*instance*/, int32 /*steps*/)
{
    //if (ev_conf.SetBasePeriod (steps))
    //	ev_conf.UpdateRTD ();
}

#endif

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
        tr_write (PEMODE, instance, evP_FunVxMode[value & 7]);
      if (value & 0xA0)                         /* Measure and DCL relay */
        tr_write (PERLY, instance, ((value >> 4) & 0xF));
}
 
 
void wr_PEPINFUN_SS (reg_names /*reg_name*/, int32 instance, int32 value)
{
      if (value & 0x8)                            /* Loadmode changing */
        tr_write_SS (PEMODE, instance, evP_FunVxMode[value & 7]);
      if (value & 0xA0)                          /* Measure and DCL relay */
        tr_write_SS (PERLY, instance, ((value >> 4) & 0xF));
}
 
int32 rd_PEPINFUN (reg_names /*reg_name*/, int32 instance)
{
    int ModeData, ii;
 
    int ret = 0;
        /* Process LoadMode */
    ModeData = tr_read (PEMODE, instance);
 
    ModeData = ModeData & evP_FunVxModeMask;
 
    for (ii = 0; ii < sizeof (evP_FunVxMode) / sizeof (int); ii++)
      {
        if (ModeData == (evP_FunVxMode[ii] & evP_FunVxModeMask))
        break;
      }
                       
    ret |= (ii & 0x7);

    int Relays = tr_read (PERLY, instance) ;  /* Measure and DCL relay */
        
    ret |= ((Relays << 4) & 0xF0);
    return ret;
}   
 
void config_PEPINFUN (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PEPINFUN;
    wset[EVr_AllPinWriteReg] = wr_PEPINFUN;
    wset[EVr_StoredStateReg] = wr_PEPINFUN_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEPINFUN_SS;
    evReg.Configure (reg, rd_PEPINFUN, wset);
}

/* ***************************************************************************** */

void wr_PEXBID(reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
     
}
 
void wr_PEXBID_SS (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
      
}
 
int32 rd_PEXBID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x08000000;
    return ret;
}   
 
void config_PEXBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PEXBID;
    wset[EVr_AllPinWriteReg] = wr_PEXBID;
    wset[EVr_StoredStateReg] = wr_PEXBID_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEXBID_SS;
    evReg.Configure (reg, rd_PEXBID, wset);
}

/* ***************************************************************************** */

void wr_VXBDID(reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
     
}
 
void wr_VXBDID_SS (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
      
}
 
int32 rd_VXBDID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x08000000;
    return ret;
}   
 
void config_VXBDID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_VXBDID;
    wset[EVr_AllPinWriteReg] = wr_VXBDID;
    wset[EVr_StoredStateReg] = wr_VXBDID_SS;
    wset[EVr_AllPinWriteSSReg] = wr_VXBDID_SS;
    evReg.Configure (reg, rd_VXBDID, wset);
}

/* ***************************************************************************** */

void wr_FACBID(reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
     
}
 
void wr_FACBID_SS (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
      
}
 
int32 rd_FACBID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x08000000;
    return ret;
}   
 
void config_FACBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_FACBID;
    wset[EVr_AllPinWriteReg] = wr_FACBID;
    wset[EVr_StoredStateReg] = wr_FACBID_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FACBID_SS;
    evReg.Configure (reg, rd_FACBID, wset);
}

/* ***************************************************************************** */

void wr_TMBBID(reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
     
}
 
void wr_TMBBID_SS (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
      
}
 
int32 rd_TMBBID (reg_names /*reg_name*/, int32 /*instance*/)
{
    int ret = 0x10000000;
    return ret;
}   
 
void config_TMBBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_TMBBID;
    wset[EVr_AllPinWriteReg] = wr_TMBBID;
    wset[EVr_StoredStateReg] = wr_TMBBID_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TMBBID_SS;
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
 
void wr_PSBID(reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
     
}
 
void wr_PSBID_SS (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
      
}

void config_PSBID (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PSBID;
    wset[EVr_AllPinWriteReg] = wr_PSBID;
    wset[EVr_StoredStateReg] = wr_PSBID_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PSBID_SS;
    evReg.Configure (reg, rd_PSBID, wset);
}

/* ***************************************************************************** */

int32 rd_PETMU (reg_names /*reg_name*/, int32 instance)
{
  int chdata = ((instance >> 1 ) & 7 ) | 0x8;
  
  tr_write (PETMUX, instance, chdata | (chdata << 4));
  int PETMU_data =  tr_read (PETMUCH, instance);

  return PETMU_data;
}
 
void wr_PETMU(reg_names /*reg_name*/, int32 instance, int32 value)
{
  int chdata = ((instance >> 1 ) & 7 ) | 0x8;
  
  tr_write (PETMUX, instance, chdata | (chdata << 4));
  tr_write (PETMUCH, instance, value);
}
 
void wr_PETMU_SS (reg_names /*reg_name*/, int32 instance, int32 value)
{
  int chdata = ((instance >> 1 ) & 7 ) | 0x8;
  
  tr_write_SS (PETMUX, instance, chdata | (chdata << 4));
  tr_write_SS (PETMUCH, instance, value);
      
}

void config_PETMU (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PETMU;
    wset[EVr_AllPinWriteReg] = wr_PETMU;
    wset[EVr_StoredStateReg] = wr_PETMU_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PETMU_SS;
    evReg.Configure (reg, rd_PETMU, wset);
}

/* ***************************************************************************** */

void wr_CPMALOG (reg_names /*reg*/, int32 /*instance*/, int32 /*value*/)
{
}

int32 rd_CPMALOG (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = tr_read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return tr_read (CPMALD, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_CPMALOG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_CPMALOG;
    wset[EVr_AllPinWriteReg] = wr_CPMALOG;
    wset[EVr_StoredStateReg] = wr_CPMALOG;
    wset[EVr_AllPinWriteSSReg] = wr_CPMALOG;
    evReg.Configure (reg, rd_CPMALOG, wset);
}

/* ***************************************************************************** */

void wr_DPMALOG (reg_names /*reg*/, int32 /*instance*/, int32 /*value*/)
{
}

int32 rd_DPMALOG (reg_names /*reg*/, int32 /*instance*/)
{
    int segen = tr_read (SEGEN, 0);
    for (int seg=0; seg<ev_MaxSegment; seg++)
	if (segen & (1 << seg))
	    return tr_read (DPMALD, cxt->GetSegmentMasterPin (seg));
    return 0;
}

void config_DPMALOG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_DPMALOG;
    wset[EVr_AllPinWriteReg] = wr_DPMALOG;
    wset[EVr_StoredStateReg] = wr_DPMALOG;
    wset[EVr_AllPinWriteSSReg] = wr_DPMALOG;
    evReg.Configure (reg, rd_DPMALOG, wset);
}

/* ***************************************************************************** */

// Global variables to cache the SEGCXT and TSEGCXT change value.
static int CachedTestPhysicalSegmentData = 0;
static int CachedSectionPhysicalSegmentData = 0;

int32 rd_VSEGEN (reg_names /* reg */, int32 /* instance */)
{
    return 0;
}

void wr_VSEGEN (reg_names /* reg */, int32 /* instance */, int32 value)
{
    if (cxt != NULL) {
	int PhysicalSegmentData;
	if (value == EVr_PT_INVALID_VSEGID) {	// Restore to global context (from cached value)
	    PhysicalSegmentData = cxt -> GetCachedPhysicalSegmentData ();
	}
	else if (value == EVr_PT_RESTORE_SECTION_SEGMENT) {	// Restore to last Section (updated by SEGCXT, TSEGCXT) segment context (from cached value)
	    PhysicalSegmentData = CachedSectionPhysicalSegmentData;
	}
	else if (value == EVr_PT_RESTORE_TEST_SEGMENT) {	// Restore to last Test (updated by TSEGCXT) segment context (from cached value)
	    PhysicalSegmentData = CachedTestPhysicalSegmentData;
	}
	else {	// Set the global context for current Virtual Segment Identifier
	    PhysicalSegmentData = cxt -> GetPhysicalSegmentData (value);
	}
	if (PhysicalSegmentData != 0) {
	    tr_write (SEGEN, 0, (PhysicalSegmentData | EVr_SEGEN_WRITE_BIT));
	}
    }
}

void wr_VSEGEN_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
}

void config_VSEGEN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_VSEGEN;
    wset[EVr_AllPinWriteReg] = wr_VSEGEN;
    wset[EVr_StoredStateReg] = wr_VSEGEN_SS;
    wset[EVr_AllPinWriteSSReg] = wr_VSEGEN_SS;
    evReg.Configure (reg, rd_VSEGEN, wset);
}

/* ***************************************************************************** */

int32 rd_SQCPM (reg_names /* reg */, int32 /* instance */)
{
    return EVr_SQCPM_RESERVED_ADDR;
}

void wr_SQCPM (reg_names /* reg */, int32 /* instance */, int32 value)
{
    // Cache the DPASTR before setting it
    int32 saved_dpastr = tr_read (DPASTR, 0);
    // Program the CPM END Seqence table entry
    tr_write (DPASTR, 0, EVr_SQCPM_RESERVED_ADDR);
    tr_write (SQSO, 0, EVP_SEQ_CPM_PAT);
    tr_write (SQSA, 0, EVP_SEQ_END_BIT);
    tr_write (SQCN, 0, value);
    // Now program the Sequence start/stop addresses
    tr_write (SQST, 0, EVr_SQCPM_RESERVED_ADDR);
    // As SQSP is s/w psuedo register, use evReg.Write instead of tr_write
    evReg.Write (SQSP, 0, EVr_SQCPM_RESERVED_ADDR);
    // Restore the cached DPASTR pointer
    tr_write (DPASTR, 0, saved_dpastr);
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

// To keep track of what was the last TestSegmentSetId when SEGCXT was changed
static int last_TestSegmentSetId = -1;
// To keep track of what was the last SegmentContextId when TSEGCXT was changed
static int last_SegmentContextId = -1;

int32 rd_SEGCXT (reg_names /* reg */, int32 /* instance */)
{
    return (cxt -> GetSegmentContextId ());
}

void wr_SEGCXT (reg_names /* reg */, int32 /* instance */, int32 value)
{
    int context = value & EVr_SEGCXT_ID_MASK;
    // Do the overhead of setting the BoardId, only if context has changed
    if ((cxt -> GetSegmentContextId () != context) || (cxt -> GetTestSegmentSetId () != last_TestSegmentSetId)) {
	last_TestSegmentSetId = cxt -> GetTestSegmentSetId ();
	cxt -> SetSegmentContextId (context);
	int SEGEN_value = 0;	// Defaults to 0
	if (value & EVr_SEGCXT_SID) {	// Not used any more
	    if (context == EVr_INVALID_SEGCXT_ID) {
		SEGEN_value = EVr_SEGEN_DATA_MASK;	// Need to enable all segments, which would enable all boards
	    }
	    else {
		ev_VSegmentInfo_struct *info = cxt -> GetSegmentContext (context);
		if (info != NULL) {
		    last_SegmentContextId = cxt -> GetSegmentContextId ();	// Update the cache
		    int max_segs = tpa_cf -> max_segments;
		    int seg = 0;
		    /* clear the physical assignment and virtual assignment maps */
		    cxt -> ResetVirtualAndPhysicalIdMap ();
		    /* make the physical assignment and update the virtual <-> physical map */
		    for (seg = 0; seg < max_segs; seg++) {
			int vseg = (*info)[seg];
			if ((vseg >= 0) && (cxt -> GetVirtualSegmentId (vseg) == -1)) {
			    cxt -> SetVirtualSegmentId  (seg, vseg);
			    cxt -> SetPhysicalSegmentId (vseg, seg);
			}
		    }
		    tr_write (SEGEN, 0, EVr_SEGEN_WRITE_BIT | EVr_SEGEN_DATA_MASK);	// Need all segments enabled for SEGID to be programmed
		    int max_vsegs = info -> NumVSegmentIds ();
		    for (int index = 0; index < max_vsegs; index++) {
			int vseg = (*info)[index];
			if (vseg >= 0) {
			    ev_SegmentConfig *config = cxt->GetSegmentConfig (vseg);
			    if (config != NULL) {
				int segment_id = cxt -> GetPhysicalSegmentId (vseg);
				if ((segment_id >= 8) || (segment_id < 0)) {
				    // Temp code : To protect against invalid segment_id (to be removed once VX4C matures)
				    TR_DEBUG2 (PAT_SIM, BIT_21, 0, "WARNING : segment_id updated from %d to 0 for ContextId = %d", segment_id, context);
				    segment_id = 0;
				}
				SEGEN_value |= (1 << segment_id);

				boolean flag = TRUE;
				for (int board = 0; board < ev_MaxSegmentBits; board++) {
				    if (config -> Get (board)) {
					int tpin = board * 16;
					tr_write (SEGID, tpin, 0x10 | segment_id);
					if (flag) {
					    cxt -> SetSegmentMasterPin (segment_id, tpin);
					    flag = FALSE;
					}
					TR_DEBUG3 (PAT_SIM, BIT_21, 0, "Wrote: SEGID pin: %d, value: 0x%x, SegmentMasterPin: %d",
						   tpin, 0x10 | segment_id, cxt->GetSegmentMasterPin (segment_id));
				    }
				}
			    }
			}
		    }
		}
	    }
	}
	if (value & EVr_SEGCXT_SEN) {
	    if (context == EVr_INVALID_SEGCXT_ID) {
		SEGEN_value = EVr_SEGEN_DATA_MASK;	// Need to enable all segments, which would enable all boards
	    }
	    else {
		ev_VSegmentInfo_struct *info = cxt -> GetSegmentContext (context);
		if (info != NULL) {
		    last_SegmentContextId = cxt -> GetSegmentContextId ();	// Update the cache
		    int max_vsegs = info -> NumVSegmentIds ();
		    for (int index = 0; index < max_vsegs; index++) {
			int vseg = (*info)[index];
			if (vseg >= 0) {
			    ev_SegmentConfig *config = cxt -> GetSegmentConfig (vseg);
			    if (config != NULL) {
				int segment_id = cxt -> GetPhysicalSegmentId (vseg);
				if ((segment_id >= 8) || (segment_id < 0)) {
				    // Temp code : To protect against invalid segment_id (to be removed once VX4C matures)
				    TR_DEBUG2 (PAT_SIM, BIT_21, 0, "WARNING : segment_id updated from %d to 0 for ContextId = %d", segment_id, context);
				    segment_id = 0;
				}
				SEGEN_value |= (1 << segment_id);
			    }
			}
		    }
		}
	    }
	}
	if ((SEGEN_value != 0) && (SEGEN_value != cxt -> GetCachedPhysicalSegmentData ())) { // only program the tester if SEGEN_value changed.
	    cxt -> SetCachedPhysicalSegmentData (SEGEN_value);
	    CachedSectionPhysicalSegmentData = SEGEN_value;
	    tr_write (SEGEN, 0, EVr_SEGEN_WRITE_BIT | SEGEN_value);
	    TR_DEBUG1 (PAT_SIM, BIT_21, 0, "Wrote: SEGEN value: 0x%x", SEGEN_value);
	}
    }
}

void wr_SEGCXT_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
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

void ev_SourceSyncMode (boolean ChannelA, int &new_PEDIFF_compare_value, int SPEDIFF_value, int previous_PEDIFF_value)
{
    int mask = SPEDIFF_value & 0x7000C0;
    int new_val = 0x0;
    switch (mask) {
        case 0x400000:
        case 0x400080:
	    // reset SS mode & reset ReClk mode
	    new_val |= EVr_PEDIFF_COMPARE_SS_WP_MASK | EVr_PEDIFF_COMPARE_RECLK_WP_MASK;
	    if (ChannelA == TRUE)
		new_val |= previous_PEDIFF_value & EVr_PEDIFF_COMPARE_RECLK_B_DATA_MASK;
	    else
		new_val |= previous_PEDIFF_value & EVr_PEDIFF_COMPARE_RECLK_A_DATA_MASK;
	    break;
        case 0x4000C0:
	    // reset SS mode & set ReClk mode
	    new_val |= EVr_PEDIFF_COMPARE_SS_WP_MASK | EVr_PEDIFF_COMPARE_RECLK_WP_MASK;
	    if (ChannelA == TRUE)
		new_val |= (previous_PEDIFF_value & EVr_PEDIFF_COMPARE_RECLK_B_DATA_MASK) | EVr_PEDIFF_COMPARE_RECLK_A_DATA_MASK;
	    else
		new_val |= (previous_PEDIFF_value & EVr_PEDIFF_COMPARE_RECLK_A_DATA_MASK) | EVr_PEDIFF_COMPARE_RECLK_B_DATA_MASK;
	    break;
        case 0x500000:
        case 0x500080:
        case 0x500040:
        case 0x5000C0:
	    // set SDR SS mode & force the reclock bits
	    new_val |= EVr_PEDIFF_COMPARE_SS_WP_MASK | EVr_PEDIFF_COMPARE_RECLK_WP_MASK;
	    if (ChannelA == TRUE)
		new_val |= (previous_PEDIFF_value & EVr_PEDIFF_COMPARE_RECLK_B_DATA_MASK) | 
		            EVr_PEDIFF_COMPARE_SS_SDR | EVr_PEDIFF_COMPARE_RECLK_A_DATA_MASK;
	    else
		new_val |= (previous_PEDIFF_value & EVr_PEDIFF_COMPARE_RECLK_A_DATA_MASK) | 
		            EVr_PEDIFF_COMPARE_SS_SDR | EVr_PEDIFF_COMPARE_RECLK_B_DATA_MASK;
	    break;
        case 0x600000:
        case 0x600080:
        case 0x600040:
        case 0x6000C0:
	    // set DDR SS mode & force the reclock bits
	    new_val |= (EVr_PEDIFF_COMPARE_SS_WP_MASK | EVr_PEDIFF_COMPARE_RECLK_WP_MASK |
		        EVr_PEDIFF_COMPARE_SS_DDR     | EVr_PEDIFF_COMPARE_RECLK_AB_DATA_MASK);
	    break;
        default:
	    break;
    }
    if (new_val != 0) {
	new_PEDIFF_compare_value |= new_val;
    }
}

#define EVr_SPEDIFF_COMPARE_ZRTD_AND_MUX_DATA_MASK (EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK | EVr_SPEDIFF_COMPARE_MUX_DATA_MASK)

int32 GetNewPEDIFFValue (int32 instance, int32 value)
{
    int32 new_PEDIFF_compare_value = 0, new_PEDIFF_drive_value = 0;
    int32 previous_PEDIFF_value = ev_conf.GetCachedPEDIFF (instance);
    int32 previous_cmp_value = (previous_PEDIFF_value & EVr_PEDIFF_COMPARE_MODE_DATA_MASK);
    int32 previous_drv_Inv_A_value = (previous_PEDIFF_value & EVr_PEDIFF_DRIVE_INV_A_DATA_MASK);
    int32 previous_drv_Inv_B_value = (previous_PEDIFF_value & EVr_PEDIFF_DRIVE_INV_B_DATA_MASK);
    boolean previous_has_Diff = (previous_cmp_value == EVr_PEDIFF_COMPARE_DIFF) ? TRUE : FALSE;
    boolean previous_A_has_ZRTD = ((previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_A) || (previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_AB) || (previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_MUX_A) || (previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_SWAP_AB)) ? TRUE : FALSE;
    boolean previous_B_has_ZRTD = ((previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_B) || (previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_AB) || (previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_MUX_B) || (previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_SWAP_AB)) ? TRUE : FALSE;
    boolean previous_AB_has_ZRTD = (previous_A_has_ZRTD && previous_B_has_ZRTD) ? TRUE : FALSE;
    boolean previous_has_ZRTD = (previous_A_has_ZRTD || previous_B_has_ZRTD) ? TRUE : FALSE;
    boolean previous_A_has_Mux = ((previous_cmp_value == EVr_PEDIFF_COMPARE_MUX_A) || (previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_MUX_A)) ? TRUE : FALSE;
    boolean previous_B_has_Mux = ((previous_cmp_value == EVr_PEDIFF_COMPARE_MUX_B) || (previous_cmp_value == EVr_PEDIFF_COMPARE_ZRTD_MUX_B)) ? TRUE : FALSE;
    boolean previous_has_Mux = (previous_A_has_Mux || previous_B_has_Mux) ? TRUE : FALSE;
    boolean ChannelA = (instance & 0x1) ? FALSE : TRUE;
    boolean ChannelB = (ChannelA == FALSE) ? TRUE : FALSE;

    // Compute new PEDIFF compare value
    switch (value & EVr_SPEDIFF_COMPARE_ALL_WP_MASK) {
    case 0x000:	//      +     +     
	break;

    case 0x002:	//      +     + Diff
	if (value & EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK) {	// set Diff mode
	    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_DIFF | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	}
	else {	// reset Diff mode
	    if (previous_has_Diff) {
		int32 previous_SPEDIFF_value = ev_conf.GetCachedSPEDIFF (instance);
		int32 previous_neibour_SPEDIFF_value = ev_conf.GetCachedSPEDIFF (instance + (ChannelA ? +1 : -1));
		boolean previous_SPEDIFF_has_ZRTD = ((previous_SPEDIFF_value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) || (previous_neibour_SPEDIFF_value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK)) ? TRUE : FALSE;
		boolean previous_SPEDIFF_has_MUX  = ((previous_SPEDIFF_value & EVr_SPEDIFF_COMPARE_MUX_DATA_MASK ) || (previous_neibour_SPEDIFF_value & EVr_SPEDIFF_COMPARE_MUX_DATA_MASK )) ? TRUE : FALSE;
		if ((previous_SPEDIFF_has_ZRTD) && (previous_SPEDIFF_has_MUX)) {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set ZRTD_MUX_A
		    // new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else if (previous_SPEDIFF_has_MUX) {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set MUX_A
		    // new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else if (previous_SPEDIFF_has_ZRTD) {
		    boolean previous_SPEIDFF_A_has_ZRTD = (ChannelA ? ((previous_SPEDIFF_value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) ? TRUE : FALSE) : ((previous_neibour_SPEDIFF_value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) ? TRUE : FALSE));
		    boolean previous_SPEDIFF_B_has_ZRTD = (ChannelB ? ((previous_SPEDIFF_value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) ? TRUE : FALSE) : ((previous_neibour_SPEDIFF_value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) ? TRUE : FALSE));
		    if (previous_SPEIDFF_A_has_ZRTD && previous_SPEDIFF_B_has_ZRTD) {	// both A or B had ZRTD
			// Program both A/B to ZRTD
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_AB | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		    else if (previous_SPEIDFF_A_has_ZRTD) {	// only A had ZRTD
			// Program A to ZRTD
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		    else { /* (previous_SPEDIFF_B_has_ZRTD) */	// only B had ZRTD
			// Program B to ZRTD
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_B | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		}
		else {	// Previous SPEDIFF did not have MUX nor it had ZRTD, hence set compare mode to NORMAL
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_NORMAL | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	}
	break;

    case 0x008:	//      + Mux +     
	if (value & EVr_SPEDIFF_COMPARE_MUX_DATA_MASK) {	// set Mux mode
	    if (previous_has_Diff == FALSE) {	// Compare Diff can not be overwritten
		// Add Mux to existing PEDIFF setting
		if (previous_has_ZRTD) {	// either A or B or both
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set ZRTD_MUX_A
		    // new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set MUX_A
		    // new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	}
	else {	// reset Mux mode
	    // Remove Mux from existing PEDIFF setting
	    if (previous_has_Mux) {
		if (previous_AB_has_ZRTD) {	// both A or B had ZRTD
		    // Program both A/B to ZRTD
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_AB | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else if (previous_A_has_ZRTD) {	// only A had ZRTD
		    // Program A to ZRTD
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else if (previous_B_has_ZRTD) {	// only B had ZRTD
		    // Program B to ZRTD
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_B | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else {
		    // Program to Normal mode
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_NORMAL | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	}
	break;

    case 0x00A:	//      + Mux + Diff
	if (value & EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK) {	// set Diff mode
	    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_DIFF | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	}
	else {	// reset Diff mode
	    if (value & EVr_SPEDIFF_COMPARE_MUX_DATA_MASK) {	// set Mux mode, reset Diff mode
		// Add Mux to existing PEDIFF setting
		if (previous_has_ZRTD) {	// either A or B or both
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set ZRTD_MUX_A
		    // new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set MUX_A
		    // new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	    else {	// reset Mux mode, reset Diff mode
		// Remove Mux from existing PEDIFF setting
		if (previous_has_Mux) {
		    if (previous_AB_has_ZRTD) {	// both A or B had ZRTD
			// Program both A/B to ZRTD
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_AB | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		    else if (previous_A_has_ZRTD) {	// only A had ZRTD
			// Program A to ZRTD
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		    else if (previous_B_has_ZRTD) {	// only B had ZRTD
			// Program B to ZRTD
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_B | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		    else {
			// Program to Normal mode
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_NORMAL | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		}
	    }
	}
	break;

    case 0x020:	// ZRTD +     +     
	if (value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) {	// set ZRTD mode
	    if (previous_has_Diff == FALSE) {	// Compare Diff can not be overwritten
		// Add ZRTD to existing PEDIFF setting
		if (previous_has_Mux) {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set ZRTD_MUX_A
		    // new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else {
		    if (((ChannelA) && (previous_B_has_ZRTD)) || ((ChannelB) && (previous_A_has_ZRTD)))
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_AB | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    else
			new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_A : EVr_PEDIFF_COMPARE_ZRTD_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	}
	else {	// reset ZRTD mode
	    // Remove ZRTD from existing PEDIFF setting
	    if (previous_has_ZRTD) {	// either A or B or both
		if (previous_has_Mux) {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set MUX_A
		    // new_PEDIFF_compare_value = ((previous_A_has_Mux ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((previous_A_has_Mux ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else {
		    if ((ChannelA) && (previous_B_has_ZRTD))
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_B | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    else if ((ChannelB) && (previous_A_has_ZRTD))
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    else
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_NORMAL | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	}
	break;

    case 0x022:	// ZRTD +     + Diff
	if (value & EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK) {	// set Diff mode
	    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_DIFF | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	}
	else {	// reset Diff mode
	    if (value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) {	// set ZRTD mode, reset Diff mode
		// Add ZRTD to existing PEDIFF setting
		if (previous_has_Mux) {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set ZRTD_MUX_A
		    // new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else {
		    if (((ChannelA) && (previous_B_has_ZRTD)) || ((ChannelB) && (previous_A_has_ZRTD)))
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_AB | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    else
			new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_A : EVr_PEDIFF_COMPARE_ZRTD_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	    else {	// reset ZRTD mode, reset Diff mode
		// Remove ZRTD from existing PEDIFF setting
		if (previous_has_ZRTD) {	// either A or B or both
		    if (previous_has_Mux) {
			// At present only Mux A is supported, hence irrespective of if Channel A or B, set MUX_A
			// new_PEDIFF_compare_value = ((previous_A_has_Mux ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
			new_PEDIFF_compare_value = ((previous_A_has_Mux ? EVr_PEDIFF_COMPARE_MUX_A : EVr_PEDIFF_COMPARE_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		    else {
			if ((ChannelA) && (previous_B_has_ZRTD))
			    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_B | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
			else if ((ChannelB) && (previous_A_has_ZRTD))
			    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
			else
			    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_NORMAL | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		}
	    }
	}
	break;

    case 0x028:	// ZRTD + Mux +     
	if ((value & EVr_SPEDIFF_COMPARE_ZRTD_AND_MUX_DATA_MASK) == EVr_SPEDIFF_COMPARE_ZRTD_AND_MUX_DATA_MASK) {	// set ZRTD mode, set Mux mode
	    if (previous_has_Diff == FALSE) {	// Compare Diff can not be overwritten
		// Add ZRTD + Mux to existing PEDIFF setting
		// At present only Mux A is supported, hence irrespective of if Channel A or B, set ZRTD_MUX_A
		// new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	    }
	}
	else if (value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) {	// set ZRTD mode, reset Mux mode
	    if (previous_has_Diff == FALSE) {	// Compare Diff can not be overwritten
		if (((ChannelA) && (previous_B_has_ZRTD)) || ((ChannelB) && (previous_A_has_ZRTD)))
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_AB | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		else
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_A : EVr_PEDIFF_COMPARE_ZRTD_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	    }
	}
	else if (value & EVr_SPEDIFF_COMPARE_MUX_DATA_MASK) {	// reset ZRTD mode, set Mux mode
	    if (previous_has_Diff == FALSE) {	// Compare Diff can not be overwritten
		if (ChannelA) {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set MUX_A
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_MUX_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else {
		    // At present only Mux A is supported, hence if previous A had ZRTD, set ZRTD_MUX_A else set MUX_A
		    new_PEDIFF_compare_value = ((previous_A_has_ZRTD ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	}
	else {	// reset ZRTD mode, reset Mux mode
	    if ((ChannelA) && (previous_B_has_ZRTD))
		new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_B | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	    else if ((ChannelB) && (previous_A_has_ZRTD))
		new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	    else {
		if ((previous_has_ZRTD) || (previous_has_Mux)) {
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_NORMAL | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	}
	break;

    case 0x02A:	// ZRTD + Mux + Diff
	if (value & EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK) {
	    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_DIFF | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	}
	else {	// reset Diff mode
	    if ((value & EVr_SPEDIFF_COMPARE_ZRTD_AND_MUX_DATA_MASK) == EVr_SPEDIFF_COMPARE_ZRTD_AND_MUX_DATA_MASK) {	// set ZRTD mode, set Mux mode
		// Add ZRTD + Mux to existing PEDIFF setting
		// At present only Mux A is supported, hence irrespective of if Channel A or B, set ZRTD_MUX_A
		// new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_ZRTD_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	    }
	    else if (value & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK) {	// set ZRTD mode, reset Mux mode
		if (((ChannelA) && (previous_B_has_ZRTD)) || ((ChannelB) && (previous_A_has_ZRTD)))
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_AB | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		else
		    new_PEDIFF_compare_value = ((ChannelA ? EVr_PEDIFF_COMPARE_ZRTD_A : EVr_PEDIFF_COMPARE_ZRTD_B) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
	    }
	    else if (value & EVr_SPEDIFF_COMPARE_MUX_DATA_MASK) {	// reset ZRTD mode, set Mux mode
		if (ChannelA) {
		    // At present only Mux A is supported, hence irrespective of if Channel A or B, set MUX_A
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_MUX_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
		else {
		    // At present only Mux A is supported, hence if previous A had ZRTD, set ZRTD_MUX_A else set MUX_A
		    new_PEDIFF_compare_value = ((previous_A_has_ZRTD ? EVr_PEDIFF_COMPARE_ZRTD_MUX_A : EVr_PEDIFF_COMPARE_MUX_A) | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		}
	    }
	    else {	// reset ZRTD mode, reset Mux mode
		if ((ChannelA) && (previous_B_has_ZRTD))
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_B | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		else if ((ChannelB) && (previous_A_has_ZRTD))
		    new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_ZRTD_A | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		else {
		    if ((previous_has_ZRTD) || (previous_has_Mux)) {
			new_PEDIFF_compare_value = (EVr_PEDIFF_COMPARE_NORMAL | EVr_PEDIFF_COMPARE_MODE_WP_MASK);
		    }
		}
	    }
	}
	break;

    default:
	break;
    }

    ev_SourceSyncMode (ChannelA, new_PEDIFF_compare_value, value, previous_PEDIFF_value);

    // Compute new PEDIFF drive value
    switch (value & EVr_SPEDIFF_DRIVE_ALL_WP_MASK) {
    case 0x000000:	//     +    
	break;

    case 0x002000:	//     + Mux
	if (value & EVr_SPEDIFF_DRIVE_MUX_DATA_MASK) {	// set Mux mode
	    // at present only "Drive mux using A as the data source" is supported
	    new_PEDIFF_drive_value = (EVr_PEDIFF_DRIVE_MUX_A | EVr_PEDIFF_DRIVE_MODE_WP_MASK);
	}
	else {	// reset Mux mode
	    new_PEDIFF_drive_value = (EVr_PEDIFF_DRIVE_NORMAL | EVr_PEDIFF_DRIVE_MODE_WP_MASK);
	}
	break;

    case 0x008000:	// Inv +    
	if (value & EVr_SPEDIFF_DRIVE_INV_DATA_MASK) {	// set Inv mode
	    // add setting for correct A/B Inv setting, after preserving other B/A Inv setting
	    // At present only Inv B is supported, hence irrespective of if Channel A or B, set INV_B
	    // new_PEDIFF_drive_value = ((ChannelA ? (previous_drv_Inv_B_value | EVr_PEDIFF_DRIVE_INV_A_DATA_MASK) : (previous_drv_Inv_A_value | EVr_PEDIFF_DRIVE_INV_B_DATA_MASK)) | EVr_PEDIFF_DRIVE_INV_WP_MASK);
	    new_PEDIFF_drive_value = ((ChannelA ? (previous_drv_Inv_B_value | EVr_PEDIFF_DRIVE_INV_B_DATA_MASK) : (previous_drv_Inv_A_value | EVr_PEDIFF_DRIVE_INV_B_DATA_MASK)) | EVr_PEDIFF_DRIVE_INV_WP_MASK);
	}
	else {	// reset Inv mode
	    // retain the other channels Inv mode setting
	    // At present only Inv B is supported, hence irrespective of if Channel A or B, reset INV
	    // new_PEDIFF_drive_value = ((ChannelA ? previous_drv_Inv_B_value : previous_drv_Inv_A_value) | EVr_PEDIFF_DRIVE_INV_WP_MASK);
	    new_PEDIFF_drive_value = EVr_PEDIFF_DRIVE_INV_WP_MASK;
	}
	break;

    case 0x00A000:	// Inv + Mux
	// Process Mux setting
	if (value & EVr_SPEDIFF_DRIVE_MUX_DATA_MASK) {	// set Mux mode
	    new_PEDIFF_drive_value = (EVr_PEDIFF_DRIVE_MUX_A | EVr_PEDIFF_DRIVE_MODE_WP_MASK);
	}
	else {	// reset Mux mode
	    new_PEDIFF_drive_value = (EVr_PEDIFF_DRIVE_NORMAL | EVr_PEDIFF_DRIVE_MODE_WP_MASK);
	}
	// Process Inv setting (by ORing its value with previously computed Mux setting)
	if (value & EVr_SPEDIFF_DRIVE_INV_DATA_MASK) {	// set Inv mode
	    // add setting for correct A/B Inv setting, after preserving other B/A Inv setting
	    // At present only Inv B is supported, hence irrespective of if Channel A or B, set INV_B
	    // new_PEDIFF_drive_value |= ((ChannelA ? (previous_drv_Inv_B_value | EVr_PEDIFF_DRIVE_INV_A_DATA_MASK) : (previous_drv_Inv_A_value | EVr_PEDIFF_DRIVE_INV_B_DATA_MASK)) | EVr_PEDIFF_DRIVE_INV_WP_MASK);
	    new_PEDIFF_drive_value |= (EVr_PEDIFF_DRIVE_INV_B_DATA_MASK | EVr_PEDIFF_DRIVE_INV_WP_MASK);
	}
	else {	// reset Inv mode
	    // retain the other channels Inv mode setting
	    // At present only Inv B is supported, hence irrespective of if Channel A or B, reset INV
	    // new_PEDIFF_drive_value |= ((ChannelA ? previous_drv_Inv_B_value : previous_drv_Inv_A_value) | EVr_PEDIFF_DRIVE_INV_WP_MASK);
	    new_PEDIFF_drive_value |= EVr_PEDIFF_DRIVE_INV_WP_MASK;
	}
	break;

    default:
	break;
    }

    // Low voltage drive logic
    if (value & EVr_SPEDIFF_DRIVE_LV_WP_MASK)
	new_PEDIFF_drive_value |= (value & EVr_SPEDIFF_DRIVE_LV_DATA_MASK) ? EVr_PEDIFF_DRIVE_SET_LV_MODE : EVr_PEDIFF_DRIVE_RESET_LV_MODE;

    // Drive ReClock logic
    if ((value & EVr_SPEDIFF_DRIVE_SET_RECLK) == EVr_SPEDIFF_DRIVE_SET_RECLK)
        new_PEDIFF_drive_value = (new_PEDIFF_drive_value & 0xfffffff0) | EVr_PEDIFF_DRIVE_MUX_RECLK_A;

    // Update the SPEDIFF cache for later use (when Compare Diff is reset)
    ev_conf.SetCachedSPEDIFF (instance, value);

    return (new_PEDIFF_compare_value | new_PEDIFF_drive_value);
}

int32 rd_SPEDIFF (reg_names /* reg */, int32 instance)
{
    int32 new_SPEDIFF_drive_value = 0, new_SPEDIFF_compare_value = 0;
    int32 current_PEDIFF_value = tr_read (PEDIFF, instance);
    boolean ChannelA = (instance & 0x1) ? FALSE : TRUE;
    boolean ChannelB = (ChannelA == FALSE) ? TRUE : FALSE;

    // Translate PEDIFF Compare Mode Control
    switch (current_PEDIFF_value & EVr_PEDIFF_COMPARE_MODE_DATA_MASK) {
    case EVr_PEDIFF_COMPARE_NORMAL:
	break;
    case EVr_PEDIFF_COMPARE_DIFF:
	new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK;
	break;
    case EVr_PEDIFF_COMPARE_ZRTD_A:
	if (ChannelA) {
	    new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK;
	}
	break;
    case EVr_PEDIFF_COMPARE_ZRTD_B:
	if (ChannelB) {
	    new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK;
	}
	break;
    case EVr_PEDIFF_COMPARE_ZRTD_AB:
	new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK;
	break;
    case EVr_PEDIFF_COMPARE_MUX_A:
	if (ChannelA) {
	    new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_MUX_DATA_MASK;
	}
	break;
    case EVr_PEDIFF_COMPARE_MUX_B:
	if (ChannelB) {
	    new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_MUX_DATA_MASK;
	}
	break;
    case EVr_PEDIFF_COMPARE_SWAP_AB:
	new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_SWAP_DATA_MASK;
	break;
    case EVr_PEDIFF_COMPARE_ZRTD_MUX_A:
	if (ChannelA) {
	    new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_ZRTD_AND_MUX_DATA_MASK;
	}
	break;
    case EVr_PEDIFF_COMPARE_ZRTD_MUX_B:
	if (ChannelB) {
	    new_SPEDIFF_compare_value = EVr_SPEDIFF_COMPARE_ZRTD_AND_MUX_DATA_MASK;
	}
	break;
    case EVr_PEDIFF_COMPARE_ZRTD_SWAP_AB:
	new_SPEDIFF_compare_value = (EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK | EVr_SPEDIFF_COMPARE_SWAP_DATA_MASK);
	break;
    default:
	break;
    }
    // Translate PEDIFF Reclock channel A/B comparator (by ORing with previous compare information)
    if ((ChannelA) && (current_PEDIFF_value & EVr_PEDIFF_COMPARE_RECLK_A_DATA_MASK)) {
	new_SPEDIFF_compare_value |= EVr_SPEDIFF_COMPARE_RECLK_DATA_MASK;
    }
    else if ((ChannelB) && (current_PEDIFF_value & EVr_PEDIFF_COMPARE_RECLK_B_DATA_MASK)) {
	new_SPEDIFF_compare_value |= EVr_SPEDIFF_COMPARE_RECLK_DATA_MASK;
    }

    if (current_PEDIFF_value & EVr_PEDIFF_COMPARE_SS_SDR)
	if ((current_PEDIFF_value & EVr_PEDIFF_COMPARE_SS_DDR) == EVr_PEDIFF_COMPARE_SS_DDR)
	    new_SPEDIFF_compare_value |= EVr_SPEDIFF_COMPARE_SS_DDR;
	else
	    new_SPEDIFF_compare_value |= EVr_SPEDIFF_COMPARE_SS_SDR;

    // If differential setting is there, check the compare Mux setting in cache and if set, return it as well
    if (new_SPEDIFF_compare_value & EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK) {
	int32 cached_spediff_value = ev_conf.GetCachedSPEDIFF (instance);
	new_SPEDIFF_compare_value |= (cached_spediff_value & EVr_SPEDIFF_COMPARE_MUX_DATA_MASK);
    }

    // Translate PEDIFF Drive Mode Control
    switch (current_PEDIFF_value & EVr_PEDIFF_DRIVE_MODE_DATA_MASK) {
    case EVr_PEDIFF_DRIVE_NORMAL:
	break;
    case EVr_PEDIFF_DRIVE_MUX_A:
	if (ChannelA) {
	    new_SPEDIFF_drive_value = EVr_SPEDIFF_DRIVE_MUX_DATA_MASK;
	}
	break;
    case EVr_PEDIFF_DRIVE_MUX_B:
	if (ChannelB) {
	    new_SPEDIFF_drive_value = EVr_SPEDIFF_DRIVE_MUX_DATA_MASK;
	}
	break;
    case EVr_PEDIFF_DRIVE_MUX_RECLK_A:
	if (ChannelA) {
	    new_SPEDIFF_drive_value = (EVr_SPEDIFF_DRIVE_MUX_DATA_MASK | EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK);
	}
	break;
    case EVr_PEDIFF_DRIVE_MUX_RECLK_B:
	if (ChannelB) {
	    new_SPEDIFF_drive_value = (EVr_SPEDIFF_DRIVE_MUX_DATA_MASK | EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK);
	}
	break;
    case EVr_PEDIFF_DRIVE_MUX_RECLK_AB:
	new_SPEDIFF_drive_value = (EVr_SPEDIFF_DRIVE_MUX_DATA_MASK | EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK);
	break;
    case EVr_PEDIFF_DRIVE_MUX_LV_A:
	if (ChannelA) {
	    new_SPEDIFF_drive_value = (EVr_SPEDIFF_DRIVE_MUX_DATA_MASK | EVr_SPEDIFF_DRIVE_LV_DATA_MASK);
	}
	break;
    case EVr_PEDIFF_DRIVE_MUX_LV_B:
	if (ChannelB) {
	    new_SPEDIFF_drive_value = (EVr_SPEDIFF_DRIVE_MUX_DATA_MASK | EVr_SPEDIFF_DRIVE_LV_DATA_MASK);
	}
	break;
    case EVr_PEDIFF_DRIVE_MUX_LV_RECLK_A:
	if (ChannelA) {
	    new_SPEDIFF_drive_value = (EVr_SPEDIFF_DRIVE_MUX_DATA_MASK | EVr_SPEDIFF_DRIVE_LV_DATA_MASK | EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK);
	}
	break;
    case EVr_PEDIFF_DRIVE_MUX_LV_RECLK_B:
	if (ChannelB) {
	    new_SPEDIFF_drive_value = (EVr_SPEDIFF_DRIVE_MUX_DATA_MASK | EVr_SPEDIFF_DRIVE_LV_DATA_MASK | EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK);
	}
	break;
    case EVr_PEDIFF_DRIVE_MUX_LV_RECLK_AB:
	new_SPEDIFF_drive_value = (EVr_SPEDIFF_DRIVE_MUX_DATA_MASK | EVr_SPEDIFF_DRIVE_LV_DATA_MASK | EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK);
	break;
    default:
	break;
    }
    // Translate PEDIFF Inverts the data for channel A/B (by ORing with previous drive information)
    if ((ChannelA) && (current_PEDIFF_value & EVr_PEDIFF_DRIVE_INV_A_DATA_MASK)) {
	new_SPEDIFF_drive_value |= EVr_SPEDIFF_DRIVE_INV_DATA_MASK;
    }
    else if ((ChannelB) && (current_PEDIFF_value & EVr_PEDIFF_DRIVE_INV_B_DATA_MASK)) {
	new_SPEDIFF_drive_value |= EVr_SPEDIFF_DRIVE_INV_DATA_MASK;
    }

    return (new_SPEDIFF_compare_value | new_SPEDIFF_drive_value);
}

void wr_SPEDIFF (reg_names /* reg */, int32 instance, int32 value)
{
    int32 new_PEDIFF_value = GetNewPEDIFFValue (instance, value);
    if (new_PEDIFF_value != 0) {
	// evReg.Write (PEDIFF, instance, new_PEDIFF_value); // Need to get exception.
	tr_write (PEDIFF, instance, new_PEDIFF_value);
	ev_conf.SetCachedPEDIFF (instance, new_PEDIFF_value);
    }
}

void wr_SPEDIFF_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
}

void wr_SPEDIFF_AP (reg_names /* reg */, int32 /* instance */, int32 value)
{
    unsigned32 cball_cache = evReg.Read (CBALL, 0);
    // evReg.Write (CBALL, 0, 0x2);  // Turn OFF All Pin 
    tr_write (CBALL, 0, 0x2);

    for (int tch = 0; tch < MAX_TESTER_PINS; tch++) {
	int32 new_PEDIFF_value = GetNewPEDIFFValue (tch, value);
	if (new_PEDIFF_value != 0) {
	    // evReg.Write (PEDIFF, tch, new_PEDIFF_value);
	    tr_write (PEDIFF, tch, new_PEDIFF_value);
	    ev_conf.SetCachedPEDIFF (tch, new_PEDIFF_value);
	}
    }

    // evReg.Write (CBALL, 0, cball_cache | 0x2);  // Restore ALL Pin to how it was.
    tr_write (CBALL, 0, cball_cache | 0x2);
}


void config_SPEDIFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_SPEDIFF;
    wset[EVr_AllPinWriteReg] = wr_SPEDIFF_AP;
    wset[EVr_StoredStateReg] = wr_SPEDIFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SPEDIFF_SS;
    evReg.Configure (reg, rd_SPEDIFF, wset);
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

static tr_float_t evGetSDRDataCal(int32 tch, boolean IsExternal)
{
    if (IsExternal) {
    	tr_float_t edata = cxt -> CurrentFocusCal -> GetSS_ExtClk_SDR(tch);
    	if (edata == TR_NO_FLOAT)
	    edata = ev_scal.GetTiming() -> GetSS_ExtClk_SDR(tch);
	return edata;
    }
    tr_float_t idata = cxt -> CurrentFocusCal -> GetSS_IntClk_SDR(tch);
    if (idata == TR_NO_FLOAT)
    	idata = ev_scal.GetTiming() -> GetSS_IntClk_SDR(tch);
    return idata;
}

static tr_float_t evGetDDRLDataCal(int32 tch, boolean IsExternal)
{
    if (IsExternal) {
    	tr_float_t edata = cxt -> CurrentFocusCal -> GetSS_ExtClk_DDRL(tch);
    	if (edata == TR_NO_FLOAT)
	    edata = ev_scal.GetTiming() -> GetSS_ExtClk_DDRL(tch);
	return edata;
    }
    tr_float_t idata = cxt -> CurrentFocusCal -> GetSS_IntClk_DDRL(tch);
    if (idata == TR_NO_FLOAT)
    	idata = ev_scal.GetTiming() -> GetSS_IntClk_DDRL(tch);
    return idata;
}

static tr_float_t evGetDDRHDataCal(int32 tch, boolean IsExternal)
{
    if (IsExternal) {
    	tr_float_t edata = cxt -> CurrentFocusCal -> GetSS_ExtClk_DDRH(tch);
    	if (edata == TR_NO_FLOAT)
	    edata = ev_scal.GetTiming() -> GetSS_ExtClk_DDRH(tch);
	return edata;
    }
    tr_float_t idata = cxt -> CurrentFocusCal -> GetSS_IntClk_DDRH(tch);
    if (idata == TR_NO_FLOAT)
    	idata = ev_scal.GetTiming() -> GetSS_IntClk_DDRH(tch);
    return idata;
}

static tr_float_t evGetSSDataCal(int32 tch, boolean IsSDR, boolean IsExternal, int32 petmuch)
{
    int32 ch_off = (tch & 1) ? (((petmuch & ev_PETMUCH_Mask[1]) == ev_PETMUCH_Mask[1]) ? 0 : -1) : 
				(((petmuch & ev_PETMUCH_Mask[0]) == ev_PETMUCH_Mask[0]) ? 1 : 0);
    int32 real_tch = tch + ch_off;
    if (IsSDR)
	return evGetSDRDataCal (real_tch, IsExternal);
    if (tch & 1)
	return evGetDDRLDataCal (real_tch, IsExternal);
    return evGetDDRHDataCal (real_tch, IsExternal);
}

/* We update the RTD value with the user offset for the clock delay and the
   data vernier value for the pin. */

static void evUpdateRtdValues(int32 tch, int32 value, boolean IsExternal = FALSE)
{
    int32 pediff = ev_conf.GetCachedPEDIFF(tch);
    if (pediff & 0x2000) {
    	tr_float_t fclock = value * EVc_SSVER_LSB;
	int32 petmuch = evReg.Read(PETMUCH, tch);
	for (int ii = 0; ii < 2; ii++) {
	    if (petmuch & ev_PETMUCH_Mask[ii]) {		/* only if it's enabled to source sync */
    	    	int32 rtd_val = ev_conf.GetRtdValue(0, tch+ii);
    	    	tr_float_t frtd = (rtd_val / ev_conf.GetMarkerMulti()) - ev_conf.GetSSRtdAddition(tch+ii);

	    	tr_float_t fdata = evGetSSDataCal(tch+ii, (pediff & 0x10000) ? FALSE : TRUE, IsExternal, petmuch);
	    	if (fdata == TR_NO_FLOAT)
	    	    fdata = 0.0;

	    	ev_conf.SetSSRtdAddition(tch+ii, fclock + fdata);
    	    	tr_float_t fnew_rtd = fclock + frtd + fdata;
    	    	int32 new_rtd_value = (int32)(fnew_rtd * ev_conf.GetMarkerMulti());
    	    	evWriteRtdValue(tch+ii, new_rtd_value);
	    }
	}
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
	for (int ii = 0; ii < (PINS_PER_PE/2); ii++) {
	    if (vbits & (1 << ii)) {
		int32 tch = (bd * PINS_PER_PE) + (ii * 2);
    		int32 coarse = tr_read(PESSCCA, tch);
    		int32 fine = tr_read(PESSCFA, tch);
    		const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_ClkCoarse(tch);
    		const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_ClkFine(tch);
		int32 value = evReadSSCal(coarse, fine, cbits, fbits) - offset;
		if (value < 0)
		    value = 0;
		return value;
	    }
	}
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
    	    	tr_write(PESSCCA, tch, coarse);
    	     	tr_write(PESSCFA, tch, fine);
		evUpdateRtdValues(tch, value, IsExternal);
	    }
	}
    }
}

void wr_SSCVER_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
#if 0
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
    	    	tr_write_SS(PESSCCA, tch, coarse);
    	     	tr_write_SS(PESSCFA, tch, fine);
		evUpdateRtdValues(tch, value, IsExternal);
	    }
	}
    }
#endif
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

/* ***************************************************************************** */

int32 rd_RCVER (reg_names, int32 /*instance*/)
{
    return 0;
}

void wr_RCVER(reg_names, int32 instance, int32 value)
{
    instance;
    value;
}

void wr_RCVER_SS (reg_names reg, int32 instance, int32 value)
{
    reg;
    instance;
    value;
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

int32 rd_SSCLKPER (reg_names, int32 instance)
{
    instance;
    return 0;
}

void wr_SSCLKPER(reg_names, int32 instance, int32 value)
{
    instance;
    value;
}

void wr_SSCLKPER_SS (reg_names, int32 instance, int32 value)
{
    instance;
    value;
}

void config_SSCLKPER (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_SSCLKPER;
    wset[EVr_AllPinWriteReg] = wr_SSCLKPER;
    wset[EVr_StoredStateReg] = wr_SSCLKPER_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SSCLKPER_SS;
    evReg.Configure (reg, rd_SSCLKPER, wset);
}

/* ***************************************************************************** */

int32 rd_SSHVER (reg_names, int32 instance)
{
    int32 coarse = tr_read(PESSHCA, instance);
    int32 fine = tr_read(PESSHFA, instance);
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
    tr_write(PESSHCA, instance, coarse);
    tr_write(PESSHFA, instance, fine);
}

void wr_SSHVER_SS (reg_names, int32 instance, int32 value)
{
    const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_CHCoarse(instance);
    const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_CHFine(instance);
    int32 coarse, fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
    tr_write_SS(PESSHCA, instance, coarse);
    tr_write_SS(PESSHFA, instance, fine);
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
    int32 coarse = tr_read(PESSLCA, instance);
    int32 fine = tr_read(PESSLFA, instance);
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
    tr_write(PESSLCA, instance, coarse);
    tr_write(PESSLFA, instance, fine);
}

void wr_SSLVER_SS (reg_names, int32 instance, int32 value)
{
    const tr_float_t *cbits = ev_scal.GetTiming()->GetSS_CLCoarse(instance);
    const tr_float_t *fbits = ev_scal.GetTiming()->GetSS_CLFine(instance);
    int32 coarse, fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
    tr_write_SS(PESSLCA, instance, coarse);
    tr_write_SS(PESSLFA, instance, fine);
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
    int32 coarse = tr_read((instance & 1) ? PESSLCA : PESSHCA, instance);
    int32 fine = tr_read((instance & 1) ? PESSLFA : PESSHFA, instance);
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
    tr_write((instance & 1) ? PESSLCA : PESSHCA, instance, coarse);
    tr_write((instance & 1) ? PESSLFA : PESSHFA, instance, fine);
}

void wr_SSVERSDR_SS (reg_names, int32 instance, int32 value)
{
    const tr_float_t *cbits = (instance & 1) ? ev_scal.GetTiming()->GetSS_CLCoarse(instance) : ev_scal.GetTiming()->GetSS_CHCoarse(instance);
    const tr_float_t *fbits = (instance & 1) ? ev_scal.GetTiming()->GetSS_CLFine(instance) : ev_scal.GetTiming()->GetSS_CHFine(instance);
    int32 coarse, fine;
    evComputeSSCal(value, cbits, fbits, coarse, fine);
    tr_write_SS((instance & 1) ? PESSLCA : PESSHCA, instance, coarse);
    tr_write_SS((instance & 1) ? PESSLFA : PESSHFA, instance, fine);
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
	    tr_write (PEBIBBCT, instance, bibb_val);                          /* set the true channel to SS mode */
	    tr_write (PEBIBBCT, instance^1, bibb_val | EVs_SS_CNTRL_INV);     /* set the adjacent channel to inverted SS mode */
	}
	else if (ddr_mode == EVs_PIN_IS_DDR4) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	    tr_write (PEBIBBCT, instance | 0x1, bibb_val);                    /* set the odd pin to SS mode */
	    tr_write (PEBIBBCT, instance^1, bibb_val | EVs_SS_CNTRL_INV);     /* set the even pin to inverted SS mode */
	}
	else {
	    tr_write (PEBIBBCT, instance, bibb_val);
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
	    tr_write (PEBIBBCT, instance, bibb_val); 	                      /* set the true channel to SS mode */
	    tr_write (PEBIBBCT, instance^1, bibb_val | EVs_SS_CNTRL_INV);     /* set the adjacent channel to inverted SS mode */
	}
	else if (ddr_mode == EVs_PIN_IS_DDR4) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	    tr_write (PEBIBBCT, instance | 0x1, bibb_val); 	              /* set the odd pin to SS mode */
	    tr_write (PEBIBBCT, instance^1, bibb_val | EVs_SS_CNTRL_INV);     /* set the even pin to inverted SS mode */
	}
	else {
	    tr_write (PEBIBBCT, instance, bibb_val);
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
	    tr_write_SS (PEBIBBCT, instance, bibb_val);                       /* set the true channel to SS mode */
	    tr_write_SS (PEBIBBCT, instance^1, bibb_val | EVs_SS_CNTRL_INV);  /* set the adjacent channel to inverted SS mode */
	}
	else if (ddr_mode == EVs_PIN_IS_DDR4) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	    tr_write_SS (PEBIBBCT, instance | 0x1, bibb_val);                 /* set the odd pin to SS mode */
	    tr_write_SS (PEBIBBCT, instance^1, bibb_val | EVs_SS_CNTRL_INV);  /* set the even pin to inverted SS mode */
	}
	else {
	    tr_write_SS (PEBIBBCT, instance, bibb_val);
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
	    tr_write_SS (PEBIBBCT, instance, bibb_val);                       /* set the true channel to SS mode */
	    tr_write_SS (PEBIBBCT, instance^1, bibb_val | EVs_SS_CNTRL_INV);  /* set the adjacent channel to inverted SS mode */
	}
	else if (ddr_mode == EVs_PIN_IS_DDR4) {
	    bibb_val |= (value & EVS_PIN_IS_DMM) ? (EVs_SS_CNTRL_DDR | EVs_SS_CNTRL_DMM) : EVs_SS_CNTRL_DDR;
	    tr_write_SS (PEBIBBCT, instance | 0x1, bibb_val);                 /* set the odd pin to SS mode */
	    tr_write_SS (PEBIBBCT, instance^1, bibb_val | EVs_SS_CNTRL_INV);  /* set the even pin to inverted SS mode */
	}
	else {
	    tr_write_SS (PEBIBBCT, instance, bibb_val);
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
	return_value = evReg.Read (PPRNG, instance) & EVe_PPMU_I_RANGE_MASK;
    }
    return (return_value);
}

void wr_DCRefIRange (reg_names /* reg */, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// Set the Highest Voltage range (11V)
	// evReg.Write (PPRNG, instance, EVr_VX4_PPMU_11V_RANGE);
	if (ev_conf.GetSysType () == EVX_VX5) {
	    evReg.Write (PPRNG, instance, value);
	    ev_conf.UpdateDCRefCache (SWIREFRNG, instance, value);
	}
	else {
	    // Set the Smallest Current range (640nA)
	    evReg.Write (PPRNG, instance, EVr_PPMU_640NA_RANGE);
	    ev_conf.UpdateDCRefCache (SWIREFRNG, instance, EVr_PPMU_640NA_RANGE);
	}
    }
}

void config_SWIREFRNG (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefIRange;
    wset[EVr_AllPinWriteReg]   = wr_DCRefIRange;
    wset[EVr_StoredStateReg]   = wr_DCRefIRange;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefIRange;
    evReg.Configure (reg, rd_DCRefIRange, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefVRange (reg_names /* reg */, int32 /* instance */)
{
    return 0;
}

void wr_DCRefVRange (reg_names /* reg */, int32 instance, int32 /* value */)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// No voltage range. Set the Highest Current range (50mA)
	evReg.Write (PPRNG, instance, EVr_PPMU_50MA_RANGE);
	ev_conf.UpdateDCRefCache (SWVREFRNG, instance, EVr_PPMU_50MA_RANGE);
    }
}

void config_SWVREFRNG (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefVRange;
    wset[EVr_AllPinWriteReg]   = wr_DCRefVRange;
    wset[EVr_StoredStateReg]   = wr_DCRefVRange;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefVRange;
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
	if (value < EVr_VX4_PPMU_CLAMP_LO) {
	    value = EVr_VX4_PPMU_CLAMP_LO;
	}
	else if (value > EVr_VX4_PPMU_CLAMP_HI) {
	    value = EVr_VX4_PPMU_CLAMP_HI;
	}
	evReg.Write (PEPPCL, instance, value);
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
	if (value < EVr_VX4_PPMU_CLAMP_LO) {
	    value = EVr_VX4_PPMU_CLAMP_LO;
	}
	else if (value > EVr_VX4_PPMU_CLAMP_HI) {
	    value = EVr_VX4_PPMU_CLAMP_HI;
	}
	evReg.Write (PEPPCH, instance, value);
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

void wr_DCRefIClampLow (reg_names /* reg */, int32 instance, int32 /* value */)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// No current clamps. Put the voltage clamp to lowest value
	evReg.Write (PEPPCL, instance, EVr_VX4_PPMU_CLAMP_LO);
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

void wr_DCRefIClampHigh (reg_names /* reg */, int32 instance, int32 /* value */)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// No current clamps. Put the voltage clamp to highest value
	evReg.Write (PEPPCH, instance, EVr_VX4_PPMU_CLAMP_HI);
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
	int32 pprng_value = evReg.Read (PPRNG, instance);
	return_value = (pprng_value & EVr_VX4_PPMU_VFORCE_BIT) ? 1 : 0;
    }
    return (return_value);
}

void wr_DCRefModeV (reg_names /* reg */, int32 instance, int32 /*value*/)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	// Force Voltage Mode
	// evReg.Write (PPRNG, instance, EVr_VX4_PPMU_IMEAS_MODE);	// Measure Current
	evReg.Write (PPRNG, instance, EVr_VX4_PPMU_VFORCE_MODE);	// Force Voltage
	ev_conf.UpdateDCRefCache (SWDCREFMDV, instance, EVr_VX4_PPMU_VFORCE_MODE);
    }
}

void config_SWDCREFMDV (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefModeV;
    wset[EVr_AllPinWriteReg]   = wr_DCRefModeV;
    wset[EVr_StoredStateReg]   = wr_DCRefModeV;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefModeV;
    evReg.Configure (reg, rd_DCRefModeV, wset);
}

/* ***************************************************************************** */

int32 rd_DCRefModeI (reg_names /* reg */, int32 instance)
{
    int32 return_value = 0;
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	int32 pprng_value = evReg.Read (PPRNG, instance);
	return_value = (pprng_value & EVr_VX4_PPMU_VFORCE_BIT) ? 0 : 1;
    }
    return (return_value);
}

void wr_DCRefModeI (reg_names /* reg */, int32 instance, int32 /*value*/)
{
    if ((instance >= 0) && (instance < MAX_TESTER_PINS)) {
	if (ev_conf.GetPPMUFIValidFlag()) {
	    // Force Current Mode
	    // evReg.Write (PPRNG, instance, EVr_VX4_PPMU_VMEAS_MODE);	// Measure Voltage
	    evReg.Write (PPRNG, instance, EVr_VX4_PPMU_IFORCE_MODE);	// Force Current
	    ev_conf.UpdateDCRefCache (SWDCREFMDI, instance, EVr_VX4_PPMU_IFORCE_MODE);
	}
    }
}

void config_SWDCREFMDI (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_DCRefModeI;
    wset[EVr_AllPinWriteReg]   = wr_DCRefModeI;
    wset[EVr_StoredStateReg]   = wr_DCRefModeI;
    wset[EVr_AllPinWriteSSReg] = wr_DCRefModeI;
    evReg.Configure (reg, rd_DCRefModeI, wset);
}

/* ***************************************************************************** */
#if defined (VX6)

int32 rd_FATG1_IES1H (reg_names /* reg */, int32 /*instance*/)
{
    int32 return_value = 0;
    return (return_value);
}

void wr_FATG1_IES1H (reg_names /* reg */, int32 /*instance*/, int32 /*value*/)
{

}

void config_FATG1_IES1H (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FATG1_IES1H;
    wset[EVr_AllPinWriteReg]   = wr_FATG1_IES1H;
    wset[EVr_StoredStateReg]   = wr_FATG1_IES1H;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_IES1H;
    evReg.Configure (reg, rd_FATG1_IES1H, wset);
}

/* ***************************************************************************** */

int32 rd_FATG1_IES1L (reg_names /* reg */, int32 /*instance*/)
{
    int32 return_value = 0;
    return (return_value);
}

void wr_FATG1_IES1L (reg_names /* reg */, int32 /*instance*/, int32 /*value*/)
{

}

void config_FATG1_IES1L (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FATG1_IES1L;
    wset[EVr_AllPinWriteReg]   = wr_FATG1_IES1L;
    wset[EVr_StoredStateReg]   = wr_FATG1_IES1L;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_IES1L;
    evReg.Configure (reg, rd_FATG1_IES1L, wset);
}

/* ***************************************************************************** */

int32 rd_FATG2_IES2H (reg_names /* reg */, int32 /*instance*/)
{
    int32 return_value = 0;
    return (return_value);
}

void wr_FATG2_IES2H (reg_names /* reg */, int32 /*instance*/, int32 /*value*/)
{

}

void config_FATG2_IES2H (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FATG2_IES2H;
    wset[EVr_AllPinWriteReg]   = wr_FATG2_IES2H;
    wset[EVr_StoredStateReg]   = wr_FATG2_IES2H;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_IES2H;
    evReg.Configure (reg, rd_FATG2_IES2H, wset);
}

/* ***************************************************************************** */

int32 rd_FATG2_IES2L (reg_names /* reg */, int32 /*instance*/)
{
    int32 return_value = 0;
    return (return_value);
}

void wr_FATG2_IES2L (reg_names /* reg */, int32 /*instance*/, int32 /*value*/)
{

}

void config_FATG2_IES2L (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FATG2_IES2L;
    wset[EVr_AllPinWriteReg]   = wr_FATG2_IES2L;
    wset[EVr_StoredStateReg]   = wr_FATG2_IES2L;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_IES2L;
    evReg.Configure (reg, rd_FATG2_IES2L, wset);
}

/* ***************************************************************************** */

int32 rd_FATG3_IES1H (reg_names /* reg */, int32 /*instance*/)
{
    int32 return_value = 0;
    return (return_value);
}

void wr_FATG3_IES1H (reg_names /* reg */, int32 /*instance*/, int32 /*value*/)
{

}

void config_FATG3_IES1H (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FATG3_IES1H;
    wset[EVr_AllPinWriteReg]   = wr_FATG3_IES1H;
    wset[EVr_StoredStateReg]   = wr_FATG3_IES1H;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_IES1H;
    evReg.Configure (reg, rd_FATG3_IES1H, wset);
}

/* ***************************************************************************** */

int32 rd_FATG3_IES1L (reg_names /* reg */, int32 /*instance*/)
{
    int32 return_value = 0;
    return (return_value);
}

void wr_FATG3_IES1L (reg_names /* reg */, int32 /*instance*/, int32 /*value*/)
{

}

void config_FATG3_IES1L (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FATG3_IES1L;
    wset[EVr_AllPinWriteReg]   = wr_FATG3_IES1L;
    wset[EVr_StoredStateReg]   = wr_FATG3_IES1L;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_IES1L;
    evReg.Configure (reg, rd_FATG3_IES1L, wset);
}

/* ***************************************************************************** */

int32 rd_FATG4_IES2H (reg_names /* reg */, int32 /*instance*/)
{
    int32 return_value = 0;
    return (return_value);
}

void wr_FATG4_IES2H (reg_names /* reg */, int32 /*instance*/, int32 /*value*/)
{

}

void config_FATG4_IES2H (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FATG4_IES2H;
    wset[EVr_AllPinWriteReg]   = wr_FATG4_IES2H;
    wset[EVr_StoredStateReg]   = wr_FATG4_IES2H;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_IES2H;
    evReg.Configure (reg, rd_FATG4_IES2H, wset);
}

/* ***************************************************************************** */

int32 rd_FATG4_IES2L (reg_names /* reg */, int32 /*instance*/)
{
    int32 return_value = 0;
    return (return_value);
}

void wr_FATG4_IES2L (reg_names /* reg */, int32 /*instance*/, int32 /*value*/)
{

}

void config_FATG4_IES2L (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg]        = wr_FATG4_IES2L;
    wset[EVr_AllPinWriteReg]   = wr_FATG4_IES2L;
    wset[EVr_StoredStateReg]   = wr_FATG4_IES2L;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_IES2L;
    evReg.Configure (reg, rd_FATG4_IES2L, wset);
}

/* ***************************************************************************** */


#endif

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

int32 rd_TSEGCXT (reg_names /* reg */, int32 /* instance */)
{
    return (cxt -> GetTestSegmentSetId ());
}

static int GhostSegId = 0xF;	// Use any Segment between 8 to 15 as ghost segment

void wr_TSEGCXT (reg_names /* reg */, int32 /* instance */, int32 value)
{
    int context = value & EVr_SEGCXT_ID_MASK;
    // Do the overhead of setting the BoardId, only if context has changed
    if ((cxt -> GetTestSegmentSetId () != context) || (last_SegmentContextId != cxt -> GetSegmentContextId ())) {
	cxt -> SetTestSegmentSetId (context);
	int SEGEN_value = 0;	// Defaults to 0
	if (value & EVr_SEGCXT_SID) {
	    PatternManagement::ContextChangeCleanup ();  /* do cleanup before context switching */
	    if (context == EVr_INVALID_TEST_SEGCXT_ID) {
		SEGEN_value = EVr_SEGEN_DATA_MASK;	// Need to enable all segments, which would enable all boards
	    }
	    else {
		ev_TestSectionInfo *tinfo = cxt -> GetTestDomainSet (context);
		if (tinfo != NULL) {
		    /* clear the physical assignment and virtual assignment maps */
		    cxt -> ResetVirtualAndPhysicalIdMap ();

		    // By default put all the boards to GhostSeg (i.e., Phantom Segment)
		    tr_write (SEGEN, 0, EVr_SEGEN_WRITE_BIT | EVr_SEGEN_DATA_MASK);	// Need all segments enabled for SEGID to be programmed
		    tr_write (CBALL, 0, 0x3);	// Turn on AllPinWrite
		    tr_write (SEGID, 0, 0x10 | GhostSegId);	// Put out all the boards not part of current segments
		    tr_write (CBALL, 0, 0x2);	// Turn off AllPinWrite

		    /* make the physical assignment and update the virtual <-> physical map */
		    int physical_segment_id = 0;
		    last_TestSegmentSetId = cxt -> GetTestSegmentSetId ();	// Update the cache, as we will be calling SetSegmentContextId () inside the loop
		    int num_sections = tinfo -> NumSectionIds ();
		    for (int sec = 0; sec < num_sections; sec++) {
			int domain_id = (*tinfo)[sec];
			ev_VSegmentInfo_struct *info = cxt -> GetSegmentContext (domain_id);
			if (info != NULL) {
			    cxt -> SetSegmentContextId (domain_id);	// Needed for GetPhysicalSegmentId () to work correctly when (VSegId == 0)
			    int num_vseg_ids = info -> NumVSegmentIds ();
			    for (int vindex = 0; vindex < num_vseg_ids; vindex++) {
				int VSegId = (*info)[vindex];
				if ((VSegId >= 0) && (cxt -> GetPhysicalSegmentId (VSegId) == -1)) {
				    cxt -> SetVirtualSegmentId  (physical_segment_id, VSegId);
				    cxt -> SetPhysicalSegmentId (VSegId, physical_segment_id);
				    // Now program the SEGEN and BoardIds
				    ev_SegmentConfig *config = cxt -> GetSegmentConfig (VSegId);
				    if (config != NULL) {
					// Update the SEGEN to be programmed
					SEGEN_value |= (1 << physical_segment_id);
					// Program the Boards of current VSegId
					boolean first_pin_of_segment = TRUE;
					for (int board = 0; board < (MAX_TESTER_PINS/MIN_PINS_PER_SEGMENT); board++) {
					    if (config -> Get (board)) {
						int tpin = board * 16;
						tr_write (SEGID, tpin, 0x10 | physical_segment_id);
						if (first_pin_of_segment == TRUE) {
						    cxt -> SetSegmentMasterPin (physical_segment_id, tpin);
						    first_pin_of_segment = FALSE;
						}
						TR_DEBUG3 (PAT_SIM, BIT_21, 0, "Wrote: SEGID pin: %d, value: 0x%x, SegmentMasterPin: %d",
							   tpin, 0x10 | physical_segment_id, cxt -> GetSegmentMasterPin (physical_segment_id));
					    }
					}
				    }
				    // Done with current physical_segment, program the next physical_segment
				    physical_segment_id++;
				    if (physical_segment_id >= 8) {
					TR_DEBUG3 (PAT_SIM, BIT_21, 0, "WARNING : segment_id updated from %d to 0 for Test ContextId = %d, SectionId = %d", physical_segment_id, context, domain_id);
					physical_segment_id = 0;
				    }
				}
			    }
			}
		    }
		    if (num_sections > 1) {
			cxt -> SetSegmentContextId (-1);	// Clear the SegmentContextId, as more than one Segment Context would be active
		    }
		}
	    }
	}
	if (value & EVr_SEGCXT_SEN) {
	    if (context == EVr_INVALID_TEST_SEGCXT_ID) {
		SEGEN_value = EVr_SEGEN_DATA_MASK;	// Need to enable all segments, which would enable all boards
	    }
	    else {
		ev_TestSectionInfo *tinfo = cxt -> GetTestDomainSet (context);
		int physical_segment_id = 0;
		if (tinfo != NULL) {
		    last_TestSegmentSetId = cxt -> GetTestSegmentSetId ();	// Update the cache, as we will be calling SetSegmentContextId () inside the loop
		    int num_sections = tinfo -> NumSectionIds ();
		    for (int sec = 0; sec < num_sections; sec++) {
			int domain_id = (*tinfo)[sec];
			ev_VSegmentInfo_struct *info = cxt -> GetSegmentContext (domain_id);
			if (info != NULL) {
			    cxt -> SetSegmentContextId (domain_id);	// Needed for GetPhysicalSegmentId () to work correctly when (VSegId == 0)
			    int num_vseg_ids = info -> NumVSegmentIds ();
			    for (int vindex = 0; vindex < num_vseg_ids; vindex++) {
				int VSegId = (*info)[vindex];
				if (VSegId >= 0) {
				    ev_SegmentConfig *config = cxt -> GetSegmentConfig (VSegId);
				    if (config != NULL) {
					// Update the SEGEN to be programmed
					int segment_id = cxt -> GetPhysicalSegmentId (VSegId);
					if ((segment_id >= 8) || (segment_id < 0)) {
					    // Temp code : To protect against invalid segment_id (to be removed once VX4C matures)
					    TR_DEBUG2 (PAT_SIM, BIT_21, 0, "WARNING : segment_id updated from %d to 0 for ContextId = %d", segment_id, context);
					    segment_id = 0;
					}
					SEGEN_value |= (1 << segment_id);
				    }
				}
			    }
			}
		    }
		    if (num_sections > 1) {
			cxt -> SetSegmentContextId (-1);	// Clear the SegmentContextId, as more than one Segment Context would be active
		    }
		}
	    }
	}
	last_SegmentContextId = cxt -> GetSegmentContextId ();	// Cache it after its been set above
	if ((SEGEN_value != 0) && (SEGEN_value != cxt -> GetCachedPhysicalSegmentData ())) { // only program the tester if SEGEN_value changed.
	    cxt -> SetCachedPhysicalSegmentData (SEGEN_value);
	    CachedTestPhysicalSegmentData = SEGEN_value;
	    tr_write (SEGEN, 0, EVr_SEGEN_WRITE_BIT | SEGEN_value);
	    TR_DEBUG1 (PAT_SIM, BIT_21, 0, "Wrote: SEGEN value: 0x%x", SEGEN_value);
	}
    }
}

void wr_TSEGCXT_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception (reg, instance, value);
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
    wset[EVr_AllPinWriteReg]   = wr_SWATTNCTL;    // Do not expect to be used in AllPin, if its used need to add special handling for it
    wset[EVr_StoredStateReg]   = wr_SWATTNCTL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SWATTNCTL_SS; // Do not expect to be used in AllPin under StoredState, if its used need to add special handling for it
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

int32 rd_SITEID (reg_names /* reg */, int32 /* instance */)
{
    return 0;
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

int32 rd_FAFFLG1 (reg_names /* reg */, int32 /* instance */)
{
    return 0;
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

int32 rd_FAFFLG2 (reg_names /* reg */, int32 /* instance */)
{
    return 0;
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

void
config_SWSYNCKEY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg]        = dummy_NoOperation;
    wset[EVr_AllPinWriteReg]   = dummy_NoOperation;
    wset[EVr_StoredStateReg]   = dummy_NoOperation;
    wset[EVr_AllPinWriteSSReg] = dummy_NoOperation;
    evReg.Configure (reg, dummy_ReadZeros, wset);
}

/* ***************************************************************************** */

