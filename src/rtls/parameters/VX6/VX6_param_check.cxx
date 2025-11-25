/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: VX6_param_check.cxx

    Created:  Dinesh Kumar,  Date 12/28/2004

    Purpose: Run-time RTLS parameter checking routines. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

/* ***************************************************************************** */
#include <stdio.h>
#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tr_error_codes.h>
#include <shmem_struct.h>
#include <statement_id.h>
#include <param_limits.h>
#include <rtls_param_test.h>
#include <EVO_PTConstraint.hxx>
#include <TestProg.hxx>
#include <Multisite.hxx>
#include <etic/BaseEtic.hxx>
#include <evIterator.hxx>
#include <Device.hxx>
tr_error_codes_t evP_pec_levels(ev_param_union_t value, reg_names *param, int32 unit);
/* ***************************************************************************** */
tr_error_codes_t FLOAT_IN_BETWEEN(tr_float_t       value,
                                  tr_float_t       lim_lo,
                                  tr_float_t       lim_hi,
                                  int              error_type,
                                  reg_names       *param)
{
  tr_error_codes_t return_value = (tr_error_codes_t)((evFloatLT(lim_lo, value) || evFloatGT(lim_hi, value)) ? error_type : EVe_NO_ERROR);
  if (return_value != EVe_NO_ERROR) {
    EVe_BaseEtic::SetParamCheckLimit(lim_lo, lim_hi, param);
  }
  return return_value;
}

/* ***************************************************************************** */
tr_error_codes_t evP_pec_levels(ev_param_union_t value, reg_names *param, int32 unit)
{ 
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_pec_levels(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

  if (IS_PIN(unit) && unit >= EV_MAX_POSSIBLE_PINS)
    return (EVe_NO_ERROR); /* no constraint check for TCH pgids */

  int pin = ev_PG_GetTCNum(ev_PG_Get_Pin(unit, 0));

  /*
   * This is where we check to see if the pin is an HVDP type.
   */
  if (ev_ts->farm_to_hvdp_map.hvdp_type[pin])
      {//THIS IS AN HVDP PIN SO CHECK HVDP REGISTER RANGES
      int regname = *param;
      char *str = reg_limits[regname].name;
      char *buff;
      
      while (TRUE)
          {
          buff = reg_limits[++regname].name;
          if (strcmp(str, buff) != 0)
              {
              regname--;
              break;
              }
          }

      tr_float_t min = reg_limits[regname].min_limit;
      tr_float_t max = reg_limits[regname].max_limit;

      if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
          EVe_BaseEtic::SetParamCheckLimit(min, max, param);
          return(EVe_STD_LEVELS_ERROR);
      }
      else
          return(EVe_NO_ERROR);
      }
  /*
   * This is for non HVDP pins
   */
  else
      {
	if (((evC_VX5_TESTER) || (evC_TesterType == EVX_VX6)) && (*param == PEVREF)) { 
	  // Check for any SS Ext Clk pins that will be written with the PEVREF value.
	  // This value is written to the PESSVTT DAC which has a reduced voltage range.
	  int IterPin = 0;
	  boolean SSClkPinFound = FALSE;
	  ev_SiteInfo active_sites = EV_CURTP->GetActiveSites();
	  evChannelIterator ChanLoop((EV_Pgid)unit, TRUE, &active_sites);
	  while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN) {
	    if ((IterPin >= ev_FIRST_EXT_SS_CLOCK) && (IterPin <= ev_LAST_EXT_SS_CLOCK)) {
	      SSClkPinFound = TRUE;
	      break;
	    }
	  }
	  if (SSClkPinFound) {  // found a SS Ext Clk pin, check value against limits for PESSVTT DAC
	    tr_float_t min = reg_limits[PESSVTT].min_limit;
	    tr_float_t max = reg_limits[PESSVTT].max_limit;
            if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	      EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	      return(EVe_LIMIT_ERROR);
	    }
	  }
	}
      EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
      EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
                 ev_reg_name_to_name(*param), evR_get_pin_name(unit), evR_get_float(value.fv, ' '));

      tr_float_t min = ptc->GetMinValue(reg_limits[*param].modifier);
      tr_float_t max = ptc->GetMaxValue(reg_limits[*param].modifier);
      if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
          EVe_BaseEtic::SetParamCheckLimit(min, max, param);
          return(EVe_STD_LEVELS_ERROR);
      }
      else
          return(EVe_NO_ERROR);
      }
}
/* ***************************************************************************** */

