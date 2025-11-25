/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File:FX1 _param_check.cxx

    Created:  Dinesh Kumar,  Date 12/28/2004

    Purpose: Run-time RTLS parameter checking routines. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

 * ***************************************************************************** */
#include <stdio.h>
#include <rtls_param_test.h>
#include <etic/BaseEtic.hxx>
#include <STSupport.hxx>

#include <tpa_stage3.h>
static tr_error_codes_t FLOAT_IN_BETWEEN(tr_float_t       value,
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

tr_error_codes_t evP_pec_levels(ev_param_union_t value, reg_names *param, int32 unit);

// /* ***************************************************************************** */

tr_error_codes_t evP_pec_levels(ev_param_union_t value, reg_names *param, int32 unit)
{ 
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_pec_levels(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

  if (IS_PIN(unit) && unit >= EV_MAX_POSSIBLE_PINS)
    return (EVe_NO_ERROR); /* no constraint check for TCH pgids */
    EV_Pgid pgid(unit);
    int regname;
    evTestChAttr *tchAttr = NULL;
    tr_error_codes_t error = EVe_NO_ERROR;
    if ( unit < 0) {
        int channel = ((unit*-1) -1);
        regname = (*param) + evRegSupport::GetRegisterRangeStart(*param, channel);
	tr_float_t min = reg_limits[regname].min_limit;
	tr_float_t max = reg_limits[regname].max_limit;
	if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	  EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	  error = EVe_LIMIT_ERROR;    
	}
    }

    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
    if (EV_CURTP -> HasPinAttr (pgid, evAttr_PECFX) == TRUE) {
         regname = *param;
	 if ((ptc != NULL) && (reg_limits[regname].modifier > 0)) {
	   EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		      ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	   tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	   tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_STD_LEVELS_ERROR;
	   }
	 }
	 else {
	   tr_float_t min = reg_limits[regname].min_limit;
	   tr_float_t max = reg_limits[regname].max_limit;
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_LIMIT_ERROR;
	   }
	 }
     }
    if ( (EV_CURTP -> HasPinAttr (pgid, evAttr_PECHV) == TRUE) && (error == EVe_NO_ERROR) ) {
        regname = (*param) + evRegSupport::GetRegisterRangeStart(*param,evAttr_PECHV);
	 if ((ptc != NULL) && (reg_limits[regname].modifier > 0)) {
	   EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		      ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	   tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	   tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_STD_LEVELS_ERROR;
	   }
	 }
	 else {
	   tr_float_t min = reg_limits[regname].min_limit;
	   tr_float_t max = reg_limits[regname].max_limit;
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_LIMIT_ERROR;
	   }
	 }
     }
    if ( (EV_CURTP -> HasPinAttr (pgid, evAttr_PECHS) == TRUE) && (error == EVe_NO_ERROR) ){
        regname = (*param) + evRegSupport::GetRegisterRangeStart(*param, evAttr_PECHS);

	 if ((ptc != NULL) && (reg_limits[regname].modifier > 0)) {
	   EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		      ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	   tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	   tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_STD_LEVELS_ERROR;
	   }
	 }

	 else {
	   tr_float_t min = reg_limits[regname].min_limit;
	   tr_float_t max = reg_limits[regname].max_limit;
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_LIMIT_ERROR;
	   }
	 }
     }
    if ( (EV_CURTP -> HasPinAttr (pgid, evAttr_PECHD) == TRUE) && (error == EVe_NO_ERROR) ){
       
       regname = (*param) + evRegSupport::GetRegisterRangeStart(*param, evAttr_PECHD);

	 if ((ptc != NULL) && (reg_limits[regname].modifier > 0)) {
	   EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		      ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	   tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	   tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_STD_LEVELS_ERROR;
	   }
	 }
	 else {
	   tr_float_t min = reg_limits[regname].min_limit;
	   tr_float_t max = reg_limits[regname].max_limit;
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_LIMIT_ERROR;
	   }
	 }
     }
     return error;
}


