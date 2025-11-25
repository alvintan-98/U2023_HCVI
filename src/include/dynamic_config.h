#ifndef DYNAMIC_CONFIG_H
#define DYNAMIC_CONFIG_H

/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: dynamic_config.h

    Created:  Mark Deome,  Date 9-5-90

    Purpose: Definition of the TC dynamic confic structure.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
       3-25-93   vas   Added comment for Delta Series
       9-16-93   Neela Modified to build under C++
       6-01-95   ISOBE Added some global variables for Delta50 and DeltaET support
       6-11-99   vas   Deleted temporary DNT #ifdef's (SPR LTXun04682)

   ***************************************************************************** */
#include <stdio.h>
#include <tester_config.h>

 struct evD_config_struct {		/* dynamic config structure */
						/* DC parametric */
  int32 dps_type[MAX_DPS_ARRAYSIZE];				/* offset into reg_limits array for dps type */
  tr_float_t pmu_limit_lo[MAX_PMU];			/* pmu low voltage limit */
  tr_float_t pmu_limit_hi[MAX_PMU];			/* pmu high voltage_limit */
						/* levels */
  tr_float_t dvl_level[MAX_PINS];			/* DVL level to test less than DVH */
  tr_float_t dvh_level[MAX_PINS];			/* DVH level to test greater than DVL */
  int32 level_i_index;				/* IOL - IOH index due to configuration (not used for Delta Series) */
  int32 pmu_force_index[MAX_PMU];			/* pmu force mode index */

  double T1Retrigger;           /* T1 (T3, CT1) Retrigger Limit */
  double T2Retrigger;           /* T2 (T4, CT2) Retrigger Limit */
  double T2toT1Retrigger;       /* T2 -> T1 Retrigger Limit     */
  double T2toT1Nominal;         /* T2 -> T1 Nominal             */
  double MinPulseWidth;         /* T1 -> T2 Pulse Width Limit   */
  double MarkerLSB;             /* FARM Marker LSB              */
  double PeriodLSB;             /* TSEQ Period LSB              */
  tr_float_t LimTSPERIODLo;     /* for Parameter Check          */
  tr_float_t LimTSPERIODHi;     /* for Parameter Check          */


  tr_float_t LimPEDVH_Hi;       /* PEC Vih High Limit           */
  tr_float_t LimPEDVH_Lo;       /* PEC Vih Low Limit            */
  tr_float_t LimPEDVL_Hi;       /* PEC Vil High Limit           */
  tr_float_t LimPEDVL_Lo;       /* PEC Vil Low Limit            */
  tr_float_t LimComparatorHi;   /* PEC Vol/Voh High Limit       */
  tr_float_t LimComparatorLo;   /* PEC Vol/Voh Low Limit        */
  tr_float_t LimPEVREF_Hi;      /* PEC Vterm High Limit          */
  tr_float_t LimPEVREF_Lo;      /* PEC Vterm Low Limit           */

     // RegSend/Cap Run time data members to check whether RegSend/Cap operates in 32-bit DVM mode.
     // RegSend/Cap 32-bit mode with DVM pattern execution is not allowed in FX2 card as FPGA DVM bus can not be used in 32-bit mode.
     intptr_t  RegSendHandleArr [MAX_CPM_BOARDS];  // FxWaveform handle of RegSend.
     bool RegSend32BitMode [MAX_CPM_BOARDS];  // 0 = 16-bit mode 1 = 32-bit mode
     intptr_t  RegCapHandleArr  [MAX_CPM_BOARDS];  // FxWaveform handle of RegCap.
     bool RegCap32BitMode  [MAX_CPM_BOARDS];  // 0 = 16-bit mode 1 = 32-bit mode

// clamps are needed on all digital types.
  tr_float_t LimPETCH_Hi;       /* PEC ClampHi High Limit       */
  tr_float_t LimPETCH_Lo;       /* PEC ClampHi Low Limit        */
  tr_float_t LimPETCL_Hi;       /* PEC ClampLo High Limit       */
  tr_float_t LimPETCL_Lo;       /* PEC ClampLo Low Limit        */

  // these values are used for pec limits (ppmu) checks in get_FVMI_pins() and get_FIMV_pins() in
  // EVe_Utilities.cxx
  tr_float_t PPMU_MIN_FV;	// lo volts force limit of ppmu
  tr_float_t PPMU_MAX_FV;	// hi volts force limit of ppmu
  tr_float_t PPMU_MIN_MV;	// lo volts measure limit of ppmu
  tr_float_t PPMU_MAX_MV;	// hi volts measure limit of ppmu
  tr_float_t PPMU_MIN_FI;	// lo amps force limit of ppmu
  tr_float_t PPMU_MAX_FI;	// hi amps force limit of ppmu
  tr_float_t PPMU_MIN_MI;	// lo amps measure limit of ppmu
  tr_float_t PPMU_MAX_MI;	// hi amps measure limit of ppmu
  tr_float_t PROG_LOAD_MIN_I;   // min limit on prog load current
  tr_float_t PROG_LOAD_MAX_I;   // max limit on prog load current

  int CompositeDps[DPS12 - DPS1 +1];
  int CompositeCps[CPS32 - CPS1 +1];
  int Dps1_Is_Ps;	/* BIT0 - ps flag (DPS1 is used as a PS), */
			/* BIT1 - error flag (ErrorTool has warned user on CPMU call that BIT0 is set) */
  int CompositePowerVI[HCOVI640 - HCOVI1 + 1];
  int ManagedPower;  /* bit field to indicate ecps in managed power mode */

#if __cplusplus
    void		Init();
    void		DebugDump(FILE *fout=stderr,unsigned int indent=0, const char* section=NULL) const;

    void		InitCompositeDps();
    void		InitCompositeCps();
    void		InitCompositePowerVI();
    int 		GetCompositeDps(int Dps) { return CompositeDps[Dps - 1]; }
    void		ClearDps1_Is_Ps () { Dps1_Is_Ps = 0x0; } /* Clear error flag and ps flag */
    void		SetDps1_Is_Ps(boolean isps) { Dps1_Is_Ps = isps ? 0x1 : 0x0; } /* Clear error flag and set ps flag */
    boolean		GetDps1_Is_Ps() const { return (boolean) (Dps1_Is_Ps & 0x1); } /* Check if ps flag is set */
    void		SetDps1_Is_Ps_Error() { Dps1_Is_Ps |= 0x2; } /* Set error flag */
    boolean		GetDps1_Is_Ps_Error() const { return (boolean) (Dps1_Is_Ps & 0x2); } /* Check if error flag is set */

    // Methods to handle the RegSend/Cap run-time check
    void SetRegSendEnable      (intptr_t RegSendHandle, int16 NumBds, int16 *RegSendBdArr, bool *RegSendBitMode);
    void ClearRegSendEnable    (intptr_t RegSendHandle, int16 NumBds, int16 *RegSendBdArr);
    void ClearAllRegSendEnable ();
    void SetRegCapEnable       (intptr_t RegCapHandle,  int16 NumBds, int16 *RegCapBdArr,  bool *RegCapBitMode);
    void ClearRegCapEnable     (intptr_t RegCapHandle,  int16 NumBds, int16 *RegCapBdArr);
    void ClearAllRegCapEnable  ();
#endif

} ;

double evD_GetMinValue(int constraint_index, int column);
double evD_GetMaxValue(int constraint_index, int column);



#endif				/* ifndef DYNAMIC_CONFIG_H */
