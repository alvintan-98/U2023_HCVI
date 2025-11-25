/* *****************************************************************************

    File:     VX250_rtls_dynamic_config.cxx

    Created:  Rajshri Kumar
    
    Purpose: To store the RTLS dynamic config routines.

    History:

   ***************************************************************************** */
#ifdef ENVISION_TC		/* this is TC code only */

#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tester_config.h>
#include <rtls_bit_codes.h>
#include <rtus_bit_codes.h>
#include <rtts_stubs.h>
#include <tr_error_codes.h>
#include <param_limits.h>
#include <shmem_struct.h>
#include <dynamic_config.h>
#include <EVResource.hxx>
#include <Device.hxx>
#include <rtus_stubs.h>
#include <tr_reg_bit_values.h>
#include <hwp.h>
#include <DNT_WidManager.hxx>

#include <TestProg_TRIL.hxx>
#include <TestProg_Stage3.hxx>
#include <mtplib/mtbf_log.hxx>
#include <DNT_tester_specific.hxx>
/* ***************************************************************************** */

void evD_setup_global_exprs ();
void evD_UpdateExprs ();
void evD_init_resources()
{
  int ii;

  for (ii = 0; ii < MAX_DPS; ii++)
    ev_ts->DynamicConfig.dps_type[ii] = 0;		/* only one DUTP type */

  ev_ts->DynamicConfig.level_i_index = 0;		/* no IOH/IOL range */

  if (ev_ts -> UserConfig.head[0].head_type == EVc_PE_CT) {
    ev_ts->DynamicConfig.LimPEDVH_Hi = reg_limits[(int)PEDVH+(int)EV_PE_DVH_CT].max_limit;
    ev_ts->DynamicConfig.LimPEDVH_Lo = reg_limits[(int)PEDVH+(int)EV_PE_DVH_CT].min_limit;
    ev_ts->DynamicConfig.LimPEDVL_Hi = reg_limits[(int)PEDVL+(int)EV_PE_DVL_CT].max_limit;
    ev_ts->DynamicConfig.LimPEDVL_Lo = reg_limits[(int)PEDVL+(int)EV_PE_DVL_CT].min_limit;
    ev_ts->DynamicConfig.LimComparatorHi = reg_limits[(int)PECVH+(int)EV_PE_CVH_CT].max_limit;
    ev_ts->DynamicConfig.LimComparatorLo = reg_limits[(int)PECVH+(int)EV_PE_CVH_CT].min_limit;
    ev_ts->DynamicConfig.LimPETCH_Hi = reg_limits[(int)PETCH+(int)EV_PE_TCH_CT].max_limit;
    ev_ts->DynamicConfig.LimPETCH_Lo = reg_limits[(int)PETCH+(int)EV_PE_TCH_CT].min_limit;
    ev_ts->DynamicConfig.LimPETCL_Hi = reg_limits[(int)PETCL+(int)EV_PE_TCL_CT].max_limit;
    ev_ts->DynamicConfig.LimPETCL_Lo = reg_limits[(int)PETCL+(int)EV_PE_TCL_CT].min_limit;
    ev_ts->DynamicConfig.LimPEVREF_Hi = reg_limits[(int)PEVREF+(int)EV_PE_VREF_CT].max_limit;
    ev_ts->DynamicConfig.LimPEVREF_Lo = reg_limits[(int)PEVREF+(int)EV_PE_VREF_CT].min_limit;
    ev_ts->DynamicConfig.LimPEISRC_Hi = reg_limits[(int)PEISRC+(int)EV_PE_SRC30mA].max_limit;
    ev_ts->DynamicConfig.LimPEISRC_Lo = reg_limits[(int)PEISRC+(int)EV_PE_SRC30mA].min_limit;
    ev_ts->DynamicConfig.LimPEISNK_Hi = reg_limits[(int)PEISNK+(int)EV_PE_SNK30mA].max_limit;
    ev_ts->DynamicConfig.LimPEISNK_Lo = reg_limits[(int)PEISNK+(int)EV_PE_SNK30mA].min_limit;

    ev_ts->DynamicConfig.DrivePulseWidth = EVr_FCT_MIN_PULSE_WIDTH;
  }
  else {
    ev_ts->DynamicConfig.LimPEDVH_Hi = reg_limits[PEDVH].max_limit;
    ev_ts->DynamicConfig.LimPEDVH_Lo = reg_limits[PEDVH].min_limit;
    ev_ts->DynamicConfig.LimPEDVL_Hi = reg_limits[PEDVL].max_limit;
    ev_ts->DynamicConfig.LimPEDVL_Lo = reg_limits[PEDVL].min_limit;
    ev_ts->DynamicConfig.LimComparatorHi = reg_limits[PECVH].max_limit;
    ev_ts->DynamicConfig.LimComparatorLo = reg_limits[PECVH].min_limit;
    ev_ts->DynamicConfig.LimPETCH_Hi = reg_limits[PETCH].max_limit;
    ev_ts->DynamicConfig.LimPETCH_Lo = reg_limits[PETCH].min_limit;
    ev_ts->DynamicConfig.LimPETCL_Hi = reg_limits[PETCL].max_limit;
    ev_ts->DynamicConfig.LimPETCL_Lo = reg_limits[PETCL].min_limit;
    ev_ts->DynamicConfig.LimPEVREF_Hi = reg_limits[PEVREF].max_limit;
    ev_ts->DynamicConfig.LimPEVREF_Lo = reg_limits[PEVREF].min_limit;
    ev_ts->DynamicConfig.LimPEISRC_Hi = reg_limits[(int)PEISRC+(int)EV_PE_SRC50mA].max_limit;
    ev_ts->DynamicConfig.LimPEISRC_Lo = reg_limits[(int)PEISRC+(int)EV_PE_SRC50mA].min_limit;
    ev_ts->DynamicConfig.LimPEISNK_Hi = reg_limits[(int)PEISNK+(int)EV_PE_SNK50mA].max_limit;
    ev_ts->DynamicConfig.LimPEISNK_Lo = reg_limits[(int)PEISNK+(int)EV_PE_SNK50mA].min_limit;

    ev_ts->DynamicConfig.DrivePulseWidth = 1.25e-9;
  }

  if (ev_ts->TesterHWConfig.tester_config.digital_crate == EVX_VX125) { // FARMCT
    ev_ts->DynamicConfig.LimTSPERIODLo     = EVr_FCT_LIM_TSPERIOD_LO;
    ev_ts->DynamicConfig.DriveRetrigger    = EVr_FCT_TG_RETRIGGER / 1e-9;
    ev_ts->DynamicConfig.CompareRetrigger  = EVr_FCT_TG_RETRIGGER / 1e-9;
    ev_ts->DynamicConfig.ComparePulseWidth = EVr_FCT_MIN_PULSE_WIDTH;
  }
  else { // FARMNT
    ev_ts->DynamicConfig.LimTSPERIODLo     = EVr_DNT_LIM_TSPERIOD_LO;
    ev_ts->DynamicConfig.DriveRetrigger    = 4.0;
    ev_ts->DynamicConfig.CompareRetrigger  = 4.0;
    ev_ts->DynamicConfig.ComparePulseWidth = 3.0e-9;
  }


   ev_ts->DynamicConfig.T1Retrigger = EVr_DNT_TG_RETRIGGER;
   ev_ts->DynamicConfig.T2Retrigger = EVr_DNT_TG_RETRIGGER;
   ev_ts->DynamicConfig.T2toT1Retrigger = EVr_DNT_TG_RETRIGGER;
   ev_ts->DynamicConfig.T2toT1Nominal = EVr_DNT_TG_RETRIGGER;
   ev_ts->DynamicConfig.MinPulseWidth = EVr_DNT_MIN_PULSE_WIDTH;

   ev_ts->DynamicConfig.MarkerLSB = EVr_DNT_MARKER_LSB;
   ev_ts->DynamicConfig.PeriodLSB = EVr_DNT_PERIOD_LSB;

   ev_ts->DynamicConfig.LimTSPERIODHi = EVr_DNT_LIM_TSPERIOD_HI;




   // these values are used for PPMU limits checking for get_FVMI_pins() and get_FIMV_pins()
   // in EVe_Utilities.cxx  -Brune 4/2003
   //


   ev_ts->DynamicConfig.PPMU_MIN_MI = reg_limits[(reg_names)((int)PEPMEM +(int) EV_PE_R5mA)].min_limit;
   ev_ts->DynamicConfig.PPMU_MAX_MI = reg_limits[(reg_names)((int)PEPMEM + (int)EV_PE_R5mA)].max_limit;
   ev_ts->DynamicConfig.PPMU_MIN_FI = reg_limits[(reg_names)((int)EVp_PPMU_I)].min_limit;
   ev_ts->DynamicConfig.PPMU_MAX_FI = reg_limits[(reg_names)((int)EVp_PPMU_I)].max_limit;

   ev_ts->DynamicConfig.PPMU_MIN_MV = reg_limits[(reg_names)((int)EVp_PPMU_V + (int)EV_AD_32V)].min_limit;
   ev_ts->DynamicConfig.PPMU_MAX_MV = reg_limits[(reg_names)((int)EVp_PPMU_V + (int)EV_AD_32V)].max_limit;
   ev_ts->DynamicConfig.PPMU_MIN_FV = reg_limits[(reg_names)((int)EVp_PPMU_V + (int)EV_AD_32V)].min_limit;
   ev_ts->DynamicConfig.PPMU_MAX_FV = reg_limits[(reg_names)((int)EVp_PPMU_V + (int)EV_AD_32V)].max_limit;
   ev_ts->DynamicConfig.PROG_LOAD_MIN_I = reg_limits[(reg_names)((int)EVp_IOH)].min_limit;
   ev_ts->DynamicConfig.PROG_LOAD_MAX_I = reg_limits[(reg_names)((int)EVp_IOL)].max_limit;

   evC_ppmu_limits ppmu_limits;
   
   ppmu_limits.min_ppmu_mv = ev_ts->DynamicConfig.PPMU_MIN_MV;
   ppmu_limits.max_ppmu_mv = ev_ts->DynamicConfig.PPMU_MAX_MV;
   ppmu_limits.min_ppmu_fv = ev_ts->DynamicConfig.PPMU_MIN_FV;
   ppmu_limits.max_ppmu_fv = ev_ts->DynamicConfig.PPMU_MAX_FV;
   ppmu_limits.min_ppmu_mi = ev_ts->DynamicConfig.PPMU_MIN_MI;
   ppmu_limits.max_ppmu_mi = ev_ts->DynamicConfig.PPMU_MAX_MI;
   ppmu_limits.min_ppmu_fi = ev_ts->DynamicConfig.PPMU_MIN_FI;
   ppmu_limits.max_ppmu_fi = ev_ts->DynamicConfig.PPMU_MAX_FI;
   
   ev_load_tpa_config(EVc_PPMU_CONFIG, &ppmu_limits, sizeof(struct evC_ppmu_limits));

}
/* ***************************************************************************** */
/* Routine: evD_pin_flag_reset()
   Purpose: To recalculate the pin range values of the pin_flags. */