/* ***************************************************************************** */

tr_error_codes_t evP_pec_vref_levels(ev_param_union_t value, reg_names *param, int32 unit)
{ 
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_pec_vref_levels(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

  if (IS_PIN(unit) && unit >= EV_MAX_POSSIBLE_PINS)
    return (EVe_NO_ERROR); /* no constraint check for TCH pgids */
    EV_Pgid pgid(unit);
    int regname, alt_regname;
    reg_names alt_param;
    evTestChAttr *tchAttr = NULL;
    tr_error_codes_t error = EVe_NO_ERROR;
    if ( unit < 0) {
        int channel = ((unit*-1) -1);
        regname = (*param) + evRegSupport::GetRegisterRangeStart(*param, channel);
	tr_float_t min = reg_limits[regname].min_limit;
	tr_float_t max = reg_limits[regname].max_limit;
	if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	  EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	  error = EVe_LIMIT_ERROR;    
	}
    }

    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
    if (EV_CURTP -> HasPinAttr (pgid, evAttr_PECFX) == TRUE) {
         regname = *param;
	 if ((ptc != NULL) && (reg_limits[regname].modifier > 0)) {
	   EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		      ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	   tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	   tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_STD_LEVELS_ERROR;
	   }
	 }
	 else {
	   tr_float_t min = reg_limits[regname].min_limit;
	   tr_float_t max = reg_limits[regname].max_limit;
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_LIMIT_ERROR;
	   }
	 }
     }
    if ( (EV_CURTP -> HasPinAttr (pgid, evAttr_PECHV) == TRUE) && (error == EVe_NO_ERROR) ) {
         regname = (*param) + evRegSupport::GetRegisterRangeStart(*param,evAttr_PECHV);
	 if ((ptc != NULL) && (reg_limits[regname].modifier > 0)) {
	   EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		      ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	   tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	   tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_STD_LEVELS_ERROR;
	   }
	 }
	 else {
	   tr_float_t min = reg_limits[regname].min_limit;
	   tr_float_t max = reg_limits[regname].max_limit;
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_LIMIT_ERROR;
	   }
	 }
    }

    if ( (EV_CURTP -> HasPinAttr (pgid, evAttr_PECHS) == TRUE) && (error == EVe_NO_ERROR) ){
         regname = (*param) + evRegSupport::GetRegisterRangeStart(*param, evAttr_PECHS);
	 alt_param = *param;
       
	 if( evFloatGT(reg_limits[regname].max_limit, value.fv) ){ //if greater than 6.5V then make sure pins are in HVTERM mode
	   EV_Pgid pin;
	   int ii = 0, pinTC = 0;
	   alt_param = PEHVTRM;  
	   ev_SiteIterator siteIter( EV_CURTP->GetActiveSites());
	   ev_SiteNumber first_site = siteIter.Start();
	   for( ii = 0; ii < pgid.NumPins(); ii++ ){
	     pin = pgid.GetPgid(ii);
	     pinTC = pin.GetTCNum(first_site);	// check only the first active site, as across all sites it should have same setting
	     if( tr_tpa[0].tpa_dpr->GetCachedTermMode(pinTC) == 0 ){//found tch not in HVTERM mode therefore using VREF constraints
	       alt_param = PEVREF;  
	       tr_float_t min = reg_limits[regname].min_limit;
	       tr_float_t max = reg_limits[regname].max_limit;
	       if( evFloatGT(max, value.fv) || evFloatLT(min, value.fv) ){
		 EVe_BaseEtic::SetParamCheckLimit(min, max, param);	      
		 return( EVe_LIMIT_ERROR ); 
	       }
	     }
	   }       
	 }
	 alt_regname = (alt_param) + evRegSupport::GetRegisterRangeStart(alt_param, evAttr_PECHS);
         if ((ptc != NULL) && (reg_limits[regname].modifier > 0)) {
	   EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		      ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	   tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	   tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_STD_LEVELS_ERROR;
	   }
	 }
	 else {
	   tr_float_t min = reg_limits[alt_regname].min_limit;
	   tr_float_t max = reg_limits[alt_regname].max_limit;
	   if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_LIMIT_ERROR;
	   }
	 }
    }

    if ( (EV_CURTP -> HasPinAttr (pgid, evAttr_PECHD) == TRUE) && (error == EVe_NO_ERROR) ){
         regname = (*param) + evRegSupport::GetRegisterRangeStart(*param, evAttr_PECHD);
	 alt_param = *param;
       
	 if( evFloatGT(reg_limits[regname].max_limit, value.fv) ){ //if greater than 6.5V then make sure pins are in HVTERM mode
	   EV_Pgid pin;
	   int ii = 0, pinTC = 0;
	   alt_param = PEHVTRM;  
	   ev_SiteIterator siteIter( EV_CURTP->GetActiveSites());
	   ev_SiteNumber first_site = siteIter.Start();
	   for( ii = 0; ii < pgid.NumPins(); ii++ ){
	     pin = pgid.GetPgid(ii);
	     pinTC = pin.GetTCNum(first_site);	// check only the first active site, as across all sites it should have same setting
	     if( tr_tpa[0].tpa_dpr->GetCachedTermMode(pinTC) == 0 ){//found tch not in HVTERM mode therefore using VREF constraints
	       alt_param = PEVREF;  
	       tr_float_t min = reg_limits[regname].min_limit;
	       tr_float_t max = reg_limits[regname].max_limit;
	       if( evFloatGT(max, value.fv) || evFloatLT(min, value.fv) ){
		 EVe_BaseEtic::SetParamCheckLimit(min, max, param);	      
		 return( EVe_LIMIT_ERROR ); 
	       }
	     }
	   }       
	 }
	 alt_regname = (alt_param) + evRegSupport::GetRegisterRangeStart(alt_param, evAttr_PECHD);

	 if( (ptc != NULL) && (reg_limits[regname].modifier > 0) ){
	   EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		      ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	   tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	   tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	   if( evFloatGT(max, value.fv) || evFloatLT(min, value.fv) ) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_STD_LEVELS_ERROR;
	   }
	 } else {
	   tr_float_t min = reg_limits[alt_regname].min_limit;
	   tr_float_t max = reg_limits[alt_regname].max_limit;
	   if( evFloatGT(max, value.fv) || evFloatLT(min, value.fv) ) {
	     EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	     error = EVe_LIMIT_ERROR;
	   }
	 }
     }
     return error;
}


