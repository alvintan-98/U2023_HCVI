/* *****************************************************************************   

    File:     FX1_rtls_dynamic_config.cxx

    Created:  Rajshri Kumar
    
    Purpose:  To store the RTLS dynamic config routines. 

    History:
    
 ****************************************************************************/
#if 1		/* this is TC code only */

#include <param_limits.h>
#include <classlib/tester.hxx>
#include <Device.hxx>
#include <rtus_stubs.h>
#include <TestProg_TRIL.hxx>
#include <mtplib/mtbf_log.hxx>
#include <FX1_tester_specific.hxx>
#include "IDrivers.h"
/* ***************************************************************************** */
static int slot = 0;
static int address_pointer = 0;
extern int evC__HWBBUSx();
tr_error_codes_t evC__HWBBUSS(reg_names , int32, double value, ev_value_type);
tr_error_codes_t evC__HWBBUSA(reg_names , int32, double value, ev_value_type);
tr_error_codes_t evC__HWBBUSD(reg_names , int32, double value, ev_value_type);
void evD_setup_global_exprs ();
void evD_UpdateExprs ();
void evD_init_resources()
{
  int ii;

  for (ii = 0; ii < MAX_DPS; ii++)
    ev_ts->DynamicConfig.dps_type[ii] = 0;		/* only one DUTP type */

  ev_ts->DynamicConfig.level_i_index = 0;		/* no IOH/IOL range */

   ev_ts->DynamicConfig.T1Retrigger = EVr_DNT_TG_RETRIGGER;
   ev_ts->DynamicConfig.T2Retrigger = EVr_DNT_TG_RETRIGGER;
   ev_ts->DynamicConfig.T2toT1Retrigger = EVr_DNT_TG_RETRIGGER;
   ev_ts->DynamicConfig.T2toT1Nominal = EVr_DNT_TG_RETRIGGER;
   ev_ts->DynamicConfig.MinPulseWidth = EVr_DNT_MIN_PULSE_WIDTH;

   ev_ts->DynamicConfig.MarkerLSB = EVr_DNT_MARKER_LSB;
   ev_ts->DynamicConfig.PeriodLSB = EVr_DNT_PERIOD_LSB;

   ev_ts->DynamicConfig.LimTSPERIODLo = EVr_DNT_LIM_TSPERIOD_LO;
   ev_ts->DynamicConfig.LimTSPERIODHi = EVr_DNT_LIM_TSPERIOD_HI;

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
   
   // these values are used for PPMU limits checking for get_FVMI_pins() and get_FIMV_pins()
   // in EVe_Utilities.cxx 
   //
   ev_ts->DynamicConfig.PPMU_MIN_MI = reg_limits[(reg_names)(int)PEPPMUFI].min_limit;
   ev_ts->DynamicConfig.PPMU_MAX_MI = reg_limits[(reg_names)(int)PEPPMUFI].max_limit;
   ev_ts->DynamicConfig.PPMU_MIN_FI = reg_limits[(reg_names)(int)PEPPMUFI].min_limit;
   ev_ts->DynamicConfig.PPMU_MAX_FI = reg_limits[(reg_names)(int)PEPPMUFI].max_limit;
  
   ev_ts->DynamicConfig.PPMU_MIN_MV = reg_limits[(reg_names)(int)PEPPMUFV].min_limit;

   if(ev_ts->TesterHWConfig.tester_config.PpmuInFIMode == TRUE)
       ev_ts->DynamicConfig.PPMU_MAX_MV = reg_limits[(reg_names)(int)R06PEPMEM].max_limit;
   else
       ev_ts->DynamicConfig.PPMU_MAX_MV = reg_limits[(reg_names)(int)PEPMEM].max_limit;

   ev_ts->DynamicConfig.PPMU_MIN_FV = reg_limits[(reg_names)(int)PEPPMUFV].min_limit;
   ev_ts->DynamicConfig.PPMU_MAX_FV = reg_limits[(reg_names)(int)PEPPMUFV].max_limit;
						
   ev_ts->DynamicConfig.PROG_LOAD_MIN_I = reg_limits[(reg_names)((int)EVp_IOH)].min_limit;
   ev_ts->DynamicConfig.PROG_LOAD_MAX_I = reg_limits[(reg_names)((int)EVp_IOL)].max_limit;

   /*evC_ppmu_limits ppmu_limits;
   
   ppmu_limits.min_ppmu_mv = ev_ts->DynamicConfig.PPMU_MIN_MV;
   ppmu_limits.max_ppmu_mv = ev_ts->DynamicConfig.PPMU_MAX_MV;
   ppmu_limits.min_ppmu_fv = ev_ts->DynamicConfig.PPMU_MIN_FV;
   ppmu_limits.max_ppmu_fv = ev_ts->DynamicConfig.PPMU_MAX_FV;
   ppmu_limits.min_ppmu_mi = ev_ts->DynamicConfig.PPMU_MIN_MI;
   ppmu_limits.max_ppmu_mi = ev_ts->DynamicConfig.PPMU_MAX_MI;
   ppmu_limits.min_ppmu_fi = ev_ts->DynamicConfig.PPMU_MIN_FI;
   ppmu_limits.max_ppmu_fi = ev_ts->DynamicConfig.PPMU_MAX_FI;*/
   
//   ev_load_tpa_config(EVc_PPMU_CONFIG, &ppmu_limits, sizeof(struct evC_ppmu_limits));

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
	      case EVb_PECFXHV:
	      case EVb_PECHS:
	      case EVb_PECFX2:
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
       Loadboard* loadboard = static_cast<Loadboard*>(EV_CURTP->GetActiveLoadboard());
       if( pin && loadboard )
       {
	  if( loadboard->PinIsInLoadboard(pin) ) EV_CURTP->SetPinFlag( ii, PT_NULL );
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
extern bool LtxSoftwareUnitTest;  // true for SUT and EUT

void evD_config_init()
{
    user_config_struct *user_config = NULL;
    STS sts;
    if (LtxSoftwareUnitTest && (strlen(tr_sp->tester_name) < 1)) {
	char tname[1024];
        DefaultSimTesterName(tname);
	if (tname != NULL)
	    strcpy(tr_sp->tester_name, tname);
    }
    read_user_config (tr_sp->tester_name, user_config, &sts);
    evC_TesterType = (user_config != NULL) ? user_config->digital_crate : EVX_FX1;  /* set the global digital hardware type here */
    
  reg_names reg;

  evD_init_resources();			/* init analog resource configuration */
  evD_dps_type_init();                  /* HELP - NEED to update for OVI/VI16 --- >>init array of DPS board types available */

  /* Need to check the tester configuration to determine which power supply instruments
     (OVI/VI16) are installed.  The PinType ev_hwcs will reflect the tester's
     capabilities in the PowerSupply (Min/Max Voltage) and IccMax (Min/Max Current)
     parameters.
  */
  ev_param_union_t pin_union;
  int aa, num_ovi = 0, num_vi16 = 0 ,num_vi16b = 0,num_hcovi = 0;
  for (aa = ev_FIRST_PS; aa <= ev_LAST_PS; aa++) {
      pin_union.iv = aa;
      if (evP_tpin_number (pin_union, NULL, aa) == EVe_NO_ERROR) {
          if (EV_IS_VALID_OVI (aa))
              num_ovi++;
          else if (EV_IS_VALID_VI16 (aa))
              num_vi16++;
	  else if (EV_IS_VALID_VI16B (aa))
              num_vi16b++;
	  else if (EV_IS_VALID_HCOVI (aa))
	    num_hcovi++;
      }
  }

  /* Caculate the Min/Max Current value for IccMax based on the configuration */
  float icc_max, icc_max_ovi = 0.0, icc_max_vi16 = 0.0 ,icc_max_vi16b = 0.0 , icc_max_hcovi = 0.0;

  icc_max_ovi = reg_limits[EVp_ICC_MAX_OVI].max_limit;
  icc_max_vi16 = reg_limits[EVp_ICC_MAX_VI16].max_limit;
  icc_max_vi16b = reg_limits[EVp_ICC_MAX_VI16B].max_limit;
  icc_max_hcovi = num_hcovi * reg_limits[EVp_ICC_MAX_HCOVI].max_limit;
  icc_max = icc_max_hcovi < icc_max_ovi ? icc_max_ovi : icc_max_hcovi;

  /* Obtain the Min/Max Voltage values for PowerSupply based on the configuration */
  float vcc_min, vcc_max;
  if (num_ovi > 0) {
      vcc_min = reg_limits[EVp_VCC_OVI].min_limit;
      vcc_max = reg_limits[EVp_VCC_OVI].max_limit;
  }
  else if (num_vi16 > 0 ) {
      vcc_min = reg_limits[EVp_VCC_VI16].min_limit;
      vcc_max = reg_limits[EVp_VCC_VI16].max_limit;
  }
  else if (num_vi16b > 0 ) {
      vcc_min = reg_limits[EVp_VCC_VI16B].min_limit;
      vcc_max = reg_limits[EVp_VCC_VI16B].max_limit;
  }
  else if (num_hcovi > 0 ) {
      vcc_min = reg_limits[EVp_VCC_HCOVI].min_limit;
      vcc_max = reg_limits[EVp_VCC_HCOVI].max_limit;
  }
  else { /* Must default to something */
      vcc_min = reg_limits[EVp_VCC_OVI].min_limit;
      vcc_max = reg_limits[EVp_VCC_OVI].max_limit;
  }
  TR_DEBUG7 (DEVICE_SUPPORT, BIT_9, 0, "num_ovi = %d, num_vi16 = %d, num_vi16b = %d, num_hcovi = %d, icc_max = %f, vcc_min = %f, vcc_max = %f", 
      num_ovi, num_vi16,num_vi16b,num_hcovi, icc_max, vcc_min, vcc_max);

  // Stuff-in max/min freq in reg_limits
  reg_limits[EVp_FREQ_LIM].min_limit = EV_MIN_FREQ_LIM;
  reg_limits[EVp_FREQ_LIM].max_limit = EV_MAX_FREQ_LIM;
  // sturff-in min/max value of frequency counter underflow
  reg_limits[EVp_FREQ_GATETIME].min_limit = EV_MIN_FREQ_GATETIME;
 
  int ii = 0;
  for (ii = FIRST_REG; ii < EVp_PARAM_END; ii++)
      reg_limits[ii].modifier = -1;

  EVO_PinType *pt = (EVO_PinType *)TR_FindSymbol("ev_hwcs", EV_PIN_TYPE);
  //EVP_HWCSPinType *hwcs = NULL;
  if (pt != NULL) {
      //hwcs = pt->GetHWCSPinType ();
  }
  if (getenv ("HFiAdapterBd") != NULL) {
    strcpy(ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_name, "MSRF");
    ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_rev = 2;
  }

  // This is defined in /vobs/objects/models.
  // It replaces the direct register access.
  if ( EV_CURTP->getSessionType() != EVX_UNISON_SESSION_TYPE) {
      const char* resource_name = NULL;
      Expr *min_cell = NULL; 
      Expr *max_cell = NULL;
      static char AltName[128];

      // Initialize hardware constraints for FX1 digital card
      resource_name = evD_get_instrument_name(EVc_DIG_FX1);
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
      min_cell->Jam(reg_limits[EVp_IOL].min_limit);
      max_cell->Jam(reg_limits[EVp_IOL].max_limit);
      reg_limits[EVp_IOL].modifier = EVP_Iol;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Ioh, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Ioh, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_IOH].min_limit);
      max_cell->Jam(reg_limits[EVp_IOH].max_limit);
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

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(ev_ts->DynamicConfig.PPMU_MIN_FV);
      max_cell->Jam(ev_ts->DynamicConfig.PPMU_MAX_FV);
      reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(ev_ts->DynamicConfig.PPMU_MIN_FI);
      max_cell->Jam(ev_ts->DynamicConfig.PPMU_MAX_FI);
      reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

      // Initialize hardware constraints for FXHV digital card
      resource_name = evD_get_instrument_name(EVc_DIG_FXHV);
      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VOL_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_VOL_HV].max_limit);
      reg_limits[EVp_PIN_VOLTAGE].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PIN_CURRENT].min_limit);
      max_cell->Jam(reg_limits[EVp_PIN_CURRENT].max_limit);
      reg_limits[EVp_PIN_CURRENT].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vil, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vil, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VIL_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_VIL_HV].max_limit);
      reg_limits[EVp_VIL_HV].modifier = EVP_Vil;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vih, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vih, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VIH_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_VIH_HV].max_limit);
      reg_limits[EVp_VIH_HV].modifier = EVP_Vih;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vol, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vol, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VOL_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_VOL_HV].max_limit);
      reg_limits[EVp_VOL_HV].modifier = EVP_Vol;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Voh, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Voh, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VOH_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_VOH_HV].max_limit);
      reg_limits[EVp_VOH_HV].modifier = EVP_Voh;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vref, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vref, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VREF_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_VREF_HV].max_limit);
      reg_limits[EVp_VREF_HV].modifier = EVP_Vref;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Iol, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Iol, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_IOL_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_IOL_HV].max_limit);
      reg_limits[EVp_IOL_HV].modifier = EVP_Iol;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Ioh, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Ioh, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_IOH_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_IOH_HV].max_limit);
      reg_limits[EVp_IOH_HV].modifier = EVP_Ioh;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampLo, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampLo, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_TCLO_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_TCLO_HV].max_limit);
      reg_limits[EVp_TCLO_HV].modifier = EVP_ClampLo;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampHi, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampHi, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_TCHI_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_TCHI_HV].max_limit);
      reg_limits[EVp_TCHI_HV].modifier = EVP_ClampHi;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PEPPMUFV_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_PEPPMUFV_HV].max_limit);
      reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PEPPMUFI_HV].min_limit);
      max_cell->Jam(reg_limits[EVp_PEPPMUFI_HV].max_limit);
      reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;


      // Initialize hardware constraints for FXHS digital card
      resource_name = evD_get_instrument_name(EVc_DIG_FXHD);
      sprintf(AltName, "%s_ALT", resource_name);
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
      min_cell->Jam(reg_limits[EVp_VIL_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_VIL_HS].max_limit);
      reg_limits[EVp_VIL_HS].modifier = EVP_Vil;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vih, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vih, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VIH_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_VIH_HS].max_limit);
      reg_limits[EVp_VIH_HS].modifier = EVP_Vih;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vol, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vol, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VOL_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_VOL_HS].max_limit);
      reg_limits[EVp_VOL_HS].modifier = EVP_Vol;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Voh, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Voh, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VOH_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_VOH_HS].max_limit);
      reg_limits[EVp_VOH_HS].modifier = EVP_Voh;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vref, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vref, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VREF_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_VREF_HS].max_limit);
      reg_limits[EVp_VREF_HS].modifier = EVP_Vref;
	// VIHH
      min_cell = evD_CreateConstraintExpr(AltName, EVP_Vref, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(AltName, EVP_Vref, EVP_ColumnMax);
      min_cell->Jam(reg_limits[PEHVTRM].min_limit);
      max_cell->Jam(reg_limits[PEHVTRM].max_limit);

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Iol, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Iol, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_IOL_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_IOL_HS].max_limit);
      reg_limits[EVp_IOL_HS].modifier = EVP_Iol;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Ioh, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Ioh, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_IOH_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_IOH_HS].max_limit);
      reg_limits[EVp_IOH_HS].modifier = EVP_Ioh;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampLo, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampLo, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_TCLO_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_TCLO_HS].max_limit);
      reg_limits[EVp_TCLO_HS].modifier = EVP_ClampLo;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampHi, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_ClampHi, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_TCHI_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_TCHI_HS].max_limit);
      reg_limits[EVp_TCHI_HS].modifier = EVP_ClampHi;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PEPPMUFV_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_PEPPMUFV_HS].max_limit);
      reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PEPPMUFI_HS].min_limit);
      max_cell->Jam(reg_limits[EVp_PEPPMUFI_HS].max_limit);
      reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

      // Initialize hardware constraints for HSIO
      resource_name = evD_get_instrument_name(EVc_SERDES_HSIO);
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

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vih, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vih, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VIH_HSIO].min_limit);
      max_cell->Jam(reg_limits[EVp_VIH_HSIO].max_limit);
      reg_limits[EVp_VIH_HSIO].modifier = EVP_Vih;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vil, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vil, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VIH_HSIO].min_limit + reg_limits[EVp_VSWING].min_limit);
      max_cell->Jam(reg_limits[EVp_VIH_HSIO].max_limit + reg_limits[EVp_VSWING].max_limit);
      reg_limits[EVp_VIL_HSIO].modifier = EVP_Vil;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vob, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vob, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VOB].min_limit);
      max_cell->Jam(reg_limits[EVp_VOB].max_limit);
      reg_limits[EVp_VOB].modifier = EVP_Vob;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vod, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vod, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VOD].min_limit);
      max_cell->Jam(reg_limits[EVp_VOD].max_limit);
      reg_limits[EVp_VOD].modifier = EVP_Vod;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vcom, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vcom, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCOM].min_limit);
      max_cell->Jam(reg_limits[EVp_VCOM].max_limit);
      reg_limits[EVp_VCOM].modifier = EVP_Vcom;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_Vref, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_Vref, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VREF_HSIO].min_limit);
      max_cell->Jam(reg_limits[EVp_VREF_HSIO].max_limit);
      reg_limits[EVp_VREF_HSIO].modifier = EVP_Vref;

      // Initialize hardware constraints for OVI
      resource_name = evD_get_instrument_name(EVc_VI_OVI);
      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCC_OVI].min_limit);
      max_cell->Jam(reg_limits[EVp_VCC_OVI].max_limit);
      reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_ICC_MAX_OVI].min_limit);
      max_cell->Jam(reg_limits[EVp_ICC_MAX_OVI].max_limit);
      reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(-icc_max_ovi);
      max_cell->Jam(icc_max_ovi);
      reg_limits[EVp_ICC_MAX_OVI].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCC_OVI].min_limit);
      max_cell->Jam(reg_limits[EVp_VCC_OVI].max_limit);
      reg_limits[EVp_VCC_OVI].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
      max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
      reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;


      // Initialize hardware constraints for HCOVI
      resource_name = evD_get_instrument_name(EVc_VI_HCOVI);
      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(-icc_max_hcovi);
      max_cell->Jam(icc_max_hcovi);
      reg_limits[EVp_ICC_MAX_HCOVI].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCC_HCOVI].min_limit);
      max_cell->Jam(reg_limits[EVp_VCC_HCOVI].max_limit);
      reg_limits[EVp_VCC_HCOVI].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
      max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
      reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;


      // Initialize hardware constraints for VI16
      resource_name = evD_get_instrument_name(EVc_VI_VI16);
      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCC_VI16].min_limit);
      max_cell->Jam(reg_limits[EVp_VCC_VI16].max_limit);
      reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_ICC_MAX_VI16].min_limit);
      max_cell->Jam(reg_limits[EVp_ICC_MAX_VI16].max_limit);
      reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(-icc_max_vi16);
      max_cell->Jam(icc_max_vi16);
      reg_limits[EVp_ICC_MAX_VI16].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCC_VI16].min_limit);
      max_cell->Jam(reg_limits[EVp_VCC_VI16].max_limit);
      reg_limits[EVp_VCC_VI16].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
      max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
      reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;


      // Initialize hardware constraints for VI16B
      resource_name = evD_get_instrument_name(EVc_VI_VI16B);
      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCC_VI16B].min_limit);
      max_cell->Jam(reg_limits[EVp_VCC_VI16B].max_limit);
      reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_ICC_MAX_VI16B].min_limit);
      max_cell->Jam(reg_limits[EVp_ICC_MAX_VI16B].max_limit);
      reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(-icc_max_vi16b);
      max_cell->Jam(icc_max_vi16b);
      reg_limits[EVp_ICC_MAX_VI16B].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCC_VI16B].min_limit);
      max_cell->Jam(reg_limits[EVp_VCC_VI16B].max_limit);
      reg_limits[EVp_VCC_VI16B].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
      max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
      reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;


      // Initialize hardware constraints for GND
      // Use broadest constraints of OVI and HCOVI and VI16s
      resource_name = evD_get_instrument_name(EVc_VI_GND);
      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinCurrent, EVP_ColumnMax);
      min_cell->Jam(-icc_max);
      max_cell->Jam(icc_max);
      reg_limits[EVp_ICC_MAX_OVI].modifier = EVP_PinCurrent;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_PinVoltage, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_VCC_VI16B].min_limit);
      max_cell->Jam(reg_limits[EVp_VCC_VI16B].max_limit);
      reg_limits[EVp_VCC_OVI].modifier = EVP_PinVoltage;

      min_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMin);
      max_cell = evD_CreateConstraintExpr(resource_name, EVP_LoadComp, EVP_ColumnMax);
      min_cell->Jam(reg_limits[EVp_PS_COMP].min_limit);
      max_cell->Jam(reg_limits[EVp_PS_COMP].max_limit);
      reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;
  }
  else {
        reg_limits[EVp_IOH].modifier = EVP_Ioh;
        reg_limits[EVp_TCLO].modifier = EVP_ClampLo;
        reg_limits[EVp_TCHI].modifier = EVP_ClampHi;
        reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
        reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
      
        // Initialize hardware constraints for FXHV digital card
        reg_limits[EVp_PIN_VOLTAGE].modifier = EVP_PinVoltage;
        reg_limits[EVp_PIN_CURRENT].modifier = EVP_PinCurrent;
        reg_limits[EVp_VIL_HV].modifier = EVP_Vil;
        reg_limits[EVp_VIH_HV].modifier = EVP_Vih;
        reg_limits[EVp_VOL_HV].modifier = EVP_Vol;
        reg_limits[EVp_VOH_HV].modifier = EVP_Voh;
        reg_limits[EVp_VREF_HV].modifier = EVP_Vref;
        reg_limits[EVp_IOL_HV].modifier = EVP_Iol;
        reg_limits[EVp_IOH_HV].modifier = EVP_Ioh;
        reg_limits[EVp_TCLO_HV].modifier = EVP_ClampLo;
        reg_limits[EVp_TCHI_HV].modifier = EVP_ClampHi;
        reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
        reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;

        // Initialize hardware constraints for FXHS digital card
        reg_limits[EVp_PIN_VOLTAGE].modifier = EVP_PinVoltage;
        reg_limits[EVp_PIN_CURRENT].modifier = EVP_PinCurrent;
        reg_limits[EVp_VIL_HS].modifier = EVP_Vil;
        reg_limits[EVp_VIH_HS].modifier = EVP_Vih;
        reg_limits[EVp_VOL_HS].modifier = EVP_Vol;
        reg_limits[EVp_VOH_HS].modifier = EVP_Voh;
        reg_limits[EVp_VREF_HS].modifier = EVP_Vref;
        reg_limits[EVp_IOL_HS].modifier = EVP_Iol;
        reg_limits[EVp_IOH_HS].modifier = EVP_Ioh;
        reg_limits[EVp_TCLO_HS].modifier = EVP_ClampLo;
        reg_limits[EVp_TCHI_HS].modifier = EVP_ClampHi;
        reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
        reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
      
        // Initialize hardware constraints for OVI
        reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
        reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
        reg_limits[EVp_ICC_MAX_OVI].modifier = EVP_PinCurrent;
        reg_limits[EVp_VCC_OVI].modifier = EVP_PinVoltage;
        reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;

        // Initialize hardware constraints for HCOVI
        reg_limits[EVp_ICC_MAX_HCOVI].modifier = EVP_PinCurrent;
        reg_limits[EVp_VCC_HCOVI].modifier = EVP_PinVoltage;
        reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;

        // Initialize hardware constraints for VI16
        reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
        reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
        reg_limits[EVp_ICC_MAX_VI16].modifier = EVP_PinCurrent;
        reg_limits[EVp_VCC_VI16].modifier = EVP_PinVoltage;

        reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;
      

        // Initialize hardware constraints for VI16B
        reg_limits[EVp_REFPIN_VOLTAGE].modifier = EVP_PinVoltage;
        reg_limits[EVp_REFPIN_CURRENT].modifier = EVP_PinCurrent;
        reg_limits[EVp_ICC_MAX_VI16B].modifier = EVP_PinCurrent;
        reg_limits[EVp_VCC_VI16B].modifier = EVP_PinVoltage;
        reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;
      
        // Initialize hardware constraints for GND
        // Use broadest constraints of OVI and HCOVI and VI16s
        reg_limits[EVp_ICC_MAX_OVI].modifier = EVP_PinCurrent;
        reg_limits[EVp_VCC_OVI].modifier = EVP_PinVoltage;
        reg_limits[EVp_PS_COMP].modifier = EVP_LoadComp;
  }

			// after building all the Constraint expressions, use them to update
			// the DynamicConfig variable by computing the min of the max values
			// and the max of the min values of all the digital boards in the head.
			// The evD_GetMinValue and evD_GetMaxValue functions work off the
			// expressions created above which are initialized in part by the
			// FX1 specific orginal values of this parameters.
			
  ev_ts->DynamicConfig.LimPEDVH_Hi = evD_GetMinValue(EVP_Vih, EVP_ColumnMax);
  ev_ts->DynamicConfig.LimPEDVH_Lo = evD_GetMaxValue(EVP_Vih, EVP_ColumnMin);
  ev_ts->DynamicConfig.LimPEDVL_Hi = evD_GetMinValue(EVP_Vil, EVP_ColumnMax);
  ev_ts->DynamicConfig.LimPEDVL_Lo = evD_GetMaxValue(EVP_Vil, EVP_ColumnMin);
  ev_ts->DynamicConfig.LimComparatorHi = evD_GetMinValue(EVP_Voh, EVP_ColumnMax);
  ev_ts->DynamicConfig.LimComparatorLo = evD_GetMaxValue(EVP_Voh, EVP_ColumnMin);
  ev_ts->DynamicConfig.LimPETCH_Hi = evD_GetMinValue(EVP_ClampHi, EVP_ColumnMax);
  ev_ts->DynamicConfig.LimPETCH_Lo = evD_GetMaxValue(EVP_ClampHi, EVP_ColumnMin);
  ev_ts->DynamicConfig.LimPETCL_Hi = evD_GetMinValue(EVP_ClampLo, EVP_ColumnMax);
  ev_ts->DynamicConfig.LimPETCL_Lo = evD_GetMaxValue(EVP_ClampLo, EVP_ColumnMin);
  ev_ts->DynamicConfig.LimPEVREF_Hi = evD_GetMinValue(EVP_Vref, EVP_ColumnMax);
  ev_ts->DynamicConfig.LimPEVREF_Lo = evD_GetMaxValue(EVP_Vref, EVP_ColumnMin);

  evD_UpdateExprs ();
}

/*****************************************************************************************************/

tr_error_codes_t evC__HWBBUSS(reg_names , int32, double  value, ev_value_type)
{
  slot = (int)value;
  return (EVe_NO_ERROR);
} 

tr_error_codes_t evC__HWBBUSA(reg_names , int32, double value, ev_value_type)
{
  address_pointer = (int)value;
  return (EVe_NO_ERROR);
}  

tr_error_codes_t evC__HWBBUSD(reg_names , int32, double value, ev_value_type)
{
  StiIDriver::WriteRegister (slot, address_pointer, (int)value);
  return (EVe_NO_ERROR);
} 

int evC__HWBBUSx()
{
  unsigned short data = 0;
  StiIDriver::ReadRegister (slot, address_pointer, &data);
  return data;
}

/* ***************************************************************************** */
#endif