/* ***************************************************************************** */

void evD_pin_flag_reset(int site)
{
  int32 pin_flag;

  int max_pins = (MAX_PINS < EV_MAX_POSSIBLE_PINS) ? MAX_PINS : EV_MAX_POSSIBLE_PINS;

  for (int ii = 0; ii < max_pins; ii++) {
    if (EV_CURTP->GetPinLog(ii, site) > EV_NULL_CONFIG)	/* configured or mapped pin */
      {
        EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(ii);
	EV_ASSERT7(ptc != NULL, "evD_pin_flag_reset(): Pin %d is mapped, but has not constraint!\n"
				"EV_CURTP->GetPinLog(%d, %d)=%d, however, EV_CURTP->GetConstraint(%d)=NULL\n"
				"(MAX_PINS=%d, EV_NULL_CONFIG=%d)",
				ii, ii, EV_CURTP->GetPinLog(ii, site), ii, site, max_pins, EV_NULL_CONFIG );
        pin_flag = ptc->GetTypeFlag();
        int tester_chan = EV_CURTP->GetPinLog(ii, site);
        if ( IS_DIG_CHAN(tester_chan) )
        {							/* calculate quad and pmu usage */
	        // if the channel is a SS pin, then map the channel back to the appropriate channel for
	        // the PE card that it's on  -Brune 9/2003
		if( IS_SS_CHAN( tester_chan ))
		{
			tester_chan =  MAP_SS_CHAN_TO_PEC_CHAN(tester_chan);
		}

	    switch (ev_ts->UserConfig.GetPECType(ev_ts->UserConfig.test_head,tester_chan)) {
	      case EVb_PECHF:
              case EVb_PECHV:
	      case EVb_PECVX:
              case EVb_JPEC:
              case EVb_CPEC:
	      case EVb_PECVX_GTO:
              case EVb_JPEC_GTO:
	      case EVb_PECVX_GTO_PIN:
	      case EVb_JPEC_GTO_PIN:	
	      case EVb_PECFX:
		
		if (evC_get_variation (PEBDID, EVH_PeBoardNum (tester_chan)) < 1)
		    pin_flag |= PT_NO_PPMU;
		pin_flag |= PT_HIPER2;
		break;
	      default:
		pin_flag |= PT_NO_PPMU;
		break;
	    }
          }
        else if (tester_chan < ev_FIRST_PS + MAX_DPS)	/* power supply */
          {							/* calculate range usage */
              pin_flag |= EVd_PS_VRNG1;		/* only one DUTP type */ 
          }
        EV_CURTP->SetPinFlag(ii, pin_flag);
      }
    else
    {
       EVO_Pin* pin = EV_CURTP->GetPin( ii );
       if( pin )
       {
	  if( pin->IsInActiveBoard() ) EV_CURTP->SetPinFlag( ii, PT_NULL );
	  else EV_CURTP->SetPinFlag( ii, PT_NULL | PT_NOT_ACTIVE );
       }
       else
	  EV_CURTP->SetPinFlag(ii, 0);			/* null it out */
    }
  }
}