/* ***************************************************************************** */

tr_error_codes_t evP_PinVoltageCheck(ev_param_union_t value, reg_names *param, int32 unit)
{
    TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_PinVoltageCheck(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    EV_Pgid pgid(unit);
    tr_error_codes_t error = EVe_NO_ERROR;
    evTestChAttr *tchAttr = NULL;
    if (*param == PEPPMUFV) {
    if ( unit < 0) {
      int pin = ((unit*-1) -1);
      tchAttr = EV_CURTP -> GetTesterChannelAttr (pin);
    }
      if ((EV_CURTP -> HasPinAttr (pgid, evAttr_PECFX) == TRUE) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECFX) == true))) {
	error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
	} 
      if (((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHV) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHV) == true))) {
	error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+1].min_limit, reg_limits[*param+1].max_limit, reg_limits[*param].error_code, param);
	}
      if (((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHS) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHS) == true))) {
	error =  (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+2].min_limit, reg_limits[*param+2].max_limit, reg_limits[*param].error_code, param); 
	}         
      if (((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHD) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHD) == true))) {
	error =  (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+2].min_limit, reg_limits[*param+2].max_limit, reg_limits[*param].error_code, param); 
      }       
     }
    else if(*param == PEPMEM) {

	if (((EV_CURTP -> HasPinAttr (pgid, evAttr_PECFX) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECFX) == true))) {
	    error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
	}

	if (((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHV) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHV) == true))) {
	    if(ev_ts->TesterHWConfig.tester_config.PpmuInFIMode == TRUE) { // if PPMU is in FI mode and clamps are enabled
		error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+6].min_limit, reg_limits[*param+6].max_limit, reg_limits[*param].error_code, param);
	    }
	    else {
		error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
	    }
	}

	if (((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHS) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHS) == true))) {
	    error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+12].min_limit, reg_limits[*param+12].max_limit, reg_limits[*param].error_code, param);	    
	}
	
	if (((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHD) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHD) == true))) {
	    error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+12].min_limit, reg_limits[*param+12].max_limit, reg_limits[*param].error_code, param);	    
	}

    }
    else {
        error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
    }
    return error;
}

