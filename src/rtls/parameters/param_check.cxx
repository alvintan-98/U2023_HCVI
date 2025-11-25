/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: param_check.cxx

    Created:  Mark Deome,  Date

    Purpose: Run-time RTLS parameter checking routines. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-18-90 .MED. 	Added trPC_VIVAL for Micromaster port.
	3-9-90  .MED. 	Changed configuration access to shared memory and restructured
 			the routine enterconnection slightly.
	3-12-90 .MED.	Added trPC_PIN_DEF and trPC_REG_NAME routines.
	3-19-90 .MED.	Converted all tr_float_t to tr_float_int32.
	4-11-90 .MED.	Converted to new naming conventions.
    2-03-93 .KG.    Added checking support for cal align voltages.
	3-24-93  vas    Revised for Delta Series
	 6-2-93  vas    Revised EVd_PS8V_RANGE and EVd_PS16V_RANGE
        4-20-94  vas    Added configuration check override
	5-17-94  vas    Revised evP_pg_manager() to check for power, CBIT and signal pin mix in pin groups
        5-26-95 ISOBE   Added evP_farm_period(), evP_farm_marker(), evP_farm_cal() and evP_TSPERIOD()
                        for Delta50/DeltaET
	6-14-94  vas    Added evP_sig_pin_check() and evP_pwr_pin_check()
	7-07-95  vas    Added checking for TCH() pins and channels
       12-19-96  vas    Revised for Delta NT (SPR LTXtr08407)
       08-27-97  Niro   Replaced FLOAT_IN_BETWEEN macro with function of same name. Required in order
                        to set the global variables which will hold the checked low/high limits of
                        parameter checking made. Global variables are added to class EVe_BaseEtic and
                        will be set/accessible by Set/GetParamCheckLimit() static method of the class.
                        (SPR : LTXtr08276)
       06-12-98  jmd  Replaced PS1 with DPS1 for DNT
       11-06-98  vas    Added #ifdef for DNT only code (SPR LTXsj22201)
       04-05-99  vas    Added evP_SDVRNG() (SPR LTXun03551)
       06-10-99  vas    Revised for scan mode TSPERIOD parameter check (SPR LTXun04682)
        6-18-99  vas    Revised calls of GetPinLog() for multi-site (SPR LTXun3434)
        6-23-99  vas    Revised to bypass constraint checking for TCH pgids (SPR LTXun05018)
       12-16-02  vas    Digital pin expansion above 1024 (SPR LTXun23525)

   ***************************************************************************** */
#include <stdio.h>
#include <rtls_param_test.h>
#include <etic/BaseEtic.hxx>

tr_error_codes_t evP_std_levels(ev_param_union_t value, reg_names *param, int32 unit);
tr_error_codes_t evP_pec_levels(ev_param_union_t value, reg_names *param, int32 unit);
/* ***************************************************************************** */

/* 082797, Niro : Changed macro to function. Setting of global variables with the actual cheked
                  parameter low/high limits for proper display of error/warning messages.
                  Additional parameter "param" also passed for storing into global variable.
*/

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