tr_error_codes_t evP_cbits_def(ev_param_union_t , reg_names *, int32 unit)
{
  if ((unit >= MAX_PINS) && (unit < EV_GROUP_END))	/* pin_group number */
    return(EVe_NO_ERROR);
  if ((unit >= 0) && (unit < MAX_PINS))				/* pin number */
    {
      ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
      for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {

	int32 pin_log = EV_CURTP->GetPinLog(unit, site);
	if ((pin_log < FIRST_CBIT) || (pin_log > LAST_CBIT))
	  return(EVe_PG_BAD_VALUE);
      }
      return(EVe_NO_ERROR);
    }
  return(EVe_PG_BAD_VALUE);					/* bad pin_def number */
  
}
/* ***************************************************************************** */
tr_error_codes_t evP_SDIRNG(ev_param_union_t value, reg_names *param, int32 unit)
{
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_SDIRNG(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    EV_Pgid pgid(unit);
    int num_pins;
    tr_error_codes_t ecode = EVe_NO_ERROR;
    boolean check_dps = FALSE, check_cps = FALSE, check_ecps = FALSE;//, check_ovi = FALSE, check_vi16 = FALSE;

    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
    tr_float_t min = ptc->GetMinValue(reg_limits[*param].modifier);
    tr_float_t max = ptc->GetMaxValue(reg_limits[*param].modifier);

    int *pins = pgid.GetPinList(num_pins);
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        for (int pin = 0; pin < num_pins; pin++) {
            int t_pin = EV_CURTP->GetPinLog(pins[pin], site);
	    if (EV_IS_VALID_DPS (t_pin) && !check_dps) {
		reg_names dps_reg = (reg_names) EVp_ICC_MAX_DPS;
		check_dps = TRUE;

		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[dps_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) || (check_cps & check_ecps) )
		    return ecode;
	    }
	    else if (EV_IS_VALID_CPS (t_pin) && !check_cps) {
		reg_names cps_reg = (reg_names) EVp_ICC_MAX_CPS;
		check_cps = TRUE;

		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[cps_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) || (check_dps & check_ecps))
		    return ecode;
	    }
	    else if (EV_IS_VALID_ECPS (t_pin) && !check_ecps) {
		reg_names ecps_reg = (reg_names) EVp_ICC_MAX_ECPS;
		check_ecps = TRUE;

		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[ecps_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) || (check_dps & check_cps) )
		    return ecode;
	    }
	}
    }
    return (ecode);
}

/* ***************************************************************************** */

tr_error_codes_t evP_SCIRNG(ev_param_union_t value, reg_names *param, int32 unit)
{
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_SCIRNG(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    return (evP_SDIRNG (value, param, unit));
}
/* ***************************************************************************** */
tr_error_codes_t evP_SDVRNG(ev_param_union_t value, reg_names *param, int32 unit)
{
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_SDVRNG(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    EV_Pgid pgid(unit);
    int num_pins;
    tr_error_codes_t ecode = EVe_NO_ERROR;
    boolean check_dps = FALSE, check_cps = FALSE, check_ecps = FALSE;//, check_ovi = FALSE, check_vi16 = FALSE;

    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
    tr_float_t min = ptc->GetMinValue(reg_limits[*param].modifier);
    tr_float_t max = ptc->GetMaxValue(reg_limits[*param].modifier);

    int *pins = pgid.GetPinList(num_pins);
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        for (int pin = 0; pin < num_pins; pin++) {
            int t_pin = EV_CURTP->GetPinLog(pins[pin], site);
	    if (EV_IS_VALID_DPS (t_pin) && !check_dps) {
		reg_names dps_reg = (reg_names) EVp_VCC_DPS;
		check_dps = TRUE;

		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[dps_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) || (check_cps & check_ecps))
		    return ecode;
	    }
	    else if (EV_IS_VALID_CPS (t_pin) && !check_cps) {
		reg_names cps_reg = (reg_names) EVp_VCC_CPS;
		check_cps = TRUE;

		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[cps_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) || (check_dps & check_ecps))
		    return ecode;
	    }
	    else if (EV_IS_VALID_ECPS (t_pin) && !check_ecps) {
		reg_names ecps_reg = (reg_names) EVp_VCC_ECPS;
		check_ecps = TRUE;

		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[ecps_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) || (check_dps & check_cps))
		    return ecode;
	    }
	}
    }
    return (ecode);
}
/* ***************************************************************************** */
tr_error_codes_t evP_dps_def(ev_param_union_t value, reg_names *, int32 unit)
{
  if (value.iv == EV_NULL_CONFIG)				/* result error */
    return(EVe_DPS_NAME);
  if ((unit >= MAX_PINS) && (unit < EV_GROUP_END))	/* pin_group number */
    return(EVe_NO_ERROR);
  if ((unit >= 0) && (unit < MAX_PINS))				/* pin number */
    {
      ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
      for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {

	int32 pin_log = EV_CURTP->GetPinLog(unit, site);
	if ((pin_log < ev_FIRST_HF_PS) || (pin_log > ev_LAST_HF_PS ))
	  return(EVe_DPS_NAME);
      }
      return(EVe_NO_ERROR);
    }
  return(EVe_PG_BAD_VALUE);					/* bad pin_def number */
}

tr_error_codes_t evP_hcovi_def(ev_param_union_t , reg_names *, int32)
{
  // to get rid of compiler warning;this function does not need VX6 tester
    return(EVe_NO_ERROR);
}

/* ***************************************************************************** */
tr_error_codes_t evP_pwr_pin_check(ev_param_union_t, reg_names *, int32 unit)
{
    int size, index, pin;
    /* does this pin def have other than device power pins */
    size = ev_PG_Number_Of_Pins(unit);
    for (index = 0; index < size; index++) {
      ev_SiteIterator Iter(EV_CURTP->GetActiveSites ());
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done();site = Iter.Next()){
	pin = ev_PG_GetTCNum(ev_PG_Get_Pin(unit, index), site);
	if (((pin <ev_FIRST_HF_PS ) || (pin > ev_LAST_HF_PS)) && (pin != EVr_GND))
	    return(EVe_PG_NOT_PWR);
      }
    }
    return(EVe_NO_ERROR);
}
/* ***************************************************************************** */