/*******************************************************************************************************/

tr_error_codes_t evP_PinCurrentCheck(ev_param_union_t value, reg_names *param, int32 unit)
{
    TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_PinCurrentCheck(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    tr_float_t min, max;
    int pin;
    EV_Pgid pgid(unit);
    evTestChAttr *tchAttr = NULL;
    tr_error_codes_t error = EVe_NO_ERROR;
    if (*param == PEPPMUFI) {
      if ( unit < 0) {
	pin = ((unit*-1) -1);
	tchAttr = EV_CURTP -> GetTesterChannelAttr (pin);
      }

        if((EV_CURTP -> HasPinAttr (pgid, evAttr_PECFX) == TRUE) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECFX) == true))){
	    error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
	    if (error != EVe_NO_ERROR)
	       return(error);
	    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
	    min = ptc->GetMinValue(reg_limits[EVp_PIN_CURRENT].modifier);
	    max = ptc->GetMaxValue(reg_limits[EVp_PIN_CURRENT].modifier);
	    error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[EVp_PIN_CURRENT].error_code, param);
	} 
	
 	if(((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHS) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHS) == true))){
	    error =  (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+PEPPMUFI_range[2].start].min_limit, reg_limits[*param+PEPPMUFI_range[2].start].max_limit, reg_limits[*param].error_code, param);
	    if (error != EVe_NO_ERROR)
	        return(error);
	    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
	    min = ptc->GetMinValue(reg_limits[EVp_PIN_CURRENT].modifier);
	    max = ptc->GetMaxValue(reg_limits[EVp_PIN_CURRENT].modifier);
	    error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[EVp_PIN_CURRENT].error_code, param);
	}

 	if(((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHD) == TRUE) && (error == EVe_NO_ERROR)) || ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHD) == true))){
	    error =  (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+PEPPMUFI_range[2].start].min_limit, reg_limits[*param+PEPPMUFI_range[2].start].max_limit, reg_limits[*param].error_code, param);
	    if (error != EVe_NO_ERROR)
	        return(error);
	    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
	    min = ptc->GetMinValue(reg_limits[EVp_PIN_CURRENT].modifier);
	    max = ptc->GetMaxValue(reg_limits[EVp_PIN_CURRENT].modifier);
	    error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[EVp_PIN_CURRENT].error_code, param);
	}

	if(((EV_CURTP -> HasPinAttr (pgid, evAttr_PECHV) == TRUE) && (error == EVe_NO_ERROR))|| ((tchAttr != NULL) &&  (tchAttr -> IsAttrFlagSet (evAttr_PECHV) == true))){
	    error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param+PEPPMUFI_range[1].start].min_limit, reg_limits[*param+PEPPMUFI_range[1].start].max_limit, reg_limits[*param].error_code, param);
	}
    }  
    else {
        error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
        if (error != EVe_NO_ERROR)
	    return(error);
	EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
	min = ptc->GetMinValue(reg_limits[EVp_PIN_CURRENT].modifier);
	max = ptc->GetMaxValue(reg_limits[EVp_PIN_CURRENT].modifier);
	error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[EVp_PIN_CURRENT].error_code, param);
    }
    return error;
}
/*******************************************************************************************************/