tr_error_codes_t evP_std_int(ev_param_union_t value, reg_names *param, int32 unit)     /* variable unit removed */
{
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_std_int(0x%X, %s, %d)", value.iv, reg_limits[*param].name, unit);
  return (tr_error_codes_t)FLOAT_IN_BETWEEN(value.iv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
}

/* ***************************************************************************** */

tr_error_codes_t evP_std_float(ev_param_union_t value, reg_names *param, int32 unit)     /* variable unit removed */
{ 
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_std_float(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);
  return (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
}

/* ***************************************************************************** */

tr_error_codes_t 
evP_marker_combos(ev_param_union_t, reg_names *, int32)
{
  return(EVe_NO_ERROR);
}


/* ***************************************************************************** */

tr_error_codes_t evP_reg_name(ev_param_union_t value, reg_names *param, int32 )
{
  if (((value.iv > FIRST_REG) && (value.iv < EVp_PARAM_END)) && (reg_limits[value.iv].error_code != EVe_BAD_REG_NAME))
    return(EVe_NO_ERROR);					/* valid register name */
  else {
    EVe_BaseEtic::SetParamCheckLimit(EVp_PARAM_END, FIRST_REG, param);
    return(EVe_BAD_REG_NAME);
  }
}

/* ***************************************************************************** */

tr_error_codes_t evP_pin_def(ev_param_union_t , reg_names *, int32 unit)
{
    if ((unit >= (int)TCH(0)) && (unit < (int)TCH(EVr_MAX_HWR)))
	return EVe_NO_ERROR;

    if (IS_PIN(unit))
    {
	tr_error_codes_t rval = EVe_NO_ERROR; 
	ev_SiteIterator Iter(&EV_CURTP->GetActiveSites());
	for (ev_SiteNumber site = Iter.Start();
	     !Iter.Done();
	     site = Iter.Next())
	{
	    if (!EVd_VALID_PG_NUMBER(unit,site))
			// if allocated pin_group or pin_number
		return(EVe_PG_NOT_ALLOC);
	}
    }
    else if (IS_PGID(unit))
    {
	    if (!EVd_VALID_PG_NUMBER(unit,1)) // Site is irrelevant
		return(EVe_PG_NOT_ALLOC);
    }
    return EVe_NO_ERROR;
}

/* ***************************************************************************** */

tr_error_codes_t evP_CalID_Limits(ev_param_union_t value, reg_names *, int32 )
{
  int max_calid = EV_CURTP->GetMaxAllocatedCalID();
  // should we also check for the FreeCalIDs in the EV_CURTP ?????
  
  if ((value.fv >= 0) && (value.fv <= max_calid))
    return(EVe_NO_ERROR);
  else     /* trying to use an unresolved id - error condition */
    return(EVe_UNRESOLVED_CAL);
}

/* ***************************************************************************** */

tr_error_codes_t evP_multi_value(ev_param_union_t value, reg_names *, int32 )
{
  if ((value.fv == TR_MULTI_FLOAT) || (value.iv == TR_MULTI_INT))
    return(EVe_MULTI_VALUES);
  else
    return(EVe_NO_ERROR);
}

/* ***************************************************************************** */

tr_error_codes_t evP_pg_manager(ev_param_union_t value, reg_names *, int32 unit)
{
    switch(value.iv)
    {
      case EVp_PG_RESULT:
      case EVp_PG_ADD:		/* did pin group alloc work? */
      case EVp_PG_DEL:		/* did pin group dealloc work? */
	if (unit > EVe_RTTS_ERRORS)	/* error returned from RTTS */
	    return((tr_error_codes_t)unit);
	else 
	    return(EVe_NO_ERROR);
	
      case EVp_PG_ALLOC_OK:	/* is this number ok to alloc */
	if ((unit != TR_NULL_GROUP) && ((unit < MAX_PINS) || (unit >= EV_GROUP_END)))
	    return(EVe_PG_BAD_VALUE);
	else
	    return(EVe_NO_ERROR);
	
      case EVp_PG_DEALLOC_OK:	/* is this number ok to dealloc */
	if ((unit < MAX_PINS) || (EVd_VALID_PG_NUMBER(unit,1) == 0))
	    return(EVe_PG_NOT_ALLOC);
	else
	    return(EVe_NO_ERROR);
	
      case EVp_PG_VALID:		/* is this number a valid pin_group number */
	if ((unit < MAX_PINS) || (unit >= EV_GROUP_END))
	    return(EVe_PG_BAD_VALUE);
	else
	    return(EVe_NO_ERROR);
	
      default:
	return(EVe_NO_ERROR);
    }
}

/* ***************************************************************************** */

tr_error_codes_t evP_sig_pin_check(ev_param_union_t, reg_names *, int32 unit)
{
    int size, index, pin;
    /* does this pin def have other than device signal pins */
    size = ev_PG_Number_Of_Pins(unit);
    for (index = 0; index < size; index++) {
      ev_SiteIterator Iter(EV_CURTP->GetActiveSites ());
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done();site = Iter.Next()){
	pin = ev_PG_GetTCNum(ev_PG_Get_Pin(unit, index), site);
	if (pin >= MAX_TESTER_PINS)
	  return(EVe_PG_NOT_SIG);
      }
    } 
    return(EVe_NO_ERROR);
}

/* ***************************************************************************** */
/* ***************************************************************************** */

tr_error_codes_t evP_pg_size(ev_param_union_t value, reg_names *, int32 unit)
{
  ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
  for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {

    if (EV_CURTP->GetPinLog(unit, site) < value.iv)
      return(EVe_PG_SMALL_SIZE);
  }

  return(EVe_NO_ERROR);
}

/* ***************************************************************************** */

tr_error_codes_t evP_pin_map_check(ev_param_union_t value, reg_names *param, int32 unit)
{
  if ((unit <= EV_NULL_CONFIG) || (unit >= MAX_PINS)) {
    EVe_BaseEtic::SetParamCheckLimit(EV_NULL_CONFIG, MAX_PINS, param);
    return(EVe_BAD_PIN_NUMBER);
  }
  return(evP_tpin_number(value, param, unit));	/* test that tester pin is valid */
}

/* ***************************************************************************** */

tr_error_codes_t evP_tpin_number(ev_param_union_t value, reg_names *, int32 )
{
   UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
  if ((value.iv > EV_NULL_CONFIG) && (value.iv < UtlResourceManager->GetMaxResource())) {
     if( tr_sp->config_ck_override ||
         UtlResourceManager->GetLegacyResourceType( value.iv ))
	return(EVe_NO_ERROR);
    else if ((value.iv >= CPS1) && (value.iv <= CPS32))
       if( UtlResourceManager->GetLegacyResourceType( value.iv + ( PPS1 - CPS1 )))
	return(EVe_NO_ERROR);
  }

// The conversion to the tester channel below is not valid for UTL non-legacy resources,
// therefore the maximum value should be EVr_MAX_HWR and not  UtlResourceManager->GetMaxResource()

  if ((value.iv >= (int)TCH(0)) && (value.iv < (int)TCH(EVr_MAX_HWR))) {
      int tpin = value.iv - (int)TCH(0); 
      if( tr_sp->config_ck_override ||
          UtlResourceManager->GetLegacyResourceType( tpin ))
	  return(EVe_NO_ERROR); 	/* pin configured */
      else if ((tpin >= CPS1) && (tpin <= CPS32))
         if( UtlResourceManager->GetLegacyResourceType( tpin + ( PPS1 - CPS1 )))
	  return(EVe_NO_ERROR);
  }

  /*
   * Here we must check to see if the pin is an HVDP type and allow for the
   * difference in FARM channel and HVDP tester channel. This check is not
   * required for VX4, as it doesn't has HVDP option.
   */
      
  return(EVe_BAD_TESTER_PIN);
}

/* ***************************************************************************** */

tr_error_codes_t evP_pin_number(ev_param_union_t value, reg_names *param, int32 unit)     /* variable unit removed */
{
  tr_error_codes_t ret = FLOAT_IN_BETWEEN (value.iv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
  if (ret != EVe_NO_ERROR) {
      ret = tr_error_codes_t (((value.iv < EV_MAX_POSSIBLE_PINS) || (value.iv >= (EV_MAX_POSSIBLE_PINS + EV_MAX_POSSIBLE_TESTER_PINS))) ?
	  reg_limits[*param].error_code : EVe_NO_ERROR);
  }
  return ret;
}

/* ***************************************************************************** */

tr_error_codes_t evP_aux_relay(ev_param_union_t value, reg_names *param, int32)
{
    // This param check ensures that each channel in the pgid passed into this routine 
    // as value.iv is the first channel on a PECHF board.  There is only one aux relay
    // on each PECHF and it is always on the first channel of each PECHF.
    return (EVe_FX1_NO_AUX_RELAY);
}

/* ***************************************************************************** */
/* ***************************************************************************** */

tr_error_codes_t evP_pin_mode(ev_param_union_t value, reg_names *param, int32 unit)
{

      if((EV_CURTP -> HasPinAttr (unit, evAttr_PECHS) == TRUE) || (EV_CURTP -> HasPinAttr (unit, evAttr_PECHD) == TRUE)) {
	  if(EVe_BaseEtic::GetParamCheckFlag()) {
	      if((value.iv == LOAD_ON_PIN) || (value.iv == PULL_UP_PIN) || (value.iv == PULL_DOWN_PIN)) {
		  char buff[1024];
		  sprintf(buff, "Pin mode - %s, specified for pin %s is not supported on the present hardware type.", EV_NS(evR_get_pin_mode(value.iv)), EV_NS(evR_get_pin_name(unit)));
		  tr_error_handler (ERR_SEVERE, PSEQ_SUPPORT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		  return EVe_SILENT_ERROR;
	      }
	  }
      }

      if (((value.iv < NO_TERMINATION) || (value.iv > DRIVE_ON_NO_LOAD)) && (value.iv != LOAD_VTT) && (value.iv != LOAD_HVTT)) {
	  EVe_BaseEtic::SetParamCheckLimit(NO_TERMINATION, DRIVE_ON_NO_LOAD, param);
	  return EVe_LIMIT_ERROR;	
      }

    return EVe_NO_ERROR;
}

/* ***************************************************************************** */

tr_error_codes_t evP_rtts_errors(ev_param_union_t value, reg_names *, int32 )
{
  if (value.iv > EVe_RTTS_ERRORS)
    return(tr_error_codes_t)(value.iv);
  else
    return(EVe_NO_ERROR);
}

/* ***************************************************************************** */

tr_error_codes_t evP_RefPinForceVal(ev_param_union_t value, reg_names *param, int32 unit)
{
    tr_float_t min, max;

    TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_RefPinForceVal(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
    EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
	       ev_reg_name_to_name(*param), evR_get_pin_name(unit), evR_get_float(value.fv, ' '));
    
    min = reg_limits[*param].min_limit;
    max = reg_limits[*param].max_limit;
    

    if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	return(EVe_STD_LEVELS_ERROR);
    }
    else
	return(EVe_NO_ERROR);
}

/* ***************************************************************************** */

tr_error_codes_t evP_std_levels(ev_param_union_t value, reg_names *param, int32 unit)
{
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_std_levels(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

  if (IS_PIN(unit) && unit >= EV_MAX_POSSIBLE_PINS)
    return (EVe_NO_ERROR); /* no constraint check for TCH pgids */

  EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
  EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		ev_reg_name_to_name(*param), evR_get_pin_name(unit), evR_get_float(value.fv, ' '));

    tr_float_t min = reg_limits[*param].min_limit;
    tr_float_t max = reg_limits[*param].max_limit;
  if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
    EVe_BaseEtic::SetParamCheckLimit(min, max, param);
    return(EVe_STD_LEVELS_ERROR);
  }
  else
    return(EVe_NO_ERROR);
}

/* ***************************************************************************** */


/* ***************************************************************************** */
/* ***************************************************************************** */

tr_error_codes_t evP_limit_fail(ev_param_union_t , reg_names *, int32 )
{
  return(EVe_LIMIT_FAIL);					/* if we got here then it's an error */
}

/* ***************************************************************************** */

tr_error_codes_t evP_range_fail(ev_param_union_t , reg_names *, int32 )
{
  return(EVe_RANGE_FAIL);					/* if we got here then it's an error */
}

/* ***************************************************************************** */

tr_error_codes_t evP_mux_pair(ev_param_union_t , reg_names *, int32 unit)
{
  ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
  for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {

    int32 pin_log = EV_CURTP->GetPinLog(unit, site);
    if (pin_log % 2)					/* if odd pin then error */
      return(EVe_ODD_MUX_PIN);
  }
//	The following code was removed for Beta2 solution
//  for (int32 ii = 0; ii < MAX_PINS; ii++)
//    if (EV_CURTP->GetPinLog(ii) == (pin_log + 1))	/* if pair is mapped */
//      return(EVe_MUX_PAIR_USED);
  return(EVe_NO_ERROR);
}
/* ***************************************************************************** */


/* ***************************************************************************** */

tr_error_codes_t evP_cal_data_levels(ev_param_union_t , reg_names *, int32 )
{
    return(EVe_NO_ERROR);
}
/* ***************************************************************************** */

tr_error_codes_t evP_cal_io_levels(ev_param_union_t , reg_names *, int32 )
{
    return(EVe_NO_ERROR);
}

/* ***************************************************************************** */
/* The following routines provide the mechanisms for almost accurate. They insure
that the parameter checking will work within the resolution of the single precision
floating point by allowing a 1 bit error of the mantissa or providing the mechanisms
to control that bit. */

union evIEEEFloatBits {
    float Value;
    unsigned int Word;
    struct {
	BITFIELD3(
	    unsigned int Sign       : 1,
	    unsigned int Exponent   : 8,
	    unsigned int Mantissa   : 23
	)
    } Bits;
};

static float evOneBitVals[256] = { 0.0 };
static int evOneBitInit = 0;

static void evInitOneBit()
{
    int ii = 0;
    for (ii = 110; ii < 256; ii++) {
        evIEEEFloatBits FB1;
        FB1.Word = 0;
        FB1.Bits.Exponent = ii;
        FB1.Bits.Mantissa = 1;
        evIEEEFloatBits FB0;
        FB0.Word = 0;
        FB0.Bits.Exponent = ii;
        evOneBitVals[ii] = FB1.Value - FB0.Value;
    }
    for (ii = 0; ii < 110; ii++)
        evOneBitVals[ii] = evOneBitVals[110];
    evOneBitInit = 1;
}

float evFloatFloor(double val)
{
    float ret = val;
    evIEEEFloatBits FB;
    FB.Value = ret;
    if ((FB.Bits.Exponent > 0) && (FB.Bits.Exponent < 255)) {
        if ((double)ret > val) {
            if (FB.Bits.Sign == 0) {
                if (FB.Bits.Mantissa > 0) {
                    FB.Bits.Mantissa--;
                    ret = FB.Value;
                }
            }
            else if (FB.Bits.Mantissa < 0x7FFFFF) {
                FB.Bits.Mantissa++;
                ret = FB.Value;
            }
        }
    }
    return ret;
}

boolean evFloatGT(float ref, float val)
{
    if (evFloatEQ(ref, val))
	return FALSE;
    return (val > ref) ? TRUE : FALSE;
}

boolean evFloatLT(float ref, float val)
{
    if (evFloatEQ(ref, val))
	return FALSE;
    return (val < ref) ? TRUE : FALSE;
}

boolean evFloatGTEQ(float ref, float val)
{
    if (evFloatEQ(ref, val))
	return TRUE;
    return (val > ref) ? TRUE : FALSE;
}

boolean evFloatLTEQ(float ref, float val)
{
    if (evFloatEQ(ref, val))
	return TRUE;
    return (val < ref) ? TRUE : FALSE;
}

boolean evFloatEQ(float ref, float val)
{
    if (evOneBitInit != 1)
        evInitOneBit();
    if (ref == val)
        return TRUE;
    evIEEEFloatBits FB;
    FB.Value = ref;
    if (FB.Bits.Exponent == 0)
        FB.Value = val;
    float offs = evOneBitVals[FB.Bits.Exponent];
    if ((val >= (ref - offs)) && (val <= (ref + offs)))
        return TRUE;
    return FALSE;
}