/* ***************************************************************************** */
/* Routine: evD_config_init()
   Purpose: To initialize the RTLS dynamic config */
/* ***************************************************************************** */

tr_error_codes_t evP_tpin_number(ev_param_union_t value, reg_names *, int32 );
void evD_init_resources();
Expr* evD_CreateConstraintExpr(const char* resource_name, EVP_AllConstraint constraint_index, int column);

void evD_config_init()
{
    user_config_struct *user_config = NULL;
    STS sts;
    read_user_config (tr_sp->tester_name, user_config, &sts);
    evC_TesterType = user_config->digital_crate;  /* set the global digital hardware type here */
    //    ev_max_tester_pins = user_config->max_digital_pin;

    //    if(evC_TesterType == EVX_VX5 || evC_TesterType == EVX_VX5_EPC)
    //      evC_VX5_TESTER = TRUE;
    
  reg_names reg;

  evD_init_resources();			/* init analog resource configuration */
  evD_dps_type_init();                  /* init array of DPS board types available */

  /* Need to check the tester configuration to determine which power supply instruments
     (DPS or CPS/PPS/ECPS) are installed.  The PinType ev_hwcs will reflect the tester's
     capabilities in the PowerSupply (Min/Max Voltage) and IccMax (Min/Max Current)
     parameters.
  */
  ev_param_union_t pin_union;
  int aa, num_dps = 0, num_cps = 0, num_ecps = 0;
  for (aa = ev_FIRST_PS; aa <= ev_LAST_PS; aa++) {
      pin_union.iv = aa;
      if (evP_tpin_number (pin_union, NULL, aa) == EVe_NO_ERROR) {
          if (EV_IS_VALID_DPS (aa))
              num_dps++;
          else if (EV_IS_VALID_CPS (aa))
              num_cps++;
          else if (EV_IS_VALID_ECPS (aa))
              num_ecps++;
      }
  }

  /* Caculate the Min/Max Current value for IccMax based on the configuration */
  float icc_max, icc_max_dps = 0.0, icc_max_cps, icc_max_ecps;
  if (num_dps > 1)
      icc_max_dps = num_dps * EV_COMP_DPS_CUTOFF;
  else if (num_dps == 1)
      icc_max_dps = EV_ONE_DPS_ICC_MAX;
  icc_max_cps = num_cps * reg_limits[EVp_ICC_MAX_CPS].max_limit;
  icc_max_ecps = num_ecps * reg_limits[EVp_ICC_MAX_ECPS].max_limit;
  icc_max = icc_max_cps < icc_max_dps ? icc_max_dps : icc_max_cps;
  if (icc_max < icc_max_ecps) 
      icc_max = icc_max_ecps;
  /* Obtain the Min/Max Voltage values for PowerSupply based on the configuration */
  float vcc_min, vcc_max;
  if (num_cps > 0) {
      vcc_min = reg_limits[EVp_VCC_CPS].min_limit;
      vcc_max = reg_limits[EVp_VCC_CPS].max_limit;
  }
  else if (num_ecps > 0 ) {
      vcc_min = reg_limits[EVp_VCC_ECPS].min_limit;
      vcc_max = reg_limits[EVp_VCC_ECPS].max_limit;
  } else { /* Must default to something */
      vcc_min = reg_limits[EVp_VCC_DPS].min_limit;
      vcc_max = reg_limits[EVp_VCC_DPS].max_limit;
  }
  TR_DEBUG6 (DEVICE_SUPPORT, BIT_9, 0, "num_dps = %d, num_cps = %d, num_ecps = %d, icc_max = %f, vcc_min = %f, vcc_max = %f", 
      num_dps, num_cps, num_ecps, icc_max, vcc_min, vcc_max);

  // Stuff-in max/min freq in reg_limits
  reg_limits[EVp_FREQ_LIM].min_limit = EV_MIN_FREQ_LIM;
  reg_limits[EVp_FREQ_LIM].max_limit = EV_MAX_FREQ_LIM;
  // sturff-in min/max value of frequency counter underflow
  reg_limits[EVp_FREQ_GATETIME].min_limit = EV_MIN_FREQ_GATETIME;
 
  int ii = 0;
  for (ii = FIRST_REG; ii < EVp_PARAM_END; ii++)
      reg_limits[ii].modifier = -1;

  EVO_PinType *pt = (EVO_PinType *)TR_FindSymbol("ev_hwcs", EV_PIN_TYPE);
  EVP_HWCSPinType *hwcs = NULL;
  if (pt != NULL) {
      hwcs = pt->GetHWCSPinType ();
  }

  int num_constraints = EVO_PinType::GetNumRows (END_PIN_TYPE);
  const evp_TSPinTypeData *pin_type_data = EVO_PinType::GetPinTypeData (END_PIN_TYPE);
  for (ii = 0; (ii < num_constraints) && (pin_type_data != NULL); ii++)
    {
      reg = (reg_names)(pin_type_data[ii].Register);
      if (hwcs != NULL)
        {
           Expr *min_cell = hwcs->GetMin(ii);
           Expr *max_cell = hwcs->GetMax(ii);
           switch(reg) {
             case EVp_PIN_VOLTAGE:
               min_cell->Jam(reg_limits[reg].min_limit);
               max_cell->Jam(reg_limits[reg].max_limit);
               break;
             case EVp_PIN_CURRENT:
               min_cell->Jam(reg_limits[reg].min_limit);
               max_cell->Jam(reg_limits[reg].max_limit);
               break;
             case EVp_VIL:
               min_cell->Jam(ev_ts->DynamicConfig.LimPEDVL_Lo);
               max_cell->Jam(ev_ts->DynamicConfig.LimPEDVL_Hi);
               break;
             case EVp_VIH:
               min_cell->Jam(ev_ts->DynamicConfig.LimPEDVH_Lo);
               max_cell->Jam(ev_ts->DynamicConfig.LimPEDVH_Hi);
               break;
             case EVp_VOL:
               min_cell->Jam(ev_ts->DynamicConfig.LimComparatorLo);
               max_cell->Jam(ev_ts->DynamicConfig.LimComparatorHi);
               break;
             case EVp_VOH:
               min_cell->Jam(ev_ts->DynamicConfig.LimComparatorLo);
               max_cell->Jam(ev_ts->DynamicConfig.LimComparatorHi);
               break;
             case EVp_VREF:
               min_cell->Jam(ev_ts->DynamicConfig.LimPEVREF_Lo);
               max_cell->Jam(ev_ts->DynamicConfig.LimPEVREF_Hi);
               break;
             case EVp_VTERM:
               min_cell->Jam(reg_limits[reg].min_limit);
               max_cell->Jam(reg_limits[reg].max_limit);
               break;
             case EVp_IOL:
               min_cell->Jam(ev_ts->DynamicConfig.LimPEISRC_Lo);
               max_cell->Jam(ev_ts->DynamicConfig.LimPEISRC_Hi);
               break;
             case EVp_IOH:
               min_cell->Jam(ev_ts->DynamicConfig.LimPEISNK_Lo);
               max_cell->Jam(ev_ts->DynamicConfig.LimPEISNK_Hi);
               break;
             case EVp_TCLO:
               min_cell->Jam(ev_ts->DynamicConfig.LimPETCL_Lo);
               max_cell->Jam(ev_ts->DynamicConfig.LimPETCL_Hi);
               break;
             case EVp_TCHI:
               min_cell->Jam(ev_ts->DynamicConfig.LimPETCH_Lo);
               max_cell->Jam(ev_ts->DynamicConfig.LimPETCH_Hi);
               break;
             case EVp_VCC:
               min_cell->Jam(vcc_min);
               max_cell->Jam(vcc_max);
               break;
             case EVp_ICC_MAX:
               min_cell->Jam(-icc_max);
               max_cell->Jam(icc_max);
               break;
             case EVp_PS_COMP:
               min_cell->Jam(reg_limits[reg].min_limit);
               max_cell->Jam(reg_limits[reg].max_limit);
               break;
	     case EVp_REFPIN_VOLTAGE:
               min_cell->Jam(reg_limits[EVp_REFPIN_VOLTAGE].min_limit);
               max_cell->Jam(reg_limits[EVp_REFPIN_VOLTAGE].max_limit);
               break;
             case EVp_REFPIN_CURRENT:
               min_cell->Jam(reg_limits[EVp_REFPIN_CURRENT].min_limit);
               max_cell->Jam(reg_limits[EVp_REFPIN_CURRENT].max_limit);
               break; 
	     default:
               min_cell->Jam(reg_limits[reg].min_limit);
               max_cell->Jam(reg_limits[reg].max_limit);
               break;
           }
        }
      reg_limits[reg].modifier = ii;
    }

  Expr* min_cell;
  Expr* max_cell;
  const char* resource_name;

  // Initialize hardware constraints for VX4 digital card
  resource_name = evD_get_instrument_name(EVc_DIG_VX2);
  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_PIN_VOLTAGE].min_limit);
  max_cell->Jam(reg_limits[EVp_PIN_VOLTAGE].max_limit);
  reg_limits[EVp_PIN_VOLTAGE].modifier = EVP_PinVoltage;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_PIN_CURRENT].min_limit);
  max_cell->Jam(reg_limits[EVp_PIN_CURRENT].max_limit);
  reg_limits[EVp_PIN_CURRENT].modifier = EVP_PinCurrent;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vil, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vil, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimPEDVL_Lo);
  max_cell->Jam(ev_ts->DynamicConfig.LimPEDVL_Hi);
  reg_limits[EVp_VIL].modifier = EVP_Vil;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vih, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vih, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimPEDVH_Lo);
  max_cell->Jam(ev_ts->DynamicConfig.LimPEDVH_Hi);
  reg_limits[EVp_VIH].modifier = EVP_Vih;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vol, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vol, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimComparatorLo);
  max_cell->Jam(ev_ts->DynamicConfig.LimComparatorHi);
  reg_limits[EVp_VOL].modifier = EVP_Vol;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_Voh, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_Voh, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimComparatorLo);
  max_cell->Jam(ev_ts->DynamicConfig.LimComparatorHi);
  reg_limits[EVp_VOH].modifier = EVP_Voh;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vref, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vref, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimPEVREF_Lo);
  max_cell->Jam(ev_ts->DynamicConfig.LimPEVREF_Hi);
  reg_limits[EVp_VREF].modifier = EVP_Vref;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_Iol, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_Iol, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimPEISRC_Lo);
  max_cell->Jam(ev_ts->DynamicConfig.LimPEISRC_Hi);
  reg_limits[EVp_IOL].modifier = EVP_Iol;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_Ioh, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_Ioh, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimPEISNK_Lo);
  max_cell->Jam(ev_ts->DynamicConfig.LimPEISNK_Hi);
  reg_limits[EVp_IOH].modifier = EVP_Ioh;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampLo, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampLo, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimPETCL_Lo);
  max_cell->Jam(ev_ts->DynamicConfig.LimPETCL_Hi);
  reg_limits[EVp_TCLO].modifier = EVP_ClampLo;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampHi, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampHi, EVP_ColumnMax);
  min_cell->Jam(ev_ts->DynamicConfig.LimPETCH_Lo);
  max_cell->Jam(ev_ts->DynamicConfig.LimPETCH_Hi);
  reg_limits[EVp_TCHI].modifier = EVP_ClampHi;


  // Initialize hardware constraints for CPS
  resource_name = evD_get_instrument_name(EVc_VI_CPS);
  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
  min_cell->Jam(-icc_max_cps);
  max_cell->Jam(icc_max_cps);
  reg_limits[EVp_ICC_MAX_CPS].modifier = EVP_PinCurrent;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_VCC_CPS].min_limit);
  max_cell->Jam(reg_limits[EVp_VCC_CPS].max_limit);
  reg_limits[EVp_VCC_CPS].modifier = EVP_PinVoltage;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
  max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
  reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;


  // Initialize hardware constraints for ECPS
  resource_name = evD_get_instrument_name(EVc_VI_ECPS);
  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
  min_cell->Jam(-icc_max_ecps);
  max_cell->Jam(icc_max_ecps);
  reg_limits[EVp_ICC_MAX_ECPS].modifier = EVP_PinCurrent;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_VCC_ECPS].min_limit);
  max_cell->Jam(reg_limits[EVp_VCC_ECPS].max_limit);
  reg_limits[EVp_VCC_ECPS].modifier = EVP_PinVoltage;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
  max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
  reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;


  // Initialize hardware constraints for DPS
  resource_name = evD_get_instrument_name(EVc_VI_DPS);
  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
  min_cell->Jam(-icc_max_dps);
  max_cell->Jam(icc_max_dps);
  reg_limits[EVp_ICC_MAX].modifier = EVP_PinCurrent;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_VCC_DPS].min_limit);
  max_cell->Jam(reg_limits[EVp_VCC_DPS].max_limit);
  reg_limits[EVp_VCC_DPS].modifier = EVP_PinVoltage;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
  max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
  reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;


  // Initialize hardware constraints for GND
  // Use broadest constraints for CPS and DPS
  resource_name = evD_get_instrument_name(EVc_VI_GND);
  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
  min_cell->Jam(-icc_max);
  max_cell->Jam(icc_max);
  reg_limits[EVp_ICC_MAX].modifier = EVP_PinCurrent;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_VCC_DPS].min_limit);
  max_cell->Jam(reg_limits[EVp_VCC_DPS].max_limit);
  reg_limits[EVp_VCC_DPS].modifier = EVP_PinVoltage;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
  max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
  reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;


  // Initialize hardware constraints for PPMU
  resource_name = evD_get_instrument_name(EVc_DIG_VX2);
  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_REFPIN_VOLTAGE].min_limit);
  max_cell->Jam(reg_limits[EVp_REFPIN_VOLTAGE].max_limit);
  reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_REFPIN_CURRENT].min_limit);
  max_cell->Jam(reg_limits[EVp_REFPIN_CURRENT].max_limit);
  reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

  resource_name = evD_get_instrument_name(EVc_VI_AP);
  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_AP_V].min_limit);
  max_cell->Jam(reg_limits[EVp_AP_V].max_limit);
  reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;

  min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
  max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
  min_cell->Jam(reg_limits[EVp_AP_I].min_limit);
  max_cell->Jam(reg_limits[EVp_AP_I].max_limit);
  reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

  evD_UpdateExprs ();
}

#endif  /* endif of ENVISION_TC */