tr_error_codes_t evP_SDIRNG(ev_param_union_t value, reg_names *param, int32 unit)
{
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_SDIRNG(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    EV_Pgid pgid(unit);
    int num_pins;
    tr_error_codes_t ecode = EVe_NO_ERROR;
    boolean check_dps = FALSE, check_cps = FALSE, check_ecps = FALSE, check_ovi = FALSE, check_vi16 = FALSE , check_vi16b = FALSE ,check_hcovi = FALSE;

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
	    else if(EV_IS_VALID_OVI (t_pin) && !check_ovi){
		reg_names ovi_reg  = (reg_names) EVp_ICC_MAX_OVI;
		min = reg_limits[ovi_reg].min_limit;
		max = reg_limits[ovi_reg].max_limit;
		check_ovi = TRUE;
		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[ovi_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) ||  check_vi16)
		    return ecode;
	    }
	    else if(EV_IS_VALID_VI16 (t_pin) && !check_vi16){
		reg_names vi16_reg  = (reg_names) EVp_ICC_MAX_VI16;
		min = reg_limits[vi16_reg].min_limit;
		max = reg_limits[vi16_reg].max_limit;
		check_vi16 = TRUE;
		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[vi16_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) ||  check_ovi)
		    return ecode;
	    }
	    else if(EV_IS_VALID_VI16B (t_pin) && !check_vi16b){
		reg_names vi16b_reg  = (reg_names) EVp_ICC_MAX_VI16B;
		min = reg_limits[vi16b_reg].min_limit;
		max = reg_limits[vi16b_reg].max_limit;
		check_vi16b = TRUE;
		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[vi16b_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) ||  check_ovi)//Ask about this
		    return ecode;
	    }
	    else if(EV_IS_VALID_HCOVI (t_pin) && !check_hcovi){
		reg_names hcovi_reg  = (reg_names) EVp_ICC_MAX_HCOVI;
		check_hcovi = TRUE;
		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[hcovi_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) ||  check_ovi)
		    return ecode;
	    }
	}
    }
    return (ecode);
}

/* ***************************************************************************** */

tr_error_codes_t evP_cbits_def(ev_param_union_t , reg_names *, int32 unit)
{
  int t_pin;
  if ((unit >= MAX_PINS) && (unit < EV_GROUP_END))	/* pin_group number */
    return(EVe_NO_ERROR);
  if ((unit >= 0) && (unit < MAX_PINS))				/* pin number */
    {
      ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
      for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {

	int32 pin_log = EV_CURTP->GetPinLog(unit, site);
	if (((pin_log < FIRST_CBIT) || (pin_log > LAST_CBIT))    && 
            ((pin_log < OVICBIT1)   || (pin_log > OVICBIT640))   && 
            ((pin_log < HCOVICBIT1) || (pin_log > HCOVICBIT640)) && 
            ((pin_log < FXCBIT1)    || (pin_log > FXCBIT64)))
	  return(EVe_PG_BAD_VALUE);
	UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
	if((pin_log >= OVICBIT1) && (pin_log <= OVICBIT640))
	{
	  t_pin = pin_log - OVICBIT1;
	  t_pin += OVI1;
	  if( !UtlResourceManager->GetLegacyResourceType( t_pin ))/*corresponding OVI  pin not  configured */
	    return EVe_DPS_MISSING_RESOURCE;
	}
	else if((pin_log >= HCOVICBIT1 ) && (pin_log <= HCOVICBIT640))
	{
	  t_pin = pin_log - HCOVICBIT1;
	  t_pin +=  HCOVI1;
	  if( !UtlResourceManager->GetLegacyResourceType( t_pin )) /* corresponding HCOVI pin not  configured */
	    return EVe_DPS_MISSING_RESOURCE;
	}	
	else if((pin_log >= FXCBIT1 ) && (pin_log <= FXCBIT64))
	{
	  if( !UtlResourceManager->GetLegacyResourceType( pin_log ))   /* corresponding FXCBIT on FXTMBD not configured */
	    return EVe_DPS_MISSING_RESOURCE;   /* FXCBIT missing */
	}	
      }	
      return(EVe_NO_ERROR);
    }
  return(EVe_PG_BAD_VALUE);					/* bad pin_def number */
}

/* ***************************************************************************** */

tr_error_codes_t evP_SDVRNG(ev_param_union_t value, reg_names *param, int32 unit)
{
  TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_SDVRNG(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    EV_Pgid pgid(unit);
    int num_pins;
    tr_error_codes_t ecode = EVe_NO_ERROR;
    boolean check_dps = FALSE, check_cps = FALSE, check_ecps = FALSE, check_ovi = FALSE, check_vi16 = FALSE, check_vi16b = FALSE, check_hcovi = FALSE;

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
	    else if(EV_IS_VALID_OVI (t_pin) && !check_ovi){
		reg_names ovi_reg  = (reg_names) EVp_VCC_OVI;
		check_ovi = TRUE;
		
		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[ovi_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) ||  check_vi16)//Ask
		    return ecode;
	    }
	    else if(EV_IS_VALID_VI16 (t_pin) && !check_vi16){
		reg_names vi16_reg  = (reg_names) EVp_VCC_VI16;
		check_vi16 = TRUE;
		
		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[vi16_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) ||  check_ovi)//Ask
		    return ecode;
	    }
	    else if(EV_IS_VALID_VI16B (t_pin) && !check_vi16b){
		reg_names vi16b_reg  = (reg_names) EVp_VCC_VI16B;
		check_vi16b = TRUE;
		
		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[vi16b_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) ||  check_ovi)//Ask
		    return ecode;
	    }
	    else if(EV_IS_VALID_HCOVI (t_pin) && !check_hcovi){
		reg_names hcovi_reg  = (reg_names) EVp_VCC_HCOVI;
		check_hcovi = TRUE;
		
		ecode = FLOAT_IN_BETWEEN(value.fv, min, max, reg_limits[hcovi_reg].error_code, param);
		if ((ecode != EVe_NO_ERROR) ||  check_ovi)
		    return ecode;
	    }
	}
    }
    return (ecode);
}

/* ***************************************************************************** */
tr_error_codes_t evP_dps_def(ev_param_union_t value, reg_names *, int32 unit)
{
  EV_Pgid pgid(value.iv);
  int num_pins;
  int *pins = pgid.GetPinList(num_pins);
  
  if (value.iv == EV_NULL_CONFIG)				/* result error */
    return(EVe_DPS_NAME);
  if ((unit >= MAX_PINS) && (unit < EV_GROUP_END))	/* pin_group number */
    return(EVe_NO_ERROR);
  
  if ((unit >= 0) && (unit < MAX_PINS))				/* pin number */
  {
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
      
      int32 pin_log = EV_CURTP->GetPinLog(unit, site);
      if ((pin_log < ev_FIRST_FX_PS) || (pin_log > ev_LAST_FX_PS ))
	return(EVe_DPS_NAME);
    }
    return(EVe_NO_ERROR);
  }
  return(EVe_PG_BAD_VALUE);					/* bad pin_def number */
}
/* ***************************************************************************** */
tr_error_codes_t evP_hcovi_def(ev_param_union_t value, reg_names *, int32 unit)
{
  EV_Pgid pgid(value.iv);
  int num_pins,pin;
  int *pins = pgid.GetPinList(num_pins);
  
  if (value.iv == EV_NULL_CONFIG)				/* result error */
    return(EVe_DPS_NAME);
  if ((unit >= MAX_PINS) && (unit < EV_GROUP_END))	/* pin_group number */
  {
  
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites ());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done();site = Iter.Next()){
      char Bds[MAX_HCOVI];
      memset(Bds,char (0),sizeof (Bds));
      for (pin = 0; pin < num_pins; pin++) {
	int t_pin = EV_CURTP->GetPinLog(pins[pin], site);
  	if((t_pin  >=  HCOVI1) && (t_pin <=  HCOVI640))
 	{
	  if (Bds[(t_pin - HCOVI1)/DPS_PER_HCOVI] == 0)
	    Bds[(t_pin  - HCOVI1)/DPS_PER_HCOVI] = 1;
	  else
	    return(EVe_HCOVI_PINS_ERROR);
	}
      }
    }
    return(EVe_NO_ERROR);
  }
  
  if ((unit >= 0) && (unit < MAX_PINS))				/* pin number */
  {
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
      
      int32 pin_log = EV_CURTP->GetPinLog(unit, site);
      if ((pin_log < ev_FIRST_FX_PS) || (pin_log > ev_LAST_FX_PS ))
	return(EVe_DPS_NAME);
    }
    return(EVe_NO_ERROR);
  }
  return(EVe_PG_BAD_VALUE);					/* bad pin_def number */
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
	if (((pin <  ev_FIRST_FX_PS) || (pin > ev_LAST_FX_PS )) && (pin != EVr_GND))
	    return(EVe_PG_NOT_PWR);
      }
    }
    return(EVe_NO_ERROR);
}

/* ***************************************************************************** */
tr_error_codes_t evP_hsio_levels(ev_param_union_t value, reg_names *param, int32 unit)
{ 
    TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_hsio_levels(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);

    if (IS_PIN(unit) && unit >= EV_MAX_POSSIBLE_PINS)
	return (EVe_NO_ERROR); /* no constraint check for TCH pgids */
    EV_Pgid pgid(unit);
    int regname;
    tr_error_codes_t error = EVe_NO_ERROR;
    if ( unit < 0) {
        int channel = ((unit*-1) -1);
        regname = (*param) + evRegSupport::GetRegisterRangeStart(*param, channel);
	tr_float_t min = reg_limits[regname].min_limit;
	tr_float_t max = reg_limits[regname].max_limit;
	if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	    EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	    error = EVe_LIMIT_ERROR;    
	}
    }

    EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(unit);
    regname = *param;
    if ((ptc != NULL) && (reg_limits[regname].modifier > 0)) {
	EV_ASSERT3((ptc != NULL), "Null constraint encountered on reg %s , pin %s, value = %s",
		   ev_reg_name_to_name(*param), evR_get_pin_name(pgid), evR_get_float(value.fv, ' '));
	   
	tr_float_t min = ptc->GetMinValue(reg_limits[regname].modifier);
	tr_float_t max = ptc->GetMaxValue(reg_limits[regname].modifier);
	if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	    EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	    error = EVe_STD_LEVELS_ERROR;
	}
    }
    else {
	tr_float_t min = reg_limits[regname].min_limit;
	tr_float_t max = reg_limits[regname].max_limit;
	if (evFloatGT(max, value.fv) || evFloatLT(min, value.fv)) {
	    EVe_BaseEtic::SetParamCheckLimit(min, max, param);
	    error = EVe_LIMIT_ERROR;
	}
    }
    return error;
}

/* ***************************************************************************** */

tr_error_codes_t evP_hsio_freq(ev_param_union_t value, reg_names *param, int32 unit)
{ 
    TR_DEBUG3(RTLS_IDENTIFY, BIT_0, FALSE, " evP_hsio_freq(%f, %s, %d)", value.fv, reg_limits[*param].name, unit);
    tr_error_codes_t error = (tr_error_codes_t)FLOAT_IN_BETWEEN(value.fv, reg_limits[*param].min_limit, reg_limits[*param].max_limit, reg_limits[*param].error_code, param);
    return error;
}

/* ***************************************************************************** */

